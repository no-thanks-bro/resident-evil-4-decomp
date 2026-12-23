#include "EtcModel.h"
#include "espgen42.h"
#include "est.h"
#include "flag_rsf.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "new.h"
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
    SceExec(20, (void*)thunderTask, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)r102_checkBgm, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)lampTask0, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)lampTask1, NULL, 0, (SCE_PRIORITY)2, NULL);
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

/* The lamps go out when what gives them their light is broken. */
static void lampTask0()
{
    static u8 r;
    static u8 g;
    static u8 b;

    SceSleep(1);
    r = 0x87;
    g = 0x9B;
    b = 0xAF;
    for (;;) {
        if (*GetEtcFlgPtr(2, pG->room_no) & 1) {
            setLampColor(0x2, r, g, b);
            setLampColor(0xC, r, g, b);
            setLampColor(0xD, r, g, b);
            setLampColor(0xE, r, g, b);
            setLampColor(0xF, r, g, b);
            setLampColor(0x10, r, g, b);
            setLampColor(0x11, r, g, b);
            setLampColor(0x25, r, g, b);
            LightMgr.offKind(8);
        }
        SceSleep(1);
    }
}

static void lampTask1()
{
    static u8 r;
    static u8 g;
    static u8 b;

    SceSleep(1);
    r = 0xAF;
    g = 0xC3;
    b = 0xD7;
    for (;;) {
        if (*GetEtcFlgPtr(1, pG->room_no) & 1) {
            setLampColor(0x6, r, g, b);
            setLampColor(0x22, r, g, b);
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
