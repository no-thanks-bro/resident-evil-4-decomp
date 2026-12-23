/* ClothAtSet: 98.74% (one lwc1 is missing) with the allowed text of ABSF; a MATCH, all 239 instructions, when the asm of
   ABSF has "memory" as a clobber (see ABSF in leads.md).
   The empty test in the middle is in the game (three loads and a compare whose result nobody uses). */
/* Works out where the balls and sticks of a model are now. */
CLOTH_AT_WORK* ClothAtSet(cEm* em, CLOTH_AT* at, u32 num)
{
    if (at == NULL || num == 0 || em == NULL) {
        return NULL;
    }
    CLOTH_AT_WORK* wk = (CLOTH_AT_WORK*)SCRATCH_PAD;
    CLOTH_AT_POS* p = wk->buf;
    wk->num = num;
    wk->at = p;
    for (u32 i = 0; i < num; i++, at++, p++) {
        Vec pos;
        Vec end;
        Vec center;
        Vec x;
        Vec y;
        Vec z;
        u8 no = at->parts1;
        f32 rate = at->ratio;
        cParts* parts = em->getPartsPtr(at->parts0);
        cParts* parts2 = em->getPartsPtr(no);
        PSMTXMultVec(parts->field_0x10, &at->ofs, &pos);
        PSMTXMultVec(parts2->field_0x10, &at->ofs1, &end);
        if (pos.x == end.x && pos.y == end.y && pos.z == end.z) {
        }
        switch (at->type) {
        case 0:
        default:
            {
                p->type = 0;
                PosToPos(&end, &pos, &center, rate);
                p->pos = center;
                p->radius = at->radius;
            }
            break;
        case 1:
            {
                p->type = 1;
                p->radius = at->radius;
                p->pos = pos;
                p->end = end;
                p->length = GetDistance3(&pos, &end);
                PSVECSubtract(&end, &pos, &y);
                x.x = ABSF(y.x);
                x.z = ABSF(y.z);
                if (x.x < x.z) {
                    z.x = 1.0f;
                    z.y = 0.0f;
                    z.z = 0.0f;
                } else {
                    z.x = 0.0f;
                    z.y = 0.0f;
                    z.z = 1.0f;
                }
                PSVECCrossProduct(&y, &z, &x);
                PSVECCrossProduct(&x, &y, &z);
                VECNormalize(&x, &x);
                VECNormalize(&y, &y);
                VECNormalize(&z, &z);
                p->mtx[0][0] = x.x;
                p->mtx[0][1] = x.y;
                p->mtx[0][2] = x.z;
                p->mtx[1][0] = y.x;
                p->mtx[1][1] = y.y;
                p->mtx[1][2] = y.z;
                p->mtx[2][0] = z.x;
                p->mtx[2][1] = z.y;
                p->mtx[2][2] = z.z;
                TransMatrix(p->mtx, pos);
                PSMTXInverse(p->mtx, p->inverse);
            }
            break;
        }
    }
    return wk;
}
