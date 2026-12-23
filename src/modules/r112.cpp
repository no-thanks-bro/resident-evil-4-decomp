/* Room 112: the place of r102 later: thunder, and the same two groups of lamps */
#include "new.h"
#include "EtcModel.h"
#include "espgen42.h"
#include "est.h"
#include "flag_rsf.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "rnd.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

struct R112_WORK {
};

static R112_WORK* pWork;

static void thunderTask();
static void lampTask0();
static void lampTask1();
static void setLampColor(u16 no, u16 r, u16 g, u16 b);
void r102_checkBgm();

void R112Init()
{
    pWork = (R112_WORK*)mem_calloc(sizeof(R112_WORK), NULL, 0, true, 13, 16);
    Espgen42SetNoWater(1);
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)r102_checkBgm, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)lampTask0, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)lampTask1, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R112Main()
{
}

static void thunderTask()
{
    SceSleep(1);
    int wait = (u8)(Rnd() % 30) * 5 + 90;
    for (;;) {
        if (wait == 0) {
            if (STA_CK(STATUS_FLAG_26)) {
                EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
                SceSndCallThunder();
            }
            wait = (u8)(Rnd() % 30) * 5 + 90;
        }
        wait--;
        SceSleep(1);
    }
}

static u8 lamp0_r;
static u8 lamp0_g;
static u8 lamp0_b;
static u8 lamp1_r;
static u8 lamp1_g;
static u8 lamp1_b;

/* The lamps go out when what gives them their light is broken. */
static void lampTask0()
{
    SceSleep(1);
    lamp0_r = 0x87;
    lamp0_g = 0x9B;
    lamp0_b = 0xAF;
    for (;;) {
        if (*GetEtcFlgPtr(2, pG->room_no) & 1) {
            setLampColor(0x2, lamp0_r, lamp0_g, lamp0_b);
            setLampColor(0xC, lamp0_r, lamp0_g, lamp0_b);
            setLampColor(0xD, lamp0_r, lamp0_g, lamp0_b);
            setLampColor(0xE, lamp0_r, lamp0_g, lamp0_b);
            setLampColor(0xF, lamp0_r, lamp0_g, lamp0_b);
            setLampColor(0x10, lamp0_r, lamp0_g, lamp0_b);
            setLampColor(0x11, lamp0_r, lamp0_g, lamp0_b);
            setLampColor(0x25, lamp0_r, lamp0_g, lamp0_b);
            LightMgr.offKind(8);
        }
        SceSleep(1);
    }
}

static void lampTask1()
{
    SceSleep(1);
    lamp1_r = 0xAF;
    lamp1_g = 0xC3;
    lamp1_b = 0xD7;
    for (;;) {
        if (*GetEtcFlgPtr(1, pG->room_no) & 1) {
            setLampColor(0x6, lamp1_r, lamp1_g, lamp1_b);
            setLampColor(0x22, lamp1_r, lamp1_g, lamp1_b);
            LightMgr.offKind(6);
        }
        SceSleep(1);
    }
}

static void setLampColor(u16 no, u16 r, u16 g, u16 b)
{
    SmdGetObjPtr(no)->model_info->color.r = r;
    SmdGetObjPtr(no)->model_info->color.g = g;
    SmdGetObjPtr(no)->model_info->color.b = b;
}
