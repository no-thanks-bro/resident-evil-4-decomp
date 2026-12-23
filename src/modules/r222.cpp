/* Room 222: the cage and the two lids that hang on chains over the water */
#include "new.h"
#include "flag_rsf.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "eprintf.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "motion.h"
#include "ps2snd.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R222_SAVE_FLAG {
    RSF_CAGE_FALLEN = 0,
    RSF_LID_FALLEN_0 = 1,
    RSF_LID_FALLEN_1 = 2,
    RSF_CAGE_SEEN = 3,
    RSF_START_DONE = 4,
    RSF_LIDS_SEEN = 5,
    RSF_BOX_OPEN = 6,
    RSF_LID_OPEN_0 = 7,
    RSF_LID_OPEN_1 = 8,
    RSF_COME_NUM_1 = 9,              /* how many enemies have come, bit by bit */
    RSF_COME_NUM_2 = 10,
    RSF_COME_NUM_4 = 11,
    RSF_COME_NUM_8 = 12,
    RSF_COME_NUM_16 = 13
};

/* What holds until the player leaves. */
enum R222_ROOM_FLAG {
    RMF_AT_CAGE = 0,
    RMF_GATE_MOVES_0 = 2,
    RMF_GATE_MOVES_1 = 3
};

/* The objects of the scenery */
enum {
    OBJ_BRIDGE = 1,                  /* it turns */
    OBJ_GATE1_L = 6,
    OBJ_GATE1_R = 7,
    OBJ_GATE0_L = 8,
    OBJ_GATE0_R = 9,
    OBJ_LID0_L = 0xA,
    OBJ_LID0_R = 0xB,
    OBJ_CHAIN0_L = 0xD,
    OBJ_CHAIN0_R = 0xE,
    OBJ_LID1_L = 0xF,
    OBJ_LID1_R = 0x10,
    OBJ_CHAIN1_L = 0x12,
    OBJ_CHAIN1_R = 0x13,
    OBJ_CAGE_L = 0x14,
    OBJ_CAGE_R = 0x15,
    OBJ_CAGE_CHAIN_L = 0x16,
    OBJ_CAGE_CHAIN_R = 0x17,
    OBJ_GATE0 = 0x25,
    OBJ_GATE0_ARM_L = 0x26,
    OBJ_GATE0_ARM_R = 0x27,
    OBJ_GATE1 = 0x29,
    OBJ_GATE1_ARM_L = 0x2A,
    OBJ_GATE1_ARM_R = 0x2B,
    OBJ_STAND = 0x2E
};

#define CHAIN_HP 2000
#define BOX_ANG 2.1206448f

struct R222_WORK {
    cEmWrap em[3];                   /* 0x00: the enemies under the cage and the two lids */
    cEmHit* hit[6];                  /* 0x24: the chains, two for each: they can be shot */
    int hp[6];                       /* 0x3C: of the chains */
    cSat* eat;                       /* 0x54: of the bridge */
    Vec pos;                         /* 0x60: of the bridge */
    Vec ang;                         /* 0x70 */
    int snd_wait;                    /* 0x80: frames until the next sound */
    int em_wait;                     /* 0x84: frames until the next enemy */
    u32 str_id;                      /* 0x88 */
    float gate0_y[3];                /* 0x8C: where the parts of the gate stand when it is open */
    float gate1_y[3];                /* 0x98 */
    float field_0xa4[4];             /* 0xA4 */
    float stand_y;                   /* 0xB4 */
    u32 snd_id;                      /* 0xB8 */
};

static R222_WORK* pWork;

static Vec zero = { 0.0f, 0.0f, 0.0f };

/* The angles between which the bridge touches the two ways, for both of its ends */
static float way0_min0 = 0.68f;
static float way0_max0 = 1.08f;
static float way0_min1 = -2.53f;
static float way0_max1 = -2.13f;
static float way1_min0 = 2.77f;
static float way1_max0 = 3.17f;
static float way1_min1 = -0.29f;
static float way1_max1 = 0.13f;

static void openBox(int obj);
static void setOpenedBox(int obj);
static void openLid(cModel* obj, int opened);
static void lidOpen(int obj);
static void lidOpened(int obj);
static void updateHit(cModel* hit);
static void damageChain(int no);
static void chainTask();
static void endCage();
static void fallCage();
static void endGate0();
static void openGate0();
static void fallLid0();
static void endGate1();
static void openGate1();
static void fallLid1();
static void endLookCage();
static void lookCage();
static void endStart();
static void startScene();
static void endLookLid();
static void lookLid();
static void setComeNum(u32 num);
static u32 getComeNum();
static void addComeNum();
static void comeEnemy();
static void effectTask();

