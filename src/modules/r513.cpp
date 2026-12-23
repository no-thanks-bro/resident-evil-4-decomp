/* Room 513: the two towers with the guns, the gondolas, and the alarm */
#include "noname.h"
#include "fade_white.h"
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "eff_sys.h"
#include "em.h"
#include "em4e.h"
#include "em_box.h"
#include "em_set.h"
#include "em_wrap.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "obj_battery.h"
#include "obj_gon.h"
#include "obj02.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "sscrn.h"
#include "st5.h"
#include "sub.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R513_SAVE_FLAG {
    RSF_BOX_OPEN = 2,
    RSF_TOWER0_SEEN = 3,
    RSF_TOWER1_SEEN = 4,
    RSF_TOWER1_FALLEN = 5,
    RSF_TOWER1_GATE_FREE = 6,        /* the enemy at the gun in front of it is dead */
    RSF_BATTERY0_BROKEN = 7,
    RSF_BATTERY0_USED = 8,
    RSF_KEY0_USED = 9,
    RSF_KEY1_USED = 10,
    RSF_GONDOLA_ON = 11,
    RSF_SAVED = 12,
    RSF_BATTERY1_USED = 13,
    RSF_FALL_END = 14,
    RSF_CALL_NUM = 15,               /* six bits: how many enemies came */
};

/* What holds until the player leaves. */
enum R513_ROOM_FLAG {
    RMF_CLOCK_STARTED = 1,           /* the first one of the second tower is dead: the alarm */
    RMF_CLOCK_STOPPED = 2,
    RMF_TIME_UP = 3,
    RMF_TOWER1_TASK_ON = 4,
    RMF_TOWER1_CLEARED = 5,
    RMF_BATTERY0_END = 6,
    RMF_CANCEL_FALL = 7,
    RMF_TOWER0_CLEARED = 8,
    RMF_AT_BATTERY1 = 9,
};

#define GON_NUM 4
#define BATTERY_NUM 2
#define SAT_NUM 4
#define EAT_NUM 9

/* The enemies: 0 to 58 come and go, 59 to 66 sit at the guns (61, 62 and 64 at the first tower, the others at the
   second), the last one is there when the tower has fallen. */
enum {
    EM_AFTER_FALL = 67,
    EM_NUM
};

#define EM_CALL_MAX 50    /* how many come while the player sits at a gun */
#define EM_CALL_ALIVE 4   /* as many of them at a time */

struct R513_WORK {
    cEmWrap em[EM_NUM];              /* 0x00 */
    cObjGon* gon[GON_NUM];           /* 0x330 */
    u8 field_0x340[0x4];             /* 0x340 */
    cObjBattery* battery[BATTERY_NUM]; /* 0x344: the two guns that the player can use */
    cSat* sat[SAT_NUM];              /* 0x34C */
    cSat* eat[EAT_NUM];              /* 0x35C */
    u8 eff_kind;                     /* 0x380: of the light on the key item */
    u8 last_no;                      /* 0x381: the last enemy at a gun of the first tower */
    SCE_TASK* fall_task;             /* 0x384 */
    SCE_TASK* area0_task;            /* 0x388 */
    SCE_TASK* area1_task;            /* 0x38C */
    SCE_TASK* tower1_task;           /* 0x390 */
    SCE_TASK* eff_task;              /* 0x394 */
    int area;                        /* 0x398: where the player is, for the enemies at the guns */
    int str_id;                      /* 0x39C */
    int gon_se;                      /* 0x3A0 */
    Vec pl_pos;                      /* 0x3B0: where the player stood before he sat down at a gun */
    u32 count;                       /* 0x3C0 */
    int call_num0;                   /* 0x3C4: how many enemies came while he sat there */
    int call_num1;                   /* 0x3C8 */
};

/* The two guns. */
static Vec battery_pos[BATTERY_NUM] = { { -14618.0f, -4176.0f, -13778.0f }, { 12931.0f, 2024.0f, 1088.0f } };
static Vec battery_ang[BATTERY_NUM] = { { 0.0f, 0.75f * PI, 0.0f }, { 0.0f, PI, 0.0f } };

static int em_max = 8;

/* How the enemies at the guns shoot, for each part of the room where the player can be: how long they fire and wait,
   when they begin, and what they shoot at (0 = the player). */
static u32 snipe0_delay[3][2] = { { 150, 150 }, { 150, 150 }, { 150, 150 } };
static int snipe0_start[3] = { 15, 30, 0 };
static Vec snipe0_pos[3][3] = {
    { { 10750.0f, -11000.0f, -1750.0f }, { -9852.0f, -5800.0f, -1869.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 14505.0f, -5000.0f, -1817.0f }, { -9852.0f, -5800.0f, -1869.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 19000.0f, 1000.0f, 2670.0f }, { -9852.0f, -5800.0f, -1869.0f }, { 0.0f, 0.0f, 0.0f } },
};
static u32 snipe1_delay[5][2] = { { 90, 90 }, { 90, 90 }, { 90, 90 }, { 90, 90 }, { 90, 90 } };
static int snipe1_start[5] = { 15, 15, 30, 0, 0 };
static Vec snipe1_pos[5] = {
    { 25365.0f, 5345.0f, -25850.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 34380.0f, 0.0f, -11560.0f },
    { 25715.0f, 5345.0f, -32810.0f },
};
static u32 snipe2_delay[5][2] = { { 90, 90 }, { 90, 90 }, { 90, 90 }, { 90, 90 }, { 90, 90 } };
static int snipe2_start[5] = { 15, 30, 15, 0, 0 };
static Vec snipe2_pos[5] = {
    { 0.0f, 0.0f, 0.0f }, { 13730.0f, 400.0f, -12050.0f }, { 0.0f, 0.0f, 0.0f }, { 16150.0f, 400.0f, -480.0f },
    { 0.0f, 0.0f, 0.0f },
};
static u32 snipe3_delay[5][2] = { { 90, 90 }, { 90, 90 }, { 90, 90 }, { 90, 90 }, { 90, 90 } };
static int snipe3_start[5] = { 0, 30, 0, 15, 15 };
static Vec snipe3_pos[5] = {
    { 0.0f, 0.0f, 0.0f }, { 36750.0f, -2000.0f, -32610.0f }, { 9745.0f, -5600.0f, -5420.0f },
    { 1300.0f, -5000.0f, -30240.0f }, { 0.0f, 0.0f, 0.0f },
};
static u32 snipe4_delay[5][2] = { { 90, 90 }, { 90, 90 }, { 90, 90 }, { 90, 90 }, { 90, 90 } };
static int snipe4_start[5] = { 15, 15, 30, 0, 0 };
static Vec snipe4_pos[5] = {
    { 25365.0f, 5345.0f, -25850.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 34380.0f, 0.0f, -11560.0f },
    { 0.0f, 0.0f, 0.0f },
};
/* The same while the player sits at a gun himself. */
static u32 battery0_delay[3][2] = { { 120, 45 }, { 150, 45 }, { 120, 60 } };
static float battery0_range = 300.0f;
static u32 battery1_delay[5][2] = { { 120, 45 }, { 120, 45 }, { 120, 45 }, { 120, 45 }, { 120, 45 } };
static float battery1_range = 300.0f;

/* Where the enemies go who come then. */
static Vec call0_pos[EM_CALL_ALIVE] = {
    { 1600.0f, -5000.0f, -23540.0f }, { 4995.0f, -5000.0f, -24325.0f }, { 8300.0f, -5000.0f, -24890.0f },
    { -6050.0f, -8000.0f, -28320.0f },
};
static int call0_no = 0;
static Vec call1_pos[EM_CALL_ALIVE] = {
    { 1600.0f, -5000.0f, -23540.0f }, { 3850.0f, -5000.0f, -29700.0f }, { -9115.0f, -8000.0f, -32545.0f },
    { -9675.0f, -13000.0f, -25250.0f },
};
static int call1_no = 0;

/* How the tower falls. */
static float fall_shake = 5.0f;
static float fall_speed_x = -110.0f;
static float fall_speed_y = -180.0f;
static float fall_start_x = -12000.0f;
static float fall_ang_x = -8000.0f;
static float fall_ang_z = 500.0f;
static float fall_ang_z_add = 2.0f;

static int alarm_time = 33;

static R513_WORK* pWork;

/* What is broken when the tower falls. */
static const u8 tower_tbl[36] = {
    0x03, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x14, 0x20, 0x29, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3E, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0xAC, 0xAD, 0xAE,
};

void R513Last();
static void destroyStrayEm();
static void initSat();
static void clearSat();
static void initEat();
static void clearEat();
static void openTower0Sat();
static void openEat();
static void closeTower0Eat();
static void closeTower1Eat();
static void initGunEm();
static void startTower0Em();
static void initBattery();
static void initGon(int moving);
static void checkGonAt();
static void rideGon(int no);
static void callEm(int no, int list_no, int mode);
static void startEmTask();
static void atEnemy0();
static void atEnemy1();
static void atEnemy2();
static void atEnemy3();
static void atEnemy4();
static void atEnemy5();
static void atEnemy6();
static void setBattery0Em();
static void destroyBattery0Em();
static void setBattery1Em();
static void setOpenedBox(int obj_no);
static void openBox(int obj_no);
static void startBattery(int no);
static void endBattery(int no);
static void snipe0Task(int area);
static void snipe1Task();
static void snipe2Task();
static void snipe3Task();
static void snipe4Task();
static void area0Task();
static void area1Task();
static void aimBattery0();
static void aimBattery1();
static void saveCallNum(int num);
static void loadCallNum(int* num);
static void callBattery0Em();
static void battery0Task();
static void callBattery1Em();
static void destroyBattery1Em();
static void battery1Task();
static void shootBattery0();
static void breakBattery0End();
static void breakBattery0Task();
static void tower0Task();
static void tower1Task();
static void getKey1Task();
static void startGonSe();
static void gonEnd();
static void startGon();
static void gonTask();
static void showEmTask();
static void setTower0Em();
static void tower0Begin();
static void tower0End();
static void atTower0();
static void farDeleteTask();
static void tower1Begin();
static void tower1End();
static void atTower1();
static void showTower();
static void hideTower();
static void fallTask();
static void fallBegin();
static void fallEnd();
static void atFall();
static void atKey0();
static void key0Task();
static void atKey1();
static void key1Task();
static void alarmTask();
static void alarmStartTask();
static void alarmCancel();
static void alarmEnd();
static void countTask();
static void saveTask();
static void clearAt();
static void clearRoom();
static void effTask();

