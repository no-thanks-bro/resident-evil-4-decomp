/* main, 98.90%: only $v0 and $v1 are swapped in SYS_OFF(SYSTEM_FLAG_03), near the end.
   Known: the block from iTaskScheduler() on has exactly 3 local registers here (pG, the flags, the 1 of
   the comparison); GCC sorts up to 3 of them wrongly, 4 or more (or 2) by priority, which gives the
   original's choice. So one more, or one less, local value is missing in that block. Tried without success:
   50 forms of the flag, the test and the loop (break, do-while, for, labels, ret variable, a loop variable, switch, inline). The loop with
   `goto reset` is right: every other loop falls to 73-76%. Next: a second variable that takes a value of this block over (a copy that leaves no
   instruction, as in readEmFile and ErrCheck), or a block border between SYS_OFF and the comparison.
   Newer: a fourth value in the block does it: `u8 ret = systemResetCheck(); if (ret == 1)` gives 99.73%, all registers right, one `andi v0, 0xFF` too many (also u16, char,
   a cast). So a conversion or copy of the result that disappears only after the registers are given. Types of the function itself (s8 to long) change nothing.
   The 1 taken out of the loop (`int one = 1`) is not it: 89.9%.
   Ruled out later: a variable that is always 1 and gets no register (the cause of SndCall): the end of the loop is then right, but $v1 joins the registers for reloads and
   other places change (89.86%). `if (systemResetCheck())` without the 1 has all registers right (99.45%, one instruction short): so with one local value less it fits too.
   A result tested twice, both branches the same, bool as type of the function or of a variable: 98.90% or less.
   `light.h` moved directly in front of `filter.h` in src/main.cpp: the whole build stays identical (tried with main still INCLUDE_ASM, not landed). */
int main()
{
    systemInit();

reset:
    memset(RK_head_check, 0, sizeof(RK_head_check));
    systemStart();
    if (pRK->valid) {
        pSys->field_0x00 = pRK->field_0x18;
        pSys->language = pRK->field_0x14;
        pSys->field_0x09 = pRK->field_0x15;
        pG->field_0x7ec9 = pRK->field_0x16;
        pSys->field_0x04[0] = pRK->field_0x20;
        pSys->bright = pRK->field_0x13;
        for (int i = 0; i < 4; i++) {
            pSys->merc_point[i] = pRK->merc_point[i];
        }
        for (int i = 0; i < 2; i++) {
            pSys->merc_flag[i] = pRK->merc_flag[i];
        }
        if (Flg_ck(pRK->system_flag, SYSTEM_FLAG_00)) {
            SYS_ON(SYSTEM_FLAG_00);
        }
        if (Flg_ck(pRK->system_flag, SYSTEM_FLAG_01)) {
            SYS_ON(SYSTEM_FLAG_01);
        }
        if (Flg_ck(pRK->system_flag, SYSTEM_FLAG_13)) {
            SYS_ON(SYSTEM_FLAG_13);
        }
        if (Flg_ck(pRK->system_flag, SYSTEM_FLAG_11)) {
            SYS_ON(SYSTEM_FLAG_11);
        }
        if (Flg_ck(pRK->system_flag, SYSTEM_FLAG_08)) {
            SYS_ON(SYSTEM_FLAG_08);
        }
        if (Flg_ck(pRK->system_flag, SYSTEM_FLAG_1D)) {
            SYS_ON(SYSTEM_FLAG_1D);
        }
        if (pRK->wide_off == 0) {
            SYS_ON(SYSTEM_FLAG_1E);
        }
        if (pRK->progressive == 1) {
            SYS_ON(SYSTEM_FLAG_1F);
        }
    }
    memset(RK_head_check, 0, sizeof(RK_head_check));
    strcpy(RK_head_check, "_reset_keep_");
    cMes.setLanguage(pSys->language);
    if (SYS_CK(SYSTEM_FLAG_1C)) {
        pG->room_no = 0x120;
        pG->field_0x7ed1 = 0;
        pSys->language = 1;
        pG->field_0xb3b8 = 0;
        pG->pl_type = 0;
        DBG_OFF(DEBUG_FLAG_72);
    }
    PS2VIF1::VIF1Vu1SetMpg(MPGTYPE_NORMAL, MPGSETTING_SET);
    PS2VIF1::VIF1Vu1SetEnv(8, 0x148);
    sceDmaSend((sceDmaChan*)D0_CHCR, &ps2_normal_math_vu0_func);
    sceDmaSync((sceDmaChan*)D0_CHCR, 0, 0);
    FlushCache(0);
    TaskExec(0, (void*)Title_task, NULL);
    ClearOTagR(MainOt, MAIN_OT_NUM);
    OTW::OtReset();
    while (1) {
        memset(pG->debug_flag, 0, sizeof(pG->debug_flag));
        Render_before();
        ClearOTagR(MainOt, MAIN_OT_NUM);
        PadRead();
        Render();
        pG->field_0x8240[0]++;
        SetPrimBuffPtr();
        OTW::OtReset();
        ps2gl.put_draw_env();
        if (STA_CK(STATUS_FLAG_73)) {
            STA_OFF(STATUS_FLAG_73);
            SYS_OFF(SYSTEM_FLAG_15);
        }
        SndWatcher();
        TaskScheduler();
        if (!STA_CK(STATUS_FLAG_72)) {
            if (!SYS_CK(SYSTEM_FLAG_0B) || STA_CK(STATUS_FLAG_0D)) {
                IdSys.move();
            }
            if (!SYS_CK(SYSTEM_FLAG_0B) || STA_CK(STATUS_FLAG_0D)) {
                IdSys.trans();
            }
        }
        if (!SYS_CK(SYSTEM_FLAG_0B)) {
            Trans();
        }
        Dvd.Watcher();
        FadeControl(0);
        cMes.Move1();
        cMes.Trans();
        CinescoMove();
        if (!DBG_CK(DEBUG_FLAG_10)) {
            Draw_cinesco();
        }
        FadeControl(1);
        if (STA_CK(STATUS_FLAG_72)) {
            IdSys.move();
            IdSys.trans();
        }
        iTaskScheduler();
        Render_done();
        DrawOTag(&MainOt[MAIN_OT_NUM - 1]);
        cMes.Move2();
        DC.check();
        Render_swap();
        PPCSync();
        ps2gl.dma_request();
        systemVSyncPost();
        ADXM_ExecMain();
        SYS_OFF(SYSTEM_FLAG_03);
        if (systemResetCheck() == 1) {
            goto reset;
        }
    }
}
