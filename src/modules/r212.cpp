/* Room 212: the ceiling that comes down, four switches in the floor and the machine with the drill */
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em10.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_rack.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "obj.h"
#include "obj02.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "quake.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "st2.h"
#include "sub.h"
#include "vu0vec.h"

#define SWITCH_NUM 4

/* What the game remembers of this room. */
enum R212_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_SWITCHES_DOWN = 1,
    RSF_DRILL_STOPPED = 2,
    RSF_BOX_OPEN_0 = 3,
    RSF_BOX_OPEN_1 = 4,
    RSF_RACK_ON_SWITCH_0 = 5,        /* the first rack stands on it, one for each of the four switches */
    RSF_RACK_ON_SWITCH_1 = 9         /* the same for the second rack */
};

/* What holds until the player leaves. */
enum R212_ROOM_FLAG {
    RMF_CANCEL = 1,                  /* the player has skipped the scene */
    RMF_CEILING_STOPPED = 2,
    RMF_CHAIN_BROKEN_0 = 3,
    RMF_CHAIN_BROKEN_1 = 4,
    RMF_CHAIN_BROKEN_2 = 5,
    RMF_CHAIN_BROKEN_3 = 6,
    RMF_DOOR_LOOKED = 7,
    RMF_DRILL_AT_END = 8
};

/* A door that goes up into the wall. */
class cR212Door {
public:
    enum { SMD_ENTRANCE = 0x1B, SMD_CEILING = 0x16, SMD_DRILL = 0x22 };
    enum { STATUS_CLOSED, STATUS_OPENED, STATUS_MOVE = 4 };

    u8 r_no0;                        /* 0x00 */
    u8 r_no1;                        /* 0x01 */
    cObj* obj;                       /* 0x04 */
    Vec pos;                         /* 0x10: where it is when it is closed */
    float height;                    /* 0x20: how far it goes up */
    float speed;                     /* 0x24: when it falls */
    u32 se;                          /* 0x28 */
    int active;                      /* 0x2C */
    u32 door_flag;                   /* 0x30: its number in the flags of the doors on the map */
    u32 smd_no;                      /* 0x34 */
    int status;                      /* 0x38 */
    int timer;                       /* 0x3C */

    void init(u32 no);
    void move();
    void wait();
    void open();
    void close();
    void setOpen();
    void setClose();
    void setOpened();
    void setClosed();
    int getStatus();
};

struct R212_WORK {
    cEmRack* rack[2];                /* 0x00: they can be pushed onto the switches */
    cSat* switch_sat[SWITCH_NUM];    /* 0x08 */
    float switch_y[SWITCH_NUM];      /* 0x18 */
    u16 on;                          /* 0x28: a bit for each switch that is pressed, from 0x100 the first rack, from 0x1000 the second */
    u16 on_old;                      /* 0x2A */
    u16 on_trg;                      /* 0x2C */
    u16 on_rel;                      /* 0x2E */
    cEmWrap em[2];                   /* 0x30: they sit in the machine with the drill */
    u8 field_0x48[0x4];              /* 0x48 */
    cEmHit* hit[4];                  /* 0x4C: the chains of the ceiling */
    int mes_no;                      /* 0x5C: what she calls out */
    cSat* drill_sat;                 /* 0x60 */
    cSat* drill_eat;                 /* 0x64 */
    cSat* drill_room_eat;            /* 0x68 */
    cSat* ceiling_eat;               /* 0x6C */
    cR212Door entrance;              /* 0x70 */
    cR212Door ceiling_door;          /* 0xB0 */
    cR212Door drill_door;            /* 0xF0 */
    u32 se;                          /* 0x130 */
};

static R212_WORK* pWork;

static void initRoom();
static void checkSwitch();
static void switchEvent();
static void switchEventEnd();
static void startEvent();
void Evt_R212S00_Func(Event* evt, u32 arg);
static void ceilingTask();
static void chainTask();
static void lookDoor();
static void ceilingCallTask();
static void ashleyCall(cSubChar* sub);
static void lookCallTask();
static void drillEvent();
static void drillEventEnd();
static void drillStopTask();
static void drillTask();
static void ashleyStep(cSubChar* sub);
static void lookCeiling();
static void lockTask();
static void openBox(int no);
static void setOpenedBox(int no);

