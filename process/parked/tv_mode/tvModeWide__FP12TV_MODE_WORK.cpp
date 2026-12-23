/* 99.62%, class code: one instruction. In front of the first loop (case 0) the game has the address of cMes.mes[0] in two registers, $s3 for sel_no and
   $s6 (copied from $s3) for result; here both reads use $s3.
   Solved: the 3 of the last comparison is made at its use. The loop holds a block twice (idioms.md, "Same blocks, joined at the very end"): with the call of choice 2
   in both branches of a test that leaves no trace the loop pass counts 68 and 61 instructions, and moves 2 and 1 out of the loop but not 3. Which test
   it was is not known, `select == 0` is a stand-in (FAKE). Choice 1 or 3 twice, or the end of the loop twice, is not joined again (97 to 98%).
   Left: the loop pass finds the second address equal to the first ("done move-insn matches 206" in the .loop dump) and joins them. It does not do so for a register
   that is used outside of the loop too (my reading of the compiler, not proven by a form that matches).
   Tried on top of the doubled call: a pointer variable set before and in the loop, all accessors, select read again behind the loop (its load stays),
   seven forms of the loop, a second copy of the end of the loop in each branch.
   Next idea: something behind the loop, or in the second copy, that uses the address and leaves no code. */
void tvModeWide(TV_MODE_WORK* wk)
{
    static u32 time;
    static u32 request;
    static bool draw;
    char name[0x20];
    s8 select;
    u32 adr;
    TEXHeader* tex;

    switch (wk->r_no_1) {
    case 0:
        MesData.adr[0] = DataAdr(pG->core_data, 28);
        MesData.single[0] = 0;
        cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)3);
        cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)3);
        cMes.getMes(0)->setLineSpace(mes_space);
        cMes.MesSet(8, 100, 60, 0x1800000 | MES_ATTR, 0, 0, 1);
        time = 0;
        select = cMes.getMes(0)->result;
        while (select == 0) {
            s8 cursor = cMes.getMes(0)->sel_no + 1;
            switch (cursor) {
            case 1:
                cMes.MesSet(9, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1);
                break;
            case 2:
                if (select == 0) { /* FAKE: the same call in both branches */
                    cMes.MesSet(10, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1);
                } else {
                    cMes.MesSet(10, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1);
                }
                break;
            case 3:
                cMes.MesSet(11, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1);
                break;
            }
            TaskSleep(1);
            select = cMes.getMes(0)->result;
        }
        cMes.DeleteAll();
        TaskSleep(1);
        SYS_ON(SYSTEM_FLAG_15);
        TaskSleep(1);
        ClearVRAM(0, 0, 0, 0);
        TaskSleep(1);
        SYS_OFF(SYSTEM_FLAG_15);
        if (select == 1) {
            pRK->wide_off = 0;
            SYS_ON(SYSTEM_FLAG_1E);
            SndCall(0, 4, NULL, 0, 0, NULL);
        } else if (select == 2) {
            pRK->wide_off = 1;
            SYS_OFF(SYSTEM_FLAG_1E);
            SndCall(0, 4, NULL, 0, 0, NULL);
        } else {
            pRK->wide_off = 1;
            SYS_OFF(SYSTEM_FLAG_1E);
            SndCall(0, 4, NULL, 0, 0, NULL);
        }
        TaskSleep(1);
        if (select == 3) { wk->r_no_1 = 1; } else { wk->r_no_1 = 2; }
        time = 0;
        break;
    case 1: {
    int x = 0;
    int y = 56;
    int w = 512;
    int h = 336;
        draw = false;
        if (pSys->language == 0) {
            sprintf(name, "SS/jpn/f99a.tpl");
        } else {
            sprintf(name, "SS/eng/f99a.tpl");
        }
        request = DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 301);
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
        cMes.MesSet(12, 100, 120, 0x1000000 | MES_ATTR, 0, 0, 1);
        time = 0;
select = 0;
while (select == 0) {
            time++;
            if (draw) {
                DrawTexture(&tex, x, y, 1, w, h);
            }
            cMes.setNumber(1, (SELECT_TIME - (int)time) / 30 + 1, 2, 0);
            cMes.MesSet(7, 100, 80, 0x1000000 | MES_ATTR, 1, 0, 1);
if ((Key.trg & 0x80000000) || time > SELECT_TIME) { select = 1; break; } TaskSleep(1); }
cMes.DeleteAll();
SndCall(0, 4, NULL, 0, 0, NULL);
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
        SYS_ON(SYSTEM_FLAG_15);
        TaskSleep(1);
        ClearVRAM(0, 0, 0, 0);
        TaskSleep(1);
        SYS_OFF(SYSTEM_FLAG_15);
        pRK->wide_off = 0;
        SYS_ON(SYSTEM_FLAG_1E);
        wk->r_no_1 = 0;
        time = 0;
        break;
    }
    case 2:
        if (pRK->wide_off == 1) {
            cMes.MesSet(4, 100, 180, 0x1000000 | MES_ATTR, 0, 0, 1);
        } else {
            cMes.MesSet(5, 100, 180, 0x1000000 | MES_ATTR, 0, 0, 1);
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
