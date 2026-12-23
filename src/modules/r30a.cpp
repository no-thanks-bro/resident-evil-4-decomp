/* Room 30a: the lift */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "cam_ctrl.h"
#include "em_cloth.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "obj.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "route.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R30A_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_AMBUSH_DONE = 1,
};

/* What holds until the player leaves. */
enum R30A_ROOM_FLAG {
    RMF_CAMERA_END = 0,              /* the camera has shown the lift */
};

struct R30A_WORK {
    cSceObj lift;                    /* 0x00 */
};

static R30A_WORK* pWork;

static void liftCamera(u32 no);
static void moveLift(u32 no);
static void initLift();
static void ambushEvent();
static void startEvent();
void Evt_R30AS00_Func(Event* evt, u32 arg);

void R30aInit()
{
    pWork = (R30A_WORK*)mem_calloc(sizeof(R30A_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r30as00_func", (u32)Evt_R30AS00_Func);
    EvtMgr.SetFunc("evt_r30as98_func", (u32)Evt_R30AS00_Func);
    if (SCF_CK(SCENARIO_FLAG_34)) {
        SndBgmTblSetDisable(3, false);
        SCF_OFF(SCENARIO_FLAG_34);
        if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
            SceExec(SCE_TASK_ANY, (void*)startEvent, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    } else {
        if (!RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
            SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)ambushEvent, NULL, 1);
            EvtMgr.EvtReadMram("event/evd/r30as10.evd", 0, NULL, EventMgr::EvtReadBlockType_0, 0);
        }
        initLift();
    }
}

void R30aMain()
{
}

static void liftCamera(u32 no)
{
    RMF_OFF(RMF_CAMERA_END);
    if (no == 0) {
        CamCtrl.CutCall(4);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    } else {
        CamCtrl.CutCall(6);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(7);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    RMF_ON(RMF_CAMERA_END);
    SceExit();
}

/* The lift goes up (0) or down (1), with Leon and, when she is near, Ashley. */
static void moveLift(u32 no)
{
    cObj* belt = SmdGetObjPtr(10);

    SceEventStart(false);
    CLOTH_INFO* jacket = &leonJacket;
    if (jacket) {
        jacket->flag |= 0x100;
    }
    RMF_OFF(RMF_CAMERA_END);
    if (no == 0) {
        pWork->lift.setReverse(false);
        SceAtSetEnable(5, true);
        SceAtSetEnable(6, false);
    } else {
        pWork->lift.setReverse(true);
        SceAtSetEnable(5, false);
        SceAtSetEnable(6, true);
    }
    if (belt) {
        belt->model_info->blend_flag |= 1;
        if (no == 0) {
            belt->model_info->tex_speed_u = 0.05f;
        } else {
            belt->model_info->tex_speed_u = -0.05f;
        }
    }
    SceExec(SCE_TASK_ANY, (void*)liftCamera, (void*)no, 0, SCE_PRIORITY_2, NULL);
    pWork->lift.addChild(pPL);
    pPL->setNoSuspend(1);
    if (no == 0) {
        pPL->setPos(37103.0f, -3971.0f, 27200.0f);
    } else {
        pPL->setPos(37103.0f, 7741.0f, 27200.0f);
    }
    if (pSUB && RouteCkPosToPosDis(&pPL->pos, &pSUB->pos) <= 3000.0f) {
        pSUB->setNoSuspend(1);
        if (no == 0) {
            pSUB->setPos(37950.0f, -3971.0f, 27640.0f);
        } else {
            pSUB->setPos(37950.0f, 7741.0f, 27640.0f);
        }
        SubCharCtrl(SCC_MODE_INIT, 0);
        pSUB->atari_info.offSca();
        pSUB->atari_info.onOba();
        pPL->atari_info.onOba();
        pWork->lift.addChild(pSUB);
    }
    SndCall(6, 0, NULL, 0, 0, NULL);
    do {
        if (pSUB) {
            pSUB->atari_info.offSca();
        }
        if (!pWork->lift.move() && RMF_CK(RMF_CAMERA_END)) {
            break;
        }
        SceSleep(1);
    } while (1);
    SndCall(6, 1, NULL, 0, 0, NULL);
    if (belt) {
        belt->model_info->tex_speed_u = 0.0f;
    }
    pPL->setNoSuspend(0);
    pWork->lift.removeChild(pPL);
    if (pSUB) {
        pSUB->setNoSuspend(0);
        pWork->lift.removeChild(pSUB);
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
        pSUB->atari_info.onSca();
    }
    CamCtrl.Comeback(0);
    if (jacket) {
        jacket->flag &= ~0x100;
    }
    SceEventEnd(0);
    SceExit();
}

static void initLift()
{
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)moveLift, NULL, 1);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)moveLift, (void*)1, 1);
    SceAtSetEnable(5, false);
    SceAtSetEnable(6, true);
    cObj* obj = SmdGetObjPtr(9);
    if (obj) {
        Vec move = { 0.0f, 11656.0f, 0.0f };
        pWork->lift.initMove1_pos(obj, 210, move, 20.0f, 20.0f);
        pWork->lift.setVibration(8, 8, 2.0f, 0.5f, 2.0f);
        SceAtSetParent(7, obj, 0);
        SceAtSetEnable(7, true);
    }
}

static void ambushEvent()
{
    if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_AMBUSH_DONE);
    SYS_ON(SYSTEM_FLAG_15);
    EvtMgr.EvtReadExec("event/evd/r30as10.evd", 0, 0x100);
    EvtMgr.EvtPosSet(30242.9f, 7740.48f, 26319.0f, 2.74153f);
    SceExit();
}

/* After it the game goes on in room 0x316. */
static void startEvent()
{
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_START_DONE);
    SYS_ON(SYSTEM_FLAG_15);
    EvtMgr.EvtReadExec("event/evd/r30as00.evd", 0, 0);
    SYS_ON(SYSTEM_FLAG_15);
    Vec pos = { 12717.0f, 2000.0f, 7351.0f };
    Vec ang = { 0.0f, 1.466f, 0.0f };
    SceAtExecRoomJump(0x316, pos, ang, 0, DOOR_EFF_CUT);
    SceExit();
}

void Evt_R30AS00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            if (evt->frame == 0) {
                FadeIn(2, 60);
            }
            break;
        case 7:
            if (evt->frame == 50) {
                FadeOut(2, 30);
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}
