/* Room 500: the village with Ada: the fight until the bell rings */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "area.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em10.h"
#include "em_door.h"
#include "em_rack.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj01.h"
#include "obj13.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st5.h"
#include "sub.h"

/* What the game remembers of this room. */
enum R500_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_BELL_RUNG = 1,
    RSF_BROKEN_IN = 2,               /* nothing sets it: the door with the cupboard in front of it */
    RSF_CANCEL_START = 3,
    RSF_GROUP_A_GONE = 5,
    RSF_GROUP_E_GONE = 6,
};

/* What holds until the player leaves. */
enum R500_ROOM_FLAG {
    RMF_RESET_ON = 8,                /* those who lost the player go and come again */
    RMF_TIME_RUNS = 9,
    RMF_OBJ_HIDDEN = 10,             /* object 30, from two of the cameras */
};

#define EM_NUM 68
#define AREA_NUM 7

/* How many enemies came in a part of the village, and how many may come. */
struct R500_AREA {
    u32 num;
    u32 max;
};

struct R500_WORK {
    cObjLadder* ladder[3];           /* 0x00 */
    cObj* runner;                    /* 0x0C: who runs through the picture in front of a group */
    cEmWrap em[EM_NUM];              /* 0x10 */
    u32 reset_count;                 /* 0x340 */
    u32 time;                        /* 0x344: since the start, up to 6 minutes */
    R500_AREA area[AREA_NUM];        /* 0x348 */
    u32 em_min;                      /* 0x380: new ones come when no more than so many are left */
    u32 wait;                        /* 0x384 */
    int bell;                        /* 0x388 */
    u32 come_num;                    /* 0x38C: how many came after the bell */
    u8 eff_kind;                     /* 0x390 */
};

/* The areas in which a group of enemies comes. */
enum {
    AT_GROUP_A = 40,
    AT_GROUP_B = 41,
    AT_GROUP_C = 42,
    AT_GROUP_D = 53,
    AT_GROUP_E = 55
};

static R500_WORK* pWork;

static void setLadder(int no);
static void startTask();
static void startSeTask();
static void doorTask();
static void atBell();
static void atLadder();
static void atBreakIn();
static void breakInEndTask();
static void atReadyA();
static void atReadyD();
static void atReadyE();
static void atGoA();
static void atGoD();
static void atGoE();
static void atReadyB();
static void atGoB();
static void atReadyC();
static void atGoC();
static void setGroup(int at_no);
static void gotoTask(int no);
static int addEm(int list_no, int no, u32* num, u32 num_max, u32 alive_max);
static void addArea0();
static void addArea1();
static void addArea2();
static void addArea3();
static void addArea4();
static void addArea5();
static void addArea6();
static void initArea();
static void initAreaBell();
static void resetEm();
static void setRunner();
static void moveRunner(u32 mot);
static void runnerTask();
static void atRunnerDelete();
static void atMes0();
static void atMes1();
static void atMes2();
static void itemTask();
static void atItemUse();
static void atExecute();
static void setEmPtrTask();
static void atMes3();
static int getVoicePos(Vec* pos);
static void voiceTask();
static void throwFire(Vec* from, Vec* to);
static void throwTask();
static void itemEmTask();
static void itemEmEventTask();
static void itemEmEventCancel();
static void itemEmEventEnd();
static void Evt_R600S03_Func(Event* evt, u32 arg);
static void Evt_R600S10_Func(Event* evt, u32 arg);
static void destroyEm(int id_start, int id_end);

/* The fire in the middle of the village. */
inline void startFireSe()
{
    Vec pos;

    pos.x = -2880.0f;
    pos.y = 1550.0f;
    pos.z = 2810.0f;
    SndCall(6, 88, &pos, 0, 0, NULL);
}

