/* Em10_R1_Dm_0F__FP5cEm10: MATCH at -O0 (em40); 98.90% at -O1 (em10), class regs, two places: the result of the first
   LIMIT_ANGLE is in $f5 in the game, in $f4 in ours. The same as in Em10_R1_01, 15 and 1B: the helper in vu0math.h
   most likely names "$f4" among the registers it destroys. Nothing else differs; when the text of the helper is
   changed, put this in as it is. */
void Em10_R1_Dm_0F(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float add;

    wk->field_0x3ca = Rnd() % 150 + 150;
    Em10BattleCk(em);
    wk->flag |= 0x100;
    wk->field_0x3ae = 450;
    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x8000000;
        Em10HandAngReset(em);
        if (wk->field_0x3f3 != 4) {
            wk->field_0x3f3 = 3;
        }
        if (wk->field_0x3f4 != 4) {
            wk->field_0x3f4 = 3;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 275), EmMotion(em, 276), 3, 1, 0);
        if (wk->parasite) {
            if (wk->parasite->ckAtkEnable()) {
                wk->parasite->setDamage();
            }
            EstSet(wk->parasite, 0xFFFFFFFF, NULL, NULL, 0x10, 0x77, 0, 0, wk->parasite, NULL);
        }
        Em10SetVoice(em, wk->field_0x3fd);
        wk->field_0xb0 = pG->sound_pos;
        wk->field_0xf8 = em->ang.y + PI;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            add = Muku(&em->pos, &wk->field_0x70, wk->field_0xf8, PI / 32.0f);
            wk->field_0xf8 += add;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += add;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}
