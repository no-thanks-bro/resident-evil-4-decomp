/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 82.58% with the present one. */
/* 82.58%, code. The game keeps two registers with the constant 3 in the loop over the room's points: one for a compare of `type` or
   `kind` (int), one for the store `field_0x16 = 3` (byte). Ours has one: loop.c (combine_movables) joins a constant of a narrow mode with a
   wider one. Same as em10's Em10AimAngSet, Em10TurnSet, Em10JumpPointCk.
   Tried on Em2bHouseBreak and on a small copy of it: 28 forms of the loop (nested, continue, default, one store behind the switch, if chain,
   u8 variables) and 24 of the store (inline or member function with seven argument types, do/while (0) around it, enum, bit fields, volatile): always one register.
   Next: see process/leads.md, "one constant, two widths". */
void Em2bHouseRush(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    EMI_POINT* emi;
    float ang;
    int i;

    if (pG->emi == NULL) {
        return;
    }
    if (pG->room_no != 0x11E && pG->room_no != 0x50A) {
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
        if (SQ_DIST_XZ(&emi->pos, &em->pos) > 5500.0f * 5500.0f) {
            continue;
        }
        ang = GetXZAngle(&em->pos, &emi->pos);
        if (ABSF(Muku2(ang, GetXZAngle(&em->pos, &wk->goal), PI)) > RAD(45.0f)) {
            continue;
        }
        if (wk->goal_dist < 8000.0f * 8000.0f) {
            continue;
        }
        if (emi->field_0x16) {
            continue;
        }
        switch (emi->kind) {
        case 0:
            if (wk->stop_count >= 3) {
                RMF_ON(2);
                emi->field_0x16 = 3;
            }
            break;
        case 1:
            if (wk->stop_count >= 3) {
                RMF_ON(3);
                emi->field_0x16 = 3;
            }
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