void R500Init()
{
    cEmDoor* door;
    cEmRack* rack;

    pWork = (R500_WORK*)mem_calloc(sizeof(R500_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_53);
    SceExec(SCE_TASK_ANY, (void*)setEmPtrTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(32, SCE_LEVEL_ANY, 0, (void*)atExecute, NULL, 1);
    if (getRoomEtcDoor(11, &door, 1)) {
        door->setLock(DataAdr(pG->room_data, 30), DataAdr(pG->room_data, 31), 0, 0);
    }
    if (getRoomEtcRack(13, &rack, 1)) {
        rack->setRange(0.0f, 1000.0f, 0.0f, 2000.0f);
    }
    if (getRoomEtcRack(15, &rack, 1)) {
        rack->setRange(2000.0f, 2000.0f, 0.0f, 2600.0f);
        if (!RSF_CK(pG->room_no, RSF_BROKEN_IN)) {
            rack->em_flag |= 0x80000000;
        }
    }
    if (getRoomEtcRack(17, &rack, 1)) {
        rack->pos.x = 6656.0f;
        rack->pos.y = 902.0f;
        rack->pos.z = 8925.0f;
        rack->setRange(2000.0f, 800.0f, 0.0f, 4400.0f);
    }
    if (!RSF_CK(pG->room_no, RSF_BELL_RUNG)) {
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
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        SndBgmTblSet(0x500, 1);
        SndRoomBgmStart(0, 0);
        startFireSe();
    } else {
        EvtMgr.SetFunc("evt_r600s03_func", (u32)Evt_R600S03_Func);
        EvtMgr.SetFunc("evt_r600s10_func", (u32)Evt_R600S10_Func);
        SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_BELL_RUNG)) {
        SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtDataSet_exec(31, SCE_LEVEL_ANY, 0, (void*)atBreakIn, NULL, 1);
        SceAtDataSet_exec(33, SCE_LEVEL_ANY, 0, (void*)atLadder, NULL, 1);
        SceAtDataSet_exec(44, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtDataSet_exec(45, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtDataSet_exec(46, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtDataSet_exec(47, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtDataSet_exec(48, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtDataSet_exec(49, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtDataSet_exec(68, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtDataSet_exec(69, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtDataSet_exec(70, SCE_LEVEL_ANY, 0, (void*)atBell, NULL, 1);
        SceAtSetEnable(148, false);
        SceAtSetEnable(28, false);
        SceAtDataSet_exec(138, SCE_LEVEL_ANY, 0, (void*)atMes3, NULL, 1);
    } else {
        SceAtSetEnable(138, false);
    }
    initArea();
    SceAtDataSet_exec(AT_GROUP_B, SCE_LEVEL_ANY, 0, (void*)atReadyB, NULL, 1);
    SceAtDataSet_exec(51, SCE_LEVEL_ANY, 0, (void*)atGoB, NULL, 1);
    SceAtSetEnable(51, false);
    SceAtDataSet_exec(AT_GROUP_C, SCE_LEVEL_ANY, 0, (void*)atReadyC, NULL, 1);
    SceAtDataSet_exec(50, SCE_LEVEL_ANY, 0, (void*)atGoC, NULL, 1);
    SceAtSetEnable(50, false);
    SceAtDataSet_exec(AT_GROUP_D, SCE_LEVEL_ANY, 0, (void*)atReadyD, NULL, 1);
    SceAtDataSet_exec(54, SCE_LEVEL_ANY, 0, (void*)atGoD, NULL, 1);
    SceAtSetEnable(54, false);
    setLadder(5);
    setLadder(6);
    setLadder(7);
    EvtMgr.SetEmWindowFcv(DataAdr(pG->room_data, 48), DataAdr(pG->room_data, 49), DataAdr(pG->room_data, 50));
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)atMes0, NULL, 1);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)atMes1, NULL, 1);
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)atMes2, NULL, 1);
    if (!Flg_ck(pG->door_flag, 129)) {
        SceAtDataSet_exec(25, SCE_LEVEL_ANY, 0, (void*)atItemUse, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExec(SCE_TASK_ANY, (void*)throwTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->em_min = 0;
    pWork->wait = 150;
    WireSetMot((WireIdEnum)1, DataAdr(pG->room_data, 62), DataAdr(pG->room_data, 61), 0, 0, 0, 0, 0, 0);
}

void R500Main()
{
    int cam_no = CamCtrl.CurrentCameraNo();

    if (cam_no == 24 || cam_no == 26) {
        if (!RMF_CK(RMF_OBJ_HIDDEN)) {
            RMF_ON(RMF_OBJ_HIDDEN);
            SmdSetTrans(30, 0);
        }
    } else if (RMF_CK(RMF_OBJ_HIDDEN)) {
        RMF_OFF(RMF_OBJ_HIDDEN);
        SmdSetTrans(30, 1);
    }
    if (RMF_CK(RMF_TIME_RUNS)) {
        if (pWork->time < 10800) {
            pWork->time++;
        }
    }
    if (RMF_CK(RMF_RESET_ON)) {
        pWork->reset_count++;
        if (pWork->reset_count > 300) {
            pWork->reset_count = 1;
            resetEm();
        }
        if (SceCountEmAlive(0x10, 0x20) <= pWork->em_min) {
            if (pWork->em_min == 0) {
                if (pWork->wait != 0) {
                    pWork->wait--;
                    return;
                }
                pWork->wait = 150;
            }
            if (Flg_ck(pG->loop_flag, 6)) {
                addArea0();
            } else if (Flg_ck(pG->loop_flag, 7)) {
                addArea1();
            } else if (Flg_ck(pG->loop_flag, 8)) {
                addArea2();
            } else if (Flg_ck(pG->loop_flag, 9)) {
                addArea3();
            } else if (Flg_ck(pG->loop_flag, 10)) {
                addArea4();
            } else if (Flg_ck(pG->loop_flag, 11)) {
                addArea5();
            } else if (Flg_ck(pG->loop_flag, 12)) {
                addArea6();
            }
        }
    }
}

/* Ada climbs in her own way. */
static void setLadder(int no)
{
    u32 mot[20];
    cObjLadder* ladder;
    u32 etc;

    if (getRoomEtcLadder(no, &ladder, 1) && pG->pl_type == 2 && EtcGetDasAddr(6, &etc)) {
        mot[0] = DataAdr(pG->room_data, 41);
        mot[1] = DataAdr(pG->room_data, 42);
        mot[2] = DataAdr(pG->room_data, 43);
        mot[3] = DataAdr(pG->room_data, 44);
        mot[4] = DataAdr(pG->room_data, 45);
        mot[5] = DataAdr(pG->room_data, 46);
        mot[6] = GetEtcAddr(etc, "et06000.fcv");
        mot[7] = GetEtcAddr(etc, "et06001.fcv");
        mot[8] = GetEtcAddr(etc, "et06002.fcv");
        mot[9] = DataAdr(pG->room_data, 47);
        mot[10] = GetEtcAddr(etc, "et06003.fcv");
        mot[11] = GetEtcAddr(etc, "et060000.seq");
        mot[12] = GetEtcAddr(etc, "et060010.seq");
        mot[13] = GetEtcAddr(etc, "et060020.seq");
        mot[14] = GetEtcAddr(etc, "et060030.seq");
        mot[15] = GetEtcAddr(etc, "et060031.seq");
        mot[16] = GetEtcAddr(etc, "pl01106.fcv");
        mot[17] = GetEtcAddr(etc, "pl01107.fcv");
        mot[18] = GetEtcAddr(etc, "pl01108.fcv");
        mot[19] = GetEtcAddr(etc, "pl01118.fcv");
        ladder->setMotion(mot);
    }
}

static Vec start_pos0 = { -1673.0f, 0.0f, -11091.0f };
static Vec start_pos1 = { -3709.0f, 0.0f, -7346.0f };

static void startTask()
{
    SceEventStart(false);
    SceSleep(1);
    if (pG->clear_cnt != 0) {
        FadeOut(1, 0);
        SubScreenOpen(SS_OPEN_SHOP, SS_ATTR_NONE);
        SceSleep(1);
    }
    SceEventEnd(0);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r500s10.evd", 0, 0);
    if (!RSF_CK(pG->room_no, RSF_CANCEL_START)) {
        EvtMgr.EvtReadExec("event/evd/r500s03.evd", 0, 0);
    }
    SceEventEnd(0);
    FadeOut(1, 0);
    SceAtExecute(172);
    ((cEm10*)GetEmPtrFromList(20))->setGoto(&start_pos0, 12);
    ((cEm10*)GetEmPtrFromList(21))->setGoto(&start_pos1, 12);
    ((cEm10*)GetEmPtrFromList(22))->setFindPL();
    ((cEm10*)GetEmPtrFromList(23))->setFindPL();
    SceExec(SCE_TASK_ANY, (void*)startSeTask, NULL, 0, SCE_PRIORITY_2, NULL);
    RSF_ON(pG->room_no, RSF_START_DONE);
    RMF_ON(RMF_RESET_ON);
    SceSleep(1);
    FadeOut(1, 0);
    SubScreenOpen(SS_OPEN_MAP, SS_ATTR_EVENT);
    SceSleep(1);
    SndBgmTblSet(0x500, 1);
    SndRoomBgmStart(0, 0);
    while (!STA_CK(STATUS_FLAG_06)) {
        SceSleep(1);
    }
    startFireSe();
    SndRoomStrStart(1, 0, true);
    RMF_ON(RMF_TIME_RUNS);
    SceExit();
}

static void startSeTask()
{
    setRunner();
    moveRunner(DataAdr(pG->room_data, 64));
    SceSleep(80);
    SceExec(SCE_TASK_ANY, (void*)voiceTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The two doors stay open until the bell. */
static void doorTask()
{
    cEmDoor* door0;
    cEmDoor* door1;

    if (!getRoomEtcDoor(2, &door0, 1)) {
        SceExit();
    }
    if (!getRoomEtcDoor(3, &door1, 1)) {
        SceExit();
    }
    while (!RSF_CK(pG->room_no, RSF_BELL_RUNG) && !RSF_CK(pG->room_no, RSF_BROKEN_IN)) {
        door0->setOpenLock(0);
        door1->setOpenLock(0);
        SceSleep(1);
    }
    SceSleep(1);
    door0->setCloseLock();
    door1->setCloseLock();
    SceSleep(30);
    door0->setNormal();
    door1->setNormal();
    SceExit();
}

/* The bell rings: the film, then many more enemies than before. */
static void atBell()
{
    cEmRack* rack;
    cEmWindow* window;

    if (RSF_CK(pG->room_no, RSF_BELL_RUNG)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_BELL_RUNG);
    SceAtSetEnable(44, false);
    SceAtSetEnable(45, false);
    SceAtSetEnable(46, false);
    SceAtSetEnable(47, false);
    SceAtSetEnable(48, false);
    SceAtSetEnable(49, false);
    SceAtSetEnable(68, false);
    SceAtSetEnable(69, false);
    SceAtSetEnable(70, false);
    SceAtSetEnable(138, false);
    pWork->em_min = 1;
    RMF_OFF(RMF_RESET_ON);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    if (getRoomEtcRack(15, &rack, 1)) {
        rack->setNoSuspend(false);
        rack->pos.x = 7201.0f;
        rack->pos.z = -7280.0f;
        setPosAng(rack, rack->pos, rack->ang);
        rack->em_flag &= ~0x80000000;
    }
    destroyEm(0x10, 0x20);
    SceSleep(2);
    pG->route = (ROUTE_DATA*)DataAdr(pG->room_data, 63);
    SYS_OFF(SYSTEM_FLAG_15);
    Sofdec.Initialize("movie/r500_ev.sfd", 0);
    SceSleep(1);
    pWork->em[48].setEm(61, -1, true, true, true);
    pWork->em[49].setEm(63, -1, true, true, true);
    pWork->em[50].setEm(64, -1, true, true, true);
    pWork->em[51].setEm(65, -1, true, true, true);
    pWork->em[52].setEm(66, -1, true, true, true);
    pWork->em[53].setEm(67, -1, true, true, true);
    pWork->em[54].setEm(69, -1, true, true, true);
    pWork->em[55].setEm(70, -1, true, true, true);
    if (getRoomEtcWindow(0, &window, 1)) {
        window->SetBreakModel();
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
    pWork->bell = 1;
    pPL->cCoord::matUpdate();
    CamCtrl.qfps.setPlayerLocation(pPL->mat, pPL->floor_normal);
    CamCtrl.roomInit();
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)breakInEndTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(AT_GROUP_A, SCE_LEVEL_ANY, 0, (void*)atReadyA, NULL, 1);
    SceAtDataSet_exec(52, SCE_LEVEL_ANY, 0, (void*)atGoA, NULL, 1);
    SceAtDataSet_exec(58, SCE_LEVEL_ANY, 0, (void*)atRunnerDelete, NULL, 1);
    SceAtDataSet_exec(67, SCE_LEVEL_ANY, 0, (void*)atRunnerDelete, NULL, 1);
    SceAtSetEnable(52, false);
    SceAtSetEnable(58, false);
    SceAtSetEnable(67, false);
    SceAtDataSet_exec(AT_GROUP_E, SCE_LEVEL_ANY, 0, (void*)atReadyE, NULL, 1);
    SceAtDataSet_exec(56, SCE_LEVEL_ANY, 0, (void*)atGoE, NULL, 1);
    SceAtDataSet_exec(57, SCE_LEVEL_ANY, 0, (void*)atGoE, NULL, 1);
    SceAtSetEnable(56, false);
    SceAtSetEnable(57, false);
    SceAtSetEnable(AT_GROUP_B, true);
    SceAtSetEnable(AT_GROUP_C, true);
    SceAtSetEnable(AT_GROUP_D, true);
    initAreaBell();
    SceExec(SCE_TASK_ANY, (void*)itemEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    RMF_ON(RMF_RESET_ON);
    SceExit();
}

static void atLadder()
{
    SceAtSetEnable(31, false);
    if (pWork->ladder[2]) {
        pWork->ladder[2]->setDowned();
    }
    SceExit();
}

/* The enemies come in through the door that the cupboard blocks. */
static void atBreakIn()
{
    cEmDoor* door;
    cEmRack* rack;

    SceAtSetEnable(33, false);
    if (!getRoomEtcDoor(2, &door, 1)) {
        SceExit();
    }
    door->setOpenLock(0);
    if (!getRoomEtcRack(15, &rack, 1)) {
        SceExit();
    }
    rack->setBreak(&rack->pos);
    SceExit();
}

static void breakInEndTask()
{
    SceSleep(900);
    SceAtSetEnable(31, false);
    SceAtSetEnable(33, false);
    SceExit();
}

static void atReadyA()
{
    setRunner();
    SceAtSetEnable(52, true);
    SceAtSetEnable(58, true);
    SceAtSetEnable(67, true);
    SceAtSetEnable(56, false);
    SceAtSetEnable(57, false);
    if (!RSF_CK(pG->room_no, RSF_GROUP_E_GONE)) {
        SceAtSetEnable(AT_GROUP_E, true);
    }
    SceExit();
}

static void atReadyD()
{
    setRunner();
    SceAtSetEnable(54, true);
    SceExit();
}

static void atReadyE()
{
    setRunner();
    SceAtSetEnable(52, false);
    SceAtSetEnable(58, false);
    SceAtSetEnable(67, false);
    SceAtSetEnable(56, true);
    SceAtSetEnable(57, true);
    if (!RSF_CK(pG->room_no, RSF_GROUP_A_GONE)) {
        SceAtSetEnable(AT_GROUP_A, true);
    }
    SceExit();
}

static void atGoA()
{
    moveRunner(DataAdr(pG->room_data, 58));
    EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    setGroup(AT_GROUP_A);
    SceAtSetEnable(52, false);
    SceAtSetEnable(58, false);
    SceAtSetEnable(67, false);
    RSF_ON(pG->room_no, RSF_GROUP_A_GONE);
    SceExit();
}

static void atGoD()
{
    moveRunner(DataAdr(pG->room_data, 60));
    EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    setGroup(AT_GROUP_D);
    SceExit();
}

static void atGoE()
{
    moveRunner(DataAdr(pG->room_data, 59));
    EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    setGroup(AT_GROUP_E);
    SceAtSetEnable(56, false);
    SceAtSetEnable(57, false);
    RSF_ON(pG->room_no, RSF_GROUP_E_GONE);
    SceExit();
}

static void atReadyB()
{
    setRunner();
    SceAtSetEnable(51, true);
    SceExit();
}

static void atGoB()
{
    moveRunner(DataAdr(pG->room_data, 56));
    EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    setGroup(AT_GROUP_B);
    SceExit();
}

static void atReadyC()
{
    setRunner();
    SceAtSetEnable(50, true);
    SceExit();
}

static void atGoC()
{
    moveRunner(DataAdr(pG->room_data, 57));
    EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    setGroup(AT_GROUP_C);
    SceExit();
}

static void setGroup(int at_no)
{
    Vec pos;

    switch (at_no) {
    case AT_GROUP_C:
        if (!addEm(19, 5, NULL, 0, 9)) {
            break;
        }
        pos.x = 670.0f;
        pos.y = 0.0f;
        pos.z = 3868.0f;
        pWork->em[5].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)5, 0, SCE_PRIORITY_2, NULL);
        if (!addEm(17, 3, NULL, 0, 9)) {
            break;
        }
        pos.x = 6670.0f;
        pos.y = 0.0f;
        pos.z = 2025.0f;
        pWork->em[3].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)3, 0, SCE_PRIORITY_2, NULL);
        if (!addEm(18, 4, NULL, 0, 7)) {
            break;
        }
        pos.x = 5057.0f;
        pos.y = 0.0f;
        pos.z = 738.0f;
        pWork->em[4].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)4, 0, SCE_PRIORITY_2, NULL);
        break;
    case AT_GROUP_B:
        if (!addEm(103, 65, NULL, 0, 9)) {
            break;
        }
        pos.x = -1528.0f;
        pos.y = 0.0f;
        pos.z = -12730.0f;
        pWork->em[65].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)65, 0, SCE_PRIORITY_2, NULL);
        if (!addEm(106, 66, NULL, 0, 9)) {
            break;
        }
        pos.x = -4971.0f;
        pos.y = 0.0f;
        pos.z = 4177.0f;
        pWork->em[66].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)66, 0, SCE_PRIORITY_2, NULL);
        if (!addEm(116, 67, NULL, 0, 7)) {
            break;
        }
        pos.x = -4971.0f;
        pos.y = 0.0f;
        pos.z = 4177.0f;
        pWork->em[67].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)67, 0, SCE_PRIORITY_2, NULL);
        break;
    case AT_GROUP_E:
        if (!addEm(98, 63, NULL, 0, 9)) {
            break;
        }
        pos.x = -6021.0f;
        pos.y = 0.0f;
        pos.z = 7963.0f;
        pWork->em[63].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)63, 0, SCE_PRIORITY_2, NULL);
        if (!addEm(99, 64, NULL, 0, 7)) {
            break;
        }
        pos.x = -6021.0f;
        pos.y = 0.0f;
        pos.z = 7963.0f;
        pWork->em[64].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)64, 0, SCE_PRIORITY_2, NULL);
        break;
    case AT_GROUP_D:
        if (!addEm(16, 2, NULL, 0, 9)) {
            break;
        }
        pos.x = -12743.0f;
        pos.y = 0.0f;
        pos.z = -5781.0f;
        pWork->em[2].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)2, 0, SCE_PRIORITY_2, NULL);
        if (!addEm(14, 0, NULL, 0, 9)) {
            break;
        }
        pos.x = -11696.0f;
        pos.y = 0.0f;
        pos.z = 2453.0f;
        pWork->em[0].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)0, 0, SCE_PRIORITY_2, NULL);
        if (!addEm(15, 1, NULL, 0, 7)) {
            break;
        }
        pos.x = -11696.0f;
        pos.y = 0.0f;
        pos.z = 2453.0f;
        pWork->em[1].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
        break;
    case AT_GROUP_A:
        if (!addEm(81, 59, NULL, 0, 9)) {
            break;
        }
        pos.x = -1274.0f;
        pos.y = 0.0f;
        pos.z = -2943.0f;
        pWork->em[59].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)59, 0, SCE_PRIORITY_2, NULL);
        if (!addEm(82, 60, NULL, 0, 7)) {
            break;
        }
        pos.x = -1274.0f;
        pos.y = 0.0f;
        pos.z = -2943.0f;
        pWork->em[60].setGoto(&pos, 13);
        SceExec(SCE_TASK_ANY, (void*)gotoTask, (void*)60, 0, SCE_PRIORITY_2, NULL);
        break;
    }
}

