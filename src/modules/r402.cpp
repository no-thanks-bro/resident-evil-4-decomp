/* Room 402: a place of The Mercenaries, with a gate and two doors */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "global.h"
#include "libc.h"
#include "main_mem.h"
#include "mercenaries.h"
#include "model.h"
#include "obj13.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R402_SAVE_FLAG {
    RSF_BOX0_OPEN = 2,
    RSF_BOX1_OPEN = 3,
    RSF_BOX2_OPEN = 4,
};

/* What holds until the player leaves. */
enum R402_ROOM_FLAG {
    RMF_AMBUSH_DONE = 0,
    RMF_GATE_OPEN = 1,
    RMF_AREA0_SET_1 = 5,             /* the enemies of an area of the room, group after group */
    RMF_AREA0_SET_2 = 6,
    RMF_AREA0_SET_0 = 8,
    RMF_AREA1_SET_0 = 9,
    RMF_AREA1_SET_1 = 10,
    RMF_AREA6_SET = 12,
    RMF_AREA2_SET = 13,
    RMF_AREA8_SET = 16,
    RMF_AMBUSH_SET = 19,
    RMF_LEVER_EM_SET = 21,
    RMF_DOOR_L_OPEN = 22,
    RMF_DOOR_R_OPEN = 23,
    RMF_AREA11_SET_0 = 24,
    RMF_AREA11_SET_1 = 25,
    RMF_AREA11_SET_2 = 26,
    RMF_AREA11_SET_3 = 27,
    RMF_AREA12_SET_0 = 28,
    RMF_AREA12_SET_1 = 29,
    RMF_AREA12_SET_2 = 30,
    RMF_AREA12_SET_3 = 31,
    RMF_AREA12_SET_4 = 32,
    RMF_AREA12_SET_5 = 33,
    RMF_AREA12_SET_6 = 34,
    RMF_AREA12_SET_7 = 35,
    RMF_AREA12_SET_8 = 36,
    RMF_AREA12_SET_9 = 37,
    RMF_AREA12_SET_10 = 38,
    RMF_AREA12_SET_11 = 39,
    RMF_AREA12_SET_12 = 40,
    RMF_FIRST_DEAD = 46,             /* the first two are dead */
    RMF_AREA16_SET = 47,
};

#define EM_NUM 0x72

struct R402_WORK {
    cEmWrap em[EM_NUM];              /* 0x000 */
    cSat* sat[2];                    /* 0x558: of the two halves of the gate */
    cSat* eat[2];                    /* 0x560 */
    int area_num[14];                /* 0x568: enemies that have come at a place again and again */
    int door_wait;                   /* 0x5A0 */
    int delete_time;                 /* 0x5A4: frames since the last deleteEnemies */
};

/* An enemy and how far away he is */
struct EM_DIS {
    int no;
    float dis;
};

static R402_WORK* pWork;

static int far_num = 9;
Vec Pos228 = { 14140.0f, 14313.0f, -55300.0f };
Vec Pos229 = { 14080.0f, 14313.0f, -51760.0f };
Vec Pos230 = { 14400.0f, 14313.0f, -53225.0f };
int smdIdxTblDoor03L[2] = { 0x42, 0x43 };
int smdIdxTblDoor03R[2] = { 0x44, 0x45 };
float tarPosDoor03[2] = { -66909.0f, -60250.0f };
float orgPosDoor03[2] = { -64639.0f, -62520.0f };
int numSmdIdxTblDoor03 = 2;

static void setLadder(u32 no);
static void setOpenedBox(int no);
static void openBox(int no);
static void setAmbush();
static void ambushEnd();
static void useLever();
static void initGate();
static void moveGate(int open);
static void gateTask(int open);
static void openDoorLEnd();
static void openDoorREnd();
static void deleteEnemies();
static int setEnemyMax(int no, int list_no, int* num, int max, int go);
static void setEnemy(int no, int list_no, int go);
static void enemyTask();
static int countEnemies();

