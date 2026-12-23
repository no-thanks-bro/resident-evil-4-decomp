/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 89.70% with the present one. */
/* 89.70%, code. The game keeps two registers with the constant 3 in the loop over the room's points: one for a compare of `type` or
   `kind` (int), one for the store `field_0x16 = 3` (byte). Ours has one: loop.c (combine_movables) joins a constant of a narrow mode with a
   wider one. Same as em10's Em10AimAngSet, Em10TurnSet, Em10JumpPointCk.
   Tried on Em2bHouseBreak and on a small copy of it: 28 forms of the loop (nested, continue, default, one store behind the switch, if chain,
   u8 variables) and 24 of the store (inline or member function with seven argument types, do/while (0) around it, enum, bit fields, volatile): always one register.
   Next: see process/leads.md, "one constant, two widths". */
void Em2bPlHouseBreak(cPlayer* pl)
{
    EMI_POINT* emi;
    int i;

    if (pG->emi == NULL) {
        return;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 3) {
            continue;
        }
        if (emi->field_0x16 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&emi->pos, &pl->pos) > 3000.0f * 3000.0f) {
            continue;
        }
        if (pG->room_no == 0x119) {
            if (emi->field_0x16 == 0) {
                switch (emi->kind) {
                case 0:
                    RMF_ON(0);
                    RMF_ON(3);
                    break;
                case 1:
                    RMF_ON(1);
                    RMF_ON(4);
                    break;
                case 2:
                    RMF_ON(2);
                    RMF_ON(5);
                    break;
                }
            } else {
                switch (emi->kind) {
                case 0:
                    RMF_ON(0);
                    break;
                case 1:
                    RMF_ON(1);
                    break;
                case 2:
                    RMF_ON(2);
                    break;
                }
            }
            emi->field_0x16 = 3;
        }
        if ((pG->room_no == 0x11E || pG->room_no == 0x50A) && emi->field_0x16 == 0) {
            switch (emi->kind) {
            case 0:
                RMF_ON(2);
                emi->field_0x16 = 3;
                break;
            case 1:
                RMF_ON(3);
                emi->field_0x16 = 3;
                break;
            case 2:
                RMF_ON(0);
                emi->field_0x16 = 3;
                break;
            case 3:
                RMF_ON(1);
                emi->field_0x16 = 3;
                break;
            }
        }
    }
}
