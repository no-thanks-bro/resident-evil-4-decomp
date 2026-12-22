// Em10_R1_01__FP5cEm10 (em10:0x6c88, em40:0xc6f8): -O0 MATCH, -O1 99.00% [regs]: only the result register of the 2nd and 4th
// LIMIT_ANGLE, $f4 instead of $f5. Tried: pPL as plain pointer (same), the order of the two halves of the big if (O0 shows this one).
// Next idea: other functions with several LIMIT_ANGLE; if they differ in the same way, it is the helper (vu0math.h), not this function.
void Em10_R1_01(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    u32 mot0;
    u32 mot1;
    u32 flag;

    if ((wk->flag & 0x100) && (em->r_no[2] == 0) && (wk->pl_ang > 1.5707964f)) {
        em->r_no[2] = 2;
    }
    switch (em->r_no[2]) {
    case 0:
        Em10SetStandMotion(em, 0xA);
        em->r_no[2]++;
    case 1:
        if (wk->flag & 0x100) {
            wk->flag |= 0x40000;
        }
        if (wk->flag & 0x100) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 0.024543693f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else if (em->field_0x4ac & 8) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, 3.1415927f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->field_0x498 < 2.5e9f || (em->field_0x4ac & 0x40) || pG->room_no == 0x320) {
            wk->flag &= ~0x400000;
            if (!(em->be_flag & 2)) {
                em->dmg_info.time = 0;
                em->be_flag |= 2;
            }
            em->field_0x188 = 1.0f;
            em->atari_info.flag |= 0x300;
            MotionMove(em, NULL);
            if (Em10LostCk(em)) {
                return;
            }
            if (wk->flag & 0x100) {
                if (wk->field_0x2cc < em->field_0x4a4) {
                    Em10NextAct(em);
                    break;
                }
                if (em->field_0x4ac & 0x40) {
                    Em10NextAct(em);
                    break;
                }
                if (wk->flag & 0x08000000) {
                    Em10NextAct(em);
                    break;
                }
            } else if (Em10FindCk(em, 0)) {
                break;
            }
            if (em->field_0x4ac & 1) {
                em->setFindPL();
            }
        } else {
            if (em->field_0x188 > 0.0f) {
                em->field_0x188 -= 0.1f;
            } else {
                wk->flag |= 0x400000;
                em->be_flag &= ~0x2;
                em->field_0x188 = 0.0f;
                em->dmg_info.time = 0x80;
                em->atari_info.flag &= ~0x300;
            }
        }
        if (em->field_0x11d == 6) {
            em->setFindPL();
            wk->flag |= 0x40000;
            break;
        }
        break;
    case 2:
        mot0 = DataAdr(em->field_0x480, 24);
        mot1 = DataAdr(em->field_0x480, 25);
        flag = 1;
        if (wk->field_0x2b8 < 0.0f) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        if (wk->shield) {
            mot0 = DataAdr(em->field_0x480, 364);
            mot1 = DataAdr(em->field_0x480, 365);
            if (em->field_0x4ac & 0x01000000) {
                flag = 0x41;
            } else {
                flag = 1;
            }
        }
        if ((em->field_0x11d == 0xA) || (em->field_0x11d == 0xD)) {
            mot0 = DataAdr(em->field_0x480, 278);
            mot1 = DataAdr(em->field_0x480, 279);
        }
        MotionSetCore(em, &em->motion, (void*)mot0, (void*)mot1, 0xA, flag, 0);
        wk->field_0xf8 = em->ang.y + 3.1415927f;
        wk->flag2 = 0x3C;
        em->r_no[2]++;
    case 3:
        if (em->motion.field_0xcc[0] & 8) {
            ang = Muku(&em->pos, &pPL->pos, wk->field_0xf8, 0.09817477f);
            wk->field_0xf8 += ang;
            wk->field_0xf8 = LIMIT_ANGLE(wk->field_0xf8);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL) != 0) {
            em->r_no[2] = 0;
            break;
        }
        if (Em10AttackCk(em, 0)) {
            break;
        }
        break;
    }
    Em10SetHandModel(em, 0);
    Em10ActBtnCk3(em);
}
