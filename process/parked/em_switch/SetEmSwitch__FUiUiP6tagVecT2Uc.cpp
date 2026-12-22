/* SetEmSwitch__FUiUiP6tagVecT2Uc: 96.45%: at atari_info.init the game loads 0 into $f12 and copies it to $f20 ($s0, $a2, $a3 are set earlier too), ours the other way round.
   Without effect: a variable for the zero, a pointer to atari_info, whole numbers as arguments. Worse: off(), pos set z, y, x or in a chain. */
cEmSwitch* SetEmSwitch(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 no)
{
    u16* flg = GetEtcFlgPtr(no, pG->room_no);
    if (flg && *flg & 1) {
        return NULL;
    }
    cEmSwitch* em = (cEmSwitch*)EmMgr.createBack(0x5B);
    if (em == NULL) {
        return NULL;
    }
    EM_SWITCH_WORK* wk = &em->wk;
    wk->no = no;
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return em;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 0x10);
    em->atari_info.init(0.0f, 0.0f, -700.0f, 350.0f, 700.0f, 700.0f, 2000.0f, 0, 2, 0);
    em->atari_info.flag &= ~0x300;
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->setStatus((EM_STATUS)1);
    em->setStatus((EM_STATUS)0xB);
    YarareInitCube(em, 0.0f, -300.0f, 0.0f, 250.0f, 600.0f, 200.0f, 0, 1);
    em->hp = 0;
    em->max_hp = 1000;
    if (pos) {
        em->pos = *(Vec*)pos;
    } else {
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
    }
    em->old_pos = em->pos;
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    wk->status = 1;
    wk->open = 1;
    wk->barred = NULL;
    wk->barred2 = NULL;
    wk->connect = NULL;
    wk->mode = 0;
    wk->shoot = 1;
    wk->barrel = 0;
    wk->barrel_time = 0;
    wk->dist = 1500.0f;
    em->setActButton(true);
    em->setRno(1, 0, 0, 0);
    return em;
}
