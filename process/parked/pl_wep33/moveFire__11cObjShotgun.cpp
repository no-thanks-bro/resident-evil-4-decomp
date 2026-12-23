/* 97.85%: everything but one load is there. Before the call of EstSet the game reads pG->field_0x7ee2 (the
   number of the weapon) into $v1 and does not use it. Tried without effect: if / else, switch and ?: with the
   same value in both ways, an empty if and an empty switch; two whole calls are not joined to one.
   The same function of pl_wep07 and pl_wep48 has no such load. */
void cObjShotgun::moveFire()
{
    if (field_0x417 == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(48);
        } else {
            mot = WepData(50);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
        STA_ON(STATUS_FLAG_08);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x3E, 0, 0, 10, NULL, NULL);
        field_0x417 = 1;
    } else {
        if (MotionCheckCrossFrame(&motion, 20.0f)) {
            setCartridge();
            SndCall(2, 2, &getPartsPtr(0)->world, 0, 0, NULL);
        }
        if (MotionGetState(this)) {
            field_0x416 = 0;
            field_0x417 = 0;
        }
    }
}
