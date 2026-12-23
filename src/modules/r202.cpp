/* Room 202: the catapults on the walls, the tower they hit and the gate that the player lifts */
#include "new.h"
#include "flag_rsf.h"
#include "act_btn.h"
#include "area.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_rock.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "route.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "st2.h"
#include "sub.h"
#include "ps2scheduler.h"
#include "vu0math.h"

#define CATAPULT_NUM 4
#define CATAPULT_AREA_MAX 4

/* What the game remembers of this room. */
enum R202_SAVE_FLAG {
    RSF_GATE_UP = 0,
    RSF_AMBUSH_DONE = 1,             /* the gate behind the player is broken */
    RSF_TOWER_HIT = 2,
    RSF_BOX_OPEN_0 = 4,
    RSF_BOX_OPEN_1 = 5,
    RSF_EM_SET = 6,
    RSF_START_DONE = 7
};

/* What holds until the player leaves. */
enum R202_ROOM_FLAG {
    RMF_CATAPULTS_ON = 0,
    RMF_TOWER_ROCK_THROWN = 6,
    RMF_ASHLEY_APART = 7,            /* she did not come along: she is made again behind the scene */
    RMF_ASHLEY_FAR = 8,
    RMF_ASHLEY_AT_PLAYER = 9,
    RMF_ASHLEY_ABOVE = 10
};

/* A catapult and the one who serves it. */
class cCatapult {
public:
    u32 em_no;                       /* 0x00: his line in the list of the stage */
    cEmWrap em;                      /* 0x04 */
    cEmRock* rock;                   /* 0x10 */
    cObj* obj;                       /* 0x14 */
    u32 step;                        /* 0x18 */
    int timer;                       /* 0x1C */
    u8 thrown;                       /* 0x20 */
    u8 ready;                        /* 0x21: the rock lies on it */
    u8 is_target;                    /* 0x22: it throws at `target`, not at the player */
    Vec target;                      /* 0x30 */
    u8 on;                           /* 0x40 */
    u8 field_0x41;                   /* 0x41 */
    s8 area[CATAPULT_AREA_MAX];      /* 0x42: where the player must be */
    s8 hit_area[CATAPULT_AREA_MAX];  /* 0x46: where the rock comes down then, -1 = near him */
    u8 area_num;                     /* 0x4A */
    u8 area_no;                      /* 0x4B: the one in which he is */
    u8 is_near;                      /* 0x4C: the player is where this one throws first */
    u8 is_next;                      /* 0x4D: it may throw as well */
    float speed;                     /* 0x50 */
    SCE_TASK* set_task;              /* 0x54 */
    SCE_TASK* throw_task;            /* 0x58 */
    u8 is_eff;                       /* 0x5C: the rock burns */

    void setNewArea(int area_, int hit_area_);
    void move();
    int checkHitArea();
    void setRock();
    void throwRock();
};

/* One who goes from one place to another and back. */
class cPatrol : public cEmWrap {
public:
    u32 pos_no;                      /* 0x0C */
    Vec pos[2];                      /* 0x10 */

    void getNextTarget(tagVec& target);
};

struct R202_WORK {
    cCatapult catapult[CATAPULT_NUM]; /* 0x00 */
    int wait;                        /* 0x180: until the next rock */
    cObj* gate[2];                   /* 0x184 */
    cObj* handle;                    /* 0x18C */
    cObj* gate_wall;                 /* 0x190 */
    cObj* tower;                     /* 0x194 */
    float gate_y[3];                 /* 0x198: how high they are when the gate is open */
    SCE_TASK* catapult_task;         /* 0x1A4 */
    u8 field_0x1a8[0x28];            /* 0x1A8 */
    cEmWrap leader;                  /* 0x1D0 */
    cPatrol patrol[2];               /* 0x1E0 */
    u32 str_id;                      /* 0x240 */
    cSat* gate_eat;                  /* 0x244 */
    SCE_TASK* no_damage_task;        /* 0x248 */
};

static R202_WORK* pWork;

static void startEventEnd();
static void startEvent();
static void setEmTask();
static void openBox(int no, bool opened);
static void setOpenedBox(int no);
static void openBoxTask(int no);
static void songTask(int is_again);
static void patrolTask(cEmWrap* em);
static void setPatrol();
static void ambushTask();
static void handleTask();
static void setTower(int broken);
static void towerTask(cEmRock* rock);
static void towerEventEnd();
static void towerEvent();
static void noDamageTask();
static void setCatapult();
static void catapultTask();
static void deleteCatapult();
static void setNextCatapult();
static void setRockTask(cCatapult* catapult);
static void throwRockTask(cCatapult* catapult);
static void getPosNearPlayer(Vec* pos);