/* The flags of the room for each switch: which rack stands on it */
static int rack_flag[SWITCH_NUM][2] = {
    { RSF_RACK_ON_SWITCH_0, RSF_RACK_ON_SWITCH_1 },
    { RSF_RACK_ON_SWITCH_0 + 1, RSF_RACK_ON_SWITCH_1 + 1 },
    { RSF_RACK_ON_SWITCH_0 + 2, RSF_RACK_ON_SWITCH_1 + 2 },
    { RSF_RACK_ON_SWITCH_0 + 3, RSF_RACK_ON_SWITCH_1 + 3 }
};
static Vec rack_pos[SWITCH_NUM] = {
    { 2058.0f, 0.0f, 4099.0f },
    { 2058.0f, 0.0f, 11891.0f },
    { -1739.0f, 0.0f, 11891.0f },
    { -1739.0f, 0.0f, 4099.0f },
};

void R212Init()
{
    pWork = (R212_WORK*)mem_calloc(sizeof(R212_WORK), NULL, 0, true, 13, 16);
    pWork->entrance.init(cR212Door::SMD_ENTRANCE);
    pWork->ceiling_door.init(cR212Door::SMD_CEILING);
    pWork->drill_door.init(cR212Door::SMD_DRILL);
    pWork->ceiling_door.setOpened();
    pWork->drill_door.setOpened();
    initRoom();
    SceExec(SCE_TASK_ANY, (void*)lockTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSetItemEvent(11, 0x81, RSF_BOX_OPEN_0, 10, (void*)openBox, (void*)setOpenedBox, (void*)6, false);
    SceSetItemEvent(12, 0x80, RSF_BOX_OPEN_1, 11, (void*)openBox, (void*)setOpenedBox, (void*)62, false);
}

static void initRoom()
{
    cObj* ceiling = SmdGetObjPtr(0x1A);

    ceiling->be_flag &= ~BE_TRANS;
    pWork->ceiling_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &ceiling->pos, &ceiling->ang, 2);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)startEvent, NULL, 1);
        EvtMgr.SetFunc("evt_r212s00_func", (u32)Evt_R212S00_Func);
        SceExec(SCE_TASK_ANY, (void*)chainTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceAtSetEnable(9, false);
    if (getRoomEtcRack(5, &pWork->rack[0], 1)) {
        pWork->rack[0]->setRange(4600.0f, 2800.0f, 7256.0f, 2800.0f);
    }
    if (getRoomEtcRack(6, &pWork->rack[1], 1)) {
        pWork->rack[1]->setRange(5300.0f, 2800.0f, 6556.0f, 2800.0f);
    }
    if (RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
        SceAtSetEnable(6, false);
        if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
            pWork->entrance.setOpened();
        }
        for (int i = 0; i < SWITCH_NUM; i++) {
            if (RSF_CK(pG->room_no, rack_flag[i][0])) {
                if (pWork->rack[0]) {
                    pWork->rack[0]->setPos(rack_pos[i]);
                    pWork->rack[0]->range_flag |= 0x20;
                }
            }
            if (RSF_CK(pG->room_no, rack_flag[i][1])) {
                if (pWork->rack[1]) {
                    pWork->rack[1]->setPos(rack_pos[i]);
                    pWork->rack[1]->range_flag |= 0x20;
                }
            }
        }
    } else {
        SceExec(SCE_TASK_ANY, (void*)switchEvent, NULL, 0, SCE_PRIORITY_2, NULL);
        if (!STA_CK(STATUS_FLAG_65)) {
            STA_ON(STATUS_FLAG_65);
            SubCharInit(1, pPL->pos, pPL->ang.y);
            SubCharCtrl(SCC_MODE_FOLLOW, 0);
        }
    }
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pWork->switch_sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &pos, 8);
    pWork->switch_sat[1] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &pos, 7);
    pWork->switch_sat[2] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &pos, 6);
    pWork->switch_sat[3] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &pos, 9);
    pWork->switch_y[0] = SmdGetObjPtr(0xD)->pos.y;
    pWork->switch_y[1] = SmdGetObjPtr(0xF)->pos.y;
    pWork->switch_y[2] = SmdGetObjPtr(0x12)->pos.y;
    pWork->switch_y[3] = SmdGetObjPtr(0x10)->pos.y;
    pWork->drill_door.setOpened();
    if (!RSF_CK(pG->room_no, RSF_DRILL_STOPPED)) {
        cObj* drill = SmdGetObjPtr(0x2A);
        cEm10* em;

        if (pWork->em[0].setEm(0xD7, 4, true, true, false)) {
            em = (cEm10*)pWork->em[0].getPtr();
            em->setDrill(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), drill, 0);
        }
        if (pWork->em[1].setEm(0xD8, 4, true, true, false)) {
            em = (cEm10*)pWork->em[1].getPtr();
            em->setDrill(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), drill, 1);
        }
        SceExec(SCE_TASK_ANY, (void*)drillEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        int smd_no[3] = { 0x2A, 0x2B, 0x2C };
        float pos_z[3] = { 13363.0f, 15384.0f, 16017.0f };

        for (u32 i = 0; i < 3; i++) {
            cObj* obj = SmdGetObjPtr(smd_no[i]);
            obj->pos.z = pos_z[i];
            obj->matUpdate();
            obj->be_flag &= ~BE_MOVE;
        }
        SmdGetObjPtr(0x32)->be_flag &= ~BE_TRANS;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 12, 0, 0, NULL, NULL);
    }
    cObj* obj = SmdGetObjPtr(0x2C);
    Vec zero = { 0.0f, 0.0f, 0.0f };
    pWork->drill_sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &obj->pos, &obj->ang, 1);
    pWork->drill_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &obj->pos, &obj->ang, 3);
    pWork->drill_room_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero, &zero, 1);
}

