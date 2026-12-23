/* Room 315: the player and Ashley land here after the fall */
#include "flag_rsf.h"
#include "fade_white.h"
#include "noname.h"
#include "cam_ctrl.h"
#include "em.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "model.h"
#include "motion.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R315_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_LOCKER_OPEN = 1,
    RSF_DOOR0_OPEN = 2,
    RSF_DOOR1_OPEN = 3,
};

struct R315_WORK {
};

static R315_WORK* pWork;

static void playerLand(cPlayer* pl);
static void ashleyLand(cSubChar* sub);
static void startEvent();
static void openLocker(int no);
static void setLockerOpen(int no);
static void openDoor(int no);
static void setDoorOpen(int no);

void R315Init()
{
    pWork = (R315_WORK*)mem_calloc(sizeof(R315_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        RSF_ON(pG->room_no, RSF_START_DONE);
        SceExec(SCE_TASK_ANY, (void*)startEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceSetItemEvent(4, 0x83, RSF_LOCKER_OPEN, 4, (void*)openLocker, (void*)setLockerOpen, (void*)0x14, false);
    SceSetItemEvent(3, 0x82, RSF_DOOR1_OPEN, 3, (void*)openDoor, (void*)setDoorOpen, (void*)0x1F, false);
    SceSetItemEvent(2, 0x84, RSF_DOOR0_OPEN, 2, (void*)openDoor, (void*)setDoorOpen, (void*)0x22, false);
}

void R315Main()
{
}

/* How the player gets up after the fall */
static void playerLand(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pPL->setNoSuspend(1);
        MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 32), NULL, 0, 0x201, 0);
        pl->r_no[2]++;
        pl->r_no[3] = 0;
    case 1:
        pl->r_no[3]++;
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
}

static void ashleyLand(cSubChar* sub)
{
    switch (sub->r_no[2]) {
    case 0:
        pSUB->atari_info.off();
        sub->cModel::motionSet(DataAdr(pG->room_data, 33), 0, 0, 1, 0);
        sub->r_no[2] = 1;
    case 1:
    default:
        if (sub->motionMove()) {
            sub->r_no[0] = SUB_R0_CORE;
            sub->r_no[1] = SUB_R1_FOOTWORK;
            sub->r_no[2] = 0;
            sub->r_no[3] = 0;
            pSUB->atari_info.on();
            SubCharCtrl(SCC_MODE_FOLLOW, 0);
        }
        break;
    }
}

static void startEvent()
{
    pPL->setPos(8600.0f, 57.0f, -2276.0f);
    pPL->setAng(0.0f, -1.67f, 0.0f);
    SceSleep(1);
    if (pSUB) {
        pSUB->setPos(7073.0f, 57.0f, -3109.0f);
        pSUB->setAng(0.0f, -0.742f, 0.0f);
        SetSubAux(ashleyLand, NULL);
    }
    SetPlDamage(NULL, playerLand);
    EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 0, NULL, NULL);
    SndStrReq(1, 0xEA, 0x80000003, 0, 0, 0.0f);
    pPL->setNoSuspend(1);
    if (pSUB) {
        pSUB->setNoSuspend(1);
    }
    SceEventStart(true);
    CamCtrl.CutCall(1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    SceExit();
}

static void openLocker(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, false, 0x18, no, -1, -1);
}

static void setLockerOpen(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, true, -1, no, -1, -1);
    SceExit();
}

static void openDoor(int no)
{
    SmdGetObjPtr(no)->be_flag |= BE_MOVE;
    SndCall(6, 0x1B, NULL, 0, 0, NULL);
    float speed = 800.0f / 30.0f;
    if (no == 0x1F) {
        speed = -800.0f / 30.0f;
    }
    for (u32 i = 0; i < 30; i++) {
        SmdGetObjPtr(no)->pos.x -= speed;
        SceSleep(1);
    }
}

static void setDoorOpen(int no)
{
    SmdGetObjPtr(no)->be_flag |= BE_MOVE;
    float speed = 800.0f / 30.0f;
    if (no == 0x1F) {
        speed = -800.0f / 30.0f;
    }
    for (u32 i = 0; i < 30; i++) {
        SmdGetObjPtr(no)->pos.x -= speed;
    }
    SceExit();
}
