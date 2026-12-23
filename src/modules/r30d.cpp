/* Room 30d: the two cranks that Leon and Ashley turn together, and the heavy door */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "em_barred.h"
#include "em_switch.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "libc.h"
#include "main_mem.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R30D_SAVE_FLAG {
    RSF_BOX0_OPEN = 0,
    RSF_BOX1_OPEN = 1,
    RSF_DOOR_LIFTED = 3,             /* a little: enough for Ashley */
    RSF_DOOR_OPEN = 4,
    RSF_BOX2_OPEN = 5,
};

/* What holds until the player leaves. */
enum R30D_ROOM_FLAG {
    RMF_ASHLEY_THROUGH = 1,          /* she has crept under the door */
    RMF_DOOR_LOOKED = 2,             /* the first time the player only looks at it */
    RMF_LAMPS_ON = 3,                /* all lamps are on: both must turn now */
};

#define CRANK_NUM 2
#define CRANK_LAMP_NUM 4

enum CRANK_MODE { CRANK_WAIT, CRANK_OK, CRANK_MISS };

/* Leon and Ashley turn the two cranks at the same time. */
struct R30D_CRANK {
    int mode;                        /* 0x00: CRANK_MODE */
    int step;                        /* 0x04 */
    int active;                      /* 0x08 */
    int lamp;                        /* 0x0C: how many lamps are still to come */
    int count;                       /* 0x10: until the next lamp */
};

struct R30D_WORK {
    int switch_time[2];              /* 0x00: until a switch goes back */
    R30D_CRANK crank;                /* 0x08 */
    cObj* crank_obj[CRANK_NUM];      /* 0x1C */
    cEmWrap em[2];                   /* 0x24 */
    SCE_TASK* lamp_task;             /* 0x3C */
};

static R30D_WORK* pWork;

/* The effects of the lamps, the last one first */
int estIdTbl[CRANK_LAMP_NUM] = { 4, 3, 2, 1 };

static void setOpenedBox(int no);
static void openBox(int no);
static void liftDoor();
static void endLiftDoor();
static void ashleyTask();
static void lookGate();
static void crankTask();
static void lampTask();
static void crankMove(cSubChar* sub);
static void crawlMove(cSubChar* sub);
static void bgmTask();

inline void setCrankMotion(int no)
{
    for (int i = 0; i < CRANK_NUM; i++) {
        cObj* obj = pWork->crank_obj[i];
        if (obj) {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, no), NULL, 0, 1, 0);
        }
    }
}

inline void setLampEffects()
{
    for (int i = 0; i < CRANK_LAMP_NUM; i++) {
        EstSet(NULL, -1, NULL, NULL, 1, estIdTbl[i], 1, 2, NULL, NULL);
    }
}

