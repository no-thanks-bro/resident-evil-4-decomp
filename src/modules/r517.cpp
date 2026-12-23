#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "act_btn.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "model.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"

struct R517_WORK {
};

static R517_WORK* pWork;

static void seTask();
static void eventTask();
static void Evt_R617S01_Func(Event* evt, u32 arg);
static void escapeOk();

void R517Init()
{
    pWork = (R517_WORK*)mem_calloc(sizeof(R517_WORK), NULL, 0, true, 13, 16);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
    EvtMgr.SetFunc("evt_r617s01_func", (u32)Evt_R617S01_Func);
    Vec pos = { 0.0f, 10825.0f, 0.0f };
    SmdGetObjPtr(42)->setPos(pos);
    SceExec(SCE_TASK_ANY, (void*)seTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SeAtSetOnOff(1, 0);
}

void R517Main()
{
}

static void seTask()
{
    int old = RMF_CK(9);

    for (;;) {
        if (old != RMF_CK(9)) {
            if (RMF_CK(9)) {
                SeAtSetOnOff(1, 1);
            } else {
                SeAtSetOnOff(1, 0);
            }
        }
        old = RMF_CK(9);
        SceSleep(1);
    }
}

static void eventTask()
{
    int i;

    for (i = 0; i < 125; i++) {
        SPF_ON(STOP_FLAG_00);
        SceSleep(1);
    }
    SndSeStopDoor();
    SceSleep(10);
    SeAtSetOnOff(1, 0);
    SPF_OFF(STOP_FLAG_00);
    if (Rnd() & 0x80) {
        RMF_ON(5);
    } else {
        RMF_OFF(5);
    }
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    EvtMgr.EvtReadExec("event/evd/r517s01.evd", 0, 0x20);
    if (RMF_CK(8)) {
        EvtMgr.EvtReadExec("event/evd/r517s01c.evd", 0, 0x20);
    }
    SYS_ON(SYSTEM_FLAG_15);
    if (RMF_CK(0)) {
        EvtMgr.EvtReadExec("event/evd/r317s05.evd", 0, 0x30);
    } else {
        SYS_OFF(SYSTEM_FLAG_19);
        EvtMgr.EvtReadExec("event/evd/r317s06.evd", 0, 0x402);
        for (;;) {
            SceSleep(1);
        }
    }
    EvtMgr.DivEvent(false);
    SceEventEnd(0);
    SceSetMissionEnd((CHAPTER_NO)23, 1);
    SceExit();
}

static void Evt_R617S01_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        if (RMF_CK(8)) {
            EvtCancelCut(evt, 16);
            evt->CancelNoSet();
        }
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            break;
        case 16:
            evt->CancelNoSet();
            break;
        case 19:
            if (evt->frame > 80) {
                SPF_OFF(STOP_FLAG_17);
                if (!RMF_CK(0)) {
                    evt->ActBtnInit();
                    if (!RMF_CK(5)) {
                        ActBtn.set((ACTION_TYPE)0x41, SCE_PRIORITY_5, (void*)escapeOk, NULL, 0x42, (ActionButton::DISP_FLAG)4, ACTION_FUNC_TYPE_CALL, NULL);
                    } else {
                        ActBtn.set((ACTION_TYPE)0x41, SCE_PRIORITY_5, (void*)escapeOk, NULL, 0x42, (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_CALL, NULL);
                    }
                } else {
                    evt->CancelSet();
                }
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        if (!evt->FlgCkStatus(Event::EVT_STATUS_17)) {
            RMF_ON(8);
        }
        break;
    }
}

static void escapeOk()
{
    RMF_ON(0);
}