void R402Init()
{
    pWork = (R402_WORK*)mem_calloc(sizeof(R402_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_53);
    SceSetItemEvent(0x14, 0x80, RSF_BOX0_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)0x80, false);
    SceSetItemEvent(0x15, 0x81, RSF_BOX1_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)0x81, false);
    SceSetItemEvent(0x16, 0x82, RSF_BOX2_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)0x82, false);

    cEmDoor* door;
    cEmDoor* door2;
    if (getRoomEtcDoor(0x18, &door, 1) && getRoomEtcDoor(0x19, &door2, 1)) {
        door->setDoor(door2);
    }
    setEnemy(0x27, 0xA0, 0);
    setEnemy(0x28, 0xA1, 0);
    setEnemy(0x29, 0xA2, 0);
    setEnemy(0x2A, 0xA3, 0);
    setEnemy(0x2B, 0xA4, 0);
    setEnemy(0x2C, 0xA5, 0);
    setEnemy(0x2D, 0xA6, 0);
    setEnemy(0x2E, 0xA7, 0);
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    initGate();
    SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)useLever, NULL, 1);
    SceAtDataSet_exec(0xF, SCE_LEVEL_ANY, 0, (void*)setAmbush, NULL, 1);
    SceAtSetEnable(0x11, false);

    cObjLadder* ladder;
    if (getRoomEtcLadder(0x15, &ladder, 1)) {
        ladder->setOff();
    }
    if (getRoomEtcLadder(0x1E, &ladder, 1)) {
        ladder->setOff();
    }
    setLadder(0x15);
    setLadder(0x1E);

    MercSysInitWork init;
    memset(&init, 0, sizeof(init));
    init.pos.x = 21035.0f;
    init.pos.y = 3065.0f;
    init.pos.z = -26370.0f;
    init.ang.x = 0.0f;
    init.ang.y = -1.53f;
    init.ang.z = 0.0f;
    init.field_0x20 = 0;
    init.camera_motion = (void*)DataAdr(pG->room_data, 40);
    init.field_0x28 = 30000;
    init.start_mes = 2;
    init.extra_mes = 13;
    init.all_extra_mes = 14;
    init.field_0x60 = 15;
    init.player_mes[0] = 3;
    init.player_mes[1] = 4;
    init.player_mes[2] = 5;
    init.player_mes[3] = 6;
    init.player_mes[4] = 7;
    init.get_mes[0] = 8;
    init.get_mes[1] = 9;
    init.get_mes[2] = 10;
    init.get_mes[3] = 11;
    init.complete_mes = 12;
    MercSysInitRoom(&init);
}

void R402Main()
{
    pWork->delete_time++;
    if (pWork->delete_time > 300) {
        pWork->delete_time = 1;
        deleteEnemies();
    }
    EmFarDelete(far_num, (EM_WRAP_NO)EM_NUM, 0, pWork->em);
}

/* Ada has motions of her own on a ladder. */
static void setLadder(u32 no)
{
    cObjLadder* ladder;
    u32 das;

    if (getRoomEtcLadder(no, &ladder, 1) && pG->pl_type == 2 && EtcGetDasAddr(6, &das)) {
        u32 motion[20];

        motion[0] = DataAdr(pG->room_data, 31);
        motion[1] = DataAdr(pG->room_data, 32);
        motion[2] = DataAdr(pG->room_data, 33);
        motion[3] = DataAdr(pG->room_data, 38);
        motion[4] = DataAdr(pG->room_data, 35);
        motion[5] = DataAdr(pG->room_data, 36);
        motion[6] = GetEtcAddr(das, "et06000.fcv");
        motion[7] = GetEtcAddr(das, "et06001.fcv");
        motion[8] = GetEtcAddr(das, "et06002.fcv");
        motion[9] = DataAdr(pG->room_data, 39);
        motion[10] = GetEtcAddr(das, "et06003.fcv");
        motion[11] = GetEtcAddr(das, "et060000.seq");
        motion[12] = GetEtcAddr(das, "et060010.seq");
        motion[13] = GetEtcAddr(das, "et060020.seq");
        motion[14] = GetEtcAddr(das, "et060030.seq");
        motion[15] = GetEtcAddr(das, "et060031.seq");
        motion[16] = GetEtcAddr(das, "pl01106.fcv");
        motion[17] = GetEtcAddr(das, "pl01107.fcv");
        motion[18] = GetEtcAddr(das, "pl01108.fcv");
        motion[19] = GetEtcAddr(das, "pl01118.fcv");
        ladder->setMotion(motion);
    }
}

