/* EspEstSetSelect, 98.61% (72 of 71 instructions). Left: one `nop` in the slot of `if (mark == 1)`, where the game has the load behind it.
   Decided: the first two conditions are plain `return 0`; a result variable for the rest, 0 in the arm of is_gen; and a second variable
   `ok = 1; if (... != 1) ok = 0; ret = ok;` (gives `movn` on the register of the constant 1).
   Presumed cause of the nop: in ours the `ret = 0` of the last arm is moved into the slot of the branch for is_gen, in the game it is probably copied from the
   block of the second `return 0` (that one stays in the text), so for the compiler $v0 is in use behind `mark == 1` in ours.
   Next idea: a form in which the block of is_gen is joined with the second `return 0` and not the other way round.
   Tried without effect: about 340 forms (return, else arm or a result variable for each condition; switch; inline functions for the second half; `ret = 0` in
   front gives the slot, but then ret is in $a1: 91.55%). */
/* Makes one effect of a file. */
int EspEstSetSelect(u32 file, u8 id, u32 no, cEsp** esp, int mark)
{
    cEffectCore core;
    Mtx m;
    u32 seed;
    int ret;
    cEspSeqHead* head = EspGetEstAddr(file, id, 0);
    if (!head) {
        return 0;
    }
    if (no >= head->num) {
        return 0;
    }
    seed = 0x12345678;
    cEspSeqTbl* tbl = &head->tbl[no];
    if (!tbl->is_gen) {
        PSMTXIdentity(m);
        memset(&core, 0, sizeof(core));
        if (mark == 1) {
            core.field_0x00 |= 1;
        }
        int ok = 1;
        if (EspSeqSet(tbl, &core, &seed, NULL, &m, 0, 0.0f, esp, NULL, NULL) != 1) {
            ok = 0;
        }
        ret = ok;
    } else {
        ret = 0;
    }
    return ret;
}
