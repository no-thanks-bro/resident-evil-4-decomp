/* cEsp15::SetFreeWork: late load of pG. Best 93.83% [order]; the game loads pG after the stores to the work, ours before them.
   Test with the compiler without the alias rule: MATCH, 81 of 81. Nothing else to do here. */
int cEsp15::SetFreeWork(cEspSeqTbl* tbl, u32* seed)
{
    ESP15_WORK* wk = &work;

    fade_start = tbl->prm[0] * 10;
    fade_end = tbl->prm[1] * 10;
    wk->fade = tbl->prm[2] / 100.0f;
    if (wk->fade > 1.0f) {
        wk->fade = 1.0f;
    }
    wk->fade = 1.0f - wk->fade;
    wk->stop_time = tbl->prm[3];
    wk->range = tbl->pos_rand.z;
    pos.x += wk->range * fRandSeed1_1(seed);
    pos.y += wk->range * fRandSeed1_1(seed);
    pos.z += wk->range * fRandSeed1_1(seed);
    wk->a = a;
    wk->floor = tbl->prm_vec[0].x;
    if (STA_CK(STATUS_FLAG_26)) {
        a = 0.0f;
        wk->stop_count = wk->stop_time;
    }
    return 1;
}
