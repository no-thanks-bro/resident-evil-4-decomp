/* Room 101: the village: the fight until the bell rings */
#include "noname.h"
#include "new.h"
#include "filter.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "area.h"
#include "cam_ctrl.h"
#include "cam_qfps.h"
#include "em.h"
#include "em_door.h"
#include "em_rack.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "obj01.h"
#include "obj13.h"
#include "pad.h"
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
#include "sscrn.h"
#include "st1.h"
#include "sub.h"

/* What the game remembers of this room. */
enum R101_SAVE_FLAG {
    RSF_GATE_EM_SET_0 = 0,           /* they came through the first gate */
    RSF_GATE_EM_SET_1 = 1,
    RSF_REINFORCED = 2,
    RSF_GATE_EM_SET = 3,
    RSF_BINOCULAR_DONE = 5,
    RSF_FIGHT_STARTED = 6,
    RSF_FIGHT_END = 7,
    RSF_HOUSE_ENTERED = 8,           /* the man with the saw has come */
    RSF_RETURN_EM_SET = 9,           /* the ones for a later visit */
    RSF_TERM_OPENED = 10,
    RSF_AMBUSH_SET = 11,
    RSF_EM_1B_SET = 12,
    RSF_EM_1A_SET = 13,
    RSF_GATE_EM_IN = 15
};

/* What holds until the player leaves. */
enum R101_ROOM_FLAG {
    RMF_BELL_DONE = 2,
    RMF_BELL_STARTED = 3,
    RMF_SMD_HIDDEN = 4               /* what stands in the way of two cameras */
};

struct R101_WORK {
    s8 em_num;                       /* 0x00: how many villagers have come so far */
    u8 field_0x01[0x1F];             /* 0x01 */
    cObjLadder* ladder[3];           /* 0x20: at the windows of the house */
    cEmWrap em[10];                  /* 0x2C */
    cEmWrap* group0[5];              /* 0xA4: come through one gate */
    cEmWrap* group1[5];              /* 0xB8: through the other one */
};

static R101_WORK* pWork;

static void bridgeTask();
static void torchTask();
static void throwTorch(Vec* from, Vec* to);
static void fightTask();
static void moneyMes();
static void bellTask();
static void saveTask();
static void openTermTask();
static void doorTask();
static void houseTask();
static void reinforceTask();
static void gateEnd(int group);
static void gateTask();
static void gateMes0();
static void gateMes1();
static void keyTask();
static void keyDoorTask();
static void doorMes();
static void findTask(int again);
static void musicTask();
static void ambushTask();
static void startFight();
static void rackTask();
static void binocularTask();
static void talkTask();
void Evt_R101S21_Func(Event* evt, u32 no);
void Evt_R101S30_Func(Event* evt, u32 no);

/* The villagers go away: the fight counts as won, the doors open. */
inline void setFightEnd()
{
    RSF_ON(pG->room_no, RSF_FIGHT_END);
    SCF_OFF(SCENARIO_FLAG_24);
    Flg_on(pG->door_flag, 0x1E);
    Flg_on(pG->door_flag, 0x22);
}

