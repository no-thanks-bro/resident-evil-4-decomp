/* Room 310: the two heavy boxes that Leon and Ashley push together */
#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_barred.h"
#include "em_set.h"
#include "em_switch.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sub.h"
#include "vu0vec.h"

/* What the game remembers of this room. */
enum R310_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_BOX0_FALLEN = 1,
    RSF_BOX1_PUSHED = 2,
};

/* What holds until the player leaves. */
enum R310_ROOM_FLAG {
    RMF_PL_PUSHES = 0,
    RMF_ASHLEY_PUSHES = 1,
    RMF_CANCEL_GATE = 2,
};

/* Two heavy boxes that Leon and Ashley push together. */
struct R310_WORK {
    cObj* box0;                      /* 0x00: falls down a step at the end */
    cObj* box1;                      /* 0x04 */
    SCE_TASK* pl_task;               /* 0x08 */
    SCE_TASK* ashley_task;           /* 0x0C */
    int field_0x10;                  /* 0x10 */
    u32 push_se;                     /* 0x14 */
    int is_wait;                     /* 0x18: Ashley had been told to wait */
};

static R310_WORK* pWork;

static void switchTask();
static void moveLid(int is_out, int no);
static void hideLid0(int is_out);
static void hideLid1(int is_out);
static void leaveRoom();
static void stopPushSe(Vec* pos);
static void ashleyPush1();
static void playerPush1();
static void pushBox1();
static void fallBox0();
static void ashleyPush0();
static void playerPush0();
static void pushBox0();
static void initBox();
static void bgmTask();
static void endGateEvent();
static void gateEvent();
static void startEvent();
static void eventFunc(Event* evt);

void R310Init()
{
    cEmSwitch* sw;
    cEmSwitch* sw2;
    cEmBarred* door;

    pWork = (R310_WORK*)mem_calloc(sizeof(R310_WORK), NULL, 0, true, 13, 16);
    SubCharInit(1, pPL->pos, pPL->ang.y);
    STA_ON(STATUS_FLAG_65);
    EmReadSearch(GetEmIdFromList(0x69) & 0xFF, NULL, 0);
    EvtMgr.SetFunc("evt_r310s00_func", (u32)eventFunc);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)startEvent, NULL, 2, SCE_PRIORITY_2, NULL);
    }
    getRoomEtcSwitch(1, &sw, 1);
    getRoomEtcSwitch(2, &sw2, 1);
    getRoomEtcBarred(0, &door, 1);
    if (sw && sw2 && door) {
        sw->setBarred(door);
        sw->setConnectSwitch(sw2);
        sw2->setBarred(door);
        sw2->setConnectSwitch(sw);
        sw->setClosed();
        sw2->setClosed();
        door->setClosed();
    }
    getRoomEtcSwitch(4, &sw, 1);
    getRoomEtcSwitch(5, &sw2, 1);
    getRoomEtcBarred(3, &door, 1);
    if (sw && sw2 && door) {
        sw->setBarred(door);
        sw->setConnectSwitch(sw2);
        sw2->setBarred(door);
        sw2->setConnectSwitch(sw);
        sw->setClosed();
        sw2->setClosed();
        door->setClosed();
    }
    SceExec(SCE_TASK_ANY, (void*)switchTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    initBox();
    SceAtSetDoorFunc(4, (void*)leaveRoom, NULL);
    SceAtDataSet_hide(8, (void*)hideLid0);
    SceAtDataSet_hide(9, (void*)hideLid1);
}

void R310Main()
{
}

/* A gate that is shut opens by itself when the player stands behind it for a while. */
static void switchTask()
{
    cEmSwitch* sw;
    cEmSwitch* sw2;

    getRoomEtcSwitch(1, &sw, 1);
    getRoomEtcSwitch(4, &sw2, 1);
    u32 time = 0;
    u32 time2 = 0;
    for (;;) {
        if (sw) {
            if (sw->ckOpen()) {
                time = 0;
            } else if (SceAtHitCheck(11) == 1) {
                time++;
                if (time >= 450) {
                    sw->setOpen();
                }
            } else {
                time = 0;
            }
        }
        if (sw2) {
            if (sw2->ckOpen()) {
                time2 = 0;
            } else if (SceAtHitCheck(10) == 1) {
                time2++;
                if (time2 >= 450) {
                    sw2->setOpen();
                }
            } else {
                time2 = 0;
            }
        }
        SceSleep(1);
    }
}

