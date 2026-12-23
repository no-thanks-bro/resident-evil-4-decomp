/* Room 217: the machine that starts when the five targets are hit */
#include "flag_rsf.h"
#include "at_check.h"
#include "cam_ctrl.h"
#include "em_hit.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "math.h"
#include "mes.h"
#include "obj02.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "vu0math.h"

#define TURN_OBJ_MAX 76
#define TARGET_MAX 5
#define TARGET_OBJ 0x83

/* What the game remembers of this room. */
enum R217_SAVE_FLAG {
    RSF_SECOND_EM_SET = 1,
    RSF_TARGET_HIT = 2,              /* one for each of the five targets */
    RSF_ALL_TARGETS_HIT = 8
};

/* What holds until the player leaves. */
enum R217_ROOM_FLAG {
    RMF_EM_SENT = 6
};

struct R217_WORK {
    cEmWrap em[10];                  /* 0x000 */
    cEmHit* hit[TARGET_MAX];         /* 0x078 */
    int fire_count0;                 /* 0x08C: how often the first one had to defend himself */
    int wait1;                       /* 0x090 */
    int fire_count2;                 /* 0x094 */
    int goto_no0;                    /* 0x098: where they go next */
    int goto_no1;                    /* 0x09C */
    int goto_no2;                    /* 0x0A0 */
    int find_wait;                   /* 0x0A4 */
    Vec speed[TURN_OBJ_MAX];         /* 0x0B0: of the turning objects */
    u32 se_id;                       /* 0x570 */
    /* size 0x580 */
};

/* The parts of the big machine that turn */
static u8 turn_obj[TURN_OBJ_MAX] = {
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A,
    0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D,
    0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60,
    0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73
};
static Vec turn_speed[TURN_OBJ_MAX];

static R217_WORK* pWork;

static u32 em_list_tbl[10] = { 0xDB, 0xDC, 0xDD, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x82, 0x83 };

/* The box in which a shot hits a target */
static float target_w = 70.0f;
static float target_h = 140.0f;
static float target_d = 480.0f;
static float target_y = -70.0f;
static float target_z = 0.0f;

static Vec goto_pos0[4] = {
    { 5593.7f, 13062.0f, -6484.2f }, { -2430.0f, 8021.1f, 4087.2f }, { -6125.0f, 8021.1f, -6583.2f }, { 5026.0f, 8021.1f, -6853.2f }
};
static Vec goto_pos1[4] = {
    { -5730.0f, 8021.1f, 4087.2f }, { -5593.7f, 8021.0f, -6484.2f }, { 6125.0f, 8021.1f, -6583.2f }, { 5026.0f, 8021.1f, 6853.2f }
};

static float lid_accel = 0.008f;

static void secondTask();
static void setEmTask();
static void areaTask();
static void lookTask();
static void openDoor();
static void moveTargets(float y);
static void startEventEnd();
static void startEvent();
static void jerkTask();
static int turnLid(cObj* obj, float* speed, float end, float start, int);

void R217Init()
{
    pWork = (R217_WORK*)mem_calloc(sizeof(R217_WORK), NULL, 0, true, 13, 16);
    RSF_ON(pG->room_no, RSF_TARGET_HIT);
    RSF_ON(pG->room_no, RSF_TARGET_HIT + 1);
    for (u32 i = 0; i < TARGET_MAX; i++) {
        if (!RSF_CK(pG->room_no, i + RSF_TARGET_HIT)) {
            pWork->hit[i] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(i + TARGET_OBJ)->pos,
                                     &SmdGetObjPtr(i + TARGET_OBJ)->ang, 0);
            YarareInitCube(pWork->hit[i], 0.0f, target_y, target_z, target_w, target_h, target_d, 0, 1);
        } else {
            SmdGetObjPtr(i + TARGET_OBJ)->be_flag &= ~BE_TRANS;
        }
    }
    for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
        PSVECScale(&((cObjScr*)SmdGetObjPtr(turn_obj[i]))->rotate.speed, &pWork->speed[i], 1.0f);
    }
    if (!SCF_CK(SCENARIO_FLAG_21)) {
        for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
            SmdGetObjPtr(turn_obj[i])->be_flag &= ~BE_MOVE;
        }
        SeAtSetOnOff(0, 0);
        SeAtSetOnOff(1, 0);
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)startEvent, NULL, 1);
        EmReadSearch(0x11, NULL, 0);
    } else {
        EmReadSearch(0x11, NULL, 0);
        SmdGetObjPtr(0x88)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x88)->parts->ang.x = 1.6f;
        SceAtSetEnable(5, false);
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)areaTask, NULL, 1);
        for (u32 i = 0; i < 3; i++) {
            pWork->em[i].setEm(em_list_tbl[i], -1, false, true, true);
        }
    }
    if (!SCF_CK(SCENARIO_FLAG_21)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)lookTask, NULL, 1);
    } else {
        SmdGetObjPtr(0x26)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x26)->pos.y = 6790.0f;
    }
}

