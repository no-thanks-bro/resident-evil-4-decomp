/* 84.3%, class regs. Only registers from `select` on: the game has it in $s1 and the pointer to the message in $s0, and it keeps
   `&cMes` in $s3 over the loop, where this form makes it anew in the loop and keeps 450 instead. Tried: 192 forms (accessors of
   MessageControl, `s8` or `int`, place of `i`). `tvModeWide` is the same code. */
static void tvModeProgressive(TV_MODE_WORK* wk)
{
    static u32 time;
    static u32 request;
    static bool draw;
    char name[0x20];
    s8 select;
    u32 adr;
    TEXHeader* tex;
    int x = 0;
    int y = 56;
    int w = 512;
    int h = 336;

    switch (wk->r_no_1) {
    case 0: {
        MesData.adr[0] = DataAdr(pG->field_0x50, 28);
        MesData.field_0x18[0] = 0;
        cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)3);
        cMes.MesSet(0, 100, 60, 0x1400000 | MES_ATTR, 0, 0, 1);
        time = 0;
        while ((select = cMes.getMes(0)->field_0xf1) == 0) {
            TaskSleep(1);
        }
        cMes.DeleteAll();
        TaskSleep(1);
        SYS_ON(SYSTEM_FLAG_15);
        TaskSleep(1);
        ClearVRAM(0, 0, 0, 0);
        TaskSleep(1);
        SYS_OFF(SYSTEM_FLAG_15);
        RESET_KEEP* rk = pRK;
        if (select == 1) {
            rk->progressive = 1;
            SYS_ON(SYSTEM_FLAG_1F);
            SndCall(0, 4, NULL, 0, 0, NULL);
        } else {
            rk->progressive = 0;
            SYS_OFF(SYSTEM_FLAG_1F);
            SndCall(0, 4, NULL, 0, 0, NULL);
        }
        TaskSleep(1);
        wk->r_no_1++;
        break;
    }
    case 1:
        if (pRK->progressive == 1) {
            draw = false;
            if (pSys->field_0x08 == 0) {
                sprintf(name, "SS/jpn/f99a.tpl");
            } else {
                sprintf(name, "SS/eng/f99a.tpl");
            }
            request = DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 493);
            if (request) {
                if (!Dvd.ReadCheck(request, NULL, NULL, &adr)) {
                    TaskSleep(1);
                }
                TEXPalette* pal = (TEXPalette*)adr;
                PS2TEX::Assign(pal);
                if (pal) {
                    tex = (TEXHeader*)PS2TEXGet((PS2TEXFILE*)pal, 0);
                    DrawTexture(&tex, 0, 56, 1, 512, 336);
                    draw = true;
                }
            }
            FadeIn(0, 5);
            cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)3);
            cMes.MesSet(6, 100, 100, 0x1400000 | MES_ATTR, 0, 0, 1);
            time = 0;
            while ((select = cMes.getMes(0)->field_0xf1) == 0) {
                time++;
                if (draw) {
                    DrawTexture(&tex, x, y, 1, w, h);
                }
                cMes.getMes(1)->setNumber((SELECT_TIME - (int)time) / 30 + 1, 2, 0);
                cMes.MesSet(7, 100, 60, 0x1000000 | MES_ATTR, 1, 0, 1);
                if (time > SELECT_TIME) {
                    select = 2;
                    break;
                }
                TaskSleep(1);
            }
            {
                FadeOut(0, 5);
                for (int i = 4; i >= 0; i--) {
                    if (draw) {
                        DrawTexture(&tex, x, y, 1, w, h);
                    }
                    TaskSleep(1);
                }
            }
            FadeKill((FADE_NO)0);
            if (request) {
                Mem_free((void*)adr);
            }
            cMes.DeleteAll();
            SYS_ON(SYSTEM_FLAG_15);
            TaskSleep(1);
            ClearVRAM(0, 0, 0, 0);
            TaskSleep(1);
            SYS_OFF(SYSTEM_FLAG_15);
            if (select == 1) {
                pRK->progressive = 1;
                SYS_ON(SYSTEM_FLAG_1F);
                SndCall(0, 4, NULL, 0, 0, NULL);
            } else {
                pRK->progressive = 0;
                SYS_OFF(SYSTEM_FLAG_1F);
                SndCall(0, 4, NULL, 0, 0, NULL);
            }
        }
        wk->r_no_1++;
        time = 0;
        break;
    case 2:
        if (pRK->progressive == 1) {
            cMes.MesSet(1, 100, 220, 0x1000000 | MES_ATTR, 0, 0, 1);
        } else {
            cMes.MesSet(2, 100, 220, 0x1000000 | MES_ATTR, 0, 0, 1);
        }
        time++;
        if ((Key.trg & 0x80000000) || time >= RESULT_TIME) {
            cMes.DeleteAll();
            wk->r_no_1 = 0;
            wk->r_no_0 = 3;
        }
        break;
    }
}
