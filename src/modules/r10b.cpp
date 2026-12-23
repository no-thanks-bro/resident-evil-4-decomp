/* Room 10b: the lake: the boat and the boss in the water */
#include "new.h"
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_set.h"
#include "espgen45.h"
#include "est.h"
#include "dmg.h"
#include "event.h"
#include "game.h"
#include "angle.h"
#include "cockpit.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "pl0f.h"
#include "player.h"
#include "obj1c.h"
#include "model.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R10B_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0
};

/* What holds until the player leaves. */
enum R10B_ROOM_FLAG {
    RMF_IN_AREA_0 = 0,               /* on in the first area of the room's data, off in the second */
    RMF_BOSS_STARTED = 1,
    RMF_BOAT_RIDE = 2,
    RMF_EVENT_S20_CANCELLED = 6      /* the player has skipped the scene */
};

struct R10B_WORK {
    cEm* boss;                       /* 0x00 */
    cEm* boss_far;                   /* 0x04: as he is seen before the fight */
    cEm* boat;                       /* 0x08 */
    int act_btn_count;               /* 0x0C: how often the player pressed the button in the event */
    u8 field_0x10[0xCC];             /* 0x10 */
    cObj1c* island[4];               /* 0xDC */
    u8 field_0xec[0x1C];             /* 0xEC */
};

static R10B_WORK* pWork;

static void bossDeadTask();
static void bossTask();
static void evt00Task();
void Evt_R10BS00_Func(Event* evt, u32);
void Evt_R10BS10_Func(Event* evt, u32);
void Evt_R10BS20_Func(Event* evt, u32);
void Evt_R10BS21_Func(Event* evt, u32);
void Evt_R10BS22_Func(Event* evt, u32);
void Evt_R10BSXX_Func_Pl0f(Event* evt);
void Evt_R10BSXX_Func_Em2f(Event* evt);
static void setFish();

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

void R10bInit()
{
    Vec pos;
    Vec ang;
    cObj1c* obj;

    pWork = (R10B_WORK*)mem_calloc(sizeof(R10B_WORK), NULL, 0, true, 13, 16);
    SceExec(SCE_TASK_ANY, (void*)bossTask, NULL, 2, SCE_PRIORITY_2, NULL);
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)2, &eff_info);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)evt00Task, NULL, 1);
    }
    EvtMgr.SetFunc("evt_r10bs00_func", (u32)Evt_R10BS00_Func);
    EvtMgr.SetFunc("evt_r10bs10_func", (u32)Evt_R10BS10_Func);
    EvtMgr.SetFunc("evt_r10bs20_func", (u32)Evt_R10BS20_Func);
    EvtMgr.SetFunc("evt_r10bs21_func", (u32)Evt_R10BS21_Func);
    EvtMgr.SetFunc("evt_r10bs22_func", (u32)Evt_R10BS22_Func);
    pos.x = 79072.0f;
    pos.y = -1300.0f;
    pos.z = 45680.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    pWork->island[0] = obj = SetFloatIsland(DataAdr(pG->room_data, 30), DataAdr(pG->room_data, 31), &pos, &ang);
    if (obj) {
        obj->sca.x = 1.5f;
        obj->sca.y = 1.5f;
        obj->sca.z = 1.5f;
        obj->setMotion(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34),
                       DataAdr(pG->room_data, 35));
    }
    pos.x = 12708.0f;
    pos.y = -1300.0f;
    pos.z = 33719.0f;
    ang.x = 0.0f;
    ang.y = PI;
    ang.z = 0.0f;
    pWork->island[1] = obj = SetFloatIsland(DataAdr(pG->room_data, 30), DataAdr(pG->room_data, 31), &pos, &ang);
    if (obj) {
        obj->sca.x = 2.0f;
        obj->sca.y = 2.0f;
        obj->sca.z = 2.0f;
        obj->setMotion(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34),
                       DataAdr(pG->room_data, 35));
    }
    pos.x = 412.0f;
    pos.y = -1300.0f;
    pos.z = 64963.0f;
    ang.x = 0.0f;
    ang.y = PI / 2.0f;
    ang.z = 0.0f;
    pWork->island[2] = obj = SetFloatIsland(DataAdr(pG->room_data, 30), DataAdr(pG->room_data, 31), &pos, &ang);
    if (obj) {
        obj->sca.x = 1.7f;
        obj->sca.y = 1.7f;
        obj->sca.z = 1.7f;
        obj->setMotion(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34),
                       DataAdr(pG->room_data, 35));
    }
    pos.x = 55820.0f;
    pos.y = -1300.0f;
    pos.z = 81636.0f;
    ang.x = 0.0f;
    ang.y = PI / 4.0f;
    ang.z = 0.0f;
    pWork->island[3] = obj = SetFloatIsland(DataAdr(pG->room_data, 30), DataAdr(pG->room_data, 31), &pos, &ang);
    if (obj) {
        obj->sca.x = 1.5f;
        obj->sca.y = 1.5f;
        obj->sca.z = 1.5f;
        obj->setMotion(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34),
                       DataAdr(pG->room_data, 35));
    }
    pWork->boss_far = EmSetFromList2(0xA2, 1);
    RoomEfmRegist(SmdGetGroupObjPtr(0x58), 0x60);
    SetSstAddAreaFlag(0x800);
    setFish();
}