/* The first gun with its key item (0x31) in it: two parts of it move. */
inline void setKey0()
{
    Vec pos = { -14942.5205f, -4104.86f, -12725.28f };
    cObj* obj = SmdGetObjPtr(0xA7);

    obj->pos = pos;
    obj->be_flag |= BE_TRANS | BE_MOVE;
    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 75), NULL, 0, 1, 0);
    obj = SmdGetObjPtr(0xA5);
    obj->be_flag |= BE_TRANS | BE_MOVE;
    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 76), NULL, 0, 1, 0);
}

void R513Init()
{
    pWork = (R513_WORK*)mem_calloc(sizeof(R513_WORK), NULL, 0, true, 13, 16);
    loadCallNum(&pWork->call_num0);
    pG->em10_jump_motion = DataAdr(pG->room_data, 48);
    SceExec(19, (void*)R513Last, NULL, 0, SCE_PRIORITY_2, NULL);
    WireSetMot((WireIdEnum)5, DataAdr(pG->room_data, 47), DataAdr(pG->room_data, 46), 0, 0, 0, 0, 0, 0);
    WireSetMot((WireIdEnum)10, DataAdr(pG->room_data, 83), DataAdr(pG->room_data, 82), 0, 0, 0, 0, 0, 0);
    WireSetMot((WireIdEnum)11, DataAdr(pG->room_data, 85), DataAdr(pG->room_data, 84), 0, 0, 0, 0, 0, 0);
    WireSetMot((WireIdEnum)6, DataAdr(pG->room_data, 71), DataAdr(pG->room_data, 67),
               DataAdr(pG->room_data, 72), DataAdr(pG->room_data, 68), DataAdr(pG->room_data, 73), DataAdr(pG->room_data, 69),
               DataAdr(pG->room_data, 74), DataAdr(pG->room_data, 70));
    if (RSF_CK(pG->room_no, RSF_GONDOLA_ON)) {
        initGon(true);
        startGon();
    } else {
        initGon(false);
        SeAtSetOnOff(0, 0);
        SeAtSetOnOff(1, 0);
        SeAtSetOnOff(2, 0);
    }
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)rideGon, (void*)0, 1);
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)rideGon, (void*)1, 1);
    SceAtDataSet_exec(17, SCE_LEVEL_ANY, 0, (void*)rideGon, (void*)2, 1);
    if (!RSF_CK(pG->room_no, RSF_TOWER1_FALLEN)) {
        SceExec(SCE_TASK_ANY, (void*)startEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)atEnemy0, NULL, 1);
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)atEnemy1, NULL, 1);
        SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)atEnemy2, NULL, 1);
        SceAtDataSet_exec(15, SCE_LEVEL_ANY, 0, (void*)atEnemy3, NULL, 1);
        SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)atEnemy4, NULL, 1);
        SceAtDataSet_exec(13, SCE_LEVEL_ANY, 0, (void*)atEnemy5, NULL, 1);
        SceAtDataSet_exec(14, SCE_LEVEL_ANY, 0, (void*)atEnemy6, NULL, 1);
    } else {
        pWork->em[EM_AFTER_FALL].setEm(32, -1, true, true, true);
    }
    SceSetItemEvent(8, 0xAD, RSF_BOX_OPEN, 0x1B, (void*)openBox, (void*)setOpenedBox, (void*)0xAD, false);
    initSat();
    initEat();
    if (RSF_CK(pG->room_no, RSF_GONDOLA_ON)) {
        openTower0Sat();
    }
    initBattery();
    initGunEm();
    cObj* obj = SmdGetObjPtr(0xAE);
    obj->be_flag |= BE_TRANS;
    obj = SmdGetObjPtr(0xAF);
    obj->be_flag |= BE_TRANS;
    SceAtDataSet_exec(21, SCE_LEVEL_ANY, 0, (void*)battery0Task, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_KEY0_USED)) {
        SceAtSetEnable(21, false);
        SceExec(SCE_TASK_ANY, (void*)key0Task, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtDataSet_exec(23, SCE_LEVEL_ANY, 0, (void*)atKey0, NULL, 1);
    } else {
        SceAtSetEnable(23, false);
        setKey0();
    }
    SceAtDataSet_exec(22, SCE_LEVEL_ANY, 0, (void*)battery1Task, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_KEY1_USED)) {
        SceAtSetEnable(22, false);
        SceExec(SCE_TASK_ANY, (void*)key1Task, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtDataSet_exec(24, SCE_LEVEL_ANY, 0, (void*)atKey1, NULL, 1);
    } else {
        SceAtSetEnable(24, false);
    }
    if (RSF_CK(pG->room_no, RSF_BATTERY0_BROKEN)) {
        SceAtSetEnable(21, false);
        SceAtSetEnable(23, false);
        SmdGetObjPtr(0xA1)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0x9F)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0xA5)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0xA7)->be_flag &= ~BE_TRANS;
        EstSet(NULL, -1, NULL, NULL, 1, 29, 1, 0, NULL, NULL);
        SceAtSetEnable(31, true);
        SceAtSetEnable(32, true);
        SeAtSetOnOff(3, 1);
    } else {
        SceAtSetEnable(31, false);
        SceAtSetEnable(32, false);
        SeAtSetOnOff(3, 0);
    }
    if (!RSF_CK(pG->room_no, RSF_TOWER0_SEEN)) {
        SceAtDataSet_exec(18, SCE_LEVEL_ANY, 0, (void*)atTower0, NULL, 1);
    } else if (!RSF_CK(pG->room_no, RSF_GONDOLA_ON)) {
        startTower0Em();
        SceExec(SCE_TASK_ANY, (void*)tower0Task, NULL, 0, SCE_PRIORITY_2, NULL);
        pWork->area = -1;
        pWork->area0_task = SceExec(SCE_TASK_ANY, (void*)area0Task, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_TOWER1_SEEN)) {
        SceAtSetEnable(27, false);
        SceAtSetEnable(28, false);
        SceAtSetEnable(35, false);
        SceAtSetEnable(36, false);
        SceAtSetEnable(37, false);
        SceAtDataSet_exec(19, SCE_LEVEL_ANY, 0, (void*)atTower1, NULL, 1);
    }
    if (RSF_CK(pG->room_no, RSF_TOWER1_FALLEN)) {
        cEmBox* box;

        hideTower();
        clearRoom();
        getRoomEtcBox(4, &box, 1);
        box->pos.y -= 1000000.0f;
        getRoomEtcBox(5, &box, 1);
        box->pos.y -= 1000000.0f;
        getRoomEtcBox(6, &box, 1);
        box->pos.y -= 1000000.0f;
        SmdGetObjPtr(0xAF)->be_flag &= ~BE_TRANS;
    } else {
        SceAtDataSet_exec(20, SCE_LEVEL_ANY, 0, (void*)atFall, NULL, 1);
        EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_SAVED)) {
        SceExec(SCE_TASK_ANY, (void*)saveTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (RSF_CK(pG->room_no, RSF_TOWER0_SEEN) && !RSF_CK(pG->room_no, RSF_TOWER1_FALLEN)) {
        SndRoomStrStart(1, 0, true);
    }
}

void R513Main()
{
    checkGonAt();
    pWork->count++;
    if (pWork->count > 150) {
        pWork->count = 0;
        if (!RSF_CK(pG->room_no, RSF_FALL_END)) {
            destroyStrayEm();
        }
    }
}

void R513Last()
{
    for (;;) {
        STA_OFF(STATUS_FLAG_1A);
        SceSleep(1);
    }
}

static void destroyStrayEm()
{
    for (int i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true && pWork->em[i].isActive() == false && pWork->em[i].ckResetEnable()) {
            pWork->em[i].destroy();
        }
    }
}

static void initSat()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    for (int i = 0; i < SAT_NUM; i++) {
        pWork->sat[i] = NULL;
    }
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 9);
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 10);
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 11);
    pWork->sat[3] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 12);
    for (int i = 0; i < SAT_NUM; i++) {
        setSat(pWork->sat[i], true);
    }
}

static void clearSat()
{
    for (int i = 0; i < SAT_NUM; i++) {
        if (pWork->sat[i]) {
            SatFlagOff(pWork->sat[i], 4);
        }
    }
    pWork->sat[3]->flag |= 4;
}

static void initEat()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    for (int i = 0; i < EAT_NUM; i++) {
        pWork->eat[i] = NULL;
    }
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 2);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 3);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 4);
    pWork->eat[3] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 5);
    pWork->eat[4] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 6);
    pWork->eat[5] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    pWork->eat[6] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 7);
    pWork->eat[7] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 8);
    pWork->eat[8] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 9);
    for (int i = 0; i < EAT_NUM; i++) {
        if (pWork->eat[i]) {
            switch (i) {
            case 0:
            case 1:
            case 4:
            case 6:
            case 7:
                pWork->eat[i]->flag &= ~4;
                break;
            default:
                pWork->eat[i]->flag |= 4;
                break;
            }
        }
    }
}

static void clearEat()
{
    for (int i = 0; i < EAT_NUM; i++) {
        if (pWork->eat[i]) {
            SatFlagOff(pWork->eat[i], 4);
        }
    }
}

/* The way at the first tower is free. */
static void openTower0Sat()
{
    int sat[3] = { 1, 0, 2 };
    int eat[3] = { 3, 2, 5 };

    for (int i = 0; i < 3; i++) {
        SatFlagOff(pWork->sat[sat[i]], 4);
        SatFlagOff(pWork->eat[eat[i]], 4);
    }
}

/* Nothing stops the shots of the player at the gun. */
static void openEat()
{
    int eat[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    int num = 8;

    for (int i = 0; i < num; i++) {
        SatFlagOff(pWork->eat[eat[i]], 4);
    }
}

static void closeTower0Eat()
{
    int no[3] = { 61, 62, 64 };
    int eat[3] = { 3, 2, 5 };
    int num = 3;

    for (int i = 0; i < num; i++) {
        cEm* em = pWork->em[no[i]].getPtr();

        if (em && em->hp > 0) {
            pWork->eat[eat[i]]->flag |= 4;
        }
    }
}

static void closeTower1Eat()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int eat[5] = { 1, 0, 4, 6, 7 };
    int num = 5;

    for (int i = 0; i < num; i++) {
        cEm* em = pWork->em[no[i]].getPtr();

        if (em && em->hp > 0) {
            pWork->eat[eat[i]]->flag |= 4;
        }
    }
}

static void initGunEm()
{
    int no[8] = { 59, 60, 61, 62, 63, 64, 65, 66 };
    int list_no[8] = { 23, 25, 26, 27, 28, 29, 30, 31 };
    int num = 8;
    int gatling_num = 0;

    for (int i = 0; i < num; i++) {
        pWork->em[no[i]].setEm(list_no[i], -1, false, true, true);
        cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();
        if (em && em->type == 0) {
            if (gatling_num++ & 1) {
                em->setGatlingSound(1);
            }
        }
    }
    {
        int hide_no[5] = { 59, 60, 63, 65, 66 };
        int hide_num = 5;

        for (int i = 0; i < hide_num; i++) {
            pWork->em[hide_no[i]].setTrans(false);
        }
    }
}