/* Lets an enemy go for the player as soon as it is at its goal. */
static void gotoTask(int no)
{
    if (!pWork->em[no].isAlive()) {
        SceExit();
    }
    cEm10* em = (cEm10*)pWork->em[no].getPtr();
    if (!em) {
        SceExit();
    }
    for (;;) {
        if (!pWork->em[no].isAlive()) {
            SceExit();
        }
        if (!em->ckGoto()) {
            break;
        }
        SceSleep(1);
    }
    pWork->em[no].setFindPL();
    pWork->em[no].setGoto(&pPL->pos, 11);
    SceExit();
}

/* Makes one more enemy, if there are not too many. */
static int addEm(int list_no, int no, u32* num, u32 num_max, u32 alive_max)
{
    cEm* em;

    if (num) {
        if (*num >= num_max) {
            return 0;
        }
        if (pG->em_list[list_no].flag & 2) {
            return 0;
        }
    }
    if (SceCountEmAlive(0x10, 0x20) >= alive_max) {
        return 0;
    }
    em = EmSetEvent(&pG->em_list[list_no]);
    if (!em) {
        return 0;
    }
    em->list_no = list_no;
    pWork->em[no].setPtr(em, true);
    if (num) {
        if (RSF_CK(pG->room_no, RSF_BELL_RUNG)) {
            pWork->come_num++;
        }
        (*num)++;
    }
    return 1;
}

