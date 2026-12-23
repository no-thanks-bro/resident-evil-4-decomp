/* 99.2%. Only bc1fl with the store in the delay slot for bc1f; nop at `pl_dist > 12250000.0f` (rank >= 4). Tried: the end first, nested, break. */
void Em39_R1_11(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (Rnd() % 10 >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 252), EmMotion(em, 253), 3, 1, 0);
            if (pG->field_0x7eea == 2) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x49, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x40, 0, 0, em, NULL);
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 254), EmMotion(em, 255), 3, 1, 0);
            if (pG->field_0x7eea == 2) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x4A, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x41, 0, 0, em, NULL);
            }
        }
        em->dmg_info.time = 5;
        wk->field_0x4 = 10;
        wk->field_0xa87 = 8;
        em->r_no[2]++;
    case 1:
        wk->field_0x7e4 = 30;
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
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
        if (em->motion.field_0xcc & 4) {
            if (pG->rank >= 4 && em->pl_dist > 12250000.0f) {
                if (Rnd() % 10 >= 5) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x11;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (em->pl_dist > 12250000.0f && Rnd() % 10 >= 5 && wk->field_0x800 == 0) {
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
