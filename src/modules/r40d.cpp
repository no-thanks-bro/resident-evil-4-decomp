/* Room 40d: with Ada: the item whose taking shuts the doors, and the switch that opens them */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_barred.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R40D_SAVE_FLAG {
    RSF_DOORS_SHUT = 0,              /* the item is taken */
    RSF_DOORS_OPEN = 1,              /* again, by the switch */
    RSF_OPEN_EM_SET = 2,             /* setEnemiesOpen */
    RSF_CLOSE_EM_SET = 3,            /* setEnemiesClose */
    RSF_AMBUSH_DONE = 4,
    RSF_ROOM_LEFT = 5,
    RSF_LID_OPEN = 6,
};

struct R40D_WORK {
    cEmBarred* door[2];              /* 0x00 */
    int lamp_kind[2];                /* 0x08: the light at each door */
    int spark_kind;                  /* 0x10 */
    SCE_TASK* se_task;               /* 0x14 */
};

static R40D_WORK* pWork;

static void moveLid(int no, bool opened);
static void setLidOpen(int no);
static void openLid(int no);
static void leaveRoom();
static void lookItem();
static void setEnemiesOpen();
static void setEnemiesClose();
static void ambushTask();
static void openDoorsEnd();
static void useSwitch();
static void switchSeTask();
static void setLamp(int no, int open);
static void closeDoorsEnd();
static void closeDoors();

void R40dInit()
{
    pWork = (R40D_WORK*)mem_calloc(sizeof(R40D_WORK), NULL, 0, true, 13, 16);
    pWork->se_task = NULL;
    getRoomEtcBarred(0, &pWork->door[0], 1);
    getRoomEtcBarred(1, &pWork->door[1], 1);
    pWork->lamp_kind[0] = EspPullCoreKind();
    pWork->lamp_kind[1] = EspPullCoreKind();
    pWork->spark_kind = EspPullCoreKind();
    if (!RSF_CK(pG->room_no, RSF_DOORS_SHUT)) {
        setLamp(0, 1);
        setLamp(1, 1);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)useSwitch, NULL, 1);
        SceAtSetEnable(3, false);
        SceAtSetEnable(4, false);
    } else {
        if (!RSF_CK(pG->room_no, RSF_ROOM_LEFT)) {
            SceAtSetDoorFunc(1, (void*)leaveRoom, NULL);
        }
        if (!RSF_CK(pG->room_no, RSF_DOORS_OPEN)) {
            setLamp(0, 0);
            setLamp(1, 0);
            SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)useSwitch, NULL, 1);
            if (pWork->door[0]) {
                pWork->door[0]->setLockMode(1);
            }
            if (pWork->door[1]) {
                pWork->door[1]->setLockMode(1);
            }
            pWork->se_task = SceExec(SCE_TASK_ANY, (void*)switchSeTask, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            setLamp(0, 1);
            setLamp(1, 1);
            SceAtSetEnable(3, false);
            SceAtSetEnable(4, false);
            if (!RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
                SceExec(SCE_TASK_ANY, (void*)ambushTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
    }
    if (!Flg_ck(pG->item_flag, 35)) {
        SceAtSetEnable(0x81, true);
        cModel* item = SceAtItemModelPtr(0x81);
        if (item) {
            item->setNoSuspend(1);
        }
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)lookItem, NULL, 1);
    }
    SceSetItemEvent(8, 0x83, RSF_LID_OPEN, -1, (void*)openLid, (void*)setLidOpen, (void*)1, false);
}

void R40dMain()
{
}

static void moveLid(int no, bool opened)
{
    switch (no) {
    case 1:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, opened, 0x18, 0x30, -1, -1);
        break;
    }
}

static void setLidOpen(int no)
{
    moveLid(no, true);
    SceExit();
}

static void openLid(int no)
{
    moveLid(no, false);
}

/* When the player goes out, others wait here for him. */
static void leaveRoom()
{
    RSF_ON(pG->room_no, RSF_ROOM_LEFT);
    SceDestroyEm(0x10, 0x20);
    EmListSetAlive(0x89, true);
    EmListSetAlive(0x8A, true);
    EmListSetAlive(0x8B, true);
}

