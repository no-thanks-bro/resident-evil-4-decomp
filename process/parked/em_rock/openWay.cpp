/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 63.28%, 96.09% with the 3 of the store in a variable with the present one. */
/* Where it has been, the enemies do not go any more. */
void openWay(cEmRock* em)
{
    if (pG->emi == NULL) {
        return;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* point = &pG->emi->point[i];
        if (point->type != 3) {
            continue;
        }
        if (point->field_0x16 == 3) {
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
        point->field_0x16 = 3;
    }
}
