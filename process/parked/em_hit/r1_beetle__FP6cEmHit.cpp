/* r1_beetle__FP6cEmHit: 96.15% with the ABSF of vu0math.h; MATCH when its asm is not `volatile`: asm("abs.s %0, %1" : "=&f"(x) : "f"(x)).
   The game loads the constant between the call of Muku and abs.s, over a volatile asm nothing is moved. */
/* A beetle: it flies away when the player shoots or comes near. */
static void r1_beetle(cEmHit* em)
{
    EM_HIT_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, wk->motion[0], NULL, 0, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->hp <= 0) {
            em->r_no[2]++;
        } else if (ABSF(Muku(&pPL->pos, &em->pos, em->ang.y, PI)) < PI / 6 && em->pl_dist < 2250000.0f) {
            em->hp = 0;
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, wk->motion[1], NULL, 0, 1, 0x1F);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, wk->motion[2], NULL, 3, 5, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = 10.0f;
        wk->speed.z = 10.0f;
        PSMTXMultVecSR(em->field_0x10, &wk->speed, &wk->speed);
        wk->time = 300;
        em->r_no[2]++;
    case 5:
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        wk->speed.y = wk->speed.y * 0.9f + 4.0f;
        wk->speed.z = wk->speed.z * 0.9f + 4.0f;
        MotionMove(em, NULL);
        if (wk->time) {
            wk->time--;
            break;
        }
        em->field_0x188 -= 0.1f;
        if (em->field_0x188 <= 0.0f) {
            em->field_0x188 = 0.0f;
            em->be_flag &= ~2;
            em->r_no[2]++;
        }
        break;
    }
    em->partsWorldCalc();
}