/* The lid of the box in which Ashley hides. */
static void moveLid(int is_out, int no)
{
    cObj* obj = SmdGetObjPtr(no);

    obj->be_flag |= BE_MOVE;
    if (is_out == 0) {
        float end;
        if (no == 8) {
            end = -2.0948f;
        } else {
            end = -1.745f;
        }
        float speed = 0.0f;
        SndCall(6, 20, &pSUB->pos, 0, 0, NULL);
        for (;;) {
            obj->parts->ang.z -= speed;
            speed += 0.1f;
            if (obj->parts->ang.z < end) {
                obj->parts->ang.z = end;
                break;
            }
            SceSleep(1);
        }
    } else {
        SndCall(6, 19, &pSUB->pos, 0, 0, NULL);
        for (;;) {
            obj->parts->ang.z += 0.2f;
            if (obj->parts->ang.z > 0.0f) {
                obj->parts->ang.z = 0.0f;
                break;
            }
            SceSleep(1);
        }
    }
}

static void hideLid0(int is_out)
{
    moveLid(is_out, 8);
    SceExit();
}

static void hideLid1(int is_out)
{
    moveLid(is_out, 10);
    SceExit();
}

static void leaveRoom()
{
    RSF_ON(pG->room_no, RSF_BOX1_PUSHED);
}

static void stopPushSe(Vec* pos)
{
    if (pWork->push_se) {
        if (pos) {
            SndCall(6, 1, pos, 0, 0, NULL);
            SceSleep(5);
        }
        SndStop(pWork->push_se, 2);
        pWork->push_se = 0;
    }
}

/* Ashley comes to the player and pushes with him. */
static void ashleyPush1()
{
    Vec pos;
    float dist;

    if (pSUB == NULL) {
        pWork->ashley_task = NULL;
        SceExit();
    }
    for (u32 i = 0; i < 90; i++) {
        dist = PSVECSquareDistance(&pSUB->pos, &pPL->pos);
        if (dist < 1.6e7f) {
            goto near;
        }
        SceSleep(1);
    }
    if (isJapanese() == true) {
        SceMesSet(0, 0, 1, 100, mesBottom());
        pWork->ashley_task = NULL;
    }
    SceExit();
near:
    while (SubCharGetStatus() & 0x80) {
        SceSleep(1);
    }
    Vec front = pPL->pos;
    Vec side = pPL->pos;
    front.x += 1000.0f;
    if (SceAtHitCheck(7) == 1) {
        side.z -= 800.0f;
    } else {
        side.z += 800.0f;
    }
    dist = PSVECSquareDistance(&pSUB->pos, &side);
    if (dist >= 90000.0f) {
        SubCharMoveTo(side.x, side.y, side.z, 193.0f, 0);
        while (!(SubCharGetStatus() & 0x800000)) {
            SceSleep(1);
        }
    } else {
        SubCharMoveTo(side.x, side.y, side.z, 193.0f, 0);
        SceSleep(1);
    }
    for (;;) {
        if ((SubCharGetStatus() & 0x1) || (SubCharGetStatus() & 0x2)) {
            break;
        }
        SceSleep(1);
    }
    SubCharCtrl(SCC_MODE_EVENT, 0);
    Vec speed;
    Vec target = (Vec){ pSUB->pos.x + 500.0f, pSUB->pos.y, pSUB->pos.z };
    PSVECSubtract(&target, &pSUB->pos, &speed);
    PSVECScale(&speed, &speed, 1.0f / 12.0f);
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 34), 10, 0, 1, 0);
    while (MotionGetState(pSUB) != 4) {
        if ((SubCharGetStatus() & 0x80) || (SubCharGetStatus() & 0x2000000)) {
            goto end;
        }
        PSVECAdd(&pSUB->pos, &speed, &pSUB->pos);
        pSUB->ang.y += Muku2(pSUB->ang.y, PI / 2, RAD(10));
        setPosAng(pSUB, pSUB->pos, pSUB->ang);
        SceSleep(1);
    }
    pSUB->ang.y = PI / 2;
    pSUB->setAng(pSUB->ang);
    pos = pSUB->pos;
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 35), 0, 0, 5, 0);
    RMF_ON(RMF_ASHLEY_PUSHES);
    while (!(SubCharGetStatus() & 0x80) && !(SubCharGetStatus() & 0x2000000)) {
        pSUB->pos.z = pos.z;
        pSUB->setPos(pSUB->pos);
        SceSleep(1);
    }