static void addArea0()
{
    addEm(25, 13, &pWork->area[0].num, pWork->area[0].max, 7);
    addEm(26, 14, &pWork->area[0].num, pWork->area[0].max, 7);
    addEm(27, 15, &pWork->area[0].num, pWork->area[0].max, 7);
    addEm(30, 16, &pWork->area[0].num, pWork->area[0].max, 7);
    addEm(31, 17, &pWork->area[0].num, pWork->area[0].max, 7);
    addEm(32, 18, &pWork->area[0].num, pWork->area[0].max, 7);
    addEm(33, 19, &pWork->area[0].num, pWork->area[0].max, 7);
}

static void addArea1()
{
    addEm(34, 20, &pWork->area[1].num, pWork->area[1].max, 7);
    addEm(35, 21, &pWork->area[1].num, pWork->area[1].max, 7);
    addEm(36, 22, &pWork->area[1].num, pWork->area[1].max, 7);
    addEm(37, 23, &pWork->area[1].num, pWork->area[1].max, 7);
}

static void addArea2()
{
    addEm(38, 24, &pWork->area[2].num, pWork->area[2].max, 7);
    addEm(39, 25, &pWork->area[2].num, pWork->area[2].max, 7);
    addEm(40, 26, &pWork->area[2].num, pWork->area[2].max, 7);
    addEm(41, 27, &pWork->area[2].num, pWork->area[2].max, 7);
    addEm(42, 28, &pWork->area[2].num, pWork->area[2].max, 7);
}

