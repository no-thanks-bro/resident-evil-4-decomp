/* Room 320: the fight in which a helicopter helps the player */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "area.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em10.h"
#include "em3d.h"
#include "em_barrel.h"
#include "em_door.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "motion.h"
#include "obj15.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "r320.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R320_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_BROKEN1 = 1,                 /* what the helicopter has blown up, by the breakTask */
    RSF_BROKEN2 = 2,
    RSF_BROKEN3 = 3,
    RSF_BROKEN4 = 4,
    RSF_BROKEN5 = 5,                 /* the last three belong to the tower */
    RSF_BROKEN6 = 6,
    RSF_BROKEN7 = 7,
    RSF_GATLING1_SET = 8,
    RSF_AMBUSH1_SET = 9,
    RSF_AMBUSH2_SET = 10,
    RSF_GATLING2_SET = 11,
    RSF_DOOR_REACHED = 12,
    RSF_FORT_SEEN = 13,
    RSF_GATLING3_SET = 14,
    RSF_LEVER1_PULLED = 15,
    RSF_LEVER2_PULLED = 16,
    RSF_LEVER3_PULLED = 17,
    RSF_SAVED = 18,
    RSF_BREAK_NUM = 19,              /* three bits: how many obstacles are gone */
    RSF_SHUTTER_OPEN = 22,
    RSF_STREAM_STARTED = 23,
    RSF_TERM_SEEN = 24,              /* the call by radio */
};

#define EM_NUM 57
#define GATLING_NUM 6

/* The helicopter blows up one obstacle after the other while the player holds the place. */
struct R320_WORK {
    cEmWrap heli;                      /* 0x000 */
    cEmWrap em[EM_NUM];                /* 0x00C */
    cObjGatling* gatling[GATLING_NUM]; /* 0x2B8: 0, 1 on the way, 2 to 4 in the tower, 5 at the start */
    u8 field_0x2d0[0x8];               /* 0x2D0 */
    u32 reset_num1;                    /* 0x2D8: enemies that came again */
    u32 reset_num2;                    /* 0x2DC */
    u32 reset_num3;                    /* 0x2E0 */
    u32 field_0x2e4;                   /* 0x2E4 */
    u32 reset_num4;                    /* 0x2E8 */
    u8 field_0x2ec[0x8];               /* 0x2EC */
    int reset_wait;                    /* 0x2F4 */
    int fire_time;                     /* 0x2F8: of the guns in the tower */
    int heli_wait;                     /* 0x2FC: after a hit */
    u32 missile_time;                  /* 0x300: how long the player has been near the target */
    cSat* sat[4];                      /* 0x304 */
    cSat* eat[4];                      /* 0x314 */
    cSat* eat_way[3];                  /* 0x324 */
    cObj* rope;                        /* 0x330 */
    u32 em_num;                        /* 0x334 */
    u32 heli_time;                     /* 0x338 */
    u32 target;                        /* 0x33C: the enemy that the helicopter follows, -1 = none */
    u32 field_0x340;                   /* 0x340 */
    /* size 0x344 */
};

static R320_WORK* pWork;

static Vec break_pos1 = { 59454.0f, 10647.0f, 27863.0f };
static Vec break_pos2_0 = { 71899.0f, 9544.0f, 27199.0f };
static Vec break_pos2_1 = { 71899.0f, 13144.0f, 27199.0f };
static Vec break_pos3_0 = { 59496.0f, 14097.0f, 15085.0f };
static Vec break_pos3_1 = { 60655.0f, 10967.0f, 19014.0f };
static Vec break_pos4_0 = { 76652.0f, 16337.0f, 6189.0f };
static Vec break_pos4_1 = { 82147.0f, 16337.0f, 3039.0f };
static Vec ambush_pos0 = { 62429.0f, 11831.0f, 15698.0f };
static Vec ambush_pos1 = { 61720.0f, 11831.0f, 14882.0f };
static Vec ambush_pos2 = { 60862.0f, 11831.0f, 13790.0f };
static Vec ambush_pos3 = { 62122.0f, 8854.0f, 16711.0f };
static Vec ambush_pos4 = { 60508.0f, 8854.0f, 16079.0f };
static Vec ambush_pos5 = { 68045.0f, 12555.0f, 25822.0f };
static Vec ambush_pos6 = { 74888.0f, 15449.0f, 4126.0f };
static Vec gatling_goto0 = { 76237.0f, 15449.0f, 7774.0f };
static Vec gatling_goto1 = { 67666.0f, 4075.0f, 13656.0f };
static Vec heli_pos0 = { 62028.0f, 11742.0f, 45553.0f };
static Vec heli_pos1 = { 70823.0f, 7211.0f, 20806.0f };
static Vec heli_pos2 = { 72320.0f, 9341.0f, 7829.0f };
static Vec heli_pos_rope = { 69697.0f, 16455.0f, -16264.0f };
static Vec heli_pos_fort = { 59595.0f, 7605.0f, 4854.0f };
static Vec heli_pos3 = { 43066.0f, 18369.0f, 7002.0f };
static Vec heli_pos4 = { 24723.0f, 14524.0f, -3580.0f };
static Vec heli_pos5 = { 50687.0f, 6750.0f, -7091.0f };
static Vec way_pos0 = { 53767.0f, 8594.0f, 33514.0f };
static Vec way_pos1 = { 61582.0f, 8857.0f, 26520.0f };
static Vec fort_pos = { 55600.0f, 6852.0f, -3181.0f };

static void setEm(int no, int list_no);
static void setBreakNum(int num);
static int getBreakNum();
static void addBreakNum();
static void destroyEmTask();
static void startTask();
static void hideTower();
static void showTower();
static u32 getMissileTime(int no);
static void moveHeliTarget();
static int resetEm(int no, int list_no, int new_no, int new_list_no);
static void gatlingTask1();
static void ambushEnd1();
static void ambushTask1();
static void ambushEnd2();
static void ambushTask2();
static void gatlingTask2();
static void doorTask();
static void fortEnd();
static void fortTask();
static void gatlingTask3();
static void moveLever(cObj* obj, float start, float end);
static void leverBackTask2();
static void leverBackTask3();
static void setTowerGatling();
static void leverTask1();
static void leverTask2();
static void leverTask3();
static void ropeTask();
static void openGate(int is_opened);
static void closeGate();
static void openTowerGate();
static void closeTowerGate();
static void missileTask1();
static void missileTask2();
static void missileTask3();
static void missileTask4();
static void missileTask5();
static void breakTask1();
static void breakTask2();
static void breakTask3();
static void breakTask4();
static void breakTask5();
static void breakTask6();
static void breakTask7();
static void evt_r320s00_func(Event* evt, int);
static void evt_r320s01_func(Event* evt, int);
static void destroyFarEm(u32 num);
static void addEmTask();
static void shutterTask();
static void shutterOpenTask();
static void bgmTask();
static void streamTask();
static void lookGateTask();
static void termTask();
static void addEmTask1();
static void addEmTask2();
static void addEmTask3();

static inline void deleteEffect(u16 id, u8 kind)
{
    EffectEspDelete(id, kind, NULL, NULL);
    EffectEspgenDelete(id, kind, NULL);
    EffectEfmDelete(id, kind, NULL);
}

/* The helicopter is not as good when the game is hard. */
static inline void setFreeFire(cEm3d* heli)
{
    if (heli) {
        if (pG->rank < 9) {
            heli->setFreeFire();
        }
    }
}

/* Counts the enemies with these numbers that are alive, both ends of the range included. */
u32 SceCountEmAliveV2(int id, int id_end)
{
    int count = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (id_end == -1) {
            id_end = id;
        }
        if (em->id >= id && em->id <= id_end) {
            if (SceCheckEmAlive(em) == 1) {
                count++;
            }
        }
    }
    return count;
}

static void setEm(int no, int list_no)
{
    pG->em_list[list_no].flag &= ~0x2;
    ClearEmDie(list_no);
    pWork->em[no].setEm(list_no, -1, true, true, true);
    if (pWork->em[no].isActive()) {
        pWork->em[no].setFindPL();
    }
}

/* The number of obstacles that are gone, in three bits of the room's memory */
static void setBreakNum(int num)
{
    if (num & 1) {
        RSF_ON(pG->room_no, RSF_BREAK_NUM);
    } else {
        RSF_OFF(pG->room_no, RSF_BREAK_NUM);
    }
    if (num & 2) {
        RSF_ON(pG->room_no, RSF_BREAK_NUM + 1);
    } else {
        RSF_OFF(pG->room_no, RSF_BREAK_NUM + 1);
    }
    if (num & 4) {
        RSF_ON(pG->room_no, RSF_BREAK_NUM + 2);
    } else {
        RSF_OFF(pG->room_no, RSF_BREAK_NUM + 2);
    }
}

static int getBreakNum()
{
    int num = 0;

    if (RSF_CK(pG->room_no, RSF_BREAK_NUM)) {
        num++;
    }
    if (RSF_CK(pG->room_no, RSF_BREAK_NUM + 1)) {
        num += 2;
    }
    if (RSF_CK(pG->room_no, RSF_BREAK_NUM + 2)) {
        num += 4;
    }
    return num;
}

static void addBreakNum()
{
    if (getBreakNum() != 7) {
        setBreakNum(getBreakNum() + 1);
    }
}

