#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "act_btn.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "main_mem.h"
#include "player.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

struct R215_WORK {
};

static R215_WORK* pWork;

void R215_Event();
static void escapeOk();
void Evt_R215S00_Func(Event* evt, u32 arg);
void Evt_R215S01_Func(Event* evt, u32 arg);
void Evt_R215S02_Func(Event* evt, u32 arg);

void R215Init()
{
    pWork = (R215_WORK*)mem_calloc(sizeof(R215_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r215s00_func", (u32)Evt_R215S00_Func);
    EvtMgr.SetFunc("evt_r215s01_func", (u32)Evt_R215S01_Func);
    EvtMgr.SetFunc("evt_r215s02_func", (u32)Evt_R215S02_Func);
    if (!RSF_CK(pG->room_no, 0)) {
        EvtMgr.EvtReadMram("event/evd/r215s00.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
        SceExec(20, (void*)R215_Event, NULL, 0, (SCE_PRIORITY)2, NULL);
    }
}

void R215Main()
{
}

/* The player has to press the button in time, or he dies. */
void R215_Event()
{
    SceEventStart(false);
    SceSleep(1);
    if (RSF_CK(pG->room_no, 0)) {
        SceExit();
    }
    RSF_ON(pG->room_no, 0);
    EvtMgr.DivEvent(true);
    RMF_ON(0);
    EvtMgr.EvtReadExec("event/evd/r215s00.evd", 0, 0);
    if (RMF_CK(1)) {
        EvtMgr.EvtReadExec("event/evd/r215s00c.evd", 0, 0);
    }
    if (!RMF_CK(0)) {
        EvtMgr.EvtReadExec("event/evd/r215s01.evd", 0, 0);
        Vec pos = { 39050.0f, 3000.0f, 200.0f };
        setPosAng(pPL, pos, 1.5707964f);
    } else {
        EvtMgr.EvtReadExec("event/evd/r215s02.evd", 0, 2);
        for (;;) {
            SceSleep(1);
        }
    }
    EvtMgr.DivEvent(false);
    SceEventEnd(0);
    SYS_ON(SYSTEM_FLAG_15);
    SceAtExecute(2);
    SceExit();
}

static void escapeOk()
{
    RMF_OFF(0);
    SceExit();
}

void Evt_R215S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        if (RMF_CK(1)) {
            evt->CancelCut(9);
        }
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 9:
            evt->CancelNoSet();
            break;
        case 10:
            evt->ActBtnInit();
            if (RMF_CK(0)) {
                ActBtn.set((ACTION_TYPE)0x30, (SCE_PRIORITY)5, (void*)escapeOk, NULL, 0x42, (ActionButton::DISP_FLAG)4, ACTION_FUNC_TYPE_CALL, NULL);
            } else {
                evt->CancelSet();
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    case 3:
        if (!evt->FlgCkStatus(Event::EVT_STATUS_17)) {
            RMF_ON(1);
        }
        break;
    }
}

void Evt_R215S01_Func(Event* evt, u32 arg)
{
    if (evt->func_no == EVT_FUNC_MOVE && evt->cut == 18 && evt->frame == 90) {
        FadeSet(2, (_GXColor){ 0, 0, 0, 0 }, (_GXColor){ 0, 0, 0, 0xFF }, 30, 0, 0);
    }
}

void Evt_R215S02_Func(Event* evt, u32 arg)
{
}