static const Vec handle_pos = { 19974.0f, 11555.0f, -21476.0f };
static const Vec rock_pos = { 0.0f, 800.0f, -2400.0f };

void R202Init()
{
    pWork = (R202_WORK*)mem_calloc(sizeof(R202_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        setCatapult();
        if (!RSF_CK(pG->room_no, RSF_TOWER_HIT)) {
            SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)towerEvent, NULL, 1);
            setTower(0);
        } else {
            setTower(1);
            SceExec(SCE_TASK_ANY, (void*)songTask, NULL, 0, SCE_PRIORITY_2, NULL);
            RMF_ON(RMF_CATAPULTS_ON);
            pWork->leader.setPtr(0x2A, 2, false);
            pWork->leader.setFlag(1);
        }
    } else {
        setTower(1);
    }
    Vec handle_ang = { 0.0f, 0.0f, 0.0f };
    pWork->handle = SetObjSmd(DataAdr(pG->room_data, 42), DataAdr(pG->room_data, 43), handle_pos, handle_ang, 0x10, true);
    pWork->gate[0] = SmdGetObjPtr(0x33);
    pWork->gate[1] = SmdGetObjPtr(0x34);
    pWork->gate_wall = SmdGetObjPtr(0x68);
    pWork->gate[0]->be_flag |= BE_MOVE;
    pWork->gate[1]->be_flag |= BE_MOVE;
    pWork->gate_wall->be_flag |= BE_MOVE;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    pWork->gate_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    if (!RSF_CK(pG->room_no, RSF_GATE_UP)) {
        pWork->gate_y[1] = pWork->gate[1]->pos.y;
        pWork->gate_y[0] = pWork->gate[0]->pos.y;
        pWork->gate_y[2] = pWork->gate_wall->pos.y;
        pWork->gate[1]->pos.y -= 7539.0f;
        pWork->gate[0]->pos.y -= 7539.0f;
        pWork->gate_wall->pos.y -= 7539.0f;
        pos.y = -7539.0f;
        pWork->gate_eat->setCoord(pos, ang);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)handleTask, NULL, 4);
        SceAtSetEnable(0x15, true);
        SceAtSetEnable(0x16, false);
        setPatrol();
    } else if (!RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)ambushTask, NULL, 1);
        SmdGetObjPtr(0x25)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0x6A)->be_flag &= ~BE_TRANS;
        SceAtSetEnable(0x15, false);
        SceAtSetEnable(0x16, false);
        setPatrol();
    } else {
        SceAtSetEnable(3, false);
        SmdGetObjPtr(0x25)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0x6A)->be_flag |= BE_TRANS;
        SceAtSetEnable(0x11, false);
        SceAtSetEnable(0x15, false);
        SceAtSetEnable(0x16, true);
        if (Flg_ck(pG->em_die_flag[2], 48) || Flg_ck(pG->em_die_flag[3], 48) || Flg_ck(pG->em_die_flag[4], 30)) {
            switch (pG->em_list_no) {
            case 2:
                EmListSetAlive(0x30, false);
                break;
            case 3:
                EmListSetAlive(0x30, false);
                break;
            case 4:
                EmListSetAlive(0x1E, false);
                break;
            }
        }
    }
    pWork->tower = ObjMgr.create(cObjMgr::ID_SCR);
    pWork->tower->pos.x = 20221.0f;
    pWork->tower->pos.y = 0.0f;
    pWork->tower->pos.z = -26500.0f;
    pWork->tower->atari_info.init(0.0f, 0.0f, 0.0f, 0.0f, 3000.0f, 3000.0f, 50000.0f, 0, 0x10, 0);
    SceSetItemEvent(0x13, 0x81, RSF_BOX_OPEN_0, 6, (void*)openBoxTask, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(0x14, 0x83, RSF_BOX_OPEN_1, 7, (void*)openBoxTask, (void*)setOpenedBox, (void*)1, false);
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceAtDataSet_exec(0x17, SCE_LEVEL_ANY, 0, (void*)setEmTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceAtDataSet_exec(0x18, SCE_LEVEL_ANY, 0, (void*)startEvent, NULL, 1);
    }
}

void R202Main()
{
}

