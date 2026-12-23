#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_set.h"
#include "em_wrap.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "obj_gon.h"
#include "player.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sub.h"

#define EM_NUM 42

struct R532_WORK {
    cEmWrap em[EM_NUM];              /* 0x000 */
    cObjGon* gondola[4];             /* 0x1F8 */
    int em_alive;                    /* 0x208 */
};

static R532_WORK* pWork;

/* How near the middle of a gondola has to be so that one can get on or off, squared */
static float ride_dis = 9000000.0f;
/* So many enemies may be there at once. */
static int em_max = 10;

void R532Last();
static void setGondolas();
static void checkGondolas();
static void rideTask(int no);
static void deleteFarEm(int num, int max);
static void setEmSub(int no, int list, int mode);
static void enemyTask0();
static void enemyTask1();
static void enemyTask2();
static void enemyTask3();
static void enemyTask4();
static void enemyTask5();
static void enemyTask6();
static void enemyTask7();

void R532Init()
{
    pWork = (R532_WORK*)mem_calloc(sizeof(R532_WORK), NULL, 0, true, 13, 16);
    pG->em10_jump_motion = DataAdr(pG->room_data, 48);
    SceExec(19, (void*)R532Last, NULL, 0, SCE_PRIORITY_2, NULL);
    WireSetMot((WireIdEnum)9, DataAdr(pG->room_data, 47), DataAdr(pG->room_data, 46), 0, 0, 0, 0, 0, 0);
    setGondolas();
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)rideTask, (void*)0, 1);
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)rideTask, (void*)1, 1);
    SceAtDataSet_exec(17, SCE_LEVEL_ANY, 0, (void*)rideTask, (void*)2, 1);
    SceExec(SCE_TASK_ANY, (void*)enemyTask0, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)enemyTask1, NULL, 1);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)enemyTask2, NULL, 1);
    SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)enemyTask3, NULL, 1);
    SceAtDataSet_exec(15, SCE_LEVEL_ANY, 0, (void*)enemyTask4, NULL, 1);
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)enemyTask5, NULL, 1);
    SceAtDataSet_exec(13, SCE_LEVEL_ANY, 0, (void*)enemyTask6, NULL, 1);
    SceAtDataSet_exec(14, SCE_LEVEL_ANY, 0, (void*)enemyTask7, NULL, 1);
}

void R532Main()
{
    checkGondolas();
}

void R532Last()
{
    for (;;) {
        STA_OFF(STATUS_FLAG_1A);
        SceSleep(1);
    }
}

static void setGondolas()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    for (int i = 0; i < 4; i++) {
        pWork->gondola[i] = SetObjGon(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang, i);
        cObjGon* obj = pWork->gondola[i];
        if (obj) {
            obj->be_flag |= BE_NO_CLIP;
            obj->setNoSuspend(0);
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 36), NULL, 0, 4, i * 250);
        }
    }
}

/* One can get on or off where a gondola is just passing. */
static void checkGondolas()
{
    Vec pos[3] = {
        { 12200.0f, -11000.0f, -6600.0f },
        { 12200.0f, -13000.0f, -21000.0f },
        { 12200.0f, -5600.0f, -6500.0f },
    };
    u32 at_no[3] = { 0, 1, 17 };

    for (int i = 0; i < 3; i++) {
        SceAtSetEnable(at_no[i], false);
    }
    for (int i = 0; i < 4; i++) {
        cObjGon* obj = pWork->gondola[i];
        if (obj) {
            cParts* parts = obj->getPartsPtr(1);
            for (int j = 0; j < 3; j++) {
                if (GetDistance(&pos[j], &parts->world) <= ride_dis) {
                    SceAtSetEnable(at_no[j], true);
                    if (STA_CK(STATUS_FLAG_1A)) {
                        SceAtSetActType(at_no[j], ACTION_TYPE_GET_OFF);
                    } else {
                        SceAtSetActType(at_no[j], ACTION_TYPE_GET_ON);
                    }
                }
            }
        }
    }
}

