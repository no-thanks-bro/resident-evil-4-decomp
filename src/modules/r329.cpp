#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "em.h"
#include "em_door.h"
#include "em_set.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "main_mem.h"
#include "model.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"

/* What the game remembers of this room. */
enum R329_SAVE_FLAG {
    RSF_EVENT_DONE = 0,
};

struct R329_WORK {
};

static R329_WORK* pWork;

static void eventS00();
void Evt_R329S00_Func(Event* evt, u32 arg);

/* Puts an object of the room back to where its file says. */
inline void resetObj(int no)
{
    SMD_WORK* wk = SmdGetWorkPtr(no);
    cObj* obj = SmdGetObjPtr(no);
    if (obj && wk) {
        obj->setPos(wk->pos);
        obj->setAng(wk->ang);
    }
}

void R329Init()
{
    pWork = (R329_WORK*)mem_calloc(sizeof(R329_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r329s00_func", (u32)Evt_R329S00_Func);
    EvtMgr.SetFunc("evt_r329s99_func", (u32)Evt_R329S00_Func);
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        STA_ON(STATUS_FLAG_65);
        SceExec(SCE_TASK_ANY, (void*)eventS00, NULL, 0, SCE_PRIORITY_2, NULL);
        EmReadSearch(GetEmIdFromList(0x95), NULL, 0);
        SmdSetTrans(0x30, 1);
        SmdSetTrans(0x31, 1);
        SmdSetTrans(0x2E, 0);
        SmdSetTrans(0x2F, 0);
        SeAtSetOnOff(0, 0);
        SeAtSetOnOff(1, 0);
    } else {
        SmdSetTrans(0x30, 0);
        SmdSetTrans(0x31, 0);
        SmdSetTrans(0x2E, 1);
        SmdSetTrans(0x2F, 1);
        SmdSetTrans(0x2B, 0);
        EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 0, NULL, NULL);
    }

    cEmDoor* door;
    cEmDoor* door2;
    if (getRoomEtcDoor(0, &door, 1) && getRoomEtcDoor(1, &door2, 1)) {
        door->setDoor(door2);
    }
}

void R329Main()
{
}

static void eventS00()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_DONE);
    Flg_off(pG->door_flag, 0x67);
    Flg_off(pG->door_flag, 0x6F);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r329s00.evd", 0, 0);
    EvtMgr.EvtPosSet(13360.3f, -10000.0f, -6398.14f, 3.12643f);
    FadeIn(2, 30);
    pPL->setPos(-1890.0f, -922.0f, -662.0f);
    pPL->setAng(0.0f, -1.5f, 0.0f);
    SCF_ON(SCENARIO_FLAG_41);
    STA_ON(STATUS_FLAG_65);
    SubCharInit(1, pPL->pos, pPL->ang.y);
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    pSUB->setPos(-1890.0f, -922.0f, -662.0f);
    pSUB->setAng(0.0f, -1.5f, 0.0f);
    SndBgmTblSet(0x329, 1);
    SndRoomBgmStart(0, 0);
    SndRoomBgmStart(1, 0);
    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    STA_OFF(STATUS_FLAG_34);
    resetObj(0x29);
    resetObj(0x2A);
    resetObj(0x2B);
    resetObj(0x2C);
    SmdSetTrans(0x30, 0);
    SmdSetTrans(0x31, 0);
    SmdSetTrans(0x2E, 1);
    SmdSetTrans(0x2F, 1);
    SmdSetTrans(0x2B, 0);
    SmdSetTrans(0x33, 1);
    SmdSetTrans(0x32, 1);
    EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 0, NULL, NULL);
    SceEventEnd(0);
    SceExit();
}

void Evt_R329S00_Func(Event* evt, u32 arg)
{
}
