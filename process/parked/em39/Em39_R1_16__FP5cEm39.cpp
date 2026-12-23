/* 99.0% [regs]. First draft, compiled once, nothing tried yet. Left: other registers at 3 places; probably the LIMIT_ANGLE with $f5 for $f4 as in Em39_R1_0B. */
void Em39_R1_16(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Mtx mtx;
    Vec ofs;
    float ang;

    wk->flag |= 0x100;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        if (fabsf(Muku(&em->pos, &wk->field_0x810, em->ang.y, PI)) < PI / 2.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 106), EmMotion(em, 107), 10, 1, 0);
            wk->field_0x18 = (wk->field_0x810.y - em->pos.y + 1000.0f) * (1.0f / 190.0f);
            wk->field_0x30.x = 0.0f;
            wk->field_0x30.y = wk->field_0x18 * 19.0f;
            wk->field_0x30.z = 0.0f;
            em->r_no[3] = 0;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 104), EmMotion(em, 105), 10, 1, 0);
            wk->field_0x18 = (wk->field_0x810.y - em->pos.y + 1000.0f) * (1.0f / 171.0f);
            wk->field_0x30.x = 0.0f;
            wk->field_0x30.y = wk->field_0x18 * 18.0f;
            wk->field_0x30.z = 0.0f;
            em->r_no[3] = 1;
        }
        PSMTXRotRad(mtx, 'y', GetXZAngle(&em->pos, &wk->field_0x810));
        TransMatrix(mtx, em->pos);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 1500.0f;
        PSMTXMultVec(mtx, &ofs, &ofs);
        PSVECSubtract(&wk->field_0x810, &ofs, &wk->field_0x20);
        wk->field_0x20.y = 0.0f;
        em->r_no[2]++;
    case 1:
        if (em->r_no[3]) {
            em->ang.y += Muku2(em->ang.y, GetXZAngle(&wk->field_0x810, &em->pos), RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else {
            em->ang.y += Muku(&em->pos, &wk->field_0x810, em->ang.y, RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 0x40) {
            if (em->motion.field_0xcc & 0x10) {
                PSVECAdd(&em->pos, &wk->field_0x30, &em->pos);
                wk->field_0x30.y -= 1000.0f / 28.0f;
            } else {
                PSVECAdd(&em->pos, &wk->field_0x30, &em->pos);
                wk->field_0x30.y -= wk->field_0x18;
            }
            PSVECScale(&wk->field_0x20, &ofs, 0.1f);
            PSVECAdd(&em->pos, &ofs, &em->pos);
            PSVECSubtract(&wk->field_0x20, &ofs, &wk->field_0x20);
            wk->flag |= 0x1000000;
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            wk->flag |= 0x8000;
            if (wk->flag & 0x400000) {
                wk->flag |= 0x40000;
                if (!(wk->flag & 0x80000)) {
                    em->dmg_info.time = 30;
                }
            }
            wk->flag |= 0x400000;
            if (Em39GotoCk(em)) {
                break;
            }
            if (Rnd() % 10 >= 5 && em->pl_dist > 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x23;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            }
        }
        break;
    }
}