void R212Main()
{
    cObj* ceiling = SmdGetObjPtr(0xC);

    checkSwitch();
    pWork->entrance.move();
    pWork->ceiling_door.move();
    pWork->drill_door.move();
    pWork->ceiling_eat->setCoord(ceiling->pos, ceiling->ang);
}

/* The four switches in the floor: they go down under the player, Ashley and the racks. */
static void checkSwitch()
{
    int smd_no[SWITCH_NUM] = { 0xD, 0xF, 0x12, 0x10 };

    u32 i;

    pWork->on = 0;
    for (i = 0; i < SWITCH_NUM; i++) {
        if (SceAtCheckHitModel(i + 2, pPL)) {
            pWork->on |= 1 << i;
        }
        if (pSUB) {
            if (SceAtCheckHitModel(i + 2, pSUB)) {
                pWork->on |= 1 << i;
            }
        }
        if (pWork->rack[0]) {
            if (SceAtCheckHitModel(i + 2, pWork->rack[0])) {
                pWork->on |= 1 << i;
                pWork->on |= 1 << (i + 8);
            }
        }
        if (pWork->rack[1]) {
            if (SceAtCheckHitModel(i + 2, pWork->rack[1])) {
                pWork->on |= 1 << i;
                pWork->on |= 1 << (i + 12);
            }
        }
    }
    pWork->on_trg = (pWork->on_old ^ pWork->on) & pWork->on;
    pWork->on_rel = (pWork->on_old ^ pWork->on) & pWork->on_old;
    pWork->on_old = pWork->on;
    for (i = 0; i < SWITCH_NUM; i++) {
        cObj* obj = SmdGetObjPtr(smd_no[i]);

        if ((pWork->on_trg >> i) & 1) {
            obj->pos.y = pWork->switch_y[i] - 60.0f;
            obj->matUpdate();
            RoomSeCall(8, &obj->pos, 0, 0, obj);
        }
        if ((pWork->on_rel >> i) & 1) {
            obj->pos.y = pWork->switch_y[i];
            obj->matUpdate();
            RoomSeCall(9, &obj->pos, 0, 0, obj);
        }
        if ((pWork->on_trg >> (i + 8)) & 1) {
            pWork->rack[0]->pos.y -= 60.0f;
        }
        if ((pWork->on_trg >> (i + 12)) & 1) {
            pWork->rack[1]->pos.y -= 60.0f;
        }
        if ((pWork->on_rel >> (i + 8)) & 1) {
            pWork->rack[0]->pos.y += 60.0f;
        }
        if ((pWork->on_rel >> (i + 12)) & 1) {
            pWork->rack[1]->pos.y += 60.0f;
        }
    }
}

/* With all four switches down the door opens. */
static void switchEvent()
{
    while (!RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
        if ((pWork->on & 0xF) == 0xF) {
            RSF_ON(pG->room_no, RSF_SWITCHES_DOWN);
        }
        if (DebugTrg(0) == 1) {
            RSF_ON(pG->room_no, RSF_SWITCHES_DOWN);
        }
        SceSleep(1);
    }
    for (int i = 0; i < SWITCH_NUM; i++) {
        if ((pWork->on >> (i + 8)) & 1) {
            RSF_ON(pG->room_no, rack_flag[i][0]);
        }
        if ((pWork->on >> (i + 12)) & 1) {
            RSF_ON(pG->room_no, rack_flag[i][1]);
        }
    }
    SceEventStart(false);
    CamCtrl.CutCall(3);
    pWork->rack[0]->be_flag &= ~BE_TRANS;
    pWork->rack[1]->be_flag &= ~BE_TRANS;
    pWork->rack[0]->range_flag |= 0x20;
    pWork->rack[1]->range_flag |= 0x20;
    pWork->entrance.setOpen();
    SceSetEventCancel(true, (void*)switchEventEnd, NULL, RMF_CANCEL, true);
    while (pWork->entrance.getStatus() != cR212Door::STATUS_OPENED) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    switchEventEnd();
}

