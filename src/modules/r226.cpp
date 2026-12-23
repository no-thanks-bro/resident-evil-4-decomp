/* Room 226: the giant statue (obj_robo) that runs after the player through the passage and over the bridge */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "cockpit.h"
#include "eff_sys.h"
#include "em.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "motion.h"
#include "obj_robo.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "quake.h"
#include "read.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sub.h"

#define EM_MAX 22
#define EM_LIST_MAX 11
#define WALL_TIME 60
#define KEY_PUSH 0x10000000000
#define KEY_BUTTON_A 0x400000
#define KEY_BUTTON_B 0x800000
#define STR_NONE 0xFFFFFFFF

/* What the game remembers of this room. */
enum R226_SAVE_FLAG {
    RSF_ROBO_STARTED = 2,
    RSF_PASSAGE_DONE = 3,
    RSF_BRIDGE_STARTED = 5,
    RSF_WALL_OPEN_0 = 7,
    RSF_WALL_OPEN_1 = 8,
    RSF_ROBO_SEEN = 10,
    RSF_EM_AE_SET = 11,
    RSF_BRIDGE_DONE = 13,
    RSF_DOOR_OPEN = 14,
    RSF_EM_C3_SET = 15,
    RSF_EM_AA_SET = 16,
    RSF_SAVED = 17,
    RSF_EM_B3_SET = 18,
    RSF_EM_B5_SET = 19,
    RSF_LAST_EM_SET = 20
};

/* What holds until the player leaves. */
enum R226_ROOM_FLAG {
    RMF_BUTTON_TIME = 2,
    RMF_BUTTON_PRESSED = 3,
    RMF_LAST_PILLAR = 4,
    RMF_PILLAR_8_FALLS = 5,
    RMF_PILLAR_10_FALLS = 7,
    RMF_PILLAR_13_FALLS = 10,
    RMF_PILLAR_14_FALLS = 11,
    RMF_JUMP_TIME = 30,              /* the player is at the end of the bridge */
    RMF_JUMP_MISSED = 31,
    RMF_PL_FALLEN = 33,
    RMF_DIE_STARTED = 34,
    RMF_BGM_ON = 35,
    RMF_AT_DOOR = 36,
    RMF_ON_PIECE = 65                /* the player stands on it, one for each of the six pieces of the bridge */
};

struct R226_WORK {
    int field_0x00;                  /* 0x00 */
    cObjRobo* robo;                  /* 0x04: the giant statue */
    cSat* sat[4];                    /* 0x08 */
    cSat* eat[4];                    /* 0x18: [1] and [2] of the two walls, [3] of the door at the end */
    u8 field_0x28[4];                /* 0x28 */
    cEmWrap em[EM_MAX];              /* 0x2C */
    int run_power;                   /* 0x134: how fast the player runs from the statue: for ButtonCount() */
    int run_level_old;               /* 0x138 */
    int run_level;                   /* 0x13C */
    int run_wait;                    /* 0x140 */
    int door_time;                   /* 0x144: how long the player has been at the locked door */
    Vec cam_pos;                     /* 0x150: of the camera on the bridge, from the player */
    Vec cam_target;                  /* 0x160 */
    float fall_speed;                /* 0x170 */
    u32 str;                         /* 0x174 */
    int hang_count;                  /* 0x178: how often he has pressed the button while he hangs */
    int hang_time;                   /* 0x17C */
};

static R226_WORK* pWork;
static CAMERA run_cam;

/* The big lift: down to room 225, and up from it */
static ElevatorParam elevator_arrive = {
    0, 0, { 0 }, { 0.0f, 0.0f, 0.0f }, { -3300.0f, 5000.0f, 22200.0f }, { 0.0f, 3.14f, 0.0f }, -1, 0xE, { 0 }, 0xF, { 0 },
    { 80130.0f, 1500.0f, -22530.0f }, { 0.0f, -1.6f, 0.0f }, 0x225
};
static ElevatorParam elevator_leave = {
    1, 0, { 0 }, { 0.0f, 0.0f, 0.0f }, { -3300.0f, 5000.0f, 22200.0f }, { 0.0f, 3.14f, 0.0f }, 14, 0xD, { 0 }, 0xF, { 0 },
    { 80130.0f, 1500.0f, -22530.0f }, { 0.0f, -1.6f, 0.0f }, 0x225
};

