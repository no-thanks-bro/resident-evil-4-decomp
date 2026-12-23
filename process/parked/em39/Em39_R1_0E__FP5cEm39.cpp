/* 95.2% [flow]. First draft, compiled once, nothing tried yet. Left: 2 operations too few, +b x5 -bnel x2 -beql -bnez. */
void Em39_R1_0E(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float height;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3] == 3 || em->r_no[3] == 4) {
            MotionSetCore(em, &em->motion, EmMotion(em, 117), EmMotion(em, 118), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x29, 0, 0, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 66), EmMotion(em, 67), 3, 1, 3);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x14, 0, 0, em, NULL);
        }
        wk->field_0xa87 = 0;
        em->dmg_info.time = 30;
        wk->field_0x4 = 10;
        if (em->field_0x11d == 2 || em->field_0x11d == 3) {
            wk->field_0x800 = 60;
            if (pG->rank < 2) {
                wk->field_0x800 = 150;
            }
            if (pG->rank < 4) {
                wk->field_0x800 = 120;
            }
            if (pG->rank >= 7) {
                wk->field_0x800 = 30;
            }
            if (pG->rank >= 10) {
                wk->field_0x800 = 0;
            }
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (em->r_no[3] == 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1E;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (Em39JumpPointCk(em)) {
                return;
            }
            switch (em->r_no[3]) {
            case 1:
                if (em->field_0x11d == 2 || em->field_0x11d == 3) {
                    if (Em39NextAct(em)) {
                        return;
                    }
                    if (em->pl_dist > 36000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                }
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 4;
                return;
            case 2:
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 3;
                return;
            default:
                if (Em39AimedCk(em) && em->field_0x11d != 2 && em->field_0x11d != 3 && em->r_no[3] == 0) {
                    Rnd();
                    if (em->pl_dist < 25000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xF;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xD;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                break;
            }
        } else {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1 && em->r_no[3] == 4 && (em->field_0x11d == 2 || em->field_0x11d == 3)) {
            if (Em39NextAct(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->motion.field_0xcc & 1 && Rnd() % 10 >= 5 && em->r_no[3] == 0) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (wk->field_0x7e0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (Rnd() % 10 >= 5 && wk->flag & 1) {
                height = em->pos.y - pPL->pos.y;
                height = ABSF(height);
                if (em->pl_dist < 100000000.0f && em->pl_dist > 36000000.0f && wk->field_0x544 < RAD(30.0f) && height < 2000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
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
}