end:
    RMF_OFF(RMF_ASHLEY_PUSHES);
    pWork->ashley_task = NULL;
    if (pWork->is_wait == 1) {
        SubCharCtrl(SCC_MODE_WAIT, 0);
    } else {
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
    SceExit();
}

/* The player pushes as long as the key is held. */
static void playerPush1()
{
    Vec speed;

    pPL->beginEvent(0);
    pPL->atari_info.onSca();
    PlSetHand(1, 0);
    Vec target = (Vec){ pPL->pos.x + 500.0f, pPL->pos.y, pPL->pos.z };
    if (SceAtHitCheck(7) == 1) {
        target.z = -16400.0f;
    } else {
        target.z = -17100.0f;
    }
    PSVECSubtract(&target, &pPL->pos, &speed);
    PSVECScale(&speed, &speed, 1.0f / 12.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 10, 0, 1, 0);
    while (MotionGetState(pPL) != 4) {
        if (!(PlGetStatus() & 0x20000)) {
            goto end;
        }
        PSVECAdd(&pPL->pos, &speed, &pPL->pos);
        pPL->ang.y += Muku2(pPL->ang.y, PI / 2, RAD(10));
        setPosAng(pPL, pPL->pos, pPL->ang);
        SceSleep(1);
    }
    pPL->ang.y = PI / 2;
    pPL->setAng(pPL->ang);
    Vec pos;
    pos = pPL->pos;
    pWork->is_wait = 0;
    if (SubCharGetCondition() & 0x2) {
        pWork->is_wait = 1;
    }
    pWork->ashley_task = SceExec(SCE_TASK_ANY, (void*)ashleyPush1, NULL, 0, SCE_PRIORITY_2, NULL);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 32), 0, 0, 5, 0);
    RMF_ON(RMF_PL_PUSHES);
    for (;;) {
        if (!(PlGetStatus() & 0x20000)) {
            break;
        }
        if (RSF_CK(pG->room_no, RSF_BOX1_PUSHED)) {
            break;
        }
        if (pWork->ashley_task == NULL) {
            break;
        }
        if (!(Key.on & 0x10000000000)) {
            RMF_OFF(RMF_PL_PUSHES);
            pPL->cModel::motionSet(DataAdr(pG->room_data, 33), 0, 0, 1, 0);
            while (MotionGetState(pPL) != 4) {
                if (!(PlGetStatus() & 0x20000)) {
                    break;
                }
                pPL->pos.z = pos.z;
                pPL->setPos(pPL->pos);
                SceSleep(1);
            }
            break;
        }
        pPL->pos.z = pos.z;
        pPL->setPos(pPL->pos);
        SceSleep(1);
    }
end:
    if (pWork->ashley_task) {
        RMF_OFF(RMF_ASHLEY_PUSHES);
        SceKill(pWork->ashley_task);
        pWork->ashley_task = NULL;
        if (pWork->is_wait == 1) {
            SubCharCtrl(SCC_MODE_WAIT, 0);
        } else {
            SubCharCtrl(SCC_MODE_FOLLOW, 0);
        }
    }
    PlSetHand(0, 0);
    pPL->endEvent(2);
    pWork->pl_task = NULL;
    SceExit();
}

static void pushBox1()
{
    SceAtSetEnable(6, false);
    pWork->pl_task = SceExec(SCE_TASK_ANY, (void*)playerPush1, NULL, 0, SCE_PRIORITY_2, NULL);
    stopPushSe(NULL);
    for (;;) {
        if (pWork->pl_task == NULL) {
            break;
        }
        if (RMF_CK(RMF_PL_PUSHES) && RMF_CK(RMF_ASHLEY_PUSHES)) {
            pWork->box1->pos.x += 10.0f;
            if (pWork->push_se == 0) {
                pWork->push_se = SndCall(6, 85, &pWork->box1->pos, 0, 0, NULL);
            }
            if (pWork->box1->pos.x > -13200.0f) {
                SceAtSetEnable(14, false);
            }
            if (pWork->box1->pos.x > -12500.0f) {
                stopPushSe(&pWork->box1->pos);
                RSF_ON(pG->room_no, RSF_BOX1_PUSHED);
                SceExit();
            }
        } else {
            stopPushSe(&pWork->box1->pos);
        }
        SceSleep(1);
    }
    stopPushSe(&pWork->box1->pos);
    SceAtSetEnable(6, true);
    SceExit();
}

