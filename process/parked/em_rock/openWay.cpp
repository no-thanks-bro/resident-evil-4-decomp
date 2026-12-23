/* openWay (em_rock), parked at 96.09%, class order (the length is right, 128 instructions).
   Left: the 3 that is stored is loaded last before the loop, after the start value of the point's offset (here: before the loop's test),
   and the second test compares with the register that holds `type` (v0), not with the 3.
   Tried: both tests in one, nested, as a switch; 3 written everywhere (63.28%: one register for all); `state` outside the loop for the
   store only (84.38%), for the first or the second test too; `state` set inside the loop after the first test (76.56%); the store in every arm.
   Next: the late load looks like the second pass over the loop; look for a form where the 3 is only seen to be constant then.
   With it back, its declaration is static again. */
/* Where it has been, the enemies do not go any more. */
static void openWay(cEmRock* em)
{
    if (pG->emi == NULL) {
        return;
    }
    int state = 3;
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* point = &pG->emi->point[i];
        if (point->type != 3) {
            continue;
        }
        if (point->field_0x16 == state) {
            continue;
        }
        if (SQ_DIST_XZ(&point->pos, &em->pos) > 9000000.0f) {
            continue;
        }
        if (pG->room_no == 0x119) {
            if (point->field_0x16 == 0) {
                switch (point->kind) {
                case 0:
                    Flg_on(pG->room_flag, 0);
                    Flg_on(pG->room_flag, 3);
                    break;
                case 1:
                    Flg_on(pG->room_flag, 1);
                    Flg_on(pG->room_flag, 4);
                    break;
                case 2:
                    Flg_on(pG->room_flag, 2);
                    Flg_on(pG->room_flag, 5);
                    break;
                }
            } else {
                switch (point->kind) {
                case 0:
                    Flg_on(pG->room_flag, 0);
                    break;
                case 1:
                    Flg_on(pG->room_flag, 1);
                    break;
                case 2:
                    Flg_on(pG->room_flag, 2);
                    break;
                }
            }
        }
        point->field_0x16 = state;
    }
}
