/* Room 411: with Ada: the door that opens when the first of the enemies is dead */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "global.h"
#include "main_mem.h"
#include "player.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "st4.h"

/* What the game remembers of this room. */
enum R411_SAVE_FLAG {
    RSF_EM_SEEN = 0,
    RSF_TWO_EM_SET = 1,
    RSF_LAST_EM_SET = 2,
    RSF_DOOR_OPEN = 3,               /* nothing sets it; waitEnemies switches it off where the door opens */
};

struct R411_WORK {
    u8 field_0x00[0x4]; /* 0x00: not used */
};

static R411_WORK* pWork;

static void waitEnemies();
static void lockDoor();
static void endEnemyEvent();
static void enemyEvent();
static void setTwoEnemies();
static void setLastEnemies();

void R411Init()
{
    pWork = (R411_WORK*)mem_calloc(sizeof(R411_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_EM_SEEN)) {
        lockDoor();
        SceAtDataSet_exec(0xF, SCE_LEVEL_ANY, 0, (void*)enemyEvent, NULL, 1);
    } else if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        lockDoor();
        SceExec(SCE_TASK_ANY, (void*)waitEnemies, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceAtSetEnable(0xF, false);
    }
    if (!RSF_CK(pG->room_no, RSF_TWO_EM_SET)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)setTwoEnemies, NULL, 1);
    }
    EmReadSearch(GetEmIdFromList(0xE1) & 0xFF, NULL, 0);
}

void R411Main()
{
}

/* The door opens when the first of the enemies is dead. */
static void waitEnemies()
{
    SceSleep(1);
    cEm* em = GetEmPtrFromList(0xC8);
    if (IsValidAdr(em) && em->isAlive()) {
        EmMgr.destroy(em);
    }
    em = GetEmPtrFromList(0xC9);
    if (IsValidAdr(em) && em->isAlive()) {
        EmMgr.destroy(em);
    }

    cEmWrap leader;
    leader.setEm(0xE1, -1, false, true, true);
    while (leader.isActive()) {
        SceSleep(1);
    }

    cEmWrap next;
    next.setEm(0xCD, -1, true, true, true);
    RSF_OFF(pG->room_no, RSF_DOOR_OPEN);
    Flg_on(pG->door_flag, 126);
    SceAtSetEnable(0xF, false);

    cEmDoor* door;
    if (getRoomEtcDoor(1, &door, 1)) {
        door->setNormal();
    }
    SceExec(SCE_TASK_ANY, (void*)setLastEnemies, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void lockDoor()
{
    cEmDoor* door;

    if (getRoomEtcDoor(1, &door, 1)) {
        door->setCloseLock();
    }
    SceAtSetEnable(0xF, true);
}

/* Also when the player skips the scene. */
static void endEnemyEvent()
{
    cEmWrap em0;
    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    cEmWrap em4;

    em0.setEm(0xE1, -1, false, true, true);
    em1.setEm(0xE2, -1, false, true, true);
    em2.setEm(0xE3, -1, false, true, true);
    em3.setEm(0xE4, -1, false, true, true);
    em4.setEm(0xE5, -1, false, true, true);
    em0.setNoSuspend(false);
    em1.setNoSuspend(false);
    em2.setNoSuspend(false);
    em3.setNoSuspend(false);
    em4.setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Five enemies come in while the camera flies. */
static void enemyEvent()
{
    SceUpCut(0, -1, 0, UP_CUT_ATTR_NONE);
    RSF_ON(pG->room_no, RSF_EM_SEEN);

    cEmWrap em0;
    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    cEmWrap em4;
    em0.setEm(0xE1, -1, false, true, true);
    em1.setEm(0xE2, -1, false, true, true);
    em2.setEm(0xE3, -1, false, true, true);
    em3.setEm(0xE4, -1, false, true, true);
    em4.setEm(0xE5, -1, false, true, true);
    SceAtDataReset(0xF);
    SceExec(SCE_TASK_ANY, (void*)waitEnemies, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventStart(false);
    em0.setNoSuspend(true);
    em1.setNoSuspend(true);
    em2.setNoSuspend(true);
    em3.setNoSuspend(true);
    em4.setNoSuspend(true);

    Vec pos;
    SceAtGetCenterPos(pos, 0xB);
    em1.setGoto(&pos, 1);
    SceAtGetCenterPos(pos, 0xC);
    em2.setGoto(&pos, 1);
    SceAtGetCenterPos(pos, 0xD);
    em3.setGoto(&pos, 1);
    SceAtGetCenterPos(pos, 0xE);
    em4.setGoto(&pos, 1);
    SceAtGetCenterPos(pos, 0xA);
    em0.setGoto(&pos, 1);
    SceSetEventCancel(true, (void*)endEnemyEvent, NULL, -1, true);
    CamCtrl.CutCall(2);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endEnemyEvent();
}

static void setTwoEnemies()
{
    RSF_ON(pG->room_no, RSF_TWO_EM_SET);
    u32 num = SceCountEmAlive(GetEmIdFromList(0xE1), -1);
    if (num < 8) {
        cEmWrap em0;
        cEmWrap em1;
        em0.setEm(0xD6, -1, false, true, true);
        em1.setEm(0xD7, -1, false, true, true);
        em0.setGoto(&pPL->pos, 0xB);
        em1.setGoto(&pPL->pos, 0xB);
    }
    SceExit();
}

/* Two more come when fewer than ten are left. */
static void setLastEnemies()
{
    while (!RSF_CK(pG->room_no, RSF_EM_SEEN)) {
        SceSleep(1);
    }
    SceSleep(15);
    int id = GetEmIdFromList(0xE1);
    u32 num;
    while ((num = SceCountEmAlive(id, -1)) >= 10) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_LAST_EM_SET);
    setEm(0xD9, -1, false, true, true);
    setEm(0xDA, -1, false, true, true);
    SceExit();
}