static void addArea3()
{
    addEm(43, 29, &pWork->area[3].num, pWork->area[3].max, 7);
    addEm(44, 30, &pWork->area[3].num, pWork->area[3].max, 7);
    addEm(46, 31, &pWork->area[3].num, pWork->area[3].max, 7);
    addEm(47, 32, &pWork->area[3].num, pWork->area[3].max, 7);
    addEm(48, 33, &pWork->area[3].num, pWork->area[3].max, 7);
    addEm(49, 34, &pWork->area[3].num, pWork->area[3].max, 7);
    addEm(50, 35, &pWork->area[3].num, pWork->area[3].max, 7);
}

static void addArea4()
{
    addEm(54, 36, &pWork->area[4].num, pWork->area[4].max, 7);
    addEm(55, 37, &pWork->area[4].num, pWork->area[4].max, 7);
    addEm(56, 38, &pWork->area[4].num, pWork->area[4].max, 7);
    addEm(57, 39, &pWork->area[4].num, pWork->area[4].max, 7);
}

static void addArea5()
{
    addEm(58, 40, &pWork->area[5].num, pWork->area[5].max, 7);
    addEm(59, 41, &pWork->area[5].num, pWork->area[5].max, 7);
    addEm(60, 42, &pWork->area[5].num, pWork->area[5].max, 7);
    addEm(62, 43, &pWork->area[5].num, pWork->area[5].max, 7);
}