void R217Main()
{
    if (SCF_CK(SCENARIO_FLAG_21) && !RSF_CK(pG->room_no, RSF_SECOND_EM_SET) && Flg_ck(pG->loop_flag, 0)) {
        RSF_ON(pG->room_no, RSF_SECOND_EM_SET);
        SceExec(SCE_TASK_ANY, (void*)secondTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    int count = 0;
    for (u32 i = 0; i < TARGET_MAX; i++) {
        if (!RSF_CK(pG->room_no, i + RSF_TARGET_HIT)) {
            if (pWork->hit[i]->ckStatus() == 1 || DebugTrg(1)) {
                RSF_ON(pG->room_no, i + RSF_TARGET_HIT);
                Vec ang = pWork->hit[i]->ang;
                ang.y += PI / 2;
                SndCall(6, 4, &pWork->hit[i]->pos, 0, 0, NULL);
                EstSet(NULL, 0xFFFFFFFF, &pWork->hit[i]->pos, &ang, 1, 0, 0, 0, NULL, NULL);
                SmdGetObjPtr(i + TARGET_OBJ)->be_flag &= ~BE_TRANS;
            }
        } else {
            count++;
        }
    }
    if (count == TARGET_MAX) {
        RSF_ON(pG->room_no, RSF_ALL_TARGETS_HIT);
    }
    if (SCF_CK(SCENARIO_FLAG_21)) {
        if (!RMF_CK(0) && pWork->em[0].ckFindPL()) {
            pWork->em[0].setFlag(1);
        }
        pWork->find_wait--;
        if (pWork->find_wait <= 0) {
            pWork->find_wait = 360;
            pWork->em[0].setFlag(1);
            pWork->em[1].setFlag(1);
            pWork->em[2].setFlag(1);
        }
        int damage = 0;
        cEm* em = pWork->em[0].getPtr();
        if (em && em->dmg_info.isDamage()) {
            if (pWork->fire_count0) {
                damage = 1;
            }
        }
        if (pWork->em[0].ckBowgunFire() == 1 || damage) {
            if (fabsf(pPL->pos.y - pWork->em[0].getPosY()) < 1000.0f) {
                pWork->fire_count0++;
                if (pWork->fire_count0 >= 2) {
                    pWork->fire_count0 = 0;
                    pWork->em[0].setGoto(&goto_pos0[pWork->goto_no0], 1);
                    if (pWork->goto_no0 < 3) {
                        pWork->goto_no0++;
                    } else {
                        pWork->goto_no0 = 1;
                    }
                }
            }
        }
        if (fabsf(pPL->pos.y - pWork->em[1].getPosY()) < 1000.0f) {
            pWork->wait1--;
            if (pWork->wait1 < 0) {
                if (pWork->goto_no1 == 0) {
                    pWork->goto_no1 = 1;
                    pWork->em[1].setGoto(&goto_pos1[0], 12);
                    pWork->wait1 = 240;
                } else if (pWork->goto_no1 == 1) {
                    pWork->goto_no1 = 0;
                    pWork->em[1].setGoto(&goto_pos1[1], 12);
                    pWork->wait1 = 240;
                }
            }
        }
        em = pWork->em[2].getPtr();
        if (em && em->dmg_info.isDamage()) {
            if (pWork->fire_count2) {
                damage = 1;
            }
        }
        if (pWork->em[1].ckBowgunFire() == 1 || damage) {
            if (fabsf(pPL->pos.y - pWork->em[2].getPosY()) < 1000.0f) {
                pWork->fire_count2++;
                if (pWork->fire_count2 >= 3) {
                    pWork->fire_count2 = 0;
                    pWork->em[2].setGoto(&goto_pos1[pWork->goto_no2], 12);
                    if (pWork->goto_no2 < 3) {
                        pWork->goto_no2++;
                    } else {
                        pWork->goto_no2 = 1;
                    }
                }
            }
        }
    }
    if (RSF_CK(pG->room_no, RSF_SECOND_EM_SET) && (u32)SceCountEmAlive(0x10, 0x20) < 5) {
        if (!RMF_CK(RMF_EM_SENT)) {
            RMF_ON(RMF_EM_SENT);
            Vec pos = { -5674.0f, 0.0f, -8930.0f };
            pWork->em[8].setGoto(&pos, 1);
            pWork->em[9].setGoto(&pPL->pos, 1);
        }
    }
    if (Flg_ck(pG->loop_flag, 1)) {
        SmdSetTrans(0x52, 0);
        SmdSetTrans(0x53, 0);
        SmdSetTrans(0x54, 0);
        SmdSetTrans(0x56, 0);
        SmdSetTrans(0x57, 0);
        SmdSetTrans(0x58, 0);
        SmdSetTrans(0x59, 0);
        SmdSetTrans(0x5A, 0);
        SmdSetTrans(0x5C, 0);
        SmdSetTrans(0x5D, 0);
        SmdSetTrans(0x5E, 0);
        SmdSetTrans(0x60, 0);
        SmdSetTrans(0x61, 0);
        SmdSetTrans(0x6C, 0);
        SmdSetTrans(0x6D, 0);
        SmdSetTrans(0x72, 0);
        SmdSetTrans(0x73, 0);
        SmdSetTrans(0x2B, 0);
        SmdSetTrans(0x32, 0);
        SmdSetTrans(0x37, 0);
        SmdSetTrans(0x38, 0);
        SmdSetTrans(0x3A, 0);
        SmdSetTrans(0x44, 0);
        SmdSetTrans(0x4D, 0);
    } else {
        SmdSetTrans(0x52, 1);
        SmdSetTrans(0x53, 1);
        SmdSetTrans(0x54, 1);
        SmdSetTrans(0x56, 1);
        SmdSetTrans(0x57, 1);
        SmdSetTrans(0x58, 1);
        SmdSetTrans(0x59, 1);
        SmdSetTrans(0x5A, 1);
        SmdSetTrans(0x5C, 1);
        SmdSetTrans(0x5D, 1);
        SmdSetTrans(0x5E, 1);
        SmdSetTrans(0x60, 1);
        SmdSetTrans(0x61, 1);
        SmdSetTrans(0x6C, 1);
        SmdSetTrans(0x6D, 1);
        SmdSetTrans(0x72, 1);
        SmdSetTrans(0x73, 1);
        SmdSetTrans(0x2B, 1);
        SmdSetTrans(0x32, 1);
        SmdSetTrans(0x37, 1);
        SmdSetTrans(0x38, 1);
        SmdSetTrans(0x3A, 1);
        SmdSetTrans(0x44, 1);
        SmdSetTrans(0x4D, 1);
    }
}

/* More enemies when the player comes back down */
static void secondTask()
{
    SndCall(6, 6, NULL, 0, 0, NULL);
    SceSleep(30);
    SndCall(6, 7, NULL, 0, 0, NULL);
    SceEventStart(true);
    for (u32 i = 3; i < 8; i++) {
        pWork->em[i].setEm(em_list_tbl[i], -1, false, true, true);
        pWork->em[i].setFlag(1);
        pWork->em[i].setNoSuspend(true);
    }
    for (u32 i = 8; i < 10; i++) {
        pWork->em[i].setEm(em_list_tbl[i], -1, false, true, true);
        pWork->em[i].setNoSuspend(true);
    }
    pWork->em[3].setGoto(&pPL->pos, 8);
    Vec pos = { -5674.0f, 0.0f, -8930.0f };
    CamCtrl.CutCall(4);
    SceSleep(30);
    pWork->em[7].setGoto(&pos, 1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(9);
    for (u32 i = 0; i < 20; i++) {
        pWork->em[8].setAng(0.0f, 2.99f, 0.0f);
        SceSleep(1);
    }
    STA_OFF(STATUS_FLAG_23);
    pPL->dmg_info.set(0, 0x80);
    for (u32 i = 8; i < 10; i++) {
        pWork->em[i].setFlag(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        pWork->em[8].setAng(0.0f, 2.99f, 0.0f);
        SceSleep(1);
    }
    for (u32 i = 3; i < 8; i++) {
        pWork->em[i].setNoSuspend(false);
    }
    for (u32 i = 8; i < 10; i++) {
        pWork->em[i].setNoSuspend(false);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pPL->dmg_info.clear();
    SceExit();
}

static void setEmTask()
{
    for (u32 i = 0; i < 3; i++) {
        pWork->em[i].setEm(em_list_tbl[i], -1, false, true, true);
    }
    SceExit();
}

static void areaTask()
{
    SceExit();
}

static void lookTask()
{
    SceMesSet(2, 0, 1, 100, mesBottom());
    SceExit();
}

/* The door goes up. */
static void openDoor()
{
    CamCtrl.CutCall(10);
    float speed = 0.0f;
    float speed_max = 50.0f;
    pWork->se_id = SndCall(6, 8, &SmdGetObjPtr(0x26)->pos, 0, 0, NULL);
    SmdGetObjPtr(0x26)->be_flag |= BE_MOVE;
    while (SmdGetObjPtr(0x26)->pos.y < 6790.0f) {
        speed += (speed_max - speed) * 0.1f;
        SmdGetObjPtr(0x26)->pos.y += speed;
        SceSleep(1);
    }
    SndCall(6, 9, &SmdGetObjPtr(0x26)->pos, 0, 0, NULL);
    pWork->se_id = 0;
    SceSleep(15);
    SceAtDataReset(1);
}

static void moveTargets(float y)
{
    for (u32 i = TARGET_OBJ; i < TARGET_OBJ + TARGET_MAX; i++) {
        SmdGetObjPtr(i)->be_flag |= BE_MOVE;
        SmdGetObjPtr(i)->pos.y += y;
    }
}

static void startEventEnd()
{
    if (pWork->se_id) {
        SndStop(pWork->se_id, 0);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (SCF_CK(SCENARIO_FLAG_21)) {
        Flg_on(pG->door_flag, 59);
        SmdGetObjPtr(0x26)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x26)->pos.y = 6790.0f;
        SceAtDataReset(1);
        SndSePauseAll(0);
        SeAtSetOnOff(0, 1);
        SeAtSetOnOff(1, 1);
        for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
            PSVECScale(&pWork->speed[i], &((cObjScr*)SmdGetObjPtr(turn_obj[i]))->rotate.speed, 1.0f);
            SmdGetObjPtr(turn_obj[i])->be_flag |= BE_MOVE;
        }
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)setEmTask, NULL, 1);
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)areaTask, NULL, 1);
        SceAtSetEnable(5, false);
        GameSave.save(pSaveData, -1);
        SceSleep(90);
        SndCall(6, 6, NULL, 0, 0, NULL);
        SceSleep(30);
        SndCall(6, 7, NULL, 0, 0, NULL);
    }
    SceExit();
}

