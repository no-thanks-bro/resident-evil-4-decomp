/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); em10 95.42% with the present one. */
/* em40: MATCH. em10: 95.42%, flow. As Em10AimAngSet. */

/* The same for a corner he already stands at. */
bool Em10TurnSet(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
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
            case 0:
                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 1000.0f * 1000.0f) {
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
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            case 1:
                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 1000.0f * 1000.0f) {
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
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                return true;
            case 2:
                if (wk->wep_type != 8) {
                    break;
                }
                dis = SQ_DIST(&emi->pos, &em->pos);
                if (dis > 1000.0f * 1000.0f) {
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
