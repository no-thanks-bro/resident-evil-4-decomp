/* Room 22a: the ladder and the lift; an event ends the chapter */
#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "em_cloth.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R22A_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0
};

struct R22A_WORK {
};

static R22A_WORK* pWork;

/* Where the player stands beside the ladder: at its foot, and at its top. */
static Vec ladder_ofs[2] = { { -158.44f, -2608.9001f, -524.0f }, { -158.44f, -4911.38f, 120.060005f } };

static void ladderTask(int no);
void R22A_Event();
void Evt_R22AS00_Func(Event* evt, u32 arg);
static void liftDown();
static void liftUp();

void R22aInit()
{
    pWork = (R22A_WORK*)mem_calloc(sizeof(R22A_WORK), NULL, 0, true, 13, 16);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)ladderTask, NULL, 1);
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)ladderTask, (void*)1, 1);
    EvtMgr.SetFunc("evt_r22as00_func", (u32)Evt_R22AS00_Func);
    EvtMgr.SetFunc("evt_r22as99_func", (u32)Evt_R22AS00_Func);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceAtSetEnable(6, true);
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)R22A_Event, NULL, 1);
        EvtMgr.EvtReadMram("event/evd/r22as00.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
    } else {
        SceAtSetEnable(6, false);
    }
    SmdSetTrans(0x50, 0);
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)liftDown, NULL, 1);
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)liftUp, NULL, 1);
    if (SYS_CK(SYSTEM_FLAG_17)) {
        SmdGetObjPtr(0x4F)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x4F)->pos.y = -8500.0f;
    }
}

void R22aMain()
{
}

/* The player goes up or down the ladder. */
static void ladderTask(int no)
{
    cPlayer* pl = pPL;
    Vec pos = { 5634.0f, 51500.0f, -32822.0f };
    Vec ang = { 0.0f, -PI / 2.0f, 0.0f };
    Vec pl_pos;
    cObj* obj;
    u32 stop = pG->stop_flag[0];

    KeyStop(0x540EFCF1000);
    pG->stop_flag[0] = 0xFFFFFFFF;
    SPF_OFF(STOP_FLAG_08);
    FadeOut(2, 10);
    SceSleep(10);
    SmdSetTrans(0x2F, 0);
    pG->stop_flag[0] = stop;
    FadeIn(2, 10);
    SceEventStart(false);
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    if (no == 0) {
        SndStrReq(1, 0x25, 0x80000003, 0, 0, 0.0f);
        {
            Mtx mtx;
            low_RotMatrix(mtx, ang);
            TransMatrix(mtx, pos);
            PSMTXMultVec(mtx, &ladder_ofs[0], &pl_pos);
            setPosAng(pPL, pl_pos, ang);
            obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
            if (obj == NULL) {
                SceExit();
                return;
            }
            pPL->setNoSuspend(1);
            pPL->cModel::motionSet(DataAdr(pG->room_data, 36), 10, 0, 0x201, 0);
            obj->motionSet(DataAdr(pG->room_data, 34), 10, 0, 1, 0);
            SceSleep((u32)MotionGetMaxFrame(&pPL->motion) - 30);
            FadeOut(2, 30);
            SceSleep(30);
            pPL->setNoSuspend(0);
            ObjMgr.destroy(obj);
        }
        Vec end = { 6650.0f, 26500.0f, -33167.0f };
        setPosAng(pPL, end, 2.02f);
    } else {
        SndStrReq(1, 0x26, 0x80000003, 0, 0, 0.0f);
        {
            Mtx mtx;
            low_RotMatrix(mtx, ang);
            TransMatrix(mtx, pos);
            PSMTXMultVec(mtx, &ladder_ofs[1], &pl_pos);
            setPosAng(pPL, pl_pos, ang);
            obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
            if (obj == NULL) {
                SceExit();
                return;
            }
            pPL->setNoSuspend(1);
            pPL->cModel::motionSet(DataAdr(pG->room_data, 35), 10, 0, 1, 0);
            obj->motionSet(DataAdr(pG->room_data, 33), 10, 0, 1, 0);
            SceSleep((u32)MotionGetMaxFrame(&pPL->motion) - 30);
            FadeOut(2, 30);
            SceSleep(30);
            pPL->setNoSuspend(0);
            ObjMgr.destroy(obj);
        }
        Vec end = { 4224.0f, 51500.0f, -32759.0f };
        setPosAng(pPL, end, -1.61f);
    }
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    SceEventEnd(0);
    CamCtrl.qfps.setPlayerLocation(pPL->mat, pPL->floor_normal);
    FadeIn(2, 30);
    SmdSetTrans(0x2F, 1);
    SceExit();
}

