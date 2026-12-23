/* 97.00% [code], 232 of 233 instructions. The two registers for `cMes.getMes(0)` are solved (`getMes` checks its number, include/mes.h), the order of
   `extFlagTbl` and `pSys` too (`u32 ext_flag = ...` first, as in MercSysResultInit). ONE thing is left: ours keeps the upper half of the address of `pSys`
   in `$fp` over the loop, the original loads it at each of its two uses and gives `$fp` to `CamCtrl`.
   Proof that nothing else is missing: with the second read of `pSys` taken away all other instructions and registers are right.
   So in the original loop.c does not move `pSys` out, or does not join its two uses. From the dump (`cc1plus -dL`): the loop has 188 insns, the two uses joined
   weigh T * 2 * 2 with T = 52 (64, less 3 for each of the four moved before it). It stays inside if the loop has 209 insns when loop.c looks, or 197 and one more
   constant moved before `pSys`, or two more moved before it, or if the second use is not joined (register set twice, or used outside of the loop).
   Not the priority: one more use of `CamCtrl` puts it in front of the two message pointers (`$s6`, not `$fp`).
   Insns that leave no code: `int y = 0; y = mesBottom();` +1 per message, `s16` for y +2 (201 is the most reached with the right code), bool function for the flags +2.
   No effect: 150 forms of setMes, of the flag tests, of the camera lines, macro or function for each message, `do { } while (0)` around the flag tests or
   the messages 2 to 4 (around the first one the code changes), another body of getMes, getLineSpace / getHeight of MessageControl.
   Camera lines written in both branches of `if (obj)`: 233 instructions and `pSys` right, but `obj` has one use too many (91%).
   `tools/permute.py`, a few minutes: nothing. */
int MercSysMoveStart(MercSysWork* work)
{
    if (work == NULL) {
        return 0;
    }
    MERC_STEP* step = &work->start_step;
    cObj* obj = work->camera_obj;

    memset(step, 0, sizeof(MERC_STEP));
    SceSleep(2);
    SceEventStart(true);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    Cckpt.startCountDown(start_min, start_sec, start_csec);
    Cckpt.getCountDown()->frameOut();
    work->start_step.active = 1;
    while (step->active) {
        switch (step->r_no) {
        case 0:
            if (obj) {
                MotionSetCore(obj, &obj->motion, work->room.camera_motion, NULL, 0, 0x200, 0);
            }
            step->r_no++;
            break;
        case 1: {
            setMes(work->room.start_mes, 0x20);
            u32 ext_flag = extFlagTbl[work->stage];
            if (!Flg_ck(pSys->extra_flag, ext_flag)) {
                setMes(work->room.extra_mes, 0x20);
            } else {
                MercSysSaveWork save;

                MercSysGetSaveWork(&save);
                if (!Flg_ck(pSys->extra_flag, SYS_FLAG_COMPLETE)) {
                    setMes(work->room.all_extra_mes, 0x20);
                }
            }
            if (pG->pl_type == 4) {
                setMes(work->room.player_mes[4], 0x20);
            }
            step->r_no++;
            break;
        }
        case 2:
            MotionClear(obj, 0);
            ObjMgr.destroy(obj);
            CamCtrl.clearAttachCamera();
            CamCtrl.flag &= ~8;
            step->active = 0;
            break;
        }
        mercId.id_sys.move();
        mercId.id_sys.trans();
        SceSleep(1);
    }
    pPL->setNoSuspend(0);
    pPL->endEvent(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    return 1;
}