static void setOpenedBox(int no)
{
    if (no == 0x80) {
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, true, 0x5B, 0x3D, -1, -1);
    }
    if (no == 0x81) {
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, true, 0x5B, 0x3E, -1, -1);
    }
    if (no == 0x82) {
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, true, 0x5B, 0x3C, -1, -1);
    }
    SceExit();
}

static void openBox(int no)
{
    if (no == 0x80) {
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, false, 0x5B, 0x3D, -1, -1);
    }
    if (no == 0x81) {
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, false, 0x5B, 0x3E, -1, -1);
    }
    if (no == 0x82) {
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, false, 0x5B, 0x3C, -1, -1);
    }
}

/* The one who is farther away comes first. */
static int compareDis(const void* a, const void* b)
{
    float d = ((EM_DIS*)b)->dis - ((EM_DIS*)a)->dis;

    if (d < 0.0f) {
        return -1;
    }
    if (d == 0.0f) {
        return 0;
    }
    return 1;
}

/* Those who are far away make room for five others, who come through the gate. */
static void setAmbush()
{
    if (RMF_CK(RMF_AMBUSH_DONE)) {
        SceExit();
    }
    RMF_ON(RMF_AMBUSH_DONE);
    SceAtSetEnable(0xF, false);

    int em_no[] = { 0x27, 0x28, 0x4D, 0x4E, 0x31, 0x32 };
    int num = sizeof(em_no) / sizeof(em_no[0]);
    EM_DIS* tbl = (EM_DIS*)mem_alloc(num * sizeof(EM_DIS), NULL, 0, true, 13, 16);

    for (int i = 0; i < num; i++) {
        if (pWork->em[em_no[i]].isAlive()) {
            tbl[i].dis = PSVECDistance(&pPL->pos, &pWork->em[em_no[i]].getPtr()->pos);
        } else {
            tbl[i].dis = 0.0f;
        }
        tbl[i].no = i;
    }
    qsort(tbl, num, sizeof(EM_DIS), compareDis);
    int j;
    for (j = 0; j < 4; j++) {
        if (tbl[j].dis != 0.0f) {
            pWork->em[em_no[tbl[j].no]].destroy();
        }
    }
    RMF_ON(RMF_AMBUSH_SET);
    setEnemy(0x5D, 0xE4, 1);
    setEnemy(0x5E, 0xE5, 1);
    setEnemy(0x5F, 0xE6, 1);
    setEnemy(0x39, 0xB4, 1);
    setEnemy(0x3A, 0xB5, 1);
    pWork->em[0x5D].setNoSuspend(true);
    pWork->em[0x5E].setNoSuspend(true);
    pWork->em[0x5F].setNoSuspend(true);

    cObjLadder* ladder;
    if (getRoomEtcLadder(0x15, &ladder, 1)) {
        ladder->setOn();
        ladder->setDowned();
    }
    if (getRoomEtcLadder(0x1E, &ladder, 1)) {
        ladder->setOn();
        ladder->setDowned();
    }
    SceEventStart(true);
    SceSetEventCancel(true, (void*)ambushEnd, NULL, -1, true);
    SceExec(SCE_TASK_ANY, (void*)gateTask, (void*)1, 2, SCE_PRIORITY_2, NULL);
    CamCtrl.CutCall(11);
    for (j = 0; j < 20; j++) {
        SceSleep(1);
    }
    pWork->em[0x5D].setGoto(&Pos228, 2);
    pWork->em[0x5E].setGoto(&Pos229, 1);
    pWork->em[0x5F].setGoto(&Pos230, 1);
    for (j = 0; j < 60; j++) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd();
}

