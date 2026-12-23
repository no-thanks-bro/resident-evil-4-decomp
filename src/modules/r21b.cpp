/* Room 21b: the ride on the train with its two switches */
#include "flag_rsf.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em_hit.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "motion.h"
#include "obj_trolley.h"
#include "pl_sub.h"
#include "ps2snd.h"
#include "rnd.h"
#include "room.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R21B_SAVE_FLAG {
    RSF_WALL_OPEN = 0
};

/* What holds until the player leaves. */
enum R21B_ROOM_FLAG {
    RMF_CANCEL = 0,                  /* the player has skipped the scene */
    RMF_SWITCH_HIT_0 = 1,
    RMF_SWITCH_HIT_1 = 2
};

/* An enemy of a group, and when he comes to life */
struct R21B_SET {
    int no;                          /* 0x0: in the work memory, -1 = the end of the group */
    int list;                        /* 0x4: his line in the list */
    u32 frame;                       /* 0x8: of the way of the train */
};

struct R21B_AGAIN {
    int no;                          /* 0x0: in the work memory, -1 = the end */
    int list;                        /* 0x4: his line in the list */
    int is_set;                      /* 0x8 */
};

struct R21B_EM {
    cEmWrap em;                      /* 0x0 */
    int on;                          /* 0xC: he has come to life */
    /* size 0x10 */
};

struct R21B_WORK {
    cObjTrolley* trolley;            /* 0x000 */
    R21B_EM em[32];                  /* 0x004 */
    cEmHit* hit[2];                  /* 0x204: the two switches */
    int se_id;                       /* 0x20C */
    cSat* sat;                       /* 0x210 */
    /* size 0x214 */
};

static R21B_WORK* pWork;

static R21B_SET set_tbl0[] = { { 0, 0, 174 }, { 1, 1, 166 }, { 28, 61, 109 }, { -1, -1, 0 } };
static R21B_SET set_tbl1[] = { { 2, 2, 366 }, { 3, 3, 356 }, { 29, 62, 300 }, { -1, -1, 0 } };
static R21B_SET set_tbl2[] = {
    { 4, 4, 1081 }, { 5, 5, 1083 }, { 6, 6, 1078 }, { 30, 63, 1011 }, { 31, 64, 1053 }, { -1, -1, 0 }
};
static R21B_SET set_tbl3[] = { { 7, 7, 1927 }, { 8, 8, 1955 }, { 9, 9, 1927 }, { 10, 10, 1955 }, { -1, -1, 0 } };
static R21B_SET set_tbl4[] = { { 11, 11, 626 }, { 12, 12, 660 }, { 13, 13, 652 }, { -1, -1, 0 } };
static R21B_SET set_tbl5[] = { { 14, 14, 1088 }, { 15, 15, 1088 }, { 16, 16, 1096 }, { 17, 17, 1100 }, { -1, -1, 0 } };
static R21B_SET set_tbl6[] = { { 18, 32, 2058 }, { 19, 33, 2049 }, { 20, 34, 2067 }, { 21, 35, 2076 }, { -1, -1, 0 } };
static R21B_SET* set_tbl[] = { set_tbl0, set_tbl1, set_tbl2, set_tbl3, set_tbl4, set_tbl5, set_tbl6 };

static void setEmTask(int no);
static void stopTask();
static void switchTask(int no);
static void openTask();
static void openEventEnd();
static void doorTask();
static void bgmTask();
static void stopEvent();
static void stopEventEnd();

void R21bInit()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    pWork = (R21B_WORK*)mem_calloc(sizeof(R21B_WORK), NULL, 0, true, 13, 16);
    pWork->trolley = SetTrolley(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang);
    if (pWork->trolley) {
        u32 motion[9];
        motion[0] = DataAdr(pG->room_data, 33);
        motion[1] = DataAdr(pG->room_data, 34);
        motion[2] = DataAdr(pG->room_data, 35);
        motion[3] = DataAdr(pG->room_data, 36);
        motion[4] = DataAdr(pG->room_data, 37);
        motion[5] = DataAdr(pG->room_data, 38);
        motion[6] = DataAdr(pG->room_data, 39);
        motion[7] = DataAdr(pG->room_data, 40);
        motion[8] = DataAdr(pG->room_data, 41);
        pWork->trolley->setMotion(motion);
    }
    pWork->hit[0] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, NULL, 1);
    pWork->hit[0]->setParent((cEm*)SmdGetObjPtr(0xC8), 0, 0);
    YarareInit(pWork->hit[0], 0.0f, 0.0f, 0.0f, 400.0f, 0.0f, 0, 1);
    if (RSF_CK(pG->room_no, RSF_WALL_OPEN)) {
        SmdGetObjPtr(0xB9)->be_flag &= ~BE_TRANS;
        SceAtSetEnable(2, false);
        SmdGetObjPtr(0xAF)->be_flag &= ~BE_TRANS;
        SceAtSetEnable(3, false);
    } else {
        SceAtDataSet_exec(0x80, SCE_LEVEL_ANY, 0, (void*)openTask, NULL, 1);
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)doorTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)stopEvent, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)setEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)setEmTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
    }
    PlRegistMotion(0, 0, 0, 0, 0, 0, 0, 0, DataAdr(pG->room_data, 42), DataAdr(pG->room_data, 43),
                   DataAdr(pG->room_data, 44), DataAdr(pG->room_data, 45));
    pWork->sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &pos, 7);
    SCF_ON(SCENARIO_FLAG_5B);
}