/* The enemies at the statue: their lines in the list of the stage, and their places in the table of this room */
int EmListTbl[EM_LIST_MAX] = { 0xB4, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBF, 0xC0 };
int EmWrapTbl[EM_LIST_MAX] = { 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

/* From this frame of his jump on the player has to press the button. */
static int pull_frame = 40;

static Vec bridge_cam_pos = { 100.0f, 100.0f, 2000.0f };
static Vec bridge_cam_target = { 0.0f, 2000.0f, 0.0f };
static Vec bridge_cam_pos_speed = { 30.0f, 30.0f, 40.0f };
static Vec bridge_cam_target_speed = { 20.0f, 0.0f, 0.0f };
static float bridge_cam_fovy = 85.0f;
static Vec passage_cam_pos = { 100.0f, 100.0f, 2000.0f };
static Vec passage_cam_target = { 0.0f, 2000.0f, 0.0f };
static float passage_cam_fovy = 85.0f;
static float press_cam_fovy = 27.0f;
static float robo_speed = 160.0f;

static void enemyTask();
static void lookRobo();
static void lookRoboCancel();
static void lookRoboEnd();
static void ambush();
static void wallDown(int no);
static void ambushEnd();
static void pullLever(int no);
static void pullLeverEnd(int no);
static void startRobo();
static void passageEnd();
static void waitDoor();
static void startBridge();
static void caughtTask();
static void bridgeTask();
static int countEnemy();
static void bgmTask();
static void passageMove(cPlayer* pl);
static void bridgeMove(cPlayer* pl);
static void startDie(cEm* em, u8 type);
static void pressMove(cPlayer* pl);
static void fallMove(cPlayer* pl);
static void initBridgeCam();
static void setPassageCam(cPlayer* pl, float rate);
static void setBridgeCam(cPlayer* pl, float rate);
static void setPressCam(cPlayer* pl);
static void checkPillar(cObjRobo* robo, int no, float ofs_x, int flag, int button);
static void pillarTask(int no);

void R226Init()
{
    pWork = (R226_WORK*)mem_calloc(sizeof(R226_WORK), NULL, 0, true, 13, 16);
    pWork->robo = NULL;
    EmReadSearch(GetEmIdFromList(0xB9), NULL, 0);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)SceElevator, &elevator_leave, 1);
    SceAtSetActColor(0, (SCEAT_ACT_COL)1);
    if ((!SYS_CK(SYSTEM_FLAG_0C) || !RSF_CK(pG->room_no, RSF_SAVED)) && !SYS_CK(SYSTEM_FLAG_17)) {
        if (pG->room_no_old == 0x225) {
            SceExec(SCE_TASK_ANY, (void*)SceElevator, &elevator_arrive, 0, SCE_PRIORITY_2, NULL);
        }
    }
    cEmDoor* door;
    getRoomEtcDoor(10, &door, 1);
    if (door) {
        door->setLock(DataAdr(pG->room_data, 90), DataAdr(pG->room_data, 91), 1, 0);
    }
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    for (int i = 0; i < 4; i++) {
        pWork->sat[i] = NULL;
        pWork->eat[i] = NULL;
    }
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 4);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 5);
    pWork->eat[3] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 3);
    SmdSetTrans(0x47, 0);
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_DONE)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)startRobo, NULL, 1);
        SceAtDataSet_exec(0x22, SCE_LEVEL_ANY, 0, (void*)waitDoor, NULL, 1);
        SceAtSetEnable(0x11, false);
        SceAtSetEnable(0x16, false);
        Vec robo_pos = { 1180.0f, 1000.0f, -16560.0f };
        Vec robo_ang = { 0.0f, -PI / 2, 0.0f };
        pWork->robo = SetObjRobo(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &robo_pos, &robo_ang);
        if (!pWork->robo) {
            return;
        }
        setSat(pWork->eat[3], true);
    } else {
        SmdSetTrans(0x35, 0);
        setSat(pWork->sat[0], false);
        setSat(pWork->eat[0], false);
        setSat(pWork->eat[1], true);
        setSat(pWork->eat[2], true);
        setSat(pWork->eat[3], false);
        SmdSetTrans(0x1B, 0);
        SmdSetTrans(0x1C, 0);
        SmdSetTrans(0x43, 0);
        SmdSetTrans(0x44, 0);
        SmdSetTrans(0x4F, 0);
        SmdSetTrans(0x50, 0);
        SmdSetTrans(0x51, 0);
        SmdSetTrans(0x52, 0);
        EstSet(NULL, -1, NULL, NULL, 1, 0x10, 1, 0, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0xE, 1, 0, NULL, NULL);
        setSat(pWork->eat[3], false);
        if (door) {
            door->be_flag &= ~BE_TRANS;
        }
    }
    if (!RSF_CK(pG->room_no, RSF_WALL_OPEN_0)) {
        SceAtDataSet_exec(0x12, SCE_LEVEL_ANY, 0, (void*)pullLever, NULL, 1);
        cObj* wall = SmdGetObjPtr(0x3D);
        if (wall) {
            wall->setPos(wall->pos.x, -1000.0f, wall->pos.z);
        }
        SceAtSetEnable(0x14, true);
        setSat(pWork->eat[1], false);
    } else {
        cObj* lever = SmdGetObjPtr(0x3B);
        if (lever) {
            lever->setAng(lever->ang.x, lever->ang.y, PI / 2);
        }
        SceAtSetEnable(0x14, false);
        setSat(pWork->eat[1], true);
    }
    if (!RSF_CK(pG->room_no, RSF_WALL_OPEN_1)) {
        SceAtDataSet_exec(0x13, SCE_LEVEL_ANY, 0, (void*)pullLever, (void*)1, 1);
        cObj* wall = SmdGetObjPtr(0x3E);
        if (wall) {
            wall->setPos(wall->pos.x, -1000.0f, wall->pos.z);
        }
        SceAtSetEnable(0x15, true);
        setSat(pWork->eat[2], false);
    } else {
        cObj* lever = SmdGetObjPtr(0x3C);
        if (lever) {
            lever->setAng(lever->ang.x, lever->ang.y, -PI / 2);
        }
        SceAtSetEnable(0x15, false);
        setSat(pWork->eat[2], true);
        cObj* bridge = SmdGetObjPtr(0x4C);
        if (bridge) {
            bridge->setPos(-1935.0f, bridge->pos.y, bridge->pos.z);
        }
        SceAtSetEnable(0x23, false);
    }
    if (!RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        SceAtDataSet_exec(0x17, SCE_LEVEL_ANY, 0, (void*)ambush, NULL, 1);
        cObj* wall = SmdGetObjPtr(0x3D);
        if (wall) {
            wall->setPos(wall->pos.x, 1000.0f, wall->pos.z);
        }
        wall = SmdGetObjPtr(0x3E);
        if (wall) {
            wall->setPos(wall->pos.x, 1000.0f, wall->pos.z);
        }
        cObj* lever = SmdGetObjPtr(0x3B);
        if (lever) {
            lever->setAng(lever->ang.x, lever->ang.y, PI / 2);
        }
        lever = SmdGetObjPtr(0x3C);
        if (lever) {
            lever->setAng(lever->ang.x, lever->ang.y, -PI / 2);
        }
    } else if (!RSF_CK(pG->room_no, RSF_BRIDGE_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SndRoomStrStart(1, 0, true);
        RMF_ON(RMF_BGM_ON);
    }
    if (!RSF_CK(pG->room_no, RSF_ROBO_SEEN)) {
        SceAtDataSet_exec(0x18, SCE_LEVEL_ANY, 0, (void*)lookRobo, NULL, 1);
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->door_time = 0;
    initBridgeCam();
    pWork->str = STR_NONE;
    SCF_ON(SCENARIO_FLAG_48);
}

void R226Main()
{
    if (RMF_CK(RMF_AT_DOOR) && !RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        pWork->door_time++;
        if (pWork->door_time >= 600) {
            pWork->door_time = 0;
            SceExec(SCE_TASK_ANY, (void*)caughtTask, NULL, 4, SCE_PRIORITY_2, NULL);
        }
    }
    if (RMF_CK(RMF_PL_CRUSHED) && !RMF_CK(RMF_DIE_STARTED)) {
        RMF_ON(RMF_DIE_STARTED);
        startDie(NULL, 0);
        return;
    }
    if (RMF_CK(RMF_PL_FALLEN) && !RMF_CK(RMF_DIE_STARTED)) {
        RMF_ON(RMF_DIE_STARTED);
        startDie(NULL, 1);
        return;
    }
    if (RSF_CK(pG->room_no, RSF_LAST_EM_SET)) {
        return;
    }
    if (!RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        return;
    }
    if ((Flg_ck(pG->loop_flag, 7) || Flg_ck(pG->loop_flag, 8)) && SceCountEmAlive(0x10, 0x20) < 11) {
        if (!RSF_CK(pG->room_no, RSF_EM_B3_SET)) {
            pWork->em[3].setEm(0xB3, -1, false, true, true);
            pWork->em[3].setNoSuspend(false);
            RSF_ON(pG->room_no, RSF_EM_B3_SET);
        } else if (!RSF_CK(pG->room_no, RSF_EM_B5_SET)) {
            pWork->em[5].setEm(0xB5, -1, false, true, true);
            pWork->em[5].setNoSuspend(false);
            RSF_ON(pG->room_no, RSF_EM_B5_SET);
            RSF_ON(pG->room_no, RSF_LAST_EM_SET);
        }
    }
}

/* All enemies of the statue come. */
static void enemyTask()
{
    SceSleep(1);
    for (u32 i = 0; i < EM_LIST_MAX; i++) {
        if (isEasy() != true || EmListTbl[i] != 0xB7) {
            if (!pWork->em[EmWrapTbl[i]].isActive()) {
                pWork->em[EmWrapTbl[i]].setEm(EmListTbl[i], -1, false, true, true);
            }
            pWork->em[EmWrapTbl[i]].setNoSuspend(false);
        }
    }
    SceExit();
}

/* The player sees the statue for the first time. */
static void lookRobo()
{
    cObjRobo* robo = pWork->robo;

    if (pPL->pl_flag & 0x100) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_ROBO_SEEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_ROBO_SEEN);
    SceAtSetEnable(0x18, false);
    SceEventStart(true);
    robo->SetBeginEvent(0);
    pWork->str = SndStrReq(0, 0x16, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)lookRoboCancel, NULL, -1, true);
    CamCtrl.CutCall(12);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    lookRoboEnd();
}

