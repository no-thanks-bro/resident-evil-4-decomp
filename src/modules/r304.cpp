/* Room 304: an event, and two enemies who come afterwards */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "em.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "se_at.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R304_SAVE_FLAG {
    RSF_EVENT_DONE = 0,
    RSF_AMBUSH_SET = 1,
    RSF_LOCKER_OPEN = 2,
    RSF_BOX_OPEN = 3,
};

struct R304_WORK {
    TexRenderMng* tex[2];            /* 0x00 */
    u8 field_0x08[0x8C8];            /* 0x08 */
    cEmWrap em;                      /* 0x8D0 */
    u8 field_0x8dc[0x4];             /* 0x8DC */
};

static R304_WORK* pWork;

static void ambushTask();
void R304EventS00();
void Evt_R304S00_Func(Event* evt, u32 arg);
static void setLockerOpen(int no);
static void openLocker(int no);
static void setBoxOpen(int no);
static void openBox(int no);

void R304Init()
{
    pWork = (R304_WORK*)mem_calloc(sizeof(R304_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r304s00_func", (u32)Evt_R304S00_Func);
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)R304EventS00, NULL, 1);
        EstSet(NULL, -1, NULL, NULL, 1, 0, 0, 0, NULL, NULL);
    } else {
        SeAtSetOnOff(0, 0);
        EstSet(NULL, -1, NULL, NULL, 1, 1, 0, 0, NULL, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_AMBUSH_SET)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)ambushTask, NULL, 1);
    }
    if (pG->room_no_old == 0x305) {
        if (pWork->em.setEm(0x25, 6, false, true, true) == true) {
            setPosAng(&pWork->em, -13750.0f, 0.0f, 4860.0f, 1.59f);
        }
    }
    SceSetItemEvent(4, 0x81, RSF_LOCKER_OPEN, 2, (void*)setLockerOpen, (void*)openLocker, (void*)0x17, false);
    SceSetItemEvent(5, 0x82, RSF_BOX_OPEN, 1, (void*)setBoxOpen, (void*)openBox, (void*)0x20, false);
    TexRenderInit(&pWork->tex[0], 0, (RTX_REPTYPE)1);
    TexRenderInit(&pWork->tex[1], 0, (RTX_REPTYPE)1);
}

void R304Main()
{
}

/* Two enemies come for the player. */
static void ambushTask()
{
    cEmWrap em;

    SceAtSetEnable(3, false);
    RSF_ON(pG->room_no, RSF_AMBUSH_SET);
    if (em.setEm(0x4D, -1, true, true, true)) {
        em.setGoto(&pPL->pos, 0xD);
    }
    if (em.setEm(0x4E, -1, true, true, true)) {
        em.setGoto(&pPL->pos, 0xD);
    }
    SceExit();
}

void R304EventS00()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_DONE);
    SCF_ON(SCENARIO_FLAG_4B);
    SceAtSetEnable(2, false);
    SeAtSetOnOff(0, 0);
    SndRoomStrStop(1);
    EstSet(NULL, -1, NULL, NULL, 1, 1, 0x800, 0, NULL, NULL);
    EvtMgr.EvtReadExec("event/evd/r304s00.evd", 0, 0x200);
    EvtMgr.EvtPosSet(3353.23f, 0.00109f, -3010.35f, -2.89014f);
    SubScreenOpen((SS_OPEN_FLAG)2, (SS_ATTR_FLAG)1);
    SndRoomStrStart(1, 0, true);
    SceExit();
}

void Evt_R304S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_END:
        FadeOut(1, 0);
        break;
    }
}

static void setLockerOpen(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, false, 0x18, no, -1, -1);
}

static void openLocker(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, true, 0x18, no, -1, -1);
    SceExit();
}

static void setBoxOpen(int no)
{
    OpenBoxMain(OPEN_BOX_DOOR_Y_PLUS, false, 0x1C, no, -1, -1);
}

static void openBox(int no)
{
    OpenBoxMain(OPEN_BOX_DOOR_Y_PLUS, true, 0x1C, no, -1, -1);
    SceExit();
}
