/* 98.8% [flow]. First draft, compiled once, nothing tried yet. Left: +bnez for beql, one operation too many. */
void Em39_R1_0F(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    int no;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        no = Rnd() & 1;
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = 2000.0f;
        pos1.y = 1500.0f;
        pos1.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            no = 0;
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
            no = 1;
        }
        if (em->pl_dist > 6250000.0f && em->pl_dist < 12250000.0f) {
            no = 2;
        }
        if (em->r_no[3]) {
            no = 2;
        }
        switch (no) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 111), EmMotion(em, 112), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xB, 0, 0, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 109), EmMotion(em, 110), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xA, 0, 0, em, NULL);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 113), EmMotion(em, 114), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xC, 0, 0, em, NULL);
            break;
        }
        em->dmg_info.time = 20;
        wk->field_0x4 = 20;
        em->r_no[3]++;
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
            break;
        }
        if (!(em->motion.field_0xcc & 4)) {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1) {
            if (Em39NextAct(em)) {
                break;
            }
            if (Rnd() % 10 < 5) {
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            if (Em39DoorCk(em)) {
                break;
            }
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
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