static void switchEventEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->entrance.setOpened();
    }
    CamCtrl.Comeback(0);
    pWork->rack[0]->be_flag |= BE_TRANS;
    pWork->rack[1]->be_flag |= BE_TRANS;
    SceEventEnd(0);
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void startEvent()
{
    Vec pos = { -508.0f, 0.0f, -2166.0f };

    SearchEmModule(0x11);
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r212s00.evd", 0, 0);
    EvtMgr.EvtPosSet(1628.86f, 2.1748f, -4288.25f, 2.46986f);
    setPosAng(pPL, pos, -2.68f);
    if (pSUB) {
        setPosAng(pSUB, pos, -2.68f);
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
    pWork->entrance.setClosed();
    SceExec(SCE_TASK_ANY, (void*)ceilingTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lookCeiling, NULL, 1);
    SceEventEnd(0);
    SceExit();
}

void Evt_R212S00_Func(Event* evt, u32 arg)
{
}

/* The ceiling comes down until its chains are shot, or on the player. */
static void ceilingTask()
{
    Vec pos = { -768.0f, 0.0f, -6180.0f };
    cObj* ceiling = SmdGetObjPtr(0xC);
    cObj* chain = SmdGetObjPtr(0x15);
    cObj* thorn = SmdGetObjPtr(0x1A);
    cObj* shade = SmdGetObjPtr(0);

    RoomSeCall(0x14, &pos, 0, 0, NULL);
    thorn->be_flag |= BE_TRANS;
    ceiling->be_flag |= BE_TRANS;
    chain->be_flag |= BE_TRANS;
    ceiling->be_flag |= BE_MOVE;
    thorn->be_flag |= BE_MOVE;
    chain->be_flag |= BE_MOVE;
    shade->be_flag |= BE_MOVE | BE_NO_CLIP;
    QuakeExec(0, 0, 3000, 5.0f, 2);
    SceExec(SCE_TASK_ANY, (void*)ceilingCallTask, NULL, 0, SCE_PRIORITY_2, NULL);
    u32 time = 0;
    do {
        if (time % 10 == 0) {
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 8, 0, 0, NULL, NULL);
        }
        ceiling->pos.y -= 2.0f;
        thorn->pos.y -= 2.0f;
        chain->pos.y -= 2.0f;
        shade->pos.y -= 2.0f;
        time++;
        if (ceiling->pos.y <= -2750.0f) {
            RoomSeCall(0x16, &pos, 0, 0, NULL);
            SceEventStart(false);
            CamCtrl.CutCall(8);
            while (ceiling->pos.y >= -3500.0f) {
                ceiling->pos.y -= 30.0f;
                thorn->pos.y -= 30.0f;
                chain->pos.y -= 30.0f;
                shade->pos.y -= 30.0f;
                SceSleep(1);
            }
            while (ceiling->pos.y >= -5000.0f) {
                ceiling->pos.y -= 100.0f;
                thorn->pos.y -= 100.0f;
                chain->pos.y -= 100.0f;
                shade->pos.y -= 100.0f;
                SceSleep(1);
            }
            QuakeExec(0, 0, 10, 10.0f, 2);
            RoomSeCall(0x15, &pos, 0, 0, NULL);
            DiedemoExec(0x2D, 0);
        }
        SceSleep(1);
    } while (!RMF_CK(RMF_CEILING_STOPPED));
    RoomSeCall(0x15, &pos, 0, 0, NULL);
    SndRoomStrStop(2);
    SndBgmTblSet(0x212, 1);
    QuakeKill(0);
    SceSleep(2);
    ceiling->be_flag &= ~BE_MOVE;
    thorn->be_flag &= ~BE_MOVE;
    chain->be_flag &= ~BE_MOVE;
    shade->be_flag &= ~BE_MOVE;
    SceExit();
}

struct CHAIN_EFF {
    int est_no;                      /* 0x0: the light on it */
    int id;                          /* 0x4 */
    int break_est_no;                /* 0x8 */
};

