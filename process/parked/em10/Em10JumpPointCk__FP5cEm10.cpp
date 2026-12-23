/* em40: MATCH. em10: 83.84%, flow. The game reads pG->emi again in front of the inner loop, ours keeps it. As Em10AimAngSet. */

/* Near the lower end of a way: the target is its upper end. */
void Em10JumpPointCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float dy;
    float dis;
    int no = -1; /* never used */
    u32 i;
    u32 j;

    if (!pG->emi) {
        return;
    }
    for (i = 0; i < pG->emi->num; i++) {
        EMI_POINT* emi = &pG->emi->point[i];
        if (emi->type != 5) {
            continue;
        }
        switch (emi->kind) {
        case 0:
        default:
            break;
        case 1:
            dis = SQ_DIST_XZ(&em->pos, &emi->pos);
            dy = em->pos.y - emi->pos.y;
            dy = ABSF(dy);
            if (dis < 4000.0f * 4000.0f && dy < 1000.0f) {
                for (j = 0; j < pG->emi->num; j++) {
                    EMI_POINT* emi2 = &pG->emi->point[j];
                    if (emi2->type != 5) {
                        continue;
                    }
                    if (emi2->kind != 0) {
                        continue;
                    }
                    if (emi2->field_0x16 != emi->field_0x16) {
                        continue;
                    }
                    wk->field_0x30 = emi2->pos;
                    return;
                }
            }
            break;
        }
    }
}