void R320Init()
{
    pWork = (R320_WORK*)mem_calloc(sizeof(R320_WORK), NULL, 0, true, 13, 16);
    pWork->target = 0xFFFFFFFF;
    SceAtSetEnable(0x94, false);
    SceAtSetEnable(0x95, false);
    SceAtSetEnable(0x96, false);
    DBG_ON(DEBUG_FLAG_2A);
    if (!SCF_CK(SCENARIO_FLAG_43) && !RSF_CK(pG->room_no, RSF_STREAM_STARTED)) {
        RSF_ON(pG->room_no, RSF_STREAM_STARTED);
        SCF_ON(SCENARIO_FLAG_43);
        SceExec(SCE_TASK_ANY, (void*)streamTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    cEmWindow* window;
    if (getRoomEtcWindow(0x1E, &window, 1)) {
        window->SetBreakModel();
        window->be_flag &= ~BE_TRANS;
    }
    EvtMgr.SetFunc("evt_r320s00_func", (u32)evt_r320s00_func);
    EvtMgr.SetFunc("evt_r320s01_func", (u32)evt_r320s01_func);
    if (SCF_CK(SCENARIO_FLAG_40)) {
        if (pG->em_list_no >= 0) {
            Flg_on(pG->em_die_flag[pG->em_list_no], 0x64);
        }
    }
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec pos;
    Vec ang;
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 1);
    pos.x = 70135.0f;
    pos.y = 12213.0f;
    pos.z = 27432.0f;
    ang.x = 0.0f;
    ang.y = 4.322831f;
    ang.z = 0.0f;
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
    pos.x = 43415.0f;
    pos.y = 9404.0f;
    pos.z = -14004.0f;
    ang.x = 0.0f;
    ang.y = -0.21746802f;
    ang.z = 0.0f;
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
    pos.x = 33202.0f;
    pos.y = 10325.0f;
    pos.z = 1747.0f;
    ang.x = 0.0f;
    ang.y = 2.2174408f;
    ang.z = 0.0f;
    pWork->sat[3] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 2);
    pWork->eat_way[0] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 5);
    pWork->eat_way[1] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 6);
    pWork->eat_way[2] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 7);
    pos.x = 43072.0f;
    pos.y = 8728.0f;
    pos.z = -12694.0f;
    ang.x = 0.0f;
    ang.y = -3.31822f;
    ang.z = 0.0f;
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 4);
    pos.x = 27594.0f;
    pos.y = 12609.0f;
    pos.z = -13892.0f;
    ang.x = 0.0f;
    ang.y = 4.166799f;
    ang.z = 0.0f;
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 4);
    pos.x = 34259.0f;
    pos.y = 9660.0f;
    pos.z = 820.0f;
    ang.x = 0.0f;
    ang.y = -0.8840093f;
    ang.z = 0.0f;
    pWork->eat[3] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 4);
    cEmDoor* door;
    getRoomEtcDoor(2, &door, 1);
    if (door) {
        door->setLock(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), 0, 1);
    }
    getRoomEtcDoor(0x18, &door, 1);
    if (door) {
        door->setLock(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), 0, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_BROKEN1)) {
        pos.x = 60203.0f;
        pos.y = 13064.0f;
        pos.z = 27307.0f;
        ang.x = 0.0f;
        ang.y = -0.76f;
        ang.z = 0.0f;
        pWork->gatling[0] = SetObjGatling(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
        if (pWork->gatling[0]) {
            pWork->gatling[0]->setBreakMode(1);
            pWork->gatling[0]->setEat(DataAdr(pG->room_data, 18), 1);
            pWork->gatling[0]->setNoSuspend(1);
            if (RSF_CK(pG->room_no, RSF_GATLING1_SET)) {
                pWork->em[0].setEm(0x53, -1, true, true, true);
                cEm10* em = (cEm10*)pWork->em[0].getPtr();
                if (em) {
                    em->em_flag |= 0x1;
                    em->setGatling(pWork->gatling[0], DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37),
                                   DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 39));
                    pWork->gatling[0]->setBreakMode(0);
                }
            }
        }
    }
    if (!RSF_CK(pG->room_no, RSF_BROKEN4)) {
        pos.x = 75037.0f;
        pos.y = 15296.0f;
        pos.z = 6038.0f;
        ang.x = 0.0f;
        ang.y = -1.28f;
        ang.z = 0.0f;
        pWork->gatling[1] = SetObjGatling(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
        if (pWork->gatling[1]) {
            pWork->gatling[1]->setBreakMode(1);
            pWork->gatling[1]->setEat(DataAdr(pG->room_data, 18), 1);
            pWork->gatling[1]->setNoSuspend(1);
            pWork->gatling[1]->setMaxRot(1.9634955f);
            if (RSF_CK(pG->room_no, RSF_GATLING2_SET)) {
                pWork->em[18].setEm(0x4A, -1, true, true, true);
                cEm10* em = (cEm10*)pWork->em[18].getPtr();
                if (em) {
                    em->em_flag |= 0x1;
                    em->setGatling(pWork->gatling[1], DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37),
                                   DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 39));
                    pWork->gatling[1]->setBreakMode(0);
                }
            }
        }
    }
    if (!RSF_CK(pG->room_no, RSF_TERM_SEEN)) {
        SceAtDataSet_exec(0x33, SCE_LEVEL_ANY, 0, (void*)termTask, NULL, 1);
    }
    EmReadSearch(0x1D, NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)startTask, NULL, 1);
        pos.x = 41700.0f;
        pos.y = 13500.0f;
        pos.z = 27200.0f;
        ang.x = 0.0f;
        ang.y = 5.72468f;
        ang.z = 0.0f;
        pWork->gatling[5] = SetObjGatling(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
        pWork->gatling[5]->setBreakMode(1);
        pWork->gatling[5]->setNoSuspend(1);
    } else {
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (!SCF_CK(SCENARIO_FLAG_40)) {
            pWork->heli.setEm(0x64, -1, true, true, true);
            setFreeFire((cEm3d*)pWork->heli.getPtr());
        }
        if (RSF_CK(pG->room_no, RSF_BROKEN1)) {
            addBreakNum();
        }
        if (RSF_CK(pG->room_no, RSF_BROKEN2)) {
            addBreakNum();
        }
        if (RSF_CK(pG->room_no, RSF_BROKEN3)) {
            addBreakNum();
        }
        if (RSF_CK(pG->room_no, RSF_BROKEN4)) {
            addBreakNum();
        }
        SmdSetTrans(0x25, 0);
        SmdSetTrans(0x27, 0);
        hideTower();
    }
    if (!RSF_CK(pG->room_no, RSF_GATLING1_SET)) {
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)gatlingTask1, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_AMBUSH1_SET)) {
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)ambushTask1, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_AMBUSH2_SET)) {
        SceAtDataSet_exec(0xA, SCE_LEVEL_ANY, 0, (void*)ambushTask2, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_GATLING2_SET)) {
        SceAtDataSet_exec(0xB, SCE_LEVEL_ANY, 0, (void*)gatlingTask2, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_DOOR_REACHED)) {
        SceAtDataSet_exec(0xE, SCE_LEVEL_ANY, 0, (void*)doorTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_FORT_SEEN)) {
        SceAtDataSet_exec(0xF, SCE_LEVEL_ANY, 0, (void*)fortTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_GATLING3_SET)) {
        SceAtDataSet_exec(0x14, SCE_LEVEL_ANY, 0, (void*)gatlingTask3, NULL, 1);
    }
    if (RSF_CK(pG->room_no, RSF_BROKEN1)) {
        EatMgr.destroy(pWork->eat_way[2]);
        SmdSetTrans(0x1F, 0);
    }
    if (RSF_CK(pG->room_no, RSF_BROKEN2)) {
        EatMgr.destroy(pWork->eat_way[0]);
        SatMgr.destroy(pWork->sat[1]);
        SmdSetTrans(0x15, 0);
    }
    if (RSF_CK(pG->room_no, RSF_BROKEN3)) {
        EatMgr.destroy(pWork->eat_way[1]);
        SatMgr.destroy(pWork->sat[0]);
        SceAtSetEnable(0x12, false);
        SceAtSetEnable(0x26, true);
        SmdSetTrans(0x21, 0);
    } else {
        SceAtSetEnable(0x12, true);
        SceAtSetEnable(0x26, false);
    }
    if (RSF_CK(pG->room_no, RSF_BROKEN4)) {
        EatMgr.destroy(pWork->eat[0]);
        SmdSetTrans(9, 0);
        SmdSetTrans(0x10, 0);
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 2, NULL, NULL);
    }
    if (RSF_CK(pG->room_no, RSF_BROKEN5)) {
        EatMgr.destroy(pWork->eat[1]);
        SatMgr.destroy(pWork->sat[2]);
        SmdSetTrans(0x16, 0);
        SceAtSetEnable(0x28, true);
    } else {
        SceAtSetEnable(0x28, false);
    }
    if (RSF_CK(pG->room_no, RSF_BROKEN6)) {
        EatMgr.destroy(pWork->eat[3]);
        SatMgr.destroy(pWork->sat[3]);
        SmdSetTrans(0x17, 0);
        SceAtSetEnable(0x29, true);
    } else {
        SceAtSetEnable(0x29, false);
    }
    SmdGetObjPtr(0x2E)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x2F)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x30)->be_flag |= BE_MOVE;
    if (!RSF_CK(pG->room_no, RSF_LEVER1_PULLED)) {
        SceAtDataSet_exec(0x1B, SCE_LEVEL_ANY, 0, (void*)leverTask1, NULL, 1);
        EstSet(NULL, -1, NULL, NULL, 1, 7, 1, 3, NULL, NULL);
    } else {
        SmdGetObjPtr(0x2E)->parts->ang.z = -1.24f;
        EstSet(NULL, -1, NULL, NULL, 1, 8, 1, 3, NULL, NULL);
        openGate(1);
    }
    if (!RSF_CK(pG->room_no, RSF_LEVER2_PULLED)) {
        SceAtDataSet_exec(0x1C, SCE_LEVEL_ANY, 0, (void*)leverTask2, NULL, 1);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 0xA, 1, 4, NULL, NULL);
    if (!RSF_CK(pG->room_no, RSF_LEVER3_PULLED)) {
        SceAtDataSet_exec(0x1D, SCE_LEVEL_ANY, 0, (void*)leverTask3, NULL, 1);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 0xC, 1, 5, NULL, NULL);
    cObj* gate = SmdGetObjPtr(0x2B);
    gate->be_flag |= BE_MOVE;
    gate->pos.y = 10961.0f;
    SceAtSetEnable(0x20, false);
    if (!RSF_CK(pG->room_no, RSF_LEVER2_PULLED) || !RSF_CK(pG->room_no, RSF_LEVER3_PULLED)) {
        SceAtDataSet_exec(0x2E, SCE_LEVEL_ANY, 0, (void*)closeTowerGate, NULL, 1);
    }
    SceAtDataSet_exec(0x1E, SCE_LEVEL_ANY, 0, (void*)ropeTask, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_SHUTTER_OPEN)) {
        SceAtDataSet_exec(0x2D, SCE_LEVEL_ANY, 0, (void*)shutterTask, NULL, 1);
        EstSet(NULL, -1, NULL, NULL, 1, 0x13, 1, 6, NULL, NULL);
    } else {
        SceExec(SCE_TASK_ANY, (void*)shutterOpenTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    hideTower();
    if (RSF_CK(pG->room_no, RSF_GATLING3_SET)) {
        setTowerGatling();
    }
    if (RSF_CK(pG->room_no, RSF_SAVED) && SYS_CK(SYSTEM_FLAG_0C)) {
        SceExec(SCE_TASK_ANY, (void*)destroyEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (!SCF_CK(SCENARIO_FLAG_40)) {
            pWork->heli.setEm(0x64, -1, true, true, true);
            setFreeFire((cEm3d*)pWork->heli.getPtr());
        }
        SceAtDataSet_exec(0x2B, SCE_LEVEL_ANY, 0, (void*)addEmTask, NULL, 1);
        showTower();
    }
    Vec rope_pos = { 0.0f, 0.0f, 0.0f };
    Vec rope_ang = { 0.0f, 0.0f, 0.0f };
    pWork->rope = SetObjSmd(DataAdr(pG->room_data, 41), DataAdr(pG->room_data, 42), rope_pos, rope_ang, 0x10, true);
    pWork->rope->light_info.flag = 4;
    pWork->rope->motionSet(DataAdr(pG->room_data, 43), 0xA, 0, 1, 0);
    pWork->rope->motion.seq_speed = 0.0f;
    pWork->rope->be_flag |= BE_NO_CLIP;
    EstSet(NULL, -1, NULL, NULL, 1, 0xE, 0x2001, 6, NULL, NULL);
    SmdSetTrans(0x22, 0);
    for (u32 i = 0; i < 64; i++) {
        cEmBarrel* barrel;
        if (getRoomEtcDram(i, &barrel, 0)) {
            barrel->atari_info.flag &= ~0x200;
        }
    }
    SceAtDataSet_exec(0x31, SCE_LEVEL_ANY, 0, (void*)lookGateTask, NULL, 1);
    if (RSF_CK(pG->room_no, RSF_GATLING3_SET)) {
        showTower();
        SceAtSetEnable(0x31, false);
        SceAtSetEnable(0x36, false);
        if (pWork->gatling[2]) {
            pWork->gatling[2]->setBreak();
        }
        if (pWork->gatling[3]) {
            pWork->gatling[3]->setBreak();
        }
        if (pWork->gatling[4]) {
            pWork->gatling[4]->setBreak();
        }
    }
    SceAtDataSet_exec(0x37, SCE_LEVEL_ANY, 0, (void*)addEmTask1, NULL, 1);
    SceAtDataSet_exec(0x38, SCE_LEVEL_ANY, 0, (void*)addEmTask2, NULL, 1);
    SceAtDataSet_exec(0x39, SCE_LEVEL_ANY, 0, (void*)addEmTask3, NULL, 1);
}

static void destroyEmTask()
{
    SceSleep(1);
    SceDestroyEm(0x10, 0x20);
    SceExit();
}

static void startTask()
{
    RSF_ON(pG->room_no, RSF_START_DONE);
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r320s00.evd", 0, 0);
    if (!RMF_CK(RMF_CANCEL_START)) {
        EvtMgr.EvtReadExec("event/evd/r320s01.evd", 0, 0);
        EvtMgr.EvtPosSet(27116.7f, 7699.14f, 45134.1f, 2.46f);
    } else {
        SndRoomStrStart(1, 0, true);
    }
    pPL->setPos(27120.0f, 7699.0f, 45134.0f);
    pPL->setAng(0.0f, 2.46f, 0.0f);
    CamCtrl.Comeback(0);
    EstSet(NULL, -1, NULL, NULL, 1, 0xF, 1, 0, NULL, NULL);
    EmReadSearch(0x1D, NULL, 0);
    SmdSetTrans(0x25, 0);
    SmdSetTrans(0x27, 0);
    setBreakNum(0);
    pWork->gatling[5]->setBreak();
    if (!SCF_CK(SCENARIO_FLAG_40)) {
        pWork->heli.setEm(0x64, -1, true, true, true);
    }
    hideTower();
    FadeIn(2, 10);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void hideTower()
{
    SmdSetTrans(0x16, 0);
    SmdSetTrans(0x17, 0);
    SmdSetTrans(0x18, 0);
    SmdSetTrans(0x12, 0);
    SmdSetTrans(0x32, 0);
    SmdSetTrans(0x33, 0);
}

static void showTower()
{
    if (!RSF_CK(pG->room_no, RSF_BROKEN5)) {
        SmdSetTrans(0x16, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_BROKEN6)) {
        SmdSetTrans(0x17, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_BROKEN7)) {
        SmdSetTrans(0x18, 1);
    }
    SmdSetTrans(0x12, 1);
    SmdSetTrans(0x32, 1);
    SmdSetTrans(0x33, 1);
}

/* How long the player has to wait for the next missile, in frames; by the rank */
static u32 getMissileTime(int no)
{
    static u32 time_tbl[9] = { 360, 1050, 1350, 1800, 2400, 2700, 3150, 3150, 2700 };
    u32 time = time_tbl[no];

    if (pG->rank < 3) {
        time = (u32)(time * 0.4f);
    }
    if (pG->rank == 3) {
        time = (u32)(time * 0.5f);
    }
    if (pG->rank == 4) {
        time = (u32)(time * 0.6f);
    }
    if (pG->rank == 5) {
        time = (u32)(time * 0.7f);
    }
    if (pG->rank == 6) {
        time = (u32)(time * 1.0f);
    }
    if (pG->rank == 7) {
        time = (u32)(time * 1.7f);
    }
    if (pG->rank == 8) {
        time = (u32)(time * 2.8f);
    }
    if (pG->rank == 9) {
        time = (u32)(time * 4.5f);
    }
    if (pG->rank == 10) {
        time = (u32)(time * 5.5f);
    }
    return time;
}

void R320Main()
{
    cEm3d* heli = (cEm3d*)pWork->heli.getPtr();

    if (heli) {
        if (pWork->heli_wait > 0) {
            pWork->heli_wait--;
        }
    }
    if (heli && heli->ckSelectEnable() && pWork->heli_wait <= 0) {
        if (RSF_CK(pG->room_no, RSF_GATLING1_SET) && !pWork->em[0].isActive()) {
            RSF_ON(pG->room_no, RSF_BROKEN1);
        }
        pWork->heli_time++;
        if (pWork->heli_time < 300 || pWork->em_num == 0) {
            cEm3d* em = (cEm3d*)pWork->heli.getPtr();

            if (Flg_ck(pG->loop_flag, 0)) {
                em->setPatrolPos(&heli_pos0);
            }
            if (Flg_ck(pG->loop_flag, 1)) {
                em->setPatrolPos(&heli_pos0);
            }
            if (Flg_ck(pG->loop_flag, 2)) {
                em->setPatrolPos(&heli_pos1);
            }
            if (Flg_ck(pG->loop_flag, 4)) {
                em->setPatrolPos(&heli_pos2);
            }
            if (Flg_ck(pG->loop_flag, 5)) {
                if (!RSF_CK(pG->room_no, RSF_BROKEN5)) {
                    em->setPatrolPos(&heli_pos3);
                } else if (!RSF_CK(pG->room_no, RSF_BROKEN6)) {
                    em->setPatrolPos(&heli_pos4);
                } else if (!RSF_CK(pG->room_no, RSF_BROKEN7)) {
                    em->setPatrolPos(&heli_pos5);
                }
            }
        } else {
            if (pWork->heli_time > 3600) {
                pWork->heli_time = 0;
            }
            moveHeliTarget();
        }
        if (!RSF_CK(pG->room_no, RSF_BROKEN1) && Flg_ck(pG->loop_flag, 0) && RSF_CK(pG->room_no, RSF_GATLING1_SET) &&
            pWork->em[0].isActive()) {
            pWork->missile_time++;
            if (pWork->missile_time > getMissileTime(getBreakNum())) {
                SceExec(SCE_TASK_ANY, (void*)missileTask1, NULL, 0, SCE_PRIORITY_2, NULL);
                pWork->missile_time = 0;
            }
        }
        if (!RSF_CK(pG->room_no, RSF_BROKEN2) && Flg_ck(pG->loop_flag, 1) && RSF_CK(pG->room_no, RSF_AMBUSH2_SET)) {
            pWork->missile_time++;
            if (pWork->missile_time > getMissileTime(getBreakNum())) {
                SceExec(SCE_TASK_ANY, (void*)missileTask2, NULL, 0, SCE_PRIORITY_2, NULL);
                pWork->missile_time = 0;
            }
        }
        if (!RSF_CK(pG->room_no, RSF_BROKEN3) && Flg_ck(pG->loop_flag, 2) && RSF_CK(pG->room_no, RSF_AMBUSH1_SET)) {
            pWork->missile_time++;
            if (pWork->missile_time > getMissileTime(getBreakNum())) {
                SceExec(SCE_TASK_ANY, (void*)missileTask3, NULL, 0, SCE_PRIORITY_2, NULL);
                pWork->missile_time = 0;
            }
        }
        if (!RSF_CK(pG->room_no, RSF_BROKEN4) && Flg_ck(pG->loop_flag, 4) && RSF_CK(pG->room_no, RSF_GATLING2_SET)) {
            pWork->missile_time++;
            if (pWork->missile_time > getMissileTime(getBreakNum())) {
                SceExec(SCE_TASK_ANY, (void*)missileTask4, NULL, 0, SCE_PRIORITY_2, NULL);
                pWork->missile_time = 0;
            }
        }
        if (Flg_ck(pG->loop_flag, 5) && !RSF_CK(pG->room_no, RSF_BROKEN7) && RSF_CK(pG->room_no, RSF_GATLING3_SET)) {
            pWork->missile_time++;
            if (pWork->missile_time > getMissileTime(getBreakNum())) {
                SceExec(SCE_TASK_ANY, (void*)missileTask5, NULL, 0, SCE_PRIORITY_2, NULL);
                pWork->missile_time = 0;
            }
        }
    }
    if (RSF_CK(pG->room_no, RSF_GATLING1_SET) &&
        !RSF_CK(pG->room_no, RSF_BROKEN1)) { /* FAKE: the second flag is read for nothing */
    }
    if (RSF_CK(pG->room_no, RSF_AMBUSH1_SET) && !RSF_CK(pG->room_no, RSF_BROKEN3) &&
        !RSF_CK(pG->room_no, RSF_GATLING2_SET)) {
        if (resetEm(4, 0x58, 6, 0x54)) {
            pWork->em[6].setGoto(&ambush_pos0, 12);
        }
        if (resetEm(5, 0x59, 7, 0x55)) {
            pWork->em[7].setGoto(&ambush_pos1, 12);
        }
        if (pWork->reset_num1 < 4) {
            if (resetEm(6, 0x54, 6, 0x54)) {
                pWork->em[6].setGoto(&ambush_pos0, 12);
                pWork->reset_num1++;
            }
            if (resetEm(7, 0x55, 7, 0x55)) {
                pWork->em[7].setGoto(&ambush_pos0, 12);
                pWork->reset_num1++;
            }
            if (!RSF_CK(pG->room_no, RSF_BROKEN2) && pWork->reset_num1 == 0) {
                if (resetEm(8, 0x49, 8, 0x49)) {
                    pWork->em[8].setGoto(&ambush_pos5, 12);
                    pWork->reset_num1++;
                }
            }
        }
    }
    if ((RSF_CK(pG->room_no, RSF_AMBUSH1_SET) || RSF_CK(pG->room_no, RSF_AMBUSH2_SET)) &&
        !RSF_CK(pG->room_no, RSF_BROKEN2) && !RMF_CK(RMF_BREAK2_STARTED)
        && !RSF_CK(pG->room_no, RSF_BROKEN4)) {
        if (pWork->reset_wait > 0) {
            pWork->reset_wait--;
        } else {
            if (pWork->reset_num2 < 8) {
                u32 num = pWork->reset_num2;

                if (resetEm(9, 0x4B, 9, 0x4B)) {
                    pWork->reset_num2++;
                }
                if (resetEm(10, 0x4F, 10, 0x4F)) {
                    pWork->reset_num2++;
                }
                if (pWork->reset_num2 == 1) {
                    pWork->reset_num2 = 2;
                    if (SceCountEmAliveV2(0x10, 0x20) < 9) {
                        setEm(11, 0x5B);
                    }
                }
                if (num != pWork->reset_num2 && pWork->reset_num2 >= 5) {
                    pWork->reset_wait = 120;
                }
            }
        }
    }
    if (RSF_CK(pG->room_no, RSF_AMBUSH2_SET) && !RSF_CK(pG->room_no, RSF_GATLING2_SET)) {
        if (Flg_ck(pG->loop_flag, 3)) {
            if (SceCountEmAliveV2(0x10, 0x20) < 8) {
                if (pWork->reset_num3 == 0) {
                    pWork->reset_num3 = 1;
                    setEm(14, 0x46);
                    pWork->em[14].setGoto(&way_pos1, 12);
                    pWork->em[15].setGoto(&way_pos0, 12);
                    setEm(16, 0x48);
                    pWork->em[16].setGoto(&way_pos0, 12);
                    pWork->reset_num3++;
                    pWork->reset_num3++;
                } else if (pWork->reset_num3 < 4) {
                    if (resetEm(15, 0x47, 15, 0x47)) {
                        pWork->reset_num3++;
                        pWork->em[15].setGoto(&way_pos0, 12);
                    }
                    if (resetEm(16, 0x48, 16, 0x48)) {
                        pWork->reset_num3++;
                        pWork->em[16].setGoto(&way_pos0, 12);
                    }
                }
            }
        } else if (pWork->reset_num3 < 4) {
            if (resetEm(10, 0x4F, 55, 0x60)) {
                pWork->reset_num3++;
                pWork->em[55].setGoto(&pPL->pos, 12);
            }
            if (resetEm(55, 0x60, 55, 0x60)) {
                pWork->reset_num3++;
                pWork->em[55].setGoto(&pPL->pos, 12);
            }
        }
    }
    if (RSF_CK(pG->room_no, RSF_DOOR_REACHED)) { /* FAKE: the flag is read for nothing */
    }
    if (RSF_CK(pG->room_no, RSF_FORT_SEEN) && !RSF_CK(pG->room_no, RSF_GATLING3_SET)) {
        Vec pos = { 53523.0f, 12868.0f, 7344.0f };

        if (pWork->reset_num4 < 6) {
            if (Flg_ck(pG->loop_flag, 4) && pWork->em[45].ckResetEnable()) {
                if (resetEm(45, 0x42, 17, 0x4D) || resetEm(17, 0x4D, 17, 0x4D)) {
                    pWork->em[17].setGoto(&pos, 12);
                    pWork->reset_num4++;
                }
            }
            if (pWork->reset_num4 == 0 && pWork->em[56].ckResetEnable()) {
                if (resetEm(56, 0x61, 7, 0x55) || resetEm(7, 0x55, 7, 0x55)) {
                    pWork->em[7].setGoto(&pos, 12);
                    pWork->reset_num4++;
                }
            }
            if (!AreaHitCheck(&SceAtPtr(0xE)->area, &pPL->pos) && pWork->em[44].ckResetEnable()) {
                if (resetEm(44, 0x41, 24, 0x5C) || resetEm(24, 0x5C, 24, 0x5C)) {
                    pWork->em[24].setGoto(&pos, 12);
                    pWork->reset_num4++;
                }
            }
        }
    }
    if (RSF_CK(pG->room_no, RSF_GATLING3_SET)) {
        if (resetEm(29, 0x39, 40, 0x44)) {
            pWork->em[40].setGoto(&pPL->pos, 6);
        }
        if (resetEm(40, 0x44, 39, 0x3E)) {
            pWork->em[39].setGoto(&pPL->pos, 12);
        }
        if (resetEm(34, 0x2B, 48, 0x33)) {
            pWork->em[48].setGoto(&pPL->pos, 6);
        }
        if (resetEm(48, 0x33, 36, 0x37)) {
            pWork->em[36].setGoto(&pPL->pos, 6);
        }
        if (resetEm(36, 0x37, 49, 0x34)) {
            pWork->em[49].setGoto(&pPL->pos, 6);
        }
        if (resetEm(27, 0x2F, 41, 0x45)) {
            pWork->em[41].setGoto(&pPL->pos, 12);
        }
        if (resetEm(41, 0x45, 38, 0x3D)) {
            pWork->em[38].setGoto(&pPL->pos, 6);
        }
        if (resetEm(32, 0x2E, 46, 0x31)) {
            pWork->em[46].setGoto(&pPL->pos, 6);
        }
        if (resetEm(46, 0x31, 50, 0x35)) {
            pWork->em[50].setGoto(&pPL->pos, 12);
        }
        if (resetEm(53, 0x2D, 34, 0x2B)) {
            pWork->em[34].setGoto(&pPL->pos, 12);
        }
        if (resetEm(51, 0x36, 47, 0x32)) {
            pWork->em[47].setGoto(&pPL->pos, 12);
        }
        pWork->fire_time--;
        if (pWork->fire_time < 0) {
            if (pWork->gatling[2]) {
                pWork->gatling[2]->stopFire();
            }
            if (pWork->gatling[3]) {
                pWork->gatling[3]->stopFire();
            }
            if (pWork->gatling[4]) {
                pWork->gatling[4]->stopFire();
            }
        }
        if (pWork->fire_time < -75) {
            pWork->fire_time = 120;
            if (pWork->gatling[2]) {
                pWork->gatling[2]->setFire();
            }
            if (pWork->gatling[3]) {
                pWork->gatling[3]->setFire();
            }
            if (pWork->gatling[4]) {
                pWork->gatling[4]->setFire();
            }
        }
        if ((Flg_ck(pG->loop_flag, 6) && pWork->em[27].isActive())
            || (Flg_ck(pG->loop_flag, 7) && pWork->em[27].isActive())) {
            if (pWork->gatling[4]) {
                pWork->gatling[4]->stopFire();
            }
        }
        if (Flg_ck(pG->loop_flag, 7) && pWork->em[27].isActive()) {
            if (pWork->gatling[2]) {
                pWork->gatling[2]->stopFire();
            }
        }
        if (Flg_ck(pG->loop_flag, 8) && pWork->em[27].isActive()) {
            if (pWork->gatling[4]) {
                pWork->gatling[4]->stopFire();
            }
        }
        if (Flg_ck(pG->loop_flag, 9) && pWork->em[37].isActive()) {
            if (pWork->gatling[3]) {
                pWork->gatling[3]->stopFire();
            }
        }
        if (Flg_ck(pG->loop_flag, 10)) {
            if (pWork->gatling[2]) {
                pWork->gatling[2]->stopFire();
            }
        }
        if (!RMF_CK(RMF_BREAK5_STARTED) && pWork->em[37].isAlive() && !pWork->em[37].isActive()) {
            SceAtSetEnable(0x95, true);
        }
        if (!RMF_CK(RMF_BREAK6_STARTED) && pWork->em[27].isAlive() && !pWork->em[27].isActive()) {
            SceAtSetEnable(0x94, true);
        }
        if (!RMF_CK(RMF_BREAK7_STARTED) && pWork->em[32].isAlive() && !pWork->em[32].isActive()) {
            SceAtSetEnable(0x96, true);
        }
    }
    pWork->em_num = SceCountEmAliveV2(0x10, 0x20);
    if (pWork->gatling[4] && !(pWork->gatling[4]->be_flag & BE_TRANS)) {
        SceAtSetEnable(0x36, false);
    }
}

/* The helicopter goes to the enemy that is farthest from the player. */
static void moveHeliTarget()
{
    int is_change = 0;

    if (pWork->target != 0xFFFFFFFF) {
        if (pWork->em[pWork->target].isActive() == true) {
            cEm3d* heli = (cEm3d*)pWork->heli.getPtr();
            if (heli) {
                if (pG->rank < 7) {
                    heli->setPatrolPos(&pWork->em[pWork->target].getPtr()->pos);
                }
            }
        } else {
            is_change = 1;
        }
    }
    if (pWork->heli_time % 140 == 1 || is_change) {
        u32 no = 0xFFFFFFFF;
        float dist = 0.0f;

        for (u32 i = 0; i < EM_NUM; i++) {
            if (i != 32 && i != 27 && i != 37 && i != 0 && i != 18 && i != 26) {
                if (pWork->em[i].isActive() == true) {
                    if (dist < pWork->em[i].getPtr()->pl_dist) {
                        dist = pWork->em[i].getPtr()->pl_dist;
                        no = i;
                    }
                }
            }
        }
        if (no != 0xFFFFFFFF) {
            pWork->target = no;
        }
    }
}

/* An enemy that is dead comes again, or another one instead of it. */
static int resetEm(int no, int list_no, int new_no, int new_list_no)
{
    int num = SceCountEmAliveV2(0x10, 0x20);

    if (num < 9) {
        if (pG->em_list[list_no].flag & 0x2) {
            if (no == new_no) {
                if (!pWork->em[new_no].isAlive()) {
                    return 0;
                }
                if (!pWork->em[no].ckResetEnable()) {
                    return 0;
                }
                pWork->em[no].setReset();
                pWork->em[no].setFindPL();
                return 1;
            } else {
                if (!(pG->em_list[new_list_no].flag & 0x2) && !pWork->em[no].isActive()) {
                    ClearEmDie(new_list_no);
                    pWork->em[new_no].setEm(new_list_no, 7, false, true, true);
                    pWork->em[new_no].setFindPL();
                    return 1;
                }
            }
        }
    }
    return 0;
}

static void gatlingTask1()
{
    RSF_ON(pG->room_no, RSF_GATLING1_SET);
    setEm(1, 0x5A);
    setEm(0, 0x53);
    cEm10* em = (cEm10*)pWork->em[0].getPtr();
    if (em) {
        em->em_flag |= 0x1;
        em->setGatling(pWork->gatling[0], DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38),
                       DataAdr(pG->room_data, 39));
        pWork->gatling[0]->setBreakMode(0);
    }
    pWork->em[0].setNoSuspend(true);
    pWork->em[1].setNoSuspend(true);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    CamCtrl.CutCall(0xC);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    pWork->em[0].setNoSuspend(false);
    pWork->em[1].setNoSuspend(false);
    pWork->gatling[0]->ang.y = -0.91607f;
    pWork->gatling[0]->parts->next_parts->next_parts->ang.x = 0.35561f;
    SceExit();
}

static void ambushEnd1()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->em[2].setNoSuspend(false);
    pWork->em[3].setNoSuspend(false);
    pWork->em[5].setNoSuspend(false);
    pWork->em[4].setNoSuspend(false);
    SceExit();
}

static void ambushTask1()
{
    if (RSF_CK(pG->room_no, RSF_GATLING2_SET)) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_AMBUSH1_SET)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_AMBUSH1_SET);
    pWork->em[0].destroy();
    destroyFarEm(3);
    setEm(2, 0x4E);
    setEm(3, 0x50);
    setEm(4, 0x58);
    setEm(5, 0x59);
    setEm(9, 0x4B);
    pWork->em[2].setGoto(&ambush_pos0, 12);
    pWork->em[3].setGoto(&ambush_pos1, 12);
    pWork->em[5].setGoto(&ambush_pos2, 12);
    pWork->em[4].setGoto(&ambush_pos3, 12);
    if (!RSF_CK(pG->room_no, RSF_BROKEN2)) {
        setEm(8, 0x49);
        pWork->em[8].setGoto(&ambush_pos5, 12);
    }
    pWork->em[2].setNoSuspend(true);
    pWork->em[3].setNoSuspend(true);
    pWork->em[5].setNoSuspend(true);
    pWork->em[4].setNoSuspend(true);
    SceEventStart(true);
    CamCtrl.CutCall(0xD);
    SceSetEventCancel(true, (void*)ambushEnd1, NULL, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd1();
}