/* The four chains of the ceiling can be shot; it stops when all are broken. */
static void chainTask()
{
    Vec pos;
    cObj* ceiling = SmdGetObjPtr(0x15);
    Vec hit_pos[4] = {
        { -2475.0f, 5089.0f, -7240.0f },
        { 1459.0f, 5089.0f, -7240.0f },
        { -2475.0f, 5089.0f, -3270.0f },
        { 1476.0f, 5089.0f, -3266.0f },
    };
    CHAIN_EFF eff[4] = { { 2, 4, 6 }, { 0, 2, 4 }, { 3, 5, 7 }, { 1, 3, 5 } };
    u32 i;

    for (i = 0; i < 4; i++) {
        PSVECSubtract(&hit_pos[i], &ceiling->pos, &pos);
        pWork->hit[i] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, NULL, 0);
        pWork->hit[i]->setParent((cEm*)ceiling, 0, 0);
        YarareInit(pWork->hit[i], 0.0f, 0.0f, 0.0f, 400.0f, 0.0f, 0, 1);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, eff[i].est_no, 0x800, eff[i].id, NULL, NULL);
    }
    for (;;) {
        for (i = 0; i < 4; i++) {
            if (!RMF_CK(i + RMF_CHAIN_BROKEN_0)) {
                if (pWork->hit[i]->ckStatus() == 1) {
                    RMF_ON(i + RMF_CHAIN_BROKEN_0);
                    EffectEspDelete(0x800, eff[i].id, NULL, NULL);
                    EffectEspgenDelete(0x800, eff[i].id, NULL);
                    EffectEfmDelete(0x800, eff[i].id, NULL);
                    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, eff[i].break_est_no, 0, 0, NULL, NULL);
                    RoomSeCall(0x12, NULL, 0, 0, NULL);
                }
            }
        }
        if (RMF_CK(RMF_CHAIN_BROKEN_0) && RMF_CK(RMF_CHAIN_BROKEN_1) && RMF_CK(RMF_CHAIN_BROKEN_2) && RMF_CK(RMF_CHAIN_BROKEN_3)) {
            break;
        }
        if (SceAtHitCheck(7) || SceAtHitCheck(8)) {
            pWork->ceiling_door.setClose();
        }
        SceSleep(1);
    }
    RMF_ON(RMF_CEILING_STOPPED);
    pWork->ceiling_door.setOpen();
    SceExit();
}