static void addArea6()
{
    addEm(71, 44, &pWork->area[6].num, pWork->area[6].max, 7);
    addEm(72, 45, &pWork->area[6].num, pWork->area[6].max, 7);
    addEm(73, 46, &pWork->area[6].num, pWork->area[6].max, 7);
    addEm(74, 47, &pWork->area[6].num, pWork->area[6].max, 7);
}

static void initArea()
{
    pWork->area[0].max = 5;
    pWork->area[1].max = 2;
    pWork->area[2].max = 3;
    pWork->area[3].max = 4;
    pWork->area[4].max = 2;
    pWork->area[5].max = 3;
    pWork->area[6].max = 2;
    pWork->area[0].num = 0;
    pWork->area[1].num = 0;
    pWork->area[2].num = 0;
    pWork->area[3].num = 0;
    pWork->area[4].num = 0;
    pWork->area[5].num = 0;
}

static void initAreaBell()
{
    pWork->area[0].max = 10;
    pWork->area[1].max = 4;
    pWork->area[2].max = 6;
    pWork->area[3].max = 8;
    pWork->area[4].max = 3;
    pWork->area[5].max = 4;
    pWork->area[6].max = 3;
    pWork->area[0].num = 0;
    pWork->area[1].num = 0;
    pWork->area[2].num = 0;
    pWork->area[3].num = 0;
    pWork->area[4].num = 0;
    pWork->area[5].num = 0;
}

