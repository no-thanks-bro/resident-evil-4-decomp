/* 95.6% [flow]. First draft, compiled once, nothing tried yet. Left: +bnel -beql, one operation too many. */
void Em39_R1_04(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    if (em->field_0x11d != 2 && em->field_0x11d != 3 && em->r_no[2] == 0) {
        em->r_no[2] = 2;
    }
    switch (em->r_no[2]) {
    case 0:
        em->be_flag |= 2;
        em->atari_info.on();
        MotionSetCore(em, &em->motion, EmMotion(em, 246), EmMotion(em, 247), 3, 1, 10);
        wk->field_0xa87 = 8;
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        switch (em->field_0x11d) {
        case 2:
        case 3:
            wk->field_0xa87 = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 214), NULL, 30, 5, 0);
            break;
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 115), EmMotion(em, 116), 30, 5, 0);
            break;
        }
        em->be_flag |= 2;
        em->atari_info.on();
        wk->field_0xa87 = 8;
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (pG->pl_life <= 0 || em->hp <= 0) {
            break;
        }
        if (pG->room_no == 0x51C && em->field_0x11d == 3 && (em->field_0x4bd == 5 || em->field_0x4bd == 6) && em->field_0x4ac == 0) {
            return;
        }
        if (em->dmg_info.isDamage()) {
            if (Em39JumpPointCk(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist > 25000000.0f) {
            wk->field_0x7e0 = 0;
        }
        if (wk->field_0x7e0) {
            break;
        }
        if (Em39JumpPointCk(em)) {
            return;
        }
        if (wk->pl_ang > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (pG->rank < 10) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em39AimedCk(em)) {
        wk->field_0x7f0++;
        if (wk->field_0x7f0 > 10) {
            if (em->field_0x11d == 2 || em->field_0x11d == 3) {
                if (Em39GunAtkCk(em)) {
                    return;
                }
                wk->field_0x7f0 = 0;
            } else if (wk->field_0x7f4 == 0 || Em39AimedCk2(em)) {
                if (Em39AttackCk(em)) {
                    return;
                }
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
        }
    } else {
        wk->field_0x7f0 = 0;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em39GotoCk(em);
}
