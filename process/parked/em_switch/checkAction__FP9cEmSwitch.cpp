/* checkAction__FP9cEmSwitch: 75.83% with the ABSF of vu0math.h, 78.15% when its asm is not `volatile` (as r1_beetle of em_hit). Then one
   difference is left, the rest follows from it: the game loads pPL again for the first Muku, ours still has it from the distance.
   Without effect: a local copy of pPL, `pPL.p`, the comparison turned round, a variable for the angle. */
/* The player stands in front of it and looks at it: the button is shown. */
static void checkAction(cEmSwitch* em)
{
    EM_SWITCH_WORK* wk = &em->wk;
    float x, z;

    if (wk->act_button == 0) {
        return;
    }
    if (wk->status == 0) {
        return;
    }
    x = em->pos.x - pPL->pos.x;
    z = em->pos.z - pPL->pos.z;
    if (x * x + z * z > wk->dist * wk->dist) {
        return;
    }
    if (ABSF(em->pos.y - (pPL->pos.y + 1000.0f)) > 1000.0f) {
        return;
    }
    if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > PI / 4) {
        return;
    }
    if (em->field_0x11d != 1) {
        if (ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI)) > PI / 2) {
            return;
        }
    }
    if (wk->status == 2) {
        ActBtn.set((ACTION_TYPE)0x14, (SCE_PRIORITY)5, (void*)openAct, em, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    }
    if (wk->status == 1 && wk->mode != 1) {
        ActBtn.set((ACTION_TYPE)0x14, (SCE_PRIORITY)5, (void*)closeAct, em, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    }
}
