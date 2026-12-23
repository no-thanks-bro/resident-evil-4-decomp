/* 94.42% [code], 231 of 233 instructions. Left: the original has two registers for `cMes.getMes(0)` in the loop
   (`addiu $s7, cMes+4; daddu $s6, $s7, $zero`, one for each of the last two messages) and loads `pSys` each time;
   ours has one register for both and moves `pSys` out of the loop. loop.c joins the two addresses in ours.
   Tried: the message as macro, as inline function (this is better: the 0x150 stays in the loop) and as every mixture
   of both, inline functions for the flags, for the steps and for the end of the camera object, `do`/`for`/`while (1)`,
   the flag number in a variable. Also
   without effect: `do { } while (0)` around the messages, the body of the loop or of `case 1` as an inline function,
   a pointer or `y` in a variable, a parameter for the number of lines or for two lines.
   Seen: both differences are one: `combine_movables` of loop.c joins nothing here in the original (then `pSys` alone
   is not worth moving). It skips registers that are set twice or also used outside the loop. Next idea: a source form
   in which the address lives in such a register.
   Third session, from the dump of the loop pass (`x.i.loop`): `pSys` is moved out of the loop in the original too, it only finds no saved register there,
   because the address of the message takes two. So there is one cause: the pointers of the third and fourth message are not joined. The address is
   compared by its value (REG_EQUAL), so another way to write it (`&cMes.mes[0]`, `cMes.mes + no`, a getter with a test, macro or inline, 80 mixtures)
   changes nothing. Left: both pointers are used outside the loop as well, or each is set twice in a row. More insns in the loop change nothing.
   The new compiler rule (constants of two widths) changes nothing either.
   Fourth session, no effect: each message at another loop depth (all 15 choices), `switch` or index `pG->field_0x7eea` for the last one;
   the third or fourth message in both arms of an `if` is not joined again. */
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
        case 1:
            setMes(work->room.start_mes, 0x20);
            if (!Flg_ck(pSys->field_0x04, extFlagTbl[work->stage])) {
                setMes(work->room.extra_mes, 0x20);
            } else {
                MercSysSaveWork save;

                MercSysGetSaveWork(&save);
                if (!Flg_ck(pSys->field_0x04, SYS_FLAG_COMPLETE)) {
                    setMes(work->room.all_extra_mes, 0x20);
                }
            }
            if (pG->pl_type == 4) {
                setMes(work->room.player_mes[4], 0x20);
            }
            step->r_no++;
            break;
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
