// Em10_R1_33__FP5cEm10 (em10:0x20998, em40:0x35e28): -O0 MATCH, -O1 99.35% [regs]: only the result register of the 2nd LIMIT_ANGLE,
// $f4 instead of $f5. The same cause as Em10_R1_01, 15, 1B: the helper in vu0math.h (process/leads.md). Nothing else is missing.
/* Grabs at the player or his partner, turning to him first. */
void Em10_R1_33(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float add;

    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3] && pSUB) {
            ang = Muku(&em->pos, &pSUB->pos, em->ang.y, RAD(180.0f));
        } else {
            ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(180.0f));
        }
        add = ABSF(ang);
        if (add < RAD(75.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 134), EmMotion(em, 135), 0xA, 1, 0);
            wk->field_0x100 = 0;
        } else if (add < PI * 0.625f) {
            if (ang < 0.0f) {
                wk->field_0x100 = 1;
                MotionSetCore(em, &em->motion, EmMotion(em, 136), EmMotion(em, 137), 0xA, 0x41, 0);
            } else {
                wk->field_0x100 = 2;
                MotionSetCore(em, &em->motion, EmMotion(em, 136), EmMotion(em, 137), 0xA, 1, 0);
            }
        } else {
            wk->field_0x100 = 3;
            if (ang < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 138), EmMotion(em, 139), 0xA, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 138), EmMotion(em, 139), 0xA, 1, 0);
            }
        }
        wk->field_0xf8 = em->ang.y;
        switch (wk->field_0x100) {
        default:
        case 0:
            wk->field_0xf8 = em->ang.y;
            break;
        case 1:
            wk->field_0xf8 = em->ang.y - RAD(90.0f);
            break;
        case 2:
            wk->field_0xf8 = em->ang.y + RAD(90.0f);
            break;
        case 3:
            wk->field_0xf8 = em->ang.y + RAD(180.0f);
            break;
        }
        wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
        wk->field_0xfc = RAD(18.0f);
        if (pG->rank < 4) {
            wk->field_0xfc = RAD(6.0f);
        }
        Em10CallVoice(em, wk->field_0x401, 8);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            if (em->r_no[3] && pSUB) {
                add = Muku(&em->pos, &pSUB->pos, wk->field_0xf8, wk->field_0xfc);
            } else {
                add = Muku(&em->pos, &pPL->pos, wk->field_0xf8, wk->field_0xfc);
            }
            wk->field_0xf8 += add;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += add;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
                em->hp = 0;
            }
            if (em->hp <= 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            GameAddPoint(LVADD_11);
            Em10NextAct(em);
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
}