static void lookRoboCancel()
{
    if (pWork->str != STR_NONE) {
        SndStrReq(pWork->str, 8, 0, 0);
        pWork->str = STR_NONE;
    }
    lookRoboEnd();
}

static void lookRoboEnd()
{
    pWork->robo->SetEndEvent(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The small one calls his people, and the two walls close. */
static void ambush()
{
    cObjRobo* robo = pWork->robo;

    if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_AMBUSH_DONE);
    SceAtSetEnable(0x17, false);
    cObj* obj = SmdGetObjPtr(0x3D);
    if (obj) {
        obj->setPos(obj->pos.x, 1000.0f, obj->pos.z);
    }
    obj = SmdGetObjPtr(0x3E);
    if (obj) {
        obj->setPos(obj->pos.x, 1000.0f, obj->pos.z);
    }
    SceEventStart(false);
    robo->SetBeginEvent(0);
    SceSetEventCancel(true, (void*)ambushEnd, NULL, -1, true);
    CamCtrl.CutCall(9);
    if (!pWork->em[9].isActive()) {
        pWork->em[9].setEm(0xB9, -1, true, true, true);
    }
    Vec pos = { -3300.0f, 5000.0f, -31650.0f };
    pWork->em[9].setGoto(&pos, 1);
    pWork->em[9].setNoSuspend(true);
    for (int i = 0; i < 90; i++) {
        if (pWork->em[9].ckGoto() != 1) {
            break;
        }
        SceSleep(1);
    }
    SndRoomStrStart(1, 0, true);
    RMF_ON(RMF_BGM_ON);
    obj = SmdGetObjPtr(0x3C);
    if (obj) {
        SndCall(6, 0, &obj->pos, 0, 0, NULL);
        for (;;) {
            obj->setAng(obj->ang.x, obj->ang.y, obj->ang.z + 4.0f * PI / 180.0f);
            if (obj->ang.z >= 0.0f) {
                obj->setAng(obj->ang.x, obj->ang.y, 0.0f);
                break;
            }
            SceSleep(1);
        }
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(8);
    EstSet(NULL, -1, NULL, NULL, 1, 0x1F, 1, 2, NULL, NULL);
    pWork->str = SndStrPlayBlock(1, 0x2B, 0.0f);
    SceExec(SCE_TASK_ANY, (void*)wallDown, (void*)0x3D, 0, SCE_PRIORITY_2, NULL);
    SceSleep(30);
    SceExec(SCE_TASK_ANY, (void*)wallDown, (void*)0x3E, 0, SCE_PRIORITY_2, NULL);
    SceSleep(60);
    SceSleep(10);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    for (u32 i = 0; i < EM_LIST_MAX; i++) {
        if (isEasy() == true) {
            if (EmListTbl[i] == 0xB7) {
                continue;
            }
        } else {
            if (EmListTbl[i] == 0xB6) {
                continue;
            }
        }
        if (!pWork->em[EmWrapTbl[i]].isActive()) {
            pWork->em[EmWrapTbl[i]].setEm(EmListTbl[i], -1, false, true, true);
        }
        pWork->em[EmWrapTbl[i]].setNoSuspend(true);
    }
    MotionSetCore(robo, &robo->motion, (void*)DataAdr(pG->room_data, 67), NULL, 0, 1, 0);
    CamCtrl.CutCall(10);
    while (MotionGetState(robo) == 0) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd();
}

static void wallDown(int no)
{
    cObj* wall = SmdGetObjPtr(no);

    if (wall) {
        for (int i = 0; i < WALL_TIME; i++) {
            wall->setPos(wall->pos.x, i * -2000 / WALL_TIME + 1000, wall->pos.z);
            SceSleep(1);
        }
    }
    SceExit();
}

static void ambushEnd()
{
    cObjRobo* robo = pWork->robo;
    ROBO_WORK* wk = &robo->wk;

    if (pWork->str != STR_NONE) {
        SndStrReq(pWork->str, 8, 0, 0);
        pWork->str = STR_NONE;
    }
    if (!RMF_CK(RMF_BGM_ON)) {
        SndRoomStrStart(1, 0, true);
        RMF_ON(RMF_BGM_ON);
    }
    cObj* obj = SmdGetObjPtr(0x3D);
    if (obj) {
        obj->setPos(obj->pos.x, -1000.0f, obj->pos.z);
    }
    obj = SmdGetObjPtr(0x3E);
    if (obj) {
        obj->setPos(obj->pos.x, -1000.0f, obj->pos.z);
    }
    obj = SmdGetObjPtr(0x3B);
    if (obj) {
        obj->setAng(obj->ang.x, obj->ang.y, -0.0f);
    }
    obj = SmdGetObjPtr(0x3C);
    if (obj) {
        obj->setAng(obj->ang.x, obj->ang.y, 0.0f);
    }
    for (u32 i = 0; i < EM_LIST_MAX; i++) {
        if (isEasy() == true) {
            if (EmListTbl[i] == 0xB7) {
                continue;
            }
        } else {
            if (EmListTbl[i] == 0xB6) {
                continue;
            }
        }
        if (!pWork->em[EmWrapTbl[i]].isActive()) {
            pWork->em[EmWrapTbl[i]].setEm(EmListTbl[i], -1, false, true, true);
        }
        pWork->em[EmWrapTbl[i]].setNoSuspend(false);
    }
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    wk->mode = 1;
    wk->step = 0;
    robo->SetEndEvent(0);
    SceEventEnd(0);
    SceExit();
}

/* The player turns one of the two levers, and its wall opens. */
static void pullLever(int no)
{
    int flag;
    u32 at;
    int lever_no;
    int wall_no;
    s8 cut;
    int cut_wall;
    int est;

    if (no == 0) {
        flag = RSF_WALL_OPEN_0;
        at = 0x12;
        lever_no = 0x3B;
        wall_no = 0x3D;
        cut = 7;
        cut_wall = 8;
        est = 0x1E;
    } else {
        flag = RSF_WALL_OPEN_1;
        at = 0x13;
        lever_no = 0x3C;
        wall_no = 0x3E;
        cut = 6;
        cut_wall = 8;
        est = 0x1D;
    }
    if (RSF_CK(pG->room_no, flag)) {
        SceExit();
    }
    RSF_ON(pG->room_no, flag);
    SceAtSetEnable(at, false);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)pullLeverEnd, (void*)no, -1, true);
    CamCtrl.CutCall(cut);
    cObj* lever = SmdGetObjPtr(lever_no);
    if (lever) {
        SndCall(6, 0, &lever->pos, 0, 0, NULL);
        for (;;) {
            if (no == 0) {
                lever->setAng(lever->ang.x, lever->ang.y, lever->ang.z + 4.0f * PI / 180.0f);
                if (lever->ang.z >= PI / 2) {
                    lever->setAng(lever->ang.x, lever->ang.y, PI / 2);
                    break;
                }
            } else {
                lever->setAng(lever->ang.x, lever->ang.y, lever->ang.z - 4.0f * PI / 180.0f);
                if (lever->ang.z <= -PI / 2) {
                    lever->setAng(lever->ang.x, lever->ang.y, -PI / 2);
                    break;
                }
            }
            SceSleep(1);
        }
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(cut_wall);
    EstSet(NULL, -1, NULL, NULL, 1, est, 1, 2, NULL, NULL);
    cObj* wall = SmdGetObjPtr(wall_no);
    if (wall) {
        for (int i = 0; i < WALL_TIME; i++) {
            if (i == 28) {
                SndCall(6, 6, &wall->pos, 0, 0, NULL);
            }
            wall->setPos(wall->pos.x, i * 2000 / WALL_TIME - 1000, wall->pos.z);
            SceSleep(1);
        }
    }
    SceSleep(10);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (no == 1) {
        Vec cam_pos = { 240.0f, 6731.0f, -33417.0f };
        Vec cam_target = { -3013.0f, 6860.0f, -26920.0f };
        float cam_speed = 50.0f;
        cObj* bridge = SmdGetObjPtr(0x4C);
        if (bridge) {
            SndCall(6, 12, &bridge->pos, 0, 0, NULL);
            for (int i = 0; i < 60; i++) {
                SceCamMove(&cam_pos, &cam_target, cam_speed);
                bridge->setPos(-4225.0f + i * 2290.0f / 60.0f, bridge->pos.y, bridge->pos.z);
                SceSleep(1);
            }
        }
        for (int i = 0; i < 10; i++) {
            SceCamMove(&cam_pos, &cam_target, cam_speed);
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    pullLeverEnd(no);
}

static void pullLeverEnd(int no)
{
    u32 at;
    int lever_no;
    int wall_no;
    int eat_no;

    if (no == 0) {
        at = 0x14;
        lever_no = 0x3B;
        wall_no = 0x3D;
        eat_no = 1;
    } else {
        at = 0x15;
        lever_no = 0x3C;
        wall_no = 0x3E;
        eat_no = 2;
    }
    cObj* wall = SmdGetObjPtr(wall_no);
    if (wall) {
        wall->setPos(wall->pos.x, 1000.0f, wall->pos.z);
    }
    cObj* lever = SmdGetObjPtr(lever_no);
    if (lever) {
        if (no == 0) {
            lever->setAng(lever->ang.x, lever->ang.y, PI / 2);
        } else {
            lever->setAng(lever->ang.x, lever->ang.y, -PI / 2);
        }
    }
    SceAtSetEnable(at, false);
    setSat(pWork->eat[eat_no], true);
    if (no == 1) {
        cObj* bridge = SmdGetObjPtr(0x4C);
        if (bridge) {
            bridge->setPos(-1935.0f, bridge->pos.y, bridge->pos.z);
            SceAtSetEnable(0x23, false);
        }
    }
    if (no == 0) {
        if (!RSF_CK(pG->room_no, RSF_EM_C3_SET) && countEnemy() < 8) {
            RSF_ON(pG->room_no, RSF_EM_C3_SET);
            pWork->em[16].setEm(0xC3, -1, false, true, true);
            pWork->em[17].setEm(0xC4, -1, false, true, true);
            pWork->em[18].setEm(0xC5, -1, false, true, true);
            pWork->em[16].setFlag(1);
            pWork->em[17].setFlag(1);
            pWork->em[18].setFlag(1);
        }
    } else {
        if (!RSF_CK(pG->room_no, RSF_EM_AE_SET) && countEnemy() < 9) {
            RSF_ON(pG->room_no, RSF_EM_AE_SET);
            pWork->em[0].setEm(0xAE, -1, false, true, true);
            pWork->em[1].setEm(0xAF, -1, false, true, true);
            pWork->em[2].setEm(0xB0, -1, false, true, true);
            pWork->em[0].setFlag(1);
            pWork->em[1].setFlag(1);
            pWork->em[2].setFlag(1);
        }
        if (!RSF_CK(pG->room_no, RSF_EM_AA_SET) && countEnemy() < 6) {
            RSF_ON(pG->room_no, RSF_EM_AA_SET);
            pWork->em[19].setEm(0xAA, -1, false, true, true);
            pWork->em[20].setEm(0xAB, -1, false, true, true);
            pWork->em[21].setEm(0xAC, -1, false, true, true);
            pWork->em[19].setFlag(1);
            pWork->em[20].setFlag(1);
            pWork->em[21].setFlag(1);
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The door in front of the statue: the statue breaks out and runs after the player. */
static void startRobo()
{
    cObjRobo* robo = pWork->robo;
    ROBO_WORK* wk = &robo->wk;

    if (!RSF_CK(pG->room_no, RSF_WALL_OPEN_0) || !RSF_CK(pG->room_no, RSF_WALL_OPEN_1)) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_ROBO_STARTED)) {
        SceExit();
    }
    cPlayer* pl = pPL;
    pl->pos.x = -3650.0f;
    pPL->pos.y = 1000.0f;
    pPL->pos.z = -16430.0f;
    pl->ang.y = -PI / 2;
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    RSF_ON(pG->room_no, RSF_ROBO_STARTED);
    SceAtSetEnable(5, false);
    SceEventStart(false);
    SceDestroyEm(0x10, 0x20);
    SndRoomStrStop(3);
    SndBgmTblSet(0x226, 1);
    SndRoomStrStart(1, 0, true);
    SceSleep(2);
    SmdSetTrans(0x35, 0);
    EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 2, NULL, NULL);
    EstSet(robo, -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
    setSat(pWork->sat[0], false);
    setSat(pWork->eat[0], false);
    robo->SetBeginEvent(0);
    MotionSetCore(robo, &robo->motion, (void*)DataAdr(pG->room_data, 57), NULL, 0, 1, 0);
    int time = 0;
    while (MotionGetState(robo) == 0) {
        time++;
        if (time == 45) {
            SndCall(6, 9, &robo->pos, 0, 0, NULL);
        }
        SceSleep(1);
    }
    SetPlDamage((cEm*)robo, passageMove);
    robo->SetEndEvent(0);
    wk->mode = 2;
    wk->step = 0;
    SceEventEnd(0);
    SceExit();
}

/* The player has come through the passage. */
static void passageEnd()
{
    cObjRobo* robo = pWork->robo;
    ROBO_WORK* wk = &robo->wk;

    if (RSF_CK(pG->room_no, RSF_PASSAGE_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_PASSAGE_DONE);
    SceEventStart(false);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    robo->SetBeginEvent(0);
    pPL->setPos(-57500.0f, 1000.0f, -16400.0f);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 56), NULL, 3, 1, 0);
    while (MotionGetState(pPL) == 0) {
        if (pPL->motion.seq_frame > 11.7f && pPL->motion.seq_frame < 12.3f) {
            EstSet(NULL, -1, &pPL->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
        }
        SceSleep(1);
    }
    Vec pos;
    pos.x = -30000.0f;
    pos.y = 1000.0f;
    pos.z = -15089.0f;
    robo->setPos(pos);
    robo->SetEndEvent(0);
    wk->mode = 2;
    wk->step = 0;
    SceAtSetEnable(0x11, true);
    SceEventEnd(0);
    SceExit();
}

/* As soon as the door to the bridge is open, the statue comes again. */
static void waitDoor()
{
    if (RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    SceAtSetEnable(0x22, false);
    cEmDoor* door;
    getRoomEtcDoor(10, &door, 1);
    while (!(door->em_flag & 0x10000000)) {
        SceSleep(1);
    }
    SceEventStart(false);
    SndRoomStrStop(0);
    SndBgmTblSet(0x226, 2);
    startBridge();
}

static void startBridge()
{
    SceExec(SCE_TASK_ANY, (void*)bridgeTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventEnd(0);
    SceExit();
}

/* The player was too slow at the door. */
static void caughtTask()
{
    cObjRobo* robo = pWork->robo;
    Vec pos;

    SceEventStart(false);
    robo->SetBeginEvent(0);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pos.x = -50000.0f;
    pos.y = 1200.0f;
    pos.z = -16499.0f;
    robo->setPos(pos);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 109), NULL, 0, 0x201, 0);
    MotionSetCore(robo, &robo->motion, (void*)DataAdr(pG->room_data, 110), NULL, 0, 1, 0);
    EstSet(robo, -1, NULL, NULL, 1, 0x22, 1, 0, NULL, NULL);
    robo->setAng(0.0f, -PI / 2, 0.0f);
    pos.x = robo->pos.x - 9062.5f;
    pos.y = robo->pos.y + 0.0f;
    pos.z = robo->pos.z + 1042.95f;
    pPL->setPos(pos);
    pPL->setAng(0.0f, -PI / 2, 0.0f);
    pG->pl_life = 0;
    for (;;) {
        SceSleep(1);
    }
}

/* The way over the bridge, which breaks behind the player. */
static void bridgeTask()
{
    cObjRobo* robo = pWork->robo;
    ROBO_WORK* wk = &robo->wk;

    if (RSF_CK(pG->room_no, RSF_BRIDGE_STARTED)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_BRIDGE_STARTED);
    SceAtSetEnable(0xF, false);
    SceEventStart(false);
    robo->SetBeginEvent(0);
    Vec pos;
    pos.x = -53020.0f;
    pos.y = 1200.0f;
    pos.z = -16731.0f;
    robo->setPos(pos);
    SmdSetTrans(0x1B, 0);
    SmdSetTrans(0x1C, 0);
    SndRoomStrStart(1, 0, true);
    Sofdec.Initialize("movie/r226c00.sfd", 0);
    SceSleep(1);
    SetPlDamage((cEm*)robo, bridgeMove);
    robo->SetEndEvent(0);
    wk->mode = 4;
    wk->step = 0;
    int smd_no[6] = { 0x43, 0x44, 0x4F, 0x50, 0x51, 0x52 };
    int num = 6;
    for (int i = 0; i < num; i++) {
        SmdSetTrans(smd_no[i], 0);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 0x10, 1, 0, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x11, 0x2001, 3, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x12, 0x2001, 4, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x13, 0x2001, 5, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x14, 0x2001, 6, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x15, 0x2001, 7, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x16, 0x2001, 8, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0xE, 1, 0, NULL, NULL);
    cEmDoor* door;
    getRoomEtcDoor(10, &door, 1);
    if (door) {
        door->be_flag &= ~BE_TRANS;
    }
    SceEventEnd(0);
    SceExit();
}

/* The quicker the player presses the button, the faster his motion: each level has its own sequence. True when it has changed. */
bool ButtonCount(int* power, int* level_old, int* level, int* wait, int level_power, int wait_max, int down, int level_max, u32 mot, u32* seq)
{
    cPlayer* pl = pPL;
    bool change = false;
    int limit = wait_max;

    if (pG->rank <= 3) {
        limit = wait_max + 4;
    }
    if (pG->rank >= 4 && pG->rank <= 6) {
        limit = wait_max + 1;
    }
    if (pG->rank >= 7 && pG->rank <= 9) {
        limit = wait_max;
    }
    if (pG->rank >= 10) {
        limit = wait_max - 1;
    }
    (*wait)++;
    if (*wait > limit) {
        *wait = limit;
        *power -= down;
        if (*power < 0) {
            *power = 0;
        }
    }
    *level = *power / level_power;
    if (*level > level_max - 1) {
        *level = level_max - 1;
    }
    if (*level_old != *level) {
        *level_old = *level;
        u16* pl_seq = (u16*)seq[*level];
        float rate = pl->motion.seq_frame / pl->motion.seq_max_frame;
        u32 frame_max = *pl_seq;
        u32 frame = (u32)(frame_max * rate) + 1;
        if (frame >= frame_max) {
            frame = 0;
        }
        MotionSetCore(pl, &pl->motion, (void*)mot, pl_seq, pl->motion.hokan_count, 5, frame);
        change = true;
    }
    if (Key.trg & KEY_PUSH) {
        *power += *wait;
        *wait = 0;
        if (*power > level_max * level_power - 1) {
            *power = level_max * level_power - 1;
        }
    }
    return change;
}

static int countEnemy()
{
    int num = 0;

    for (int i = 0; i < EM_MAX; i++) {
        if (pWork->em[i].isActive() == true) {
            num++;
        }
    }
    return num;
}

/* The music plays while one of them sees the player. */
static void bgmTask()
{
    int play = 0;

    while (!RSF_CK(pG->room_no, RSF_ROBO_STARTED)) {
        if (SceCkFindPL(NULL) == true) {
            if (play == 0) {
                SndRoomStrStart(1, 0, true);
                play = 1;
            }
        } else if (play == 1) {
            SndRoomStrStop(3);
            play = 0;
        }
        SceSleep(1);
    }
    SceExit();
}

/* The player runs from the statue through the passage with the pillars. */
static void passageMove(cPlayer* pl)
{
    cObjRobo* robo = (cObjRobo*)pl->catch_em;
    ROBO_WORK* wk = &robo->wk;
    u32 mot = DataAdr(pG->room_data, 44);
    u32 seq[8] = {
        DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 46), DataAdr(pG->room_data, 47), DataAdr(pG->room_data, 48),
        DataAdr(pG->room_data, 49), DataAdr(pG->room_data, 50), DataAdr(pG->room_data, 51), DataAdr(pG->room_data, 52)
    };

    switch (pl->r_no[2]) {
    case 0:
        pl->work0 = 0x55;
        Cckpt.lifeMeterDisp(false);
        pPL->pos.x = -8540.0f;
        pPL->pos.y = 1000.0f;
        pPL->pos.z = -16430.0f;
        pl->ang.y = -PI / 2;
        pWork->run_power = 0;
        pWork->run_level_old = 0;
        pWork->run_level = 0;
        pWork->run_wait = 0;
        pl->r_no[2] = 1;
    case 1:
        MotionSetCore(pl, &pl->motion, (void*)mot, (void*)seq[pWork->run_level], 10, 5, 0);
        pl->work_f = 1.0f;
        pl->r_no[2] = 2;
    case 2:
        setPassageCam(pl, 1.0f);
        checkPillar(robo, 8, -3000.0f, RMF_PILLAR_8_FALLS, 1);
        checkPillar(robo, 13, -3000.0f, RMF_PILLAR_13_FALLS, 2);
        checkPillar(robo, 10, -3000.0f, RMF_PILLAR_10_FALLS, 0);
        checkPillar(robo, 14, -4500.0f, RMF_PILLAR_14_FALLS, 0);
        if (!RMF_CK(RMF_BUTTON_TIME)) {
            ButtonCount(&pWork->run_power, &pWork->run_level_old, &pWork->run_level, &pWork->run_wait, 10, 5, 3, 5, DataAdr(pG->room_data, 44), seq);
            ActBtn.set((ACTION_TYPE)0x18, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL, NULL);
        } else {
            int push = 0;

            switch (wk->button) {
            default:
            case 0:
                ActBtn.set((ACTION_TYPE)0x25, SCE_PRIORITY_5, NULL, NULL, 0x42, (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_TASK, NULL);
                if (((Key.trg & KEY_BUTTON_A) && (Key.on & KEY_BUTTON_B)) || ((Key.on & KEY_BUTTON_A) && (Key.trg & KEY_BUTTON_B))) {
                    push = 1;
                }
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x25, SCE_PRIORITY_5, NULL, NULL, 0x42, (ActionButton::DISP_FLAG)9, ACTION_FUNC_TYPE_TASK, NULL);
                if (Key.trg & KEY_BUTTON_A) {
                    push = 1;
                }
                break;
            case 2:
                ActBtn.set((ACTION_TYPE)0x25, SCE_PRIORITY_5, NULL, NULL, 0x42, (ActionButton::DISP_FLAG)10, ACTION_FUNC_TYPE_TASK, NULL);
                if (Key.trg & KEY_BUTTON_B) {
                    push = 1;
                }
                break;
            }
            if (push) {
                RMF_OFF(RMF_BUTTON_TIME);
                RMF_ON(RMF_BUTTON_PRESSED);
                pl->r_no[2] = 3;
                break;
            }
        }
        MotionMove(pl, NULL);
        break;
    case 3:
        setPassageCam(pl, 1.0f);
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 55), NULL, 10, 1, 0);
        SndCall(1, 0x43, &pl->pos, 0, 0, NULL);
        pl->r_no[2] = 4;
    case 4:
        setPassageCam(pl, 1.0f);
        pl->dmg_info.time = 120;
        if (MotionMove(pl, NULL)) {
            RMF_OFF(RMF_BUTTON_PRESSED);
            if (RMF_CK(RMF_LAST_PILLAR)) {
                pl->r_no[2] = 5;
                SceExec(SCE_TASK_ANY, (void*)passageEnd, robo, 0, SCE_PRIORITY_2, NULL);
                EndPlDamage();
            } else {
                pl->r_no[2] = 1;
            }
        }
        break;
    }
}

/* The player runs over the bridge, jumps at its end and pulls himself up. */
static void bridgeMove(cPlayer* pl)
{
    u32 mot = DataAdr(pG->room_data, 44);
    cModel* model = pl;
    u32 seq[8] = {
        DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 46), DataAdr(pG->room_data, 47), DataAdr(pG->room_data, 48),
        DataAdr(pG->room_data, 49), DataAdr(pG->room_data, 50), DataAdr(pG->room_data, 51), DataAdr(pG->room_data, 52)
    };
    u32 fallen_flag[6] = {
        RMF_BRIDGE_FALLEN, RMF_BRIDGE_FALLEN + 1, RMF_BRIDGE_FALLEN + 2,
        RMF_BRIDGE_FALLEN + 3, RMF_BRIDGE_FALLEN + 4, RMF_BRIDGE_FALLEN + 5
    };
    u32 stand_flag[6] = {
        RMF_ON_PIECE, RMF_ON_PIECE + 1, RMF_ON_PIECE + 2,
        RMF_ON_PIECE + 3, RMF_ON_PIECE + 4, RMF_ON_PIECE + 5
    };
    int num = 6;

    switch (pl->r_no[2]) {
    case 0:
        pl->work0 = 0x55;
        Cckpt.lifeMeterDisp(false);
        pPL->atari_info.offSca();
        pPL->pos.x = -70500.0f;
        pPL->pos.y = 1000.0f;
        pPL->pos.z = -16430.0f;
        pl->ang.y = -PI / 2;
        pPL->matUpdate();
        pWork->run_power = 0;
        pWork->run_level_old = 0;
        pWork->run_level = 0;
        pWork->run_wait = 0;
        pl->r_no[2] = 1;
    case 1:
        MotionSetCore(pl, &pl->motion, (void*)mot, (void*)seq[pWork->run_level], 10, 5, 0);
        pl->work_f = 1.0f;
        pl->r_no[2] = 2;
    case 2:
        setBridgeCam(pl, 1.0f);
        if (RMF_CK(RMF_JUMP_MISSED)) {
            RMF_ON(RMF_PL_FALLEN);
        } else if (RMF_CK(RMF_JUMP_TIME)) {
            ActBtn.set((ACTION_TYPE)0xC, SCE_PRIORITY_5, NULL, NULL, 0x42, (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_TASK, NULL);
            if (((Key.trg & KEY_BUTTON_A) && (Key.on & KEY_BUTTON_B)) || ((Key.on & KEY_BUTTON_A) && (Key.trg & KEY_BUTTON_B))) {
                SndCall(1, 0x43, &pl->pos, 0, 0, NULL);
                RMF_OFF(RMF_BUTTON_TIME);
                RMF_ON(RMF_BUTTON_PRESSED);
                pl->r_no[2] = 3;
                break;
            }
        } else {
            ButtonCount(&pWork->run_power, &pWork->run_level_old, &pWork->run_level, &pWork->run_wait, 10, 5, 3, 5, DataAdr(pG->room_data, 44), seq);
            ActBtn.set((ACTION_TYPE)0x18, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL, NULL);
        }
        for (int i = 0; i < num; i++) {
            if (RMF_CK(fallen_flag[i]) && RMF_CK(stand_flag[i])) {
                RMF_ON(RMF_PL_FALLEN);
            }
        }
        MotionMove(pl, NULL);
        break;
    case 3:
        pPL->pos.x = -92879.0f;
        pPL->pos.y = 1000.0f;
        pPL->pos.z = -16405.8f;
        pPL->ang.x = 0.0f;
        pPL->ang.y = -PI / 2;
        pPL->ang.z = 0.0f;
        pPL->be_flag &= ~BE_FOOT_SHADOW;
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 105), NULL, 3, 0x201, 0);
        MotionMove(pl, NULL);
        pl->r_no[2] = 4;
    case 4:
        pl->dmg_info.time = 120;
        if (model->motion.seq_frame >= pull_frame) {
            if (Key.trg & KEY_PUSH) {
                pWork->hang_count++;
            }
            ActBtn.set((ACTION_TYPE)0x19, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL, NULL);
        }
        if (model->motion.seq_frame > 9.7f && model->motion.seq_frame < 10.3f) {
            SndCall(1, 0x10, &pPL->pos, 0, 0, NULL);
        }
        if (model->motion.seq_frame > 23.7f && model->motion.seq_frame < 24.3f) {
            SndCall(1, 0x34, &pPL->pos, 0, 0, NULL);
        }
        if (model->motion.seq_frame > 29.7f && model->motion.seq_frame < 30.3f) {
            SndCall(1, 0x4F, &pPL->pos, 0, 0, NULL);
        }
        if (MotionMove(pl, NULL)) {
            pWork->hang_count = 0;
            pWork->hang_time = 0;
            MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 106), NULL, 10, 0x204, 0);
            MotionMove(pl, NULL);
            pl->r_no[2] = 5;
        }
        break;
    case 5:
        pl->dmg_info.time = 120;
        if (Key.trg & KEY_PUSH) {
            pWork->hang_count++;
        }
        ActBtn.set((ACTION_TYPE)0x19, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL, NULL);
        MotionMove(pl, NULL);
        pWork->hang_time++;
        if (pWork->hang_time > 90) {
            if (pWork->hang_count > 10) {
                MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 107), NULL, 3, 0x201, 0);
                MotionMove(pl, NULL);
                pWork->str = SndStrPlayBlock(1, 0x2F, 0.0f);
                pl->r_no[2] = 6;
            } else {
                pG->pl_life = 0;
                pl->atari_info.off();
                MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 108), NULL, 3, 0x201, 0);
                SndCall(1, 0x4A, &pPL->pos, 0, 0, NULL);
                MotionMove(pl, NULL);
                pl->r_no[2] = 7;
            }
        }
        break;
    case 6:
        pl->dmg_info.time = 130;
        if (MotionMove(pl, NULL)) {
            RMF_OFF(RMF_BUTTON_PRESSED);
            RSF_ON(pG->room_no, RSF_BRIDGE_DONE);
            pPL->be_flag |= BE_FOOT_SHADOW;
            pl->r_no[2] = 8;
            SceAtSetEnable(0x16, true);
            setSat(pWork->eat[3], false);
            pPL->atari_info.onSca();
            SceEventStart(false);
            SceEventEnd(0);
            EndPlDamage();
        }
        break;
    case 7:
        pl->dmg_info.time = 120;
        if (MotionMove(pl, NULL)) {
            pl->be_flag &= ~BE_TRANS;
            pl->r_no[2]++;
        }
        break;
    }
}

