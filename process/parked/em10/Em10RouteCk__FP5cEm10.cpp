/* Em10RouteCk__FP5cEm10: em40 MATCH, em10 98.93% (regs). MATCH at both levels as it stands here when the asm of ABSF (vu0math.h) is
   asm("abs.s %0, %1" : "=&f"(x) : "f"(x) : "memory"): the game loads pSUB and pPL again behind abs.s. The text of that helper
   is fixed; see "ABSF" in process/leads.md. Nothing else to do here: put it in when the helper is changed. */
void Em10RouteCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    Vec pos;
    Vec hit;
    Vec pos0;
    Vec pos1;
    Vec target;
    Vec dir;
    float dist;

    if (em->hp <= 0) {
        return;
    }
    if ((em->field_0x11d == 0xA) || (em->field_0x11d == 0xD)) {
        wk->flag |= 4;
    }
    if ((em->r_no[0] != 0) && !(wk->flag & 4) && (RouteCkTiming(em))) {
        Em10ActiveCk(em);
        if (em->be_flag & 0x20000000) {
            float dy;

            if ((wk->flag & 0x8000000) && (pSUB)) {
                dy = pSUB->pos.y - em->pos.y;
                dy = ABSF(dy);
                if (dy < 1000.0f) {
                    wk->field_0x70 = pSUB->pos;
                    wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, PI);
                    wk->field_0x2bc = ABSF(wk->field_0x2b8);
                }
            } else {
                dy = pPL->pos.y - em->pos.y;
                dy = ABSF(dy);
                if (dy < 1000.0f) {
                    wk->field_0x50 = pPL->pos;
                    wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, PI);
                    wk->pl_ang = ABSF(wk->field_0x2a4);
                    wk->field_0x70 = wk->field_0x50;
                    wk->field_0x2b8 = wk->field_0x2a4;
                    wk->field_0x2bc = wk->pl_ang;
                    wk->field_0x2c0 = em->pl_dist;
                }
            }
        }
        return;
    }
    wk->field_0x3e4 = 0;
    if (wk->flag & 0x8000) {
        wk->flag &= ~0x8000000;
        wk->field_0x50 = pPL->pos;
        wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, PI);
        wk->pl_ang = ABSF(wk->field_0x2a4);
        if (wk->field_0x3df & 1) {
            pos0.x = 200.0f;
            pos0.y = 1500.0f;
            pos0.z = 0.0f;
        } else {
            pos0.x = -200.0f;
            pos0.y = 1500.0f;
            pos0.z = 0.0f;
        }
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        wk->field_0x3df++;
        pos1.x = pPL->pos.x;
        pos1.y = pPL->pos.y + 1500.0f;
        pos1.z = pPL->pos.z;
        if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
            wk->flag |= 1;
        }
        wk->field_0x70 = wk->field_0x50;
        wk->field_0x2b8 = wk->field_0x2a4;
        wk->field_0x2bc = wk->pl_ang;
        wk->field_0x2c0 = em->pl_dist;
        Em10ActiveCk(em);
        return;
    }
    dist = SQRTF(em->pl_dist);
    if (dist > 4000.0f) {
        dist = 4000.0f;
    }
    dist *= 0.00025f;
    if ((wk->shield != NULL) || (em->field_0x11d == 0xA) || (em->field_0x11d == 0xD)) {
        switch (em->list_no % 3) {
        default:
        case 0:
            wk->field_0x3e1 = 0;
            break;
        case 1:
            wk->field_0x3e1 = 7;
            break;
        case 2:
            wk->field_0x3e1 = 8;
            break;
        }
    }
    switch (wk->field_0x3e1) {
    default:
    case 0:
        pos.x = 0.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 1:
        pos.x = dist * 2000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 2:
        pos.x = dist * -2000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 3:
        pos.x = dist * 3000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 4:
        pos.x = dist * -3000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 5:
        pos.x = dist * 4000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 6:
        pos.x = dist * -4000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 7:
        pos.x = dist * 1000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 8:
        pos.x = dist * -1000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 9:
        pos.x = dist * 2500.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 10:
        pos.x = dist * -2500.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    }
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    target = pPL->pos;
    target.y += 500.0f;
    if (SatMgr.hitCheck(target, pos, &hit, NULL, 0, 0)) {
        PSVECSubtract(&target, &hit, &dir);
        if ((dir.x == 0.0f) && (dir.y == 0.0f) && (dir.z == 0.0f)) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            PSVECNormalize(&dir, &dir);
        }
        PSVECScale(&dir, &dir, 350.0f);
        PSVECAdd(&hit, &dir, &pos);
    }
    target = pos;
    if ((em->pl_dist < 12250000.0f) && (wk->field_0x3b6 == 0)) {
        if (wk->field_0x3c4 < 300) {
            float ang_abs;
            float ang;

            ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
            if (ang > 0.0f) {
                if (ang > RAD(45.0f)) {
                    ang -= RAD(45.0f);
                } else {
                    ang = 0.0f;
                }
            } else if (ang < -RAD(45.0f)) {
                ang += RAD(45.0f);
            } else {
                ang = 0.0f;
            }
            ang_abs = ABSF(ang);
            target.x = ang * 3500.0f;
            target.y = 500.0f;
            target.z = ang_abs * 3000.0f;
            PSMTXMultVec(pPL->field_0x10, &target, &target);
            pos = pPL->pos;
            pos.y += 500.0f;
            if (SatMgr.hitCheck(pos, target, &hit, NULL, 0, 0)) {
                PSVECSubtract(&pos, &hit, &dir);
                if ((dir.x == 0.0f) && (dir.y == 0.0f) && (dir.z == 0.0f)) {
                    dir.x = dir.y = dir.z = 0.0f;
                } else {
                    PSVECNormalize(&dir, &dir);
                }
                PSVECScale(&dir, &dir, 350.0f);
                PSVECAdd(&hit, &dir, &target);
            }
            if (ang_abs < RAD(22.5f)) {
                wk->field_0x3c4 = 0;
            } else {
                wk->field_0x3c4++;
            }
        }
    } else {
        wk->field_0x3c4 = 0;
    }
    wk->field_0x2c4 = RouteCkPosToPosDis(&em->pos, &pPL->pos);
    wk->field_0x2cc = RouteCkPosToPosDis(&wk->field_0x20, &pPL->pos);
    wk->field_0x2d0 = RouteCkPosToPosDis(&wk->field_0x20, &em->pos);
    if ((em->field_0x11d == 0xA) || (em->field_0x11d == 0xD)) {
        if ((wk->field_0x340 == 0) && (wk->flag & 0x100)) {
            target = wk->field_0xb0;
        }
    }
    wk->flag &= ~0x3;
    u32 mode = 0;
    if (pPL->pos.y > em->pos.y + 1000.0f) {
        mode = 1;
    }
    if (RouteCkToPos(em, &target, &wk->field_0x50, mode, &wk->field_0x378)) {
    }
    wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, PI);
    wk->pl_ang = ABSF(wk->field_0x2a4);
    if (em->r_no[0] == 0) {
        wk->field_0x2a4 = 0.0f;
        wk->pl_ang = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    if (wk->field_0x3df & 1) {
        pos0.x = 200.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
    } else {
        pos0.x = -200.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
    }
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    wk->field_0x3df++;
    pos1.x = pPL->pos.x;
    pos1.y = pPL->pos.y + 1500.0f;
    pos1.z = pPL->pos.z;
    if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        wk->flag |= 1;
    }
    if ((em->field_0x4ca == 5) && (wk->flag & 1) && (wk->field_0x2c4 < 5000.0f)) {
        float dy = pPL->pos.y - em->pos.y;
        dy = ABSF(dy);
        if (dy < 1000.0f) {
            em->field_0x4ca = 0;
        }
    }
    if (pSUB) {
        if (RouteCkToEm(em, pSUB, &wk->field_0x60, 0)) {
        }
        wk->field_0x2c8 = RouteCkPosToPosDis(&em->pos, &pSUB->pos);
        wk->field_0x2b4 = SQ_DIST_XZ(&em->pos, &pSUB->pos);
        wk->field_0x2ac = Muku(&em->pos, &wk->field_0x60, em->ang.y, PI);
        wk->field_0x2b0 = ABSF(wk->field_0x2ac);
        if (em->r_no[0] == 0) {
            wk->field_0x2ac = 0.0f;
            wk->field_0x2b0 = 0.0f;
            wk->field_0x2b4 = 100000000.0f;
        }
        pos0.x = em->pos.x;
        pos0.y = em->pos.y + 1500.0f;
        pos0.z = em->pos.z;
        pos1.x = pSUB->pos.x;
        pos1.y = pSUB->pos.y + 1500.0f;
        pos1.z = pSUB->pos.z;
        if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            wk->flag |= 2;
        }
    } else {
        wk->flag &= ~0x8000000;
        wk->field_0x60 = wk->field_0x50;
        wk->field_0x2c8 = 100000000.0f;
        wk->field_0x2b4 = 1e16f;
        wk->field_0x2ac = 0.0f;
        wk->field_0x2b0 = 0.0f;
    }
    if ((wk->flag & 0x20000000) && !(wk->flag & 0x4000)) {
        wk->field_0x30 = wk->field_0x20;
        wk->flag |= 0x4000000;
    }
    if (wk->field_0x340 != 0) {
        wk->field_0x30 = wk->field_0xb0;
        wk->flag |= 0x4000000;
    }
    if (!(wk->flag & 0x4000000)) {
        if (wk->flag & 0x800000) {
            if (Em10PointMove(em)) {
                Em10ActiveCk(em);
                return;
            } else {
                wk->flag &= ~0x800000;
                wk->field_0x368 = 0;
            }
        }
    }
    switch (Em10ActiveCk(em)) {
    default:
    case 0:
        wk->flag &= ~0x8000000;
        wk->field_0x70 = wk->field_0x50;
        wk->field_0x2b8 = wk->field_0x2a4;
        wk->field_0x2bc = wk->pl_ang;
        wk->field_0x2c0 = em->pl_dist;
        if (wk->field_0x3a8 != 0) {
            if (em->pl_dist > 36000000.0f) {
                wk->field_0x3a8 = 0;
            }
            RouteCkEscEm(em, pPL, &wk->field_0x70);
        }
        break;
    case 1:
        wk->flag |= 0x8000000;
        wk->field_0x70 = wk->field_0x60;
        wk->field_0x2b8 = wk->field_0x2ac;
        wk->field_0x2bc = wk->field_0x2b0;
        wk->field_0x2c0 = wk->field_0x2b4;
        break;
    }
    if (wk->field_0x3ee != 0) {
        wk->flag |= 0x4000000;
        wk->field_0x30.x = 109672.0f;
        wk->field_0x30.y = 500.0f;
        wk->field_0x30.z = -48196.0f;
        dist = SQ_DIST_XZ(&em->pos, &wk->field_0x30);
        if (dist < 4000000.0f) {
            wk->field_0x3ee = 0;
        }
        pos = em->pos;
        pos.y += 500.0f;
        if (!SatMgr.hitCheck(pos, wk->field_0x30, NULL, NULL, 0, 0)) {
            wk->field_0x3ee = 0;
        }
    }
    if (wk->field_0x3ef != 0) {
        wk->flag |= 0x4000000;
        wk->field_0x30.x = 113323.0f;
        wk->field_0x30.y = 500.0f;
        wk->field_0x30.z = -51441.0f;
        dist = SQ_DIST_XZ(&em->pos, &wk->field_0x30);
        if (dist < 4000000.0f) {
            wk->field_0x3ef = 0;
        }
        pos = em->pos;
        pos.y += 500.0f;
        if (!SatMgr.hitCheck(pos, wk->field_0x30, NULL, NULL, 0, 0)) {
            wk->field_0x3ef = 0;
        }
    }
    if (wk->flag & 0x4000000) {
        RouteCkToPos(em, &wk->field_0x30, &wk->field_0x70, 1, &wk->field_0x378);
        wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, PI);
        wk->field_0x2bc = ABSF(wk->field_0x2b8);
        wk->field_0x2c0 = SQ_DIST_XZ(&em->pos, &wk->field_0x30);
        wk->field_0x3e4 = 1;
    }
    if (em->be_flag & 0x20000000) {
        float dy;

        if ((wk->flag & 0x8000000) && (pSUB)) {
            dy = pSUB->pos.y - em->pos.y;
            dy = ABSF(dy);
            if (dy < 1000.0f) {
                wk->field_0x70 = pSUB->pos;
                wk->field_0x2b8 = Muku(&em->pos, &wk->field_0x70, em->ang.y, PI);
                wk->field_0x2bc = ABSF(wk->field_0x2b8);
            }
        } else {
            dy = pPL->pos.y - em->pos.y;
            dy = ABSF(dy);
            if (dy < 1000.0f) {
                wk->field_0x50 = pPL->pos;
                wk->field_0x2a4 = Muku(&em->pos, &wk->field_0x50, em->ang.y, PI);
                wk->pl_ang = ABSF(wk->field_0x2a4);
                wk->field_0x70 = wk->field_0x50;
                wk->field_0x2b8 = wk->field_0x2a4;
                wk->field_0x2bc = wk->pl_ang;
                wk->field_0x2c0 = em->pl_dist;
            }
        }
    }
}
