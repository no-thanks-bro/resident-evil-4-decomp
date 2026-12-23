/* 99.14%, regs: three places, f2 for the product `Muku * K` in case 1.
   Tried: the angle in a variable of its own and in the member, both orders of the sum.
   Next: `ang = Muku(..); ang = ang * K;` with a second variable for the mixed value. */
void Em2b_R1_05(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec* pos;
    float ang;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        wk->walk_mot = EmMotion(em, 32);
        wk->walk_mot_l = EmMotion(em, 33);
        wk->walk_mot_r = EmMotion(em, 34);
        wk->walk_seq = EmMotion(em, 105);
        wk->walk_seq_l = NULL;
        wk->walk_seq_r = NULL;
        switch (wk->foot) {
        case 0:
        default:
            wk->walk_flag = 0x41;
            break;
        case 1:
            wk->walk_flag = 1;
            break;
        }
        wk->aim_hokan = 10;
        wk->aim_frame = 0;
        wk->aim_ang = Muku(&em->pos, &wk->goal, em->ang.y, RAD(90.0f)) * (-255.0f / RAD(90.0f));
        if (wk->aim_ang > 255.0f) {
            wk->aim_ang = 255.0f;
        }
        if (wk->aim_ang < -255.0f) {
            wk->aim_ang = -255.0f;
        }
        wk->timer = 60;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            ang = Muku(&em->pos, &wk->goal, em->ang.y, RAD(90.0f)) * (-255.0f / RAD(90.0f));
            wk->aim_ang = wk->aim_ang * 0.9f + ang * 0.1f;
            if (wk->aim_ang > 255.0f) {
                wk->aim_ang = 255.0f;
            }
            if (wk->aim_ang < -255.0f) {
                wk->aim_ang = -255.0f;
            }
        }
        Em2bWalkMotionSet(em, wk->walk_mot, wk->walk_mot_l, wk->walk_mot_r, wk->walk_seq, wk->walk_seq_l, wk->walk_seq_r, wk->walk_flag);
        if (em->motion.field_0xcc & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x14);
                Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 0);
                parts = em->getPartsPtr(0x15);
                Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 0);
                Em2bHouseBreak(em, &parts->world, 3000.0f);
            } else {
                parts = em->getPartsPtr(0x18);
                Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 0);
                parts = em->getPartsPtr(0x19);
                Em2bAtkHitCk(em, &parts->world, &parts->field_0xb0, 0);
                Em2bHouseBreak(em, &parts->world, 3000.0f);
            }
        }
        if (em->motion.field_0xcc & 2) {
            if (em->motion.flag & 0x40) {
                pos = &em->getPartsPtr(0x15)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 5, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                pos = &em->getPartsPtr(0x19)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 5, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if ((em->motion.field_0xcc & 0x20) && wk->atk_hit) {
            em->r_no[2]++;
            break;
        }
        if ((em->motion.field_0xcc & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 1;
            break;
        case 1:
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 44), EmMotion(em, 115), 30, flag, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
        }
        break;
    }
}