/* The player pulls the lever: with a target left the machine only jerks, else it starts and the door opens. */
static void startEvent()
{
    u32 i;
    u32 j;

    SceEventStart(false);
    CamCtrl.CutCall(3);
    float speed = 0.0f;
    SmdGetObjPtr(0x88)->be_flag |= BE_MOVE;
    SndCall(6, 5, NULL, 0, 0, NULL);
    while (!turnLid(SmdGetObjPtr(0x88), &speed, 1.6f, 0.0f, 2)) {
        SceSleep(1);
    }
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (!RSF_CK(pG->room_no, RSF_ALL_TARGETS_HIT)) {
        CamCtrl.CutCall(6);
        SndCall(6, 3, NULL, 0, 0, NULL);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(9);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(4);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(5);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(6);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(3);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(9);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(4);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(6);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceSleep(5);
        SceExec(SCE_TASK_ANY, (void*)jerkTask, NULL, 0, SCE_PRIORITY_2, NULL);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceMesSet(0, 0, 1, 100, mesBottom());
        SmdGetObjPtr(0x88)->parts->ang.x = 0.0f;
    } else {
        SCF_ON(SCENARIO_FLAG_21);
        SceSetEventCancel(true, (void*)startEventEnd, NULL, -1, true);
        CamCtrl.CutCall(7);
        SceSleep(5);
        for (i = 0; i < TURN_OBJ_MAX; i++) {
            PSVECScale(&((cObjScr*)SmdGetObjPtr(turn_obj[i]))->rotate.speed, &turn_speed[i], -1.0f);
            SmdGetObjPtr(turn_obj[i])->be_flag |= BE_MOVE;
        }
        for (j = 0; j <= 10; j++) {
            for (i = 0; i < TURN_OBJ_MAX; i++) {
                Vec* speed = &((cObjScr*)SmdGetObjPtr(turn_obj[i]))->rotate.speed;
                PSVECScale(&turn_speed[i], speed, j * 0.1f);
                SmdGetObjPtr(turn_obj[i])->be_flag |= BE_MOVE;
            }
            SceSleep(1);
        }
        SeAtSetOnOff(0, 1);
        SeAtSetOnOff(1, 1);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(8);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceAtSetEnable(5, false);
        SndSePauseAll(1);
        CamCtrl.CutCall(10);
        systemVISetBlack(1);
        Sofdec.Initialize("movie/r214_ev.sfd", 0);
        SceSleep(1);
        SeAtSndCall(0);
        SeAtSndCall(1);
        openDoor();
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    startEventEnd();
}

/* The machine moves a little and falls back. */
static void jerkTask()
{
    for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
        cObjScr* obj = (cObjScr*)SmdGetObjPtr(turn_obj[i]);
        PSVECScale(&obj->rotate.speed, &obj->rotate.speed, -0.5f);
    }
    for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
        SmdGetObjPtr(turn_obj[i])->be_flag |= BE_MOVE;
    }
    moveTargets(-7.0f);
    SceSleep(1);
    moveTargets(-3.0f);
    SceSleep(1);
    for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
        SmdGetObjPtr(turn_obj[i])->be_flag &= ~BE_MOVE;
    }
    SceSleep(1);
    for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
        SmdGetObjPtr(turn_obj[i])->be_flag |= BE_MOVE;
    }
    for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
        cObjScr* obj = (cObjScr*)SmdGetObjPtr(turn_obj[i]);
        PSVECScale(&obj->rotate.speed, &obj->rotate.speed, -1.0f);
    }
    moveTargets(3.0f);
    SceSleep(1);
    moveTargets(7.0f);
    SceSleep(1);
    for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
        cObjScr* obj = (cObjScr*)SmdGetObjPtr(turn_obj[i]);
        PSVECScale(&obj->rotate.speed, &obj->rotate.speed, 2.0f);
    }
    for (u32 i = 0; i < TURN_OBJ_MAX; i++) {
        SmdGetObjPtr(turn_obj[i])->be_flag &= ~BE_MOVE;
    }
    SceSleep(60);
    SceExit();
}

/* Turns the first part of an object, faster and faster; it springs back once at the end. True when it is there. */
static int turnLid(cObj* obj, float* speed, float end, float start, int)
{
    bool up;

    if (end > start) {
        obj->parts->ang.x += *speed;
        up = true;
    } else {
        obj->parts->ang.x -= *speed;
        up = false;
    }
    if (*speed >= 0.0f) {
        if ((up && obj->parts->ang.x < end) || (!up && obj->parts->ang.x > end)) {
            *speed += lid_accel * 1.85f;
        } else {
            *speed = -lid_accel;
            obj->parts->ang.x = end;
            return 1;
        }
    }
    return 0;
}