/* Shows the item from near before the player takes it; then the doors close. */
static void lookItem()
{
    SceEventStart(false);
    LightMgr.onKind(0x7F);
    cModel* item = SceAtItemModelPtr(0x81);
    if (item) {
        item->setNoSuspend(1);
    }
    CamCtrl.CutCall(9);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceAtExecute(0x81);
    SceSleep(1);
    if (SceAtItemFlgCk(0x81) == 1) {
        SceAtSetEnable(7, false);
        SceExec(SCE_TASK_ANY, (void*)closeDoors, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void setEnemiesOpen()
{
    if (!RSF_CK(pG->room_no, RSF_OPEN_EM_SET)) {
        RSF_ON(pG->room_no, RSF_OPEN_EM_SET);
        int num = SceCountEmAliveGanado();
        if (num <= 10) {
            setEm(0x95, -1, true, true, true);
            if (num <= 9) {
                setEm(0x96, -1, true, true, true);
            }
            if (num <= 8) {
                setEm(0x97, -1, true, true, true);
            }
            if (num <= 7) {
                setEm(0x98, -1, true, true, true);
            }
        }
    }
}

static void setEnemiesClose()
{
    if (!RSF_CK(pG->room_no, RSF_CLOSE_EM_SET)) {
        RSF_ON(pG->room_no, RSF_CLOSE_EM_SET);
        int num = SceCountEmAliveGanado();
        if (num <= 10) {
            setEm(0x9A, -1, true, true, true);
            if (num <= 9) {
                setEm(0x9B, -1, true, true, true);
            }
            if (num <= 8) {
                setEm(0x9C, -1, true, true, true);
            }
        }
    }
}

/* Up to three wait behind the doors until the player reaches place 5. */
static void ambushTask()
{
    cEmWrap em1;
    cEmWrap em2;
    cEmWrap em3;
    static int num = SceCountEmAliveGanado();

    if (num <= 10) {
        em1.setEm(0x92, -1, true, true, true);
    }
    if (num <= 9) {
        em2.setEm(0x91, -1, true, true, true);
    }
    if (num <= 8) {
        em3.setEm(0x90, -1, true, true, true);
    }
    while (SceAtHitCheck(5) != 1) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_AMBUSH_DONE);
    if (num <= 10) {
        em1.setCharacter(0);
    }
    if (num <= 9) {
        em2.setCharacter(0);
    }
    if (num <= 8) {
        em3.setCharacter(0);
    }
    if (num <= 10) {
        pG->em_list[0x92].character = 0;
    }
    if (num <= 9) {
        pG->em_list[0x91].character = 0;
    }
    if (num <= 8) {
        pG->em_list[0x90].character = 0;
    }
    SceExit();
}

static void openDoorsEnd()
{
    setLamp(0, 1);
    setLamp(1, 1);
    Flg_on(pG->door_flag, 127);
    Flg_on(pG->door_flag, 128);
    CamCtrl.Comeback(0);
    if (pWork->se_task) {
        SceKill(pWork->se_task);
    }
    SceEventEnd(0);
    setEnemiesOpen();
    SceExec(SCE_TASK_ANY, (void*)ambushTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The switch: opens the two doors again. */
static void useSwitch()
{
    if (!RSF_CK(pG->room_no, RSF_DOORS_SHUT)) {
        SceMesSet(2, 0, 1, 100, mesBottom());
        SceExit();
    }
    SceMesSet(0, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }
    SndCall(6, 7, NULL, 0, 0, NULL);
    SceAtSetEnable(2, false);
    RSF_ON(pG->room_no, RSF_DOORS_OPEN);
    SceAtSetEnable(3, false);
    SceAtSetEnable(4, false);
    if (pWork->door[0]) {
        pWork->door[0]->setLockMode(0);
    }
    if (pWork->door[1]) {
        pWork->door[1]->setLockMode(0);
    }
    SceSetEventCancel(true, (void*)openDoorsEnd, NULL, -1, true);
    SceEventStart(true);
    CamCtrl.CutCall(6);
    SceSleep(15);
    SndCall(6, 6, NULL, 0, 0, NULL);
    setLamp(0, 1);
    SceSleep(10);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(7);
    SceSleep(15);
    SndCall(6, 6, NULL, 0, 0, NULL);
    setLamp(1, 1);
    SceSleep(10);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openDoorsEnd();
}

/* The switch is heard as long as the doors are locked. */
static void switchSeTask()
{
    SceSleep(1);
    Vec pos = { -5257.0f, 1000.0f, -2704.0f };
    for (;;) {
        SndCall(6, 9, &pos, 0, 0, NULL);
        SceSleep(30);
    }
}

static void setLamp(int no, int open)
{
    int kind;
    int open_est;
    int close_est;

    switch (no) {
    case 0:
    default:
        kind = pWork->lamp_kind[0];
        open_est = 3;
        close_est = 1;
        break;
    case 1:
        kind = pWork->lamp_kind[1];
        open_est = 4;
        close_est = 2;
        break;
    }
    EffectEspDelete(0, kind, NULL, NULL);
    EffectEspgenDelete(0, kind, NULL);
    EffectEfmDelete(0, kind, NULL);
    EffectEspDelete(0, pWork->spark_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->spark_kind, NULL);
    EffectEfmDelete(0, pWork->spark_kind, NULL);
    if (open == 1) {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, open_est, 1, kind, NULL, NULL);
    } else {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, close_est, 1, kind, NULL, NULL);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 5, 1, pWork->spark_kind, NULL, NULL);
    }
}

static void closeDoorsEnd()
{
    setLamp(0, 0);
    setLamp(1, 0);
    Flg_off(pG->door_flag, 127);
    Flg_off(pG->door_flag, 128);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    setEnemiesClose();
    pWork->se_task = SceExec(SCE_TASK_ANY, (void*)switchSeTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void closeDoors()
{
    RSF_ON(pG->room_no, RSF_DOORS_SHUT);
    SceAtSetDoorFunc(1, (void*)leaveRoom, NULL);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)useSwitch, NULL, 1);
    SceAtSetEnable(3, true);
    SceAtSetEnable(4, true);
    if (pWork->door[0]) {
        pWork->door[0]->setLockMode(1);
        pWork->door[0]->setClosed();
    }
    if (pWork->door[1]) {
        pWork->door[1]->setLockMode(1);
        pWork->door[1]->setClosed();
    }
    SceSetEventCancel(true, (void*)closeDoorsEnd, NULL, -1, true);
    SceEventStart(true);
    CamCtrl.CutCall(6);
    SceSleep(15);
    SndCall(6, 6, NULL, 0, 0, NULL);
    setLamp(0, 0);
    SceSleep(10);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(7);
    SceSleep(15);
    SndCall(6, 6, NULL, 0, 0, NULL);
    setLamp(1, 0);
    SceSleep(10);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    closeDoorsEnd();
}