static void startTower0Em()
{
    int no[3] = { 61, 62, 64 };
    int num = 3;

    for (int i = 0; i < num; i++) {
        cEm* em = pWork->em[no[i]].getPtr();

        if (em) {
            em->em_flag |= 1;
            em->setNoSuspend(false);
        }
    }
}

static void initBattery()
{
    u32 type[BATTERY_NUM] = { 0, 1 };
    u32 model[BATTERY_NUM] = { DataAdr(pG->room_data, 51), DataAdr(pG->room_data, 49) };
    u32 tpl[BATTERY_NUM] = { DataAdr(pG->room_data, 52), DataAdr(pG->room_data, 50) };

    for (int i = 0; i < BATTERY_NUM; i++) {
        pWork->battery[i] = SetObjBattery(model[i], tpl[i], &battery_pos[i], &battery_ang[i], type[i]);
        pWork->battery[i]->be_flag &= ~BE_MOVE;
        pWork->battery[i]->be_flag &= ~BE_TRANS;
    }
    cObj* obj = SmdGetObjPtr(0xA7);
    obj->be_flag &= ~BE_TRANS;
    obj = SmdGetObjPtr(0xA8);
    obj->be_flag &= ~BE_TRANS;
}

static void initGon(int moving)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    for (int i = 0; i < GON_NUM; i++) {
        pWork->gon[i] = SetObjGon(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang, i);
        cObjGon* gon = pWork->gon[i];
        OBJ_GON_WORK* wk = &gon->wk;
        if (gon) {
            gon->be_flag |= BE_NO_CLIP;
            gon->setNoSuspend(true);
            MotionSetCore(gon, &gon->motion, (void*)DataAdr(pG->room_data, 36), NULL, 0, 4, i * 250);
            if (moving) {
                wk->moving = 1;
            } else {
                wk->moving = 0;
            }
        }
    }
    SmdGetObjPtr(0x40)->model_info->blend_flag = 0;
    SmdGetObjPtr(0x41)->type = 0;
    SmdGetObjPtr(0x42)->type = 0;
}

/* Where the player can get on or off. */
static void checkGonAt()
{
    int at[3] = { 0, 1, 17 };

    for (int i = 0; i < 3; i++) {
        SceAtSetEnable(at[i], false);
    }
    if (RSF_CK(pG->room_no, RSF_GONDOLA_ON)) {
        for (int i = 0; i < GON_NUM; i++) {
            if (pWork->gon[i]) {
                pWork->gon[i]->getPartsPtr(1);
                for (int j = 0; j < 3; j++) {
                    SceAtSetEnable(at[j], true);
                    if (STA_CK(STATUS_FLAG_1A)) {
                        SceAtSetActType(at[j], ACTION_TYPE_GET_OFF);
                    } else {
                        SceAtSetActType(at[j], ACTION_TYPE_GET_ON);
                    }
                }
            }
        }
    }
}

/* The player jumps onto a gondola or off it. */
static void rideGon(int no)
{
    u32 mot[2][3] = {
        { DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 41), DataAdr(pG->room_data, 42) },
        { DataAdr(pG->room_data, 43), DataAdr(pG->room_data, 44), DataAdr(pG->room_data, 45) },
    };
    u32 gon_mot[2][3] = {
        { DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35) },
        { DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 39) },
    };
    Vec end_pos[2][3] = {
        { { 12200.0f, -13000.0f, -21600.0f }, { 12200.0f, -5600.0f, -5050.0f }, { 12200.0f, -11000.0f, -5400.0f } },
        { { 12200.0f, -11000.0f, -5400.0f }, { 12200.0f, -13000.0f, -21600.0f }, { 12200.0f, -5600.0f, -5050.0f } },
    };
    Vec end_ang[2][3] = {
        { { 0.0f, -3.14f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, -3.14f, 0.0f } },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, -2.29f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    SceEventStart(false);
    for (int i = 0; i < GON_NUM; i++) {
        cObjGon* gon = pWork->gon[i];

        if (gon) {
            gon->setNoSuspend(false);
        }
    }
    int off = STA_CK(STATUS_FLAG_1A) != 0;
    pPL->carry_flag &= ~1;
    float near_dis = 1000000000000.0f;
    int near_no = GON_NUM;
    if (off == 0) {
        for (int i = 0; i < GON_NUM; i++) {
            cObjGon* gon = pWork->gon[i];

            if (gon) {
                cParts* parts = gon->getPartsPtr(1);
                float dis = GetDistance(&pPL->pos, &parts->world);
                if (dis <= near_dis) {
                    near_dis = dis;
                    near_no = i;
                }
            }
        }
    }
    cObj* obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
    if (obj) {
        obj->be_flag |= BE_NO_CLIP;
        obj->setNoSuspend(true);
        MotionSetCore(obj, &obj->motion, (void*)gon_mot[off][no], NULL, 0, 1, 0);
    }
    pPL->beginEvent(0);
    pPL->atari_info.offSca();
    pPL->setNoSuspend(true);
    pPL->setPos(pos);
    pPL->setAng(ang);
    MotionSetCore(pPL, &pPL->motion, (void*)mot[off][no], NULL, 0, 0x201, 0);
    while (MotionGetState(pPL) == 0) {
        SceSleep(1);
    }
    if (obj) {
        ObjMgr.destroy(obj);
    }
    if (off == 0) {
        if (near_no != GON_NUM) {
            cObjGon* gon = pWork->gon[near_no];

            if (gon) {
                cParts* parts = gon->getPartsPtr(1);
                pPL->setPos(parts->world);
            }
        }
    } else {
        pPL->setPos(end_pos[off][no]);
    }
    if (RSF_CK(pG->room_no, RSF_TOWER1_GATE_FREE) && off == 1 && no == 1) {
        Vec v = end_ang[1][1];
        v.y = -2.8f;
        pPL->setAng(v);
    } else {
        pPL->setAng(end_ang[off][no]);
    }
    MotionClear(pPL, 0);
    pPL->move();
    pPL->atari_info.onSca();
    for (int i = 0; i < GON_NUM; i++) {
        cObjGon* gon = pWork->gon[i];

        if (gon) {
            gon->setNoSuspend(true);
        }
    }
    SceEventEnd(0);
    SceExit();
}

/* An enemy of the list comes. mode: 0 = he waits, 16 = he knows where the player is, else he goes to him. */
static void callEm(int no, int list_no, int mode)
{
    cEm* em = EmSetEvent(&pG->em_list[list_no]);

    if (em != errEm) {
        em->list_no = list_no;
        pWork->em[no].setPtr(em, true);
        pWork->em[no].setFlag(1);
        if (mode != 0) {
            if (mode == 16) {
                pWork->em[no].setFindPL();
            } else {
                pWork->em[no].setGoto(&pPL->pos, mode);
            }
        }
    }
}

static void startEmTask()
{
    SceSleep(1);
    callEm(0, 93, 16);
    callEm(1, 94, 8);
    callEm(3, 96, 16);
    SceDestroyEm(0x10, 0x20);
    SceExit();
}

static void atEnemy0()
{
    EmFarDelete(em_max - 2, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
    SceSleep(1);
    SceExit();
}

static void atEnemy1()
{
    if (RSF_CK(pG->room_no, RSF_TOWER1_GATE_FREE)) {
        EmFarDelete(em_max - 2, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
        callEm(40, 133, 16);
        SceSleep(1);
        callEm(41, 133, 16);
    } else {
        EmFarDelete(em_max - 5, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
        callEm(11, 104, 15);
        SceSleep(1);
        callEm(12, 105, 15);
        SceSleep(1);
        callEm(13, 106, 15);
        SceSleep(1);
        callEm(16, 109, 16);
        SceSleep(1);
        callEm(29, 122, 16);
    }
    SceExit();
}

static void atEnemy2()
{
    if (RSF_CK(pG->room_no, RSF_TOWER1_GATE_FREE)) {
        EmFarDelete(em_max - 4, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
        callEm(25, 118, 16);
        SceSleep(1);
        callEm(45, 138, 16);
        SceSleep(1);
        callEm(46, 139, 16);
        SceSleep(1);
        callEm(47, 140, 16);
    } else {
        EmFarDelete(em_max - 5, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
        callEm(15, 108, 16);
        SceSleep(1);
        callEm(17, 110, 16);
        SceSleep(1);
        callEm(19, 112, 16);
    }
    SceExit();
}

static void atEnemy3()
{
    EmFarDelete(em_max - 1, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
    callEm(38, 131, 15);
    SceExit();
}

static void atEnemy4()
{
    EmFarDelete(em_max - 2, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
    callEm(22, 115, 15);
    SceSleep(1);
    callEm(23, 116, 8);
    SceExit();
}

static void atEnemy5()
{
    if (!RSF_CK(pG->room_no, RSF_TOWER1_GATE_FREE)) {
        SceExit();
    }
    EmFarDelete(em_max - 4, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
    callEm(32, 125, 16);
    SceSleep(1);
    callEm(33, 126, 16);
    SceSleep(1);
    callEm(34, 127, 16);
    SceSleep(1);
    callEm(35, 128, 16);
    SceExit();
}

static void atEnemy6()
{
    EmFarDelete(em_max - 2, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
    callEm(30, 123, 16);
    SceSleep(1);
    callEm(31, 124, 16);
    SceExit();
}

static void setBattery0Em()
{
    SceDestroyEm(0x10, 0x20);
    callEm(48, 141, 16);
    callEm(49, 142, 16);
    callEm(50, 143, 16);
}

static void destroyBattery0Em()
{
    if (pWork->em[48].isAlive()) {
        pWork->em[48].destroy();
    }
    if (pWork->em[49].isAlive()) {
        pWork->em[49].destroy();
    }
    if (pWork->em[50].isAlive()) {
        pWork->em[50].destroy();
    }
}

static void setBattery1Em()
{
    SceDestroyEm(0x10, 0x20);
    callEm(20, 113, 16);
    callEm(36, 129, 16);
    callEm(37, 130, 16);
    callEm(39, 132, 16);
}

static void setOpenedBox(int obj_no)
{
    if (obj_no == 0xAD) {
        OpenBoxMain(OPEN_BOX_LID_Z_PLUS, true, 91, 2, -1, -1);
    }
    SceExit();
}

static void openBox(int obj_no)
{
    if (obj_no == 0xAD) {
        OpenBoxMain(OPEN_BOX_LID_Z_PLUS, false, 91, 2, -1, -1);
    }
}

/* Removes the enemies that are too near to the player. */
u32 r513_em_near_delete(float dis, EM_WRAP_NO max)
{
    SceCountEmAliveGanado();
    int num = 0;
    for (int i = 0; i < max; i++) {
        if (pWork->em[i].isActive() == true && pWork->em[i].getPtr()->id != 0x4B && pWork->em[i].getPtr()->id != 0x4E) {
            switch (pWork->em[i].getType()) {
            case 2:
            case 5:
            case 6:
            case 10:
            case 13:
            case 22:
                continue;
            }
            cEm* em = pWork->em[i].getPtr();
            if (em && em->em_flag & 0x10000000) {
                continue;
            }
            if (SQ_DIST(&pWork->em[i].getPtr()->pos, &pPL->pos) < dis) {
                pWork->em[i].destroy();
                num++;
            }
        }
    }
    return num;
}

/* The player sits down at a gun. */
static void startBattery(int no)
{
    cObjBattery* battery = pWork->battery[no];

    battery->r_no[0] = 0;
    battery->r_no[1] = 0;
    battery->r_no[2] = 0;
    battery->be_flag |= BE_TRANS | BE_MOVE | BE_NO_CLIP;
    switch (no) {
    case 0:
    default:
        SmdGetObjPtr(0xA1)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0xA1)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0xA0)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0xA0)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0x9F)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x9F)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0xA5)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0xA5)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0xA7)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0xA7)->be_flag &= ~BE_TRANS;
        SceAtSetEnable(21, false);
        break;
    case 1:
        SmdGetObjPtr(0xA3)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0xA3)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0xA2)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0xA2)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0xA6)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0xA6)->be_flag &= ~BE_TRANS;
        SmdGetObjPtr(0xA8)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0xA8)->be_flag &= ~BE_TRANS;
        SceAtSetEnable(22, false);
        break;
    }
    SPF_ON(STOP_FLAG_03);
    DPF_ON(DISP_FLAG_01);
    SPF_ON(STOP_FLAG_17);
    pPL->dmg_info.set(0, 0x80);
    battery->yarareOnOff(true);
    battery->matUpdate();
    Vec pos = battery->pos;
    pos.y -= 1000.0f;
    pPL->setPos(pos);
    switch (no) {
    case 0:
        CamCtrl.startBattery(*battery->getBarrelMtx(), 0, false);
        break;
    case 1:
        CamCtrl.startBattery(*battery->getBarrelMtx(), 1, true);
        break;
    }
    KeyClear(0x5402FCF1000);
}

