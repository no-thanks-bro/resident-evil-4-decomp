/* cEsp12::SetFreeWork: late load of pEffParentWorld behind the stores to field_0xd8 and flag2. Best 84.06% [order].
   Test with the compiler without the alias rule: MATCH, 69 of 69. Nothing else to do here. */
int cEsp12::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP12_WORK* wk = &work;
    Vec world;
    int i;

    if (tbl->prm[0] < 0 || tbl->prm[0] > 123) {
        return 0;
    }
    wk->num = tbl->prm[0] + 2;
    if (!Esp3f_Alloc(sizeof(Vec), wk->num, &wk->line, &core)) {
        return 0;
    }
    field_0xd8 = 1.0e8f;
    flag2 |= 2;
    if (parent == pEffParentWorld) {
        world = pos;
    } else {
        PSMTXMultVec(parent->field_0x10, &pos, &world);
    }
    for (i = wk->num - 1; i >= 0; i--) {
        *Esp3f_GetVecPtr(wk->line, i) = world;
    }
    return 1;
}
