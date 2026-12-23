#include "tv_mode.h"
#include "new.h"
#include "libc.h"
#include "dvd.h"
#include "fade.h"
#include "global.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "pad.h"
#include "ps2_dealtim2.h"
#include "ps2global.h"
#include "ps2init.h"
#include "ps2os.h"
#include "ps2pad.h"
#include "ps2scheduler.h"
#include "ps2snd.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/tv_mode.cpp"

/* The questions about the television when the game starts: all lines in each frame, wide picture. */
struct TV_MODE_WORK {
    u8 r_no_0; /* 0x00 */
    u8 r_no_1; /* 0x01 */
    u8 active; /* 0x02 */
    u8 pad[5];
};

#define MES_ATTR 0x51
#define SELECT_TIME 450
#define RESULT_TIME 90

enum { TV_NTSC = 0, TV_PAL = 1, TV_EURGB60 = 5 };

static void tvModeTask();
static void tvModeStart(TV_MODE_WORK* wk);
void tvModeProgressive(TV_MODE_WORK* wk);
void tvModeWide(TV_MODE_WORK* wk);
static void tvModeEnd(TV_MODE_WORK* wk);

static TV_MODE_WORK* pTvMode;
static u8 button_time;

void SetTvModePS2()
{
    pTvMode = (TV_MODE_WORK*)mem_calloc(sizeof(TV_MODE_WORK), NULL, 0, true, 13, 0x10);
    pTvMode->active = 1;
    TaskExec(3, (void*)tvModeTask, NULL);
}

static void (*tv_mode_tbl[])(TV_MODE_WORK*) = {
    tvModeStart,
    tvModeProgressive,
    tvModeWide,
    tvModeEnd,
};

static void tvModeTask()
{
    FadeSet(0, (_GXColor){ 0, 0, 0, 0 }, (_GXColor){ 0, 0, 0, 0xFF }, 0, 0, 0);
    button_time = 0;
    pTvMode->r_no_0 = 0;
    for (;;) {
        tv_mode_tbl[pTvMode->r_no_0](pTvMode);
        TaskSleep(1);
    }
}

static void tvModeStart(TV_MODE_WORK* wk)
{
    if (pRK->tv_mode_ck == 0) {
        TaskSleep(3);
        if (Joy[0].err == PAD_ERR_NOT_READY || Joy[0].err == PAD_ERR_TRANSFER) {
            button_time++;
            if (button_time < 30) {
                return;
            }
        }
        if ((Joy[0].on & 0x600) == 0x600) {
            systemVISetBlack(0);
            wk->r_no_0 = 1;
        } else {
            wk->r_no_0 = 3;
        }
    } else {
        wk->r_no_0 = 3;
    }
    pRK->tv_mode_ck = 1;
}

/* Names the television standard. GUESS: the game removed this function; known are only its texts. */
void tvModePrintFormat(int format)
{
    switch (format) {
    case TV_PAL:
        OSReport("TV-format is PAL\n");
        break;
    case TV_EURGB60:
        OSReport("TV-format is EURGB60\n");
        break;
    case TV_NTSC:
        OSReport("TV-format is NTSC\n");
        break;
    default:
        OSPanic(SOURCE_FILE, __LINE__, "invalid TV format\n");
        break;
    }
}

static s8 mes_space = 25;

/* Asks how wide the picture shall be. Choice 3 shows a test picture first and then asks again. */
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
        cMes.setLayout(0, MessageControl::LAYOUT_TYPE_SYSTEM);
        cMes.setLayout(1, MessageControl::LAYOUT_TYPE_SYSTEM);
        cMes.getMes(0)->setLineSpace(mes_space);
        cMes.MesSet(8, 100, 60, 0x1800000 | MES_ATTR, 0, 0, 1);
        time = 0;
        select = cMes.getSelect(0);
        while (select == 0) {
            s8 cursor = cMes.getCursor(0);
            switch (cursor) {
            case 1:
                cMes.MesSet(9, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1);
                break;
            case 2:
                cMes.MesSet(10, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1);
                break;
            case 3:
                cMes.MesSet(11, 100, 150, 0x1000000 | MES_ATTR, 1, 0, 1);
                break;
            }
            TaskSleep(1);
            select = cMes.getSelect(0);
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
        if (select == 3) {
            wk->r_no_1 = 1;
        } else {
            wk->r_no_1 = 2;
        }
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
        cMes.setLayout(0, MessageControl::LAYOUT_TYPE_SYSTEM);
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
            if ((Key.trg & 0x80000000) || time > SELECT_TIME) {
                select = 1;
                break;
            }
            TaskSleep(1);
        }
        cMes.DeleteAll();
        SndCall(0, 4, NULL, 0, 0, NULL);
        FadeOut(0, 5);
        for (int i = 4; i >= 0; i--) {
            if (draw) {
                DrawTexture(&tex, x, y, 1, w, h);
            }
            TaskSleep(1);
        }
        FadeKill(FADE_NO_0);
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

/* Asks whether the picture shall have all lines in each frame, then shows it that way and asks again. */
void tvModeProgressive(TV_MODE_WORK* wk)
{
    static u32 time;
    static u32 request;
    static bool draw;
    char name[0x20];
    u32 adr;
    TEXHeader* tex;
    s8 select;

    switch (wk->r_no_1) {
    case 0: {
        MesData.adr[0] = DataAdr(pG->core_data, 28);
        MesData.single[0] = 0;
        cMes.setLayout(0, MessageControl::LAYOUT_TYPE_SYSTEM);
        cMes.MesSet(0, 100, 60, 0x1400000 | MES_ATTR, 0, 0, 1);
        time = 0;
        while ((select = cMes.getSelect(0)) == 0) {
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
            cMes.setLayout(0, MessageControl::LAYOUT_TYPE_SYSTEM);
            cMes.MesSet(6, 100, 100, 0x1400000 | MES_ATTR, 0, 0, 1);
            time = 0;
            select = cMes.getSelect(0);
            while (select == 0) {
                time++;
                if (draw) {
                    DrawTexture(&tex, x, y, 1, w, h);
                }
                cMes.setNumber(1, (SELECT_TIME - (int)time) / 30 + 1, 2, 0);
                cMes.MesSet(7, 100, 60, 0x1000000 | MES_ATTR, 1, 0, 1);
                if (time > SELECT_TIME) {
                    select = 2;
                    break;
                }
                TaskSleep(1);
                select = cMes.getSelect(0);
            }
            FadeOut(0, 5);
            for (int i = 4; i >= 0; i--) {
                if (draw) {
                    DrawTexture(&tex, x, y, 1, w, h);
                }
                TaskSleep(1);
            }
            FadeKill(FADE_NO_0);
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

static void tvModeEnd(TV_MODE_WORK* wk)
{
    wk->active = 0;
    TaskExit();
}

int GetTvModeStatus()
{
    return pTvMode->active;
}
