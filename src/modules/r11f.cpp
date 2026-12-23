/* Room 11f: the burning house: the fight with the boss (em35) */
#include "noname.h"
#include "fade_white.h"
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "eff_sys.h"
#include "em.h"
#include "em35.h"
#include "em_barrel.h"
#include "em_hit.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R11F_SAVE_FLAG {
    RSF_BOSS_MET = 0,
    RSF_SMD_SHOWN = 1
};

/* What holds until the player leaves. */
enum R11F_ROOM_FLAG {
    RMF_BUTTON_PRESSED = 0,
    RMF_BOSS_DEAD = 1,
    RMF_CANCEL_UPPER = 2,            /* the player has skipped the scene */
    RMF_EVENT_S00_CANCELLED = 3      /* the player has skipped the scene */
};

struct R11F_WORK {
    cEmWrap boss[2];                 /* 0x00: as a whole; his upper half */
    cEmBarrel* dram;                 /* 0x18 */
    cEmWindow* window;               /* 0x1C */
    u32 str_id;                      /* 0x20: the speech of the scene */
};

static R11F_WORK* pWork;

static void setFire();
static void smdTask();
static void bossTask();
static void actBtnFunc();
void Evt_R11FS00_Func(Event* evt, u32 no);
void Evt_R11FS01_Func(Event* evt, u32 no);
void Evt_R11FS02_Func(Event* evt, u32 no);
void Evt_R11FS10_Func(Event* evt, u32 no);
void Evt_R11FS11_Func(Event* evt, u32 no);
static void upperTask();
static void upperCancel();
static void upperEnd();
static void deadTask();
static void endTask();
static void ashleyTask();

void R11fInit()
{
    pWork = (R11F_WORK*)mem_calloc(sizeof(R11F_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_BOSS_MET)) {
        EmReadSearch(0x35, NULL, 0);
        SceAtDataSet_exec(0x18, SCE_LEVEL_ANY, 0, (void*)bossTask, NULL, 1);
        EvtMgr.SetFunc("evt_r11fs00_func", (u32)Evt_R11FS00_Func);
        EvtMgr.SetFunc("evt_r11fs01_func", (u32)Evt_R11FS01_Func);
        EvtMgr.SetFunc("evt_r11fs02_func", (u32)Evt_R11FS02_Func);
        EvtMgr.SetFunc("evt_r11fs10_func", (u32)Evt_R11FS10_Func);
        EvtMgr.SetFunc("evt_r11fs11_func", (u32)Evt_R11FS11_Func);
        SmdSetTrans(0x14, 1);
        SmdSetTrans(0x15, 0);
        SmdSetTrans(0x16, 0);
        if (!STA_CK(STATUS_FLAG_65)) {
            STA_ON(STATUS_FLAG_65);
            SubCharInit(1, pPL->pos, pPL->ang.y);
            SubCharCtrl(SCC_MODE_FOLLOW, 0);
        }
        SceAtSetEnable(8, false);
        if (pG->pl_costume != 4) {
            EstSet(pPL, -1, NULL, NULL, 3, 0x2A, 1, 3, NULL, NULL);
        }
        EstSet(pPL, -1, NULL, NULL, 3, 0x2B, 1, 3, NULL, NULL);
    } else {
        setFire();
        SmdSetTrans(0x14, 0);
        SmdSetTrans(0x15, 1);
        SceAtSetEnable(4, false);
        EstSet(NULL, -1, NULL, NULL, 1, 0, 0xA01, 0, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 0, NULL, NULL);
    }
    if (getRoomEtcWindow(11, &pWork->window, 1)) {
        pWork->window->SetEnableDamage(false);
        pWork->window->SetEtcFlag(cEmWindow::ETF_NO_BREAK, true);
        pWork->window->SetEnableFence(false, cEmWindow::ENABLE_FENCE_ALL);
        pWork->window->be_flag &= ~BE_TRANS;
        pWork->window->hp = 0;
    }
    if (!getRoomEtcDram(9, &pWork->dram, 1)) {
        SceAtSetEnable(7, false);
    }
    SeAtSetOnOff(0, 0);
    SeAtSetOnOff(1, 0);
    Vec pos;
    Vec ang;
    pos.x = 38391.0f;
    pos.y = -5950.0f;
    pos.z = -38581.0f;
    ang.x = 0.0f;
    ang.y = -0.49f;
    ang.z = 0.0f;
    cEmHit* em = SetEmHit(DataAdr(pG->room_data, 43), DataAdr(pG->room_data, 44), &pos, &ang, 2);
    if (em) {
        em->setBeetle(DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 47), DataAdr(pG->room_data, 46));
    }
    if (!RSF_CK(pG->room_no, RSF_SMD_SHOWN)) {
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)smdTask, NULL, 1);
    }
    SmdSetTrans(0x10, 0);
    SmdSetTrans(0x13, 1);
}