/* The player dies: 0 = under the statue or a pillar, 1 = he falls with the bridge. */
static void startDie(cEm* em, u8 type)
{
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    QuakeExec(0, 0, 5, 22.0f, 2);
    DiedemoExec(90, 1);
    if (type == 0) {
        SetPlDamage(em, pressMove);
    }
    if (type == 1) {
        SetPlDamage(em, fallMove);
    }
}

static void pressMove(cPlayer* pl)
{
    cModel* model = pl;

    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 54), NULL, 3, 1, 0);
        pG->pl_life = 0;
        PlSetDamageSe(10);
        SndCall(1, 0x4B, &pPL->pos, 0, 0, NULL);
        pl->r_no[2]++;
    case 1:
        if (model->motion.seq_frame > 22.7f && model->motion.seq_frame < 23.3f) {
            PlSetDamageSe(13);
        }
        if (model->motion.seq_frame > 21.7f && model->motion.seq_frame < 22.3f) {
            SndCall(5, 5, &pPL->pos, 0, 0, NULL);
        }
        MotionMove(pl, NULL);
        break;
    }
    setPressCam(pl);
}

static void fallMove(cPlayer* pl)
{
    cModel* model = pl;
    float accel = 10.0f;

    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 54), NULL, 3, 1, 0);
        CamCtrl.MotionSet(DataAdr(pG->room_data, 96), 0.0f, 0);
        pG->pl_life = 0;
        pl->atari_info.off();
        PlSetDamageSe(10);
        pWork->fall_speed = 100.0f;
        pl->r_no[2]++;
    case 1:
        pWork->fall_speed += accel;
        pl->setPos(pl->pos.x, pl->pos.y - pWork->fall_speed, pl->pos.z);
        if (model->motion.seq_frame > 22.7f && model->motion.seq_frame < 23.3f) {
            PlSetDamageSe(13);
        }
        MotionMove(pl, NULL);
        break;
    }
}

