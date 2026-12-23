/* Tried without effect: about 90 forms (early return or nested, times the forms of the tail). Missing: the `return 0` of
 * `no >= head->num` stays a block of its own, is_gen goes straight to the end, and the tail is `ret = 1; if (x != 1) ret = 0`
 * (movn on the register of the constant 1). */
/* EspEstSetSelect, 94.44%. Left: the `return 0` of `no >= num` is a block of its own in the game (`bnez; b`), and `is_gen` goes straight to
   the end with 0 in the slot of the branch. 91.55% with one `ret` for all ways, there the length is right (71 instructions). */
/* Makes one effect of a file. */
int EspEstSetSelect(u32 file, u8 id, u32 no, cEsp** esp, int mark)
{
    cEffectCore core;
    Mtx m;
    u32 seed;
    cEspSeqTbl* tbl;
    cEspSeqHead* head = EspGetEstAddr(file, id, 0);

    if (!head || no >= head->num) {
        return 0;
    }
    seed = 0x12345678;
    tbl = &head->tbl[no];
    if (tbl->is_gen) {
        return 0;
    }
    PSMTXIdentity(m);
    memset(&core, 0, sizeof(core));
    if (mark == 1) {
        core.field_0x00 |= 1;
    }
    if (EspSeqSet(tbl, &core, &seed, NULL, &m, 0, 0.0f, esp, NULL, NULL) != 1) {
        return 0;
    }
    return 1;
}