/* He gets up again. */
static void endBattery(int no)
{
    cObjBattery* battery = pWork->battery[no];

    battery->be_flag &= ~BE_MOVE;
    battery->be_flag &= ~BE_TRANS;
    switch (no) {
    case 0:
    default:
        SmdGetObjPtr(0xA1)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0xA0)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0x9F)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0xA5)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0xA7)->be_flag |= BE_TRANS;
        if (!RSF_CK(pG->room_no, RSF_BATTERY0_BROKEN)) {
            SceAtSetEnable(21, true);
        } else {
            SceAtSetEnable(21, false);
        }
        if (battery->r_no[2] == 2 || battery->r_no[2] == 3) {
            SndCall(6, 17, &battery->pos, 0, 0, NULL);
        }
        break;
    case 1:
        SmdGetObjPtr(0xA3)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0xA2)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0xA6)->be_flag |= BE_TRANS;
        SmdGetObjPtr(0xA8)->be_flag |= BE_TRANS;
        SceAtSetEnable(22, true);
        break;
    }
    SPF_OFF(STOP_FLAG_03);
    DPF_OFF(DISP_FLAG_01);
    SPF_OFF(STOP_FLAG_17);
    pPL->dmg_info.clear();
    battery->yarareOnOff(false);
    CamCtrl.endBattery();
}

/* The enemies at the guns of the first tower begin to shoot at what the player is near to. */
static void snipe0Task(int area)
{
    int no[3] = { 61, 62, 64 };
    int done[3] = { 0 };
    int time = 0;
    int num = 3;

    SceSleep(1);
    for (;;) {
        for (int i = 0; i < num; i++) {
            if (done[i] != 1 && time == snipe0_start[i]) {
                cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();

                if (em) {
                    em->SniperModeEnd();
                    if (RSF_CK(pG->room_no, RSF_BATTERY0_USED) ||
                        (snipe0_pos[area][i].x == 0.0f && snipe0_pos[area][i].y == 0.0f && snipe0_pos[area][i].z == 0.0f)) {
                        em->SetSnipePos(NULL, 0);
                    } else {
                        em->SetSnipePos(&snipe0_pos[area][i], 0);
                    }
                    em->setDelay(snipe0_delay[i][0], snipe0_delay[i][1]);
                }
                done[i] = 1;
            }
        }
        bool all = true;
        for (int i = 0; i < num; i++) {
            if (done[i] == 0) {
                all = false;
                break;
            }
        }
        if (all) {
            switch (area) {
            case 0:
                pWork->area = 0;
                break;
            case 1:
                pWork->area = 5;
                break;
            case 2:
                pWork->area = 6;
                break;
            }
            break;
        }
        time++;
        SceSleep(1);
    }
    SceExit();
}

static void snipe1Task()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int done[5] = { 0 };
    int time = 0;
    int num = 5;

    SceSleep(1);
    for (;;) {
        for (int i = 0; i < num; i++) {
            if (done[i] != 1 && time == snipe1_start[i]) {
                cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();

                if (em) {
                    em->SniperModeEnd();
                    if (snipe1_pos[i].x == 0.0f && snipe1_pos[i].y == 0.0f && snipe1_pos[i].z == 0.0f) {
                        em->SetSnipePos(NULL, 0);
                    } else {
                        em->SetSnipePos(&snipe1_pos[i], 0);
                    }
                    em->setDelay(snipe1_delay[i][0], snipe1_delay[i][1]);
                }
                done[i] = 1;
            }
        }
        bool all = true;
        for (int i = 0; i < num; i++) {
            if (done[i] == 0) {
                all = false;
                break;
            }
        }
        if (all) {
            pWork->area = 1;
            break;
        }
        time++;
        SceSleep(1);
    }
    SceExit();
}

static void snipe2Task()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int done[5] = { 0 };
    int time = 0;
    int num = 5;

    SceSleep(1);
    for (;;) {
        for (int i = 0; i < num; i++) {
            if (done[i] != 1 && time == snipe2_start[i]) {
                cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();

                if (em) {
                    em->SniperModeEnd();
                    if (snipe2_pos[i].x == 0.0f && snipe2_pos[i].y == 0.0f && snipe2_pos[i].z == 0.0f) {
                        em->SetSnipePos(NULL, 0);
                    } else {
                        em->SetSnipePos(&snipe2_pos[i], 0);
                    }
                    em->setDelay(snipe2_delay[i][0], snipe2_delay[i][1]);
                }
                done[i] = 1;
            }
        }
        bool all = true;
        for (int i = 0; i < num; i++) {
            if (done[i] == 0) {
                all = false;
                break;
            }
        }
        if (all) {
            pWork->area = 2;
            break;
        }
        time++;
        SceSleep(1);
    }
    SceExit();
}

static void snipe3Task()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int done[5] = { 0 };
    int time = 0;
    int num = 5;

    SceSleep(1);
    for (;;) {
        for (int i = 0; i < num; i++) {
            if (done[i] != 1 && time == snipe3_start[i]) {
                cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();

                if (em) {
                    em->SniperModeEnd();
                    if (snipe3_pos[i].x == 0.0f && snipe3_pos[i].y == 0.0f && snipe3_pos[i].z == 0.0f) {
                        em->SetSnipePos(NULL, 0);
                    } else {
                        em->SetSnipePos(&snipe3_pos[i], 0);
                    }
                    em->setDelay(snipe3_delay[i][0], snipe3_delay[i][1]);
                }
                done[i] = 1;
            }
        }
        bool all = true;
        for (int i = 0; i < num; i++) {
            if (done[i] == 0) {
                all = false;
                break;
            }
        }
        if (all) {
            pWork->area = 3;
            break;
        }
        time++;
        SceSleep(1);
    }
    SceExit();
}

static void snipe4Task()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int done[5] = { 0 };
    int time = 0;
    int num = 5;

    SceSleep(1);
    for (;;) {
        for (int i = 0; i < num; i++) {
            if (done[i] != 1 && time == snipe4_start[i]) {
                cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();

                if (em) {
                    em->SniperModeEnd();
                    if (snipe4_pos[i].x == 0.0f && snipe4_pos[i].y == 0.0f && snipe4_pos[i].z == 0.0f) {
                        em->SetSnipePos(NULL, 90);
                    } else {
                        em->SetSnipePos(&snipe4_pos[i], 0);
                    }
                    em->setDelay(snipe4_delay[i][0], snipe4_delay[i][1]);
                }
                done[i] = 1;
            }
        }
        bool all = true;
        for (int i = 0; i < num; i++) {
            if (done[i] == 0) {
                all = false;
                break;
            }
        }
        if (all) {
            pWork->area = 4;
            break;
        }
        time++;
        SceSleep(1);
    }
    SceExit();
}

static void area0Task()
{
    for (;;) {
        int old = pWork->area;

        if (pPL->pos.x > -500.0f) {
            if (pPL->pos.y > 200.0f) {
                pWork->area = 6;
            } else if (pPL->pos.y > -5600.0f) {
                pWork->area = 5;
            } else {
                pWork->area = 0;
            }
        } else {
            pWork->area = 0;
        }
        if (old != pWork->area) {
            switch (pWork->area) {
            case 0:
            default:
                SceExec(SCE_TASK_ANY, (void*)snipe0Task, (void*)0, 0, SCE_PRIORITY_2, NULL);
                break;
            case 5:
                SceExec(SCE_TASK_ANY, (void*)snipe0Task, (void*)1, 0, SCE_PRIORITY_2, NULL);
                break;
            case 6:
                SceExec(SCE_TASK_ANY, (void*)snipe0Task, (void*)2, 0, SCE_PRIORITY_2, NULL);
                break;
            }
        }
        SceSleep(45);
    }
}