/* Takes away who lost the player, so that he can come again. */
static void resetEm()
{
    for (int i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true) {
            if (pWork->em[i].ckResetEnable()) {
                pG->em_list[pWork->em[i].getPtr()->list_no].flag &= ~2;
                pWork->em[i].destroy();
            }
        }
    }
}

static void setRunner()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    cModelInfo* info;

    if (pWork->runner) {
        ObjMgr.destroy(pWork->runner);
        pWork->runner = NULL;
    }
    pWork->runner = SetObjSmd(DataAdr(pG->room_data, 51), DataAdr(pG->room_data, 52), pos, ang, 0x10, true);
    info = ModInfoMgr.create(DataAdr(pG->room_data, 53), DataAdr(pG->room_data, 52));
    if (info) {
        pWork->runner->addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(pG->room_data, 54), DataAdr(pG->room_data, 52));
    if (info) {
        pWork->runner->addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(pG->room_data, 55), DataAdr(pG->room_data, 52));
    if (info) {
        pWork->runner->addModel(info);
    }
    pWork->runner->be_flag |= BE_NO_CLIP;
    pWork->runner->light_info.flag = 4;
    pWork->runner->be_flag |= BE_FOOT_SHADOW;
    pWork->runner->be_flag &= ~BE_TRANS;
}

