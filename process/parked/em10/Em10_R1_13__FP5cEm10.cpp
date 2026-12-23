// Em10_R1_13__FP5cEm10 (em10:0x10968, em40:0x1c918): -O0 MATCH; -O1 MATCH only when ABSF (include/vu0math.h) also names "memory" as destroyed;
// with the helper as it is: wk->flag is not loaded again behind the second ABSF (812 instructions, the original 813).
// The text of the helper is fixed in tools/check_rules.py (ORDINARY), a protected file. Ready to go in when it has "memory".
void Em10_R1_13(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    int end;
    void* mot0;
    void* mot1;
    u32 flag;

    if (wk->flag & 0x100) {
        wk->flag |= 0x40000;
    }
    wk->flag |= 0x40;
    if (wk->wep_type == 4 || wk->shield) {
        wk->flag &= ~0x40;
    }
    if (em->r_no[2] == 0 && wk->field_0x340 == 8) {
        em->r_no[2] = 6;
    }
    switch (em->r_no[2]) {
    case 0:
        switch (wk->field_0x340) {
        default:
            em->r_no[3] = 0;
            Em10SetRunMotion(em);
            break;
        case 6:
        case 9:
        case 10:
            Em10SetWalkMotion(em, 7);
            break;
        }
        em->r_no[2]++;
    case 1:
        switch (wk->field_0x340) {
        case 6:
        case 10:
            em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.09817477f);
            break;
        default:
            em->ang.y += Muku(&em->pos, &wk->field_0x70, em->ang.y, 0.2617994f);
            break;
        }
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        end = MotionMove(em, NULL);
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
        float dist;
        float limit;
        dist = SQ_DIST(&em->pos, &wk->field_0xb0);
        limit = 250000.0f;
        if (wk->field_0x340 == 15) {
            limit = 9000000.0f;
        }
        if (dist < limit) {
            switch (wk->field_0x340) {
            case 0:
                break;
            case 1:
            case 10:
            case 11:
            case 13:
            case 15:
                wk->field_0x340 = 0;
                wk->field_0x20 = em->pos;
                switch (em->field_0x4bd) {
                default:
                    switch (em->field_0x4ca) {
                    default:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 1:
                    case 3:
                        em->r_no[0] = 1;
                        em->r_no[1] = 1;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                    break;
                case 0x24:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x25:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                case 0x2B:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 2;
                    break;
                case 0x36:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x60;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x19:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x48;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x3E:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6A;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x40:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6C;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                break;
            case 2:
                wk->field_0x340 = 0;
                wk->field_0x20 = em->pos;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 3:
            case 4:
                if (wk->goto_switch) {
                    em->r_no[2]++;
                } else {
                    wk->field_0x340 = 0;
                    switch (em->field_0x4bd) {
                    default:
                        switch (em->field_0x4ca) {
                        default:
                            em->r_no[0] = 1;
                            em->r_no[1] = 0;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        case 1:
                        case 3:
                            em->r_no[0] = 1;
                            em->r_no[1] = 1;
                            em->r_no[2] = 0;
                            em->r_no[3] = 0;
                            break;
                        }
                        break;
                    case 0x24:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x50;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 0x25:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x50;
                        em->r_no[2] = 0;
                        em->r_no[3] = 1;
                        break;
                    case 0x2B:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x50;
                        em->r_no[2] = 0;
                        em->r_no[3] = 2;
                        break;
                    case 0x36:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x60;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 0x19:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x48;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 0x3E:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x6A;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    case 0x40:
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x6C;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
                break;
            case 5:
                em->r_no[2] = 4;
                break;
            case 9:
                wk->field_0x340 = 0;
                if (Em10LadderResetCk(em)) {
                    return;
                }
                Em10NextAct(em);
                break;
            case 6:
            case 7:
                em->r_no[2] = 8;
                break;
            case 12:
                em->setFindPL();
                wk->field_0x340 = 0;
                Em10NextAct(em);
                break;
            case 14:
                wk->field_0x340 = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            break;
        }
        if (wk->field_0x3fa <= 0 && wk->field_0x2bc > 1.9198622f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        switch (wk->field_0x340) {
        default:
            break;
        case 6:
        case 7:
        case 10:
        case 11:
        case 15:
            Em10FindCk(em, 2);
            if (wk->flag & 0x100) {
                wk->field_0x340 = 0;
                wk->field_0x20 = em->pos;
                wk->field_0x3e1 = Rnd() % 11;
                Em10FindCall(em);
                switch (em->field_0x4bd) {
                default:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x10;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x24:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x25:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                case 0x2B:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x50;
                    em->r_no[2] = 0;
                    em->r_no[3] = 2;
                    break;
                case 0x36:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x60;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x19:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x48;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x3E:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6A;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 0x40:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x6C;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                break;
            }
            break;
        case 12:
        case 13:
            float height;
            height = pPL->pos.y - em->pos.y;
            height = ABSF(height);
            if ((wk->flag & 1) && height < 1500.0f && em->pl_dist < 1.6e7f) {
                em->setFindPL();
                wk->field_0x340 = 0;
                Em10NextAct(em);
                break;
            }
            if (pSUB && (wk->flag & 0x8000000)) {
                height = pSUB->pos.y - em->pos.y;
                height = ABSF(height);
                if ((wk->flag & 2) && height < 1500.0f && wk->field_0x2b4 < 1.6e7f) {
                    em->setFindPL();
                    wk->field_0x340 = 0;
                    Em10NextAct(em);
                    break;
                }
            }
            break;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 156), EmMotion(em, 157), 5, 1, 0);
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &wk->goto_switch->pos, em->ang.y, 0.19634955f);
        if (MotionMove(em, NULL)) {
            switch (em->field_0x4bd) {
            default:
                switch (em->field_0x4ca) {
                default:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 1:
                case 3:
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                break;
            case 0x24:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x25:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            case 0x2B:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 2;
                break;
            case 0x36:
                em->r_no[0] = 1;
                em->r_no[1] = 0x60;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x19:
                em->r_no[0] = 1;
                em->r_no[1] = 0x48;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x3E:
                em->r_no[0] = 1;
                em->r_no[1] = 0x6A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x40:
                em->r_no[0] = 1;
                em->r_no[1] = 0x6C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->goto_switch = NULL;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            switch (wk->field_0x340) {
            case 3:
                wk->goto_switch->setOpen();
                break;
            case 4:
                wk->goto_switch->setClose();
                break;
            default:
                break;
            }
            wk->field_0x340 = 0;
            break;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 35), EmMotion(em, 36), 3, 1, 0);
        em->ang.y = GetXZAngle(&em->pos, &wk->field_0x30);
        wk->field_0x340 = 0;
        em->atari_info.flag &= ~0x300;
        em->hp = 0;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 3;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    case 6:
        mot0 = EmMotion(em, 115);
        mot1 = EmMotion(em, 116);
        if (em->field_0x4ac & 0x1000000) {
            flag = 0x41;
        } else {
            flag = 1;
        }
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, flag, 0);
        em->r_no[2]++;
    case 7:
        wk->field_0x0 = wk->field_0x30;
        em->ang.y += Muku(&em->pos, &wk->field_0x0, em->ang.y, 0.19634955f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->motion.field_0xcc & 0x20) {
            Em10CallVoice(em, wk->field_0x400, 8);
        }
        if (em->motion.field_0xcc & 8) {
            wk->flag |= 0x2000000;
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x340 = 0;
            Em10NextAct(em);
            break;
        }
        break;
    case 8:
        mot0 = EmMotion(em, 682);
        mot1 = EmMotion(em, 683);
        MotionSetCore(em, &em->motion, mot0, mot1, 0xA, 1, 0);
        em->r_no[2]++;
    case 9:
        if (MotionMove(em, NULL)) {
            wk->field_0x340 = 0;
            wk->field_0x20 = em->pos;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        Em10FindCk(em, 2);
        if (wk->flag & 0x100) {
            wk->field_0x340 = 0;
            wk->field_0x20 = em->pos;
            wk->field_0x3e1 = Rnd() % 11;
            switch (em->field_0x4bd) {
            default:
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x24:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x25:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            case 0x2B:
                em->r_no[0] = 1;
                em->r_no[1] = 0x50;
                em->r_no[2] = 0;
                em->r_no[3] = 2;
                break;
            case 0x36:
                em->r_no[0] = 1;
                em->r_no[1] = 0x60;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x19:
                em->r_no[0] = 1;
                em->r_no[1] = 0x48;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x3E:
                em->r_no[0] = 1;
                em->r_no[1] = 0x6A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 0x40:
                em->r_no[0] = 1;
                em->r_no[1] = 0x6C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            break;
        }
        break;
    }
    Em10SetVoiceRnd(em);
    Em10SetHandModel(em, 0);
}