static void ambushEnd2()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    pWork->em[9].setNoSuspend(false);
    pWork->em[10].setNoSuspend(false);
    pWork->em[12].setNoSuspend(false);
    pWork->em[13].setNoSuspend(false);
    SceExit();
}

static void ambushTask2()
{
    if (RSF_CK(pG->room_no, RSF_GATLING2_SET)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_AMBUSH2_SET);
    pWork->em[0].destroy();
    destroyFarEm(5);
    setEm(10, 0x4F);
    setEm(12, 0x4C);
    setEm(13, 0x52);
    setEm(17, 0x4D);
    pWork->em[9].setNoSuspend(true);
    pWork->em[10].setNoSuspend(true);
    pWork->em[12].setNoSuspend(true);
    pWork->em[13].setNoSuspend(true);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    CamCtrl.CutCall(0xE);
    SceSetEventCancel(true, (void*)ambushEnd2, NULL, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd2();
}

static void gatlingTask2()
{
    cEmDoor* door;

    if (!SceCheckEventStart()) {
        SceExit();
    }
    SceAtSetEnable(0xB, false);
    RSF_ON(pG->room_no, RSF_GATLING2_SET);
    for (u32 i = 0; i < EM_NUM; i++) {
        if (i != 1) {
            if (pWork->em[i].isAlive() == true) {
                pWork->em[i].destroy();
            }
        }
    }
    for (u32 i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true) {
            if (pWork->em[i].ckResetEnable()) {
                pWork->em[i].destroy();
            }
        }
    }
    setEm(17, 0x4D);
    setEm(18, 0x4A);
    cEm10* em = (cEm10*)pWork->em[18].getPtr();
    if (em) {
        em->em_flag |= 0x1;
        em->setGatling(pWork->gatling[1], DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38),
                       DataAdr(pG->room_data, 39));
        pWork->gatling[1]->setBreakMode(0);
    }
    setEm(19, 0x51);
    setEm(22, 0x5D);
    setEm(24, 0x5C);
    setEm(25, 0x5E);
    pWork->em[22].setGoto(&gatling_goto0, 12);
    pWork->em[17].setGoto(&gatling_goto1, 6);
    getRoomEtcDoor(0x18, &door, 1);
    if (door) {
        door->setBreak(&pPL->pos);
    }
    pWork->em[18].setNoSuspend(true);
    pWork->em[22].setNoSuspend(true);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    pPL->setNoSuspend(1);
    pWork->gatling[1]->ang.y = -1.68495f;
    pWork->gatling[1]->parts->next_parts->next_parts->ang.x = 1.08596f;
    CamCtrl.CutCall(0xF);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pPL->setNoSuspend(0);
    STA_OFF(STATUS_FLAG_46);
    pPL->dmg_info.clear();
    pWork->em[18].setNoSuspend(false);
    pWork->em[22].setNoSuspend(false);
    pWork->gatling[1]->ang.y = -1.68495f;
    pWork->gatling[1]->parts->next_parts->next_parts->ang.x = 1.08596f;
    SceExit();
}

