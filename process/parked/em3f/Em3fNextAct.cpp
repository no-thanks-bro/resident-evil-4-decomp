/* em3f: Em3fNextAct, 0x7088, 556 bytes. Best 91.37%: the same 139 instructions, two registers
   swapped (wk and ret: the game has wk in $s1 and ret in $s2, ours the other way round).
   Class: register allocation. Tried, 40 forms: order of the declarations, ret from the top, ret
   returned, ret in the earlier tests, wk later, em->wk in place of wk, one variable for the mode, a
   ternary, early returns, if instead of the switch. ret = 0 before the last part and return ret
   at the end gives the right registers, but two moves too many (95%).
   Next idea: something that makes ret live longer or have one use less without an instruction. */
/* What it does next while it stands or walks. 1 = something else than that. */
int Em3fNextAct(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int ret;

    if (Em3fJumpUpCk(em) == 1) {
        return 1;
    }
    if (Em3fWallCk(em) == 1) {
        return Em3fSetMode(em, 8, 0);
    }
    if (Em3fJumpDownCk(em) == 1) {
        return 1;
    }
    ret = Em3fBehindCk(em);
    if (ret == 1) {
        return 1;
    }
    if (Em3fAtkWaitCk(em) == 1) {
        ret = Em3fAttackCk(em);
    }
    if (ret == 1) {
        Em3fAtkGaugeClear(em);
        Em3fAtkWaitSet(em);
        Em3fRangeRnd(em);
        return 1;
    }
    if (wk->atk_wait > 0.0f) {
        Em3fSetMode(em, 1, 0);
    } else if (Em3fHeightCk(em, 4) == 1 && wk->pl_ang_abs < RAD(70.0f) && (wk->flag & 1)) {
        switch (wk->range) {
        case 0:
            if (wk->pl_len <= 2100.0f) {
                Em3fSetMode(em, 1, 0);
            } else {
                Em3fSetMode(em, 4, 0);
            }
            break;
        case 1:
            if (wk->pl_len <= 4000.0f) {
                Em3fSetMode(em, 1, 0);
            } else {
                Em3fSetMode(em, 4, 0);
            }
            break;
        case 2:
            if (wk->pl_len <= 7000.0f) {
                Em3fSetMode(em, 1, 0);
            } else {
                Em3fSetMode(em, 4, 0);
            }
            break;
        }
    } else {
        Em3fSetMode(em, 4, 0);
    }
    return 0;
}
