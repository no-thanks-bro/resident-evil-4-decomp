/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 98.46% with the present one. */
/* 98.46% [code], 387 of 389. Left: the game loads the constants 1 and 2 again for the compares of `switch (p->kind)` and keeps 1 and 2 for
   `r_no[..] = 1` and `dmg_info.time = 2` in saved registers of their own; ours uses the saved registers for the compares too.
   Reason (loop.c, combine_movables, seen in the dump of -dL): the constants of the switch (32 bit) come first in the loop, the ones for the
   byte stores are later and narrower, so they join. In the game they did not: the byte constants came first in the loop, or are used
   behind it as well, or are wider than 32 bit.
   Tried, all the same score: kind as int, u8, s16, s64, enum, a variable outside; setRno(); bool / u8 for `first` and `found`; default:;
   continue for break; nested ifs; while with i++. Worse: goto loop, while (1), do .. while, case 2 first, one common end, dmg_info.set(). */
int Em39WarpCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pl_pos;
    Vec target;

    if (pG->emi == NULL) {
        return 0;
    }
    if (pPL->pos.y < -1000.0f) {
        return 0;
    }
    if (pPL->pos.x > 20000.0f) {
        return 0;
    }
    pl_pos = pPL->pos;
    pl_pos.y += 1500.0f;
    GetPlPos(&target, 20.0f, NULL);
    int first = 1;
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 14) {
            continue;
        }
        if (wk->field_0xa8c == i) {
            continue;
        }
        if (wk->field_0xa8c != 0xFFFFFFFF && first) {
            EMI_POINT* old = &pG->emi->point[wk->field_0xa8c];
            if (old->kind == p->kind && old->field_0x17 == p->field_0x17) {
                continue;
            }
        }
        switch (p->kind) {
        case 0:
            if (p->field_0x16 != 0) {
                break;
            }
            if (!Em39PointCk_03(em, p->kind, 1, p->field_0x17)) {
                break;
            }
            wk->field_0x7f8 = 0;
            wk->point = p;
            em->dmg_info.time = 2;
            em->atari_info.off();
            em->setPos(p->pos);
            em->pos = p->pos;
            em->old_pos = em->pos;
            em->ang.y = GetXZAngle(&em->pos, &pPL->pos);
            wk->field_0x7e0 = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            wk->field_0xa8c = i;
            wk->field_0x7de = 0;
            wk->flag |= 0x800;
            wk->flag &= ~0x2000;
            return 1;
        case 1: {
            if (p->field_0x16 != 0) {
                break;
            }
            if (!Em39PointCk_03(em, p->kind, 1, p->field_0x17)) {
                break;
            }
            if (ABSF(Muku(&pPL->pos, &p->pos, pPL->ang.y, PI)) > RAD(45.0f)) {
                break;
            }
            int found = 0;
            for (u32 j = i + 1; j < pG->emi->num; j++) {
                EMI_POINT* q = &pG->emi->point[j];
                if (q->type != 14) {
                    continue;
                }
                if (q->kind != p->kind) {
                    continue;
                }
                if (q->field_0x16 != p->field_0x16) {
                    continue;
                }
                if (q->field_0x17 != p->field_0x17) {
                    continue;
                }
                found = 1;
                break;
            }
            if (found && Rnd() % 10 >= 4) {
                first = 0;
                wk->field_0xa8c = i;
                break;
            }
            wk->field_0x7f8 = 0;
            wk->point = p;
            em->dmg_info.time = 2;
            em->atari_info.off();
            em->setPos(p->pos);
            em->pos = p->pos;
            em->old_pos = em->pos;
            em->ang.y = p->ang + PI;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            wk->field_0x7e0 = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            wk->field_0xa8c = i;
            wk->flag |= 0x800;
            wk->flag &= ~0x2000;
            wk->field_0x7de = 0;
            return 1;
        }
        case 2:
            if (p->field_0x16 != 0) {
                break;
            }
            if (!Em39PointCk_03(em, p->kind, 1, p->field_0x17)) {
                break;
            }
            wk->field_0x7f8 = 0;
            wk->point = NULL;
            em->dmg_info.time = 2;
            em->atari_info.off();
            em->setPos(p->pos);
            em->pos = p->pos;
            em->old_pos = em->pos;
            em->ang.y = p->ang;
            wk->field_0x7e0 = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->field_0xa8c = i;
            wk->flag |= 0x800;
            wk->flag &= ~0x2000;
            wk->field_0x7de = 0;
            return 1;
        }
    }
    return 0;
}