static void area1Task()
{
    for (;;) {
        int old = pWork->area;

        if (pPL->pos.z < -17800.0f) {
            if (pPL->pos.y > 5300.0f) {
                pWork->area = 1;
            } else {
                pWork->area = 4;
            }
        } else {
            if (pPL->pos.y > 300.0f) {
                pWork->area = 2;
            } else {
                pWork->area = 3;
            }
        }
        if (old != pWork->area) {
            aimBattery1();
            switch (pWork->area) {
            case 1:
            default:
                SceExec(SCE_TASK_ANY, (void*)snipe1Task, NULL, 0, SCE_PRIORITY_2, NULL);
                break;
            case 2:
                SceExec(SCE_TASK_ANY, (void*)snipe2Task, NULL, 0, SCE_PRIORITY_2, NULL);
                break;
            case 3:
                SceExec(SCE_TASK_ANY, (void*)snipe3Task, NULL, 0, SCE_PRIORITY_2, NULL);
                break;
            case 4:
                SceExec(SCE_TASK_ANY, (void*)snipe4Task, NULL, 0, SCE_PRIORITY_2, NULL);
                break;
            }
        }
        SceSleep(45);
    }
}

/* The enemies shoot at the gun where the player sits, not all of them exactly. */
static void aimBattery0()
{
    int no[3] = { 61, 62, 64 };
    int num = 3;

    for (int i = 0; i < num; i++) {
        cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();

        if (em) {
            Vec pos = pWork->battery[0]->pos;
            float x = fRand1_1() * battery0_range;
            if (x > 0.0f) {
                x += 200.0f;
            } else {
                x -= 200.0f;
            }
            pos.x += x;
            em->SetSnipePos(&pos, 0);
            em->setDelay(battery0_delay[i][0], battery0_delay[i][1]);
        }
    }
}

static void aimBattery1()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int num = 5;

    for (int i = 0; i < num; i++) {
        cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();

        if (em) {
            if (em->wk.is_snipe_pos == 0) {
                Vec pos = pWork->battery[1]->pos;
                pos.x += fRand1_1() * battery1_range;
                em->SetSnipePos(&pos, 0);
            }
            em->setDelay(battery1_delay[i][0], battery1_delay[i][1]);
        }
    }
}

/* The game remembers in six flags how many enemies came. */
static void saveCallNum(int num)
{
    int flag[6] = { RSF_CALL_NUM,     RSF_CALL_NUM + 1, RSF_CALL_NUM + 2,
                    RSF_CALL_NUM + 3, RSF_CALL_NUM + 4, RSF_CALL_NUM + 5 };

    for (int i = 0; i < 6; i++) {
        if (num & 1) {
            RSF_ON(pG->room_no, flag[i]);
        } else {
            RSF_OFF(pG->room_no, flag[i]);
        }
        num >>= 1;
    }
}

static void loadCallNum(int* num)
{
    int flag[6] = { RSF_CALL_NUM,     RSF_CALL_NUM + 1, RSF_CALL_NUM + 2,
                    RSF_CALL_NUM + 3, RSF_CALL_NUM + 4, RSF_CALL_NUM + 5 };

    *num = 0;
    for (int i = 0; i < 6; i++) {
        if (RSF_CK(pG->room_no, flag[i])) {
            *num |= 1 << i;
        }
    }
}

/* New enemies while the player sits at the first gun. */
static void callBattery0Em()
{
    int no[EM_CALL_ALIVE] = { 51, 52, 53, 58 };
    int list_no[EM_CALL_ALIVE] = { 144, 145, 146, 151 };

    if (pWork->call_num0 < EM_CALL_MAX) {
        int alive = SceCountEmAlive(0x10, 0x20);

        if (alive < EM_CALL_ALIVE) {
            int num = 0;

            for (int i = 0; i < EM_CALL_ALIVE; i++) {
                if (!pWork->em[no[call0_no]].isAlive()) {
                    callEm(no[call0_no], list_no[call0_no], 0);
                    pWork->em[no[call0_no]].setGoto(&call0_pos[call0_no], 1);
                    cEm* em = pWork->em[no[call0_no]].getPtr();
                    if (em) {
                        em->character = 1;
                    }
                    num++;
                    pWork->call_num0++;
                    saveCallNum(pWork->call_num0);
                }
                if (pWork->call_num0 >= EM_CALL_MAX || num >= EM_CALL_ALIVE - alive) {
                    break;
                }
                call0_no = (call0_no + 1) % EM_CALL_ALIVE;
            }
        }
    }
}

static void battery0Task()
{
    pWork->pl_pos = pPL->pos;
    if (!RSF_CK(pG->room_no, RSF_BATTERY0_USED)) {
        setBattery0Em();
    }
    RSF_ON(pG->room_no, RSF_BATTERY0_USED);
    startBattery(0);
    aimBattery0();
    if (pWork->area0_task) {
        SceKill(pWork->area0_task);
        pWork->area0_task = NULL;
    }
    openEat();
    for (;;) {
        if (RMF_CK(RMF_TOWER0_CLEARED)) {
            SceExit();
        }
        SubScreenWait(5);
        r513_em_near_delete(3000.0f, (EM_WRAP_NO)EM_NUM);
        callBattery0Em();
        if (Key.trg & 0x40000000) {
            break;
        }
        SceSleep(1);
    }
    closeTower0Eat();
    pWork->area = -1;
    pWork->area0_task = SceExec(SCE_TASK_ANY, (void*)area0Task, NULL, 0, SCE_PRIORITY_2, NULL);
    pPL->setPos(pWork->pl_pos);
    endBattery(0);
    SceExit();
}

static void callBattery1Em()
{
    int no[EM_CALL_ALIVE] = { 54, 55, 56, 57 };
    int list_no[EM_CALL_ALIVE] = { 147, 148, 149, 150 };

    if (pWork->call_num1 < EM_CALL_MAX) {
        int alive = 0;

        for (int i = 0; i < EM_CALL_ALIVE; i++) {
            if (pWork->em[no[i]].isActive()) {
                alive++;
            }
        }
        if (alive < EM_CALL_ALIVE) {
            int num = 0;

            for (int i = 0; i < EM_CALL_ALIVE; i++) {
                if (!pWork->em[no[call1_no]].isAlive()) {
                    callEm(no[call1_no], list_no[call1_no], 0);
                    pWork->em[no[call1_no]].setGoto(&call1_pos[call1_no], 1);
                    cEm* em = pWork->em[no[call1_no]].getPtr();
                    if (em) {
                        em->character = 1;
                    }
                    num++;
                    pWork->call_num1++;
                }
                if (pWork->call_num1 >= EM_CALL_MAX || num >= EM_CALL_ALIVE - alive) {
                    break;
                }
                call1_no = (call1_no + 1) % EM_CALL_ALIVE;
            }
        }
    }
}

static void destroyBattery1Em()
{
    int no[EM_CALL_ALIVE] = { 54, 55, 56, 57 };
    int num = EM_CALL_ALIVE;

    for (int i = 0; i < num; i++) {
        if (pWork->em[no[i]].isAlive() == true) {
            pWork->em[no[i]].destroy();
        }
    }
}

static void battery1Task()
{
    pWork->pl_pos = pPL->pos;
    STA_ON(STATUS_FLAG_4E);
    if (!RSF_CK(pG->room_no, RSF_BATTERY1_USED)) {
        setBattery1Em();
    }
    RSF_ON(pG->room_no, RSF_BATTERY1_USED);
    RMF_ON(RMF_AT_BATTERY1);
    startBattery(1);
    if (pWork->area1_task) {
        SceKill(pWork->area1_task);
        pWork->area1_task = NULL;
    }
    aimBattery1();
    if (!RMF_CK(RMF_TOWER1_TASK_ON)) {
        RMF_ON(RMF_TOWER1_TASK_ON);
        pWork->tower1_task = SceExec(SCE_TASK_ANY, (void*)tower1Task, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    openEat();
    for (;;) {
        SubScreenWait(5);
        r513_em_near_delete(3000.0f, (EM_WRAP_NO)EM_NUM);
        callBattery1Em();
        if (Key.trg & 0x40000000 || RMF_CK(RMF_TOWER1_CLEARED)) {
            break;
        }
        SceSleep(1);
    }
    closeTower1Eat();
    destroyBattery1Em();
    if (RMF_CK(RMF_TOWER1_CLEARED)) {
        for (int i = 0; i < 45; i++) {
            SubScreenWait(5);
            SceSleep(1);
        }
        SubScreenWait(1);
    }
    STA_OFF(STATUS_FLAG_4E);
    pWork->area = -1;
    pWork->area1_task = SceExec(SCE_TASK_ANY, (void*)area1Task, NULL, 0, SCE_PRIORITY_2, NULL);
    pPL->setPos(pWork->pl_pos);
    endBattery(1);
    if (RMF_CK(RMF_TOWER1_CLEARED)) {
        SceAtSetEnable(22, false);
        SceAtSetEnable(24, false);
    }
    RMF_OFF(RMF_AT_BATTERY1);
    SceExit();
}

/* The last enemy of the first tower aims at the gun of the player and shoots. */
static void shootBattery0()
{
    cEm4e* em = (cEm4e*)pWork->em[pWork->last_no].getPtr();

    if (em == NULL) {
        return;
    }
    pWork->em[pWork->last_no].setNoSuspend(true);
    switch (pWork->last_no) {
    case 61:
        CamCtrl.CutCall(31);
        break;
    case 62:
        CamCtrl.CutCall(30);
        break;
    case 64:
        CamCtrl.CutCall(32);
        break;
    default:
        return;
    }
    Vec target = { -15680.0f, -5800.0f, -12830.0f };
    int time = 0;
    cParts* parts = em->getPartsPtr(4);
    for (int i = 0; i < 10; i++) {
        float turn = Muku(&em->pos, &target, LIMIT_ANGLE(parts->ang.y + em->ang.y), PI / 16.0f);
        parts->ang.y = LIMIT_ANGLE(turn + parts->ang.y);
        SceSleep(1);
        if (ABSF(turn) < PI / 180.0f) {
            break;
        }
    }
    while (!CamCtrl.IsMotionEnd()) {
        if (em->type == 0) {
            if (time % 3 == 0) {
                cEsp* esp;

                em->setMotionNo((u32)EmMotion(em, 15));
                EstSet(em, -1, NULL, NULL, 53, 0, 1, 0, NULL, NULL);
                SndCall(6, 9, &em->pos, 0, 0, NULL);
                if (EspEstSetSelect(53, 3, 0, &esp, 0)) {
                    Vec from = { 0.0f, 375.0f, 5000.0f };
                    Vec to;
                    Vec speed;

                    to.x = fRand1_1() * 1000.0f;
                    to.y = fRand1_1() * 1000.0f;
                    to.z = 50000.0f;
                    cParts* gun = em->getPartsPtr(5);
                    PSMTXMultVec(gun->mat, &from, &from);
                    PSMTXMultVec(gun->mat, &to, &to);
                    PSVECSubtract(&to, &from, &speed);
                    PSVECScale(&speed, &speed, 3000.0f / PSVECMag(&speed));
                    esp->pos = from;
                    esp->speed = speed;
                    esp->core.flag |= 1;
                }
            }
        } else {
            if (time % 20 == 0) {
                em->setMotionNo((u32)EmMotion(em, 20));
                EstSet(em, -1, NULL, NULL, 54, 0, 1, 0, NULL, NULL);
                SndCall(6, 4, &em->pos, 0, 0, NULL);
            }
        }
        time++;
        SceSleep(1);
    }
    em->em_flag &= ~0x10;
    em->setBreak();
    SceSleep(10);
}

static void breakBattery0End()
{
    CamCtrl.Comeback(0);
    if (!RSF_CK(pG->room_no, RSF_BATTERY0_BROKEN)) {
        cEm4e* em = (cEm4e*)pWork->em[pWork->last_no].getPtr();

        if (em) {
            em->em_flag &= ~0x10;
            em->setBreak();
            em->r_no[2] = 1;
            em->be_flag &= ~BE_TRANS;
            em->atari_info.off();
            em->r_no[2]++;
        }
    }
    RSF_ON(pG->room_no, RSF_BATTERY0_BROKEN);
    endBattery(0);
    if (pWork->area0_task) {
        SceKill(pWork->area0_task);
        pWork->area0_task = NULL;
    }
    setPosAng(pPL, -13550.0f, -5800.0f, -11070.0f, 1.44f);
    pPL->atari_info.onSca();
    pPL->setNoSuspend(false);
    STA_OFF(STATUS_FLAG_46);
    SmdGetObjPtr(0xA1)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x9F)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0xA5)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0xA7)->be_flag &= ~BE_TRANS;
    pWork->battery[0]->setBreak();
    EffectEspDelete(1, 6, NULL, NULL);
    EffectEspgenDelete(1, 6, NULL);
    EffectEfmDelete(1, 6, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 29, 1, 0, NULL, NULL);
    SeAtSetOnOff(3, 1);
    SceAtSetEnable(31, true);
    SceAtSetEnable(32, true);
    SceEventEnd(0);
    RMF_ON(RMF_BATTERY0_END);
    SceExit();
}