void R101Init()
{
    cEmDoor* door;
    cEmRack* rack;
    cEmWindow* window;

    pWork = (R101_WORK*)mem_calloc(sizeof(R101_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_53);
    pWork->group0[0] = &pWork->em[0];
    pWork->group0[1] = &pWork->em[1];
    pWork->group0[2] = &pWork->em[2];
    pWork->group0[3] = &pWork->em[3];
    pWork->group0[4] = &pWork->em[4];
    pWork->group1[0] = &pWork->em[5];
    pWork->group1[1] = &pWork->em[6];
    pWork->group1[2] = &pWork->em[7];
    pWork->group1[3] = &pWork->em[8];
    pWork->group1[4] = &pWork->em[9];
    pWork->em_num = 0;
    if (!SCF_CK(SCENARIO_FLAG_12)) {
        SCF_ON(SCENARIO_FLAG_12);
        SceExec(SCE_TASK_ANY, (void*)saveTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    EvtMgr.SetFunc("evt_r101s21_func", (u32)Evt_R101S21_Func);
    EvtMgr.SetFunc("evt_r101s30_func", (u32)Evt_R101S30_Func);
    if (getRoomEtcDoor(0xB, &door, 1)) {
        door->setLock(DataAdr(pG->room_data, 30), DataAdr(pG->room_data, 31), 0, 0);
    }
    if (getRoomEtcRack(0xD, &rack, 1)) {
        rack->setRange(0.0f, 1000.0f, 0.0f, 2000.0f);
    }
    if (getRoomEtcRack(0xF, &rack, 1)) {
        rack->setRange(2000.0f, 2000.0f, 0.0f, 2600.0f);
        if (!RSF_CK(pG->room_no, RSF_FIGHT_END)) {
            rack->em_flag |= 0x80000000;
        }
    }
    if (getRoomEtcRack(0x11, &rack, 1)) {
        rack->pos.x = 6656.0f;
        rack->pos.y = 902.0f;
        rack->pos.z = 8925.0f;
        rack->setRange(2000.0f, 800.0f, 0.0f, 4400.0f);
    }
    if (!RSF_CK(pG->room_no, RSF_HOUSE_ENTERED)) {
        if (getRoomEtcLadder(5, &pWork->ladder[0], 1)) {
            pWork->ladder[0]->setOff();
        }
        if (getRoomEtcLadder(6, &pWork->ladder[1], 1)) {
            pWork->ladder[1]->setOff();
        }
        if (getRoomEtcLadder(7, &pWork->ladder[2], 1)) {
            pWork->ladder[2]->setOff();
        }
    }
    Vec pos;
    Vec ang;
    pos.x = -2880.0f;
    pos.z = 2810.0f;
    ang.x = 0.0f;
    ang.y = -PI / 2;
    ang.z = 0.0f;
    pos.y = 1550.0f;
    SndCall(6, 0x58, &pos, 0, 0, NULL);
    SceAtDataSet_exec(0x20, SCE_LEVEL_ANY, 0, (void*)bridgeTask, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_FIGHT_END)) {
        if (!RSF_CK(pG->room_no, RSF_AMBUSH_SET)) {
            SceAtDataSet_exec(15, SCE_LEVEL_ANY, 0, (void*)ambushTask, NULL, 1);
        }
        if (!RSF_CK(pG->room_no, RSF_FIGHT_STARTED)) {
            SceExec(SCE_TASK_ANY, (void*)findTask, NULL, 0, SCE_PRIORITY_2, NULL);
            SceAtDataSet_exec(0x13, SCE_LEVEL_ANY, 0, (void*)talkTask, NULL, 1);
            EmReadSearch(0x26, NULL, 0);
            SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)binocularTask, NULL, 1);
        } else {
            SceExec(SCE_TASK_ANY, (void*)fightTask, NULL, 0, SCE_PRIORITY_2, NULL);
            SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)gateMes0, NULL, 1);
            SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)gateMes1, NULL, 1);
        }
        if (!RSF_CK(pG->room_no, RSF_HOUSE_ENTERED)) {
            EmReadSearch(0x15, NULL, 0);
            if (getRoomEtcWindow(0, &window, 1)) {
                window->SetEnableDamage(false);
            }
            if (getRoomEtcWindow(0x13, &window, 1)) {
                window->SetEnableDamage(false);
            }
            SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)houseTask, NULL, 2);
            SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        SceExec(SCE_TASK_ANY, (void*)torchTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceExec(SCE_TASK_ANY, (void*)rackTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (!RSF_CK(pG->room_no, RSF_TERM_OPENED)) {
            SceExec(SCE_TASK_ANY, (void*)openTermTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (SCF_CK(SCENARIO_FLAG_0A)) {
            if (!RSF_CK(pG->room_no, RSF_RETURN_EM_SET)) {
                RSF_ON(pG->room_no, RSF_RETURN_EM_SET);
                pG->em_list[0x14].flag |= 1;
                pG->em_list[0x15].flag |= 1;
                pG->em_list[0x16].flag |= 1;
                pG->em_list[0x17].flag |= 1;
                pG->em_list[0x1E].flag |= 1;
                pG->em_list[0x1F].flag |= 1;
                ClearEmDie(0x14);
                ClearEmDie(0x15);
                ClearEmDie(0x16);
                ClearEmDie(0x17);
                ClearEmDie(0x1E);
                ClearEmDie(0x1F);
                pG->em_list[0x48].flag |= 1;
                pG->em_list[0x49].flag |= 1;
                pG->em_list[0x4A].flag |= 1;
            }
            SceExec(SCE_TASK_ANY, (void*)findTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
        }
    }
    if (!Flg_ck(pG->door_flag, 6)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)doorMes, NULL, 1);
    }
    if (!Flg_ck(pG->door_flag, 2)) {
        SceAtDataSet_exec(0x19, SCE_LEVEL_ANY, 0, (void*)keyDoorTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceAtSetEnable(0xA3, true);
    RoomData.getRoomSavePtr(pG->room_no);
    if (pG->level < 4) {
        SceAtSetEnable(0x8A, false);
    }
}

void R101Main()
{
    if (!RSF_CK(pG->room_no, RSF_FIGHT_END)) {
        if (!RSF_CK(pG->room_no, RSF_EM_1B_SET) && Flg_ck(pG->loop_flag, 0) && SceCountEmAlive(0x10, 0x20) < 9) {
            RSF_ON(pG->room_no, RSF_EM_1B_SET);
            EmListSetAlive(0x1B, false);
            setEm(0x1B, -1, true, true, true);
            pWork->em_num++;
        }
        if (!RSF_CK(pG->room_no, RSF_EM_1A_SET) && Flg_ck(pG->loop_flag, 0) && SceCountEmAlive(0x10, 0x20) < 9) {
            RSF_ON(pG->room_no, RSF_EM_1A_SET);
            EmListSetAlive(0x1A, false);
            setEm(0x1A, -1, true, true, true);
            pWork->em_num++;
        }
    }
    int cam_no = CamCtrl.CurrentCameraNo();
    if (cam_no == 0x18 || cam_no == 0x1A) {
        if (!RMF_CK(RMF_SMD_HIDDEN)) {
            RMF_ON(RMF_SMD_HIDDEN);
            SmdSetTrans(0x1E, 0);
        }
    } else {
        if (RMF_CK(RMF_SMD_HIDDEN)) {
            RMF_OFF(RMF_SMD_HIDDEN);
            SmdSetTrans(0x1E, 1);
        }
    }
}

static void bridgeTask()
{
    SCF_ON(SCENARIO_FLAG_5A);
    SceAtExecute(0x20);
    SceExit();
}

/* Who stays too long on the tower gets a fire bottle thrown at him. */
static void torchTask()
{
    int time = 0;
    for (;;) {
        if (SceAtHitCheck(0x18)) {
            time++;
            if (time >= 600 && time % 150 == 0) {
                Vec from = { 15307.0f, 2800.0f, -1931.0f };
                Vec to = { 17394.0f, 10800.0f, -4968.0f };
                throwTorch(&from, &to);
            }
        } else {
            time = 0;
        }
        if (RSF_CK(pG->room_no, RSF_FIGHT_END)) {
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void throwTorch(Vec* from, Vec* to)
{
    Vec speed;

    AreaGetInsidePos(*to, SceAtPtr(0x15)->area);
    CalcParabolaVector(speed, *from, *to, 2000.0f);
    Vec ang = { 0.0f, 0.0f, 0.0f };
    cObj* obj = SetObj01(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), from, &ang, &speed, 20.0f, 50.0f, 210, 5);
    Obj01SetEst(obj, 1, 0x12, 2, 1, 0x11, 0, 0x14, 0, 0);
    EstSet(obj, -1, NULL, NULL, 1, 0x10, 0, 0, obj, NULL);
}

/* Counts the dead and the time, lets others come and ends the fight. */
static void fightTask()
{
    SceSleep(10);
    pWork->em_num += SceCountEmAlive(0x10, 0x20);
    int time = 0;
    for (;;) {
        SceSleep(1);
        if (RMF_CK(RMF_BELL_STARTED)) {
            continue;
        }
        int alive = SceCountEmAlive(0x10, 0x20);
        if (!RSF_CK(pG->room_no, RSF_GATE_EM_SET) && SceCountEmAlive(0x10, 0x20) < 5) {
            RSF_ON(pG->room_no, RSF_GATE_EM_SET);
            SceExec(SCE_TASK_ANY, (void*)gateTask, NULL, 0, SCE_PRIORITY_2, NULL);
            continue;
        }
        if (RSF_CK(pG->room_no, RSF_GATE_EM_IN) && !RSF_CK(pG->room_no, RSF_REINFORCED) && SceCountEmAlive(0x10, 0x20) < 5) {
            RSF_ON(pG->room_no, RSF_REINFORCED);
            SceExec(SCE_TASK_ANY, (void*)reinforceTask, NULL, 0, SCE_PRIORITY_2, NULL);
            continue;
        }
        if (RSF_CK(pG->room_no, RSF_FIGHT_END)) {
            break;
        }
        if (!RSF_CK(pG->room_no, RSF_HOUSE_ENTERED)) {
            if (pWork->em_num - alive >= 15 || time > 11700) {
                setFightEnd();
                SceExec(SCE_TASK_ANY, (void*)bellTask, NULL, 0, SCE_PRIORITY_2, NULL);
                RMF_ON(RMF_BELL_STARTED);
                break;
            }
        } else {
            if (pWork->em_num - alive >= 18 || time > 13500) {
                setFightEnd();
                SceExec(SCE_TASK_ANY, (void*)bellTask, NULL, 0, SCE_PRIORITY_2, NULL);
                RMF_ON(RMF_BELL_STARTED);
                break;
            }
        }
        if (DebugTrg(0) == 1) {
            setFightEnd();
            SceExec(SCE_TASK_ANY, (void*)bellTask, NULL, 0, SCE_PRIORITY_2, NULL);
            RMF_ON(RMF_BELL_STARTED);
            break;
        }
        if (!STA_CK(STATUS_FLAG_13)) {
            time++;
        }
    }
    SceExit();
}

/* The two fades of the text: they keep their last colour. */
inline void showIn(u32 no, u32 time)
{
    FadeSet(no, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, time, 0, 0x80000001);
}

inline void showOut(u32 no, u32 time)
{
    FadeSet(no, (_GXColor){ 0, 0, 0, 0 }, (_GXColor){ 0, 0, 0, 0xFF }, time, 0, 1);
}

/* The end of a version for show: how much money was found, and whether it was enough. */
static void moneyMes()
{
    SceSleep(30);
    showIn(2, 120);
    cMes.setNumber(0, pG->money, 0, 0);
    cMes.MesSet(0x78, 100, 140, 0x01000051, 0, 0, 4);
    if (!Flg_ck(&pSys->option_flag, 3)) {
        if (pG->money < 30000) {
            cMes.setNumber(1, 30000, 0, 0);
            cMes.MesSet(0x79, 100, 240, 0x01000051, 1, 0, 4);
        } else {
            cMes.MesSet(0x7A, 100, 240, 0x01000051, 1, 0, 4);
            Flg_on(&pSys->option_flag, 3);
        }
    }
    while (!(Key.trg & 0x80000000)) {
        SceSleep(1);
    }
    pG->clear_cnt++;
    showOut(2, 15);
    while (FadeCheck(2)) {
        SceSleep(1);
    }
    cMes.DeleteAll();
    FadeKill(FADE_NO_2);
}

/* The bell rings and all go to church. */
static void bellTask()
{
    cEmRack* rack;
    cEmWindow* window;
    cObjLadder* ladder;
    Vec pos;
    Vec ang;

    setFightEnd();
    if (!RSF_CK(pG->room_no, RSF_HOUSE_ENTERED)) {
        SceAtSetEnable(8, false);
        if (getRoomEtcRack(0xF, &rack, 1)) {
            rack->em_flag &= ~0x80000000;
        }
    }
    SceSleep(60);
    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SndRoomStrStop(3);
    SceDestroyEm(0x10, 0x20);
    SceSleep(2);
    EvtMgr.EvtReadExec("event/evd/r101s30.evd", 0, 0);
    EvtMgr.EvtPosSet(98.1656f, 0.00183f, -1186.45f, -1.05297f);
    STA_OFF(STATUS_FLAG_73);
    RMF_ON(RMF_BELL_DONE);
    SceEventEnd(0);
    SceAtDataReset(0);
    SceAtDataReset(2);
    if (getRoomEtcWindow(0, &window, 1)) {
        window->SetEnableDamage(true);
    }
    if (getRoomEtcWindow(0x13, &window, 1)) {
        window->SetEnableDamage(true);
    }
    EmListSetAlive(0x14, false);
    EmListSetAlive(0x15, false);
    EmListSetAlive(0x16, false);
    EmListSetAlive(0x17, false);
    EmListSetAlive(0x18, false);
    EmListSetAlive(0x19, false);
    EmListSetAlive(0x1C, false);
    EmListSetAlive(0x1E, false);
    EmListSetAlive(0x1F, false);
    EmListSetAlive(0x22, false);
    EmListSetAlive(0x23, false);
    EmListSetAlive(0x24, false);
    EmListSetAlive(0x28, false);
    EmListSetAlive(0x29, false);
    EmListSetAlive(0x2A, false);
    EmListSetAlive(0x2B, false);
    EmListSetAlive(0x2C, false);
    EmListSetAlive(0x2E, false);
    EmListSetAlive(0x2F, false);
    EmListSetAlive(0x30, false);
    EmListSetAlive(0x31, false);
    EmListSetAlive(0x32, false);
    EmListSetAlive(0x36, false);
    EmListSetAlive(0x37, false);
    EmListSetAlive(0x38, false);
    EmListSetAlive(0x39, false);
    EmListSetAlive(0x3A, false);
    EmListSetAlive(0x3C, false);
    EmListSetAlive(0x3D, false);
    EmListSetAlive(0x3F, false);
    EmListSetAlive(0x40, false);
    EmListSetAlive(0x41, false);
    EmListSetAlive(0x42, false);
    EmListSetAlive(0x43, false);
    EmListSetAlive(0x45, false);
    EmListSetAlive(0x46, false);
    if (RSF_CK(pG->room_no, RSF_HOUSE_ENTERED)) {
        if (getRoomEtcLadder(5, &ladder, 1) && ladder->getStatus() == 4) {
            ladder->setStand();
        }
        if (getRoomEtcLadder(6, &ladder, 1) && ladder->getStatus() == 4) {
            ladder->setStand();
        }
        if (getRoomEtcLadder(7, &ladder, 1) && ladder->getStatus() == 4) {
            ladder->setStand();
        }
    }
    RMF_OFF(RMF_BELL_STARTED);
    openTermTask();
    SceExit();
}

static void saveTask()
{
    OpeSetOpenTerm((OpeMdtNo)12, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    if (pG->clear_cnt == 0) {
        FadeOut(1, 0);
        SceAtExecute(0xAC);
    }
    SceSleep(1);
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void openTermTask()
{
    RSF_ON(pG->room_no, RSF_TERM_OPENED);
    OpeOwTypeSet(1);
    OpeSetOpenTerm((OpeMdtNo)2, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    SceExit();
}

/* The door of the house stays open until the player goes in. */
static void doorTask()
{
    cEmDoor* door;

    if (!getRoomEtcDoor(2, &door, 1)) {
        SceExit();
    }
    door->setNoSuspend(0);
    while (!RSF_CK(pG->room_no, RSF_HOUSE_ENTERED) && !RSF_CK(pG->room_no, RSF_FIGHT_END)) {
        door->setOpenLock(0);
        SceSleep(1);
    }
    SceSleep(1);
    door->setCloseLock();
    SceSleep(30);
    door->setNormal();
    SceExit();
}

/* The player comes into the house: the man with the saw. */
static void houseTask()
{
    cEmRack* rack;
    cEmWindow* window;

    if (RSF_CK(pG->room_no, RSF_FIGHT_END)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_HOUSE_ENTERED);
    int dead = pWork->em_num - SceCountEmAlive(0x10, 0x20);
    SceAtSetEnable(8, false);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SndRoomStrStop(3);
    if (getRoomEtcRack(0xF, &rack, 1)) {
        rack->setNoSuspend(0);
        rack->pos.x = 7201.0f;
        rack->pos.z = -7280.0f;
        setPosAng(rack, rack->pos, rack->ang);
        rack->em_flag &= ~0x80000000;
    }
    SceDestroyEm(0x10, 0x20);
    SceSleep(2);
    EvtMgr.EvtReadExec("event/evd/r101s21.evd", 0, 0);
    EvtMgr.EvtPosSet(2764.57f, 0.00524f, -8911.42f, -3.05553f);
    SYS_OFF(SYSTEM_FLAG_15);
    cEmWrap em;
    em.setPtr(0x34, -1, false);
    em.destroy();
    em.setPtr(0x4F, -1, false);
    em.destroy();
    setEm(0x3C, -1, true, true, true);
    setEm(0x3D, -1, true, true, true);
    setEm(0x3F, -1, true, true, true);
    setEm(0x40, -1, true, true, true);
    setEm(0x41, -1, true, true, true);
    setEm(0x42, -1, true, true, true);
    setEm(0x43, -1, true, true, true);
    setEm(0x45, -1, true, true, true);
    setEm(0x46, -1, true, true, true);
    pWork->em_num = dead + SceCountEmAlive(0x10, 0x20);
    if (getRoomEtcWindow(0, &window, 1)) {
        window->SetBreakModel();
    }
    if (getRoomEtcWindow(0x13, &window, 1)) {
        window->SetEnableDamage(true);
    }
    if (pWork->ladder[0]) {
        pWork->ladder[0]->setOn();
    }
    if (pWork->ladder[1]) {
        pWork->ladder[1]->setOn();
    }
    if (pWork->ladder[2]) {
        pWork->ladder[2]->setOn();
    }
    Vec pos = { 2666.0f, 0.0f, -8495.0f };
    setPosAng(pPL, pos, -1.21f);
    if (!RSF_CK(pG->room_no, RSF_FIGHT_STARTED)) {
        startFight();
    }
    SndRoomStrStart(1, 3, true);
    pPL->cCoord::matUpdate();
    CamCtrl.qfps.setPlayerLocation(pPL->mat, pPL->floor_normal);
    CamCtrl.roomInit();
    SceEventEnd(0);
    SceExit();
}

/* Five more come from where the player is not. */
static void reinforceTask()
{
    RSF_ON(pG->room_no, RSF_REINFORCED);
    if (SceAtHitCheck(0x1A) == 1 || SceAtHitCheck(0x17) == 1) {
        if (!RSF_CK(pG->room_no, RSF_GATE_EM_SET_0)) {
            setEm(0x28, -1, true, true, true);
            setEm(0x29, -1, true, true, true);
            setEm(0x2A, -1, true, true, true);
            setEm(0x2B, -1, true, true, true);
            setEm(0x2C, -1, true, true, true);
        } else {
            setEm(0x2E, -1, true, true, true);
            setEm(0x2F, -1, true, true, true);
            setEm(0x30, -1, true, true, true);
            setEm(0x31, -1, true, true, true);
            setEm(0x32, -1, true, true, true);
        }
    } else {
        setEm(0x36, -1, true, true, true);
        setEm(0x37, -1, true, true, true);
        setEm(0x38, -1, true, true, true);
        setEm(0x39, -1, true, true, true);
        setEm(0x3A, -1, true, true, true);
    }
    pWork->em_num += 5;
    SceExit();
}

static void gateEnd(int group)
{
    if (group == 0) {
        CamCtrl.Comeback(0);
        pWork->group0[0]->setNoSuspend(false);
        pWork->group0[1]->setNoSuspend(false);
        pWork->group0[2]->setNoSuspend(false);
        pWork->group0[3]->setNoSuspend(false);
        pWork->group0[4]->setNoSuspend(false);
        pWork->em_num += 5;
    } else {
        CamCtrl.Comeback(0);
        pWork->group1[0]->setNoSuspend(false);
        pWork->group1[1]->setNoSuspend(false);
        pWork->group1[2]->setNoSuspend(false);
        pWork->group1[3]->setNoSuspend(false);
        pWork->group1[4]->setNoSuspend(false);
        pWork->em_num += 5;
    }
    RSF_ON(pG->room_no, RSF_GATE_EM_IN);
    SceEventEnd(0);
    SceExit();
}

/* Five come through the gate that is farther away. */
static void gateTask()
{
    RSF_ON(pG->room_no, RSF_GATE_EM_SET);
    if (pPL->pos.x > -3300.0f) {
        RSF_ON(pG->room_no, RSF_GATE_EM_SET_0);
    } else {
        RSF_ON(pG->room_no, RSF_GATE_EM_SET_1);
    }
    cPlayer* pl = pPL;
    while (pl->checkEvent() != 1) {
        SceSleep(1);
    }
    if (RSF_CK(pG->room_no, RSF_FIGHT_END)) {
        SceExit();
    }
    SceEventStart(true);
    int group;
    if (RSF_CK(pG->room_no, RSF_GATE_EM_SET_0)) {
        SndStrReq(1, 0x3E, 0x80000003, 0, 0, 0.0f);
        group = 0;
        pWork->group0[0]->setEm(0x28, -1, true, true, true);
        pWork->group0[1]->setEm(0x29, -1, true, true, true);
        pWork->group0[2]->setEm(0x2A, -1, true, true, true);
        pWork->group0[3]->setEm(0x2B, -1, true, true, true);
        pWork->group0[4]->setEm(0x2C, -1, true, true, true);
        pWork->group0[0]->setNoSuspend(true);
        pWork->group0[1]->setNoSuspend(true);
        pWork->group0[2]->setNoSuspend(true);
        pWork->group0[3]->setNoSuspend(true);
        pWork->group0[4]->setNoSuspend(true);
        CamCtrl.CutCall(5);
    } else {
        SndStrReq(1, 0x3B, 0x80000003, 0, 0, 0.0f);
        group = 1;
        pWork->group1[0]->setEm(0x2E, -1, true, true, true);
        pWork->group1[1]->setEm(0x2F, -1, true, true, true);
        pWork->group1[2]->setEm(0x30, -1, true, true, true);
        pWork->group1[3]->setEm(0x31, -1, true, true, true);
        pWork->group1[4]->setEm(0x32, -1, true, true, true);
        pWork->group1[0]->setNoSuspend(true);
        pWork->group1[1]->setNoSuspend(true);
        pWork->group1[2]->setNoSuspend(true);
        pWork->group1[3]->setNoSuspend(true);
        pWork->group1[4]->setNoSuspend(true);
        CamCtrl.CutCall(4);
    }
    SceSetEventCancel(true, (void*)gateEnd, (void*)group, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gateEnd(group);
}

static void gateMes0()
{
    SndCall(6, 0x26, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    SceExit();
}

static void gateMes1()
{
    SndCall(6, 0x29, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    SceExit();
}

/* The door opens when the player has used his key. */
static void keyTask()
{
    while (ItemMgr.check(ITEM_INSIGNIA_KEY) != 1) {
        SceSleep(1);
    }
    SndCall(6, 0x25, NULL, 0, 0, NULL);
    SceMesSet(0x14, 0, 1, 100, mesBottom());
    Flg_on(pG->door_flag, 2);
    SceAtDataReset(0x19);
    SceExit();
}

static void keyDoorTask()
{
    SceUpCut(1, 0xE, 0x28, UP_CUT_ATTR_CAMERA_STAYS);
    if (ItemMgr.num(ITEM_INSIGNIA_KEY) == 0) {
        CamCtrl.Comeback(0);
    } else {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void doorMes()
{
    SndCall(6, 0x27, NULL, 0, 0, NULL);
    SceMesSet(2, 0, 1, 100, mesBottom());
    SceExit();
}

/* Waits until somebody sees the player. */
static void findTask(int again)
{
    while (SceCkFindPL(NULL) != 1) {
        SceSleep(1);
    }
    switch (again) {
    case 0:
        if (!RSF_CK(pG->room_no, RSF_FIGHT_STARTED)) {
            startFight();
        }
        break;
    case 1:
        SceExec(SCE_TASK_ANY, (void*)musicTask, NULL, 0, SCE_PRIORITY_2, NULL);
        break;
    }
    SceExit();
}

static void musicTask()
{
    SndRoomStrStart(1, 3, true);
    while (SceCountEmAlive(0x10, 0x20)) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

/* Three more, when the player leaves the place in the middle of the fight. */
static void ambushTask()
{
    if (!RSF_CK(pG->room_no, RSF_FIGHT_STARTED)) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_FIGHT_END)) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_HOUSE_ENTERED)) {
        SceExit();
    }
    if (SceCountEmAlive(0x10, 0x20) > 6) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_AMBUSH_SET);
    SceAtSetEnable(15, false);
    setEm(0x22, -1, true, true, true);
    setEm(0x23, -1, true, true, true);
    setEm(0x24, -1, true, true, true);
    pWork->em_num += 3;
    SceExit();
}

static void startFight()
{
    RSF_ON(pG->room_no, RSF_FIGHT_STARTED);
    SCF_ON(SCENARIO_FLAG_24);
    Flg_off(pG->door_flag, 0x1E);
    Flg_off(pG->door_flag, 0x22);
    SceAtSetEnable(7, false);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)gateMes0, NULL, 1);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)gateMes1, NULL, 1);
    SndRoomStrStart(1, 3, true);
    SceExec(SCE_TASK_ANY, (void*)fightTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)rackTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void rackTask()
{
    SceSleep(1);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->id == 0x28 && em->isAlive() == true) {
            em->em_flag &= ~0x80000000;
        }
    }
    SceExit();
}

/* Looks at the village through the binoculars. */
static void binocularTask()
{
    if (!RSF_CK(pG->room_no, RSF_BINOCULAR_DONE)) {
        RSF_ON(pG->room_no, RSF_BINOCULAR_DONE);
        SceEventStart(false);
        EvtMgr.EvtReadExec("event/evd/r101s00.evd", 0, 0);
        EvtMgr.EvtPosSet(-38485.9f, 0.0f, 10296.5f, 0.82747f);
        SceEventEnd(0);
    }
    Vec pos = { -38027.0f, 141.0f, 11114.0f };
    setPosAng(pPL, pos, 1.72f);
    pPL->dmg_info.set(0, 0x80);
    Vec eye = pPL->pos;
    Vec target;
    target.x = -3573.0f;
    target.y = 2400.0f;
    target.z = 2113.0f;
    eye.y += 1750.0f;
    SPF_ON(STOP_FLAG_17);
    u32 snd = SndCall(1, 2, NULL, 0, 0, NULL);
    CamCtrl.HoldBinocular(DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38), &eye, &target);
    CamCtrl.SetBinocularRange(-0.05992f, 0.2645f, -0.2532f, 0.14943f);
    SPF_ON(STOP_FLAG_03);
    while (!(Key.trg & 0x40000000) && SceCkFindPL(NULL) != 1) {
        SceSleep(1);
    }
    SndStop(snd, 0);
    pPL->dmg_info.clear();
    CamCtrl.LowerBinocular();
    SPF_OFF(STOP_FLAG_03);
    SPF_OFF(STOP_FLAG_17);
    pPL->cCoord::matUpdate();
    CamCtrl.qfps.setPlayerLocation(pPL->mat, pPL->floor_normal);
    CamCtrl.roomInit();
    SceExit();
}

/* The villagers talk to each other, never twice the same. */
static void talkTask()
{
    u8 voice[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    Vec pos = { -5356.0f, 1000.0f, 3250.0f };
    int old = -1;

    while (!RSF_CK(pG->room_no, RSF_FIGHT_STARTED)) {
        int no;
        do {
            no = voice[(u8)(Rnd() % 10)];
        } while (old == no);
        old = no;
        SndCall(6, no, &pos, 0, 0, NULL);
        SceSleep(Rnd() * 45 / 255 + 75);
    }
    SceExit();
}

void Evt_R101S21_Func(Event* evt, u32 no)
{
}

void Evt_R101S30_Func(Event* evt, u32 no)
{
}
