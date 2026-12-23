#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "pl_sub.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "st3.h"

/* What the game remembers of this room. */
enum R331_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_EVENT_S10_DONE = 1,
};

struct R331_WORK {
    int timer;                       /* 0x00: when the event began */
};

static R331_WORK* pWork;

static void eventS00();
static void eventS10();
void Evt_R331S00_Func(Event* evt, u32 arg);
void Evt_R331S10_Func(Event* evt, u32 arg);

void R331Init()
{
    pWork = (R331_WORK*)mem_calloc(sizeof(R331_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r331s00_func", (u32)Evt_R331S00_Func);
    EvtMgr.SetFunc("evt_r331s10_func", (u32)Evt_R331S10_Func);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)eventS00, NULL, 1);
    }
    if (SCF_CK(SCENARIO_FLAG_36)) {
        SndBgmTblSetDisable(3, false);
        SndBgmTblSet(0x331, 2);
        SceExec(SCE_TASK_ANY, (void*)eventS10, NULL, 2, SCE_PRIORITY_2, NULL);
        st3_startCountDown();
    } else {
        SndBgmTblSetEnable(3, false);
    }
}

void R331Main()
{
    st3_checkCountDown();
}

static void eventS00()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SceAtSetEnable(3, false);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r331s00.evd", 0, 0);
    SceEventEnd(0);
    STA_ON(STATUS_FLAG_60);
    SubCharCtrl((SCC_MODE)2, 0);
    STA_OFF(STATUS_FLAG_65);
    SYS_ON(SYSTEM_FLAG_15);
    Vec pos = { -42000.0f, 15800.0f, 46900.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    SceAtExecRoomJump(0x332, pos, ang, 0, (DOOR_EFF_TYPE)2);
    SceExit();
}

static void eventS10()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S10_DONE);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(1);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r331s10.evd", 0, 0);
    FadeOut(2, 0);
    SceEventEnd(0);
    STA_ON(STATUS_FLAG_65);
    SndBgmTblSet(0x331, 1);
    SndRoomBgmStart(0, 0);
    SndRoomBgmStart(1, 0);
    SYS_ON(SYSTEM_FLAG_15);
    Vec pos = { -646166.0f, -12718.0f, -588290.0f };
    Vec ang = { 0.0f, -1.78f, 0.0f };
    SceAtExecRoomJump(0x333, pos, ang, 0, (DOOR_EFF_TYPE)1);
    SceExit();
}

void Evt_R331S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 4 && evt->getFrame() == evt->getMaxFrame() - 40) {
            FadeOut(2, 40);
        }
        break;
    case EVT_FUNC_END:
        SYS_ON(SYSTEM_FLAG_15);
        break;
    }
}

void Evt_R331S10_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        pWork->timer = st3_getCountDownTimer();
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            if (evt->frame == 0) {
                FadeIn(2, 40);
            }
            break;
        case 2:
            if (evt->getFrame() == evt->getMaxFrame() - 40) {
                FadeOut(2, 40);
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        st3_setCountDownTimer(pWork->timer - evt->getTotalFrame());
        st3_startCountDown();
        SYS_ON(SYSTEM_FLAG_15);
        break;
    }
}