/* The gun is destroyed, the player jumps off. */
static void breakBattery0Task()
{
    SceEventStart(false);
    SceSetEventCancel(true, (void*)breakBattery0End, NULL, -1, true);
    STA_ON(STATUS_FLAG_46);
    shootBattery0();
    RSF_ON(pG->room_no, RSF_BATTERY0_BROKEN);
    endBattery(0);
    cPlayer* pl = pPL;
    setPosAng(pl, -15450.0f, -5350.0f, -12980.0f, 2.3f);
    pl->atari_info.offSca();
    pl->setNoSuspend(true);
    pl->motionSet(pl->mot_tbl[0], pl->mot_tbl[1], pl->mot_tbl[95], pl->mot_tbl[96], 0, 0, 0);
    CamCtrl.Comeback(0);
    CamCtrl.CutCall(33);
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
    pl->pos.y = -5000.0f;
    pl->cModel::motionSet(DataAdr(pG->room_data, 80), 0, 0, 0x201, DataAdr(pG->room_data, 81));
    SndCall(1, 72, &pl->pos, 0, 0, pl);
    SndCall(1, 17, &pl->getPartsPtr(4)->world, 0, 0, pl);
    SmdGetObjPtr(0xA1)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x9F)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0xA5)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0xA7)->be_flag &= ~BE_TRANS;
    EstSet(NULL, -1, NULL, NULL, 1, 14, 1, 6, NULL, NULL);
    SndCall(6, 19, NULL, 0, 0, NULL);
    SeAtSetOnOff(3, 1);
    float speed = -40.0f;
    for (int i = 0; i < 20; i++) {
        if (pl->motion.seq_frame > 11.7f && pl->motion.seq_frame < 12.3f) {
            EstSet(NULL, -1, &pl->pos, NULL, 3, 19, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        pl->pos.y += speed;
        if (i == 15) {
            SndCall(1, 73, &pl->pos, 0, 0, pl);
        }
        SceSleep(1);
    }
    pl->pos.y = -5800.0f;
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    breakBattery0End();
}

/* The walls that belong to a gun: gone when its enemy is dead. */
inline int getTower0Sat(int no)
{
    switch (no) {
    case 61:
    default:
        return 1;
    case 62:
        return 0;
    case 64:
        return 2;
    }
}

inline int getTower0Eat(int no)
{
    switch (no) {
    case 61:
    default:
        return 3;
    case 62:
        return 2;
    case 64:
        return 5;
    }
}

static void tower0Task()
{
    int no[3] = { 61, 62, 64 };
    int is_last = 0;
    int last = 0;
    int num = 3;

    for (;;) {
        bool all = true;
        int alive = 0;

        for (int i = 0; i < num; i++) {
            cEm* em = pWork->em[no[i]].getPtr();

            if (em && em->hp > 0) {
                all = false;
                alive++;
                last = i;
            } else {
                int sat = getTower0Sat(no[i]);
                int eat = getTower0Eat(no[i]);
                SatFlagOff(pWork->sat[sat], 4);
                SatFlagOff(pWork->eat[eat], 4);
            }
        }
        if (all) {
            break;
        }
        if (is_last == 0 && alive == 1) {
            pWork->last_no = no[last];
            cEm* em = pWork->em[pWork->last_no].getPtr();
            if (em) {
                em->em_flag |= 0x10;
                is_last = 1;
            }
        }
        SceSleep(1);
    }
    if (is_last) {
        RMF_ON(RMF_TOWER0_CLEARED);
        SceExec(SCE_TASK_ANY, (void*)breakBattery0Task, NULL, 0, SCE_PRIORITY_2, NULL);
        while (!RMF_CK(RMF_BATTERY0_END)) {
            SceSleep(1);
        }
    }
    SceExec(SCE_TASK_ANY, (void*)gonTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!is_last) {
        endBattery(0);
    }
    destroyBattery0Em();
    SceExit();
}

inline int getTower1Eat(int no)
{
    switch (no) {
    case 59:
    default:
        return 1;
    case 60:
        return 0;
    case 63:
        return 4;
    case 65:
        return 6;
    case 66:
        return 7;
    }
}

static void tower1Task()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int done[5] = { 0 };
    int num = 5;

    for (;;) {
        if (!RMF_CK(RMF_CLOCK_STARTED)) {
            for (int i = 0; i < num; i++) {
                cEm* em = pWork->em[no[i]].getPtr();

                if (em && em->hp <= 0) {
                    RMF_ON(RMF_CLOCK_STARTED);
                    KeyStop(0x20000000);
                    SceSleep(30);
                    SceExec(SCE_TASK_ANY, (void*)alarmStartTask, NULL, 0, SCE_PRIORITY_2, NULL);
                    break;
                }
            }
        }
        cEm* gate_em = pWork->em[66].getPtr();
        if (gate_em && gate_em->hp <= 0) {
            SceAtSetEnable(27, false);
            SceAtSetEnable(35, false);
            SceAtSetEnable(36, false);
            SceAtSetEnable(37, false);
            SCF_ON(SCENARIO_FLAG_C5);
            RSF_ON(pG->room_no, RSF_TOWER1_GATE_FREE);
        }
        bool all = true;
        for (int i = 0; i < num; i++) {
            cEm* em = pWork->em[no[i]].getPtr();

            if (em == NULL || em->hp <= 0) {
                if (done[i] == 0) {
                    int sat = no[i] != 66 ? 4 : 3;
                    int eat = getTower1Eat(no[i]);
                    if (sat != 4) {
                        pWork->sat[sat]->flag &= ~4;
                    }
                    pWork->eat[eat]->flag &= ~4;
                    /* FAKE: the game has a case for each of them; what stood there came to nothing. */
                    int obj_no = -1;
                    switch (no[i]) {
                    case 59:
                        obj_no = -1;
                        break;
                    case 60:
                        obj_no = -1;
                        break;
                    case 63:
                        obj_no = -1;
                        break;
                    case 65:
                        obj_no = -1;
                        break;
                    case 66:
                        SmdGetObjPtr(0xAE)->be_flag |= BE_TRANS;
                        break;
                    }
                    done[i] = 1;
                }
            }
            if (done[i] == 0) {
                all = false;
            }
        }
        if (all) {
            break;
        }
        SceSleep(1);
    }
    RMF_ON(RMF_TOWER1_CLEARED);
    for (;;) {
        SceSleep(1);
    }
}

static void getKey1Task()
{
    for (;;) {
        if (ItemMgr.num(ITEM_ACTIVATION_KEY_RED) == 0) {
            SceSleep(1);
        } else {
            break;
        }
    }
    SceAtSetEnable(28, true);
    SCF_ON(SCENARIO_FLAG_C4);
    SceExit();
}

static void startGonSe()
{
    pWork->gon_se = SndCall(6, 24, NULL, 0, 0, NULL);
}

static void gonEnd()
{
    if (pWork->gon_se) {
        SndStop(pWork->gon_se, 0);
    }
    startGon();
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    callEm(21, 114, 16);
    SceExit();
}

/* The gondolas and the two wheels turn. */
static void startGon()
{
    cObj* obj;

    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    SeAtSetOnOff(2, 1);
    for (int i = 0; i < GON_NUM; i++) {
        cObjGon* gon = pWork->gon[i];

        if (gon) {
            MotionPlay(gon);
            gon->motion.flag &= ~2;
        }
    }
    SmdGetObjPtr(0x40)->model_info->blend_flag = 1;
    obj = SmdGetObjPtr(0x41);
    obj->be_flag |= BE_MOVE;
    obj->type = 1;
    ((cObjScr*)obj)->rotate.flag = 1;
    ((cObjScr*)obj)->rotate.speed.x = 0.01f;
    obj = SmdGetObjPtr(0x42);
    obj->be_flag |= BE_MOVE;
    obj->type = 1;
    ((cObjScr*)obj)->rotate.flag = 1;
    ((cObjScr*)obj)->rotate.speed.x = 0.01f;
}

static void gonTask()
{
    if (RSF_CK(pG->room_no, RSF_GONDOLA_ON)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_GONDOLA_ON);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)gonEnd, NULL, -1, true);
    startGonSe();
    CamCtrl.CutCall(22);
    SceSleep(15);
    for (int i = 0; i < GON_NUM; i++) {
        cObjGon* gon = pWork->gon[i];

        if (gon) {
            MotionPlay(gon);
            gon->motion.flag |= 2;
        }
    }
    SceSleep(2);
    startGon();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gonEnd();
}

