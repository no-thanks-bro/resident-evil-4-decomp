/* Room 200: the bridge to the castle: the enemy that sets the barrels on fire, the bridge that goes up behind the
   player */
#include "noname.h"
#include "flag_rsf.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "libc.h"
#include "main_mem.h"
#include "merchant.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R200_SAVE_FLAG {
    RSF_TORCH_DONE = 0,
    RSF_BRIDGE_UP = 2,
    RSF_START_DONE = 4,
    RSF_LID_OPEN = 5
};

/* What holds until the player leaves. */
enum R200_ROOM_FLAG {
    RMF_BARREL_FIRE = 0
};

struct R200_WORK {
    u8 field_0x00[0x8];              /* 0x00 */
    u32 str_id;                      /* 0x08 */
    int eff_kind;                    /* 0x0C */
    int fire_kind;                   /* 0x10 */
    cEmWrap em[2];                   /* 0x14: who throws the torch */
    int start_kind;                  /* 0x2C */
};

static R200_WORK* pWork;

static void openLid(int no, int now);
static void setLidOpen(int no);
static void openLidTask(int no);
static void startEventEnd();
static void startEvent();
static void bridgeEvent();
static void gateLook();
static void setGate();
static void ambushTask();
static void torchEventEnd();
static void torchEvent();
void Evt_R200S00_Func(Event* evt, u32 arg);

void R200Init()
{
    pWork = (R200_WORK*)mem_calloc(sizeof(R200_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)startEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_UP)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)bridgeEvent, NULL, 1);
        EvtMgr.EvtReadMram("event/evd/r200s00.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
        EmReadSearch(3, NULL, 0);
        EmReadSearch(0x12, NULL, 0);
        EmReadSearch(0x3B, NULL, 0);
        if (!RSF_CK(pG->room_no, RSF_TORCH_DONE)) {
            SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)torchEvent, NULL, 1);
            SceAtSetEnable(0x8A, false);
        }
    } else {
        SmdGetObjPtr(8)->be_flag |= BE_MOVE;
        SmdGetObjPtr(8)->parts->ang.x = -0.87266463f;
        SmdGetObjPtr(9)->be_flag |= BE_MOVE;
        SmdGetObjPtr(9)->parts->ang.x = 0.87266463f;
    }
    EvtMgr.SetFunc("evt_r200s00_func", (u32)Evt_R200S00_Func);
    SceSetItemEvent(8, 0x84, RSF_LID_OPEN, 6, (void*)openLidTask, (void*)setLidOpen, NULL, false);
    pWork->fire_kind = EspPullCoreKind();
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 2, 1, pWork->fire_kind, NULL, NULL);
    if (Flg_ck(pG->em_die_flag[2], 0) || Flg_ck(pG->em_die_flag[3], 0) || Flg_ck(pG->em_die_flag[4], 29)) {
        switch (pG->em_list_no) {
        case 2:
            EmListSetAlive(0, false);
            break;
        case 3:
            EmListSetAlive(0, false);
            break;
        case 4:
            EmListSetAlive(0x1D, false);
            break;
        }
    }
}

void R200Main()
{
}

/* The lid of the box; `now` = without the movement. */
static void openLid(int no, int now)
{
    float ang = 0.0f;
    cObj* obj = NULL;

    switch (no) {
    case 0:
        obj = SmdGetObjPtr(0x36);
        ang = 1.7f;
        break;
    default:
        SceExit();
        break;
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
        if (now == true) {
            obj->parts->ang.x = ang;
        } else {
            ang /= 30.0f;
            SndCall(6, 0x5B, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                if (obj) {
                    obj->parts->ang.x += ang;
                }
                SceSleep(1);
            }
        }
    }
}

static void setLidOpen(int no)
{
    openLid(no, 1);
    SceExit();
}

static void openLidTask(int no)
{
    openLid(no, 0);
}

static void startEventEnd()
{
    SndStrReq(pWork->str_id, 4, 200, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    EffectEspDelete(0, pWork->start_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->start_kind, NULL);
    EffectEfmDelete(0, pWork->start_kind, NULL);
    SceExit();
}

/* The view of the castle when the player comes for the first time. */
static void startEvent()
{
    RSF_ON(pG->room_no, RSF_START_DONE);
    if (SYS_CK(SYSTEM_FLAG_19)) {
        SceExit();
    }
    SYS_ON(SYSTEM_FLAG_19);
    pWork->str_id = SndStrReq(0, 0x18, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)startEventEnd, NULL, -1, true);
    SceEventStart(false);
    pWork->start_kind = EspPullCoreKind();
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 4, 1, pWork->start_kind, NULL, NULL);
    CamCtrl.CutCall(5);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    startEventEnd();
}

