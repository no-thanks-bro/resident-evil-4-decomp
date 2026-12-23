/* SetRack (em_rack), parked at 97.9%, class order.
   Left: the two constants of be_flag (the game: 0x1000000 first, but in v1, then 0x10 in v0), and `mov.s f17, f16` in the slot of
   atari_info.init. `wk->glass = 0.0f` written as it is gives one register f20 for all zeros (87.9%); the game has `sw $zero`,
   so that zero is not the constant 0.0f of the others. Tried: order of the statements, locals for the arguments of init,
   both flags in one statement or through a variable, inline methods for them, a loop or a chain for `eat` (all worse or the same).
   Next: both left places are in the block from setStatus to init; look for something there that is optimized away. */
cEmRack* SetRack(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 no)
{
    cEmRack* em = (cEmRack*)EmMgr.create(0x55);
    if (em == NULL) {
        return NULL;
    }
    EM_RACK_WORK* wk = &em->wk;
    wk->no = no;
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
    EtcSetAddAmb(em, (ETC_AMB_KIND)8);
    wk->eff = 0xFF;
    em->field_0x11d = type;
    switch (em->field_0x11d) {
    case 0:
    default:
        wk->w = 700.0f;
        wk->h = 1000.0f;
        wk->d = 400.0f;
        break;
    case 1:
        wk->w = 700.0f;
        wk->h = 2000.0f;
        wk->d = 400.0f;
        break;
    case 2:
        wk->w = 750.0f;
        wk->h = 1500.0f;
        wk->d = 750.0f;
        break;
    case 3:
        wk->w = 600.0f;
        wk->h = 4100.0f;
        wk->d = 600.0f;
        break;
    case 5:
        wk->w = 600.0f;
        wk->h = 2400.0f;
        wk->d = 600.0f;
        break;
    case 4:
        wk->w = 1650.0f;
        wk->h = 2250.0f;
        wk->d = 1400.0f;
        break;
    }
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 0x10);
    em->target_kind = 0;
    em->target.x = 0.0f;
    em->target.y = 0.0f;
    em->target.z = 0.0f;
    em->setStatus((EM_STATUS)1);
    em->setStatus((EM_STATUS)0xB);
    em->range_flag = 0;
    em->be_flag &= ~0x10;
    em->be_flag &= ~0x1000000;
    em->atari_info.init(0.0f, wk->h * 0.5f, 0.0f, wk->w - 100.0f, wk->d - 100.0f, wk->d - 100.0f, wk->h * 0.5f, 0, 2, 0);
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->atari_info.offSca();
    wk->field_0x124 = 0;
    wk->eat[2] = NULL;
    wk->eat[1] = NULL;
    wk->eat[0] = NULL;
    initYarare(em);
    wk->flag = 0;
    *(s32*)&wk->glass = 0;
    if (em->field_0x11d == 1) {
        wk->glass = 1.0f;
    }
    wk->no = no;
    u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
    if (flg && *flg & 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->setRno(1, 2, 0, 4);
    } else {
        em->setRno(1, 0, 0, 0);
    }
    setAt(em);
    return em;
}