static void startEventEnd()
{
    SndStrReq(pWork->str_id, 4, 200, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void startEvent()
{
    RSF_ON(pG->room_no, RSF_START_DONE);
    SceSetEventCancel(true, (void*)startEventEnd, NULL, -1, true);
    pWork->str_id = SndStrReq(0, 0x18, 0x80000003, 0, 0, 0.0f);
    SceEventStart(true);
    EffectEventDelete();
    CamCtrl.CutCall(8);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    startEventEnd();
}

static void setEmTask()
{
    RSF_ON(pG->room_no, RSF_EM_SET);
    cEmWrap em0;
    cEmWrap em1;
    em0.setEm(0x49, 2, false, true, true);
    em1.setEm(0x4A, 2, false, true, true);
    em0.setFindPL();
    em1.setFindPL();
    SceExit();
}

/* The two boxes; `opened` = without the movement. */
static void openBox(int no, bool opened)
{
    cObj* obj = NULL;
    Vec ang = { 0.0f, 0.0f, 0.0f };

    switch (no) {
    case 0:
        obj = SmdGetObjPtr(0x7A);
        ang.x = -1.7f;
        break;
    case 1:
        obj = SmdGetObjPtr(0x7C);
        ang.z = 1.7f;
        break;
    default:
        SceExit();
        break;
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
        if (opened == true) {
            obj->parts->ang = ang;
        } else {
            Vec add;

            PSVECScale(&ang, &add, 1.0f / 30.0f);
            SndCall(6, 0x5B, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                if (obj) {
                    PSVECAdd(&obj->parts->ang, &add, &obj->parts->ang);
                }
                SceSleep(1);
            }
        }
    }
}

static void setOpenedBox(int no)
{
    openBox(no, true);
    SceExit();
}

static void openBoxTask(int no)
{
    openBox(no, false);
}

/* The song goes on until all of them are dead. */
static void songTask(int is_again)
{
    if (!is_again) {
        while (SceCkFindPL(NULL) != true) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 3, true);
        for (;;) {
            if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
                break;
            }
            SceSleep(1);
        }
    }
    while (SceCountEmAlive(0x10, 0x20)) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

void cPatrol::getNextTarget(tagVec& target)
{
    pos_no++;
    if (pos_no >= 2) {
        pos_no = 0;
    }
    target = pos[pos_no];
}

static void patrolTask(cEmWrap* em)
{
    cPatrol* patrol = (cPatrol*)em;
    Vec pos;

    patrol->getNextTarget(pos);
    em->setGoto(&pos, 6);
    SceSleep(1);
    while (!RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        if (em->isAlive() == true) {
            if (em->ckFindPL() == true) {
                break;
            }
            if (!em->ckGoto()) {
                patrol->getNextTarget(pos);
                em->setGoto(&pos, 6);
            }
        }
        SceSleep(1);
    }
    SceExit();
}

static void setPatrol()
{
    Vec pos0 = { 13401.0f, 3200.0f, -22270.0f };
    Vec pos1 = { 6305.0f, 3200.0f, -22288.0f };
    Vec pos2 = { 6564.0f, 3200.0f, -23599.0f };
    Vec pos3 = { 13910.0f, 3200.0f, -23208.0f };

    pWork->patrol[0].setEm(0x2C, 2, false, true, true);
    pWork->patrol[0].pos_no = 1;
    pWork->patrol[0].pos[0] = pos0;
    pWork->patrol[0].pos[1] = pos1;
    pWork->patrol[1].setEm(0x32, 2, false, true, true);
    pWork->patrol[1].pos_no = 0;
    pWork->patrol[1].pos[0] = pos2;
    pWork->patrol[1].pos[1] = pos3;
    if (pWork->patrol[0].isAlive() == true) {
        SceExec(SCE_TASK_ANY, (void*)patrolTask, &pWork->patrol[0], 0, SCE_PRIORITY_2, NULL);
    }
    if (pWork->patrol[1].isAlive() == true) {
        SceExec(SCE_TASK_ANY, (void*)patrolTask, &pWork->patrol[1], 0, SCE_PRIORITY_2, NULL);
    }
}

/* The gate behind the player breaks, more enemies come in. */
static void ambushTask()
{
    SceEventStart(false);
    RSF_ON(pG->room_no, RSF_AMBUSH_DONE);
    Flg_on(pG->door_flag, 50);
    deleteCatapult();
    pPL->setNoSuspend(1);
    if (pSUB) {
        if (!(SubCharGetStatus() & 0x2000000)) {
            pSUB->setNoSuspend(1);
            pSUB->endEvent(0);
        } else {
            RMF_ON(RMF_ASHLEY_APART);
            if (RouteCkPosToPosDis(&pPL->pos, &pSUB->pos) > 10000.0f) {
                RMF_ON(RMF_ASHLEY_FAR);
            } else if (SceAtHitCheck(0x19) == true) {
                RMF_ON(RMF_ASHLEY_AT_PLAYER);
            } else {
                RMF_ON(RMF_ASHLEY_ABOVE);
            }
        }
    }
    CamCtrl.CutCall(5);
    SceSleep(20);
    SceAtSetEnable(0x11, false);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 4, 1, 0, NULL, NULL);
    SndCall(6, 9, NULL, 0, 0, NULL);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 5, 1, 0, NULL, NULL);
    SceSleep(35);
    SndCall(6, 10, NULL, 0, 0, NULL);
    SmdGetObjPtr(0x25)->be_flag &= ~BE_TRANS;
    SceSleep(10);
    if (!RMF_CK(RMF_ASHLEY_APART)) {
        if (SceAtHitCheck(0x10) == true && pSUB) {
            Vec pos = pSUB->pos;

            pos.z -= 100.0f;
            pSUB->hp = 1;
            PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 3, 5000.0f);
            SceSleep(10);
            if (pSUB->hp <= 0) {
                SceExit();
            }
        }
    }
    SceSleep(60);
    SmdGetObjPtr(0x6A)->be_flag |= BE_TRANS;
    SceSleep(60);
    SceDestroyEm(0x10, 0x20);
    MODULE_DAT* module = SearchEmModule(0x11);
    if (module) {
        EspDataRelease(0x10, 0, 1);
        InitModule(module);
    }
    if (pSUB && RMF_CK(RMF_ASHLEY_APART)) {
        EmMgr.destroy(pSUB);
    }
    SceSleep(2);
    setEm(0x30, 2, false, true, true);
    EmListSetAlive(0x30, true);
    if (RMF_CK(RMF_ASHLEY_APART)) {
        SubCharInit(1, pPL->pos, pPL->ang.y);
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
    CamCtrl.Comeback(0);
    SceAtSetEnable(3, false);
    SceAtSetEnable(0x16, true);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    SceEventEnd(0);
    if (pSUB) {
        if (RMF_CK(RMF_ASHLEY_APART)) {
            if (RMF_CK(RMF_ASHLEY_FAR)) {
                pSUB->setPos(-6366.0f, 6600.0f, -39153.0f);
            } else if (RMF_CK(RMF_ASHLEY_AT_PLAYER)) {
                pSUB->setPos(pPL->pos);
            } else {
                pSUB->setPos(3215.0f, 9032.0f, -27553.0f);
            }
            SubCharCtrl(SCC_MODE_FOLLOW, 0);
        }
    }
    SceSleep(30);
    SceExec(SCE_TASK_ANY, (void*)songTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The player turns the handle and lifts the gate, the faster the quicker he presses the button. */
static void handleTask()
{
    SceAtSetEnable(2, false);

    int power = 0;
    int speed_old = 0;
    int count = 0;

    pPL->beginEvent(0);
    PlSetHand(1, 0);
    pWork->handle->beginEvent(0);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 33), 3, 0, 5, DataAdr(pG->room_data, 34));
    pWork->handle->motionSet(DataAdr(pG->room_data, 44), 3, 0, 5, DataAdr(pG->room_data, 45));
    CamCtrl.CutCall(3);

    {
        Vec pos = { 516.5f, 0.0f, -500.0f };

        PSMTXMultVec(pWork->handle->mat, &pos, &pos);
        pos.y = pPL->pos.y;
        pPL->ang.y = pWork->handle->ang.y - PI / 2.0f;
        setPosAng(pPL, pos, pPL->ang);
    }
    for (;;) {
        if (!(PlGetStatus() & 0x20000) || (Key.trg & 0x40000000)) {
            break;
        }
        if (STA_CK(STATUS_FLAG_0B)) {
            break;
        }
        count++;
        if (count > 8) {
            count = 8;
            power -= 5;
            if (power < 0) {
                power = 0;
            }
        }
        int speed = power / 20;
        if (speed > 7) {
            speed = 7;
        }
        if (speed != speed_old) {
            u16* seq;
            u32 handle_seq;

            speed_old = speed;
            switch (speed) {
            case 0:
            default:
                seq = (u16*)DataAdr(pG->room_data, 34);
                handle_seq = DataAdr(pG->room_data, 45);
                break;
            case 1:
                seq = (u16*)DataAdr(pG->room_data, 35);
                handle_seq = DataAdr(pG->room_data, 46);
                break;
            case 2:
                seq = (u16*)DataAdr(pG->room_data, 36);
                handle_seq = DataAdr(pG->room_data, 47);
                break;
            case 3:
                seq = (u16*)DataAdr(pG->room_data, 37);
                handle_seq = DataAdr(pG->room_data, 48);
                break;
            case 4:
                seq = (u16*)DataAdr(pG->room_data, 38);
                handle_seq = DataAdr(pG->room_data, 49);
                break;
            case 5:
                seq = (u16*)DataAdr(pG->room_data, 39);
                handle_seq = DataAdr(pG->room_data, 50);
                break;
            case 6:
                seq = (u16*)DataAdr(pG->room_data, 40);
                handle_seq = DataAdr(pG->room_data, 51);
                break;
            case 7:
                seq = (u16*)DataAdr(pG->room_data, 41);
                handle_seq = DataAdr(pG->room_data, 52);
                break;
            }
            float rate = pPL->motion.seq_frame / pPL->motion.seq_max_frame;
            u32 max = *seq;
            u32 frame = (u32)(max * rate) + 1;
            if (frame >= max) {
                frame = 0;
            }
            pPL->cModel::motionSet(DataAdr(pG->room_data, 33), 3, frame, 5, (u32)seq);
            pWork->handle->motionSet(DataAdr(pG->room_data, 44), 3, frame, 5, handle_seq);
        }
        if (MotionCheckCrossFrame(&pPL->motion, 0.0f) == 1) {
            SndCall(6, 0x35, NULL, 0, 0, NULL);
            SndCall(6, 7, NULL, 0, 0, NULL);
        }
        if (MotionCheckCrossFrame(&pPL->motion, 50.0f) == 1) {
            SndCall(6, 0x35, NULL, 0, 0, NULL);
            SndCall(6, 7, NULL, 0, 0, NULL);
        }
        if (MotionCheckCrossFrame(&pPL->motion, 100.0f) == 1) {
            SndCall(6, 0x35, NULL, 0, 0, NULL);
            SndCall(6, 7, NULL, 0, 0, NULL);
        }
        pWork->gate[1]->pos.y += (speed + 1) * 3.0f;
        pWork->gate[0]->pos.y += (speed + 1) * 3.0f;
        pWork->gate_wall->pos.y += (speed + 1) * 3.0f;
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pos.y = pWork->gate[1]->pos.y - pWork->gate_y[1];
        pWork->gate_eat->setCoord(pos, ang);
        if (pWork->gate[1]->pos.y > pWork->gate_y[1]) {
            pWork->gate[1]->pos.y = pWork->gate_y[1];
            pWork->gate[0]->pos.y = pWork->gate_y[0];
            pWork->gate_wall->pos.y = pWork->gate_y[2];
            pos.y = 0.0f;
            pWork->gate_eat->setCoord(pos, ang);
            break;
        }
        if (Key.trg & 0x10000000000) {
            power += count;
            count = 0;
            if (power > 159) {
                power = 159;
            }
        }
        ActBtn.set(ACTION_TYPE_ROTATE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_A_2, ACTION_FUNC_TYPE_CALL, NULL);
        SceSleep(1);
    }
    pWork->handle->motionPause();
    PlSetHand(0, 0);
    pPL->endEvent(2);
    pWork->handle->endEvent(0);
    if (STA_CK(STATUS_FLAG_0B)) {
        SceExit();
    }
    SceAtSetEnable(0x15, false);
    if (pWork->gate[1]->pos.y == pWork->gate_y[1]) {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 3, 0, 0, NULL, NULL);
        RSF_ON(pG->room_no, RSF_GATE_UP);
        SndCall(6, 8, NULL, 0, 0, NULL);
        SceSleep(30);
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)ambushTask, NULL, 1);
    } else {
        SceAtSetEnable(2, true);
    }
    CamCtrl.Comeback(0);
    SceExit();
}