static void initBridgeCam()
{
    pWork->cam_pos = bridge_cam_pos;
    pWork->cam_target = bridge_cam_target;
}

/* The camera runs in front of the player. */
static void setPassageCam(cPlayer* pl, float rate)
{
    CAMERA* now = &pG->camera;
    Vec pos;
    Vec target;

    run_cam.fovy = passage_cam_fovy;
    PSMTXMultVec(pl->mat, &passage_cam_pos, &pos);
    PSMTXMultVec(pl->mat, &passage_cam_target, &target);
    PosToPos(&now->target, &target, &run_cam.target, rate);
    PosToPos(&now->pos, &pos, &run_cam.pos, rate);
    run_cam.up.x = 0.0f;
    run_cam.up.y = -1.0f;
    run_cam.up.z = 0.0f;
    run_cam.distance = SQRTF(SquareDistance(&run_cam.pos, &run_cam.target));
    CameraSetOrientationUp(&run_cam);
    CamCtrl.SetExtraCamera(&run_cam);
}

/* The same on the bridge; at its end the camera goes away from him. */
static void setBridgeCam(cPlayer* pl, float rate)
{
    CAMERA* now = &pG->camera;
    Vec pos;
    Vec target;

    run_cam.fovy = bridge_cam_fovy;
    if (RMF_CK(RMF_BRIDGE_BREAKS)) {
        pWork->cam_pos.x += bridge_cam_pos_speed.x;
        pWork->cam_pos.y += bridge_cam_pos_speed.y;
        pWork->cam_pos.z += bridge_cam_pos_speed.z;
        pWork->cam_target.x += bridge_cam_target_speed.x;
        pWork->cam_target.y += bridge_cam_target_speed.y;
        pWork->cam_target.z += bridge_cam_target_speed.z;
    }
    PSMTXMultVec(pl->mat, &pWork->cam_pos, &pos);
    PSMTXMultVec(pl->mat, &pWork->cam_target, &target);
    PosToPos(&now->target, &target, &run_cam.target, rate);
    PosToPos(&now->pos, &pos, &run_cam.pos, rate);
    run_cam.up.x = 0.0f;
    run_cam.up.y = -1.0f;
    run_cam.up.z = 0.0f;
    run_cam.distance = SQRTF(SquareDistance(&run_cam.pos, &run_cam.target));
    CameraSetOrientationUp(&run_cam);
    CamCtrl.SetExtraCamera(&run_cam);
}