static void lookDoor()
{
    SceMesSet(2, 0, 1, 100, mesBottom());
    if (!RMF_CK(RMF_DOOR_LOOKED)) {
        RMF_ON(RMF_DOOR_LOOKED);
        SceExec(SCE_TASK_ANY, (void*)lookCallTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExit();
}

/* Ashley calls out what is to be done when the player takes too long. */
static void ceilingCallTask()
{
    SceSleep(750);
    if (!RMF_CK(RMF_DOOR_LOOKED)) {
        RMF_ON(RMF_DOOR_LOOKED);
        pWork->mes_no = 5;
        if (!RMF_CK(RMF_CHAIN_BROKEN_0) && !RMF_CK(RMF_CHAIN_BROKEN_1) && !RMF_CK(RMF_CHAIN_BROKEN_2) && !RMF_CK(RMF_CHAIN_BROKEN_3)) {
            SetSubAux(ashleyCall, NULL);
        }
    }
    SceSleep(300);
    if (!RMF_CK(RMF_CEILING_STOPPED)) {
        pWork->mes_no = 4;
        SetSubAux(ashleyCall, NULL);
    }
    SceExit();
}

static void ashleyCall(cSubChar* sub)
{
    cObj* ceiling = SmdGetObjPtr(0x15);

    switch (sub->r_no[2]) {
    case 0:
        if (pG->sub_costume == 2) {
            sub->dmg_info.set(0, 0x80);
        }
        sub->cModel::motionSet(DataAdr(pG->room_data, 37), 10, 0, 1, 0);
        sub->r_no[2]++;
    case 1:
        if (sub->motionMove()) {
            sub->cModel::motionSet(DataAdr(pG->room_data, 38), 10, 0, 1, 0);
            sub->r_no[2]++;
            cMes.MesSet(pWork->mes_no, 100, mesBottom(), 0x01000052, 0, 0, 4);
            RoomSeCall(0x13, &sub->pos, 0, 0, sub);
        }
        break;
    case 2:
        if (sub->motionMove()) {
            sub->cModel::motionSet(DataAdr(pG->room_data, 39), 10, 0, 1, 0);
            sub->r_no[2]++;
            cMes.DeleteAll();
        }
        break;
    case 3:
        if (sub->motionMove()) {
            if (pG->sub_costume == 2) {
                pSUB->dmg_info.clear();
            }
            sub->r_no[0] = 0;
            sub->r_no[1] = 0;
            sub->r_no[2] = 0;
            sub->r_no[3] = 0;
        }
        break;
    }
    sub->ang.y += Muku(&sub->pos, &ceiling->pos, sub->ang.y, 0.3926991f);
}

static void lookCallTask()
{
    SceSleep(150);
    pWork->mes_no = 3;
    if (!RMF_CK(RMF_CHAIN_BROKEN_0) && !RMF_CK(RMF_CHAIN_BROKEN_1) && !RMF_CK(RMF_CHAIN_BROKEN_2) && !RMF_CK(RMF_CHAIN_BROKEN_3)) {
        SetSubAux(ashleyCall, NULL);
    }
    SceExit();
}

/* Ashley is caught behind a door while the machine with the drill comes. */
static void drillEvent()
{
    while (!pSUB || !SceAtCheckHitModel(0x13, pSUB)) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 0, true);
    SceEventStart(false);
    pWork->em[0].setNoSuspend(true);
    pWork->em[1].setNoSuspend(true);
    pSUB->setNoSuspend(1);
    setPosAng(pSUB, -15000.0f, 0.0f, 16160.0f, 0.0f);
    SetSubAux(ashleyStep, NULL);
    CamCtrl.CutCall(9);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)drillEventEnd, NULL, RMF_CANCEL, true);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 13, 1, 6, NULL, NULL);
    pWork->drill_door.setClose();
    while (pWork->drill_door.getStatus() != cR212Door::STATUS_CLOSED) {
        SceSleep(1);
    }
    SceSleep(30);
    pWork->se = RoomSeCall(0, &SmdGetObjPtr(0x2C)->pos, 0, 0x80000000, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 9, 1, 2, NULL, NULL);
    SmdGetObjPtr(0x32)->be_flag &= ~BE_TRANS;
    CamCtrl.CutCall(4);
    SceSleep(10);
    pWork->se = RoomSeCall(2, NULL, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(5);
    pWork->se = EmSeCall(0x1A, NULL, 0x11, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(6);
    pWork->se = EmSeCall(0x4E, NULL, 0x11, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    drillEventEnd();
}

static void drillEventEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->drill_door.setClosed();
        SmdGetObjPtr(0x32)->be_flag &= ~BE_TRANS;
        RoomSeCall(0, &SmdGetObjPtr(0x2C)->pos, 0, 0x80000000, NULL);
        EffectEspDelete(1, 6, NULL, NULL);
        EffectEspgenDelete(1, 6, NULL);
        EffectEfmDelete(1, 6, NULL);
        SndStop(pWork->se, 0);
    }
    if (SceAtHitCheck(0xE)) {
        setPosAng(pPL, -15140.0f, 0.0f, 19300.0f, 3.09f);
    }
    SubCharCtrl(SCC_MODE_EVENT, 0);
    setPosAng(pSUB, -15000.0f, 0.0f, 16160.0f, 0.0f);
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 36), 0, 0, 5, 0);
    pWork->em[0].setNoSuspend(false);
    pWork->em[1].setNoSuspend(false);
    pSUB->setNoSuspend(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->drill_room_eat->flag &= ~0x4;
    SceExec(SCE_TASK_ANY, (void*)drillTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)drillStopTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* When both who drive it are dead, or it has come to the end, the door opens again. */
static void drillStopTask()
{
    for (;;) {
        if (!pWork->em[0].isActive() && !pWork->em[1].isActive()) {
            RSF_ON(pG->room_no, RSF_DRILL_STOPPED);
            break;
        }
        if (pG->sub_costume == 2 && RMF_CK(RMF_DRILL_AT_END)) {
            RSF_ON(pG->room_no, RSF_DRILL_STOPPED);
            break;
        }
        if (pG->sub_costume == 2 && pSUB) {
            pSUB->dmg_info.set(0, 10);
        }
        SceSleep(1);
    }
    pWork->drill_door.setOpen();
    while (pWork->drill_door.getStatus() != cR212Door::STATUS_OPENED) {
        if (pG->sub_costume == 2 && pSUB) {
            pSUB->dmg_info.set(0, 10);
        }
        SceSleep(1);
    }
    SceSleep(5);
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    SceAtDataReset(0);
    SceExit();
}

/* The machine drives to the wall and kills who stands in its way. */
static void drillTask()
{
    cObj* car = SmdGetObjPtr(0x2A);
    cObj* wheel = SmdGetObjPtr(0x2B);
    cObj* drill = SmdGetObjPtr(0x2C);
    Vec* wheel_speed = &((cObjScr*)wheel)->rotate.speed;
    Vec* drill_speed = &((cObjScr*)drill)->rotate.speed;

    car->be_flag |= BE_MOVE;
    wheel->be_flag |= BE_MOVE;
    drill->be_flag |= BE_MOVE;
    QuakeExec(0, 0, 3000, 10.0f, 2);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 10, 0x800, 2, NULL, NULL);
    for (;;) {
        car->pos.z += 40.0f;
        wheel->pos.z += 40.0f;
        drill->pos.z += 40.0f;
        pWork->drill_sat->setCoord(drill->pos, drill->ang);
        pWork->drill_eat->setCoord(drill->pos, drill->ang);
        if (SceAtHitCheck(0xD)) {
            Vec pos = drill->pos;
            pos.y = pPL->pos.y;
            float pl_dis = PSVECSquareDistance(&pPL->pos, &pos);
            float sub_dis = PSVECSquareDistance(&pSUB->pos, &pos);
            if (pl_dis < 1700.0f * 1700.0f) {
                pG->pl_life = 1;
                pPL->dmg_info.time = 0;
                PlWepHitCheck2(NULL, &pPL->pos, &pPL->pos, WEP_BLAST, 3, 3000.0f);
                break;
            } else if (pG->sub_costume != 2 && sub_dis < 1700.0f * 1700.0f) {
                pG->sub_life = 1;
                pSUB->dmg_info.time = 0;
                PlWepHitCheck2(NULL, &pSUB->pos, &pSUB->pos, WEP_BLAST, 3, 3000.0f);
                break;
            }
        }
        if (drill->pos.z >= 16000.0f) {
            break;
        }
        SceSleep(1);
    }
    QuakeKill(0);
    EffectEspDelete(0x800, 2, NULL, NULL);
    EffectEspgenDelete(0x800, 2, NULL);
    EffectEfmDelete(0x800, 2, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 11, 0, 0, NULL, NULL);
    RoomSeCall(1, &drill->pos, 0, 0, drill);
    for (u32 i = 0; i < 60; i++) {
        wheel_speed->z -= 0.00225f;
        drill_speed->z += 0.00275f;
        SceSleep(1);
    }
    car->be_flag &= ~BE_MOVE;
    wheel->be_flag &= ~BE_MOVE;
    drill->be_flag &= ~BE_MOVE;
    RMF_ON(RMF_DRILL_AT_END);
    SndRoomStrStop(2);
    SceExit();
}