static void ambushEnd()
{
    SceExec(SCE_TASK_ANY, (void*)gateTask, NULL, 2, SCE_PRIORITY_2, NULL);
    pWork->em[0x5D].setPos(Pos228);
    pWork->em[0x5E].setPos(Pos229);
    pWork->em[0x5F].setPos(Pos230);
    pWork->em[0x5D].setNoSuspend(false);
    pWork->em[0x5E].setNoSuspend(false);
    pWork->em[0x5F].setNoSuspend(false);
    pWork->em[0x39].setNoSuspend(false);
    pWork->em[0x3A].setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The player opens the gate himself. */
static void useLever()
{
    if (RMF_CK(RMF_GATE_OPEN)) {
        SceExit();
    }
    RMF_ON(RMF_GATE_OPEN);
    SceAtSetEnable(0x10, false);
    if (!RMF_CK(RMF_LEVER_EM_SET) && countEnemies() < 5) {
        RMF_ON(RMF_LEVER_EM_SET);
        setEnemy(0x65, 0xF0, 1);
        setEnemy(0x66, 0xF1, 1);
        setEnemy(0x67, 0xF2, 1);
        setEnemy(0x68, 0xF3, 1);
        setEnemy(0x69, 0xF4, 1);
        setEnemy(0x6A, 0xF5, 1);
        setEnemy(0x6B, 0xF6, 1);
    }
    moveGate(1);
    SceExit();
}

/* Each half of the gate stops the player, and the shots. */
static void initGate()
{
    Vec pos[4] = {
        { 0.0f, -2495.0f, -200.0f }, { 1630.0f, -2495.0f, -200.0f }, { 1630.0f, -2495.0f, 200.0f }, { 0.0f, -2495.0f, 200.0f }
    };
    float height = 5000.0f;
    int smd[] = { 0x40, 0x41 };
    int num = sizeof(smd) / sizeof(smd[0]);

    for (int i = 0; i < num; i++) {
        cObj* obj = SmdGetObjPtr(smd[i]);
        if (obj) {
            Vec ang = obj->ang;
            if (i == 0) {
                ang.y += PI;
            }
            pWork->sat[i] = SatMgr.create(&obj->pos, &ang, pos, height, 0x40, 0x100);
            pWork->eat[i] = EatMgr.create(&obj->pos, &ang, pos, height, 0x40, 0x100);
        }
    }
}

static void moveGate(int open)
{
    int smd[] = { 0x40, 0x41 };
    int num = sizeof(smd) / sizeof(smd[0]);
    float open_pos[] = { 17209.0f, 10668.0f };
    float close_pos[] = { 15559.0f, 12318.0f };
    int time = 40;
    Vec se_pos = { 14000.0f, 16000.0f, -56000.0f };

    SndCall(6, 0, &se_pos, 0, 0, NULL);
    for (int i = 0; i <= time; i++) {
        for (int j = 0; j < num; j++) {
            cObj* obj = SmdGetObjPtr(smd[j]);
            if (obj) {
                float x;
                if (open == 1) {
                    x = (open_pos[j] - close_pos[j]) * i / time + close_pos[j];
                } else {
                    x = (close_pos[j] - open_pos[j]) * i / time + open_pos[j];
                }
                obj->setPos(x, obj->pos.y, obj->pos.z);
                Vec ang = obj->ang;
                if (j == 0) {
                    ang.y += PI;
                }
                if (pWork->sat[j]) {
                    pWork->sat[j]->setCoord(obj->pos, ang);
                }
                if (pWork->eat[j]) {
                    pWork->eat[j]->setCoord(obj->pos, ang);
                }
            }
        }
        SceSleep(1);
    }
}

static void gateTask(int open)
{
    moveGate(open);
    SceExit();
}

/* The left door slides open and an enemy comes out of it. */
static void openDoorL()
{
    RMF_ON(RMF_DOOR_L_OPEN);
    setEnemy(0x2F, 0xA9, 1);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)openDoorLEnd, NULL, -1, true);
    SceAtSetEnable(0x12, false);
    int time = 30;
    CamCtrl.CutCall(12);
    cObj* obj = SmdGetObjPtr(smdIdxTblDoor03L[0]);
    if (obj) {
        SndCall(6, 1, &obj->pos, 0, 0, NULL);
    }
    pWork->em[0x2F].setNoSuspend(true);
    for (int i = 0; i <= time; i++) {
        for (int j = 0; j < numSmdIdxTblDoor03; j++) {
            obj = SmdGetObjPtr(smdIdxTblDoor03L[j]);
            if (obj) {
                float z = (tarPosDoor03[j] - orgPosDoor03[j]) * i / time + orgPosDoor03[j];
                obj->setPos(obj->pos.x, obj->pos.y, z);
            }
        }
        SceSleep(1);
    }
    for (int i = 0; i < 5; i++) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openDoorLEnd();
}