/* The tower before or after the rock has hit it */
static void setTower(int broken)
{
    if (broken == true) {
        SmdGetObjPtr(0x2C)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0x6E)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0x6D)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0x70)->be_flag |= BE_TRANS;
    } else {
        SmdGetObjPtr(0x2C)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0x6E)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0x6D)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0x70)->be_flag &= ~BE_TRANS;
    }
}

/* Waits until the rock has hit the tower. */
static void towerTask(cEmRock* rock)
{
    while (rock->checkStatus(EM_STATUS_5) == true) {
        SceSleep(1);
    }
    setTower(1);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 6, 0, 0, NULL, NULL);
    SndCall(6, 11, NULL, 0, 0, NULL);
    SceExit();
}

static void towerEventEnd()
{
    if (!RMF_CK(RMF_TOWER_ROCK_THROWN)) {
        cEmRock* rock = pWork->catapult[2].rock;

        pWork->leader.setFlag(1);
        pWork->catapult[2].step = 5;
        SceExec(SCE_TASK_ANY, (void*)towerTask, rock, 4, SCE_PRIORITY_2, NULL);
    }
    pWork->leader.setNoSuspend(false);
    pWork->catapult[2].em.setNoSuspend(false);
    pWork->catapult[2].rock->setNoSuspend(0);
    pWork->catapult_task->task->attr &= ~2;
    if (pWork->no_damage_task) {
        SceKill(pWork->no_damage_task);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceSleep(60);
    pWork->catapult[2].is_target = 0;
    SceExit();
}

/* The first rock hits the tower before the player. */
static void towerEvent()
{
    RSF_ON(pG->room_no, RSF_TOWER_HIT);
    SceSetEventCancel(true, (void*)towerEventEnd, NULL, -1, true);
    pWork->leader.setPtr(0x2A, 2, false);
    SceEventStart(true);
    CamCtrl.CutCall(4);
    SndRoomStrStart(1, 0, true);
    pWork->leader.setNoSuspend(true);
    pWork->catapult[2].em.setNoSuspend(true);
    pWork->catapult[2].rock->setNoSuspend(1);
    pWork->catapult_task->task->attr |= 2;
    pWork->catapult[2].target.x = 21929.0f;
    pWork->catapult[2].target.y = 5598.0f;
    pWork->catapult[2].target.z = -37644.0f;
    pWork->catapult[2].is_target = 1;
    pWork->catapult[2].is_near = 1;
    RMF_ON(RMF_CATAPULTS_ON);
    cEmRock* rock = pWork->catapult[2].rock;
    EstSet(rock, 0xFFFFFFFF, NULL, NULL, 1, 0, 1, rock->wk.esp_no, rock, NULL);
    SceSleep(60);
    RMF_ON(RMF_TOWER_ROCK_THROWN);
    pWork->leader.setFlag(1);
    pWork->catapult[2].step = 5;
    SceExec(SCE_TASK_ANY, (void*)towerTask, rock, 0, SCE_PRIORITY_2, NULL);
    SceSleep(60);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    towerEventEnd();
}

/* Until the first rock flies nothing happens to the one who throws it. */
static void noDamageTask()
{
    for (;;) {
        if (pWork->catapult[2].em.getPtr()) {
            pWork->catapult[2].em.getPtr()->dmg_info.time = 2;
        }
        SceSleep(1);
    }
}

struct CATAPULT_DATA {
    int smd_no;
    float ang;
    u32 em_no;
};

static void setCatapult()
{
    const CATAPULT_DATA tbl[CATAPULT_NUM] = {
        { 0x40, -13.0f * (PI / 180.0f), 0x2F },
        { 0x41, 7.57f * (PI / 180.0f), 0x2B },
        { 0x42, 90.74f * (PI / 180.0f), 0x2E },
        { 0x43, 193.43f * (PI / 180.0f), 0x21 },
    };

    for (u32 i = 0; i < CATAPULT_NUM; i++) {
        pWork->catapult[i].on = 1;
        pWork->catapult[i].field_0x41 = 1;
        pWork->catapult[i].obj = SmdGetObjPtr(tbl[i].smd_no);
        pWork->catapult[i].obj->be_flag |= BE_MOVE;
        pWork->catapult[i].obj->ang.y = LIMIT_ANGLE(tbl[i].ang);
        pWork->catapult[i].step = 0;
        pWork->catapult[i].timer = 0;
        pWork->catapult[i].thrown = 0;
        pWork->catapult[i].area_num = 0;
        pWork->catapult[i].speed = 3500.0f;
        pWork->catapult[i].em_no = tbl[i].em_no;
        pWork->catapult[i].set_task = NULL;
        pWork->catapult[i].throw_task = NULL;
    }
    pWork->catapult[1].setNewArea(6, 7);
    pWork->catapult[2].setNewArea(6, 14);
    pWork->catapult[3].setNewArea(6, 15);
    pWork->catapult[3].setNewArea(8, 9);
    pWork->catapult[1].setNewArea(10, 11);
    pWork->catapult[0].setNewArea(10, 18);
    pWork->catapult[0].setNewArea(12, -1);
    pWork->catapult[0].speed = 7000.0f;
    pWork->catapult[2].timer = 0;
    if (!RSF_CK(pG->room_no, RSF_TOWER_HIT)) {
        pWork->no_damage_task = SceExec(SCE_TASK_ANY, (void*)noDamageTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    pWork->catapult_task = SceExec(SCE_TASK_ANY, (void*)catapultTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void cCatapult::setNewArea(int area_, int hit_area_)
{
    if (area_num < CATAPULT_AREA_MAX) {
        area[area_num] = area_;
        hit_area[area_num] = hit_area_;
        area_num++;
    }
}

static void catapultTask()
{
    SceSleep(1);
    for (u32 i = 0; i < CATAPULT_NUM; i++) {
        pWork->catapult[i].em.setPtr(pWork->catapult[i].em_no, 2, false);
    }

    for (;;) {
        int no = 0;

        if (SceAtHitCheck(6) == true) {
            no = 2;
        }
        if (SceAtHitCheck(8) == true) {
            no = 3;
        }
        if (SceAtHitCheck(10) == true) {
            no = 1;
        }
        if (SceAtHitCheck(12) == true) {
            no = 0;
        }
        for (u32 i = 0; i < CATAPULT_NUM; i++) {
            if (no == i) {
                pWork->catapult[i].is_near = 1;
            } else {
                pWork->catapult[i].is_near = 0;
            }
            pWork->catapult[i].move();
        }
        pWork->wait--;
        if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void deleteCatapult()
{
    for (u32 i = 0; i < CATAPULT_NUM; i++) {
        if (pWork->catapult[i].rock && pWork->catapult[i].rock->isAlive() == true) {
            EmMgr.destroy(pWork->catapult[i].rock);
        }
        if (pWork->catapult[i].set_task) {
            SceKill(pWork->catapult[i].set_task);
        }
        if (pWork->catapult[i].throw_task) {
            SceKill(pWork->catapult[i].throw_task);
        }
    }
}

/* All of them may throw once now. */
static void setNextCatapult()
{
    for (u32 i = 0; i < CATAPULT_NUM; i++) {
        pWork->catapult[i].is_next = 1;
    }
}

void cCatapult::move()
{
    if (!em.isActive() || !em.checkStatus(EM_STATUS_5) || em.getHp() <= 0) {
        if (is_eff) {
            EffectEspgenDelete(0, rock->wk.esp_no, rock);
            EstSet(rock, 0xFFFFFFFF, NULL, NULL, 1, 7, 0, 0, rock, NULL);
            is_eff = 0;
        }
        return;
    }
    if (!on) {
        return;
    }
    switch (step) {
    case 0:
        if (timer <= 0) {
            step = 1;
        }
        timer--;
        break;
    case 1:
        set_task = SceExec(SCE_TASK_ANY, (void*)setRockTask, this, 0, SCE_PRIORITY_2, NULL);
        ready = 0;
        step = 2;
        break;
    case 2:
        if (ready == true && RMF_CK(RMF_CATAPULTS_ON)) {
            step = 3;
        }
        break;
    case 3:
        if (is_near == true) {
            if (pWork->leader.isActive()) {
                Vec pos;

                em.getPos(pos);
                SndCall(6, 2, &pos, 0, 0, NULL);
            }
        }
        rock->setEffAlways(1, 0);
        step = 4;
        timer = 60;
        is_eff = 1;
        break;
    case 4:
        if (timer <= 0) {
            if (pWork->wait <= 0) {
                if (checkHitArea() == true) {
                    if (is_near == true || is_next == true) {
                        is_next = 0;
                        pWork->wait = 15;
                        step = 5;
                    }
                }
            }
        }
        timer--;
        break;
    case 5:
        if (is_near == true) {
            if (pWork->leader.isActive()) {
                Vec pos;

                em.getPos(pos);
                SndCall(6, 3, &pos, 0, 0, NULL);
            }
            setNextCatapult();
        }
        pWork->wait = 15;
        timer = 30;
        step = 6;
        break;
    case 6:
        if (timer <= 0) {
            step = 7;
        }
        timer--;
        break;
    case 7:
        throw_task = SceExec(SCE_TASK_ANY, (void*)throwRockTask, this, 0, SCE_PRIORITY_2, NULL);
        step = 8;
        break;
    case 8:
        if (thrown == true) {
            thrown = true;
            timer = (u8)(Rnd() / 10);
            step = 0;
            is_eff = 0;
        }
        break;
    }
}

int cCatapult::checkHitArea()
{
    for (int i = 0; i < area_num; i++) {
        if (SceAtHitCheck(area[i]) == true) {
            area_no = i;
            return true;
        }
    }
    return false;
}

/* He takes a rock and lays it on the catapult. */
static void setRockTask(cCatapult* catapult)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    catapult->em.setFlag(1);
    catapult->em.motionSet(DataAdr(pG->room_data, 53), 10, 0, 1, 0);
    SceSleep(54);
    if (catapult->em.getHp() > 0) {
        catapult->rock = SetRock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang, 0);
        if (catapult->em.getPtr()) {
            catapult->rock->setParent(catapult->em.getPtr(), 10, 0);
        }
        for (u32 i = 0; i < 50; i++) {
            if (catapult->em.getHp() <= 0) {
                catapult->rock->setTransMode(0);
                goto end;
            }
            SceSleep(1);
        }
        if (catapult->em.checkStatus(EM_STATUS_5)) {
            catapult->setRock();
            catapult->obj->parts->ang.x = 0.0f;
            for (u32 i = 0; i < 10; i++) {
                catapult->obj->parts->ang.x += -0.024137001f;
                SceSleep(1);
            }
            catapult->ready = 1;
        }
    }
end:
    catapult->set_task = NULL;
    SceExit();
}

void cCatapult::setRock()
{
    Vec pos = (Vec){ rock_pos.x / obj->sca.x, rock_pos.y / obj->sca.y, rock_pos.z / obj->sca.z };

    rock->pos = pos;
    rock->setParent((cEm*)obj, 0, 0);
}

/* The arm goes up, the rock flies, the arm falls back and springs a few times. */
static void throwRockTask(cCatapult* catapult)
{
    catapult->obj->parts->ang.x = -0.24137f;
    for (int i = 0; i < 10; i++) {
        catapult->obj->parts->ang.x += 0.13986999f;
        SceSleep(1);
    }
    catapult->throwRock();

    float speed = -PI / 45.0f;
    float end = -0.24137f;
    for (;;) {
        catapult->obj->parts->ang.x += speed;
        speed += -PI / 90.0f;
        if (catapult->obj->parts->ang.x < end) {
            catapult->obj->parts->ang.x = -0.24137f;
            break;
        }
        SceSleep(1);
    }
    for (int i = 0; i < 4; i++) {
        end *= 0.5f;
        speed *= -0.5f;
        for (;;) {
            catapult->obj->parts->ang.x += speed;
            speed += -PI / 90.0f;
            if (catapult->obj->parts->ang.x < end && speed < 0.0f) {
                catapult->obj->parts->ang.x = end;
                break;
            }
            SceSleep(1);
        }
    }
    catapult->throw_task = NULL;
    SceExit();
}

void cCatapult::throwRock()
{
    Vec start;
    Vec end;
    Vec dir;

    start.x = rock->parts->mat[3][0];
    start.y = rock->parts->mat[3][1];
    start.z = rock->parts->mat[3][2];
    if (is_target == true) {
        end = target;
    } else {
        int no = hit_area[area_no];

        if (no >= 0) {
            AreaGetInsidePos(end, SceAtPtr(no)->area);
        } else {
            getPosNearPlayer(&end);
        }
    }
    CalcParabolaVector(dir, start, end, speed);
    rock->setThrow2(&dir, NULL);
    thrown = 1;
}

/* A place in front of the player or behind him, not farther than the next wall */
static void getPosNearPlayer(Vec* pos)
{
    Vec front = { 0.0f, 0.0f, 1000.0f };
    Vec back = { 0.0f, 0.0f, -1000.0f };

    PSMTXMultVec(pPL->mat, &front, &front);
    PSMTXMultVec(pPL->mat, &back, &back);
    SatMgr.hitCheck(pPL->pos, front, &front, NULL, 0, 0);
    PSVECSubtract(&front, &back, &front);
    PSVECScale(&front, &front, fRand0_1());
    PSVECAdd(&front, &back, pos);
}