/* The first box tips over the edge and falls. */
static void fallBox0()
{
    for (;;) {
        pWork->box0->ang.z += RAD(2);
        if (pWork->box0->ang.z > PI / 4) {
            break;
        }
        SceSleep(1);
    }
    float y = pWork->box0->pos.y;
    float ang_speed = RAD(2);
    float speed = 0.0f;
    while (1) {
        ang_speed += 0.01f;
        if (pWork->box0->ang.z < PI / 2) {
            pWork->box0->ang.z += ang_speed;
        } else {
            pWork->box0->ang.z = PI / 2;
        }
        pWork->box0->pos.y -= speed;
        speed += 13.0f;
        if (y - pWork->box0->pos.y > 1000.0f) {
            break;
        }
        SceSleep(1);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 0, 0, 0, NULL, NULL);
    SndCall(6, 0, &pWork->box0->pos, 0, 0, NULL);
    SceAtSetEnable(0, false);
    SceAtSetEnable(12, false);
    SceAtSetEnable(3, false);
    SceExit();
}

/* The same for the other box, to the other side. */
static void ashleyPush0()
{
    Vec pos;
    float dist;

    if (pSUB == NULL) {
        pWork->ashley_task = NULL;
        SceExit();
    }
    for (u32 i = 0; i < 90; i++) {
        dist = PSVECSquareDistance(&pSUB->pos, &pPL->pos);
        if (dist < 1.6e7f) {
            goto near;
        }
        SceSleep(1);
    }
    if (isJapanese() == true) {
        SceMesSet(0, 0, 1, 100, mesBottom());
        pWork->ashley_task = NULL;
    }
    SceExit();
near:
    while (SubCharGetStatus() & 0x80) {
        SceSleep(1);
    }
    Vec front = pPL->pos;
    Vec side = pPL->pos;
    front.x += 1000.0f;
    if (SceAtHitCheck(2) == 1) {
        side.z += 800.0f;
    } else {
        side.z -= 800.0f;
    }
    dist = PSVECSquareDistance(&pSUB->pos, &side);
    if (dist >= 90000.0f) {
        SubCharMoveTo(side.x, side.y, side.z, 193.0f, 0);
        while (!(SubCharGetStatus() & 0x800000)) {
            SceSleep(1);
        }
    } else {
        SubCharMoveTo(side.x, side.y, side.z, 193.0f, 0);
        SceSleep(1);
    }
    for (;;) {
        if ((SubCharGetStatus() & 0x1) || (SubCharGetStatus() & 0x2)) {
            break;
        }
        SceSleep(1);
    }
    SubCharCtrl(SCC_MODE_EVENT, 0);
    Vec speed;
    Vec target = (Vec){ pSUB->pos.x - 500.0f, pSUB->pos.y, pSUB->pos.z };
    PSVECSubtract(&target, &pSUB->pos, &speed);
    PSVECScale(&speed, &speed, 1.0f / 12.0f);
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 34), 10, 0, 1, 0);
    while (MotionGetState(pSUB) != 4) {
        if ((SubCharGetStatus() & 0x80) || (SubCharGetStatus() & 0x2000000)) {
            goto end;
        }
        PSVECAdd(&pSUB->pos, &speed, &pSUB->pos);
        pSUB->ang.y += Muku2(pSUB->ang.y, -PI / 2, RAD(10));
        setPosAng(pSUB, pSUB->pos, pSUB->ang);
        SceSleep(1);
    }
    pSUB->ang.y = -PI / 2;
    pSUB->setAng(pSUB->ang);
    pos = pSUB->pos;
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 35), 0, 0, 5, 0);
    RMF_ON(RMF_ASHLEY_PUSHES);
    while (!(SubCharGetStatus() & 0x80) && !(SubCharGetStatus() & 0x2000000)) {
        pSUB->pos.z = pos.z;
        pSUB->setPos(pSUB->pos);
        SceSleep(1);
    }
end:
    RMF_OFF(RMF_ASHLEY_PUSHES);
    pWork->ashley_task = NULL;
    if (pWork->is_wait == 1) {
        SubCharCtrl(SCC_MODE_WAIT, 0);
    } else {
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
    SceExit();
}

