/* Best: 97.1%, order: one load two places too early.
   Next: the load of em->model_info stands behind the store to pG->room_flag in the game. */
void Em2cTexBlendSet(cEm2c* em)
{
    EM2C_WORK* wk = &em->wk;
    TEXBLEND_TBL* tbl = &wk->tex_blend;

    wk->flag |= 0x800;
    wk->field_0x6d4 = 900;
    pG->room_flag[0] |= 0x80000000;
    if (wk->tex_render) {
        em->model_info->setTexBlendTbl(tbl);
        em->model_info->setBlendRatio(0xFF);
        em->model_info->setBlendType((TEXANM_BLND_TYPE)2);
        em->model_info->field_0x34 = 3;
    }
}