static void doorTask()
{
    cEmDoor* door;

    RSF_ON(pG->room_no, RSF_DOOR_REACHED);
    destroyFarEm(8);
    showTower();
    Vec pos = { 72593.0f, 9390.0f, 7073.0f };
    getRoomEtcDoor(2, &door, 1);
    if (door) {
        door->setBreak(&pos);
    }
    if (SceCountEmAliveV2(0x10, 0x20) < 8) {
        setEm(23, 0x28);
    }
    SceExit();
}

static void fortEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    pWork->em[26].setNoSuspend(false);
    SceExit();
}

static void fortTask()
{
    RSF_ON(pG->room_no, RSF_FORT_SEEN);
    cEm3d* heli = (cEm3d*)pWork->heli.getPtr();
    if (heli) {
        heli->setPatrolPos(&heli_pos_fort);
    }
    SCE_AT_DATA* at = SceAtPtr(0x13);
    for (u32 i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true) {
            if (AreaHitCheck(&at->area, &pWork->em[i].getPtr()->pos)) {
                pWork->em[i].destroy();
            }
        }
    }
    pWork->em[17].destroy();
    pWork->em[1].destroy();
    for (u32 i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true) {
            if (pWork->em[i].ckResetEnable()) {
                pWork->em[i].destroy();
            }
        }
    }
    for (u32 i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isActive() == true) {
            pWork->em[i].setGoto(&fort_pos, 12);
        }
    }
    showTower();
    setTowerGatling();
    setEm(26, 0x29);
    setEm(56, 0x61);
    setEm(44, 0x41);
    setEm(45, 0x42);
    pWork->em[43].setGoto(&fort_pos, 12);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    pWork->em[26].setNoSuspend(true);
    SceSetEventCancel(true, (void*)fortEnd, NULL, -1, true);
    CamCtrl.CutCall(0x1D);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    fortEnd();
}

