/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); em10 96.50% with the present one. */
/* em40: MATCH. em10: 96.50%, flow. The game keeps `li 1` of `type != 1` inside the loop and takes the registers of the first
   address the other way round. The same in Em10TurnSet and Em10JumpPointCk, all three with `switch (emi->kind)` in the loop; the loops
   without it (Em10HidePointSet, Em10AreaOutCk, Em10RouteAngSet) match in this form.
   Tried without any change: an outer `switch (emi->type)`, `int i`, other forms of the address, `emi` declared outside, ABSF without volatile. */

/* Looks for a corner of the room from which he can aim at the player. */
bool Em10AimAngSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;
    float dis;
    float ang;
    float ang_abs;

    if (!pG->emi) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* emi = &pG->emi->point[i];
        switch (emi->type) {
        case 1:
            switch (emi->kind) {
            case 0: {
                static Vec ofs = { 2000.0f, 0.0f, 0.0f };

                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 2500.0f * 2500.0f) {
                    break;
                }
                if (dis < 1500.0f * 1500.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                PSMTXRotRad(mat, 'y', emi->ang);
                TransMatrix(mat, emi->pos);
                PSMTXMultVec(mat, &ofs, &pos);
                dis = SQ_DIST(&pos, &em->pos);
                if (dis > 1200.0f * 1200.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x17;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                return true;
            }
            case 1: {
                static Vec ofs = { -2000.0f, 0.0f, 0.0f };

                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 2500.0f * 2500.0f) {
                    break;
                }
                if (dis < 1500.0f * 1500.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                PSMTXRotRad(mat, 'y', emi->ang);
                TransMatrix(mat, emi->pos);
                PSMTXMultVec(mat, &ofs, &pos);
                dis = SQ_DIST(&pos, &em->pos);
                if (dis > 1200.0f * 1200.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x17;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            case 2:
                if (wk->wep_type != 8) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 1500.0f * 1500.0f) {
                    break;
                }
                ang = Muku(&emi->pos, &pPL->pos, emi->ang, PI);
                ang_abs = ABSF(ang);
                if (ang_abs > RAD(60.0f)) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &pPL->pos);
                if (dis < 5000.0f * 5000.0f) {
                    break;
                }
                em->ang.y = emi->ang;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            default:
                break;
            }
        }
    }
    return false;
}
