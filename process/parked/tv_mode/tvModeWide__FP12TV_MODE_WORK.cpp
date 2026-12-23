/* 98.69%, class code: only the first loop (case 0). Everything else is right since the loops are written as here (case 1: `while (select == 0)`
   with `select = 1; break;`).
   Left: in the game the loop holds two copies of `&cMes.mes[0]` ($s3 for sel_no, $s6 for result, both copied from $s1 in front of the loop) and loads
   the 3 of the last comparison at its use; ours uses $s1 for both and holds the 3 in $s3. Which constants are taken out is decided in loop.c by
   the number of instructions in the loop against a threshold that falls with each one moved (.loop dump: 57 instructions in the first pass, 49 in the
   second, both pass narrowly). So one more movable, the second copy of the address, would also keep the 3 inside.
   Tried, about 700 forms: accessors of MessageControl and Message (int, s8), pointer variables in and in front of the loop, `cMes.mes[0].sel_no` (98.87%, but
   then sel_no is read through &cMes), both ways to write the loop, forms of the switch, `select` as int, constants in variables.
   Next idea: what makes the address twice in the loop, so that gcse does not join it. */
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
        MesData.adr[0] = DataAdr(pG->field_0x50, 28);
        MesData.field_0x18[0] = 0;
        cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)3);
        cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)3);
        cMes.getMes(0)->setLineSpace(mes_space);
        cMes.MesSet(8, 100, 60, 0x1800000 | MES_ATTR, 0, 0, 1);
        time = 0;
select = cMes.getMes(0)->result; while (select == 0) {
 s8 cursor = cMes.getMes(0)->sel_no + 1;
switch (cursor) { case 1: cMes.MesSet(9, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1); break; case 2: cMes.MesSet(10, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1); break; case 3: cMes.MesSet(11, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1); break; }
TaskSleep(1); select = cMes.getMes(0)->result;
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
        if (pSys->field_0x08 == 0) {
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
