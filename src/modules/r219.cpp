/* Room 219: the two heavy doors that the player and Ashley push open together, and a box */
#include "fade_white.h"
#include "flag_rsf.h"
#include "est.h"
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

/* What the game remembers of this room. */
enum R219_SAVE_FLAG {
    RSF_BOX_OPEN = 1
};

struct R219_WORK {
};

static R219_WORK* pWork;

/* Where the two stand at a door, before it and when they come in */
static Vec push_pos[2] = { { 0.0f, -200.0f, -9782.0f }, { -81480.38f, -200.0f, -351366.0f } };
static Vec arrive_pos[2] = { { -81575.8f, -200.0f, -332041.94f }, { -19665.783f, -200.0f, -9782.0f } };

static void doorPush(int no);
static void doorArrive(int no);
static void openBox(int no, bool opened);
static void openBoxTask(int no);
static void setOpenedBox(int no);

void R219Init()
{
    SYS_OFF(SYSTEM_FLAG_14);
    pWork = (R219_WORK*)mem_calloc(sizeof(R219_WORK), NULL, 0, true, 13, 16);
    SmdGetObjPtr(0x27)->overlay_kind = 2;
    SmdGetObjPtr(0x27)->field_0x15f = 0x10;
    SmdGetObjPtr(0x27)->overlay_rate = 0x40;
    pPL->ot_kind = 1;
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)doorPush, NULL, 1);
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)doorPush, (void*)1, 1);
    if (pG->room_no_old == 0x219 && pG->part == 1) {
        SceExec(SCE_TASK_ANY, (void*)doorArrive, NULL, 0, SCE_PRIORITY_2, NULL);
    } else if (pG->room_no_old == 0x219 && pG->part == 2) {
        SceExec(SCE_TASK_ANY, (void*)doorArrive, (void*)1, 0, SCE_PRIORITY_2, NULL);
    }
    if ((pG->room_no_old == 0x219 && pG->part == 2) || pG->room_no_old == 0x201) {
        SndRoomBgmStart(0, 0);
    }
    SceSetItemEvent(4, 0x84, RSF_BOX_OPEN, 3, (void*)openBoxTask, (void*)setOpenedBox, NULL, false);
    SceAtPtr(4)->act_type = ACTION_TYPE_CHECK;
    EstSet(NULL, -1, NULL, NULL, 1, 1, 0xC01, 0, NULL, NULL);
}

/* The two push the door open together and go through. */
static void doorPush(int no)
{
    cPlayer* pl = pPL;

    if (!CheckDoorJumpWithAshley()) {
        cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
        SceExit();
    }
    cObj* door = SetObjSmd(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), vecZero, vecZero, 0x10, true);
    Vec pos;
    Vec ang0 = { 0.0f, 0.0f, 0.0f };
    Vec ang1 = { 0.0f, PI / 2, 0.0f };
    Vec ang;
    SmdGetObjPtr(0x18)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x19)->be_flag &= ~BE_TRANS;
    if (no == 0) {
        pos = push_pos[0];
        ang = ang0;
    } else {
        pos = push_pos[1];
        ang = ang1;
    }
    door->be_flag |= BE_MOVE;
    SceEventStart(false);
    SndStrReq(1, 0xE4, 0x80000003, 0, 0, 0.0f);
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    SubCharCtrl(SCC_MODE_EVENT, 0);
    if (pSUB) {
        pSUB->beginEvent(0);
    }
    setPosAng(pPL, pos, ang);
    if (pSUB) {
        setPosAng(pSUB, pos, ang);
    }
    setPosAng(door, pos, ang);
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
        SceAtDataReset(2);
        SceAtExecute(2);
    } else {
        SceAtDataReset(3);
        SceAtExecute(3);
    }
    SceExit();
}

/* The two come in on the other side. */
static void doorArrive(int no)
{
    cPlayer* pl = pPL;

    if (!CheckDoorJumpWithAshley()) {
        cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
        SceExit();
    }
    cObj* door = SetObjSmd(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), vecZero, vecZero, 0x10, true);
    Vec pos;
    Vec ang0 = { 0.0f, PI / 2 - 0.07f, 0.0f };
    Vec ang1 = { 0.0f, -0.07f, 0.0f };
    Vec ang;
    SmdGetObjPtr(0x18)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x19)->be_flag &= ~BE_TRANS;
    if (no == 0) {
        pos = arrive_pos[0];
        ang = ang0;
    } else {
        pos = arrive_pos[1];
        ang = ang1;
    }
    door->be_flag |= BE_MOVE;
    SceEventStart(false);
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    SceSleep(1);
    SndStrReq(1, 0xE5, 0x80000003, 0, 0, 0.0f);
    SubCharCtrl(SCC_MODE_EVENT, 0);
    if (pSUB) {
        pSUB->beginEvent(0);
    }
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
        pSUB->endEvent(0);
    }
    ObjMgr.destroy(door);
    SmdGetObjPtr(0x18)->be_flag |= BE_TRANS;
    SmdGetObjPtr(0x19)->be_flag |= BE_TRANS;
    SceEventEnd(0);
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    if (no == 0) {
        pPL->setPos(-78700.0f, 0.0f, -351315.0f);
        pPL->setAng(0.0f, 3.02f, 0.0f);
        if (pSUB) {
            pSUB->setPos(-79287.0f, 0.0f, -351366.0f);
            pSUB->setAng(0.0f, -3.02f, 0.0f);
        }
    } else {
        pPL->setPos(0.0f, 0.0f, -6314.0f);
        pPL->setAng(0.0f, 0.0f, 0.0f);
        if (pSUB) {
            pSUB->setPos(-593.0f, 0.0f, -7130.0f);
            pSUB->setAng(0.0f, 0.3f, 0.0f);
        }
    }
    SubCharCtrl(SCC_MODE_FOLLOW, 1);
    SceExit();
}

void R219Main()
{
}

static void openBox(int no, bool opened)
{
    OpenBoxMain(OPEN_BOX_FALL_TILT, opened, 0x15, 0x17, -1, -1);
    cObj* lid = SmdGetObjPtr(0x17);
    if (lid) {
        lid->pos.x = -85522.0f;
        lid->pos.y = 45.0f;
        lid->pos.z = -353737.0f;
        lid->ang.x = 1.28598f;
        lid->ang.y = -0.072f;
        lid->ang.z = 1.57173f;
        lid->parts->ang.x = 0.0f;
        lid->parts->ang.y = 0.0f;
        lid->parts->ang.z = 0.0f;
        setPosAng(lid, lid->pos, lid->ang);
    }
    SmdSetTrans(0x2D, 0);
}

static void openBoxTask(int no)
{
    openBox(no, false);
}

static void setOpenedBox(int no)
{
    openBox(no, true);
    SceExit();
}