void R222Init()
{
    pWork = (R222_WORK*)mem_calloc(sizeof(R222_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_3F);
    Espgen42SetNoWater(1);
    SmdGetObjPtr(OBJ_LID0_L)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_LID0_R)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_LID1_L)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_LID1_R)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_CAGE_L)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_CAGE_R)->be_flag |= BE_MOVE;
    if (RSF_CK(pG->room_no, RSF_CAGE_FALLEN)) {
        SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 4);
        EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 5);
        SceAtSetEnable(5, false);
        SmdGetObjPtr(OBJ_CAGE_L)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_CAGE_R)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_STAND)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_STAND)->pos.y = 0.0f;
    } else {
        SceAtSetEnable(5, true);
        pWork->hit[0] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->pos, &SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->ang, 1);
        YarareInitCube(pWork->hit[0], 0.0f, -3500.0f, 0.0f, 550.0f, 1300.0f, 550.0f, 0, 1);
        pWork->hit[1] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->pos, &SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->ang, 1);
        YarareInitCube(pWork->hit[1], 0.0f, -3500.0f, 0.0f, 550.0f, 1300.0f, 550.0f, 0, 1);
        pWork->hp[0] = CHAIN_HP;
        pWork->hp[1] = CHAIN_HP;
        SmdGetObjPtr(OBJ_CAGE_L)->pos.y += 30000.0f;
        SmdGetObjPtr(OBJ_CAGE_R)->pos.y += 30000.0f;
        SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->pos.y += 30000.0f;
        SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->pos.y += 30000.0f;
    }
    pWork->em[0].setEm(0x16, -1, true, true, true);
    if (CkEmDie(0x14)) {
        RSF_ON(pG->room_no, RSF_LID_FALLEN_0);
    }
    if (CkEmDie(0x15)) {
        RSF_ON(pG->room_no, RSF_LID_FALLEN_1);
    }
    if (RSF_CK(pG->room_no, RSF_LID_FALLEN_0)) {
        SmdGetObjPtr(OBJ_LID0_L)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_LID0_R)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_CHAIN0_L)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_CHAIN0_R)->be_flag &= ~BE_TRANS;
    } else {
        pWork->hit[2] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(OBJ_CHAIN0_L)->pos, &SmdGetObjPtr(OBJ_CHAIN0_L)->ang, 1);
        YarareInitCube(pWork->hit[2], 0.0f, -3500.0f, 0.0f, 550.0f, 1300.0f, 550.0f, 0, 1);
        pWork->hit[3] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(OBJ_CHAIN0_R)->pos, &SmdGetObjPtr(OBJ_CHAIN0_R)->ang, 1);
        YarareInitCube(pWork->hit[3], 0.0f, -3500.0f, 0.0f, 550.0f, 1300.0f, 550.0f, 0, 1);
        pWork->hp[2] = CHAIN_HP;
        pWork->hp[3] = CHAIN_HP;
        SmdGetObjPtr(OBJ_GATE0)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_GATE0_L)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_GATE0_R)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_GATE0_ARM_L)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_GATE0_ARM_R)->be_flag |= BE_MOVE;
        pWork->gate0_y[0] = SmdGetObjPtr(OBJ_GATE0)->pos.y;
        pWork->gate0_y[1] = SmdGetObjPtr(OBJ_GATE0_L)->pos.y;
        pWork->gate0_y[2] = SmdGetObjPtr(OBJ_GATE0_R)->pos.y;
        SmdGetObjPtr(OBJ_GATE0)->pos.y = -3677.0f;
        SmdGetObjPtr(OBJ_GATE0_L)->pos.y = -3660.0f;
        SmdGetObjPtr(OBJ_GATE0_R)->pos.y = -3338.0f;
        SmdGetObjPtr(OBJ_GATE0_ARM_L)->parts->ang.z = RAD(-90.0f);
        SmdGetObjPtr(OBJ_GATE0_ARM_R)->parts->ang.z = RAD(90.0f);
        SceAtSetEnable(9, false);
    }
    if (RSF_CK(pG->room_no, RSF_LID_FALLEN_1)) {
        SmdGetObjPtr(OBJ_LID1_L)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_LID1_R)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_CHAIN1_L)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(OBJ_CHAIN1_R)->be_flag &= ~BE_TRANS;
    } else {
        pWork->hit[4] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(OBJ_CHAIN1_L)->pos, &SmdGetObjPtr(OBJ_CHAIN1_L)->ang, 1);
        YarareInitCube(pWork->hit[4], 0.0f, -3500.0f, 0.0f, 550.0f, 1300.0f, 550.0f, 0, 1);
        pWork->hit[5] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(OBJ_CHAIN1_R)->pos, &SmdGetObjPtr(OBJ_CHAIN1_R)->ang, 1);
        YarareInitCube(pWork->hit[5], 0.0f, -3500.0f, 0.0f, 550.0f, 1300.0f, 550.0f, 0, 1);
        pWork->hp[4] = CHAIN_HP;
        pWork->hp[5] = CHAIN_HP;
        SmdGetObjPtr(OBJ_GATE1)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_GATE1_L)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_GATE1_R)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_GATE1_ARM_L)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_GATE1_ARM_R)->be_flag |= BE_MOVE;
        pWork->gate1_y[0] = SmdGetObjPtr(OBJ_GATE1)->pos.y;
        pWork->gate1_y[1] = SmdGetObjPtr(OBJ_GATE1_L)->pos.y;
        pWork->gate1_y[2] = SmdGetObjPtr(OBJ_GATE1_R)->pos.y;
        SmdGetObjPtr(OBJ_GATE1)->pos.y = -3589.0f;
        SmdGetObjPtr(OBJ_GATE1_L)->pos.y = -3573.0f;
        SmdGetObjPtr(OBJ_GATE1_R)->pos.y = -3250.0f;
        SmdGetObjPtr(OBJ_GATE1_ARM_L)->parts->ang.z = RAD(-90.0f);
        SmdGetObjPtr(OBJ_GATE1_ARM_R)->parts->ang.z = RAD(90.0f);
        SceAtSetEnable(0xA, false);
    }
    pWork->eat = EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 6);
    pWork->pos.x = -26987.0f;
    pWork->pos.y = -1460.0f;
    pWork->pos.z = -8329.0f;
    pWork->ang.y = SmdGetObjPtr(OBJ_BRIDGE)->parts->ang.y;
    pWork->eat->setCoord(pWork->pos, pWork->ang);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        RSF_ON(pG->room_no, RSF_START_DONE);
        SceExec(SCE_TASK_ANY, (void*)startScene, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_LIDS_SEEN)) {
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)lookLid, NULL, 1);
    } else {
        pWork->em[1].setEm(0x14, -1, true, true, true);
        pWork->em[2].setEm(0x15, -1, true, true, true);
        if (RSF_CK(pG->room_no, RSF_LID_FALLEN_0)) {
            pWork->em[1].destroy();
        }
        if (RSF_CK(pG->room_no, RSF_LID_FALLEN_1)) {
            pWork->em[2].destroy();
        }
    }
    SceExec(SCE_TASK_ANY, (void*)chainTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtSetEnable(0x80, true);
    cModel* item = SceAtItemModelPtr(0x80);
    if (item) {
        Vec sca = { 0.65f, 0.65f, 0.65f };
        item->setSca(sca);
    }
    SceSetItemEvent(1, 0x80, RSF_BOX_OPEN, 8, (void*)openBox, (void*)setOpenedBox, (void*)0x1A, false);
    SceSetItemEvent(9, 0x82, RSF_LID_OPEN_0, 0xD, (void*)lidOpen, (void*)lidOpened, (void*)9, false);
    SceSetItemEvent(0xA, 0x81, RSF_LID_OPEN_1, 0xF, (void*)lidOpen, (void*)lidOpened, (void*)7, false);
    STA_ON(STATUS_FLAG_55);
    EstSet(NULL, -1, NULL, NULL, 1, 0x11, 0xC01, 0, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x13, 0xC01, 0, NULL, NULL);
    SceExec(SCE_TASK_ANY, (void*)effectTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

static void openBox(int obj)
{
    OpenBoxMain(OPEN_BOX_LID_Z_PLUS, false, 0x5B, obj, -1, -1);
}

static void setOpenedBox(int obj)
{
    OpenBoxMain(OPEN_BOX_LID_Z_PLUS, true, -1, obj, -1, -1);
    SceExit();
}

/* Opens the lid of a box, slowly or at once. */
static void openLid(cModel* obj, int opened)
{
    obj->be_flag |= BE_MOVE;
    if (opened == 1) {
        obj->parts->ang.x = BOX_ANG;
    } else {
        SndCall(6, 0x5B, &obj->pos, 0, 0, NULL);
        for (;;) {
            obj->parts->ang.x += 0.05f;
            if (obj->parts->ang.x > BOX_ANG) {
                obj->parts->ang.x = BOX_ANG;
                break;
            }
            SceSleep(1);
        }
    }
}

static void lidOpen(int obj)
{
    openLid(SmdGetObjPtr(obj), 0);
}

static void lidOpened(int obj)
{
    openLid(SmdGetObjPtr(obj), 1);
    SceExit();
}

static void updateHit(cModel* hit)
{
    RotMatrix(hit->mat, hit->ang);
    TransMatrix(hit->mat, hit->pos);
    ScaleMatrix(hit->mat, hit->sca);
    hit->partsMatCalc();
    hit->partsWorldCalc();
}

static void damageChain(int no)
{
    pWork->hp[no] -= GetWepDmVal(pWork->hit[no], pWork->hit[no]->dmg_info.kind, 0);
    EmDmBloodSet2(pWork->hit[no], 1, 0xD, 0, 0, 0);
    SndCall(6, 0xF, &pWork->hit[no]->pos, 0, 0, NULL);
}

void R222Main()
{
    float ang;

    SmdGetObjPtr(OBJ_BRIDGE)->parts->ang.y = LIMIT_ANGLE(SmdGetObjPtr(OBJ_BRIDGE)->parts->ang.y);
    ang = SmdGetObjPtr(OBJ_BRIDGE)->parts->ang.y;
    if ((ang > way0_min0 && ang < way0_max0) || (ang > way0_min1 && ang < way0_max1)) {
        if (Flg_ck(pG->loop_flag, 0)) {
            STA_OFF(STATUS_FLAG_1C);
        }
        eprintf(216, 56, 4, 0, "%f", ang);
        SceAtSetEnable(8, false);
    } else {
        if (Flg_ck(pG->loop_flag, 0)) {
            STA_ON(STATUS_FLAG_1C);
        }
        SceAtSetEnable(8, true);
        eprintf(216, 56, 2, 0, "%f", ang);
    }
    SmdGetObjPtr(OBJ_BRIDGE)->parts->ang.y = LIMIT_ANGLE(SmdGetObjPtr(OBJ_BRIDGE)->parts->ang.y);
    ang = SmdGetObjPtr(OBJ_BRIDGE)->parts->ang.y;
    if ((ang > way1_min0 && ang < way1_max0) || (ang > way1_min1 && ang < way1_max1)) {
        if (Flg_ck(pG->loop_flag, 1)) {
            STA_OFF(STATUS_FLAG_1C);
        }
        eprintf(216, 70, 4, 0, "%f", ang);
        SceAtSetEnable(7, false);
    } else {
        if (Flg_ck(pG->loop_flag, 1)) {
            STA_ON(STATUS_FLAG_1C);
        }
        eprintf(216, 70, 2, 0, "%f", ang);
        SceAtSetEnable(7, true);
    }
    pWork->ang.y = SmdGetObjPtr(OBJ_BRIDGE)->parts->ang.y;
    pWork->eat->setCoord(pWork->pos, pWork->ang);
    if (pWork->snd_wait <= 0) {
        pWork->snd_wait = 30;

        Vec pos = { -37635.0f, -7165.0f, -10599.0f };
        pos.x += fRand1_1() * 32107.0f;
        pos.z += fRand1_1() * 12726.0f;
        SndCall(6, 4, &pos, 0, 0, NULL);
    } else {
        pWork->snd_wait--;
    }
}

/* The chains can be shot; what hangs on them falls when one of the two is broken, or when the enemy is dead */
static void chainTask()
{
    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_CAGE_FALLEN)) {
            if (RMF_CK(RMF_AT_CAGE)) {
                comeEnemy();
            }
            pWork->hit[0]->pos = SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->pos;
            pWork->hit[1]->pos = SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->pos;
            updateHit(pWork->hit[0]);
            updateHit(pWork->hit[1]);
            if (pWork->hit[0]->ckStatus() == 1) {
                damageChain(0);
            }
            if (pWork->hit[1]->ckStatus() == 1) {
                damageChain(1);
            }
            if (pWork->hp[0] <= 0 || pWork->hp[1] <= 0) {
                pWork->em[0].setHp(0);
                SceExec(SCE_TASK_ANY, (void*)fallCage, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            if (!RSF_CK(pG->room_no, RSF_CAGE_SEEN) && RMF_CK(RMF_AT_CAGE)) {
                RSF_ON(pG->room_no, RSF_CAGE_SEEN);
                SceExec(SCE_TASK_ANY, (void*)lookCage, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            if ((pWork->em[0].isAlive() == true && pWork->em[0].ckResetEnable()) || pWork->em[0].getPosY() < -10000.0f) {
                SceExec(SCE_TASK_ANY, (void*)fallCage, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_LID_FALLEN_0)) {
            pWork->hit[2]->pos = SmdGetObjPtr(OBJ_CHAIN0_L)->pos;
            pWork->hit[3]->pos = SmdGetObjPtr(OBJ_CHAIN0_R)->pos;
            updateHit(pWork->hit[2]);
            updateHit(pWork->hit[3]);
            if (pWork->hit[2]->ckStatus() == 1) {
                damageChain(2);
            }
            if (pWork->hit[3]->ckStatus() == 1) {
                damageChain(3);
            }
            if (pWork->hp[2] <= 0 || pWork->hp[3] <= 0) {
                pWork->em[1].setHp(0);
                SceExec(SCE_TASK_ANY, (void*)fallLid0, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            if ((pWork->em[1].isAlive() == true && pWork->em[1].ckResetEnable()) || pWork->em[1].getPosY() < -10000.0f) {
                SceExec(SCE_TASK_ANY, (void*)fallLid0, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_LID_FALLEN_1)) {
            pWork->hit[4]->pos = SmdGetObjPtr(OBJ_CHAIN1_L)->pos;
            pWork->hit[5]->pos = SmdGetObjPtr(OBJ_CHAIN1_R)->pos;
            updateHit(pWork->hit[4]);
            updateHit(pWork->hit[5]);
            if (pWork->hit[4]->ckStatus() == 1) {
                damageChain(4);
            }
            if (pWork->hit[5]->ckStatus() == 1) {
                damageChain(5);
            }
            if (pWork->hp[4] <= 0 || pWork->hp[5] <= 0) {
                pWork->em[2].setHp(0);
                SceExec(SCE_TASK_ANY, (void*)fallLid1, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            if ((pWork->em[2].isAlive() == true && pWork->em[2].ckResetEnable()) || pWork->em[2].getPosY() < -10000.0f) {
                SceExec(SCE_TASK_ANY, (void*)fallLid1, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        SceSleep(1);
    }
}

static void endCage()
{
    if (pWork->snd_id) {
        SndStop(pWork->snd_id, 0);
    }
    SmdGetObjPtr(OBJ_STAND)->pos.y = pWork->stand_y;
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    SceExit();
}

/* The cage falls, and the stand with the treasure comes out of the water */
static void fallCage()
{
    SceEventStart(true);
    cObj* stand = SmdGetObjPtr(OBJ_STAND);
    stand->be_flag |= BE_MOVE;
    stand->pos.y = -7500.0f;
    RSF_ON(pG->room_no, RSF_CAGE_FALLEN);
    SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 4);
    EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 5);
    SceAtSetEnable(5, false);
    cObj* cage_l = SmdGetObjPtr(OBJ_CAGE_L);
    cObj* cage_r = SmdGetObjPtr(OBJ_CAGE_R);
    cage_l->pos.y = -2362.0f;
    cage_r->pos.y = -2362.0f;
    cage_l->ang.y = 1.5708f;
    cage_r->ang.y = 1.5708f;
    pWork->em[0].setNoSuspend(true);
    EstSet(cage_l, -1, NULL, NULL, 1, 7, 1, 0, NULL, NULL);
    CamCtrl.CutCall(3);
    MotionSetCore(cage_l, &cage_l->motion, (void*)DataAdr(pG->room_data, 31), NULL, 0, 1, 0);
    MotionSetCore(cage_r, &cage_r->motion, (void*)DataAdr(pG->room_data, 31), NULL, 0, 1, 0);
    SndStrReq(1, 5, 0x80000003, 0, 0, 0.0f);
    SceSleep(15);
    EstSet(NULL, -1, &SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->pos, NULL, 1, 0xB, 1, 0, NULL, NULL);
    EstSet(NULL, -1, &SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->pos, NULL, 1, 0xB, 1, 0, NULL, NULL);
    SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->be_flag &= ~BE_TRANS;
    SndCall(6, 0xD, &SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->pos, 0, 0, NULL);
    SceSleep(60);
    SndCall(6, 0xE, &cage_l->pos, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    EstSet(cage_l, -1, NULL, NULL, 1, 8, 1, 0, NULL, NULL);
    CamCtrl.CutCall(4);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->stand_y = stand->pos.y + 7500.0f;
    SceSetEventCancel(true, (void*)endCage, NULL, -1, true);
    EstSet(NULL, -1, NULL, NULL, 1, 9, 1, 2, NULL, NULL);
    CamCtrl.CutCall(5);

    u32 time = 120;
    float speed = 7500.0f / time;
    pWork->snd_id = SndCall(6, 0x10, &stand->pos, 0, 0, NULL);
    for (u32 i = 0; i < time; i++) {
        stand->pos.y += speed;
        SceSleep(1);
    }
    SndCall(6, 0x11, &stand->pos, 0, 0, NULL);
    pWork->snd_id = 0;
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endCage();
}

static void endGate0()
{
    SmdGetObjPtr(OBJ_GATE0)->pos.y = pWork->gate0_y[0];
    SmdGetObjPtr(OBJ_GATE0_L)->pos.y = pWork->gate0_y[1];
    SmdGetObjPtr(OBJ_GATE0_R)->pos.y = pWork->gate0_y[2];
    RMF_OFF(RMF_GATE_MOVES_0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(9, true);
    SceExit();
}

/* The first gate goes up; it waits until the other one has done so */
static void openGate0()
{
    float org_y[3];

    while (RMF_CK(RMF_GATE_MOVES_1)) {
        SceSleep(1);
    }
    SceEventStart(true);
    RMF_ON(RMF_GATE_MOVES_0);
    CamCtrl.CutCall(0xC);
    SmdGetObjPtr(OBJ_GATE0_ARM_L)->parts->ang.z = 0.0f;
    SmdGetObjPtr(OBJ_GATE0_ARM_R)->parts->ang.z = 0.0f;
    org_y[0] = SmdGetObjPtr(OBJ_GATE0)->pos.y;
    org_y[1] = SmdGetObjPtr(OBJ_GATE0_L)->pos.y;
    org_y[2] = SmdGetObjPtr(OBJ_GATE0_R)->pos.y;
    SceSetEventCancel(true, (void*)endGate0, NULL, -1, true);

    float rate = 0.0f;
    for (u32 i = 0; i < 60; i++) {
        if (i == 30) {
            SndCall(6, 0x12, NULL, 0, 0, NULL);
        }
        SmdGetObjPtr(OBJ_GATE0)->pos.y = (1.0f - rate) * org_y[0] + rate * pWork->gate0_y[0];
        SmdGetObjPtr(OBJ_GATE0_L)->pos.y = (1.0f - rate) * org_y[1] + rate * pWork->gate0_y[1];
        SmdGetObjPtr(OBJ_GATE0_R)->pos.y = (1.0f - rate) * org_y[2] + rate * pWork->gate0_y[2];
        SceSleep(1);
        rate += 1.0f / 60.0f;
    }
    SceSleep(15);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endGate0();
}

/* The first lid falls into the water, and its gate opens */
static void fallLid0()
{
    RSF_ON(pG->room_no, RSF_LID_FALLEN_0);
    cObj* lid_l = SmdGetObjPtr(OBJ_LID0_L);
    cObj* lid_r = SmdGetObjPtr(OBJ_LID0_R);
    EstSet(NULL, -1, &SmdGetObjPtr(OBJ_CHAIN0_L)->pos, NULL, 1, 0xB, 1, 0, NULL, NULL);
    EstSet(NULL, -1, &SmdGetObjPtr(OBJ_CHAIN0_R)->pos, NULL, 1, 0xB, 1, 0, NULL, NULL);
    SmdGetObjPtr(OBJ_CHAIN0_L)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(OBJ_CHAIN0_R)->be_flag &= ~BE_TRANS;
    SndCall(6, 0xD, &SmdGetObjPtr(OBJ_CHAIN0_L)->pos, 0, 0, NULL);
    MotionSetCore(lid_l, &lid_l->motion, (void*)DataAdr(pG->room_data, 31), NULL, 0, 1, 0);
    MotionSetCore(lid_r, &lid_r->motion, (void*)DataAdr(pG->room_data, 31), NULL, 0, 1, 0);

    bool splash = false;
    float speed = 0.0f;
    float accel = -15.0f;
    for (u32 i = 0; i < 90; i++) {
        speed += accel;
        lid_l->pos.y += speed;
        lid_r->pos.y += speed;
        SceSleep(1);
        if (!splash && lid_l->pos.y < -3500.0f) {
            splash = true;

            Vec pos = lid_l->pos;
            pos.y = -10000.0f;
            EstSet(NULL, -1, &pos, NULL, 1, 0xC, 1, 0, NULL, NULL);
            SndCall(6, 0xE, &pos, 0, 0, NULL);
        }
    }
    SceExec(SCE_TASK_ANY, (void*)openGate0, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void endGate1()
{
    SmdGetObjPtr(OBJ_GATE1)->pos.y = pWork->gate1_y[0];
    SmdGetObjPtr(OBJ_GATE1_L)->pos.y = pWork->gate1_y[1];
    SmdGetObjPtr(OBJ_GATE1_R)->pos.y = pWork->gate1_y[2];
    RMF_OFF(RMF_GATE_MOVES_1);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(0xA, true);
    SceExit();
}

/* The second gate goes up; it waits until the other one has done so */
static void openGate1()
{
    float org_y[3];

    while (RMF_CK(RMF_GATE_MOVES_0)) {
        SceSleep(1);
    }
    SceEventStart(true);
    RMF_ON(RMF_GATE_MOVES_1);
    CamCtrl.CutCall(0xE);
    SmdGetObjPtr(OBJ_GATE1_ARM_L)->parts->ang.z = 0.0f;
    SmdGetObjPtr(OBJ_GATE1_ARM_R)->parts->ang.z = 0.0f;
    org_y[0] = SmdGetObjPtr(OBJ_GATE1)->pos.y;
    org_y[1] = SmdGetObjPtr(OBJ_GATE1_L)->pos.y;
    org_y[2] = SmdGetObjPtr(OBJ_GATE1_R)->pos.y;
    SceSetEventCancel(true, (void*)endGate1, NULL, -1, true);

    float rate = 0.0f;
    for (u32 i = 0; i < 60; i++) {
        if (i == 30) {
            SndCall(6, 0x12, NULL, 0, 0, NULL);
        }
        SmdGetObjPtr(OBJ_GATE1)->pos.y = (1.0f - rate) * org_y[0] + rate * pWork->gate1_y[0];
        SmdGetObjPtr(OBJ_GATE1_L)->pos.y = (1.0f - rate) * org_y[1] + rate * pWork->gate1_y[1];
        SmdGetObjPtr(OBJ_GATE1_R)->pos.y = (1.0f - rate) * org_y[2] + rate * pWork->gate1_y[2];
        SceSleep(1);
        rate += 1.0f / 60.0f;
    }
    SceSleep(15);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endGate1();
}

/* The second lid falls into the water, and its gate opens */
static void fallLid1()
{
    RSF_ON(pG->room_no, RSF_LID_FALLEN_1);
    cObj* lid_l = SmdGetObjPtr(OBJ_LID1_L);
    cObj* lid_r = SmdGetObjPtr(OBJ_LID1_R);
    MotionSetCore(lid_l, &lid_l->motion, (void*)DataAdr(pG->room_data, 31), NULL, 0, 1, 0);
    MotionSetCore(lid_r, &lid_r->motion, (void*)DataAdr(pG->room_data, 31), NULL, 0, 1, 0);
    EstSet(NULL, -1, &SmdGetObjPtr(OBJ_CHAIN1_L)->pos, NULL, 1, 0xB, 1, 0, NULL, NULL);
    EstSet(NULL, -1, &SmdGetObjPtr(OBJ_CHAIN1_R)->pos, NULL, 1, 0xB, 1, 0, NULL, NULL);
    SmdGetObjPtr(OBJ_CHAIN1_L)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(OBJ_CHAIN1_R)->be_flag &= ~BE_TRANS;
    SndCall(6, 0xD, &SmdGetObjPtr(OBJ_CHAIN1_L)->pos, 0, 0, NULL);

    bool splash = false;
    float speed = 0.0f;
    float accel = -15.0f;
    for (u32 i = 0; i < 90; i++) {
        speed += accel;
        lid_l->pos.y += speed;
        lid_r->pos.y += speed;
        SceSleep(1);
        if (!splash && lid_l->pos.y < -3500.0f) {
            splash = true;

            Vec pos = lid_l->pos;
            pos.y = -10000.0f;
            EstSet(NULL, -1, &pos, NULL, 1, 0xC, 1, 0, NULL, NULL);
            SndCall(6, 0xE, &pos, 0, 0, NULL);
        }
    }
    SceExec(SCE_TASK_ANY, (void*)openGate1, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void endLookCage()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->em[0].setNoSuspend(false);
    SceExit();
}

static void lookCage()
{
    SceEventStart(true);
    pWork->em[0].setNoSuspend(true);
    EstSet(NULL, -1, NULL, NULL, 1, 0xA, 1, 0, NULL, NULL);
    SceSetEventCancel(true, (void*)endLookCage, NULL, -1, true);
    CamCtrl.CutCall(2);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endLookCage();
}

static void endStart()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->be_flag |= BE_TRANS;
    SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->be_flag |= BE_TRANS;
    SmdGetObjPtr(OBJ_CAGE_L)->be_flag |= BE_TRANS;
    SmdGetObjPtr(OBJ_CAGE_R)->be_flag |= BE_TRANS;
    if (Flg_ck(pG->loop_flag, 2)) {
        SndStrReq(pWork->str_id, 8, 0, 0);
    }
    SceExit();
}

/* The player comes into the room for the first time */
static void startScene()
{
    SmdGetObjPtr(OBJ_CAGE_CHAIN_L)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(OBJ_CAGE_CHAIN_R)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(OBJ_CAGE_L)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(OBJ_CAGE_R)->be_flag &= ~BE_TRANS;
    SceEventStart(true);
    pWork->str_id = SndStrReq(0, 0x2E, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)endStart, NULL, 0x42, true);
    CamCtrl.CutCall(0xA);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(0xB);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(6);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endStart();
}

static void endLookLid()
{
    pWork->em[1].setNoSuspend(false);
    pWork->em[2].setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void lookLid()
{
    RSF_ON(pG->room_no, RSF_LIDS_SEEN);
    if (!RSF_CK(pG->room_no, RSF_LID_FALLEN_0)) {
        pWork->em[1].setEm(0x14, -1, true, true, true);
    }
    if (!RSF_CK(pG->room_no, RSF_LID_FALLEN_1)) {
        pWork->em[2].setEm(0x15, -1, true, true, true);
    }
    if (!RSF_CK(pG->room_no, RSF_LID_FALLEN_0)) {
        SceEventStart(true);
        pWork->em[1].setNoSuspend(true);
        pWork->em[2].setNoSuspend(true);
        CamCtrl.CutCall(7);
        SceSetEventCancel(true, (void*)endLookLid, NULL, -1, true);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        endLookLid();
    }
    SceExit();
}

/* Keeps the number of the enemies that came, as five flags of the room. */
static void setComeNum(u32 num)
{
    if (num & 1) {
        RSF_ON(pG->room_no, RSF_COME_NUM_1);
    } else {
        RSF_OFF(pG->room_no, RSF_COME_NUM_1);
    }
    if (num & 2) {
        RSF_ON(pG->room_no, RSF_COME_NUM_2);
    } else {
        RSF_OFF(pG->room_no, RSF_COME_NUM_2);
    }
    if (num & 4) {
        RSF_ON(pG->room_no, RSF_COME_NUM_4);
    } else {
        RSF_OFF(pG->room_no, RSF_COME_NUM_4);
    }
    if (num & 8) {
        RSF_ON(pG->room_no, RSF_COME_NUM_8);
    } else {
        RSF_OFF(pG->room_no, RSF_COME_NUM_8);
    }
    if (num & 16) {
        RSF_ON(pG->room_no, RSF_COME_NUM_16);
    } else {
        RSF_OFF(pG->room_no, RSF_COME_NUM_16);
    }
}

static u32 getComeNum()
{
    u32 num = 0;

    if (RSF_CK(pG->room_no, RSF_COME_NUM_1)) {
        num += 1;
    }
    if (RSF_CK(pG->room_no, RSF_COME_NUM_2)) {
        num += 2;
    }
    if (RSF_CK(pG->room_no, RSF_COME_NUM_4)) {
        num += 4;
    }
    if (RSF_CK(pG->room_no, RSF_COME_NUM_8)) {
        num += 8;
    }
    if (RSF_CK(pG->room_no, RSF_COME_NUM_16)) {
        num += 16;
    }
    return num;
}

static void addComeNum()
{
    if (getComeNum() != 31) {
        setComeNum(getComeNum() + 1);
    }
}

/* Another enemy comes from time to time: eight at most, two when the game is easy */
static void comeEnemy()
{
    bool come;

    if (pG->level >= 4) {
        come = getComeNum() < 8;
    } else {
        come = getComeNum() < 2;
    }
    if (come && (u32)SceCountEmAlive(0x10, 0x20) < 4) {
        if (pWork->em_wait > 0) {
            pWork->em_wait--;
        } else {
            u32 no = getComeNum() % 3;
            cEm* em = EmSetEvent(&pG->em_list[25 + no]);
            if (em) {
                em->em_flag |= 1;
            }
            addComeNum();
            pWork->em_wait = 210;
        }
    }
}

static void effectTask()
{
    int step = 0;
    int kind = EspPullCoreKind();

    for (;;) {
        if (step == 0) {
            if (STA_CK(STATUS_FLAG_25)) {
                step = 1;
                EstSet(NULL, -1, NULL, NULL, 1, 0x12, 0x901, kind, NULL, NULL);
            }
        } else {
            if (!STA_CK(STATUS_FLAG_25)) {
                step = 0;
                EffectEspDelete(0, kind, NULL, NULL);
                EffectEspgenDelete(0, kind, NULL);
                EffectEfmDelete(0, kind, NULL);
            }
        }
        SceSleep(1);
    }
}
