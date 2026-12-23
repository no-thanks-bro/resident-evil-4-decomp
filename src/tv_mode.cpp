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

INCLUDE_ASM(tvModeProgressive__FP12TV_MODE_WORK);

static void tvModeEnd(TV_MODE_WORK* wk)
{
    wk->active = 0;
    TaskExit();
}

int GetTvModeStatus()
{
    return pTvMode->active;
}