/* The camera stays and looks at him. */
static void setPressCam(cPlayer* pl)
{
    GLOBAL_WORK* g = pG;

    run_cam.fovy = press_cam_fovy;
    cParts* parts = pl->getPartsPtr(0);
    PosToPos(&g->camera.target, &parts->world, &run_cam.target, 1.0f);
    run_cam.pos = g->camera.pos;
    run_cam.up.x = 0.0f;
    run_cam.up.y = -1.0f;
    run_cam.up.z = 0.0f;
    run_cam.distance = SQRTF(SquareDistance(&run_cam.pos, &run_cam.target));
    CameraSetOrientationUp(&run_cam);
    CamCtrl.SetExtraCamera(&run_cam);
}

/* The pillar falls as soon as the player is this near. */
static void checkPillar(cObjRobo* robo, int no, float ofs_x, int flag, int button)
{
    ROBO_WORK* wk = &robo->wk;

    if (!RMF_CK(flag)) {
        cObj* pillar = SmdGetObjPtr(no);

        if (pillar && pPL->pos.x < pillar->pos.x + ofs_x) {
            wk->button = button;
            SceExec(SCE_TASK_ANY, (void*)pillarTask, (void*)no, 6, SCE_PRIORITY_2, NULL);
            RMF_ON(flag);
        }
    }
}