void R30dInit()
{
    cEmSwitch* sw;
    cEmSwitch* sw2;
    cEmBarred* door;

    pWork = (R30D_WORK*)mem_calloc(sizeof(R30D_WORK), NULL, 0, true, 13, 16);
    SCF_ON(SCENARIO_FLAG_35);
    getRoomEtcSwitch(8, &sw, 1);
    getRoomEtcSwitch(9, &sw2, 1);
    getRoomEtcBarred(12, &door, 1);
    if (sw && sw2 && door) {
        sw->setBarred(door);
        sw->setConnectSwitch(sw2);
        sw2->setBarred(door);
        sw2->setConnectSwitch(sw);
        sw->setClosed();
        sw2->setClosed();
        door->setClosed();
        door->setUnderCk();
    }
    getRoomEtcSwitch(10, &sw, 1);
    getRoomEtcSwitch(11, &sw2, 1);
    getRoomEtcBarred(13, &door, 1);
    if (sw && sw2 && door) {
        sw->setActButton(false);
        sw2->setActButton(false);
    }
    for (int i = 0; i < 2; i++) {
        pWork->switch_time[i] = 0;
    }
    if (!RSF_CK(pG->room_no, RSF_DOOR_LIFTED)) {
        SceAtDataSet_exec(20, SCE_LEVEL_ANY, 0, (void*)liftDoor, NULL, 1);
    } else {
        cEmBarred* door2;
        getRoomEtcBarred(13, &door2, 1);
        if (door2) {
            door2->setPos(door2->pos.x, 800.0f, door2->pos.z);
        }
    }
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        SceAtDataSet_exec(24, SCE_LEVEL_ANY, 0, (void*)ashleyTask, NULL, 1);
    } else {
        cEmBarred* door2;
        getRoomEtcBarred(13, &door2, 1);
        if (door2) {
            door2->setPos(door2->pos.x, 3300.0f, door2->pos.z);
        }
    }
    if (!Flg_ck(pG->door_flag, 21)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)lookGate, NULL, 1);
        SceAtDataSet_exec(16, SCE_LEVEL_ANY, 0, (void*)crankTask, NULL, 1);
        SceAtDataSet_exec(17, SCE_LEVEL_ANY, 0, (void*)crankTask, NULL, 4);
        EstSet(NULL, -1, NULL, NULL, 1, 5, 1, 3, NULL, NULL);
    } else {
        setLampEffects();
        EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 3, NULL, NULL);
    }
    Vec pos[CRANK_NUM] = { { 10587.31f, 1500.0f, 26627.83f }, { 10587.31f, 1500.0f, 22807.6f } };
    Vec ang[CRANK_NUM] = { { 0.0f, -PI / 2, 0.0f }, { 0.0f, -PI / 2, 0.0f } };
    for (int i = 0; i < CRANK_NUM; i++) {
        pWork->crank_obj[i] =
            SetObjSmd(DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40), pos[i], ang[i], 0x10, true);
        cObj* obj = pWork->crank_obj[i];
        if (obj) {
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 41), NULL, 0, 1, 0);
        }
    }
    SceSetItemEvent(4, 0x80, RSF_BOX0_OPEN, 3, (void*)openBox, (void*)setOpenedBox, (void*)0x80, false);
    SceSetItemEvent(5, 0x81, RSF_BOX1_OPEN, 4, (void*)openBox, (void*)setOpenedBox, (void*)0x81, false);
    SceSetItemEvent(27, 0x87, RSF_BOX2_OPEN, 9, (void*)openBox, (void*)setOpenedBox, (void*)0x87, false);
    if (pG->room_no_old == 0x30F) {
        pWork->em[0].setEm(0x5E, -1, false, true, true);
        pWork->em[0].setAng(0.0f, pWork->em[0].getAngY() + PI, 0.0f);
        pWork->em[1].setEm(0x5C, -1, false, true, true);
        pWork->em[1].setAng(0.0f, pWork->em[1].getAngY() + PI, 0.0f);
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R30dMain()
{
    cEmSwitch* sw[2];

    for (int i = 0; i < 2; i++) {
        pWork->switch_time[i]--;
        if (pWork->switch_time[i] < 0) {
            pWork->switch_time[i] = 0;
        }
    }
    getRoomEtcSwitch(8, &sw[0], 1);
    getRoomEtcSwitch(10, &sw[1], 1);
    for (int i = 0; i < 1; i++) {
        if (sw[i]) {
            if (!sw[i]->ckOpen()) {
                if (pWork->switch_time[i] <= 0) {
                    switch (i) {
                    case 0:
                        if ((!Flg_ck(pG->loop_flag, 0) && Flg_ck(pG->loop_flag, 3)) ||
                            (!Flg_ck(pG->loop_flag, 1) && Flg_ck(pG->loop_flag, 4))) {
                            sw[i]->setOpen();
                        }
                        break;
                    }
                }
            } else {
                pWork->switch_time[i] = 450;
            }
        }
    }
}

static void setOpenedBox(int no)
{
    if (no == 0x80) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1C, 0x1A, 0x1B, -1);
    }
    if (no == 0x81) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_MINUS, true, 0, 0x1C, -1, -1);
    }
    if (no == 0x87) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_MINUS, true, 0x1C, 0x3E, -1, -1);
    }
    SceExit();
}

static void openBox(int no)
{
    if (no == 0x80) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1C, 0x1A, 0x1B, -1);
    }
    if (no == 0x81) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_MINUS, false, 0, 0x1C, -1, -1);
    }
    if (no == 0x87) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_MINUS, false, 0x1C, 0x3E, -1, -1);
    }
}

