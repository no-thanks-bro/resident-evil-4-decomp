/* 96.21% [flow], same length. Left: the original has `addiu $v0, $s2, 0x3C; daddu $s1, $v0, $zero; sltu $v0, $v0, $s0`,
   ours `addiu $s1, $s2, 0x3C; sltu $v0, $s1, $s0`: the address of the last table entry stands in two variables there.
   Tried: `top` as a variable of its own, set before or in the loop, `tag = top` and the other way round, u32 and pointer,
   the comparison in an inline member or free function, `for` against `while`, the next address in its own variable.
   Seen: with an inline function that uses the global `ActBtn` in place of `this` the two registers appear (but the
   address is then built from the symbol). Next idea: an inline function that returns the next entry of the table.
   Needs sce_at.h, sce_sys.h.
   Also without effect: the test and the first address in inline functions with the table, the end or the count as parameters, `>=` the end of the
   table, the address as number, the operands exchanged, `for`, the table through `this`. */
void cActionButton::move()
{
    Cckpt.action_button.btn = 0;
    active = 0;
    if (SPF_CK(STOP_FLAG_17) || STA_CK(STATUS_FLAG_0B) || stop) {
        init();
        return;
    }
    u32* tag = &ot[OT_NUM - 1];
    while (*tag != OT_END) {
        tag = (u32*)*tag;
        if (tag > &ot[OT_NUM - 1]) {
            ACT_WORK* wk = (ACT_WORK*)tag;
            if (wk->flag & ACT_FLAG_OFF) {
                break;
            }
            if (checkPLStatus(wk)) {
                active = 1;
                if (!DPF_CK(DISP_FLAG_13) && !(wk->flag & ACT_FLAG_NO_DISP)) {
                    disp(wk);
                }
                if (checkButton(wk) == true && wk->func) {
                    u8 level = 1;
                    if (wk->flag & ACT_FLAG_TASK_LEVEL) {
                        level = 2;
                    }
                    switch (wk->func_type) {
                    case ACTION_FUNC_TYPE_CALL:
                        ((void (*)(void*, void*))wk->func)(wk->arg, wk->model);
                        break;
                    case ACTION_FUNC_TYPE_TASK:
                        SceExec(20, wk->func, wk->arg, level, (SCE_PRIORITY)wk->prio, wk->model);
                        break;
                    case ACTION_FUNC_TYPE_SCE_AT: {
                        SCE_AT_DATA* at = (SCE_AT_DATA*)wk->arg;
                        SceAtSetExecFlg(at->id);
                        ((void (*)(void*, void*))wk->func)(wk->arg, wk->model);
                        if (at->hit_type & 0x80) {
                            SceAtSetEnable(at->id, false);
                        }
                        break;
                    }
                    }
                }
                break;
            }
        }
    }
    init();
}

