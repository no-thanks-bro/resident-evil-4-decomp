/* 95.9% [flow]. First draft, compiled once, nothing tried yet. Left: 6 operations too many, +b x5 -beql x2: the switch over the three hits, or the end of the state. */
void Em39_R1_0D(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    int hit;
    u8 no;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        hit = 0;
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = 2000.0f;
        pos1.y = 1500.0f;
        pos1.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            hit |= 1;
        }
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = -2000.0f;
        pos1.y = 1500.0f;
        pos1.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            hit |= 2;
        }
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = 0.0f;
        pos1.y = 1500.0f;
        pos1.z = -2000.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            hit |= 4;
        }
        no = Rnd() & 3;
        switch (hit) {
        case 0:
            break;
        case 1:
            no = 0;
            break;
        case 2:
            no = 1;
            break;
        case 3:
            no = 2;
            break;
        default:
            no = 3;
            break;
        }
        if (no == 3 && em->pl_dist < 16000000.0f) {
            no = Rnd() % 3;
        }
        switch (no) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 68), EmMotion(em, 69), 3, 1, 5);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xD, 0, 0, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 70), EmMotion(em, 71), 3, 1, 5);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xE, 0, 0, em, NULL);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 66), EmMotion(em, 67), 3, 1, 3);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x14, 0, 0, em, NULL);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 76), EmMotion(em, 77), 3, 1, 8);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xF, 0, 0, em, NULL);
            break;
        }
        em->dmg_info.time = 30;
        wk->field_0x4 = 30;
        em->r_no[3]++;
        wk->field_0x7f4 = (u8)(Rnd() % 150) + 150;
        em->r_no[2]++;
    case 1:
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
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (Em39AimedCk(em) && em->field_0x11d != 2 && em->field_0x11d != 3 && em->r_no[3] < 4) {
                if (Rnd() % 10 >= 7 && Em39JumpPointCk(em)) {
                    break;
                }
                em->r_no[2] = 0;
                break;
            }
        } else {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1 && Rnd() % 10 >= 5) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x7e0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Rnd() % 10 >= 5 && Em39NextAct(em)) {
                break;
            }
            if (Em39AttackCk(em)) {
                break;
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
