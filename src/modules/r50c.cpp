/* Room 50c: the end of a mission */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "em.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "main_mem.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R50C_SAVE_FLAG {
    RSF_CANCEL_END = 10,
};

struct R50C_WORK {
    u32 se;                          /* 0x00 */
    int wait;                        /* 0x04: until the next sound */
    int field_0x08;                  /* 0x08 */
    u32 count;                       /* 0x0C */
};

static R50C_WORK* pWork;

static void missionEnd();
static void voiceTask();
static void Evt_R60cS00_Func(Event* evt, u32 arg);
static void Evt_R206S00_Func(Event* evt, u32 arg);
static void Evt_R60cS01_Func(Event* evt, u32 arg);

void R50cInit()
{
    Vec pos = { 0.0f, 0.0f, 900.0f };

    pWork = (R50C_WORK*)mem_calloc(sizeof(R50C_WORK), NULL, 0, true, 13, 16);
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)missionEnd, NULL, 1);
    EvtMgr.SetFunc("evt_r206s00_func", (u32)Evt_R206S00_Func);
    EvtMgr.SetFunc("evt_r60cs00_func", (u32)Evt_R60cS00_Func);
    EvtMgr.SetFunc("evt_r60cs01_func", (u32)Evt_R60cS01_Func);
    SubCharInit(1, pos, -3.14f);
    SubCharCtrl(SCC_MODE_EVENT, 0);
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 32), 0, 0, 5, 0);
    pSUB->dmg_info.time = 128;
    pSUB->setPos(pos);
    SceExec(SCE_TASK_ANY, (void*)voiceTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtSetEnable(10, false);
    SceAtSetEnable(11, false);
}

void R50cMain()
{
}

static void missionEnd()
{
    SceEventStart(false);
    SndSeStopDoor();
    SndBlkStop(0);
    SndBlkStop(1);
    EvtMgr.EvtReadExec("event/evd/r50cs00.evd", 0, 0);
    if (!RSF_CK(pG->room_no, RSF_CANCEL_END)) {
        EvtMgr.EvtReadExec("event/evd/r206s00.evd", 0, 0);
    }
    if (!RSF_CK(pG->room_no, RSF_CANCEL_END)) {
        EvtMgr.EvtReadExec("event/evd/r50cs01.evd", 0, 0x10);
    }
    SceSetMissionEnd(CHAPTER_ADA_3, 20);
    SceSleep(1);
    SceExit();
}

/* The voice of the one who waits */
static void voiceTask()
{
    pWork->wait = 240;
    for (;;) {
        pWork->wait--;
        if (pWork->wait == 0) {
            pWork->wait = (u32)(fRand0_1() * 60.0f) + 60;
            if (pWork->count >= 9) {
                pWork->count = 0;
                pWork->se = SndCall(6, 5, &pSUB->pos, 0, 0, NULL);
            } else {
                pWork->se = SndCall(6, 6, &pSUB->pos, 0, 0, NULL);
            }
        }
        SceSleep(1);
    }
}

static void Evt_R60cS00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
    case EVT_FUNC_MOVE:
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RSF_ON(pG->room_no, RSF_CANCEL_END);
        break;
    }
}

static void Evt_R206S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
    case EVT_FUNC_MOVE:
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RSF_ON(pG->room_no, RSF_CANCEL_END);
        break;
    }
}

static void Evt_R60cS01_Func(Event* evt, u32 arg)
{
    if (evt->func_no == EVT_FUNC_END) {
        FadeOut(1, 0);
    }
}