static void playerPush0()
{
    Vec speed;

    pPL->beginEvent(0);
    pPL->atari_info.onSca();
    PlSetHand(1, 0);
    Vec target = (Vec){ pPL->pos.x - 500.0f, pPL->pos.y, pPL->pos.z };
    if (SceAtHitCheck(2) == 1) {
        target.z = -26400.0f;
    } else {
        target.z = -25600.0f;
    }
    PSVECSubtract(&target, &pPL->pos, &speed);
    PSVECScale(&speed, &speed, 1.0f / 12.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 10, 0, 1, 0);
    while (MotionGetState(pPL) != 4) {
        if (!(PlGetStatus() & 0x20000)) {
            goto end;
        }
        PSVECAdd(&pPL->pos, &speed, &pPL->pos);
        pPL->ang.y += Muku2(pPL->ang.y, -PI / 2, RAD(10));
        setPosAng(pPL, pPL->pos, pPL->ang);
        SceSleep(1);
    }
    pPL->ang.y = -PI / 2;
    pPL->setAng(pPL->ang);
    Vec pos;
    pos = pPL->pos;
    pWork->is_wait = 0;
    if (SubCharGetCondition() & 0x2) {
        pWork->is_wait = 1;
    }
    pWork->ashley_task = SceExec(SCE_TASK_ANY, (void*)ashleyPush0, NULL, 0, SCE_PRIORITY_2, NULL);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 32), 0, 0, 5, 0);
    RMF_ON(RMF_PL_PUSHES);
    for (;;) {
        if (!(PlGetStatus() & 0x20000)) {
            break;
        }
        if (RSF_CK(pG->room_no, RSF_BOX0_FALLEN)) {
            break;
        }
        if (pWork->ashley_task == NULL) {
            break;
        }
        if (!(Key.on & 0x10000000000)) {
            RMF_OFF(RMF_PL_PUSHES);
            pPL->cModel::motionSet(DataAdr(pG->room_data, 33), 0, 0, 1, 0);
            while (MotionGetState(pPL) != 4) {
                if (!(PlGetStatus() & 0x20000)) {
                    break;
                }
                pPL->pos.z = pos.z;
                pPL->setPos(pPL->pos);
                SceSleep(1);
            }
            break;
        }
        pPL->pos.z = pos.z;
        pPL->setPos(pPL->pos);
        SceSleep(1);
    }
end:
    if (pWork->ashley_task) {
        RMF_OFF(RMF_ASHLEY_PUSHES);
        SceKill(pWork->ashley_task);
        pWork->ashley_task = NULL;
        if (pWork->is_wait == 1) {
            SubCharCtrl(SCC_MODE_WAIT, 0);
        } else {
            SubCharCtrl(SCC_MODE_FOLLOW, 0);
        }
    }
    PlSetHand(0, 0);
    pPL->endEvent(2);
    pWork->pl_task = NULL;
    SceExit();
}

static void pushBox0()
{
    SceAtSetEnable(1, false);
    pWork->pl_task = SceExec(SCE_TASK_ANY, (void*)playerPush0, NULL, 0, SCE_PRIORITY_2, NULL);
    stopPushSe(NULL);
    for (;;) {
        if (pWork->pl_task == NULL) {
            break;
        }
        if (RMF_CK(RMF_PL_PUSHES) && RMF_CK(RMF_ASHLEY_PUSHES)) {
            pWork->box0->pos.x -= 10.0f;
            if (pWork->push_se == 0) {
                pWork->push_se = SndCall(6, 85, &pWork->box0->pos, 0, 0, NULL);
            }
            if (pWork->box0->pos.x < -23300.0f) {
                stopPushSe(&pWork->box0->pos);
                RSF_ON(pG->room_no, RSF_BOX0_FALLEN);
                SceExec(SCE_TASK_ANY, (void*)fallBox0, NULL, 0, SCE_PRIORITY_2, NULL);
                SceSleep(30);
                setEm(0x69, -1, true, true, true);
                pG->em_list[0x69] = pG->em_list[0x7D];
                EmListSetAlive(0x69, true);
                SceExit();
            }
        } else {
            stopPushSe(&pWork->box0->pos);
        }
        SceSleep(1);
    }
    stopPushSe(&pWork->box0->pos);
    SceAtSetEnable(1, true);
    SceExit();
}

