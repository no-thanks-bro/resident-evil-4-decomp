/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 97.17% with the present one. */
/* 97.17%, regs: `lw v1,pG; sll v0,i,6`, ours has v0 and v1 the other way round. It has the join of the two constants too:
   The game keeps two registers with the constant 3 in the loop over the room's points: one for a compare of `type` or
   `kind` (int), one for the store `field_0x16 = 3` (byte). Ours has one: loop.c (combine_movables) joins a constant of a narrow mode with a
   wider one. Same as em10's Em10AimAngSet, Em10TurnSet, Em10JumpPointCk.
   Tried on Em2bHouseBreak and on a small copy of it: 28 forms of the loop (nested, continue, default, one store behind the switch, if chain,
   u8 variables) and 24 of the store (inline or member function with seven argument types, do/while (0) around it, enum, bit fields, volatile): always one register.
   Next: see process/leads.md, "one constant, two widths". */
int Em2bTreeHitHouse(cEm2b* em)
{
    cEmTree* tree = em->wk.tree;
    EMI_POINT* emi;
    Vec pos0;
    Vec pos1;
    float dist;
    float ang;
    int hit;
    int i;

    if (tree == NULL) {
        return 0;
    }
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 8000.0f;
    pos1.z = 0.0f;
    PSMTXMultVec(tree->field_0x10, &pos0, &pos0);
    PSMTXMultVec(tree->field_0x10, &pos1, &pos1);
    dist = SQ_DIST(&pos0, &pos1);
    if (dist < 100.0f * 100.0f) {
        return 0;
    }
    ang = GetXZAngle(&pos0, &pos1);
    hit = 0;
    if (pG->emi == NULL) {
        return 0;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 3) {
            continue;
        }
        if (emi->field_0x16 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&emi->pos, &pos0) > dist) {
            continue;
        }
        if (ABSF(Muku(&pos0, &emi->pos, ang, PI)) > RAD(22.5f)) {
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
        }
        emi->field_0x16 = 3;
        hit = 1;
    }
    return hit;
}
