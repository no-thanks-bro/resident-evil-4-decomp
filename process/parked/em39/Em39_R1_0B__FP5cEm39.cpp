/* 98.7%. Only $f4 for $f5 in the first LIMIT_ANGLE (two of them in a row). */
void Em39_R1_0B(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 73), 5, 1, 0);
        wk->field_0x18 = em->ang.y + PI;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            ang = Muku(&em->pos, &wk->field_0x580, wk->field_0x18, RAD(5.625f));
            wk->field_0x18 += ang;
            wk->field_0x18 = LIMIT_ANGLE(wk->field_0x18);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x7e0 == 0 && em->motion.field_0xcc & 4) {
            if (Em39NextAct(em)) {
                break;
            }
            if (Em39AttackCk(em)) {
                return;
            }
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
        }
        break;
    }
    if (Em39JumpCk(em, 0)) {
        return;
    }
    if (Em39LadderCk(em)) {
        return;
    }
    if (Em39WallCk(em)) {
        return;
    }
    Em39GotoCk(em);
}
