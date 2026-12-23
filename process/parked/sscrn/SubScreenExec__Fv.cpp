/* SubScreenExec__Fv, 0x1739a0. Best 99.18% [regs] as it stands here (730 of 730 instructions; includes are in src/sscrn.cpp).
   Left: 8 places in the copy of the second matrix (`field_0x1e0 = pSUB->field_0x10`): the game has the counter in a3 and -1 in t0, ours the
   other way round. The first copy is equal.
   Why `goto loop`: with `for (;;)`, `while (1)`, `do {} while (1)` all is equal but the registers s1 and s2 are exchanged (87.8%), because
   uses inside a loop count more. In a form without loop the work gets s1 as in the game. When it matches so: mark it FAKE or find the real form.
   Tried for the matrix: a local cPlayer*, an inline function with references, `!= NULL`. */
/* The task of the screens: it stops the game, sets the memory up and starts the module of the screens. */
void SubScreenExec()
{
    int step = 0;
    int wait = 0;
    SUB_SCREEN* wk = &SubScreenWk;

loop:
    {
        switch (step) {
        case 0:
            while (!DvdQueueIsEmpty()) {
                TaskSleep(1);
            }
            if (data_read) {
                SubScreenAramRead(0);
            }
            SndSubScreenInit();
            wk->field_0x48 = 0;
            if (subscreenOpenSndCk()) {
                SndCall(0, 2, NULL, 0, 0, NULL);
            }
            wk->field_0x2d9 = 0;
            wk->field_0x2da = 0;
            if (pSUB && pSUB->id == 3) {
                wk->field_0x22c = SubCharCheckHealing();
            } else {
                wk->field_0x22c = 0;
            }
            STA_ON(STATUS_FLAG_0D);
            STA_OFF(STATUS_FLAG_17);
            SPF_ON(STOP_FLAG_17);
            SPF_OFF(STOP_FLAG_04);
            wk->field_0x1a0 = pPL->field_0x10;
            if (pSUB) {
                wk->field_0x1e0 = pSUB->field_0x10;
            }
            wk->camera = pG->camera;
            wk->field_0x220 = subscreenMapNo();
            wk->field_0x222 = subscreenRoomNo(pG->room_no);
            FadeOut(0, 3);
            step++;
        case 1:
            if (Fade[0].flag & 1) {
                break;
            }
            step++;
        case 2:
            g_r22c_disp = 0;
            if (pG->room_no == 0x22C && IdSys.setCk((ID_CLASS)0x2C)) {
                ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)0x2C);

                g_r22c_disp = 1;
                g_r22c_time = unit->field_0xa6;
                IdTexRelease((TEX_OWNER)6);
                IdSys.kill(0xFF, (ID_CLASS)0x2C);
            }
            pG->field_0x7ee2 = WeaponId2WeaponNo(ItemMgr.weapon_id);
            pG->field_0x7ee3 = WeaponId2WeaponType(ItemMgr.weapon_id);
            if (STA_CK(STATUS_FLAG_19)) {
                CamCtrl.saveScopeParam();
                CamCtrl.endScope();
                wk->field_0x224 = 1;
                if (STA_CK(STATUS_FLAG_25)) {
                    wk->field_0x224 = 2;
                    STA_OFF(STATUS_FLAG_25);
                }
            } else {
                wk->field_0x224 = 0;
            }
            if (STA_CK(STATUS_FLAG_15)) {
                CamCtrl.GetBinocularIDAddr(wk->field_0x284, wk->field_0x288);
                CamCtrl.LowerBinocular();
                wk->field_0x225 = 1;
            } else {
                wk->field_0x225 = 0;
            }
            if (ItemMgr.num(0xFE)) {
                wk->field_0x228 = 1;
            } else {
                wk->field_0x228 = 0;
            }
            wk->field_0x227 = 0;
            if (itemType(ItemMgr.weapon_id) == 3) {
                if (pG->field_0x7eea != 1) {
                    wk->field_0x227 = 1;
                }
            }
            wk->field_0x3e4 = 0;
            wk->field_0x3e8 = 0;
            wk->field_0x54 = pG->disp_flag[0];
            Flg_set(pG->disp_flag, 0xFFFFFFFF);
            DPF_OFF(DISP_FLAG_0F);
            DPF_OFF(DISP_FLAG_12);
            DPF_OFF(DISP_FLAG_14);
            DPF_OFF(DISP_FLAG_05);
            STA_ON(STATUS_FLAG_3E);
            wait = 0;
            step++;
            break;
        case 3:
            if (wait++ > 0) {
                step++;
            }
            break;
        case 4:
            if (SYS_CK(SYSTEM_FLAG_01)) {
                IdTexRelease((TEX_OWNER)6);
            }
            if (wk->field_0x2c == 0x20) {
                PS2VIF1::VIF1Vu1SetMpg((MPGTYPE)8, (MPGSETTING)1);
                STA_ON(STATUS_FLAG_09);
            } else {
                PS2VIF1::VIF1Vu1SetMpg((MPGTYPE)13, (MPGSETTING)1);
            }
            Cckpt.saveCountDown();
            systemVISetBlack(1);
            systemVISetBlack(0);
            DPF_ON(DISP_FLAG_15);
            FadeKill((FADE_NO)1);
            switch (wk->field_0x2c) {
            case 0x02:
            case 0x10:
            case 0x20:
            case 0x40:
            case 0x80:
                break;
            default:
                FadeIn(0, 3);
                break;
            }
            wk->field_0x226 = STA_CK(STATUS_FLAG_23); /* always 0: the bit does not fit into the byte */
            STA_OFF(STATUS_FLAG_23);
            TaskSuspend(0);
            wk->field_0x230 = SS_DATA_ADR;
            DC.active = false;
            if (wk->field_0x2c & 0x10) {
                wk->field_0x238 = wk->field_0x234 + 0x50000;
            } else if (wk->field_0x2c & 0x20) {
                wk->field_0x238 = wk->field_0x244;
            } else {
                wk->field_0x238 = wk->field_0x244 + 0xE8000;
            }
            if (wk->field_0x2c & 0x30) {
                MemCreateHeap(12, (void*)(wk->field_0x230 + wk->field_0x238), (void*)(wk->field_0x230 + 0x1A8000));
            } else {
                MemCreateHeap(12, (void*)(wk->field_0x230 + wk->field_0x238), (void*)(wk->field_0x230 + 0x182000));
            }
            MemSetCurrentHeap(12);
            if (wk->field_0x248 >= 0) {
                wk->field_0x248 = wk->field_0x23c + wk->field_0x230;
                wk->field_0x24c = (u32*)(wk->field_0x240 + wk->field_0x230);
                wk->field_0x250 = (u32*)(wk->field_0x244 + wk->field_0x230);
            }
            cMes.DeleteAll();
            if (isJapanese()) {
                cMes.setupFont(28, 28, (u8*)DataAdr(wk->field_0x24c, 4), 3);
            }
            cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)2);
            cMes.setLayout(7, (MessageControl::LAYOUT_TYPE)2);
            if (wk->field_0x2c == 0x20) {
                IdSub.gameInit(0x80);
            } else {
                IdSub.gameInit(0x200);
            }
            IdTexDataLoad(DataAdr(wk->field_0x24c, 6), (TEX_OWNER)8);
            if (wk->field_0x2c == 0x20) {
                IdNum.gameInit(0);
            } else {
                IdNum.gameInit(0x1B2);
            }
            ssPrim.init(0x10000);
            if (wk->field_0x2c != 0x20) {
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 7), 0xFF, (ID_CLASS)2, 13, 7, 0);
                if (!(wk->field_0x2c & 0x10)) {
                    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 11), 0xFF, (ID_CLASS)0, 8, 0, 0);
                }
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 17), 0xFF, (ID_CLASS)4, 13, 9, 0);
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 9), 0xFF, (ID_CLASS)1, 3, 3, 0);
            }
            switch (wk->field_0x2c) {
            case 0x02:
                IdSys.dispSw((ID_CLASS)0x21, false);
                IdSys.dispSw((ID_CLASS)0x32, false);
            case 0x04:
            case 0x40:
            case 0x80:
                IdSys.dispSw((ID_CLASS)0x21, true);
                IdSys.dispSw((ID_CLASS)0x32, true);
                IdSub.dispSw((ID_CLASS)0, false);
                break;
            case 0x10:
                IdSub.dispSw((ID_CLASS)1, true);
                IdSub.dispSw((ID_CLASS)2, true);
                break;
            case 0x20:
                break;
            default:
                IdSys.dispSw((ID_CLASS)0x21, true);
                IdSys.dispSw((ID_CLASS)0x32, true);
                IdSub.dispSw((ID_CLASS)0, true);
                break;
            }
            switch (wk->field_0x2c) {
            case 0x04:
            case 0x40:
            case 0x80:
                IdSys.dispSw((ID_CLASS)0x34, true);
                break;
            case 0x02:
                IdSys.dispSw((ID_CLASS)0x34, false);
                break;
            }
            Cckpt.life_meter.fix(0);
            if (wk->field_0x2c != 0x20) {
                wk->field_0x2ac = 0xBE0800;
            }
            if (wk->field_0x2c == 2) {
                wk->field_0x2d4 = wk->field_0x2d5 = 2;
            } else {
                wk->field_0x2d4 = wk->field_0x2d5 = 1;
            }
            wk->field_0x28 = 1;
            wk->field_0x44 = 0;
            wk->field_0x4c = 0;
            LightMgr.inSscrn();
            LightMgr.create(cLightMgr::LIT_TYPE_0, 9, -2, 0);
            for (int i = 0; i < 8; i++) {
                wk->light[i] = NULL;
            }
            step++;
        case 5:
            SPF_OFF(STOP_FLAG_00);
            TaskChain((void*)((OSModuleHeader*)wk->field_0x3dc)->prolog, NULL);
            break;
        }
        TaskSleep(1);
    }
    goto loop;
}
