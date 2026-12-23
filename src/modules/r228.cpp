/* Room 228: the fight with the boss (em38) and its scenes */
#include "fade_white.h"
#include "new.h"
#include "flag_rsf.h"
#include "noname.h"
#include "TexRender.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "eff_sys.h"
#include "em38.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

#define R228_EVENT_POS 115.522f, 4031.24f, 1885.42f, -2.71905f

/* What the game remembers of this room. */
enum R228_SAVE_FLAG {
    RSF_BOSS_MET = 0,
    RSF_BOSS_DEAD = 1,
    RSF_BOSS_DOWN = 2
};

/* What holds until the player leaves. */
enum R228_ROOM_FLAG {
    RMF_EVENT_CANCELLED = 0,         /* the player has skipped the scene */
    RMF_EVENT_S01_READ = 10,
    RMF_EVENT_S02_READ = 11
};

struct R228_WORK {
    TexRenderMng* tex_render[2];     /* 0x000 */
    u8 field_0x008[0x148];           /* 0x008 */
    u32 eff_kind2;                   /* 0x150 */
    cObj* fence_open[2];             /* 0x154 */
    cObj* fence[2];                  /* 0x15C */
    SCE_TASK* down_task;             /* 0x164 */
    u32 eff_kind;                    /* 0x168 */
    cSat* sat;                       /* 0x16C */
    cSat* eat;                       /* 0x170 */
    u8 field_0x174[0x46C];           /* 0x174 */
    /* size 0x5E0 */
};

static TEXBLEND_TBL tex_blend0;
static TEXBLEND_TBL tex_blend1;
static R228_WORK* pWork;

static void bossDownTask();
static void bossTask();
static void bossEvent();
static void setRoom();
void Evt_R228S00_Func(Event* evt, u32 arg);
void Evt_R228S01_Func(Event* evt, u32 arg);
void Evt_R228S02_Func(Event* evt, u32 arg);
static void setTexBlend();

void R228Init()
{
    pWork = (R228_WORK*)mem_calloc(sizeof(R228_WORK), NULL, 0, true, 13, 16);
    setTexBlend();
    EvtMgr.SetFunc("evt_r228s00_func", (u32)Evt_R228S00_Func);
    EvtMgr.SetFunc("evt_r228s01_func", (u32)Evt_R228S01_Func);
    EvtMgr.SetFunc("evt_r228s02_func", (u32)Evt_R228S02_Func);
    pWork->eff_kind = EspPullCoreKind();
    setRoom();
}

void R228Main()
{
}

/* Shows the boss when he is down for the first time. */
static void bossDownTask()
{
    cEmWrap boss;
    cEmWrap head;

    boss.setPtr(0x2C, -1, true);
    head.setPtr(0x28, -1, true);
    SceSleep(45);
    SceEventStart(true);
    STA_ON(STATUS_FLAG_46);
    boss.setNoSuspend(true);
    head.setNoSuspend(true);
    CamCtrl.CutCall(0xE);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    boss.setNoSuspend(false);
    head.setNoSuspend(false);
    CamCtrl.Comeback(0);
    STA_OFF(STATUS_FLAG_46);
    SceEventEnd(0);
    pWork->down_task = NULL;
    SceExit();
}