/* What burns in the room */
static void setFire()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };
    cObj* obj;

    SmdSetTrans(1, 0);
    SmdSetTrans(2, 0);
    obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), zero, zero, 0x10, true);
    obj->motionSet(DataAdr(pG->room_data, 33), 3, 0, 1, 0);
    obj->be_flag |= BE_NO_CLIP;
    obj->model_type = 6;
    obj = SetObjSmd(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), zero, zero, 0x10, true);
    obj->motionSet(DataAdr(pG->room_data, 36), 3, 0, 1, 0);
    obj->be_flag |= BE_NO_CLIP;
    obj->model_type = 6;
    obj = SetObjSmd(DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38), zero, zero, 0x10, true);
    obj->motionSet(DataAdr(pG->room_data, 39), 3, 0, 1, 0);
    obj->be_flag |= BE_NO_CLIP;
    obj->model_type = 6;
    obj = SetObjSmd(DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 41), zero, zero, 0x10, true);
    obj->motionSet(DataAdr(pG->room_data, 42), 3, 0, 1, 0);
    obj->be_flag |= BE_NO_CLIP;
    obj->model_type = 6;
}

void R11fMain()
{
    if (pWork->dram) {
        if (pWork->dram->hp <= 0) {
            SceAtSetEnable(7, false);
        }
    } else {
        SceAtSetEnable(7, false);
    }
}

static void smdTask()
{
    RSF_ON(pG->room_no, RSF_SMD_SHOWN);
    SmdSetTrans(0x1E, 1);
    SmdSetTrans(0xF, 1);
    SceExit();
}

static void bossTask()
{
    RSF_ON(pG->room_no, RSF_BOSS_MET);
    Flg_off(pG->door_flag, 0x31);
    SceAtSetEnable(0x18, false);
    SndRoomBgmVolSet(0, 1, 600);
    SndRoomBgmVolSet(1, 1, 600);
    SceEventStart(false);
    SubCharCtrl(SCC_MODE_DESTROY, 0);
    SmdSetTrans(0x11, 0);
    SmdSetTrans(0xB, 0);
    SmdSetTrans(4, 0);
    SmdSetTrans(3, 0);
    SmdSetTrans(5, 0);
    SmdSetTrans(0x19, 0);
    SmdSetTrans(8, 0);
    SmdSetTrans(0, 0);
    SmdSetTrans(3, 0);
    SmdSetTrans(0x13, 0);
    SmdSetTrans(0x1E, 0);
    SmdSetTrans(0xF, 0);
    SmdSetTrans(0x10, 1);
    SmdSetTrans(0x13, 0);
    EvtMgr.DivEvent(true);
    EvtMgr.EvtReadExec("event/evd/r11fs00.evd", 0, 0);
    if (RMF_CK(RMF_EVENT_S00_CANCELLED)) {
        EvtMgr.EvtReadExec("event/evd/r11fs00c.evd", 0, 0);
    }
    setFire();
    if (!RMF_CK(RMF_BUTTON_PRESSED)) {
        EvtMgr.EvtReadExec("event/evd/r11fs01.evd", 0, 2);
        SceExit();
        return;
    }
    EmReadSearch(0x35, NULL, 0);
    EvtMgr.EvtReadExec("event/evd/r11fs02.evd", 0, 0);
    EvtMgr.DivEvent(false);
    if (pWork->boss[0].setEm(0xF8, -1, true, true, true)) {
        Cckpt.life_meter.boss = pWork->boss[0].getPtr();
    }
    GamePointBossReset();
    Vec pos = { 37520.0f, -8000.0f, -63991.0f };
    setPosAng(pPL, pos, -0.25f);
    SceEventEnd(0);
    STA_ON(STATUS_FLAG_3F);
    STA_ON(STATUS_FLAG_55);
    EffectEspDelete(1, 3, NULL, NULL);
    EffectEspgenDelete(1, 3, NULL);
    EffectEfmDelete(1, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0, 0xA01, 0, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 4, 0x801, 2, NULL, NULL);
    SceExec(SCE_TASK_ANY, (void*)upperTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    SceExit();
}

/* The player pressed the button in time. */
static void actBtnFunc()
{
    RMF_ON(RMF_BUTTON_PRESSED);
    SceExit();
}

void Evt_R11FS00_Func(Event* evt, u32 no)
{
    static int act_on = 0;
    static int button;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        RMF_OFF(RMF_BUTTON_PRESSED);
        button = (Rnd() & 1) ? 3 : 4;
        if (RMF_CK(RMF_EVENT_S00_CANCELLED)) {
            EvtCancelCut(evt, 16);
        }
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 16:
            evt->CancelNoSet();
            break;
        case 17:
            if (evt->frame == 20) {
                act_on = 1;
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        act_on = 0;
        break;
    case EVT_FUNC_CANCEL:
        if (!evt->FlgCkStatus(Event::EVT_STATUS_17)) {
            RMF_ON(RMF_EVENT_S00_CANCELLED);
        }
        break;
    }
    if (act_on == 1) {
        if (RMF_CK(RMF_BUTTON_PRESSED)) {
            act_on = 0;
            evt->CancelSet();
        } else {
            evt->ActBtnInit();
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, (void*)actBtnFunc, NULL, 0x46, (ActionButton::DISP_FLAG)button,
                       ACTION_FUNC_TYPE_TASK, NULL);
            SPF_OFF(STOP_FLAG_17);
        }
    }
}