/* The heavy door goes up a little: enough for Ashley. */
static void liftDoor()
{
    if (RSF_CK(pG->room_no, RSF_DOOR_LIFTED)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_DOOR_LIFTED);
    SceAtSetEnable(20, false);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)endLiftDoor, NULL, -1, true);
    SceMesCamSndSet(5, -1, 1, UP_CUT_ATTR_NONE);
    CamCtrl.CutCall(8);
    cEmBarred* door;
    getRoomEtcBarred(13, &door, 1);
    if (door) {
        SndCall(6, 5, &door->pos, 0, 0, NULL);
        for (int i = 0; i < 30; i++) {
            float y = i * 800.0f / 30.0f + 0.0f;
            door->setPos(door->pos.x, y, door->pos.z);
            SceSleep(1);
        }
        door->setPos(door->pos.x, 800.0f, door->pos.z);
        for (int i = 0; i < 10; i++) {
            door->setPos(door->pos.x, fRand1_1() * 20.0f + 800.0f, door->pos.z);
            SceSleep(1);
        }
        door->setPos(door->pos.x, 800.0f, door->pos.z);
    }
    SceMesCamSndSet(6, -1, -1, UP_CUT_ATTR_NONE);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endLiftDoor();
}

static void endLiftDoor()
{
    cEmBarred* door;
    getRoomEtcBarred(13, &door, 1);
    if (door) {
        door->setPos(door->pos.x, 800.0f, door->pos.z);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Ashley creeps under the door and opens it from the other side. */
static void ashleyTask()
{
    if (!RSF_CK(pG->room_no, RSF_DOOR_LIFTED)) {
        SceUpCut(9, -1, -1, UP_CUT_ATTR_NONE);
        SceExit();
    }
    if (!RMF_CK(RMF_DOOR_LOOKED)) {
        SceUpCut(10, -1, -1, UP_CUT_ATTR_NONE);
        RMF_ON(RMF_DOOR_LOOKED);
        SCE_AT_DATA* at = SceAtPtr(24);
        if (at) {
            at->act_type = ACTION_TYPE_SEND_ASHLEY;
        }
        SceExit();
    }
    if (!Flg_ck(pG->loop_flag, 11)) {
        SceUpCut(11, -1, -1, UP_CUT_ATTR_NONE);
        SceExit();
    }
    SceAtSetEnable(24, false);
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    Flg_on(pG->door_flag, 99);
    pSUB->dmg_info.set(0, 0x80);
    SubCharMoveTo(2670.0f, 0.0f, 15200.0f, 0.0f, 0);
    while (!(SubCharGetStatus() & 0x800000)) {
        SceSleep(1);
    }
    SetSubAux(crawlMove, NULL);
    while (!RMF_CK(RMF_ASHLEY_THROUGH)) {
        SceSleep(1);
    }
    SubCharMoveTo(3944.0f, 0.0f, 17837.0f, 193.0f, 0);
    while (!(SubCharGetStatus() & 0x800000)) {
        SceSleep(1);
    }
    pSUB->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
    SubCharCtrl(SCC_MODE_WAIT, 0);
    for (int i = 0; i < 40; i++) {
        SceSleep(1);
    }
    SndCall(6, 0x23, &pSUB->pos, 0, 0, NULL);
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
    cEmBarred* door;
    getRoomEtcBarred(13, &door, 1);
    if (door) {
        SndCall(6, 0x24, &door->pos, 0, 0, NULL);
        for (int i = 0; i < 30; i++) {
            float y = i * 2500.0f / 30.0f + 800.0f;
            door->setPos(door->pos.x, y, door->pos.z);
            SceSleep(1);
        }
        door->setPos(door->pos.x, 3300.0f, door->pos.z);
        SndCall(6, 0x25, &door->pos, 0, 0, NULL);
    }
    pSUB->dmg_info.clear();
    pSUB->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    SceExit();
}

static void lookGate()
{
    if (!Flg_ck(pG->door_flag, 21)) {
        SceUpCut(0, -1, 2, UP_CUT_ATTR_NONE);
    } else {
        SceAtExecute(1);
    }
    SceExit();
}

inline void killLampTask()
{
    if (pWork->lamp_task) {
        SceKill(pWork->lamp_task);
    }
    pWork->lamp_task = NULL;
}

/* The lamps go on one after the other; when all are on both must turn their cranks. */
static void crankTask()
{
    R30D_CRANK* crank = &pWork->crank;

    memset(crank, 0, sizeof(R30D_CRANK));
    if (pSUB == NULL) {
        SceExit();
    }
    if (!(Flg_ck(pG->loop_flag, 7) && Flg_ck(pG->loop_flag, 10)) &&
        !(Flg_ck(pG->loop_flag, 8) && Flg_ck(pG->loop_flag, 9))) {
        SceUpCut(1, -1, -1, UP_CUT_ATTR_NONE);
        SceExit();
    }
    CamCtrl.CutCall(7);
    pPL->beginEvent(0);
    SetSubAux(crankMove, NULL);
    if (Flg_ck(pG->loop_flag, 7)) {
        cObj* obj = pWork->crank_obj[1];
        if (obj) {
            pPL->setPos(obj->pos.x - 828.79f, 0.0f, obj->pos.z - 55.0f);
            pPL->setAng(0.0f, PI / 2, 0.0f);
        }
        cObj* obj2 = pWork->crank_obj[0];
        if (obj2) {
            pSUB->setPos(obj2->pos.x - 619.92f, 0.0f, obj2->pos.z + 12.8f);
            pSUB->setAng(0.0f, PI / 2, 0.0f);
        }
    } else {
        cObj* obj = pWork->crank_obj[0];
        if (obj) {
            pPL->setPos(obj->pos.x - 828.79f, 0.0f, obj->pos.z - 55.0f);
            pPL->setAng(0.0f, PI / 2, 0.0f);
        }
        cObj* obj2 = pWork->crank_obj[1];
        if (obj2) {
            pSUB->setPos(obj2->pos.x - 619.92f, 0.0f, obj2->pos.z + 12.8f);
            pSUB->setAng(0.0f, PI / 2, 0.0f);
        }
    }
    crank->mode = CRANK_WAIT;
    crank->step = 0;
    pWork->lamp_task = NULL;
    SceUpCut(2, 6, -1, UP_CUT_ATTR_NONE);
    CamCtrl.CutCall(7);
    crank->active = 1;
    do {
        if (!(PlGetStatus() & 0x20000) || !(SubCharGetStatus() & 0x1000000) || STA_CK(STATUS_FLAG_0B) ||
            Key.trg & 0x40000000) {
            killLampTask();
            crank->active = 0;
            EffectEspDelete(1, 2, NULL, NULL);
            EffectEspgenDelete(1, 2, NULL);
            EffectEfmDelete(1, 2, NULL);
            break;
        }
        switch (crank->mode) {
        case CRANK_WAIT:
            switch (crank->step) {
            case 0:
                pPL->cModel::motionSet(DataAdr(pG->room_data, 33), 3, 0, 1, 0);
                pSUB->cModel::motionSet(DataAdr(pG->room_data, 36), 3, 0, 1, 0);
                setCrankMotion(41);
                crank->step++;
                break;
            case 1:
                /* FAKE: `while` for `if`: the test stands behind the block */
                while (MotionGetState(pPL)) {
                    pPL->cModel::motionSet(DataAdr(pG->room_data, 34), 5, 0, 5, 0);
                    pSUB->cModel::motionSet(DataAdr(pG->room_data, 37), 5, 0, 5, 0);
                    pWork->lamp_task = SceExec(SCE_TASK_ANY, (void*)lampTask, NULL, 0, SCE_PRIORITY_2, NULL);
                    crank->step++;
                    break;
                }
                break;
            case 2:
                if (crank->count == 0 && crank->lamp == 0) {
                    crank->mode = CRANK_MISS;
                    crank->step = 0;
                } else {
                    ActBtn.set(ACTION_TYPE_OPERATE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_A,
                               ACTION_FUNC_TYPE_CALL, NULL);
                    if (Key.trg & 0x10000000000) {
                        pPL->cModel::motionSet(DataAdr(pG->room_data, 35), 5, 0, 1, 0);
                        pSUB->cModel::motionSet(DataAdr(pG->room_data, 38), 5, 0, 1, 0);
                        setCrankMotion(42);
                        SndCall(6, 3, &pPL->pos, 0, 0, NULL);
                        if ((crank->lamp == 1 && crank->count <= 10) || (crank->lamp == 0 && crank->count >= 20)) {
                            crank->mode = CRANK_OK;
                            crank->step = 0;
                        } else {
                            crank->mode = CRANK_MISS;
                            crank->step = 0;
                        }
                    }
                }
                break;
            }
            break;
        case CRANK_OK:
            if (crank->step == 0) {
                /* FAKE: `while` for `if`: the test stands behind the block */
                while (MotionGetState(pPL)) {
                    SceAtSetEnable(16, false);
                    SceAtSetEnable(17, false);
                    killLampTask();
                    EffectEspDelete(1, 3, NULL, NULL);
                    EffectEspgenDelete(1, 3, NULL);
                    EffectEfmDelete(1, 3, NULL);
                    EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 3, NULL, NULL);
                    EffectEspDelete(1, 2, NULL, NULL);
                    EffectEspgenDelete(1, 2, NULL);
                    EffectEfmDelete(1, 2, NULL);
                    setLampEffects();
                    if (!RMF_CK(RMF_LAMPS_ON)) {
                        SndCall(6, 9, NULL, 0, 0, NULL);
                    }
                    Flg_on(pG->door_flag, 21);
                    Flg_on(pG->door_flag, 100);
                    SceUpCut(3, 6, 4, UP_CUT_ATTR_NONE);
                    crank->active = 0;
                    break;
                }
            }
            break;
        case CRANK_MISS:
            if (crank->step == 0) {
                /* FAKE: `while` for `if`: the test stands behind the block */
                while (MotionGetState(pPL)) {
                    killLampTask();
                    SceUpCut(4, 6, -1, UP_CUT_ATTR_NONE);
                    crank->active = 0;
                    EffectEspDelete(1, 2, NULL, NULL);
                    EffectEspgenDelete(1, 2, NULL);
                    EffectEfmDelete(1, 2, NULL);
                    setCrankMotion(44);
                    break;
                }
            }
            break;
        }
        SceSleep(1);
    } while (crank->active);
    CamCtrl.Comeback(0);
    pPL->endEvent(2);
    pSUB->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    SceExit();
}

static void lampTask()
{
    R30D_CRANK* crank = &pWork->crank;

    crank->lamp = CRANK_LAMP_NUM;
    crank->count = 0;
    RMF_OFF(RMF_LAMPS_ON);
    for (;;) {
        crank->count--;
        if (crank->count <= 0) {
            crank->lamp--;
            if (crank->lamp < 0) {
                crank->count = 0;
                crank->lamp = 0;
                break;
            }
            crank->count = 30;
            EstSet(NULL, -1, NULL, NULL, 1, estIdTbl[crank->lamp], 1, 2, NULL, NULL);
            if (crank->lamp) {
                SndCall(6, 7, NULL, 0, 0, NULL);
            } else {
                RMF_ON(RMF_LAMPS_ON);
                SndCall(6, 8, NULL, 0, 0, NULL);
            }
        }
        SceSleep(1);
    }
    SceExit();
}

static void crankMove(cSubChar* sub)
{
    if (pSUB) {
        sub->motionMove();
    }
}

static void crawlMove(cSubChar* sub)
{
    if (pSUB) {
        switch (sub->r_no[2]) {
        case 0:
            sub->setAng(0.0f, 0.0f, 0.0f);
            sub->atari_info.off();
            sub->cModel::motionSet(DataAdr(pG->room_data, 45), 1, 0, 0x101, 0);
            sub->motionMove();
            SndCall(6, 6, &sub->pos, 0, 0, NULL);
            sub->r_no[2]++;
            break;
        case 1:
            if (sub->motionMove()) {
                sub->cModel::motionSet(DataAdr(pG->room_data, 46), 3, 0, 0x101, 0);
                sub->r_no[2]++;
            }
            break;
        case 2:
            if (sub->motionMove()) {
                if (pG->pl_costume == 2) {
                    sub->cModel::motionSet(DataAdr(pG->room_data, 48), 3, 0, 0x101, 0);
                } else {
                    sub->cModel::motionSet(DataAdr(pG->room_data, 47), 3, 0, 0x101, 0);
                }
                sub->r_no[2]++;
            }
            break;
        case 3:
            if (sub->motionMove()) {
                RMF_ON(RMF_ASHLEY_THROUGH);
                sub->atari_info.on();
                sub->r_no[2]++;
            }
            break;
        }
        pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    }
}

/* Music while an enemy sees the player */
static void bgmTask()
{
    int play = 0;

    for (;;) {
        if (SceCkFindPL(NULL) == true) {
            if (play == 0) {
                SndRoomStrStart(1, 0, true);
                play = 1;
            }
        } else {
            if (play == 1) {
                SndRoomStrStop(3);
                play = 0;
            }
        }
        SceSleep(1);
    }
}
