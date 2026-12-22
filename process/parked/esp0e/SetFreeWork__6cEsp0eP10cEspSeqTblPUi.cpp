/* cEsp0e::SetFreeWork: best 97.14% [regs], not a late load. All 210 instructions in the right order; only 360.0f and 0.5f have
   changed places (game: 360 in $f5, 0.5 in $f4; ours the other way round), so 0.5f has the higher priority in the game.
   Tried (about 60 texts): the angle in one or two statements, / 2.0f, 0.5f as a variable, order of dir and ang, inline and local
   for the degrees (takes away the nops before div.s), order of the factors, a local for prm_vec[2].z, one ang vector.
   Next idea: a second use of 0.5f that leaves no instruction, or 360.0f living longer. */
int cEsp0e::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP0E_WORK* wk = &work;

    flag2 |= 8;
    wk->flag = 0;
    if (tbl->prm_vec[2].z != 0.0f) {
        Mtx m, rot;
        float ang_x, ang_y;

        wk->ang = tbl->prm_vec[2].z * PI * 2.0f / 360.0f * 0.5f;
        wk->dir.x = 0.0f;
        wk->dir.y = 0.0f;
        wk->dir.z = 1.0f;
        wk->ang = LIMIT_ANGLE(wk->ang);
        ang_x = tbl->prm_vec[2].x * PI * 2.0f / 360.0f;
        ang_y = tbl->prm_vec[2].y * PI * 2.0f / 360.0f;
        ang_x = LIMIT_ANGLE(ang_x);
        ang_y = LIMIT_ANGLE(ang_y);
        PSMTXRotRad(m, 'Y', ang_y);
        PSMTXRotRad(rot, 'X', ang_x);
        PSMTXConcat(m, rot, m);
        PSMTXMultVec(m, &wk->dir, &wk->dir);
        VECNormalize(&wk->dir, &wk->dir);
        wk->flag |= 1;
    }
    wk->range = 1.0f - tbl->prm_vec[0].x * 0.01f;
    if (wk->range > 1.0f) {
        wk->range = 1.0f;
    }
    wk->size_rate = tbl->prm_vec[0].y * 0.01f;
    wk->dist = tbl->prm_vec[0].z;
    if (tbl->prm_vec[1].x != 0.0f) {
        wk->field_0x4c = tbl->prm_vec[1].x;
        wk->flag |= 2;
    }
    wk->tbl = tbl;
    wk->seed = 0x12345678;
    if (parts_no != 0xFE && parent_time == 0) {
        parent_time = 0xFF;
    }
    core.field_0x00 |= 0x400;
    return 1;
}