void R21bMain()
{
    if (pWork->hit[0]->ckStatus() == 1) {
        SceExec(SCE_TASK_ANY, (void*)switchTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (pWork->trolley->ckStop() == 1 && pWork->hit[1] && pWork->hit[1]->ckStatus() == 1) {
        SceExec(SCE_TASK_ANY, (void*)switchTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
    }
}

/* Sets the enemies of a group; each comes to life when the train is near him. */
static void setEmTask(int no)
{
    R21B_SET* set;
    int wait;

    for (set = set_tbl[no]; set->no != -1; set++) {
        pWork->em[set->no].em.setEm(set->list, 5, false, true, false);
        pWork->em[set->no].em.getPtr();
    }
    do {
        wait = 0;
        for (set = set_tbl[no]; set->no != -1; set++) {
            R21B_EM* em = &pWork->em[set->no];
            if (!em->on) {
                if (pWork->trolley->motion.seq_frame >= set->frame) {
                    em->em.setFlag(1);
                    em->on = 1;
                } else {
                    wait = 1;
                }
            }
        }
        SceSleep(1);
    } while (wait);
    if (no >= 1 && no <= 5 && no != 3) {
        SceExec(SCE_TASK_ANY, (void*)setEmTask, (void*)(no + 1), 0, SCE_PRIORITY_2, NULL);
    }
    SceExit();
}

/* The train has stopped on its way: enemies come until the player hits the second switch. */
static void stopTask()
{
    R21B_AGAIN again[7] = {
        { 22, 54, 0 }, { 23, 55, 0 }, { 24, 56, 0 }, { 25, 57, 0 }, { 26, 58, 0 }, { 27, 59, 0 }, { -1, -1, 0 }
    };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    u32 count = 0;

    while (!pWork->trolley->ckStop()) {
        SceSleep(1);
    }
    pWork->hit[1] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, NULL, 1);
    pWork->hit[1]->setParent((cEm*)SmdGetObjPtr(0xC9), 0, 0);
    YarareInit(pWork->hit[1], 0.0f, 0.0f, 0.0f, 400.0f, 0.0f, 0, 1);
    u32 max = isEasy() ? 6 : 12;
    while (pWork->trolley->ckStop() == 1) {
        if (count <= max && (u32)SceCountEmAlive(0x10, 0x20) < 6) {
            for (R21B_AGAIN* p = again; p->no != -1; p++) {
                if (!p->is_set) {
                    if (Rnd() & 1) {
                        pWork->em[p->no].em.setEm(p->list, 5, false, true, false);
                        pWork->em[p->no].em.setFlag(1);
                        pWork->em[p->no].em.getPtr();
                        p->is_set = 1;
                        count++;
                        break;
                    }
                } else if (pWork->em[p->no].em.ckResetEnable() == 1) {
                    pWork->em[p->no].em.setReset();
                    pWork->em[p->no].em.setFlag(1);
                    count++;
                    break;
                }
            }
        }
        SceSleep(1);
    }
    SceSleep(30);
    SceExec(SCE_TASK_ANY, (void*)setEmTask, (void*)4, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* A switch is hit: it falls over and the train goes on. */
static void switchTask(int no)
{
    cObj* obj;
    Vec* pos;

    if (no == 0) {
        if (RMF_CK(RMF_SWITCH_HIT_0)) {
            SceExit();
        }
        RMF_ON(RMF_SWITCH_HIT_0);
        obj = SmdGetObjPtr(0xC8);
        pos = &obj->pos;
        if (pWork->sat) {
            pWork->sat->flag &= ~0x4;
        }
    } else {
        if (RMF_CK(RMF_SWITCH_HIT_1)) {
            SceExit();
        }
        RMF_ON(RMF_SWITCH_HIT_1);
        obj = SmdGetObjPtr(0xC9);
        pos = &obj->pos;
    }
    EstSet(NULL, 0xFFFFFFFF, pos, NULL, 1, 0x12, 0, 0, NULL, NULL);
    if (obj) {
        obj->be_flag |= BE_MOVE;
        RoomSeCall(4, pos, 0, 0, NULL);
        while (obj->ang.x <= PI / 2) {
            obj->ang.x += PI / 40;
            SceSleep(1);
        }
        obj->ang.x = PI / 2;
        SceSleep(2);
        obj->be_flag &= ~BE_MOVE;
    }
    if (no == 0) {
        while (!SceAtHitCheck(6)) {
            SceSleep(1);
        }
        pWork->trolley->setStart();
    } else {
        pWork->trolley->set2ndStart();
    }
    SceExit();
}

/* The player takes the item: the wall in front of the way out opens. */
static void openTask()
{
    cObj* wall = SmdGetObjPtr(0xB9);
    u32 item = 0x80;

    SceAtDataReset(item);
    SceAtExecute(item);
    while (!SceAtItemFlgCk(item)) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_WALL_OPEN);
    SceEventStart(true);
    wall->be_flag |= BE_MOVE;
    pWork->se_id = 0;
    SceSetEventCancel(true, (void*)openEventEnd, NULL, RMF_CANCEL, true);
    CamCtrl.CutCall(1);
    pWork->se_id = RoomSeCall(5, &wall->pos, 0, 0, NULL);
    while (wall->pos.x >= -203450.0f) {
        wall->pos.x -= 50.0f;
        SceSleep(1);
    }
    wall->pos.x = -203450.0f;
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openEventEnd();
}

static void openEventEnd()
{
    cObj* wall = SmdGetObjPtr(0xB9);

    if (RMF_CK(RMF_CANCEL)) {
        if (pWork->se_id) {
            SndStop(pWork->se_id, 0);
            pWork->se_id = 0;
        }
    }
    wall->be_flag &= ~BE_TRANS;
    wall->be_flag &= ~BE_MOVE;
    SceAtSetEnable(2, false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void doorTask()
{
    cObj* door = SmdGetObjPtr(0xAF);

    SceAtSetEnable(4, false);
    door->be_flag |= BE_MOVE;
    RoomSeCall(6, NULL, 0, 0, NULL);
    while (door->pos.x > -203800.0f) {
        door->pos.x -= 60.0f;
        SceSleep(1);
    }
    door->pos.x = -203800.0f;
    SceAtSetEnable(3, false);
    SceExit();
}

static void bgmTask()
{
    while (pWork->trolley->motion.seq_frame <= 80.0f) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 0, true);
    while (!SceAtHitCheck(5)) {
        SceSleep(1);
    }
    SceExit();
}

/* An enemy throws the second switch back: the train stops. */
static void stopEvent()
{
    cObj* lever = SmdGetObjPtr(0xC9);
    cEmWrap em;

    lever->ang.x = PI / 2;
    lever->be_flag |= BE_MOVE;
    while (pWork->trolley->motion.seq_frame <= 1878.0f) {
        SceSleep(1);
    }
    SceEventStart(true);
    SndSePause(1, -1);
    if (em.setEm(0x13, 5, false, true, false) == true) {
        em.setNoSuspend(true);
        em.getPtr();
    }
    CamCtrl.CutCall(2);
    pWork->se_id = 0;
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)stopEventEnd, NULL, RMF_CANCEL, true);
    SceSleep(5);
    pWork->se_id = RoomSeCall(4, &lever->pos, 0, 0, NULL);
    while (lever->ang.x > 0.0f) {
        lever->ang.x -= PI / 40;
        SceSleep(1);
    }
    lever->ang.x = 0.0f;
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    stopEventEnd();
}

static void stopEventEnd()
{
    cObj* lever = SmdGetObjPtr(0xC9);

    if (RMF_CK(RMF_CANCEL)) {
        if (pWork->se_id) {
            SndStop(pWork->se_id, 0);
            pWork->se_id = 0;
        }
    }
    lever->ang.x = 0.0f;
    CamCtrl.Comeback(0);
    SndSePause(0, -1);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)stopTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}
