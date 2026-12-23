/* Room 210: the lift that the player and Ashley ride */
#include "fade_white.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "em.h"
#include "est.h"
#include "fade.h"
#include "global.h"
#include "main.h"
#include "main_mem.h"
#include "mes.h"
#include "motion.h"
#include "obj.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What holds until the player leaves. */
enum R210_ROOM_FLAG {
    RMF_LIFT_UP = 0
};

struct R210_WORK {
};

static R210_WORK* pWork;

static void waitHere();
static void comeAlong();
static void leaveAlone();
static void liftReset();
static void jumpMove(cSubChar* sub);
static void liftDown();
static void liftUp();
static void doorPush(int no);
static void doorArrive(int no);
static void plJumpMove(cPlayer* pl);

/* The lift: a cage (0x21) that hangs on a wheel (0x20) */
static float lift_bottom = -32012.0f;
static float down_speed = -0.04f;
static float down_end = -32012.0f;
static float up_speed = 0.04f;
static float up_end = -17345.0f;

/* Where the two stand at a door, before it and when they come in */
static Vec push_pos[2] = { { -18606.17f, -2200.0f, -10500.0f }, { -60406.152f, -2200.0f, 244499.9f } };
static Vec arrive_pos[2] = { { -38271.953f, -2200.0f, -10559.35f }, { -79771.914f, -2200.0f, 244440.62f } };

static void waitHere()
{
    SubCharCtrl(SCC_MODE_STAY, 0);
    SceAtSetEnable(10, true);
    SceAtSetEnable(9, false);
    SceExit();
}

static void comeAlong()
{
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    SceAtSetEnable(10, false);
    SceAtSetEnable(9, true);
    SceExit();
}

void R210Init()
{
    pWork = (R210_WORK*)mem_calloc(sizeof(R210_WORK), NULL, 0, true, 13, 16);
    if (STA_CK(STATUS_FLAG_65)) {
        SubCharInit(1, pPL->pos, pPL->ang.y);
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
        SCF_OFF(SCENARIO_FLAG_18);
    }
    if (!SYS_CK(SYSTEM_FLAG_17) && pG->room_no_old == 0x222) {
        if (!SCF_CK(SCENARIO_FLAG_39)) {
            SubCharInit(1, pPL->pos, pPL->ang.y);
            STA_ON(STATUS_FLAG_65);
            if (pSUB) {
                pSUB->setPos(0.0f, 0.0f, -14875.0f);
                pSUB->setAng(0.0f, 3.14f, 0.0f);
                SubCharCtrl(SCC_MODE_STAY, 0);
            }
            SCF_ON(SCENARIO_FLAG_18);
        }
        SmdGetObjPtr(0x20)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x21)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x21)->pos.z = lift_bottom;
        SmdGetObjPtr(0x20)->pos.z = lift_bottom;
    }
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)leaveAlone, NULL, 1);
    SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)waitHere, NULL, 1);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)comeAlong, NULL, 1);
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)doorPush, NULL, 1);
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)doorPush, (void*)1, 1);
    if (!SYS_CK(SYSTEM_FLAG_17)) {
        if (pG->room_no_old == 0x210 && pG->part == 1) {
            SceExec(SCE_TASK_ANY, (void*)doorArrive, NULL, 0, SCE_PRIORITY_2, NULL);
        } else if (pG->room_no_old == 0x210 && pG->part == 2) {
            SceExec(SCE_TASK_ANY, (void*)doorArrive, (void*)1, 0, SCE_PRIORITY_2, NULL);
        }
    }
    if (pSUB) {
        pSUB->atari_info.flag &= ~0x1000;
        pSUB->atari_info.flag |= 0x2000;
    }
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)liftDown, NULL, 1);
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)liftUp, NULL, 1);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)liftReset, NULL, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)liftReset, NULL, 1);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 0xC01, 0, NULL, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, 0x901, 0, NULL, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 2, 0xA01, 0, NULL, NULL);
}

void R210Main()
{
    if (pPL->pos.z < -20000.0f) {
        SubCharCtrl(SCC_MODE_STAY, 0);
        SCF_ON(SCENARIO_FLAG_18);
    }
    if (pPL->pos.y > -1.0f) {
        STA_ON(STATUS_FLAG_55);
    } else {
        STA_OFF(STATUS_FLAG_55);
    }
}

/* The player leaves the room without Ashley. */
static void leaveAlone()
{
    if (pSUB) {
        EmMgr.destroy(pSUB);
        STA_OFF(STATUS_FLAG_65);
    }
    SceAtDataReset(0);
    SceAtExecute(0);
    SceExit();
}

/* The player has left the lift. */
static void liftReset()
{
    SceAtSetEnable(5, true);
    SceAtSetEnable(6, true);
    if (RMF_CK(RMF_LIFT_UP)) {
        RMF_OFF(RMF_LIFT_UP);
        SCF_OFF(SCENARIO_FLAG_18);
    }
    SceExit();
}

