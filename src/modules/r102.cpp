#include "noname.h"
#include "new.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_wrap.h"
#include "espgen42.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "player.h"
#include "model.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

struct R102_WORK {
    u8 field_0x00[0x4];              /* 0x00 */
};

static R102_WORK* pWork;

/* Puts a model at a place, looking into a direction. */
inline void setPosAng(cModel* model, const Vec& pos, float ang_y)
{
    Vec ang;

    model->setPos(pos);
    ang.x = 0.0f;
    ang.y = ang_y;
    ang.z = 0.0f;
    model->setAng(ang);
}

static void evt00Task();
void r102_checkBgm();
static void openLidTask();
static void lampTask0();
static void lampTask1();
static void setLampColor(u16 no, u16 r, u16 g, u16 b);

void R102Init()
{
    pWork = (R102_WORK*)mem_calloc(sizeof(R102_WORK), NULL, 0, true, 13, 16);
    Espgen42SetNoWater(1);
    if (!RSF_CK(pG->room_no, 0)) {
        SceAtDataSet_exec(3, (SCE_LEVEL)20, 0, (void*)openLidTask, NULL, 2);
    } else {
        SmdGetObjPtr(0x25)->parts->ang.z = -2.46091f;
        SmdGetObjPtr(0x25)->be_flag |= 0x20;
    }
    if (!RSF_CK(pG->room_no, 1)) {
        SceAtDataSet_exec(5, (SCE_LEVEL)20, 0, (void*)evt00Task, NULL, 1);
        EmReadSearch(0x18, NULL, 0);
    }
    SceExec(20, (void*)r102_checkBgm, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)lampTask0, NULL, 0, (SCE_PRIORITY)2, NULL);
    SceExec(20, (void*)lampTask1, NULL, 0, (SCE_PRIORITY)2, NULL);
}

void R102Main()
{
}

static void evt00Task()
{
    RSF_ON(pG->room_no, 1);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r102s00.evd", 0, 0);
    EvtMgr.EvtPosSet(-7850.35f, -8513.58f, 35152.8f, -1.30632f);
    SceEventEnd(0);
    FadeOut(1, 0);
    Vec pos = { -11093.0f, -8769.1f, 38613.0f };
    setPosAng(pPL, pos, -1.67305f);
    SubScreenOpen((SS_OPEN_FLAG)0x10, (SS_ATTR_FLAG)0);
    setEm(0x4C, -1, true, true, true);
    SceExit();
}

void r102_checkBgm()
{
    int far_bgm;

    SceSleep(1);
    if (pG->room_no_old == 0x101 || pG->room_no_old == 0x111) {
        far_bgm = 0;
        SndRoomBgmStart(0, 1);
    } else {
        far_bgm = 1;
        SndRoomBgmStart(0, 0);
    }
    SceSleep(1);
    for (;;) {
        if (SceAtHitCheck(4) == 1) {
            if (far_bgm == 1) {
                far_bgm = 0;
                SndRoomBgmVolSet(0, 1, 600);
            }
        } else {
            if (far_bgm == 0) {
                far_bgm = 1;
                SndRoomBgmVolReset(0, 600);
            }
        }
        SceSleep(1);
    }
}

static void openLidTask()
{
    RSF_ON(pG->room_no, 0);
    SceEventStart(false);
    CamCtrl.CutCall(4);
    SndCall(6, 3, NULL, 0, 0, NULL);
    cObj* obj = SmdGetObjPtr(0x25);
    obj->be_flag |= 0x20;
    obj->parts->ang.z += -0.05235988f;
    SceSleep(1);
    obj->parts->ang.z += -0.05235988f;
    SceSleep(1);
    SceSleep(1);
    for (int i = 0; i < 25; i++) {
        obj->parts->ang.z += -0.09424778f;
        SceSleep(1);
    }
    obj->parts->ang.z -= -0.02094395f;
    SceSleep(1);
    obj->parts->ang.z += -0.02094395f;
    SceSleep(10);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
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
            LightMgr.offKind(6);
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
            LightMgr.offKind(5);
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