void R10bMain()
{
}

static void bossDeadTask()
{
    SceSleep(1);
    pWork->boat = GetEmPtrFromList(0xA0);
    cEm* em = pWork->boss;
    Cckpt.life_meter.boss = em;
    for (;;) {
        if (em != NULL && em->checkStatus(EM_STATUS_5) == 0) {
            SndRoomStrStop(0);
            SndEventStrStop(0);
            ((cPl0f*)GetEmPtrFromList(0xA0))->stopEngine();
            SceEventStart(false);
            SYS_ON(SYSTEM_FLAG_15);
            EmMgr.destroy(pWork->boss);
            EffectEventDelete();
            DmgMgr.beginEvent(0);
            SceSleep(2);
            EvtMgr.DivEvent(true);
            if (EvtMgr.EvtReadExec("event/evd/r10bs20.evd", 0, 0) == 0) {
                pWork->act_btn_count = 30;
            }
            if (RMF_CK(RMF_EVENT_S20_CANCELLED)) {
                if (EvtMgr.EvtReadExec("event/evd/r10bs20c.evd", 0, 0) == 0) {
                    pWork->act_btn_count = 30;
                }
            }
            EvtMgr.EvtPosSet(39974.7f, -50000.0f, 62609.1f, 0.24977f);
            if (pWork->act_btn_count >= 15) {
                EvtMgr.EvtReadExec("event/evd/r10bs22.evd", 0, 0x10);
                EvtMgr.EvtPosSet(127672.0f, -174.998f, 170985.0f, 2.99185f);
            } else {
                EvtMgr.EvtReadExec("event/evd/r10bs21.evd", 0, 2);
                SceExit();
            }
            EvtMgr.DivEvent(false);
            SceEventStart(false);
            SceSetChapterEnd((CHAPTER_NO)2, 6);
        }
        SceSleep(1);
    }
}

static void bossTask()
{
    for (;;) {
        if (!RMF_CK(RMF_BOSS_STARTED) && Flg_ck(pG->loop_flag, 2)) {
            RMF_ON(RMF_BOSS_STARTED);
            EmMgr.destroy(pWork->boss_far);
            EffectEventDelete();
            DmgMgr.beginEvent(0);
            SceSleep(2);
            EvtMgr.EvtReadExec("event/evd/r10bs10.evd", 0, 0);
            EvtMgr.EvtPosSet(123990.0f, -50000.0f, 1733.15f, 0.77766f);
            GamePointBossReset();
            pWork->boss = EmSetFromList2(0xA1, 1);
            SceExec(SCE_TASK_ANY, (void*)bossDeadTask, NULL, 0, SCE_PRIORITY_2, NULL);
            CamCtrl.Comeback(0);
            LightMgr.update(0, 0);
            FadeIn(1, 40);
            cPl0f* boat = (cPl0f*)GetEmPtrFromList(0xA0);
            Vec pos;
            pos.x = 67713.0f;
            pos.y = boat->pos.y;
            pos.z = -31975.0f;
            boat->setBossStart(&pos, -1.12f);
            pPL->ot_kind = 0;
        }
        if (RMF_CK(RMF_IN_AREA_0)) {
            if (Flg_ck(pG->loop_flag, 1)) {
                RMF_OFF(RMF_IN_AREA_0);
                SceSleep(1);
            }
        } else {
            if (Flg_ck(pG->loop_flag, 0)) {
                RMF_ON(RMF_IN_AREA_0);
                SceSleep(1);
            }
        }
        if (STA_CK(STATUS_FLAG_2A)) {
            if (!RMF_CK(RMF_BOAT_RIDE)) {
                RMF_ON(RMF_BOAT_RIDE);
            }
        } else {
            if (RMF_CK(RMF_BOAT_RIDE)) {
                RMF_OFF(RMF_BOAT_RIDE);
            }
        }
        if (STA_CK(STATUS_FLAG_2A)) {
            Estgen45SetTargetCamera(1);
        } else {
            Estgen45SetTargetCamera(0);
        }
        SceSleep(1);
    }
}