/* Ashley looks after the player when he jumps into the lift. */
static void jumpMove(cSubChar* sub)
{
    if (sub->r_no[2] == 0) {
        pSUB->atari_info.off();
        if (pG->sub_costume == 2) {
            sub->cModel::motionSet(DataAdr(pG->room_data, 40), 0, 0x2D, 1, 0);
        } else {
            sub->cModel::motionSet(DataAdr(pG->room_data, 39), 0, 0x2D, 1, 0);
        }
        sub->r_no[2] = 1;
        sub->motion.seq_speed = 0.2f;
    }
    if (sub->motionMove()) {
        sub->motion.seq_speed = 1.0f;
        sub->setRno(0, 0, 0, 0);
        pSUB->atari_info.on();
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
}

static void liftDown()
{
    float radius = 2244.0f;
    float speed = 0.0f;

    SceEventStart(false);
    pPL->setNoSuspend(1);
    if (pSUB) {
        pSUB->setNoSuspend(1);
        pSUB->atari_info.on();
        SubCharCtrl(SCC_MODE_STAY, 0);
        SCF_ON(SCENARIO_FLAG_18);
    }
    if (!SCF_CK(SCENARIO_FLAG_39) && CheckDoorJumpWithAshley() == true) {
        CamCtrl.CutCall(5);
        SetPlDamage(NULL, plJumpMove);
        pPL->setNoSuspend(1);
        pPL->setPos(-154.0f, 0.0f, -17194.0f);
        pPL->setAng(0.0f, 3.1415927f, 0.0f);
        if (pSUB) {
            pSUB->setPos(-549.0f, 0.0f, -14489.0f);
            pSUB->setAng(0.0f, 2.72f, 0.0f);
        }
        SetSubAux(jumpMove, NULL);
        SceSleep(10);
        SndCall(6, 5, &pPL->pos, 0, 0, NULL);
        SceSleep(45);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        pSUB->motion.seq_speed = 1.0f;
    }
    pPL->setPos(-154.0f, 0.0f, -17194.0f);
    pPL->setAng(0.0f, 3.1415927f, 0.0f);
    pPL->atari_info.off();
    SceAtSetEnable(5, false);
    SceAtSetEnable(6, false);
    SmdGetObjPtr(0x20)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x21)->be_flag |= BE_MOVE;
    CamCtrl.CutCall(1);
    SndCall(6, 1, &SmdGetObjPtr(0x21)->pos, 0, 0x80000000, NULL);
    pPL->setPos(0.0f, 0.0f, -17270.0f);
    while (SmdGetObjPtr(0x21)->pos.z > down_end) {
        speed += (down_speed - speed) * 0.1f;
        SmdGetObjPtr(0x20)->ang.x += speed;
        float move = speed * radius;
        SmdGetObjPtr(0x21)->pos.z += move;
        SmdGetObjPtr(0x20)->pos.z += move;
        pPL->pos.z += move;
        SceSleep(1);
    }
    SndCall(6, 2, &SmdGetObjPtr(0x21)->pos, 0, 0x80000000, NULL);
    pPL->atari_info.on();
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void liftUp()
{
    float radius = 2244.0f;
    float speed = 0.0f;

    RMF_ON(RMF_LIFT_UP);
    SceEventStart(false);
    pPL->setNoSuspend(1);
    if (pSUB) {
        pSUB->setNoSuspend(1);
        pSUB->atari_info.on();
        SubCharCtrl(SCC_MODE_STAY, 0);
        SCF_ON(SCENARIO_FLAG_18);
    }
    SceAtSetEnable(5, false);
    SceAtSetEnable(6, false);
    SmdGetObjPtr(0x20)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x21)->be_flag |= BE_MOVE;
    CamCtrl.CutCall(2);
    SndCall(6, 1, &SmdGetObjPtr(0x21)->pos, 0, 0x80000000, NULL);
    pPL->setPos(0.0f, 0.0f, -31958.0f);
    while (SmdGetObjPtr(0x21)->pos.z < up_end) {
        speed += (up_speed - speed) * 0.1f;
        SmdGetObjPtr(0x20)->ang.x += speed;
        float move = speed * radius;
        SmdGetObjPtr(0x21)->pos.z += move;
        SmdGetObjPtr(0x20)->pos.z += move;
        pPL->pos.z += move;
        SceSleep(1);
    }
    SndCall(6, 2, &SmdGetObjPtr(0x21)->pos, 0, 0, NULL);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The two push one of the heavy doors open and go through. */
static void doorPush(int no)
{
    cPlayer* pl = pPL;

    if (!CheckDoorJumpWithAshley()) {
        cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
        SceExit();
    }
    cObj* door = SetObjSmd(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), vecZero, vecZero, 0x10, true);
    SmdGetObjPtr(0x1E)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x1F)->be_flag &= ~BE_TRANS;
    Vec pos;
    if (no == 0) {
        pos = push_pos[0];
    } else {
        pos = push_pos[1];
    }
    door->be_flag |= BE_MOVE;
    SndStrReq(1, 0xE4, 0x80000003, 0, 0, 0.0f);
    SceEventStart(false);
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    SubCharCtrl(SCC_MODE_EVENT, 0);
    setPosAng(pPL, pos, vecZero);
    if (pSUB) {
        setPosAng(pSUB, pos, vecZero);
    }
    setPosAng(door, pos, vecZero);
    pPL->setNoSuspend(1);
    if (pSUB) {
        pSUB->setNoSuspend(1);
    }
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 31), NULL, 0, 1, 0);
    if (pSUB) {
        MotionSetCore(pSUB, &pSUB->motion, (void*)DataAdr(pG->room_data, 32), NULL, 0, 1, 0);
    }
    door->motionSet(DataAdr(pG->room_data, 33), 10, 0, 1, 0);

    int time = 0;
    for (int i = 0; i < 115; i++) {
        if (pG->sub_costume == 2) {
            if (pSUB) {
                if (time == 1) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (time == 15) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (time == 30) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (time == 60) {
                    SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
                }
            }
            time++;
        }
        SceSleep(1);
    }
    SndCall(6, 3, &pPL->pos, 0, 0, NULL);
    SndCall(6, 4, &pPL->pos, 0, 0, NULL);
    SceSleep(50);
    FadeOut(2, 15);
    SceSleep(15);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    SceEventEnd(0);
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    if (no == 0) {
        SceAtDataReset(3);
        SceAtExecute(3);
    } else {
        SceAtDataReset(4);
        SceAtExecute(4);
    }
    SceExit();
}

