/* itemTask of r502 (409 instructions): 90.7%, only registers and what follows from them. All other 43 functions of the room match.
 * Cause known (dump of the register allocator): the loop takes the address of cMes out for the three mesBottom() (13 uses, priority 50) and gives it
 * $s5; in the game it is taken out too, but gets no register (it is made anew as `lui v1, cMes+4; addiu v1` at each place, like the 1 of the
 * comparisons), and %hi(RoomData) (7 uses, priority 22.9) has $fp. So in the original each of the three has few uses (7 or less in all, or three
 * separate variables that the loop does not join).
 * Tried without gain: every order and nesting of the three conditions, continue / goto / return, bool / u8 / s32, mesBottom() as inline function with
 * and without a local pointer, 125 mixtures of macro, cMes.mes[0], a local `Message* m`, a variable y and the members themselves. Nearest: 97.6% with
 * cMes.mes[0] in the second and third message and the macro in the first (then cMes is not taken out at all, one addiu too many).
 * Then 84 mixtures with variables of the whole function (`Message* m`, `MessageControl* c`, `int y`, set at each message, at the top of the function or
 * of the loop): 97.6% at best (`m = cMes.getMes(0);` in the second and third message), but then the address is worked out in the loop, 411 instructions.
 * Next idea: something that all three share (a helper around SceMesSet + SceMesWait with the pointer as a parameter).
 * Goes in place of the INCLUDE_ASM line; the declaration at the top becomes static again. */
/* Waits until the player lays one of the two things behind the dial's door, or the crest into the big door. */
static void itemTask()
{
    for (;;) {
        int crest = ItemMgr.check(ITEM_CREST);
        int part = ItemMgr.check(ITEM_CREST_PART);

        if (crest == 1 && RSF_CK(pG->room_no, FLAG_CREST)) {
            openBigDoor();
            break;
        } else if (crest == 1) {
            SceEventStart(true);
            LightMgr.endEvent();
            RMF_ON(MFLAG_DIAL);
            SPF_ON(STOP_FLAG_03);
            SPF_ON(STOP_FLAG_02);
            SceAtSetEnable(0xA, false);
            CamCtrl.CutCall(5);
            SceSleep(20);
            RoomSeCall(8, NULL, 0, 0, NULL);
            RSF_OFF(pG->room_no, FLAG_TAKEN);
            Flg_off(pG->item_flag, 115);
            SceAtSetEnable(0x82, true);
            SceAtSetEnable(0x15, false);
            SceAtSetEnable(0x16, false);
            setItemModel(0x82);
            SceSleep(1);
            SceMesSet(11, 0x20, 1, 100, mesBottom());
            SceMesWait();
            moveDoor(1);
            CamCtrl.Comeback(0);
            SPF_OFF(STOP_FLAG_03);
            SPF_OFF(STOP_FLAG_02);
            SceEventEnd(0);
            gateStart(1);
        } else if (part == 1) {
            SceEventStart(true);
            LightMgr.endEvent();
            RMF_ON(MFLAG_DIAL);
            RSF_ON(pG->room_no, FLAG_CREST);
            SPF_ON(STOP_FLAG_03);
            SPF_ON(STOP_FLAG_02);
            SceAtSetEnable(0xA, false);
            RSF_ON(pG->room_no, FLAG_PART_TAKEN);
            CamCtrl.CutCall(5);
            SceSleep(20);
            RoomSeCall(9, NULL, 0, 0, NULL);
            Flg_off(pG->item_flag, 116);
            SceAtSetEnable(0x8C, true);
            SceAtSetEnable(0x15, false);
            SceAtSetEnable(0x16, false);
            cModel* item = SceAtItemModelPtr(0x8C);
            if (item) {
                item->setNoSuspend(true);
            }
            SceSleep(1);
            SceMesSet(10, 0x20, 1, 100, mesBottom());
            SPF_ON(STOP_FLAG_02);
            SceMesWait();
            moveDoor(1);
            CamCtrl.Comeback(0);
            SPF_OFF(STOP_FLAG_03);
            SPF_OFF(STOP_FLAG_02);
            SceEventEnd(0);
            gateStart(1);
            if (!RSF_CK(pG->room_no, FLAG_AMBUSH)) {
                RSF_ON(pG->room_no, FLAG_AMBUSH);
                SceAtSetEnable(0x1D, true);
                GameSave.save(pSaveData, -1);
            }
        }
        SceSleep(1);
    }
    SceExit();
}

