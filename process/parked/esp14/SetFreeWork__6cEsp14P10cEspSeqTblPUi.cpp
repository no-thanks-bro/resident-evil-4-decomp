/* cEsp14::SetFreeWork: best 93.65% [code] +nop with this text; the only difference is the third ABSF.
   Original: lwc1 f1; mtc1 zero, f2; abs.s f0, f1; c.eq. Ours: lwc1 f0; abs.s f1, f0; mtc1 zero, f2; nop; c.eq.
   MATCH when the third call is the same helper without `volatile` (asm("abs.s %0, %1" : "=&f"(x) : "f"(x))), so that the
   scheduler can put the constant in front of it; the first three calls (x, z) need the volatile one. That text is a seventh
   helper and not allowed. Tried without a match: fabsf for one or both, 0.0f on the left, a variable for 0, an inline
   compare, a macro, == with &&, `> 0`, separate ifs.
   Next idea: a form with ABSF alone in which the 0 is computed between the load and the abs.s; the same place in
   another function would show it. */
int cEsp14::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP14_WORK* wk = &work;

    wk->rate = tbl->prm[0] * 0.05f + 0.25f;
    wk->height = height;
    wk->pos.x = tbl->prm_vec[0].x;
    wk->pos.y = tbl->prm_vec[0].y;
    wk->pos.z = tbl->prm_vec[0].z;
    wk->size.x = tbl->prm_vec[1].x;
    wk->size.y = tbl->prm_vec[1].y;
    wk->size.z = tbl->prm_vec[1].z;
    if (ABSF(tbl->prm_vec[0].x) < ABSF(tbl->prm_vec[1].x) || ABSF(tbl->prm_vec[0].z) < ABSF(tbl->prm_vec[1].z) ||
        ABSF(tbl->prm_vec[0].y) != 0.0f || ABSF(tbl->prm_vec[1].y) != 0.0f) {
        return 0;
    }
    flag |= 1;
    return 1;
}