/* They come out on the other side. */
static void doorArrive(int no)
{
    cPlayer* pl = pPL;

    if (!CheckDoorJumpWithAshley()) {
        cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
        SceExit();
    }
    cObj* door = SetObjSmd(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), vecZero, vecZero, 0x10, true);
    Vec pos;
    Vec ang = { 0.0f, -0.07f, 0.0f };
    SmdGetObjPtr(0x1E)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x1F)->be_flag &= ~BE_TRANS;
    if (no == 0) {
        pos = arrive_pos[0];
    } else {
        pos = arrive_pos[1];
    }
    door->be_flag |= BE_MOVE;
    SceEventStart(false);
    SndStrReq(1, 0xE5, 0x80000003, 0, 0, 0.0f);
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    SceSleep(1);
    SubCharCtrl(SCC_MODE_EVENT, 0);
    setPosAng(pPL, pos, ang);
    if (pSUB) {
        setPosAng(pSUB, pos, ang);
    }
    setPosAng(door, pos, ang);
    pPL->setNoSuspend(1);
    if (pSUB) {
        pSUB->setNoSuspend(1);
    }
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 36), NULL, 0, 1, 0);
    if (pSUB) {
        MotionSetCore(pSUB, &pSUB->motion, (void*)DataAdr(pG->room_data, 37), NULL, 0, 1, 0);
    }
    door->motionSet(DataAdr(pG->room_data, 38), 10, 0, 1, 0);
    SceSleep(20);
    SndCall(6, 3, &pPL->pos, 0, 0, NULL);
    SndCall(6, 4, &pPL->pos, 0, 0, NULL);

    int time = 20;
    for (int i = 0; i < 140; i++) {
        if (pG->sub_costume == 2) {
            if (pSUB) {
                if (time == 108) {
                    SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (time == 145) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
            }
            time++;
        }
        SceSleep(1);
    }
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    SubCharCtrl(SCC_MODE_FOLLOW, 1);
    ObjMgr.destroy(door);
    SmdGetObjPtr(0x1E)->be_flag |= BE_TRANS;
    SmdGetObjPtr(0x1F)->be_flag |= BE_TRANS;
    SceEventEnd(0);
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    if (no == 0) {
        pPL->setPos(-19403.0f, -2000.0f, -8345.0f);
        pPL->setAng(0.0f, 1.7f, 0.0f);
        if (pSUB) {
            pSUB->setPos(-19697.0f, -2000.0f, -7950.0f);
            pSUB->setAng(0.0f, 1.75f, 0.0f);
        }
    } else {
        pPL->setPos(-61000.0f, -2000.0f, 246652.0f);
        pPL->setAng(0.0f, 1.67f, 0.0f);
        if (pSUB) {
            pSUB->setPos(-61850.0f, -2000.0f, 247150.0f);
            pSUB->setAng(0.0f, 1.83f, 0.0f);
        }
    }
    SceExit();
}

static void plJumpMove(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pPL->setNoSuspend(1);
        MotionSetCore(pPL, &pPL->motion, (void*)pl->mot_tbl[11], NULL, 0, 0x201, 0);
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