/* The end of the chapter. */
void R22A_Event()
{
    SceEventStart(false);
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SceAtSetEnable(6, false);
    EvtMgr.EvtReadExec("event/evd/r22as00.evd", 0, 0x50);
    SceSleep(1);
    SceEventEnd(0);
    SCF_ON(SCENARIO_FLAG_2F);
    SceAtInitSaveItem();
    SceSetChapterEnd((CHAPTER_NO)0xD, 1);
    SceExit();
}

void Evt_R22AS00_Func(Event* evt, u32 arg)
{
}

static void liftDown()
{
    pPL->setNoSuspend(1);
    SceEventStart(false);
    pPL->beginEvent(0);
    CLOTH_INFO* jacket = &leonJacket;
    if (jacket) {
        jacket->flag |= 0x100;
    }
    DPF_ON(DISP_FLAG_06);
    CamCtrl.CutCall(2);
    SmdGetObjPtr(0x4F)->be_flag |= BE_MOVE;
    float speed = 0.0f;
    float max = 100.0f;
    SndCall(6, 0, &pPL->pos, 0, 0, NULL);
    for (u32 i = 0; i < 80; i++) {
        SceSleep(1);
        speed += (max - speed) * 0.1f;
        pPL->pos.y -= speed;
        SmdGetObjPtr(0x4F)->pos.y -= speed;
        if (i <= 64) {
            FadeOut(2, 15);
        }
    }
    SceSleep(30);
    pPL->pos.y = -3500.0f;
    pPL->pos.x = 15430.0f;
    pPL->pos.z = -38962.0f;
    SmdGetObjPtr(0x4F)->pos.y = -3500.0f;
    FadeIn(2, 15);
    CamCtrl.CutCall(3);
    while (pPL->pos.y > -8500.0f) {
        SceSleep(1);
        speed += (max - speed) * 0.1f;
        pPL->pos.y -= speed;
        SmdGetObjPtr(0x4F)->pos.y -= speed;
    }
    SndCall(6, 1, &pPL->pos, 0, 0, NULL);
    pPL->pos.y = -8500.0f;
    SmdGetObjPtr(0x4F)->pos.y = -8500.0f;
    SceSleep(15);
    if (jacket) {
        jacket->flag &= ~0x100;
    }
    DPF_OFF(DISP_FLAG_06);
    SceEventEnd(0);
    pPL->endEvent(0);
    pPL->setNoSuspend(0);
    SceExit();
}

static void liftUp()
{
    pPL->setNoSuspend(1);
    SceEventStart(false);
    pPL->beginEvent(0);
    CLOTH_INFO* jacket = &leonJacket;
    if (jacket) {
        jacket->flag |= 0x100;
    }
    DPF_ON(DISP_FLAG_06);
    CamCtrl.CutCall(4);
    SmdGetObjPtr(0x4F)->be_flag |= BE_MOVE;
    float speed = 0.0f;
    float max = 100.0f;
    SndCall(6, 0, &pPL->pos, 0, 0, NULL);
    for (u32 i = 0; i < 80; i++) {
        SceSleep(1);
        speed += (max - speed) * 0.1f;
        pPL->pos.y += speed;
        SmdGetObjPtr(0x4F)->pos.y += speed;
        if (i <= 64) {
            FadeOut(2, 15);
        }
    }
    SceSleep(30);
    pPL->pos.y = 21500.0f;
    pPL->pos.x = 15430.0f;
    pPL->pos.z = -38962.0f;
    SmdGetObjPtr(0x4F)->pos.y = 21500.0f;
    FadeIn(2, 15);
    CamCtrl.CutCall(5);
    while (pPL->pos.y < 26500.0f) {
        SceSleep(1);
        speed += (max - speed) * 0.1f;
        pPL->pos.y += speed;
        SmdGetObjPtr(0x4F)->pos.y += speed;
    }
    SndCall(6, 1, &pPL->pos, 0, 0, NULL);
    pPL->pos.y = 26500.0f;
    SmdGetObjPtr(0x4F)->pos.y = 26500.0f;
    SceSleep(15);
    if (jacket) {
        jacket->flag &= ~0x100;
    }
    DPF_OFF(DISP_FLAG_06);
    SceEventEnd(0);
    pPL->endEvent(0);
    pPL->setNoSuspend(0);
    SceExit();
}