static void openDoorLEnd()
{
    SceAtSetEnable(0x12, false);
    for (int i = 0; i < numSmdIdxTblDoor03; i++) {
        cObj* obj = SmdGetObjPtr(smdIdxTblDoor03L[i]);
        if (obj) {
            /* pos.z as x: a mistake of the game */
            obj->setPos(obj->pos.z, obj->pos.y, tarPosDoor03[i]);
        }
    }
    pWork->em[0x2F].setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The right door slides open and an enemy comes out of it. */
static void openDoorR()
{
    RMF_ON(RMF_DOOR_R_OPEN);
    setEnemy(0x30, 0xAA, 1);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)openDoorREnd, NULL, -1, true);
    SceAtSetEnable(0x13, false);
    int time = 30;
    CamCtrl.CutCall(13);
    cObj* obj = SmdGetObjPtr(smdIdxTblDoor03R[0]);
    if (obj) {
        SndCall(6, 1, &obj->pos, 0, 0, NULL);
    }
    pWork->em[0x30].setNoSuspend(true);
    for (int i = 0; i <= time; i++) {
        for (int j = 0; j < numSmdIdxTblDoor03; j++) {
            obj = SmdGetObjPtr(smdIdxTblDoor03R[j]);
            if (obj) {
                float z = (tarPosDoor03[j] - orgPosDoor03[j]) * i / time + orgPosDoor03[j];
                obj->setPos(obj->pos.x, obj->pos.y, z);
            }
        }
        SceSleep(1);
    }
    for (int i = 0; i < 5; i++) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openDoorREnd();
}

static void openDoorREnd()
{
    SceAtSetEnable(0x13, false);
    for (int i = 0; i < numSmdIdxTblDoor03; i++) {
        cObj* obj = SmdGetObjPtr(smdIdxTblDoor03R[i]);
        if (obj) {
            /* pos.z as x: a mistake of the game */
            obj->setPos(obj->pos.z, obj->pos.y, tarPosDoor03[i]);
        }
    }
    pWork->em[0x30].setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Those who are far away and out of sight make room for others. */
static void deleteEnemies()
{
    for (int i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == 1 && !pWork->em[i].isActive() && pWork->em[i].ckResetEnable()) {
            pWork->em[i].destroy();
        }
    }
}

/* The same as setEnemy, but only max times at this place, and not while he is still there; 1 = he came. */
static int setEnemyMax(int no, int list_no, int* num, int max, int go)
{
    if (*num < max && !pWork->em[no].isAlive()) {
        setEnemy(no, list_no, go);
        (*num)++;
        return 1;
    }
    return 0;
}

/* An enemy comes; go: 1 = he runs to the player, 0 = he stays and looks for him. */
static void setEnemy(int no, int list_no, int go)
{
    cEm* em = EmSetEvent(&pG->em_list[list_no]);

    if (em != errEm) {
        em->list_no = list_no;
        pWork->em[no].setPtr(em, true);
        pWork->em[no].setFlag(1);
        if (go == 1) {
            pWork->em[no].setGoto(&pPL->pos, 0xF);
        } else {
            pWork->em[no].setFindPL();
        }
        switch (no) {
        case 0x27:
        case 0x28:
        case 0x31:
        case 0x32:
        case 0x4D:
        case 0x4E:
            break;
        default:
            if (Rnd() / 10 & 1) {
                pWork->em[no].setCharacter(6);
            } else {
                pWork->em[no].setCharacter(0);
            }
            break;
        }
    }
}

