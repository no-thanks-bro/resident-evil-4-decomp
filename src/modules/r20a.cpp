/* Room 20a: the wall that Ashley is lifted over to open the door from the other side */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "em_door.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "motion.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R20A_SAVE_FLAG {
    RSF_DOOR_OPEN = 0,
    RSF_BOX_OPEN_0 = 2,
    RSF_BOX_OPEN_1 = 3,
    RSF_BOX_OPEN_2 = 4,
    RSF_BOX_OPEN_3 = 5,
    RSF_BOX_OPEN_4 = 6
};

struct R20A_WORK {
    cEmDoor* door;                   /* 0x00 */
    u8 field_0x04[0x8];              /* 0x04 */
    /* size 0xC */
};

static R20A_WORK* pWork;

static void doorEvent();
static void doorEventEnd();
static void doorButton();
static void doorLook();
static void openBox(int no);
static void setOpenedBox(int no);
static void doorLockTask();

void R20aInit()
{
    pWork = (R20A_WORK*)mem_calloc(sizeof(R20A_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        if (getRoomEtcDoor(0x11, &pWork->door, 1) == 0) {
            pWork->door = NULL;
        } else {
            pWork->door->setCloseLock();
            SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)doorLook, NULL, 1);
        }
    } else {
        SceAtSetEnable(2, false);
        SceAtSetEnable(5, false);
    }
    SceExec(SCE_TASK_ANY, (void*)doorLockTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSetItemEvent(7, 0x88, RSF_BOX_OPEN_0, 9, (void*)openBox, (void*)setOpenedBox, (void*)0x21, false);
    SceSetItemEvent(8, 0x90, RSF_BOX_OPEN_1, 0xA, (void*)openBox, (void*)setOpenedBox, (void*)0x23, false);
    SceSetItemEvent(0xC, 0x8A, RSF_BOX_OPEN_2, 0xB, (void*)openBox, (void*)setOpenedBox, (void*)0x26, false);
    SceSetItemEvent(0xB, 0x80, RSF_BOX_OPEN_3, 0xC, (void*)openBox, (void*)setOpenedBox, (void*)0x27, false);
    SceSetItemEvent(0xE, 0x91, RSF_BOX_OPEN_4, 0xD, (void*)openBox, (void*)setOpenedBox, (void*)0x2A, false);
    if (!SCF_CK(SCENARIO_FLAG_23)) {
        SceAtSetEnable(0xD, false);
    } else {
        SceAtSetEnable(0, false);
        SceAtSetEnable(0xD, true);
        SceAtSetActColor(0xD, SCEAT_ACT_COL_GREEN);
    }
}

void R20aMain()
{
}

/* Ashley is lifted over the wall and opens the door from the other side. */
static void doorEvent()
{
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    SceAtSetEnable(5, false);
    SceSleep(1);
    SceEventStart(false);
    SceSetEventCancel(true, (void*)doorEventEnd, NULL, -1, true);
    SubCharCtrl(SCC_MODE_EVENT, 0);
    SndStrReq(1, 0x27, 0x80000003, 0, 0, 0.0f);
    pPL->setNoSuspend(1);
    pSUB->setNoSuspend(1);

    Vec pos = { -31900.0f, 1977.0f, -58620.0f };
    Vec pl_ofs = { 0.0f, 0.0f, -662.5f };
    Vec sub_ofs = { 100.49f, 0.0f, -474.38f };
    Vec ang = { 0.0f, -PI, 0.0f };
    Vec pl_pos;
    Vec sub_pos;
    Mtx mtx;
    low_RotMatrix(mtx, ang);
    TransMatrix(mtx, pos);
    PSMTXMultVec(mtx, &pl_ofs, &pl_pos);
    setPosAng(pPL, pl_pos, PI);
    low_RotMatrix(mtx, pPL->ang);
    TransMatrix(mtx, pl_pos);
    PSMTXMultVec(mtx, &sub_ofs, &sub_pos);
    setPosAng(pSUB, sub_pos, pPL->ang);
    pSUB->be_flag |= BE_CLOTH_RESET;
    pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 10, 0, 1, 0);
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 32), 10, 0, 1, 0);

    int time = 0;
    while (MotionGetState(pPL) != 4) {
        if (pG->sub_costume == 2) {
            if (time == 21) {
                SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (time == 42) {
                SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (time == 62) {
                SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (time == 162) {
                SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (time == 191) {
                SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (time == 236) {
                SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (time == 254) {
                SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
            }
            time++;
        }
        SceSleep(1);
    }
    for (int i = 0; i < 30; i++) {
        if (pG->sub_costume == 2) {
            if (time == 326) {
                SndCall(8, 0x43, &pPL->pos, pSUB->id, 0, NULL);
            }
            time++;
        }
        SceSleep(1);
    }
    RoomSeCall(2, NULL, 0, 0, NULL);
    SceSleep(30);
    CamCtrl.Comeback(0);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    doorEventEnd();
}

static void doorEventEnd()
{
    Vec pos = { -31142.0f, 1977.0f, -62155.0f };

    pPL->setNoSuspend(0);
    pSUB->setNoSuspend(0);
    setPosAng(pSUB, pos, pPL->ang);
    SubCharCtrl(SCC_MODE_WAIT, 0);
    SceEventEnd(0);
    if (pWork->door) {
        pWork->door->setNormal();
    }
    Flg_on(pG->door_flag, 79);
    SceAtSetEnable(2, false);
    SceExit();
}

/* Offers the button when Ashley is near. */
static void doorButton()
{
    if (PSVECSquareDistance(&pPL->pos, &pSUB->pos) < 25000000.0f) {
        ActBtn.set(ACTION_TYPE_PIGGYBACK, SCE_PRIORITY_5, (void*)doorEvent, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_TASK, NULL);
    }
    SceExit();
}

static void doorLook()
{
    SceUpCut(0, 6, 3, UP_CUT_ATTR_NONE);
    if (STA_CK(STATUS_FLAG_65)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)doorButton, NULL, 1);
    }
    SceExit();
}

static void openBox(int no)
{
    switch (no) {
    case 0x21:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, false, 0x5B, no, -1, -1);
        break;
    case 0x23:
    case 0x26:
    case 0x27:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, false, 0x5B, no, -1, -1);
        break;
    case 0x2A:
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, false, 0x1B, no, -1, -1);
        break;
    }
}

static void setOpenedBox(int no)
{
    switch (no) {
    case 0x21:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, true, 0x5B, no, -1, -1);
        break;
    case 0x23:
    case 0x26:
    case 0x27:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, true, 0x5B, no, -1, -1);
        break;
    case 0x2A:
        OpenBoxMain(OPEN_BOX_SLIDE_X_PLUS, true, 0x1B, no, -1, -1);
        break;
    }
    SceExit();
}

/* Remembers when the player has opened the lock of the other door. */
static void doorLockTask()
{
    cEmDoor* door;

    if (getRoomEtcDoor(0xB, &door, 1)) {
        door->setLock(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), 0, 0);
    }
    if (door) {
        while (door->ckLock()) {
            SceSleep(1);
        }
        Flg_on(pG->door_flag, 76);
    }
    SceExit();
}