/* The fight, and what comes when it is won. */
static void bossTask()
{
    GamePointBossReset();
    cEmWrap boss;
    boss.setPtr(0x2C, -1, true);
    Cckpt.life_meter.boss = boss.getPtr();
    cEmWrap head;
    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    head.setPtr(0x28, -1, true);
    em1.setPtr(0x29, -1, true);
    em2.setPtr(0x2A, -1, true);
    em3.setPtr(0x2B, -1, true);
    SceSleep(1);
    do {
        if (!boss.isActive()) {
            break;
        }
        if (!RSF_CK(pG->room_no, RSF_BOSS_DOWN)) {
            cEm38* em = (cEm38*)head.getPtr();
            if (em && em->ckDown() == true) {
                RSF_ON(pG->room_no, RSF_BOSS_DOWN);
                pWork->down_task = NULL;
                pWork->down_task = SceExec(SCE_TASK_ANY, (void*)bossDownTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        SceSleep(1);
    } while (1);
    SndRoomStrStop(3);
    SndBlkStop(8);
    if (pWork->down_task) {
        SceKill(pWork->down_task);
    }
    pWork->eff_kind2 = EspPullCoreKind();
    pPL->pos.y = SatMgr.getFloor(&pPL->pos, NULL, 600.0f, 100000.0f, 0);
    pPL->setPos(pPL->pos);
    SceEventStart(false);
    boss.setNoSuspend(true);
    head.setNoSuspend(true);
    em1.setNoSuspend(true);
    em2.setNoSuspend(true);
    em3.setNoSuspend(true);
    Sofdec.Initialize("movie/r228c10.sfd", 0);
    SceSleep(1);
    boss.destroy();
    head.destroy();
    em1.destroy();
    em2.destroy();
    em3.destroy();
    SceDestroyEm(0x25, -1);
    cObj* obj0 = SmdGetObjPtr(0x32);
    cObj* obj1 = SmdGetObjPtr(2);
    if (obj0 && obj1) {
        obj0->be_flag &= ~BE_TRANS;
        obj1->be_flag &= ~BE_TRANS;
    }
    SceAtSetEnable(2, true);
    SceEventEnd(0);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 4, 0, 0, NULL, NULL);
    RSF_ON(pG->room_no, RSF_BOSS_DEAD);
    Flg_on(pG->door_flag, 69);
    SceAtSetEnable(0x8C, true);
    SatMgr.destroy(pWork->sat);
    EatMgr.destroy(pWork->eat);
    SceExit();
}

static void bossEvent()
{
    RSF_ON(pG->room_no, RSF_BOSS_MET);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r228s00.evd", 0, 0);
    EvtMgr.EvtPosSet(R228_EVENT_POS);
    if (!RMF_CK(RMF_EVENT_CANCELLED)) {
        EvtMgr.EvtReadExec("event/evd/r228s01.evd", 0, 0);
        EvtMgr.EvtPosSet(R228_EVENT_POS);
    }
    if (!RMF_CK(RMF_EVENT_CANCELLED)) {
        EvtMgr.EvtReadExec("event/evd/r228s02.evd", 0, 0);
        EvtMgr.EvtPosSet(R228_EVENT_POS);
    }
    SceEventEnd(0);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 2, 0x801, pWork->eff_kind, NULL, NULL);
    SceAtSetEnable(8, true);
    Flg_off(pG->door_flag, 80);
    if (pWork->fence[0]) {
        pWork->fence[0]->be_flag |= BE_TRANS;
    }
    if (pWork->fence[1]) {
        pWork->fence[1]->be_flag |= BE_TRANS;
    }
    if (pWork->fence_open[0]) {
        pWork->fence_open[0]->be_flag &= ~BE_TRANS;
    }
    if (pWork->fence_open[1]) {
        pWork->fence_open[1]->be_flag &= ~BE_TRANS;
    }
    SndRoomStrStart(1, 0, true);
    cEmWrap boss;
    cEmWrap head;
    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    boss.setEm(0x2C, -1, true, true, true);
    head.setEm(0x28, -1, true, true, true);
    em1.setEm(0x29, -1, true, true, true);
    em2.setEm(0x2A, -1, true, true, true);
    em3.setEm(0x2B, -1, true, true, true);
    setEm(0x2E, -1, true, true, true);
    setEm(0x2F, -1, true, true, true);
    setEm(0x30, -1, true, true, true);
    setEm(0x31, -1, true, true, true);
    setEm(0x32, -1, true, true, true);
    SceExec(SCE_TASK_ANY, (void*)bossTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void setRoom()
{
    pWork->fence[0] = SmdGetObjPtr(0x76);
    pWork->fence[1] = SmdGetObjPtr(0x78);
    pWork->fence_open[0] = SmdGetObjPtr(0x77);
    pWork->fence_open[1] = SmdGetObjPtr(0x79);
    if (!RSF_CK(pG->room_no, RSF_BOSS_MET)) {
        EmReadSearch(GetEmIdFromList(0x2C), NULL, 0);
        EmReadSearch(GetEmIdFromList(0x2E), NULL, 0);
        EvtMgr.EvtReadMram("event/evd/r228s00.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)bossEvent, NULL, 1);
        SceAtSetEnable(8, false);
        cObj* obj = SmdGetObjPtr(1);
        if (obj) {
            obj->be_flag &= ~BE_TRANS;
        }
        if (pWork->fence[0]) {
            pWork->fence[0]->be_flag &= ~BE_TRANS;
        }
        if (pWork->fence[1]) {
            pWork->fence[1]->be_flag &= ~BE_TRANS;
        }
        SceAtSetEnable(0x8C, false);
    } else {
        SceAtSetEnable(8, true);
        if (pWork->fence_open[0]) {
            pWork->fence_open[0]->be_flag &= ~BE_TRANS;
        }
        if (pWork->fence_open[1]) {
            pWork->fence_open[1]->be_flag &= ~BE_TRANS;
        }
        if (!RSF_CK(pG->room_no, RSF_BOSS_DEAD)) {
            SceExec(SCE_TASK_ANY, (void*)bossTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    pWork->sat = NULL;
    pWork->eat = NULL;
    if (!RSF_CK(pG->room_no, RSF_BOSS_DEAD)) {
        SceAtSetEnable(2, false);
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
        pWork->eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    } else {
        cObj* obj = SmdGetObjPtr(0x32);
        if (obj) {
            obj->be_flag &= ~BE_TRANS;
        }
        obj = SmdGetObjPtr(2);
        if (obj) {
            obj->be_flag &= ~BE_TRANS;
        }
    }
}

void Evt_R228S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 2:
            if (evt->getFrame() == evt->getMaxFrame() - 10) {
                FadeOut(2, 10);
            }
            break;
        case 3:
            if (evt->getFrame() == 0) {
                SYS_ON(SYSTEM_FLAG_15);
            }
            if (evt->getFrame() == 0) {
                FadeIn(2, 10);
            }
            if (evt->getFrame() == 1) {
                SYS_OFF(SYSTEM_FLAG_15);
            }
            if (evt->getFrame() == evt->getMaxFrame() - 30) {
                FadeOut(2, 30);
            }
            if (evt->getFrame() == evt->getMaxFrame() - 1) {
                SYS_ON(SYSTEM_FLAG_15);
            }
            break;
        case 4:
            break;
        }
        break;
    case EVT_FUNC_END:
        SmdSetTrans(1, 1);
        break;
    case EVT_FUNC_CANCEL:
        RMF_ON(RMF_EVENT_CANCELLED);
        if (RMF_CK(RMF_EVENT_S01_READ)) {
            EvtMgr.EvtFree("event/evd/r228s01.evd");
        }
        break;
    }
}

void Evt_R228S01_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            if (evt->getFrame() == 0) {
                RMF_ON(RMF_EVENT_S02_READ);
                FadeIn(2, 20);
            }
            if (evt->getFrame() == 1) {
                SYS_OFF(SYSTEM_FLAG_15);
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RMF_ON(RMF_EVENT_CANCELLED);
        if (RMF_CK(RMF_EVENT_S02_READ)) {
            EvtMgr.EvtFree("event/evd/r228s02.evd");
        }
        break;
    }
}

void Evt_R228S02_Func(Event* evt, u32 arg)
{
}

static void setTexBlend()
{
    TEXBLEND_TBL* blend0 = &tex_blend0;
    TEXBLEND_TBL* blend1 = &tex_blend1;
    cObj* obj;

    if (GetTexRenderMgr(&pWork->tex_render[0])) {
        blend0->num = 1;
        blend0->field_0x01 = 0;
        blend0->tex[0].no = 0xF7;
        blend0->tex[0].render_no = pWork->tex_render[0]->no;
        pWork->tex_render[0]->type = (RTX_REPTYPE)1;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, pWork->tex_render[0]->est_flag | 1, 0, NULL, NULL);
    }
    if (GetTexRenderMgr(&pWork->tex_render[1])) {
        blend1->num = 1;
        blend1->field_0x01 = 0;
        blend1->tex[0].no = 0xF7;
        blend1->tex[0].render_no = pWork->tex_render[1]->no;
        pWork->tex_render[1]->type = (RTX_REPTYPE)1;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, pWork->tex_render[1]->est_flag | 1, 0, NULL, NULL);
    }
    obj = SmdGetObjPtr(2);
    obj->model_info->setTexBlendTbl(blend0);
    obj->model_info->setBlendRatio(0xFF);
    obj = SmdGetObjPtr(3);
    obj->model_info->setTexBlendTbl(blend1);
    obj->model_info->setBlendRatio(0xFF);
}