/* Three of them shoot from the tower at the same time. */
static void gatlingTask3()
{
    cEm10* em;

    if (!SceCheckEventStart()) {
        SceExit();
    }
    SceAtSetEnable(0x14, false);
    RSF_ON(pG->room_no, RSF_GATLING3_SET);
    for (u32 i = 0; i < EM_NUM; i++) {
        if (i != 53 && i != 51) {
            if (pWork->em[i].isAlive() == true) {
                pWork->em[i].destroy();
            }
        }
    }
    showTower();
    setTowerGatling();
    closeGate();
    setEm(37, 0x30);
    em = (cEm10*)pWork->em[37].getPtr();
    if (em) {
        em->em_flag |= 0x1;
        if (pWork->gatling[2]) {
            em->setGatling(pWork->gatling[2], DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37),
                           DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 39));
        }
        pWork->gatling[2]->setBreakMode(0);
    }
    setEm(27, 0x2F);
    em = (cEm10*)pWork->em[27].getPtr();
    if (em) {
        em->em_flag |= 0x1;
        if (pWork->gatling[3]) {
            em->setGatling(pWork->gatling[3], DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37),
                           DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 39));
        }
        pWork->gatling[3]->setBreakMode(0);
    }
    setEm(32, 0x2E);
    em = (cEm10*)pWork->em[32].getPtr();
    if (em) {
        em->em_flag |= 0x1;
        if (pWork->gatling[4]) {
            em->setGatling(pWork->gatling[4], DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37),
                           DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 39));
        }
        pWork->gatling[4]->setBreakMode(0);
    }
    setEm(28, 0x38);
    setEm(29, 0x39);
    setEm(33, 0x2A);
    setEm(31, 0x3C);
    pWork->em[32].setNoSuspend(true);
    pWork->em[27].setNoSuspend(true);
    pWork->em[37].setNoSuspend(true);
    pWork->em[28].setNoSuspend(true);
    pWork->em[29].setNoSuspend(true);
    pWork->em[33].setNoSuspend(true);
    SceEventStart(true);
    STA_ON(STATUS_FLAG_46);
    CamCtrl.CutCall(0x1B);
    SceSleep(15);
    if (pWork->gatling[2]) {
        pWork->gatling[2]->setFire();
    }
    if (pWork->gatling[3]) {
        pWork->gatling[3]->setFire();
    }
    if (pWork->gatling[4]) {
        pWork->gatling[4]->setFire();
    }
    pWork->fire_time = -75;
    SceSleep(75);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    if (pWork->gatling[2]) {
        pWork->gatling[2]->ang.y = 0.0157f;
    }
    if (pWork->gatling[3]) {
        pWork->gatling[3]->ang.y = 1.2666f;
    }
    if (pWork->gatling[4]) {
        pWork->gatling[4]->ang.y = 0.7414f;
    }
    pWork->em[32].setNoSuspend(false);
    pWork->em[27].setNoSuspend(false);
    pWork->em[37].setNoSuspend(false);
    pWork->em[28].setNoSuspend(false);
    pWork->em[29].setNoSuspend(false);
    pWork->em[33].setNoSuspend(false);
    SceSleep(15);
    if (pWork->gatling[2]) {
        pWork->gatling[2]->stopFire();
    }
    if (pWork->gatling[3]) {
        pWork->gatling[3]->stopFire();
    }
    if (pWork->gatling[4]) {
        pWork->gatling[4]->stopFire();
    }
    pWork->fire_time = 0;
    SceExit();
}