void Evt_R11FS01_Func(Event* evt, u32 no)
{
}

void Evt_R11FS02_Func(Event* evt, u32 no)
{
}

void Evt_R11FS10_Func(Event* evt, u32 no)
{
}

void Evt_R11FS11_Func(Event* evt, u32 no)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        break;
    case EVT_FUNC_END:
        SmdSetTrans(0xE, 1);
        SmdSetTrans(0xD, 1);
        SmdSetTrans(0xD, 1);
        SmdSetTrans(0x12, 1);
        SmdSetTrans(0x14, 0);
        SmdSetTrans(0x15, 1);
        SmdSetTrans(0x16, 1);
        break;
    case EVT_FUNC_CANCEL:
        SmdSetTrans(0xE, 1);
        SmdSetTrans(0xD, 1);
        SmdSetTrans(0xD, 1);
        SmdSetTrans(0x12, 1);
        SmdSetTrans(0x14, 0);
        SmdSetTrans(0x15, 1);
        SmdSetTrans(0x16, 1);
        break;
    }
}

/* The boss loses his lower half and goes on as another enemy. */
static void upperTask()
{
    while (pWork->boss[0].isActive() == true) {
        SceSleep(1);
    }
    pWork->boss[0].destroy();
    pWork->boss[0].setEm(0xF9, -1, true, true, true);
    pWork->boss[1].setEm(0xFA, -1, false, true, false);
    SceEventStart(false);
    pWork->boss[0].setNoSuspend(true);
    pWork->boss[1].setNoSuspend(true);
    CamCtrl.AreaOnOff(1, 0, 0);
    CamCtrl.AreaOnOff(2, 0, 0);
    CamCtrl.AreaOnOff(7, 0, 1);
    CamCtrl.AreaOnOff(8, 0, 1);
    CamCtrl.UnsetAreaAttr(7, 0, 4);
    CamCtrl.UnsetAreaAttr(8, 0, 4);
    CamCtrl.SetAreaAttr(7, 0, 3);
    CamCtrl.SetAreaAttr(8, 0, 3);
    CamCtrl.CutCall(5);
    pWork->str_id = SndStrReq(1, 0x2C, 0x80000003, 0, 0, 0.0f);
    RMF_OFF(RMF_CANCEL_UPPER);
    SceSetEventCancel(true, (void*)upperCancel, NULL, RMF_CANCEL_UPPER, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(9);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    upperEnd();
}

static void upperCancel()
{
    ((cEm35*)pWork->boss[0].getPtr())->setUpperStart();
    upperEnd();
}

static void upperEnd()
{
    Vec pos = { 36459.0f, -8000.0f, -63991.0f };

    if (RMF_CK(RMF_CANCEL_UPPER)) {
        SndStrReq(pWork->str_id, 8, 0, 0);
    }
    CamCtrl.Comeback(0);
    pWork->boss[0].setNoSuspend(false);
    pWork->boss[1].setNoSuspend(false);
    setPosAng(pPL, pos, -0.25f);
    SceEventEnd(0);
    if (pWork->boss[0].isActive()) {
        Cckpt.life_meter.boss = pWork->boss[0].getPtr();
    }
    SceExec(SCE_TASK_ANY, (void*)deadTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void deadTask()
{
    while (pWork->boss[0].isActive() == true) {
        SceSleep(1);
    }
    SceEventStart(true);
    ((cEm35*)pWork->boss[0].getPtr())->setDiePose();
    SndRoomStrStop(2);
    EvtMgr.EvtReadExec("event/evd/r11fs10.evd", 0, 0xA0);
    SceAtDataSet_exec(0x80, SCE_LEVEL_ANY, 0, (void*)endTask, NULL, 1);
    SceEventEnd(0);
    SceExit();
}

static void endTask()
{
    Vec pos = { 35332.0f, -8000.0f, -60179.0f };

    SceEventStart(false);
    SceAtDataReset(0x80);
    EvtMgr.EvtReadExec("event/evd/r11fs11.evd", 0, 0);
    SceEventEnd(0);
    SceAtSetEnable(8, true);
    EspGenSetMoveLoop(200);
    SceAtExecute(0x80);
    setPosAng(pPL, pos, 1.33f);
    RMF_ON(RMF_BOSS_DEAD);
    SmdSetTrans(0x11, 1);
    SmdSetTrans(0xB, 1);
    SmdSetTrans(4, 1);
    SmdSetTrans(3, 1);
    SmdSetTrans(5, 1);
    SmdSetTrans(0x19, 1);
    SmdSetTrans(8, 1);
    SmdSetTrans(0, 1);
    SmdSetTrans(3, 1);
    CamCtrl.AreaOnOff(7, 0, 0);
    CamCtrl.AreaOnOff(8, 0, 0);
    CamCtrl.AreaOnOff(6, 0, 1);
    CamCtrl.UnsetAreaAttr(6, 0, 4);
    CamCtrl.SetAreaAttr(6, 0, 3);
    pWork->window->SetEnableFence(true, cEmWindow::ENABLE_FENCE_ALL);
    while (EffGetAreaState(0) == 1) {
        SceSleep(1);
    }
    EffectEspDelete(0x801, 2, NULL, NULL);
    EffectEspgenDelete(0x801, 2, NULL);
    EffectEfmDelete(0x801, 2, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 5, 1, 0, NULL, NULL);
    if (pG->pl_costume != 4) {
        EstSet(pPL, -1, NULL, NULL, 3, 0x2A, 1, 3, NULL, NULL);
    }
    EstSet(pPL, -1, NULL, NULL, 3, 0x2B, 1, 3, NULL, NULL);
    STA_OFF(STATUS_FLAG_3F);
    STA_OFF(STATUS_FLAG_55);
    SmdSetTrans(0x14, 0);
    SmdSetTrans(0xC, 0);
    SmdSetTrans(0xD, 0);
    SmdSetTrans(0x10, 0);
    SmdSetTrans(0x13, 1);
    Vec sub_pos = { 44154.0f, -8000.0f, -48080.0f };
    SubCharInit(1, sub_pos, 2.987f);
    SubCharCtrl(SCC_MODE_WAIT, 0);
    SceExec(SCE_TASK_ANY, (void*)ashleyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void ashleyTask()
{
    SceSleep(30);
    if (!(SubCharGetStatus() & 0x20000000)) {
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
    RoomSeCall(0, &pSUB->pos, 0, 0, pSUB);
    SceExit();
}