/* The bridge goes up behind the player: the end of the chapter. */
static void bridgeEvent()
{
    RSF_ON(pG->room_no, RSF_BRIDGE_UP);
    SndRoomStrStop(3);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    EmMgr.destroyAll();
    SceSleep(2);
    EmReadInit();
    EvtMgr.EvtReadExec("event/evd/r200s00.evd", 0, 0x50);
    SceEventEnd(0);
    SCF_ON(SCENARIO_FLAG_28);
    SceAtInitSaveItem();
    levelDataAdd(merchantData, level_r200, 0);
    stockDataAdd(merchantData, stock_2st_first, 0);
    SceSetChapterEnd((CHAPTER_NO)5, 9);
    SceExit();
}

static void gateLook()
{
    SceUpCut(0, -1, 0, (UP_CUT_ATTR)0);
    SceExit();
}

static void setGate()
{
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)gateLook, NULL, 1);
    memset(pG->save_item, 0, sizeof(pG->save_item));
}

/* More enemies come when the player looks back, or goes on. */
static void ambushTask()
{
    int time = 0;

    for (;;) {
        if (SceAtHitCheck(3) == 0 && pPL->ang.y >= 0.0f && pPL->ang.y <= 3.14f) {
            time++;
            if (time >= 16) {
                break;
            }
        } else {
            time = 0;
        }
        if (SceAtHitCheck(11) != 1) {
            SceSleep(1);
        } else {
            break;
        }
    }
    SndCall(6, 3, NULL, 0, 0, NULL);
    setEm(0x6A, 1, true, true, true);
    setEm(0x6B, 1, true, true, true);
    setEm(0x6C, 1, true, true, true);
    setEm(0x6D, 1, true, true, true);
    setEm(0x6E, 1, true, true, true);
    setEm(0x6F, 1, true, true, true);
    setEm(0x70, 1, true, true, true);
    SndRoomStrStart(1, 3, true);
    while (SceCountEmAlive(0x10, 0x20) && !RSF_CK(pG->room_no, RSF_BRIDGE_UP)) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

static void torchEventEnd()
{
    {
        Vec pos = { 10850.0f, 88.0f, 86.0f };
        pPL->setPos(pos);
    }
    CamCtrl.Comeback(0);
    EffectEspDelete(0, pWork->eff_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->eff_kind, NULL);
    EffectEfmDelete(0, pWork->eff_kind, NULL);
    SceEventEnd(0);
    if (!RMF_CK(RMF_BARREL_FIRE)) {
        EstSet(pWork->em[0].getPtr(), 0xFFFFFFFF, NULL, NULL, 1, 0x20, 0, 0, pWork->em[0].getPtr(), NULL);
    }
    pWork->em[0].setNoSuspend(false);
    pWork->em[1].setNoSuspend(false);
    while (pWork->em[0].isActive() == true) {
        SceSleep(1);
    }
    SceAtSetEnable(0x8A, true);
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
    EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    SceExec(SCE_TASK_ANY, (void*)ambushTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* An enemy sets the barrels on fire. */
static void torchEvent()
{
    setGate();
    pWork->em[0].setPtr(0x64, -1, true);
    pWork->em[1].setPtr(0x66, -1, true);
    if (pWork->em[0].getPtr() == NULL) {
        SceExit();
    }
    pWork->em[0].setNoSuspend(true);
    pWork->em[1].setNoSuspend(true);
    RSF_ON(pG->room_no, RSF_TORCH_DONE);
    SceEventStart(true);
    CamCtrl.CutCall(2);
    pWork->em[0].setFlag(1);
    SceSetEventCancel(true, (void*)torchEventEnd, NULL, -1, true);
    pWork->eff_kind = 0;
    pWork->eff_kind = EspPullCoreKind();
    SceSleep(10);
    SndCall(6, 5, &pWork->em[0].getPtr()->getPartsPtr(1)->world, 0, 0, pWork->em[0].getPtr());
    SceSleep(10);
    RMF_ON(RMF_BARREL_FIRE);
    EstSet(pWork->em[0].getPtr(), 0xFFFFFFFF, NULL, NULL, 1, 0x20, 0, 0, pWork->em[0].getPtr(), NULL);
    EstSet(pWork->em[0].getPtr(), 0xFFFFFFFF, NULL, NULL, 1, 1, 1, pWork->eff_kind, NULL, NULL);
    SceSleep(70);
    EstSet(pWork->em[0].getPtr(), 0xFFFFFFFF, NULL, NULL, 1, 0x22, 1, 0, pWork->em[0].getPtr(), NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    torchEventEnd();
}

void Evt_R200S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 20 && evt->frame == 2) {
            SndRoomStrStop(3);
        }
        break;
    case EVT_FUNC_END:
        if (pSUB) {
            setPosAng(pSUB, pPL->pos, pPL->ang);
        }
        SndRoomStrStop(3);
        break;
    }
}