static void initBox()
{
    pWork->box0 = SmdGetObjPtr(3);
    if (pWork->box0) {
        pWork->box0->be_flag |= BE_MOVE;
        if (!RSF_CK(pG->room_no, RSF_BOX0_FALLEN)) {
            SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)pushBox0, NULL, 1);
            SceAtSetParent(1, pWork->box0, 0);
            SceAtSetParent(0u, pWork->box0, 0);
            SceAtSetParent(12, pWork->box0, 0);
            SceAtSetParent(2, pWork->box0, 0);
        } else {
            SceAtSetEnable(0, false);
            SceAtSetEnable(12, false);
            SceAtSetEnable(3, false);
            Vec pos = { -23300.0f, -1008.0f, -25845.0f };
            Vec ang = { 0.0f, 0.0f, PI / 2 };
            setPosAng(pWork->box0, pos, ang);
        }
    }
    pWork->box1 = SmdGetObjPtr(4);
    if (pWork->box1) {
        pWork->box1->be_flag |= BE_MOVE;
        if (!RSF_CK(pG->room_no, RSF_BOX1_PUSHED)) {
            SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)pushBox1, NULL, 1);
            SceAtSetParent(6, pWork->box1, 0);
            SceAtSetParent(5, pWork->box1, 0);
            SceAtSetParent(13, pWork->box1, 0);
            SceAtSetParent(7, pWork->box1, 0);
        } else {
            SceAtSetParent(5, pWork->box1, 0);
            SceAtSetParent(13, pWork->box1, 0);
            SceAtSetEnable(14, false);
            pWork->box1->pos.x = -12500.0f;
        }
    }
}

static void bgmTask()
{
    for (;;) {
        while (!SceCkFindPL(NULL)) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 3, true);
        while (SceCountEmAlive(0x36, -1)) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
        SceSleep(90);
    }
}

static void endGateEvent()
{
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    CamCtrl.Comeback(0);
    cEmWrap em;
    em.setEm(0x5A, -1, true, true, true);
    em.setNoSuspend(false);
    if (RMF_CK(RMF_CANCEL_GATE)) {
        CamCtrl.clearAttachCamera();
        em.destroy();
        ClearEmDie(0x5A);
        pG->em_list[0x5A] = pG->em_list[0xBE];
        em.setEm(0x5A, -1, true, true, true);
        if (em.getPtr()) {
            SceAtSetEmItem(em.getPtr(), 0x85);
        }
    }
    SndCall(6, 2, NULL, 0, 0, NULL);
    pG->em_list[0x5A] = pG->em_list[0x7C];
    EmListSetAlive(0x5A, true);
    SceExit();
}

/* The gate goes up, and somebody waits behind it. */
static void gateEvent()
{
    cEmWrap em;
    cEmSwitch* sw;

    em.setEm(0x5A, -1, true, true, true);
    getRoomEtcSwitch(1, &sw, 1);
    if (sw == NULL) {
        SceExit();
    }
    while (!sw->ckOpen()) {
        SceSleep(1);
    }
    SceSleep(30);
    SceSetEventCancel(true, (void*)endGateEvent, NULL, RMF_CANCEL_GATE, true);
    EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
    SceEventStart(true);
    STA_ON(STATUS_FLAG_46);
    CamCtrl.clearAttachCamera();
    em.setPtr(0x5A, -1, true);
    em.setFlag(1);
    em.setNoSuspend(true);
    if (em.getPtr()) {
        while (MotionGetState(em.getPtr()) == 0) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endGateEvent();
}

static void startEvent()
{
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_START_DONE);
    SYS_ON(SYSTEM_FLAG_15);
    EvtMgr.EvtReadExec("event/evd/r310s00.evd", 0, 0);
    EvtMgr.EvtPosSet(-7212.79f, -0.00195f, -26901.2f, -0.55549f);
    pPL->setPos(-6877.0f, 0.0f, -25923.0f);
    pPL->be_flag |= BE_CLOTH_RESET;
    if (pSUB) {
        pSUB->be_flag |= BE_CLOTH_RESET;
    }
    SceExec(SCE_TASK_ANY, (void*)gateEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    SndBgmTblSet(0x310, 1);
    SceExit();
}

static void eventFunc(Event* evt)
{
    if (evt->func_no == EVT_FUNC_MOVE && evt->cut == 0) {
        if (evt->frame == 0) {
            FadeOut(2, 0);
        }
        if (evt->frame == 50) {
            FadeIn(2, 40);
        }
    }
}
