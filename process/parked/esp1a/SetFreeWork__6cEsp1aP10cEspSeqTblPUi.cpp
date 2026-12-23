/* Third attempt (2026-12-23): `parent` in front of `model = NULL` gives the game's order of the load and the two stores (still 98.41%). Left: the 1 of
   `return 1;` is placed beside that load by the first scheduling, so the load gets $v1. In the game it was behind the last three copies then, and only
   the second scheduling moved it up. `do { } while (0)` around the three copies gives all but this (98.95%, unnatural, one nop more).
   Tried: all 120 orders of the five assignments, the loop note at seven places, inline functions for the copies with and without
   a result, a result variable, a constant 1 set earlier. Look for: a reason for a block of its own for `return 1;` until the registers are given. */
/* Tried without effect: 15 shapes of the returns and the tail (a result variable, nesting, an inline setter, a pointer to the work);
 * `do {} while (0)` around the last three assignments gives 98.42%. The game loads pEffParentWorld before it stores the 0. */
/* cEsp1a::SetFreeWork: best 98.41% [order], 4 rows at the end: the game has lw v0, pEffParentWorld / sw / sw v0 / lwc1 /
   li v0, 1; ours puts li v0, 1 behind the lw, so the lw goes to v1. Not a late load: the same score without the alias rule.
   Tried: all 20 orders of the five last assignments, a pointer to prm_vec[0], wk declared late, the result of the
   second getPartsPtr kept.
   Next idea: another shape of the returns, for example one result variable or the work in an if. */
int cEsp1a::SetFreeWork(cEspSeqTbl* tbl, u32* seed)
{
    ESP1A_WORK* wk = &work;

    if (parent == pEffParentWorld || (parent_time != 0xFF && time < parent_time) || tbl->prm[0] >= model->parts_num) {
        return 0;
    }

    cParts* parts = model->getPartsPtr(tbl->prm[0]);
    float range = 1.0f;
    Vec line = { 0.0f, 0.01f, 0.0f };
    Vec add;
    Mtx inv;
    Vec line_ang;
    Mtx line_mat;
    Vec ofs;
    Mtx rot;
    float ang, len, min;

    pos.x = tbl->pos.x;
    pos.y = tbl->pos.y;
    pos.z = tbl->pos.z;
    PSMTXMultVec(parts->field_0x10, &line, &line);
    PSMTXInverse(parent->field_0x10, inv);
    PSMTXMultVec(inv, &line, &line);
    get_angle(line, line_ang.x, line_ang.y);
    line_ang.z = 0.0f;
    RotMatrix(line_mat, line_ang);
    ang = fRandSeed0_1(seed) * 2.0f * 3.1415927f;
    ofs.x = SINF(ang) * tbl->pos_rand.z * fRandSeed0_1(seed);
    ofs.y = COSF(ang) * tbl->pos_rand.z * fRandSeed0_1(seed);
    ofs.z = 0.0f;
    PSMTXMultVec(line_mat, &ofs, &ofs);
    PSVECAdd(&pos, &ofs, &pos);
    len = PSVECMag(&line);
    min = tbl->pos_rand.x / len;
    range -= min;
    range += tbl->pos_rand.y / len;
    PSVECScale(&line, &add, min + fRandSeed0_1(seed) * range);
    PSVECAdd(&pos, &add, &pos);
    PSMTXMultVec(parent->field_0x10, &pos, &pos);
    model->getPartsPtr(parts_no);
    low_RotMatrix(rot, model->ang);
    PSMTXMultVecSR(rot, &speed, &speed);
    PSMTXMultVecSR(rot, &accel, &accel);
    parent = pEffParentWorld;
    model = NULL;
    wk->width = tbl->prm_vec[0].x;
    wk->height = tbl->prm_vec[0].y;
    wk->near_ofs = tbl->prm_vec[0].z;
    return 1;
}