static void ashleyStep(cSubChar* sub)
{
    switch (sub->r_no[2]) {
    case 0:
        sub->cModel::motionSet(DataAdr(pG->room_data, 40), 10, 0, 1, 0);
        sub->r_no[2]++;
    case 1:
        if (sub->motionMove()) {
            sub->cModel::motionSet(DataAdr(pG->room_data, 35), 10, 0, 1, 0);
            EmSeCall(3, &sub->pos, 3, 0, 0, NULL);
            sub->r_no[2]++;
        }
        break;
    case 2:
        if (sub->motionMove()) {
            sub->cModel::motionSet(DataAdr(pG->room_data, 36), 0, 0, 5, 0);
            sub->r_no[2]++;
        }
        break;
    case 3:
        sub->motionMove();
        break;
    }
}

static void lookCeiling()
{
    SceUpCut(0x76, -1, -1, UP_CUT_ATTR_ROOM_MES);
    SceExit();
}

static void lockTask()
{
    cEmDoor* door;

    if (getRoomEtcDoor(0, &door, 1)) {
        door->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0);
    }
    if (door) {
        while (door->ckLock()) {
            SceSleep(1);
        }
        Flg_on(pG->door_flag, 0x38);
    }
    SceExit();
}

void cR212Door::init(u32 no)
{
    active = false;
    smd_no = no;
    obj = SmdGetObjPtr(no);
    if (obj) {
        obj->be_flag |= BE_MOVE;
        pos = obj->pos;
        switch (smd_no) {
        case SMD_ENTRANCE:
            height = 2900.0f;
            door_flag = 0x3A;
            break;
        case SMD_CEILING:
            height = 2400.0f;
            SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)lookDoor, NULL, 1);
            door_flag = 0x4D;
            break;
        case SMD_DRILL:
            height = 2400.0f;
            door_flag = 0x39;
            break;
        }
        active = true;
    }
}

void cR212Door::move()
{
    static void (cR212Door::*func[])() = { &cR212Door::wait, &cR212Door::open, &cR212Door::close };

    if (active) {
        (this->*func[r_no0])();
    }
}

void cR212Door::wait()
{
}

void cR212Door::open()
{
    u16 se_no;

    switch (r_no1) {
    case 0:
        if (smd_no == SMD_CEILING) {
            SceAtSetEnable(10, false);
            se_no = 0xE;
        } else if (smd_no == SMD_DRILL) {
            se_no = 0xA;
        } else {
            se_no = 6;
        }
        se = RoomSeCall(se_no, &obj->pos, 0, 0, obj);
        r_no1++;
    case 1:
        obj->pos.y += 30.0f;
        if (obj->pos.y > pos.y + height) {
            obj->pos.y = pos.y + height;
            r_no1++;
        }
        break;
    case 2:
        if (smd_no == SMD_CEILING) {
            se_no = 0xF;
            SceAtSetEnable(9, false);
        } else if (smd_no == SMD_DRILL) {
            se_no = 0xB;
            SceAtSetEnable(0x16, false);
        } else {
            se_no = 7;
            SceAtSetEnable(0xF, false);
            SceAtSetEnable(6, false);
        }
        se = RoomSeCall(se_no, &obj->pos, 0, 0, obj);
        obj->pos = pos;
        obj->pos.y += height;
        status = STATUS_OPENED;
        r_no0 = 0;
        r_no1 = 0;
        if (door_flag) {
            Flg_on(pG->door_flag, door_flag);
        }
        break;
    }
}

