/* SubScreenExit__Fv, 0x1745f8. Best 91.55% [order] as it stands here (497 of 497 instructions; includes are in src/sscrn.cpp).
   Left: 1. `pG->field_0x7eea != 1` in case 4: the game loads the 1 before pG. A variable `int ashley = 1;` before it gives that order.
   2. Registers: the work has to be in s2, `step` and the pPL of the weapon loop in s1; ours has them exchanged.
   3. `lui a1, %hi(pG)` for the three STA_ON/STA_OFF before outSscrn; ours a0.
   Tried: for/while/do/goto as loop (goto does not help here), an inline function for the weapon, other types of wep_*.
   `wep_level` as `?:` was worth 3%. */
/* The task that closes the screens: the game gets its memory and its data back. */
void SubScreenExit()
{
    int step = 0;
    int wait = 0;
    SUB_SCREEN* wk = &SubScreenWk;
    int wep_no = 0;
    int wep_type = 0;
    int wep_level = 0;

    for (;;) {
        switch (step) {
        case 0:
            if (!(wk->field_0x34 & 8)) {
                SndCall(0, 3, NULL, 0, 0, NULL);
            }
            cMes.Delete(0);
            wep_no = WeaponId2WeaponNo(ItemMgr.weapon_id);
            wep_type = WeaponId2WeaponType(ItemMgr.weapon_id);
            wep_level = ItemMgr.equip ? ItemMgr.equip->bulletType() : 0;
            goto next;
        case 2: {
            int id;

            SubScreenExitCore(wk);
            switch (pG->field_0x7eea) {
            case 0:
            case 1:
                id = DvdRead(ss_pzzl_dat[pSys->field_0x08], wk->field_0x244 + SS_DATA_ADR, 0, 0, 0, 1,
                    SOURCE_FILE, 0x585);
                break;
            default:
                id = DvdRead(omk_pzzl_dat[pSys->field_0x08], wk->field_0x244 + SS_DATA_ADR, 0, 0, 0, 1,
                    SOURCE_FILE, 0x589);
                break;
            }
            Dvd.ReadCheck(id, NULL, NULL, NULL);
            DPF_OFF(DISP_FLAG_15);
        }
        next:
            wait = 0;
            step++;
            break;
        case 1:
        case 3:
            if (wait++ > 0) {
                step++;
            }
            break;
        case 4: {
            PS2VIF1::VIF1Vu1SetMpg((MPGTYPE)13, (MPGSETTING)2);
            STA_OFF(STATUS_FLAG_09);
            if (pG->field_0x7eea != 1) {
                bool change = false;

                if (pG->field_0x7ee2 != wep_no || pG->field_0x7ee3 != wep_type || pG->field_0x7ee4 != wep_level) {
                    change = true;
                }
                if (pG->field_0x7ee2 == 0x30 && ItemMgr.num(0x11) == 0) {
                    change = true;
                }
                if (change) {
                    if (wk->field_0x30 & 2) {
                        ItemMgr.arm(NULL);
                        wep_no = WeaponId2WeaponNo(ItemMgr.weapon_id);
                        wep_type = WeaponId2WeaponType(ItemMgr.weapon_id);
                        wep_level = 0;
                    }

                    cPlayer* pl = pPL;

                    SndBlkStop(2);
                    pl->weaponRelease();
                    pl->weaponLoad(wep_no, wep_type);
                    pG->field_0x7ee4 = wep_level;
                    pl->weaponInit();
                    wk->field_0x224 = 0;
                    wk->field_0x227 = 0;
                }
            }
            do {
                TaskSleep(1);
            } while (!DvdQueueIsEmpty());

            bool costume = false;

            if (pG->field_0x7eea == 0) {
                if (ItemMgr.num(0xFE)) {
                    if (wk->field_0x228 == 0) {
                        costume = true;
                    }
                } else {
                    if (wk->field_0x228 == 1) {
                        costume = true;
                    }
                }
            }
            if (costume) {
                PlSetCostume();
                PlChangeData();
            }
            if (wk->field_0x3e4) {
                PlMotionReset();
            }
            if (wk->field_0x3e8) {
                SubCharMotionReset();
            }
            systemVISetBlack(1);
            systemVISetBlack(0);
            pG->camera = wk->camera;
            View.move();
            pG->disp_flag[0] = wk->field_0x54;
            if (!wk->field_0x225) {
                SPF_OFF(STOP_FLAG_00);
            }
            STA_OFF(STATUS_FLAG_3E);
            if (wk->field_0x226) {
                STA_ON(STATUS_FLAG_23);
            }
            for (u32 i = 0; i < 10; i++) {
                if (pPL->field_0x958->field_0x34) {
                    pPL->field_0x958->field_0x34->move();
                }
            }
            IdSys.dispSw((ID_CLASS)0x21, true);
            IdSys.dispSw((ID_CLASS)0x32, true);
            IdSys.dispSw((ID_CLASS)0x34, true);
            Cckpt.life_meter.fix(0);
            if (wk->field_0x224) {
                CamCtrl.startScope(NULL, NULL);
                CamCtrl.loadScopeParam();
            }
            if (wk->field_0x225) {
                Vec pos = { -38027.0f, 1891.0f, 11114.0f };
                Vec target = { -3573.0f, 2400.0f, 2113.0f };

                CamCtrl.HoldBinocular(wk->field_0x284, wk->field_0x288, &pos, &target);
                CamCtrl.SetBinocularRange(-0.05992f, 0.2645f, -0.2532f, 0.14943f);
            }
            if (wk->field_0x227 && ItemMgr.bulletNumCurrent()) {
                PlReloadBullet();
            }
            cMes.roomInit();
            if (SYS_CK(SYSTEM_FLAG_01)) {
                mercId.set();
            }
            Cckpt.loadCountDown();
            FadeSet(0, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, 6, 0, 0x80000002);
            TaskSignal(0);
            SndSubScreenExit();
            STA_ON(STATUS_FLAG_06);
            STA_ON(STATUS_FLAG_17);
            STA_OFF(STATUS_FLAG_45);
            LightMgr.outSscrn(wk->field_0x224 == 2 ? 2 : CamCtrl.area_no != -1);
            if (wk->field_0x30 & 1) {
                SceEventEnd(0);
                wk->field_0x2c = 0;
            } else {
                pG->stop_flag[0] = wk->field_0x50;
                wk->field_0x2c = 0;
            }
            wk->field_0x30 = 0;
            if (isJapanese()) {
                cMes.setupFont(28, 28, (u8*)pG->field_0x44, 2);
            }
        }
        case 5:
            TaskExit();
            return;
        }
        TaskSleep(1);
    }
}
