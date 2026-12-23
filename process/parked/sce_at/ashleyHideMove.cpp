/* 64.36%: the switch stands behind the loop in the game, here inside it. Next: leave the loop with break and switch afterwards. */
/* Ashley comes out of the place where she hides, when the player whistles */
static void ashleyHideMove()
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 18) {
            continue;
        }
        if (at->hide.step == 0) {
            continue;
        }
        switch (at->hide.step) {
        case 1:
            if (SubCharGetStatus() & 0x8000000) {
                if (at->hide.func) {
                    SceKill((void* (*)(void*))at->hide.func);
                    SceExec(20, at->hide.func, NULL, 0, (SCE_PRIORITY)2, NULL);
                }
                at->hide.step++;
                pSceAtSys->field_0x98 = 1;
            }
            break;
        case 2:
            if (PlSetWhistle()) {
                at->hide.step++;
                KeyStop(0x540EFCF1000ULL);
                hide_time = 25;
            }
            break;
        case 3:
            if (hide_time == 0) {
                SCE_TASK* task = NULL;
                if (at->hide.func) {
                    SceKill((void* (*)(void*))at->hide.func);
                    task = SceExec(20, at->hide.func, (void*)1, 0, (SCE_PRIORITY)2, NULL);
                }
                Flg_off(pG->stop_flag, 0);
                SubCharCtrlHide(pPL->pos, 0);
                if (at->hide.cut_no) {
                    SceUpCutStart();
                    Flg_off(pG->disp_flag, 2);
                    pSUB->setNoSuspend(1);
                    Flg_off(pG->stop_flag, 19);
                    if (task) {
                        task->task->attr |= 2;
                    }
                    CamCtrl.CutCall(at->hide.cut_no - 1);
                    at->hide.step++;
                } else {
                    at->hide.step = 0;
                    pSceAtSys->field_0x98 = 0;
                }
            }
            hide_time--;
            break;
        case 4:
            if (CamCtrl.IsMotionEnd() == 1) {
                pSUB->setNoSuspend(0);
                SceUpCutEnd();
                CamCtrl.Comeback(0);
                at->hide.step = 0;
                pSceAtSys->field_0x98 = 0;
            }
            break;
        }
        break;
    }
}