/* Seven enemies come running while the camera shows the first tower. */
static void showEmTask()
{
    Vec pos = { 14800.0f, -11000.0f, -3040.0f };

    callEm(5, 98, 16);
    pWork->em[5].setNoSuspend(true);
    pWork->em[5].setGoto(&pos, 12);
    SceSleep(1);
    callEm(6, 99, 0);
    pWork->em[6].setNoSuspend(true);
    pWork->em[6].setGoto(&pos, 12);
    SceSleep(1);
    callEm(7, 100, 16);
    pWork->em[7].setNoSuspend(true);
    pWork->em[7].setGoto(&pos, 12);
    SceSleep(1);
    callEm(8, 101, 16);
    pWork->em[8].setNoSuspend(true);
    pWork->em[8].setGoto(&pos, 12);
    SceSleep(1);
    callEm(9, 102, 16);
    pWork->em[9].setNoSuspend(true);
    pWork->em[9].setGoto(&pos, 12);
    SceSleep(1);
    callEm(10, 103, 16);
    pWork->em[10].setNoSuspend(true);
    pWork->em[10].setGoto(&pos, 12);
    SceSleep(1);
    callEm(21, 114, 16);
    pWork->em[21].setNoSuspend(true);
    pWork->em[21].setGoto(&pos, 12);
    SceSleep(1);
    SceExit();
}

static void setTower0Em()
{
    SceDestroyEm(0x10, 0x20);
    callEm(14, 107, 16);
    callEm(28, 121, 16);
    callEm(42, 135, 16);
    callEm(43, 136, 16);
    callEm(44, 137, 16);
}

static void tower0Begin()
{
    SceAtSetEnable(18, false);
    STA_ON(STATUS_FLAG_46);
    cModel* item = SceAtItemModelPtr(0x81);
    if (item) {
        item->setNoSuspend(true);
        pWork->eff_kind = EspPullCoreKind();
        EstSet(item, -1, NULL, NULL, 0, 45, 0xC01, pWork->eff_kind, NULL, NULL);
    }
    SceExec(SCE_TASK_ANY, (void*)tower0Task, NULL, 0, SCE_PRIORITY_2, NULL);
    pPL->beginEvent(0);
    pPL->setNoSuspend(true);
    pPL->be_flag |= BE_CLOTH_RESET;
    if (pG->pl_type == 2 && pG->pl_costume == 3) {
        pPL->adaDressMotReset();
    }
    SndRoomStrStart(1, 0, true);
}