static float leverAccel = 0.008f;

/* A lever turns, faster and faster. */
static void moveLever(cObj* obj, float start, float end)
{
    float speed = 0.0f;

    obj->be_flag |= BE_MOVE;
    SndCall(6, 0xF, &obj->pos, 0, 0, NULL);
    float* ang = &obj->parts->ang.z;
    float accel = leverAccel;
    for (;;) {
        int up;

        if (start < end) {
            *ang += speed;
            up = 1;
        } else {
            *ang -= speed;
            up = 0;
        }
        if (speed >= 0.0f) {
            if ((up && *ang < end) || (!up && *ang > end)) {
                speed += accel * 1.85f;
            } else {
                *ang = end;
                break;
            }
        }
        SceSleep(1);
    }
}

static void leverBackTask2()
{
    moveLever(SmdGetObjPtr(0x2F), -1.24f, -0.59f);
    SceExit();
}

static void leverBackTask3()
{
    moveLever(SmdGetObjPtr(0x30), -1.24f, -0.59f);
    SceExit();
}

static void setTowerGatling()
{
    if (!pWork->gatling[2]) {
        Vec pos;
        Vec ang;

        if (!RSF_CK(pG->room_no, RSF_BROKEN5)) {
            pos.x = 42195.0f;
            pos.y = 9557.0f;
            pos.z = -10542.0f;
            ang.x = 0.0f;
            ang.y = 0.21f;
            ang.z = 0.0f;
            pWork->gatling[2] = SetObjGatling(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
            if (pWork->gatling[2]) {
                pWork->gatling[2]->setBreakMode(1);
                pWork->gatling[2]->setEat(DataAdr(pG->room_data, 18), 1);
                pWork->gatling[2]->setNoSuspend(1);
                pWork->gatling[2]->setMaxRot(PI / 2.0f);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_BROKEN6)) {
            pos.x = 36452.0f;
            pos.y = 10493.0f;
            pos.z = 70.0f;
            ang.x = 0.0f;
            ang.y = 1.72f;
            ang.z = 0.0f;
            pWork->gatling[3] = SetObjGatling(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
            if (pWork->gatling[3]) {
                pWork->gatling[3]->setBreakMode(1);
                pWork->gatling[3]->setEat(DataAdr(pG->room_data, 18), 1);
                pWork->gatling[3]->setNoSuspend(1);
                pWork->gatling[3]->setMaxRot(PI / 2.0f);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_BROKEN7)) {
            pos.x = 30977.0f;
            pos.y = 6697.0f;
            pos.z = -10530.0f;
            ang.x = 0.0f;
            ang.y = 1.15f;
            ang.z = 0.0f;
            pWork->gatling[4] = SetObjGatling(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
            if (pWork->gatling[4]) {
                pWork->gatling[4]->setBreakMode(1);
                pWork->gatling[4]->setEat(DataAdr(pG->room_data, 18), 1);
                pWork->gatling[4]->setNoSuspend(1);
            }
        }
    }
}

static void leverTask1()
{
    RSF_ON(pG->room_no, RSF_LEVER1_PULLED);
    SceEventStart(true);
    CamCtrl.CutCall(0x12);
    moveLever(SmdGetObjPtr(0x2E), -0.59f, -1.24f);
    deleteEffect(1, 3);
    EstSet(NULL, -1, NULL, NULL, 1, 8, 1, 3, NULL, NULL);
    SndCall(6, 0x14, NULL, 0, 0, NULL);
    SceSleep(15);
    openGate(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    if (SceCountEmAliveV2(0x10, 0x20) < 9) {
        setEm(43, 0x40);
    }
    SceAtDataSet_exec(0x2B, SCE_LEVEL_ANY, 0, (void*)addEmTask, NULL, 1);
    SceExit();
}

static void leverTask2()
{
    RSF_ON(pG->room_no, RSF_LEVER2_PULLED);
    SceEventStart(true);
    CamCtrl.CutCall(0x13);
    moveLever(SmdGetObjPtr(0x2F), -0.59f, -1.24f);
    deleteEffect(1, 4);
    EstSet(NULL, -1, NULL, NULL, 1, 0xA, 1, 4, NULL, NULL);
    SndCall(6, 0x14, NULL, 0, 0, NULL);
    SceSleep(15);
    if (RSF_CK(pG->room_no, RSF_LEVER3_PULLED)) {
        openTowerGate();
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void leverTask3()
{
    RSF_ON(pG->room_no, RSF_LEVER3_PULLED);
    SceEventStart(true);
    CamCtrl.CutCall(0x14);
    moveLever(SmdGetObjPtr(0x30), -0.59f, -1.24f);
    deleteEffect(1, 5);
    EstSet(NULL, -1, NULL, NULL, 1, 0xC, 1, 5, NULL, NULL);
    SndCall(6, 0x14, NULL, 0, 0, NULL);
    SceSleep(15);
    if (RSF_CK(pG->room_no, RSF_LEVER2_PULLED)) {
        openTowerGate();
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The player slides down the rope and kicks who stands in the way. */
static void ropeTask()
{
    cPlayer* pl = pPL;
    cEm3d* heli = (cEm3d*)pWork->heli.getPtr();

    if (heli) {
        heli->setPatrolPos(&heli_pos_rope);
    }
    pl->beginAction();
    pPL->atari_info.offSca();
    pPL->atari_info.offOba();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    pPL->dmg_info.set(0, 0x80);
    pl->be_flag &= ~BE_FOOT_SHADOW;
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    pPL->setPos(58200.0f, 16588.34f, -11855.78f);
    pPL->setAng(0.0f, 0.0f, 0.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 40), 0, 0, 0x201, 0);
    pWork->rope->setNoSuspend(0);
    pWork->rope->motionSet(DataAdr(pG->room_data, 43), 0xA, 0, 1, 0);
    pWork->rope->motion.seq_speed = 1.0f;
    SndCall(6, 0x18, NULL, 0, 0, NULL);
    u32 frame = (u32)MotionGetMaxFrame(&pPL->motion);
    for (u32 i = 0; i < frame; i++) {
        if (i > 60 && i < frame - 30) {
            PlWepHitCheck2(NULL, &pPL->pos, &pPL->pos, WEP_HAND_GRE, 2, 1500.0f);
        }
        SceSleep(1);
        if (i == 80) {
            SndCall(6, 0x19, NULL, 0, 0, NULL);
        }
    }
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    pl->endAction(5);
    pPL->dmg_info.clear();
    pPL->atari_info.onSca();
    pPL->atari_info.onOba();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    pl->be_flag |= BE_FOOT_SHADOW;
    pWork->rope->setNoSuspend(1);
    SceExit();
}

static void openGate(int is_opened)
{
    Flg_on(pG->door_flag, 0x6D);
    showTower();
    cObj* obj = SmdGetObjPtr(0x2A);
    obj->be_flag |= BE_MOVE;
    if (is_opened == 0) {
        SceEventStart(true);
        CamCtrl.CutCall(0x15);
        SndCall(6, 0x10, &obj->pos, 0, 0, NULL);
        while (obj->pos.y < 10961.0f) {
            obj->pos.y += 100.0f;
            SceSleep(1);
        }
        SndCall(6, 0x11, &obj->pos, 0, 0, NULL);
        SceSleep(15);
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    }
    obj->pos.y = 10961.0f;
    SceAtSetEnable(0x1F, false);
    SceAtSetEnable(0x27, false);
}

static void closeGate()
{
    Flg_off(pG->door_flag, 0x6D);
    SceEventStart(false);
    pPL->setNoSuspend(1);
    CamCtrl.CutCall(0x17);
    cObj* obj = SmdGetObjPtr(0x2A);
    obj->be_flag |= BE_MOVE;
    SndCall(6, 0x12, &obj->pos, 0, 0, NULL);
    while (obj->pos.y > 8124.0f) {
        obj->pos.y -= 100.0f;
        SceSleep(1);
    }
    SndCall(6, 0x13, &obj->pos, 0, 0, NULL);
    SceSleep(15);
    SceAtSetEnable(0x1F, true);
    pPL->setNoSuspend(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

static void openTowerGate()
{
    RMF_ON(RMF_TOWER_GATE_OPEN);
    Flg_on(pG->door_flag, 0x6C);
    SceEventStart(true);
    CamCtrl.CutCall(0x16);
    cObj* obj = SmdGetObjPtr(0x2B);
    obj->be_flag |= BE_MOVE;
    SndCall(6, 0x10, &obj->pos, 0, 0, NULL);
    while (obj->pos.y < 10961.0f) {
        obj->pos.y += 100.0f;
        SceSleep(1);
    }
    SndCall(6, 0x11, &obj->pos, 0, 0, NULL);
    SceSleep(15);
    SceAtSetEnable(0x20, false);
    SceAtSetEnable(0x31, false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

static void closeTowerGate()
{
    RMF_ON(RMF_TOWER_GATE_SHUT);
    Flg_off(pG->door_flag, 0x6C);
    if (pWork->gatling[2]) {
        pWork->gatling[2]->be_flag &= ~BE_MOVE;
    }
    if (pWork->gatling[3]) {
        pWork->gatling[3]->be_flag &= ~BE_MOVE;
    }
    if (pWork->gatling[4]) {
        pWork->gatling[4]->be_flag &= ~BE_MOVE;
    }
    SceEventStart(true);
    CamCtrl.CutCall(0x1F);
    SceExec(SCE_TASK_ANY, (void*)leverBackTask2, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)leverBackTask3, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(15);
    deleteEffect(1, 4);
    deleteEffect(1, 5);
    EstSet(NULL, -1, NULL, NULL, 1, 9, 1, 4, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0xB, 1, 5, NULL, NULL);
    SndCall(6, 0x14, NULL, 0, 0, NULL);
    cObj* obj = SmdGetObjPtr(0x2B);
    obj->be_flag |= BE_MOVE;
    SndCall(6, 0x10, &obj->pos, 0, 0, NULL);
    while (obj->pos.y > 8184.0f) {
        obj->pos.y -= 100.0f;
        SceSleep(1);
    }
    obj->pos.y = 8184.0f;
    SndCall(6, 0x11, &obj->pos, 0, 0, NULL);
    SceSleep(15);
    SceAtSetEnable(0x20, true);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (pWork->gatling[2]) {
        pWork->gatling[2]->be_flag |= BE_MOVE;
    }
    if (pWork->gatling[3]) {
        pWork->gatling[3]->be_flag |= BE_MOVE;
    }
    if (pWork->gatling[4]) {
        pWork->gatling[4]->be_flag |= BE_MOVE;
    }
    SceExit();
}

static void missileTask1()
{
    cEm3d* heli = (cEm3d*)pWork->heli.getPtr();

    if (heli) {
        heli->setTarget(0, 12000.0f);
    }
    SceExec(SCE_TASK_ANY, (void*)breakTask1, NULL, 0, SCE_PRIORITY_2, NULL);
    addBreakNum();
    SceExit();
}

static void missileTask2()
{
    if (!RSF_CK(pG->room_no, RSF_BROKEN1)) {
        missileTask1();
    } else {
        cEm3d* heli = (cEm3d*)pWork->heli.getPtr();
        if (heli) {
            heli->setTarget(1, 24000.0f);
        }
        RMF_ON(RMF_BREAK2_STARTED);
        SceExec(SCE_TASK_ANY, (void*)breakTask2, NULL, 0, SCE_PRIORITY_2, NULL);
        addBreakNum();
    }
    SceExit();
}

static void missileTask3()
{
    if (!RSF_CK(pG->room_no, RSF_BROKEN1)) {
        missileTask1();
    } else {
        cEm3d* heli = (cEm3d*)pWork->heli.getPtr();
        if (heli) {
            heli->setTarget(2, 24000.0f);
        }
        SceExec(SCE_TASK_ANY, (void*)breakTask3, NULL, 0, SCE_PRIORITY_2, NULL);
        addBreakNum();
    }
    SceExit();
}

static void missileTask4()
{
    cEm3d* heli = (cEm3d*)pWork->heli.getPtr();

    if (heli) {
        heli->setTarget(3, 24000.0f);
    }
    SceExec(SCE_TASK_ANY, (void*)breakTask4, NULL, 0, SCE_PRIORITY_2, NULL);
    addBreakNum();
    SceExit();
}

/* The three places of the tower */
static void missileTask5()
{
    cEm3d* heli = (cEm3d*)pWork->heli.getPtr();

    if (heli) {
        if (!RSF_CK(pG->room_no, RSF_BROKEN5) && !RSF_CK(pG->room_no, RSF_BROKEN6)) {
            if (fRand0_1() > 0.5f) {
                heli->setTarget(4, 3000.0f);
                SceExec(SCE_TASK_ANY, (void*)breakTask5, NULL, 0, SCE_PRIORITY_2, NULL);
            } else {
                heli->setTarget(5, 3000.0f);
                SceExec(SCE_TASK_ANY, (void*)breakTask6, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        } else if (!RSF_CK(pG->room_no, RSF_BROKEN5)) {
            heli->setTarget(4, 3000.0f);
            SceExec(SCE_TASK_ANY, (void*)breakTask5, NULL, 0, SCE_PRIORITY_2, NULL);
        } else if (!RSF_CK(pG->room_no, RSF_BROKEN6)) {
            heli->setTarget(5, 12000.0f);
            SceExec(SCE_TASK_ANY, (void*)breakTask6, NULL, 0, SCE_PRIORITY_2, NULL);
        } else if (!RSF_CK(pG->room_no, RSF_BROKEN7)) {
            heli->setTarget(6, 5000.0f);
            SceExec(SCE_TASK_ANY, (void*)breakTask7, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            SceExit();
        }
        addBreakNum();
    }
    SceExit();
}

static void breakTask1()
{
    cEm3d* heli = (cEm3d*)pWork->heli.getPtr();

    if (heli) {
        while (!heli->ckMissileFire()) {
            SceSleep(1);
        }
        pWork->heli.setNoSuspend(true);
        STA_ON(STATUS_FLAG_46);
        SceEventStart(true);
        CamCtrl.CutCall(8);
        do {
            if (RMF_CK(RMF_MISSILE_HIT)) {
                break;
            }
            SceSleep(1);
        } while (1);
        RMF_OFF(RMF_MISSILE_HIT);
        RSF_ON(pG->room_no, RSF_BROKEN1);
        EatMgr.destroy(pWork->eat_way[2]);
        PlWepHitCheck2(NULL, &break_pos1, &break_pos1, WEP_BLAST, 3, 7000.0f);
        Vec pos = { 59934.0f, 11941.0f, 27319.0f };
        Vec ang = { 0.0f, -0.4537856f, 0.0f };
        EstSet(NULL, -1, &pos, &ang, 1, 3, 1, 0, NULL, NULL);
        SmdSetTrans(0x1F, 0);
        SceSleep(30);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        pWork->heli.setNoSuspend(false);
        STA_OFF(STATUS_FLAG_46);
        pWork->gatling[0]->setBreak();
        pWork->em[0].destroy();
        pWork->heli_wait = 150;
        cEm3d* em = (cEm3d*)pWork->heli.getPtr();
        if (em) {
            if (pG->rank < 9) {
                em->setFreeFire();
            }
        }
    }
    SceExit();
}

static void breakTask2()
{
    do {
        if (RMF_CK(RMF_MISSILE_HIT)) {
            break;
        }
        SceSleep(1);
    } while (1);
    RMF_OFF(RMF_MISSILE_HIT);
    RSF_ON(pG->room_no, RSF_BROKEN2);
    EatMgr.destroy(pWork->eat_way[0]);
    SatMgr.destroy(pWork->sat[1]);
    PlWepHitCheck2(NULL, &break_pos2_0, &break_pos2_0, WEP_BLAST, 3, 7000.0f);
    PlWepHitCheck2(NULL, &break_pos2_1, &break_pos2_1, WEP_BLAST, 3, 7000.0f);
    SceSleep(15);
    pWork->heli.setNoSuspend(true);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    CamCtrl.CutCall(0xA);
    Vec pos = { 70721.0f, 12357.0f, 27023.0f };
    Vec ang = { 0.0f, 4.363323f, 0.0f };
    EstSet(NULL, -1, &pos, &ang, 1, 0, 1, 0, NULL, NULL);
    Vec pos2 = { 70717.0f, 12400.0f, 27019.0f };
    Vec ang2 = { 0.0f, -1.9198622f, 0.0f };
    EstSet(NULL, -1, &pos2, &ang2, 1, 2, 1, 0, NULL, NULL);
    SmdSetTrans(0x15, 0);
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->heli.setNoSuspend(false);
    STA_OFF(STATUS_FLAG_46);
    pWork->heli_wait = 150;
    SceAtDataSet_exec(0x30, SCE_LEVEL_ANY, 0, (void*)ambushTask1, NULL, 1);
    SceExit();
}

static void breakTask3()
{
    do {
        if (RMF_CK(RMF_MISSILE_HIT)) {
            break;
        }
        SceSleep(1);
    } while (1);
    RMF_OFF(RMF_MISSILE_HIT);
    RSF_ON(pG->room_no, RSF_BROKEN3);
    EatMgr.destroy(pWork->eat_way[1]);
    PlWepHitCheck2(NULL, &break_pos3_0, &break_pos3_0, WEP_BLAST, 3, 7000.0f);
    PlWepHitCheck2(NULL, &break_pos3_1, &break_pos3_1, WEP_BLAST, 3, 7000.0f);
    SceSleep(15);
    pWork->heli.setNoSuspend(true);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    CamCtrl.CutCall(9);
    Vec pos = { 59514.0f, 11200.0f, 16319.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    EstSet(NULL, -1, &pos, &ang, 1, 4, 1, 0, NULL, NULL);
    SmdSetTrans(0x21, 0);
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SatMgr.destroy(pWork->sat[0]);
    SceAtSetEnable(0x12, false);
    SceAtSetEnable(0x26, true);
    SCE_AT_DATA* area = SceAtPtr(0x2F);
    if (AreaHitCheck(&area->area, &pPL->pos)) {
        if (!(PlGetStatus() & 0x40000)) {
            pPL->setPos(58557.0f, 11819.0f, 13270.0f);
            CamCtrl.Comeback(0);
        }
    }
    SCE_AT_DATA* at = sceAtSetOtStart();
    do {
        at = sceAtGetOtAddr(at);
        if (at == NULL) {
            break;
        }
        if (at->type == 3) {
            if (AreaHitCheck(&area->area, &at->item.pos)) {
                SceAtSetEnable(at->id, false);
            }
        }
    } while (1);
    pWork->heli.setNoSuspend(false);
    STA_OFF(STATUS_FLAG_46);
    pWork->heli_wait = 150;
    SceExit();
}

static void breakTask4()
{
    cEmDoor* door;

    do {
        if (RMF_CK(RMF_MISSILE_HIT)) {
            break;
        }
        SceSleep(1);
    } while (1);
    RMF_OFF(RMF_MISSILE_HIT);
    RSF_ON(pG->room_no, RSF_BROKEN4);
    EatMgr.destroy(pWork->eat[0]);
    deleteEffect(1, 2);
    PlWepHitCheck2(NULL, &break_pos4_0, &break_pos4_0, WEP_BLAST, 3, 7000.0f);
    PlWepHitCheck2(NULL, &break_pos4_1, &break_pos4_1, WEP_BLAST, 3, 7000.0f);
    SceSleep(15);
    getRoomEtcDoor(2, &door, 1);
    if (door) {
        door->setBreak(&pPL->pos);
    }
    pWork->heli.setNoSuspend(true);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    CamCtrl.CutCall(0xB);
    Vec pos = { 79324.0f, 15600.0f, 4458.0f };
    Vec ang = { 0.0f, 0.34906584f, 0.0f };
    EstSet(NULL, -1, &pos, &ang, 1, 5, 1, 0, NULL, NULL);
    SmdSetTrans(9, 0);
    SmdSetTrans(0x10, 0);
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->heli.setNoSuspend(false);
    STA_OFF(STATUS_FLAG_46);
    pWork->heli_wait = 150;
    SceExit();
}

static void breakTask5()
{
    RMF_ON(RMF_BREAK5_STARTED);
    do {
        if (RMF_CK(RMF_MISSILE_HIT)) {
            break;
        }
        SceSleep(1);
    } while (1);
    RMF_OFF(RMF_MISSILE_HIT);
    RSF_ON(pG->room_no, RSF_BROKEN5);
    EatMgr.destroy(pWork->eat[1]);
    SceSleep(15);
    pWork->heli.setNoSuspend(true);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    CamCtrl.CutCall(0x1A);
    Vec pos = { 42666.0f, 9445.0f, -14165.0f };
    Vec ang = { 0.0f, -0.41887903f, 0.0f };
    EstSet(NULL, -1, &pos, &ang, 1, 0, 1, 0, NULL, NULL);
    PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 3, 7000.0f);
    SmdSetTrans(0x16, 0);
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->heli.setNoSuspend(false);
    STA_OFF(STATUS_FLAG_46);
    SatMgr.destroy(pWork->sat[2]);
    SceAtSetEnable(0x28, true);
    pWork->heli_wait = 150;
    if (AreaHitCheck(&SceAtPtr(0x34)->area, &pPL->pos)) {
        pPL->setPos(45469.0f, 9538.0f, -12354.0f);
        CamCtrl.Comeback(0);
    }
    if (Flg_ck(pG->loop_flag, 8)) {
        setEm(11, 0x5B);
    }
    SceExit();
}

static void breakTask6()
{
    RMF_ON(RMF_BREAK6_STARTED);
    do {
        if (RMF_CK(RMF_MISSILE_HIT)) {
            break;
        }
        SceSleep(1);
    } while (1);
    RMF_OFF(RMF_MISSILE_HIT);
    RSF_ON(pG->room_no, RSF_BROKEN6);
    EatMgr.destroy(pWork->eat[3]);
    SceSleep(15);
    SceEventStart(true);
    CamCtrl.CutCall(0x18);
    Vec pos = { 31723.0f, 10563.0f, 2719.0f };
    Vec ang = { 0.0f, -4.2184606f, 0.0f };
    EstSet(NULL, -1, &pos, &ang, 1, 0, 1, 0, NULL, NULL);
    PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 3, 7000.0f);
    SmdSetTrans(0x17, 0);
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SatMgr.destroy(pWork->sat[3]);
    SceAtSetEnable(0x29, true);
    if (AreaHitCheck(&SceAtPtr(0x35)->area, &pPL->pos)) {
        pPL->setPos(34660.0f, 10469.0f, 5587.0f);
        CamCtrl.Comeback(0);
    }
    pWork->heli_wait = 150;
    SceExit();
}

static void breakTask7()
{
    RMF_ON(RMF_BREAK7_STARTED);
    do {
        if (RMF_CK(RMF_MISSILE_HIT)) {
            break;
        }
        SceSleep(1);
    } while (1);
    RMF_OFF(RMF_MISSILE_HIT);
    RSF_ON(pG->room_no, RSF_BROKEN7);
    EatMgr.destroy(pWork->eat[2]);
    SceSleep(15);
    SceEventStart(true);
    CamCtrl.CutCall(0x19);
    Vec pos = { 25412.0f, 13235.0f, -14502.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    EstSet(NULL, -1, &pos, &ang, 1, 0, 1, 0, NULL, NULL);
    PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 3, 7000.0f);
    SmdSetTrans(0x18, 0);
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->heli_wait = 150;
    SceExit();
}

static void evt_r320s00_func(Event* evt, int)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteEffect(0x2001, 6);
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 7) {
            if (evt->frame == 120) {
                FadeOut(2, evt->max_frame - 120);
            }
        }
        break;
    case EVT_FUNC_END:
        EstSet(NULL, -1, NULL, NULL, 1, 0xE, 0x2001, 6, NULL, NULL);
        break;
    case EVT_FUNC_CANCEL:
        RMF_ON(RMF_CANCEL_START);
        break;
    }
}

static void evt_r320s01_func(Event* evt, int)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteEffect(0x2001, 6);
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 0) {
            if (evt->frame == 0) {
                FadeIn(2, 30);
            }
        }
        break;
    case EVT_FUNC_END:
        FadeOut(2, 0);
        EstSet(NULL, -1, NULL, NULL, 1, 0xE, 0x2001, 6, NULL, NULL);
        break;
    }
}

#define SQUARE(x) ((x) * (x))

/* The enemies that are farthest away go until only num are left. */
static void destroyFarEm(u32 num)
{
    pWork->em_num = SceCountEmAliveV2(0x10, 0x20);
    if (pWork->em_num > num) {
        int destroy_num = pWork->em_num - num;

        for (int i = 0; i < destroy_num; i++) {
            u32 no = 0xFFFFFFFF;
            float max = 0.0f;

            for (u32 j = 0; j < EM_NUM; j++) {
                if (j != 32 && j != 27 && j != 37 && j != 0 && j != 18 && j != 26) {
                    if (pWork->em[j].isActive() == true) {
                        float dist = SQUARE(pWork->em[j].getPtr()->pos.x - pPL->pos.x)
                                     + SQUARE(pWork->em[j].getPtr()->pos.y - pPL->pos.y)
                                     + SQUARE(pWork->em[j].getPtr()->pos.z - pPL->pos.z);
                        if (dist > 3000.0f) {
                            if (max < dist) {
                                max = dist;
                                no = j;
                            }
                        }
                    }
                }
            }
            if (no != 0xFFFFFFFF) {
                pWork->em[no].destroy();
            }
        }
    }
}

static void addEmTask()
{
    setEm(53, 0x2D);
    setEm(51, 0x36);
    SceExit();
}

static void shutterTask()
{
    Flg_on(pG->door_flag, 0x6E);
    RSF_ON(pG->room_no, RSF_SHUTTER_OPEN);
    deleteEffect(1, 6);
    EstSet(NULL, -1, NULL, NULL, 1, 0x14, 1, 6, NULL, NULL);
    SndCall(6, 0x14, NULL, 0, 0, NULL);
    SceAtSetEnable(0x2C, false);
    SceEventStart(true);
    CamCtrl.CutCall(0x25);
    SceSleep(15);
    SndCall(6, 0x1A, &SmdGetObjPtr(0x36)->pos, 0, 0, NULL);
    SndCall(6, 0x1B, &SmdGetObjPtr(0x36)->pos, 0, 0, NULL);
    SmdGetObjPtr(0x36)->be_flag |= BE_MOVE;
    for (u32 i = 0; i < 30; i++) {
        SmdGetObjPtr(0x36)->parts->pos.x -= 38.0f;
        SceSleep(1);
    }
    SceSleep(15);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void shutterOpenTask()
{
    SceSleep(1);
    SceAtSetEnable(0x2C, false);
    SmdGetObjPtr(0x36)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x36)->parts->pos.x -= 1140.0f;
    EstSet(NULL, -1, NULL, NULL, 1, 0x14, 1, 6, NULL, NULL);
    SceExit();
}

/* The music plays while they know where the player is. */
static void bgmTask()
{
    int is_play = 0;

    for (;;) {
        if (SceCkFindPL(NULL) == 1 || !RSF_CK(pG->room_no, RSF_GATLING3_SET)) {
            if (is_play == 0) {
                SndRoomStrStart(1, 0, true);
                is_play = 1;
            }
        } else {
            if (is_play == 1) {
                SndRoomStrStop(3);
                is_play = 0;
            }
        }
        SceSleep(1);
    }
}

static void streamTask()
{
    SceSleep(3);
    SndStrReq(1, 0xEE, 0x80000003, 0, 0, 0.0f);
    SceExit();
}

static void lookGateTask()
{
    if (pWork->gatling[2]) {
        pWork->gatling[2]->be_flag &= ~BE_MOVE;
    }
    if (pWork->gatling[3]) {
        pWork->gatling[3]->be_flag &= ~BE_MOVE;
    }
    if (pWork->gatling[4]) {
        pWork->gatling[4]->be_flag &= ~BE_MOVE;
    }
    SceUpCut(1, 0x1F, -1, UP_CUT_ATTR_NONE);
    if (pWork->gatling[2]) {
        pWork->gatling[2]->be_flag |= BE_MOVE;
    }
    if (pWork->gatling[3]) {
        pWork->gatling[3]->be_flag |= BE_MOVE;
    }
    if (pWork->gatling[4]) {
        pWork->gatling[4]->be_flag |= BE_MOVE;
    }
    SceExit();
}

static void termTask()
{
    RSF_ON(pG->room_no, RSF_TERM_SEEN);
    OpeSetOpenTerm((OpeMdtNo)0x15, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    SceExit();
}

static void addEmTask1()
{
    if (SceCountEmAliveV2(0x10, 0x20) < 9) {
        setEm(10, 0x4F);
    }
    SceExit();
}

static void addEmTask2()
{
    if (SceCountEmAliveV2(0x10, 0x20) < 4) {
        setEm(21, 0x57);
    }
    SceExit();
}

static void addEmTask3()
{
    if (SceCountEmAliveV2(0x10, 0x20) < 4) {
        setEm(20, 0x56);
    }
    SceExit();
}
