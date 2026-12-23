#include "tv_mode.h"
#include "new.h"
#include "include_asm.h"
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

static s8 mes_space = 25;

INCLUDE_ASM(tvModeWide__FP12TV_MODE_WORK);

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
        MesData.adr[0] = DataAdr(pG->field_0x50, 28);
        MesData.field_0x18[0] = 0;
        cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)3);
        cMes.MesSet(0, 100, 60, 0x1400000 | MES_ATTR, 0, 0, 1);
        time = 0;
        while ((select = cMes.getMes(0)->result) == 0) {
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
            select = cMes.getMes(0)->result;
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
                select = cMes.getMes(0)->result;
            }
            FadeOut(0, 5);
            for (int i = 4; i >= 0; i--) {
                if (draw) {
                    DrawTexture(&tex, x, y, 1, w, h);
                }
                TaskSleep(1);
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

static void tvModeEnd(TV_MODE_WORK* wk)
{
    wk->active = 0;
    TaskExit();
}

int GetTvModeStatus()
{
    return pTvMode->active;
}