static void tower0End()
{
    setTower0Em();
    STA_OFF(STATUS_FLAG_46);
    cModel* item = SceAtItemModelPtr(0x81);
    if (item) {
        item->setNoSuspend(false);
        EffectEspDelete(0, pWork->eff_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->eff_kind, NULL);
        EffectEfmDelete(0, pWork->eff_kind, NULL);
    }
    startTower0Em();
    pWork->area = -1;
    pWork->area0_task = SceExec(SCE_TASK_ANY, (void*)area0Task, NULL, 0, SCE_PRIORITY_2, NULL);
    pPL->endEvent(0);
    pPL->setNoSuspend(false);
    EvtMgr.EvtPosSet(6530.0f, -11000.0f, -2810.0f, PI / 2.0f);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The camera shows the first tower and its three guns. */
static void atTower0()
{
    int no[3] = { 61, 62, 64 };
    int cut[3] = { 9, 10, 12 };
    u32 mot[3] = { DataAdr(pG->room_data, 64), DataAdr(pG->room_data, 59), DataAdr(pG->room_data, 63) };
    int num = 3;
    int i;

    if (RSF_CK(pG->room_no, RSF_TOWER0_SEEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_TOWER0_SEEN);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)tower0End, NULL, -1, true);
    tower0Begin();
    CamCtrl.CutCall(26);
    SceSleep(75);
    SceExec(SCE_TASK_ANY, (void*)showEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    for (i = 0; i < num; i++) {
        cEm* em = pWork->em[no[i]].getPtr();

        if (em) {
            em->setNoSuspend(true);
        }
    }
    for (i = 0; i < num; i++) {
        cEm4e* em = (cEm4e*)pWork->em[no[i]].getPtr();

        if (em) {
            em->setMotionNo(mot[i]);
        }
        CamCtrl.CutCall(cut[i]);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    {
        cEm4e* em = (cEm4e*)pWork->em[61].getPtr();

        if (em) {
            em->SetSnipePos(NULL, 0);
            em->SniperModeStart(NULL);
        }
    }
    CamCtrl.CutCall(28);
    pWork->em[5].setNoSuspend(false);
    pWork->em[6].setNoSuspend(false);
    pWork->em[7].setNoSuspend(false);
    pWork->em[8].setNoSuspend(false);
    pWork->em[9].setNoSuspend(false);
    pWork->em[10].setNoSuspend(false);
    pWork->em[21].setNoSuspend(false);
    Vec pos = { 2840.0f, -11000.0f, -2720.0f };
    Vec ang = { 0.0f, -PI, 0.0f };
    pPL->setPos(pos);
    pPL->setAng(ang);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 79), NULL, 0, 0x101, 0);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    cEm4e* em = (cEm4e*)pWork->em[61].getPtr();
    if (em) {
        em->SniperModeEnd();
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    tower0End();
}

static void farDeleteTask()
{
    for (;;) {
        if (pPL->pos.z > -2500.0f && pPL->pos.y > 300.0f) {
            EmFarDelete(4, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
            SceExit();
            break;
        }
        SceSleep(1);
    }
}

static void tower1Begin()
{
    cObj* obj;

    SCF_ON(SCENARIO_FLAG_C3);
    SceAtSetEnable(19, false);
    SceAtSetEnable(27, true);
    SceAtSetEnable(35, true);
    SceAtSetEnable(36, true);
    SceAtSetEnable(37, true);
    pPL->setNoSuspend(true);
    EvtMgr.EvtPosSet(29000.0f, -2000.0f, -32510.0f, PI / 2.0f);
    STA_ON(STATUS_FLAG_46);
    cModel* item = SceAtItemModelPtr(0x82);
    if (item) {
        item->setNoSuspend(true);
        pWork->eff_kind = EspPullCoreKind();
        EstSet(item, -1, NULL, NULL, 0, 45, 0xC01, pWork->eff_kind, NULL, NULL);
    }
    {
        /* The table is never read: the first five are closed instead. */
        int eat[5] = { 1, 0, 4, 6, 7 };
        int num = 5;

        for (int i = 0; i < num; i++) {
            pWork->eat[i]->flag |= 4;
        }
    }
    obj = SmdGetObjPtr(0xAE);
    obj->be_flag &= ~BE_TRANS;
    obj = SmdGetObjPtr(0xAF);
    obj->be_flag &= ~BE_TRANS;
    {
        int no[5] = { 59, 60, 63, 65, 66 };
        int num = 5;

        for (int i = 0; i < num; i++) {
            pWork->em[no[i]].setTrans(true);
        }
    }
    {
        Vec pos = { 30170.0f, -2200.0f, -17800.0f };

        for (int i = 0; i < EM_NUM; i++) {
            if (pWork->em[i].isActive()) {
                cEm* em = pWork->em[i].getPtr();

                if (IsGanado(em->id) == true && em->pos.x >= pos.x && em->pos.y >= pos.y && em->pos.z <= pos.z) {
                    pWork->em[i].destroy();
                }
            }
        }
    }
}

static void tower1End()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int num = 5;

    STA_OFF(STATUS_FLAG_46);
    cModel* item = SceAtItemModelPtr(0x82);
    if (item) {
        item->setNoSuspend(false);
        EffectEspDelete(0, pWork->eff_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->eff_kind, NULL);
        EffectEfmDelete(0, pWork->eff_kind, NULL);
    }
    for (int i = 0; i < num; i++) {
        cEm* em = pWork->em[no[i]].getPtr();

        if (em) {
            em->em_flag |= 1;
            em->setNoSuspend(false);
        }
    }
    pWork->area = -1;
    pWork->area1_task = SceExec(SCE_TASK_ANY, (void*)area1Task, NULL, 0, SCE_PRIORITY_2, NULL);
    pPL->setNoSuspend(false);
    SceExec(SCE_TASK_ANY, (void*)getKey1Task, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(33, SCE_LEVEL_ANY, 0, (void*)atEnemy1, NULL, 1);
    SceAtDataSet_exec(34, SCE_LEVEL_ANY, 0, (void*)atEnemy2, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)farDeleteTask, NULL, 0, SCE_PRIORITY_2, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void atTower1()
{
    int no[5] = { 59, 60, 63, 65, 66 };
    int cut[5] = { 8, 7, 11, 13, 36 };
    u32 mot[5] = { DataAdr(pG->room_data, 65), DataAdr(pG->room_data, 62), DataAdr(pG->room_data, 60),
                   DataAdr(pG->room_data, 61), DataAdr(pG->room_data, 66) };
    int num = 5;

    if (RSF_CK(pG->room_no, RSF_TOWER1_SEEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_TOWER1_SEEN);
    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    SceEventStart(true);
    SceSetEventCancel(true, (void*)tower1End, NULL, -1, true);
    tower1Begin();
    for (int i = 0; i < num; i++) {
        cEm* em = pWork->em[no[i]].getPtr();

        if (em) {
            em->setNoSuspend(true);
        }
    }
    CamCtrl.CutCall(cut[num - 1]);
    SceSleep(30);
    cEm4e* em = (cEm4e*)pWork->em[no[num - 1]].getPtr();
    if (em) {
        em->setMotionNo(mot[num - 1]);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    for (int i = 0; i < num - 1; i++) {
        em = (cEm4e*)pWork->em[no[i]].getPtr();
        if (em) {
            em->setMotionNo(mot[i]);
        }
        CamCtrl.CutCall(cut[i]);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    tower1End();
}

static void showTower()
{
    int num = 36;

    for (int i = 0; i < num; i++) {
        cObj* obj = SmdGetObjPtr(tower_tbl[i]);

        obj->be_flag |= BE_TRANS;
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
        obj->ang.x = 0.0f;
        obj->ang.y = 0.0f;
        obj->ang.z = 0.0f;
        obj->matUpdate();
    }
}

static void hideTower()
{
    int num = 36;

    for (int i = 0; i < num; i++) {
        SmdGetObjPtr(tower_tbl[i])->be_flag &= ~BE_TRANS;
    }
    clearSat();
    clearEat();
}

static void fallTask()
{
    cObj* obj;
    int num = 36;
    int time = 0;

    for (int i = 0; i < num; i++) {
        obj = SmdGetObjPtr(tower_tbl[i]);

        obj->be_flag |= BE_MOVE;
        obj->pos.x += fall_start_x;
    }
    for (;;) {
        float z = fRand1_1() * fall_shake;

        for (int i = 0; i < num; i++) {
            obj = SmdGetObjPtr(tower_tbl[i]);

            obj->pos.z = z;
            float x_time = fall_ang_x;
            float z_time = fall_ang_z + time * fall_ang_z_add;

            obj->ang.x += PI / x_time;
            obj->ang.z += PI / z_time;
            if (obj->ang.z < 0.8f * PI) {
                obj->pos.x += fall_speed_x;
                obj->pos.y += fall_speed_y;
            }
        }
        time++;
        SceSleep(1);
    }
}

static void fallBegin()
{
    SCF_ON(SCENARIO_FLAG_C6);
    SceAtSetEnable(20, false);
    if (!RMF_CK(RMF_CLOCK_STOPPED)) {
        RMF_ON(RMF_CLOCK_STOPPED);
    }
    if (pWork->tower1_task) {
        SceKill(pWork->tower1_task);
    }
    if (pWork->eff_task) {
        SceKill(pWork->eff_task);
    }
    if (pWork->area1_task) {
        SceKill(pWork->area1_task);
        pWork->area1_task = NULL;
    }
    SceDestroyEm(0x10, 0x20);
    clearRoom();
    SceAtItemEmItemDelete();
    showTower();
    pPL->beginEvent(0);
    EvtMgr.EvtPosSet(41580.0f, -2000.0f, -33075.0f, -1.78f);
    EffectEspDelete(1, 5, NULL, NULL);
    EffectEspgenDelete(1, 5, NULL);
    EffectEfmDelete(1, 5, NULL);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 3, NULL, NULL);
    pWork->str_id = SndStrReq(1, 0x114, 0x80000003, 0, 0, 0.0f);
    SndRoomStrStop(1);
}

static void fallEnd()
{
    if (RMF_CK(RMF_TIME_UP)) {
        if (RMF_CK(RMF_CANCEL_FALL)) {
            cEsp* esp;

            FadeKillAll();
            EspEstSetSelect(1, 2, 14, &esp, 1);
        }
        DiedemoExec(0, 0);
        SceExit();
    }
    EffectEspDelete(1, 3, NULL, NULL);
    EffectEspgenDelete(1, 3, NULL);
    EffectEfmDelete(1, 3, NULL);
    SndStrReq(pWork->str_id, 8, 0, 0);
    if (pWork->fall_task) {
        SceKill(pWork->fall_task);
        pWork->fall_task = NULL;
    }
    hideTower();
    EstSet(NULL, -1, NULL, NULL, 1, 22, 0, 4, NULL, NULL);
    pPL->endEvent(0);
    FadeOut(1, 0);
    pG->em_list[32].flag &= ~2;
    pWork->em[EM_AFTER_FALL].setEm(32, -1, true, true, true);
    FadeKill(FADE_NO_1);
    RSF_ON(pG->room_no, RSF_FALL_END);
    CamCtrl.Comeback(0);
    Vec pos;
    pos.x = 42558.0f;
    pos.y = -2000.0f;
    pos.z = -33038.0f;
    setPosAng(pPL, pos, 1.43f);
    SceEventEnd(0);
    SceExit();
}

static void atFall()
{
    if (RSF_CK(pG->room_no, RSF_TOWER1_FALLEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_TOWER1_FALLEN);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)fallEnd, NULL, RMF_CANCEL_FALL, true);
    fallBegin();
    CamCtrl.CutCall(23);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->fall_task = SceExec(SCE_TASK_ANY, (void*)fallTask, NULL, 0, SCE_PRIORITY_2, NULL);
    CamCtrl.CutCall(24);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(21);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    fallEnd();
}

/* The first gun without its key item. */
static void atKey0()
{
    SceEventStart(true);
    CamCtrl.CutCall(16);
    SceSleep(1);
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (ItemMgr.num(ITEM_ACTIVATION_KEY_BLUE)) {
        FadeOut(1, 0);
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void key0Task()
{
    for (;;) {
        if (!ItemMgr.check(ITEM_ACTIVATION_KEY_BLUE)) {
            SceSleep(1);
        } else {
            break;
        }
    }
    RSF_ON(pG->room_no, RSF_KEY0_USED);
    SceEventStart(false);
    CamCtrl.CutCall(17);
    setKey0();
    SceSleep(15);
    SndCall(6, 14, NULL, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceAtSetEnable(21, true);
    SceAtSetEnable(23, false);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)battery0Task, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void atKey1()
{
    SceEventStart(true);
    CamCtrl.CutCall(18);
    SceSleep(1);
    SceMesSet(2, 0, 1, 100, mesBottom());
    if (ItemMgr.num(ITEM_ACTIVATION_KEY_RED)) {
        FadeOut(1, 0);
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void key1Task()
{
    for (;;) {
        if (!ItemMgr.check(ITEM_ACTIVATION_KEY_RED)) {
            SceSleep(1);
        } else {
            break;
        }
    }
    RSF_ON(pG->room_no, RSF_KEY1_USED);
    SceEventStart(false);
    CamCtrl.CutCall(19);
    Vec pos = { 13490.061f, 2095.15f, -158.77f };
    cObj* obj = SmdGetObjPtr(0xA8);
    obj->pos = pos;
    obj->be_flag |= BE_TRANS | BE_MOVE;
    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 77), NULL, 0, 1, 0);
    obj = SmdGetObjPtr(0xA6);
    obj->be_flag |= BE_TRANS | BE_MOVE;
    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 78), NULL, 0, 1, 0);
    SceSleep(15);
    SndCall(6, 14, NULL, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceAtSetEnable(22, true);
    SceAtSetEnable(24, false);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)battery1Task, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The alarm sounds four times. */
static void alarmTask()
{
    int time = 0;
    int num = 0;

    SndCall(6, 38, NULL, 0, 0, NULL);
    for (;;) {
        if (++time >= alarm_time) {
            SndCall(6, 38, NULL, 0, 0, NULL);
            time = 0;
            num++;
        }
        if (num >= 3) {
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void alarmStartTask()
{
    SceEventStart(true);
    SceSetEventCancel(true, (void*)alarmCancel, NULL, -1, true);
    EstSet(NULL, -1, NULL, NULL, 1, 30, 1, 5, NULL, NULL);
    pWork->str_id = SndStrReq(1, 0x115, 0x80000003, 0, 0, 0.0f);
    CamCtrl.CutCall(35);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    alarmEnd();
}

static void alarmCancel()
{
    alarmEnd();
}

static void alarmEnd()
{
    EstSet(NULL, -1, NULL, NULL, 1, 28, 0, 0, NULL, NULL);
    SceExec(SCE_TASK_ANY, (void*)alarmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)countTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->eff_task = SceExec(SCE_TASK_ANY, (void*)effTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (pWork->str_id) {
        SndStrReq(pWork->str_id, 8, 0, 0);
    }
    if (RMF_CK(RMF_AT_BATTERY1)) {
        CamCtrl.startBattery(*pWork->battery[1]->getBarrelMtx(), 1, true);
    } else {
        CamCtrl.Comeback(0);
    }
    SceEventEnd(0);
    SceExit();
}

/* The three minutes until the tower falls. */
static void countTask()
{
    int step = 0;
    bool run = true;

    do {
        switch (step) {
        case 0:
            if (RMF_CK(RMF_CLOCK_STARTED)) {
                Cckpt.getCountDown()->frameIn();
                Cckpt.startCountDown(3, 0, 0);
                Cckpt.getCountDown()->warnTime(0, 45, 0);
                step++;
            }
            break;
        case 1:
            if (RMF_CK(RMF_CLOCK_STOPPED)) {
                Cckpt.stopCountDown();
                Cckpt.getCountDown()->frameOut();
                run = false;
            } else if (Cckpt.getCountDown()->isEnd() == true) {
                SndEventStrStop(0);
                RMF_ON(RMF_TIME_UP);
                Cckpt.stopCountDown();
                Cckpt.getCountDown()->frameOut();
                run = false;
                SceExec(SCE_TASK_ANY, (void*)atFall, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            break;
        }
        SceSleep(1);
    } while (run);
    SceExit();
}

static void saveTask()
{
    for (;;) {
        if (Flg_ck(pG->loop_flag, 0)) {
            RSF_ON(pG->room_no, RSF_SAVED);
            GameSave.save(pSaveData, -1);
            SceExit();
            break;
        }
        SceSleep(1);
    }
}

static void clearAt()
{
    int at[42] = {
        129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 145, 146, 148, 149, 150, 151,
        152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172,
    };
    int num = 42;

    for (int i = 0; i < num; i++) {
        SceAtSetEnable(at[i], false);
    }
}

/* The tower takes everything on it with it: enemies, boxes and what was in them. */
static void clearRoom()
{
    {
        int no[8] = { 59, 60, 61, 62, 63, 64, 65, 66 };
        int num = 8;

        for (int i = 0; i < num; i++) {
            if (pWork->em[no[i]].isAlive()) {
                pWork->em[no[i]].destroy();
            }
        }
    }
    cEmBox* box;
    Vec* pos[3];

    getRoomEtcBox(4, &box, 1);
    box->be_flag &= ~BE_TRANS;
    box->be_flag &= ~BE_MOVE;
    pos[0] = &box->pos;
    getRoomEtcBox(5, &box, 1);
    box->be_flag &= ~BE_TRANS;
    box->be_flag &= ~BE_MOVE;
    pos[1] = &box->pos;
    getRoomEtcBox(6, &box, 1);
    box->be_flag &= ~BE_TRANS;
    box->be_flag &= ~BE_MOVE;
    pos[2] = &box->pos;
    cObj* obj = ObjMgr.active;
    while (obj) {
        cObj* found = NULL;

        for (int i = 0; i < 3; i++) {
            if (obj->pos.x == pos[i]->x && obj->pos.y == pos[i]->y && obj->pos.z == pos[i]->z) {
                found = obj;
            }
        }
        obj = (cObj*)obj->next;
        if (found) {
            ObjMgr.destroy(found);
        }
    }
    clearAt();
}

/* Dust where the player is, only in a part of the room. */
static void effTask()
{
    int in = 0;

    for (;;) {
        int old = in;

        in = EffAreaCheckNo(pPL->pos, 0) != 0;
        if (in != old) {
            if (in) {
                EstSet(NULL, -1, NULL, NULL, 1, 32, 0, 5, NULL, NULL);
            } else {
                EffectEspDelete(0, 5, NULL, NULL);
                EffectEspgenDelete(0, 5, NULL);
                EffectEfmDelete(0, 5, NULL);
            }
        }
        SceSleep(1);
    }
}
