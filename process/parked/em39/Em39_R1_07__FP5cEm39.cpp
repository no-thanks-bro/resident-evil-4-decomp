/* 98.2%. One load less: the game loads pPL again for Muku after the ABSF of the height, with the same upper half. Tried: fabsf, a block of its own, a pointer, order of locals. */
void Em39_R1_07(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;
    float height;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 150), NULL, 0, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 150), NULL, 10, 5, 0);
        }
        em->be_flag |= 2;
        em->atari_info.on();
        wk->field_0x4 = 60;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (pG->pl_life <= 0) {
            break;
        }
        if (wk->point) {
            PosToPos(&em->pos, &wk->point->pos, &em->pos, 0.1f);
            em->ang.y += Muku2(em->ang.y, LIMIT_ANGLE(wk->point->ang + PI), RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        height = em->pos.y - pPL->pos.y;
        height = ABSF(height);
        ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < RAD(135.0f) || em->pl_dist < 25000000.0f) {
            wk->field_0x7e4 = 300;
            wk->field_0x7e0 = 0;
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->field_0x7e0) {
            break;
        }
        if (Rnd() % 10 >= 5 || height > 2000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x20;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x22;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}