/* Brings the enemies of the places where the player is. */
static void enemyTask()
{
    pWork->area_num[0] = 0;
    pWork->area_num[1] = 0;
    pWork->area_num[2] = 0;
    pWork->area_num[3] = 0;
    pWork->area_num[4] = 0;
    pWork->area_num[5] = 0;
    pWork->area_num[6] = 0;
    pWork->door_wait = 0;
    pWork->area_num[7] = 0;
    pWork->area_num[8] = 0;
    pWork->area_num[9] = 0;
    pWork->area_num[10] = 0;
    pWork->area_num[11] = 0;
    pWork->area_num[12] = 0;
    pWork->area_num[13] = 0;
    SceSleep(1);
    for (;;) {
        int num = countEnemies();

        if (num < 8) {
            if (!RMF_CK(RMF_FIRST_DEAD)) {
                if (!pWork->em[0x27].isActive() && !pWork->em[0x28].isActive()) {
                    RMF_ON(RMF_FIRST_DEAD);
                }
            } else {
                Vec pos = { 11320.0f, 12295.0f, -46200.0f };
                Vec pos2 = { 9240.0f, 12295.0f, -46200.0f };
                if (setEnemyMax(0x31, 0xAB, &pWork->area_num[10], 5, 1)) {
                    pWork->em[0x31].setGoto(&pos, 0xF);
                }
                if (setEnemyMax(0x32, 0xAC, &pWork->area_num[10], 5, 1)) {
                    pWork->em[0x32].setGoto(&pos2, 0xF);
                }
            }
        }
        if (Flg_ck(pG->loop_flag, 16) && num < 9) {
            if (!RMF_CK(RMF_AREA16_SET) && MercSysWk.kill_cnt >= 25) {
                RMF_ON(RMF_AREA16_SET);
                setEnemy(0x38, 0xB3, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 5)) {
            if (num < 9) {
                if (!RMF_CK(RMF_DOOR_L_OPEN)) {
                    if (MercSysWk.kill_cnt >= 20 && (pWork->em[0x38].isActive() != 1 || !RMF_CK(RMF_AREA16_SET))) {
                        RMF_ON(RMF_DOOR_L_OPEN);
                        SceExec(SCE_TASK_ANY, (void*)openDoorL, NULL, 0, SCE_PRIORITY_2, NULL);
                    }
                } else if (!RMF_CK(RMF_DOOR_R_OPEN)) {
                    if (pWork->door_wait >= 150) {
                        if (MercSysWk.kill_cnt >= 90) {
                            RMF_ON(RMF_DOOR_R_OPEN);
                            SceExec(SCE_TASK_ANY, (void*)openDoorR, NULL, 0, SCE_PRIORITY_2, NULL);
                        }
                    } else {
                        pWork->door_wait++;
                    }
                }
            }
            if (num < 6) {
                setEnemyMax(0x0, 0x78, &pWork->area_num[9], 30, 1);
                setEnemyMax(0x1, 0x79, &pWork->area_num[9], 30, 1);
                setEnemyMax(0x2, 0x7A, &pWork->area_num[9], 30, 1);
                setEnemyMax(0x3, 0x7B, &pWork->area_num[9], 30, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 18) && num < 7) {
            setEnemyMax(0x5A, 0xE3, &pWork->area_num[13], 15, 1);
            setEnemyMax(0x5B, 0xE7, &pWork->area_num[13], 15, 1);
            setEnemyMax(0x5C, 0xEB, &pWork->area_num[13], 15, 1);
        }
        if (Flg_ck(pG->loop_flag, 11) && num < 6) {
            if (!RMF_CK(RMF_AREA11_SET_0)) {
                RMF_ON(RMF_AREA11_SET_0);
                setEnemy(0x6C, 0xFA, 1);
                setEnemy(0x6D, 0xF8, 1);
            } else if (!RMF_CK(RMF_AREA11_SET_1)) {
                RMF_ON(RMF_AREA11_SET_1);
                setEnemy(0x6E, 0xFB, 1);
                setEnemy(0x6F, 0xFC, 1);
            } else if (!RMF_CK(RMF_AREA11_SET_2)) {
                RMF_ON(RMF_AREA11_SET_2);
                setEnemy(0x70, 0xFD, 1);
            } else if (!RMF_CK(RMF_AREA11_SET_3)) {
                RMF_ON(RMF_AREA11_SET_3);
                setEnemy(0x71, 0xF9, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 12) && num < 6) {
            if (!RMF_CK(RMF_AREA12_SET_0)) {
                RMF_ON(RMF_AREA12_SET_0);
                setEnemy(0x1A, 0x93, 0);
            } else if (!RMF_CK(RMF_AREA12_SET_1)) {
                RMF_ON(RMF_AREA12_SET_1);
                setEnemy(0x1B, 0x94, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_2)) {
                RMF_ON(RMF_AREA12_SET_2);
                setEnemy(0x1C, 0x97, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_3)) {
                RMF_ON(RMF_AREA12_SET_3);
                setEnemy(0x1D, 0x9B, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_4)) {
                RMF_ON(RMF_AREA12_SET_4);
                setEnemy(0x1E, 0x9C, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_5)) {
                RMF_ON(RMF_AREA12_SET_5);
                setEnemy(0x1F, 0x95, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_6)) {
                RMF_ON(RMF_AREA12_SET_6);
                setEnemy(0x20, 0x96, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_7)) {
                RMF_ON(RMF_AREA12_SET_7);
                setEnemy(0x21, 0x98, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_8)) {
                RMF_ON(RMF_AREA12_SET_8);
                setEnemy(0x22, 0x99, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_9)) {
                RMF_ON(RMF_AREA12_SET_9);
                setEnemy(0x23, 0x9D, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_10)) {
                RMF_ON(RMF_AREA12_SET_10);
                setEnemy(0x24, 0x9E, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_11)) {
                RMF_ON(RMF_AREA12_SET_11);
                setEnemy(0x25, 0x9A, 1);
            } else if (!RMF_CK(RMF_AREA12_SET_12)) {
                RMF_ON(RMF_AREA12_SET_12);
                setEnemy(0x26, 0x9F, 1);
            } else {
                setEnemyMax(0xF, 0x85, &pWork->area_num[5], 10, 1);
                setEnemyMax(0x10, 0x86, &pWork->area_num[5], 10, 1);
                setEnemyMax(0x11, 0x87, &pWork->area_num[5], 10, 1);
                setEnemyMax(0x12, 0x88, &pWork->area_num[5], 10, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 13) && num < 7) {
            setEnemyMax(0xC, 0x81, &pWork->area_num[6], 20, 1);
            setEnemyMax(0xD, 0x82, &pWork->area_num[6], 20, 1);
            setEnemyMax(0xE, 0x83, &pWork->area_num[6], 20, 1);
        }
        if (Flg_ck(pG->loop_flag, 0) && num < 8) {
            if (!RMF_CK(RMF_AREA0_SET_0)) {
                RMF_ON(RMF_AREA0_SET_0);
                setEnemy(0x4D, 0xD5, 0);
                setEnemy(0x4E, 0xD6, 0);
            }
        }
        if (Flg_ck(pG->loop_flag, 0) && num < 7) {
            if (!RMF_CK(RMF_AREA0_SET_1)) {
                RMF_ON(RMF_AREA0_SET_1);
                setEnemy(0x4B, 0xD2, 1);
                setEnemy(0x48, 0xCE, 1);
                setEnemy(0x49, 0xCF, 1);
            } else if (!RMF_CK(RMF_AREA0_SET_2)) {
                RMF_ON(RMF_AREA0_SET_2);
                setEnemy(0x4C, 0xD3, 1);
                setEnemy(0x4A, 0xDA, 1);
            } else {
                setEnemyMax(0x15, 0x8C, &pWork->area_num[1], 30, 1);
                setEnemyMax(0x16, 0x8D, &pWork->area_num[1], 30, 1);
                setEnemyMax(0x17, 0x8E, &pWork->area_num[1], 30, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 1) && num < 8) {
            if (!RMF_CK(RMF_AREA1_SET_0)) {
                RMF_ON(RMF_AREA1_SET_0);
                setEnemy(0x45, 0xCA, 1);
            } else if (!RMF_CK(RMF_AREA1_SET_1)) {
                RMF_ON(RMF_AREA1_SET_1);
                setEnemy(0x46, 0xCB, 1);
                setEnemy(0x47, 0xCC, 1);
            } else {
                setEnemyMax(0x63, 0xED, &pWork->area_num[2], 18, 1);
                setEnemyMax(0x64, 0xEE, &pWork->area_num[2], 18, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 6) && num < 8) {
            if (!RMF_CK(RMF_AREA6_SET)) {
                RMF_ON(RMF_AREA6_SET);
                setEnemy(0x51, 0xDA, 1);
                setEnemy(0x52, 0xDB, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 2) && num < 6) {
            if (!RMF_CK(RMF_AREA2_SET)) {
                RMF_ON(RMF_AREA2_SET);
                setEnemy(0x4F, 0xD8, 1);
                setEnemy(0x50, 0xD9, 1);
            } else {
                setEnemyMax(0x18, 0x90, &pWork->area_num[3], 25, 1);
                setEnemyMax(0x19, 0x91, &pWork->area_num[3], 25, 1);
                setEnemyMax(0x13, 0x8A, &pWork->area_num[3], 25, 1);
                setEnemyMax(0x14, 0x8B, &pWork->area_num[3], 25, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 8) && num < 8) {
            if (!RMF_CK(RMF_AREA8_SET)) {
                cEmDoor* door;
                getRoomEtcDoor(0x1B, &door, 1);
                if (door->em_flag & 0x10000000) {
                    RMF_ON(RMF_AREA8_SET);
                    setEnemy(0x53, 0xDC, 1);
                    setEnemy(0x54, 0xDD, 1);
                }
            }
        }
        if (Flg_ck(pG->loop_flag, 3) && num < 8) {
            setEnemyMax(0x58, 0xE1, &pWork->area_num[4], 10, 1);
            setEnemyMax(0x59, 0xE2, &pWork->area_num[4], 10, 1);
        }
        if (Flg_ck(pG->loop_flag, 15) && num < 7) {
            setEnemyMax(0x60, 0xE8, &pWork->area_num[11], 15, 1);
            setEnemyMax(0x61, 0xE9, &pWork->area_num[11], 15, 1);
            setEnemyMax(0x62, 0xEA, &pWork->area_num[11], 15, 1);
        }
        if (Flg_ck(pG->loop_flag, 17) && num < 8) {
            setEnemyMax(0x55, 0xDE, &pWork->area_num[12], 20, 1);
            setEnemyMax(0x56, 0xDF, &pWork->area_num[12], 20, 1);
            setEnemyMax(0x57, 0xE0, &pWork->area_num[12], 20, 1);
        }
        if (Flg_ck(pG->loop_flag, 14) && num < 6) {
            if (!RMF_CK(RMF_GATE_OPEN)) {
                setEnemyMax(0x4, 0xB7, &pWork->area_num[7], 20, 1);
                setEnemyMax(0x5, 0xB8, &pWork->area_num[7], 20, 1);
                setEnemyMax(0x6, 0xB9, &pWork->area_num[7], 20, 1);
                setEnemyMax(0x7, 0xBA, &pWork->area_num[7], 20, 1);
            } else {
                setEnemyMax(0x8, 0x7C, &pWork->area_num[8], 25, 1);
                setEnemyMax(0x9, 0x7D, &pWork->area_num[8], 25, 1);
                setEnemyMax(0xA, 0x7E, &pWork->area_num[8], 25, 1);
                setEnemyMax(0xB, 0x7F, &pWork->area_num[8], 25, 1);
            }
        }
        if (Flg_ck(pG->loop_flag, 4) && num < 5) {
            setEnemyMax(0x33, 0xAD, &pWork->area_num[0], 45, 1);
            setEnemyMax(0x34, 0xAE, &pWork->area_num[0], 45, 0);
            setEnemyMax(0x35, 0xAF, &pWork->area_num[0], 45, 1);
            setEnemyMax(0x36, 0xB0, &pWork->area_num[0], 45, 1);
            setEnemyMax(0x37, 0xB1, &pWork->area_num[0], 45, 1);
        }
        SceSleep(1);
    }
}

static int countEnemies()
{
    int num = 0;

    for (int i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isActive() == 1) {
            num++;
        }
    }
    return num;
}
