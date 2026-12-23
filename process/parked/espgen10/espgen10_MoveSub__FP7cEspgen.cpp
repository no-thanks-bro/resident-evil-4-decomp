/* espgen10_MoveSub: 98.73% [regs], 157 of 157 instructions; only $v0 and $v1 are exchanged where the time is compared at the end of the loop.
   Tried: while / do while, both orders of the comparison, a break, five forms of the last argument (three of them give the right code). */
static inline bool isPosGiven(ESPGEN10_WORK* wk) { if (wk->flag & 2) { return true; } return false; }
void espgen10_MoveSub(cEspgen* gen)
{
    ESPGEN10_WORK* wk = (ESPGEN10_WORK*)gen->work;
    cEspSeqHead* head = wk->head;
    cEspSeqTbl* tbl = &head->tbl[wk->no];
    cModel* model = wk->model;

    if (model && (!model->isAlive() || model->field_0x114 != wk->model_no)) {
        PushEspgen(gen);
        return;
    }
    if ((wk->parts_no >= 0xF8 && wk->parts_no <= 0xFD) || wk->parts_no == 0xFF) {
        PushEspgen(gen);
        return;
    }
    if (wk->parts_no == 0xFE) {
        RotMatrix(wk->mat, wk->ang);
        wk->mat[3][0] = wk->pos.x;
        wk->mat[3][1] = wk->pos.y;
        wk->mat[3][2] = wk->pos.z;
    } else {
        if (wk->model == NULL) {
            PushEspgen(gen);
            return;
        }
        if (!(wk->flag & 1)) {
            if (wk->parts_no >= model->parts_num) {
                PushEspgen(gen);
                return;
            }
            cParts* parts = model->getPartsPtr(wk->parts_no);
            Vec pos, ang;
            PSVECAdd(&wk->ang, &model->ang, &ang);
            RotMatrix(wk->mat, ang);
            PSMTXMultVecSR(wk->mat, &wk->pos, &pos);
            wk->mat[3][0] = parts->field_0x10[3][0] + pos.x;
            wk->mat[3][1] = parts->field_0x10[3][1] + pos.y;
            wk->mat[3][2] = parts->field_0x10[3][2] + pos.z;
            if (!(head->flag & 1)) {
                wk->flag |= 1;
            }
        }
    }
    if (tbl->start < wk->time) {
        PushEspgen(gen);
        return;
    }
    if (tbl->start == wk->time) {
        do {
            if (!EspgenDataSet(head, wk->no, &gen->core, &wk->seed, wk->model, wk->parts_no, &wk->mat, &wk->pos, &wk->ang, wk->pControl,
                               isPosGiven(wk))) {
                return;
            }
            wk->no++;
            if (wk->no >= head->num) {
                PushEspgen(gen);
                break;
            }
            tbl++;
        } while (wk->time == tbl->start);
    }
    wk->time++;
}
