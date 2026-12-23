/* SetDoor, best 90.0% [flow], 280 instructions against 277. Everything is right but for the constant 0.0f: ours keeps it in $f20
   from the third argument of atari_info.init to v.y and v.z; the game makes it anew (mtc1 zero,f14; sw zero). With another constant
   in init the rest matches but for one branch of wk->dir (95.7%).
   Tried: v in another order, through a pointer, an initializer, in a block, at the top, set by an inline; init or the matrix part as
   an inline; do/while(0) around parts; setTarget written out.
   `initYarare` gets its `static` back when this function is C++; `door_mirror` is used only here.
   Next: something between init and v that ends the block for the first cse pass. */
cEmDoor* SetDoor(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 etc)
{
    cEmDoor* em = (cEmDoor*)EmMgr.createBack(0x51);
    if (em == NULL) {
        return NULL;
    }
    EM_DOOR_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *(Vec*)pos;
    }
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return NULL;
    }
    em->field_0x11d = type;
    switch (em->field_0x11d) {
    default:
        wk->height = 2300.0f;
        wk->width = 650.0f;
        break;
    case 6:
        wk->height = 4400.0f;
        wk->width = 650.0f;
        em->field_0x11d = 1;
        break;
    }
    em->field_0x314 = (s32)door_mirror;
    EtcSetAddAmb(em, (ETC_AMB_KIND)2);
    wk->eff = 0xFF;
    em->atari_info.init(-wk->width, wk->height * 0.5f, 0.0f, wk->width + 50.0f, 150.0f, 150.0f, wk->height * 0.5f + 50.0f, 0, 2, 0);
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->atari_info.offSca();
    em->setStatus((EM_STATUS)5);
    wk->sat = NULL;
    wk->eat[2] = NULL;
    wk->eat[1] = NULL;
    wk->eat[0] = NULL;
    wk->eat[3] = NULL;
    wk->eat[4] = NULL;
    initYarare(em);
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 3000.0f }, 0x10);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus((EM_STATUS)1);
    em->setStatus((EM_STATUS)0xB);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~0x10;
    wk->lock_ang = 0.0f;
    wk->lock_back_ang = 0.0f;
    wk->chain_ang = 0.0f;
    wk->lock_hp = 0;
    wk->lock_back_hp = 0;
    wk->chain_hp[0] = 0;
    wk->chain_hp[1] = 0;
    wk->chain_hp[2] = 0;
    wk->lock = NULL;
    wk->lock_back = NULL;
    wk->chain = NULL;
    wk->se_cancel = 0;
    wk->flag = 0;
    wk->key = KEY_FLAG_NONE;
    wk->field_0x434 = Rnd() % 5;
    wk->board_hp = (int)((Rnd() & 1) + 1);
    wk->field_0x4f4 = 0;
    wk->pair = NULL;
    wk->se_id = 0;
    wk->base_ang = em->ang.y;
    PSMTXRotRad(wk->mat, 'y', wk->base_ang);
    TransMatrix(wk->mat, em->pos);
    Vec v;
    v.x = -wk->width;
    v.y = 0.0f;
    v.z = 0.0f;
    PSMTXMultVec(wk->mat, &v, &v);
    TransMatrix(wk->mat, v);
    PSMTXInverse(wk->mat, wk->inv_mat);
    wk->etc = etc;
    u16* flg = GetEtcFlgPtr(wk->etc, pG->room_no);
    if (flg && *flg & 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->setRno(1, 4, 0, 0);
        em->clearStatus((EM_STATUS)5);
        if (flg && *flg & 0xC0) {
            if (!(*flg & 0x40)) {
                wk->dir = 1;
            } else {
                wk->dir = 0;
            }
            em->setRno(1, 9, 0, 0);
        }
    } else {
        em->setRno(1, 0, 0, 0);
        em->setStatus((EM_STATUS)5);
    }
    if (em->hp > 0) {
        setSat(em);
    }
    return em;
}