static void moveRunner(u32 mot)
{
    if (!pWork->runner) {
        SceExit();
    }
    pWork->runner->be_flag |= BE_TRANS;
    pWork->runner->motionSet(mot, 0, 0, 1, 0);
    SceExec(SCE_TASK_ANY, (void*)runnerTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

static void runnerTask()
{
    for (;;) {
        if (!pWork->runner) {
            SceExit();
        }
        if (MotionGetState(pWork->runner)) {
            break;
        }
        SceSleep(1);
    }
    ObjMgr.destroy(pWork->runner);
    pWork->runner = NULL;
    SceExit();
}

static void atRunnerDelete()
{
    if (!pWork->runner) {
        SceExit();
    }
    SceAtSetEnable(52, false);
    SceAtSetEnable(58, false);
    SceAtSetEnable(67, false);
    SceAtSetEnable(AT_GROUP_A, true);
    ObjMgr.destroy(pWork->runner);
    pWork->runner = NULL;
    SceExit();
}

static void atMes0()
{
    SndCall(6, 38, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    SceExit();
}

static void atMes1()
{
    SndCall(6, 41, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    SceExit();
}

static void atMes2()
{
    SndCall(6, 39, NULL, 0, 0, NULL);
    SceMesSet(2, 0, 1, 100, mesBottom());
    SceExit();
}

/* The door that opens with item 0x3B. */
static void itemTask()
{
    while (ItemMgr.check(ITEM_INSIGNIA_KEY) != 1) {
        SceSleep(1);
    }
    SndCall(6, 37, NULL, 0, 0, NULL);
    SceMesSet(20, 0, 1, 100, mesBottom());
    Flg_on(pG->door_flag, 129);
    SceAtDataReset(25);
    SceExit();
}

static void atItemUse()
{
    SceUpCut(1, 14, 40, UP_CUT_ATTR_CAMERA_STAYS);
    if (ItemMgr.num(ITEM_INSIGNIA_KEY) == 0) {
        CamCtrl.Comeback(0);
    } else {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void atExecute()
{
    SceAtExecute(32);
    SceExit();
}

static void setEmPtrTask()
{
    SceSleep(1);
    pWork->em[6].setPtr(20, -1, true);
    pWork->em[7].setPtr(21, -1, true);
    pWork->em[8].setPtr(22, -1, true);
    pWork->em[9].setPtr(23, -1, true);
    pWork->em[10].setPtr(24, -1, true);
    pWork->em[12].setPtr(29, -1, true);
    pWork->em[56].setPtr(75, -1, true);
    SceExit();
}

static void atMes3()
{
    SceMesSet(4, 0, 1, 100, mesBottom());
    SceExit();
}

/* Where the voices come from, for each part of the village. */
static Vec voice_pos[AREA_NUM] = {
    { -6400.0f, 0.0f, -20274.0f },
    { -8165.0f, 0.0f, 16478.0f },
    { 16611.0f, 0.0f, -1563.0f },
    { 28778.0f, 2151.0f, -22141.0f },
    { -15897.0f, 0.0f, -8607.0f },
    { 956.0f, 0.0f, 2907.0f },
    { -40052.0f, 114.0f, 12523.0f }
};

static int getVoicePos(Vec* pos)
{
    if (Flg_ck(pG->loop_flag, 6)) {
        *pos = voice_pos[0];
        return 1;
    }
    if (Flg_ck(pG->loop_flag, 7)) {
        *pos = voice_pos[1];
        return 1;
    }
    if (Flg_ck(pG->loop_flag, 8)) {
        *pos = voice_pos[2];
        return 1;
    }
    if (Flg_ck(pG->loop_flag, 9)) {
        *pos = voice_pos[3];
        return 1;
    }
    if (Flg_ck(pG->loop_flag, 10)) {
        *pos = voice_pos[4];
        return 1;
    }
    if (Flg_ck(pG->loop_flag, 11)) {
        *pos = voice_pos[5];
        return 1;
    }
    if (Flg_ck(pG->loop_flag, 12)) {
        *pos = voice_pos[6];
        return 1;
    }
    return 0;
}

static void voiceTask()
{
    Vec pos;
    int called = 0;
    u32 wait;
    u32 rnd;

    wait = (u8)(Rnd() % 100);
    SceSleep(wait + 10);
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_BELL_RUNG)) {
            rnd = (u8)(Rnd() % 3);
            wait = (u8)(Rnd() % 10) + 5;
            if (rnd == 1 && getVoicePos(&pos) == 1) {
                called = 1;
                SndCall(6, 8, &pos, 0, 0, NULL);
                SceSleep(wait);
            }
        }
        for (rnd = Rnd() & 3; rnd != 0; rnd--) {
            if (!pWork->runner && getVoicePos(&pos) == 1) {
                SndCall(6, 10, &pos, 0, 0, NULL);
            }
            SceSleep((u8)(Rnd() % 10) + 5);
        }
        if (RSF_CK(pG->room_no, RSF_BELL_RUNG)) {
            rnd = (u8)(Rnd() % 3);
            u32 time = (u8)(Rnd() % 10) + 5;
            if (rnd == 1 && !called && getVoicePos(&pos) == 1) {
                SndCall(6, 8, &pos, 0, 0, NULL);
                SceSleep(time);
            }
            called = 0;
        }
        wait = (u8)(Rnd() % 80);
        SceSleep(wait + 10);
    }
}

/* A burning thing flies in an arc to a place in area 21. */
static void throwFire(Vec* from, Vec* to)
{
    Vec speed;
    cObj* obj;

    AreaGetInsidePos(*to, SceAtPtr(21)->area);
    CalcParabolaVector(speed, *from, *to, 2000.0f);
    Vec ang = { 0.0f, 0.0f, 0.0f };
    obj = SetObj01(DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38), from, &ang, &speed, 20.0f, 50.0f, 210, 5);
    Obj01SetEst(obj, 1, 18, 2, 1, 17, 0, 20, 0, 0);
    EstSet(obj, -1, NULL, NULL, 1, 16, 0, 0, obj, NULL);
}

/* Who stays in area 24 for longer than 20 seconds gets something thrown at him. */
static void throwTask()
{
    int count = 0;

    for (;;) {
        if (SceCountEmAlive(0x10, 0x20)) {
            if (SceAtHitCheck(24)) {
                count++;
                if (count >= 600 && count % 150 == 0) {
                    Vec from = { 15307.0f, 2800.0f, -1931.0f };
                    Vec to = { 17394.0f, 10800.0f, -4968.0f };

                    throwFire(&from, &to);
                }
            } else {
                count = 0;
            }
        }
        SceSleep(1);
    }
}

/* The enemy with the item comes 30 or 60 seconds after the bell, or as the sixth. */
static void itemEmTask()
{
    u32 wait = pWork->time < 3630 ? 1800 : 900;

    while (wait != 0) {
        wait--;
        if (pWork->come_num >= 6) {
            break;
        }
        SceSleep(1);
    }
    SceExec(SCE_TASK_ANY, (void*)itemEmEventTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void itemEmEventTask()
{
    cEm* em;
    cModel* item;

    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    SceAtSetEnable(148, true);
    em = setEm(78, -1, true, true, true);
    if (em) {
        em->setNoSuspend(true);
        em->motion.state &= ~0x2000000;
    }
    item = SceAtItemModelPtr(148);
    if (item) {
        item->setNoSuspend(true);
        pWork->eff_kind = EspPullCoreKind();
        EstSet(item, -1, NULL, NULL, 0, 45, 0xC01, pWork->eff_kind, NULL, NULL);
    }
    SceEventStart(true);
    SceSetEventCancel(true, (void*)itemEmEventCancel, NULL, -1, true);
    CamCtrl.CutCall(27);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    itemEmEventEnd();
}

static void itemEmEventCancel()
{
    itemEmEventEnd();
}

static void itemEmEventEnd()
{
    cEm* em;
    cModel* item;

    em = GetEmPtrFromList(78);
    if (em) {
        em->setNoSuspend(false);
    }
    item = SceAtItemModelPtr(148);
    if (item) {
        item->setNoSuspend(false);
        EffectEspDelete(0, pWork->eff_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->eff_kind, NULL);
        EffectEfmDelete(0, pWork->eff_kind, NULL);
    }
    SceAtSetEnable(28, true);
    SceEventEnd(0);
    CamCtrl.Comeback(0);
    SceExit();
}

static void Evt_R600S03_Func(Event* evt, u32 arg)
{
    if (evt->func_no == EVT_FUNC_END) {
        FadeOut(1, 0);
    }
}

static void Evt_R600S10_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
    case EVT_FUNC_MOVE:
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RSF_ON(pG->room_no, RSF_CANCEL_START);
        break;
    }
}

static void destroyEm(int id_start, int id_end)
{
    for (int i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true) {
            pG->em_list[pWork->em[i].getPtr()->list_no].flag &= ~2;
            pWork->em[i].destroy();
        }
    }
}