/* The player gets on a gondola, or off when he stands on one. */
static void rideTask(int no)
{
    void* pl_mot[2][3] = {
        { (void*)DataAdr(pG->room_data, 40), (void*)DataAdr(pG->room_data, 41), (void*)DataAdr(pG->room_data, 42) },
        { (void*)DataAdr(pG->room_data, 43), (void*)DataAdr(pG->room_data, 44), (void*)DataAdr(pG->room_data, 45) },
    };
    void* gon_mot[2][3] = {
        { (void*)DataAdr(pG->room_data, 33), (void*)DataAdr(pG->room_data, 34), (void*)DataAdr(pG->room_data, 35) },
        { (void*)DataAdr(pG->room_data, 37), (void*)DataAdr(pG->room_data, 38), (void*)DataAdr(pG->room_data, 39) },
    };
    Vec end_pos[2][3] = {
        { { 12200.0f, -13000.0f, -21600.0f }, { 12200.0f, -5600.0f, -5050.0f }, { 12200.0f, -11000.0f, -5400.0f } },
        { { 12200.0f, -11000.0f, -5400.0f }, { 12200.0f, -13000.0f, -21600.0f }, { 12200.0f, -5600.0f, -5050.0f } },
    };
    Vec end_ang[2][3] = {
        { { 0.0f, -3.14f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, -3.14f, 0.0f } },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, -3.14f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    SceEventStart(false);
    int riding = STA_CK(STATUS_FLAG_1A) != 0;
    float near_dis = 1000000000000.0f;
    int near_no = 4;
    if (!riding) {
        for (int i = 0; i < 4; i++) {
            cObjGon* obj = pWork->gondola[i];
            if (obj) {
                cParts* parts = obj->getPartsPtr(1);
                float dis = GetDistance(&pPL->pos, &parts->world);
                if (dis <= near_dis) {
                    near_dis = dis;
                    near_no = i;
                }
            }
        }
    }
    cObj* gon = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
    if (gon) {
        gon->be_flag |= BE_NO_CLIP;
        gon->setNoSuspend(1);
        MotionSetCore(gon, &gon->motion, gon_mot[riding][no], NULL, 0, 1, 0);
    }
    pPL->beginEvent(0);
    pPL->atari_info.offSca();
    pPL->setNoSuspend(1);
    pPL->setPos(pos);
    pPL->setAng(ang);
    MotionSetCore(pPL, &pPL->motion, pl_mot[riding][no], NULL, 0, 0x201, 0);
    while (!MotionGetState(pPL)) {
        SceSleep(1);
    }
    if (gon) {
        ObjMgr.destroy(gon);
    }
    if (!riding) {
        if (near_no != 4) {
            cObjGon* obj = pWork->gondola[near_no];
            if (obj) {
                cParts* parts = obj->getPartsPtr(1);
                pPL->setPos(parts->world);
            }
        }
    } else {
        pPL->setPos(end_pos[riding][no]);
    }
    pPL->setAng(end_ang[riding][no]);
    MotionClear(pPL, 0);
    pPL->move();
    pPL->atari_info.onSca();
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Takes the enemies that are farthest from the player away until num are left. */
static void deleteFarEm(int num, int max)
{
    pWork->em_alive = SceCountEmAlive(0x10, 0x20);
    if (num >= pWork->em_alive) {
        return;
    }
    int rest = pWork->em_alive - num;
    for (int i = 0; i < rest; i++) {
        u32 far = 0xFFFFFFFF;
        float far_dis = 0.0f;
        for (int j = 0; j < max; j++) {
            if (pWork->em[j].isActive() != true) {
                continue;
            }
            if (pWork->em[j].getType() == 0x16 || pWork->em[j].getType() == 2 || pWork->em[j].getType() == 5 ||
                pWork->em[j].getType() == 6 || pWork->em[j].getType() == 0xA || pWork->em[j].getType() == 0xD ||
                pWork->em[j].getType() == 0xB || pWork->em[j].getType() == 0xC) {
                continue;
            }
            float dis = SQ_DIST(&pWork->em[j].getPtr()->pos, &pPL->pos);
            if (dis > 3000.0f && dis > far_dis) {
                far_dis = dis;
                far = j;
            }
        }
        if (far != 0xFFFFFFFF) {
            pWork->em[far].destroy();
        }
    }
}

static void setEmSub(int no, int list, int mode)
{
    cEm* em = EmSetEvent(&pG->em_list[list]);

    if (em != errEm) {
        em->list_no = list;
        pWork->em[no].setPtr(em, true);
        pWork->em[no].setFlag(1);
        if (mode != 0) {
            pWork->em[no].setGoto(&pPL->pos, mode);
        } else {
            pWork->em[no].setFindPL();
        }
    }
}

static void enemyTask0()
{
    SceSleep(1);
    setEmSub(0, 0x5D, 0);
    setEmSub(1, 0x5E, 8);
    setEmSub(3, 0x60, 0);
    SceExit();
}

static void enemyTask1()
{
    deleteFarEm(em_max - 10, EM_NUM);
    setEmSub(2, 0x5F, 8);
    setEmSub(4, 0x61, 0);
    setEmSub(5, 0x62, 0);
    setEmSub(6, 0x63, 0);
    setEmSub(7, 0x64, 0);
    setEmSub(8, 0x65, 0);
    setEmSub(9, 0x66, 0);
    setEmSub(10, 0x67, 0);
    setEmSub(21, 0x72, 0);
    SceExit();
}

static void enemyTask2()
{
    deleteFarEm(em_max - 7, EM_NUM);
    setEmSub(11, 0x68, 15);
    setEmSub(12, 0x69, 15);
    setEmSub(13, 0x6A, 15);
    setEmSub(16, 0x6D, 0);
    setEmSub(27, 0x78, 0);
    setEmSub(28, 0x79, 0);
    setEmSub(29, 0x7A, 0);
    SceExit();
}

static void enemyTask3()
{
    deleteFarEm(em_max - 6, EM_NUM);
    setEmSub(15, 0x6C, 0);
    setEmSub(17, 0x6E, 0);
    setEmSub(18, 0x6F, 0);
    setEmSub(19, 0x70, 0);
    setEmSub(36, 0x81, 15);
    setEmSub(37, 0x82, 15);
    SceExit();
}

static void enemyTask4()
{
    deleteFarEm(em_max - 3, EM_NUM);
    setEmSub(38, 0x83, 15);
    setEmSub(39, 0x84, 15);
    setEmSub(40, 0x85, 15);
    SceExit();
}

static void enemyTask5()
{
    deleteFarEm(em_max - 7, EM_NUM);
    setEmSub(20, 0x71, 15);
    setEmSub(22, 0x73, 15);
    setEmSub(23, 0x74, 8);
    setEmSub(24, 0x75, 15);
    setEmSub(25, 0x76, 15);
    setEmSub(26, 0x77, 15);
    setEmSub(41, 0x86, 15);
    SceExit();
}

static void enemyTask6()
{
    deleteFarEm(em_max - 4, EM_NUM);
    setEmSub(32, 0x7D, 0);
    setEmSub(33, 0x7E, 0);
    setEmSub(34, 0x7F, 0);
    setEmSub(35, 0x80, 0);
    SceExit();
}

static void enemyTask7()
{
    deleteFarEm(em_max - 2, EM_NUM);
    setEmSub(30, 0x7B, 0);
    setEmSub(31, 0x7C, 0);
    SceExit();
}