static void evt00Task()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExit();
    }
    SceAtSetEnable(4, false);
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SCF_ON(SCENARIO_FLAG_5A);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(1);
    EmMgr.destroy(pWork->boss_far);
    DmgMgr.beginEvent(0);
    EffectEventDelete();
    SceSleep(2);
    EvtMgr.EvtReadExec("event/evd/r10bs00.evd", 0, 0);
    EvtMgr.EvtPosSet(-27513.0f, 10074.6f, -29873.0f, 0.49188f);
    pWork->boss_far = EmSetFromList2(0xA3, 0);
    SceEventEnd(0);
    SceExit();
}

void Evt_R10BS00_Func(Event* evt, u32)
{
}

void Evt_R10BS10_Func(Event* evt, u32)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 6) {
            if (evt->frame == 10) {
                SndStrReq(0, 4, 0x80000003, 0, 0, 0.0f);
            }
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        SndRoomStrStart(1, 0, true);
        break;
    }
}

void Evt_R10BS20_Func(Event* evt, u32)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        if (RMF_CK(RMF_EVENT_S20_CANCELLED)) {
            EvtCancelCut(evt, 9);
        }
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 9) {
            evt->CancelNoSet();
            if (evt->frame == 100) {
                evt->BeginActBtn((ACTION_TYPE)0x29);
            }
        }
        break;
    case EVT_FUNC_END:
        evt->EndActBtn();
        pWork->act_btn_count = evt->GetActBtnCount();
        break;
    case EVT_FUNC_CANCEL:
        RMF_ON(RMF_EVENT_S20_CANCELLED);
        break;
    }
}

void Evt_R10BS21_Func(Event* evt, u32)
{
}

void Evt_R10BS22_Func(Event* evt, u32)
{
}

/* The boat of the events: without its third part */
void Evt_R10BSXX_Func_Pl0f(Event* evt)
{
    cModel* mod;

    if (evt->GetMod((u32*)&mod, "pl0f00", NULL, NULL) == 1) {
        mod->be_flag |= 0x80;
        mod->light_info.flag = 4;
        cParts* p = mod->getPartsPtr(3);
        p->sca.x = 0.0f;
        p->sca.y = 0.0f;
        p->sca.z = 0.0f;
    }
}

void Evt_R10BSXX_Func_Em2f(Event* evt)
{
    cModel* mod;

    evt->GetMod((u32*)&mod, "em2f00", NULL, NULL);
}

static void setFish()
{
    EM_LIST list;

    list.ang_x = 0;
    list.ang_z = 0;
    list.id = 0x27;
    list.pos_x = -4068;
    list.pos_y = -130;
    list.pos_z = 2076;
    list.ang_y = -3003;
    list.type = 0;
    list.set_no = 0;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
    list.id = 0x27;
    list.pos_x = -4240;
    list.pos_y = -130;
    list.pos_z = 2580;
    list.ang_y = -6644;
    list.type = 0;
    list.set_no = 0;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
    list.id = 0x27;
    list.pos_x = -4312;
    list.pos_y = -130;
    list.pos_z = 1894;
    list.ang_y = -6644;
    list.type = 0;
    list.set_no = 0;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
    list.id = 0x27;
    list.pos_x = -4190;
    list.pos_y = -130;
    list.pos_z = 2293;
    list.ang_y = -3003;
    list.type = 0;
    list.set_no = 0;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
    list.id = 0x27;
    list.pos_x = -3949;
    list.pos_y = -130;
    list.pos_z = 2362;
    list.ang_y = -3003;
    list.type = 0;
    list.set_no = 0;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
}
