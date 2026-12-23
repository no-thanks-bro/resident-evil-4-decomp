/* bridgeTask (st2_1:0xf3d0, 852 bytes): 91.55%, class [regs]. Same instructions; only $s0 and $s1 are swapped (`bridge` against %hi(pG) / %hi(pWork)).
   tools/lreg.py: `bridge` has 11 uses, length 170 = priority 194.1; the address of pWork 5 uses, length 52 = 192.3. The game has them the other way
   round: `bridge` must live two instructions longer (172), or have one use less, or the other one be one instruction shorter (51).
   Tried, no change: the answer in an s8, int or bool variable, `== true`, switch, an inline function for the question (int); a local for the hit model,
   the sound number, the message height, the speed; an inline for the hit model or the last positions; empty ifs; early goto.
   +1 only: `bool yes = SceMesGetSelection() == 1; if (yes)`. +2 but with instructions left over (99.07%): `(== 1) == true`, an inline that returns s8.
   The two last positions the other way round give the right registers, but the wrong order.
   To put it in: replace the line INCLUDE_ASM(bridgeTask__Fv) by the text; bridgeTask and bridgeEnd are static then (declarations at the top too). */
/* The first switch: a part of the bridge comes up. */
static void bridgeTask()
{
    cObj* bridge = SmdGetObjPtr(1);
    cObj* bridge2 = SmdGetObjPtr(0xB7);

    if (!RSF_CK(pG->room_no, 5)) {
        SceMesSet(4, 0, 1, 100, mesBottom());
        if (SceMesGetSelection() == 1) {
            RSF_ON(pG->room_no, 5);
            RoomSeCall(0x17, NULL, 0, 0, NULL);
            SceEventStart(true);
            CamCtrl.CutCall(6);
            pWork->hit = SetEmHit(DataAdr(pG->field_0x50, 8), DataAdr(pG->field_0x50, 9), &bridge->pos, &bridge->ang, 1);
            if (pWork->hit) {
                pWork->hit->atari_info.init(0.0f, 0.0f, 0.0f, 2000.0f, 2000.0f, 2000.0f, 2000.0f, 0, 2, 0);
                pWork->hit->atari_info.setPriority((cAtariInfo::PRIORITY)3);
                pWork->hit->atari_info.offSca();
            }
            EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 2, NULL, NULL);
            RMF_OFF(11);
            SceSetEventCancel(true, (void*)bridgeEnd, NULL, 11, true);
            pWork->se_id = RoomSeCall(13, NULL, 0, 0, NULL);
            bridge->be_flag |= 0x20;
            bridge2->be_flag |= 0x20;
            while (bridge->pos.y < 11225.0f) {
                bridge->pos.y += 50.0f;
                bridge2->pos.y += 50.0f;
                SceSleep(1);
            }
            bridge->pos.y = 11225.0f;
            bridge2->pos.y = 8716.0f;
            RoomSeCall(14, NULL, 0, 0, NULL);
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            SceSetEventCancel(false, NULL, NULL, -1, true);
            bridgeEnd();
        }
    }
    SceExit();
}
