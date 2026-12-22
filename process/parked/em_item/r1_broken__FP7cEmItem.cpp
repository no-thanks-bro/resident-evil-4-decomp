/* r1_broken__FP7cEmItem: late load of pG, behind the store to be_flag: 92.68%, everything else fits. */
static void r1_broken(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;
    u16* flg;

    switch (em->r_no[2]) {
    case 0:
        wk->status = 2;
        em->hp = 0;
        em->be_flag &= ~2;
        flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        em->r_no[2]++;
    case 1:
        em->be_flag |= 0x4000;
        break;
    }
}