void cR212Door::close()
{
    u16 se_no = 0;

    switch (r_no1) {
    case 0:
        if (smd_no == SMD_CEILING) {
            se_no = 0x10;
            SceAtSetEnable(9, true);
            speed = -50.0f;
        } else if (smd_no == SMD_DRILL) {
            se_no = 0xC;
            SceAtSetEnable(0x16, true);
            speed = -50.0f;
        }
        se = RoomSeCall(se_no, &obj->pos, 0, 0, obj);
        r_no1++;
    case 1:
        obj->pos.y += speed;
        speed -= 10.0f;
        if (obj->pos.y < pos.y) {
            obj->pos.y = pos.y;
            r_no1++;
        }
        break;
    case 2:
        if (smd_no == SMD_CEILING) {
            se_no = 0x11;
            SceAtSetEnable(10, true);
        } else if (smd_no == SMD_DRILL) {
            se_no = 0xD;
        }
        se = RoomSeCall(se_no, &obj->pos, 0, 0, obj);
        timer = 5;
        r_no1++;
    case 3:
        obj->pos.x = pos.x + fRand1_1() * 20.0f;
        obj->pos.y = pos.y + fRand0_1() * 20.0f;
        obj->pos.z = pos.z + fRand1_1() * 20.0f;
        if (timer) {
            timer--;
        } else {
            obj->pos = pos;
            timer = 30;
            r_no1++;
        }
        break;
    case 4:
        if (timer) {
            timer--;
        } else {
            status = STATUS_CLOSED;
            r_no0 = 0;
        }
        if (door_flag) {
            Flg_off(pG->door_flag, door_flag);
        }
        break;
    }
}

void cR212Door::setOpen()
{
    if (active && status != STATUS_OPENED && r_no0 != 1) {
        status = STATUS_MOVE;
        r_no0 = 1;
        r_no1 = 0;
    }
}

void cR212Door::setClose()
{
    if (active && status != STATUS_CLOSED && r_no0 != 2) {
        status = STATUS_MOVE;
        r_no0 = 2;
        r_no1 = 0;
    }
}

void cR212Door::setOpened()
{
    if (active) {
        status = STATUS_OPENED;
        obj->pos.y = pos.y + height;
        r_no0 = 0;
        r_no1 = 0;
        if (smd_no == SMD_CEILING) {
            SceAtSetEnable(9, false);
            SceAtSetEnable(10, false);
        } else if (smd_no == SMD_DRILL) {
            SceAtSetEnable(0x16, false);
        } else {
            SceAtSetEnable(0xF, false);
            SceAtSetEnable(6, false);
        }
        SndStop(se, 0);
        if (door_flag) {
            Flg_on(pG->door_flag, door_flag);
        }
    }
}

void cR212Door::setClosed()
{
    if (active) {
        status = STATUS_CLOSED;
        obj->pos.y = pos.y;
        r_no0 = 0;
        r_no1 = 0;
        if (smd_no == SMD_CEILING) {
            SceAtSetEnable(9, true);
            SceAtSetEnable(10, true);
        } else if (smd_no == SMD_DRILL) {
            SceAtSetEnable(0x16, true);
        } else {
            SceAtSetEnable(0xF, true);
        }
        SndStop(se, 0);
        if (door_flag) {
            Flg_off(pG->door_flag, door_flag);
        }
    }
}

int cR212Door::getStatus()
{
    if (active) {
        return status;
    }
    return -1;
}

static void openBox(int no)
{
    switch (no) {
    case 6:
        OpenBoxMain(OPEN_BOX_LID_X_MINUS, false, 0x5B, no, -1, -1);
        break;
    case 62:
        OpenBoxMain(OPEN_BOX_SLIDE_Z_PLUS, false, 0x1B, no, -1, -1);
        break;
    }
}

static void setOpenedBox(int no)
{
    switch (no) {
    case 6:
        OpenBoxMain(OPEN_BOX_LID_X_MINUS, true, 0x5B, no, -1, -1);
        break;
    case 62:
        OpenBoxMain(OPEN_BOX_SLIDE_Z_PLUS, true, 0x1B, no, -1, -1);
        break;
    }
    SceExit();
}
