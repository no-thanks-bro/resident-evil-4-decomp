// Em10_R1_15__FP5cEm10 (em10:0x11968, em40:0x1e840): -O0 and -O1 MATCH, but only when LIMIT_ANGLE (include/vu0math.h) also names "$f4" among the registers it destroys;
// with the helper as it is: only the result register of one LIMIT_ANGLE, $f4 instead of $f5 (as in Em10_R1_01).
// The text of the helper is fixed in tools/check_rules.py (ORDINARY), a protected file. Ready to go in when it has $f4.
void Em10_R1_15(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    void* mot0;
    void* mot1;
    s32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        default:
            mot0 = EmMotion(em, 24);
            mot1 = EmMotion(em, 25);
            flag = 1;
            break;
        case 1:
            mot0 = EmMotion(em, 22);
            mot1 = EmMotion(em, 23);
            break;
        }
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
        wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
        wk->timer = 0x3C;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
                ang = Muku(&em->pos, &pPL->pos, wk->field_0xf8, 0.09817477f);
            } else {
                ang = Muku(&em->pos, &wk->field_0x70, wk->field_0xf8, 0.09817477f);
            }
            wk->field_0xf8 += ang;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 4) {
            if ((em->field_0x4ac & 0x400) && wk->field_0x340 == 0 && em->pos.y > pPL->pos.y + 500.0f) {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.09817477f);
            } else {
                em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.09817477f);
            }
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if ((em->motion.field_0xcc & 1) && (wk->flag & 0x100)) {
            wk->flag |= 0x40000;
        }
        if (wk->timer != 0) {
            wk->timer--;
            if (wk->timer == 0) {
                if (wk->flag & 0x100) {
                    Em10FindCall(em);
                }
            }
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x3fa = 0x5A;
            if (em->r_no[3] == 1) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->r_no[3] == 2 && wk->field_0x340 != 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x13;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->field_0x4ac & 0x80) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em10AttackCk(em, 0)) {
                break;
            }
            if (Em10DashCk(em)) {
                break;
            }
            if (!Em10RunCk(em)) {
                if (em->field_0x11d == 0x16) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                wk->field_0x3e1 = Rnd() % 11;
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->r_no[3] != 2 && Em10LostCk(em)) {
            wk->field_0x3fa = 0x5A;
            break;
        }
        if (pG->pl_life <= 0) {
            wk->field_0x3fa = 0x5A;
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pSUB && pG->sub_life <= 0) {
            wk->field_0x3fa = 0x5A;
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->field_0x11d != 0xA && em->field_0x11d != 0xD && Em10AttackCk(em, 0)) {
            wk->field_0x3fa = 0x5A;
            break;
        }
        break;
    }
    Em10CallVoiceRnd(em);
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}
