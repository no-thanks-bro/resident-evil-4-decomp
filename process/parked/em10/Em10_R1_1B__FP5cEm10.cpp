// Em10_R1_1B__FP5cEm10 (em10:0x12a28, em40:0x203a0): -O0 and -O1 MATCH, but only when LIMIT_ANGLE (include/vu0math.h) also names "$f4" among the registers it destroys;
// with the helper as it is: only the result register of one LIMIT_ANGLE, $f4 instead of $f5 (as in Em10_R1_01).
// The text of the helper is fixed in tools/check_rules.py (ORDINARY), a protected file. Ready to go in when it has $f4.
void Em10_R1_1B(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float pl_ang;
    void* mot0;
    void* mot1;
    s32 flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    if (em->r_no[2] == 0) {
        pl_ang = Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
        pl_ang = ABSF(pl_ang);
        if (pl_ang > 2.3561945f) {
            em->r_no[2] = 2;
        }
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        if ((wk->parasite) || (wk->parasite_em)) {
            em->setWeaponFall();
            if (wk->shield) {
                wk->shield->setFall(NULL, 20.0f);
                wk->shield = NULL;
            }
        }
        wk->field_0xe8 = 0x23;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.024543693f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (pG->pl_life <= 0) {
            break;
        }
        if (pSUB && pG->sub_life <= 0) {
            break;
        }
        if (Em10LostCk(em)) {
            break;
        }
        if (wk->field_0xe8 != 0) {
            wk->field_0xe8--;
        }
        if (wk->field_0xe8 == 0 && Ctrl12Ck(wk->ctrl12, CTRL12_ID_9) == 0 && Ctrl12Ck(wk->ctrl12, CTRL12_ID_6) == 0 && wk->field_0x3c0 == 0) {
            if (Em10ReturnCk(em)) {
                break;
            }
            if (Em10AttackCk(em, 0)) {
                break;
            }
            if (em->field_0x4ca == 0 || em->field_0x4ca == 2 || em->field_0x4ca == 6 || em->field_0x4ca == 7) {
                if (Em10DashCk(em)) {
                    if (em->r_no[0] == 1 && em->r_no[1] == 0x1B) {
                        em->r_no[2] = 1;
                        wk->field_0xe8 = 0x23;
                    }
                    break;
                }
                Em10NextAct(em);
                break;
            }
            if (wk->field_0x2cc < em->field_0x4a4) {
                Em10NextAct(em);
                break;
            }
            if (em->field_0x4ac & 0x40) {
                Em10NextAct(em);
                break;
            }
        }
        if (wk->flag & 0x20000000) {
            if (!(wk->flag & 1) || em->pl_dist > 2.25e8f || wk->field_0x2d0 > em->field_0x4a4 + 10000.0f) {
                wk->field_0x3e1 = Rnd() % 3;
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (Em10AreaOutCk(em)) {
            break;
        }
        break;
    case 2:
        mot0 = EmMotion(em, 24);
        mot1 = EmMotion(em, 25);
        flag = 1;
        if (wk->field_0x2b8 < 0.0f) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->shield) {
            mot0 = EmMotion(em, 364);
            mot1 = EmMotion(em, 365);
            if (em->field_0x4ac & 0x1000000) {
                flag = 0x41;
            } else {
                flag = 1;
            }
        }
        if (em->field_0x11d == 0xA || em->field_0x11d == 0xD) {
            mot0 = EmMotion(em, 278);
            mot1 = EmMotion(em, 279);
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        wk->field_0xf8 = em->ang.y + 3.1415927f;
        wk->timer = 0x3C;
        em->r_no[2]++;
    case 3:
        if (em->motion.field_0xcc & 8) {
            ang = Muku(&em->pos, &pPL->pos, wk->field_0xf8, 0.09817477f);
            wk->field_0xf8 += ang;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            break;
        }
        if (Em10AttackCk(em, 0)) {
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
    if ((wk->flag & 0x80) && wk->field_0x3f6 == 0 && em->hp == 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->r_no[0] = 2;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em10CallVoiceRnd(em);
}