/* A pillar falls over the way; the player has to press the buttons in time. */
static void pillarTask(int no)
{
    cPlayer* pl = pPL;
    cObj* pillar = SmdGetObjPtr(no);

    if (pillar == NULL) {
        SceExit();
    }
    pillar->be_flag |= BE_MOVE;
    int index = 0;
    if (no == 9) {
        index = 1;
    }
    if (no == 10) {
        index = 2;
    }
    if (no == 11) {
        index = 3;
    }
    if (no == 12) {
        index = 4;
    }
    if (no == 13) {
        index = 5;
    }
    if (no == 14) {
        index = 6;
    }
    if (no == 15) {
        index = 7;
    }
    int fall_time[8] = { 60, 60, 60, 60, 60, 60, 60, 60 };
    int est_no[8] = { 3, 3, 5, 3, 3, 4, 6, 3 };
    int time = 0;
    int alive = 1;
    if (no == 14) {
        RMF_ON(RMF_LAST_PILLAR);
    }
    if (no >= 8 && no <= 11) {
        MotionSetCore(pillar, &pillar->motion, (void*)DataAdr(pG->room_data, 64), NULL, 0, 1, 0);
    } else {
        MotionSetCore(pillar, &pillar->motion, (void*)DataAdr(pG->room_data, 65), NULL, 0, 1, 0);
    }
    pillar->be_flag |= BE_MOVE;
    EstSet(NULL, -1, NULL, NULL, 1, est_no[index], 1, 2, NULL, NULL);
    SndCall(6, 10, &pillar->pos, 0, 0, NULL);
    for (;;) {
        time++;
        if (time >= fall_time[index]) {
            SndCall(6, 11, &pillar->pos, 0, 0, NULL);
            RMF_OFF(RMF_BUTTON_TIME);
            pillar->be_flag &= ~BE_TRANS;
            break;
        }
        if (alive == 1 && time >= fall_time[index] * 90 / 100) {
            alive = 0;
            RMF_ON(RMF_PL_CRUSHED);
        }
        if (RMF_CK(RMF_BUTTON_TIME) && alive == 1 && time >= fall_time[index] * 80 / 100) {
            if (pPL->pos.x > pillar->pos.x + -3000.0f - time * robo_speed) {
                alive = 0;
                RMF_ON(RMF_PL_CRUSHED);
            }
        }
        if (RMF_CK(RMF_BUTTON_PRESSED)) {
            alive = 0;
        }
        if (alive == 1 && pl->pos.x < pillar->pos.x - 8000.0f) {
            RMF_ON(RMF_BUTTON_TIME);
        }
        SceSleep(1);
    }
    SceExit();
}
