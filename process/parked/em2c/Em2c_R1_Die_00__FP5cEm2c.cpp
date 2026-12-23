/* Best: 97.1%, code: one instruction short.
   Next: the store of the flag of atari_info stays in front of the call of EmSetDie in the game, ours moves it into its delay slot; written out (&= ~0x300) and as off() both tried. */
void Em2c_R1_Die_00(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        EmSetDie(em);
        EmReserveDropItem(em);
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        EffectEspDelete(0, wk->field_0x827, em, NULL);
        EffectEspgenDelete(0, wk->field_0x827, em);
        EffectEfmDelete(0, wk->field_0x827, em);
        if (em->be_flag & 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x24, 0x31, 0, 0, NULL, NULL);
        }
        wk->field_0x4 = 30;
        wk->field_0x8 = 150;
        wk->field_0x694 = 1.0f;
        em->r_no[2]++;
        break;
    }
}
