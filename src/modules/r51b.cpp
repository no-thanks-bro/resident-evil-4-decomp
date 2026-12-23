/* Room 51b: two doors, and what the player breaks behind them */
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "obj.h"
#include "pl_sub.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R51B_SAVE_FLAG {
    RSF_DOOR0_OPEN = 0,
    RSF_DOOR1_OPEN = 1,
    RSF_OBJ_BROKEN = 3,
    RSF_EM_SET = 5,
};

struct R51B_WORK {
    cEmWrap em[3];                   /* 0x00 */
    cObj* obj;                       /* 0x24 */
    u8 field_0x28[4];                /* 0x28 */
};

static R51B_WORK* pWork;

static void enemyTask();
static void openDoorSub(u32 no, int opened);
static void setOpenedDoor(int no);
static void openDoor(int no);
static void breakTask();
static void seTask();
static void doorLook();
static void guardTask();

void R51bInit()
{
    pWork = (R51B_WORK*)mem_calloc(sizeof(R51B_WORK), NULL, 0, true, 13, 16);
    SceSetItemEvent(3, 0x80, RSF_DOOR0_OPEN, 3, (void*)openDoor, (void*)setOpenedDoor, NULL, false);
    SceSetItemEvent(4, 0x81, RSF_DOOR1_OPEN, 4, (void*)openDoor, (void*)setOpenedDoor, (void*)1, false);
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        EmReadSearch(GetEmIdFromList(180), NULL, 0);
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)enemyTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)guardTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    PlRegistMotion(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

    Vec obj_pos = { -3242.0f, 3863.0f, -1793.0f };
    Vec obj_ang = { 0.0f, 0.0f, 0.0f };
    pWork->obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), obj_pos, obj_ang, 0x10, true);
    if (!RSF_CK(pG->room_no, RSF_OBJ_BROKEN)) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        cObj* obj = SmdGetObjPtr(50);
        ang.x = PI / 2;
        if (obj) {
            obj->be_flag |= BE_MOVE;
            PSVECAdd(&obj->pos, &pos, &obj->pos);
            PSVECAdd(&obj->parts->ang, &ang, &obj->parts->ang);
        }
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)breakTask, NULL, 1);
        SceAtSetEnable(6, false);
    } else {
        SceExec(SCE_TASK_ANY, (void*)seTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)doorLook, NULL, 1);
}

void R51bMain()
{
}

static void enemyTask()
{
    if (RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EM_SET);
    pWork->em[0].setEm(180, -1, true, true, true);
    pWork->em[1].setEm(181, -1, true, true, true);
    pWork->em[2].setEm(182, -1, true, true, true);
    SceExit();
}

static void openDoorSub(u32 no, int opened)
{
    cModel* obj = NULL;
    cModel* item = NULL;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    int se = 0;

    switch (no) {
    case 0:
        obj = SmdGetObjPtr(48);
        item = SceAtItemModelPtr(0x80);
        pos.z = 300.0f;
        se = 27;
        break;
    case 1:
        obj = SmdGetObjPtr(49);
        ang.y = 2.7925267f;
        se = 24;
        break;
    case 2:
        obj = SmdGetObjPtr(50);
        ang.x = PI / 2;
        se = 19;
        break;
    default:
        SceExit();
        break;
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
        if (opened == 1) {
            PSVECAdd(&obj->pos, &pos, &obj->pos);
            PSVECAdd(&obj->parts->ang, &ang, &obj->parts->ang);
            if (item) {
                PSVECAdd(&item->pos, &pos, &item->pos);
                PSVECAdd(&item->parts->ang, &ang, &item->parts->ang);
            }
        } else {
            Vec pos_add;
            Vec ang_add;

            PSVECScale(&pos, &pos_add, 1.0f / 30.0f);
            PSVECScale(&ang, &ang_add, 1.0f / 30.0f);
            RoomSeCall(se, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                PSVECAdd(&obj->pos, &pos_add, &obj->pos);
                PSVECAdd(&obj->parts->ang, &ang_add, &obj->parts->ang);
                if (item) {
                    PSVECAdd(&item->pos, &pos_add, &item->pos);
                    PSVECAdd(&item->parts->ang, &ang_add, &item->parts->ang);
                }
                SceSleep(1);
            }
        }
    }
}

static void setOpenedDoor(int no)
{
    openDoorSub(no, 1);
    SceExit();
}

static void openDoor(int no)
{
    openDoorSub(no, 0);
}

static void breakTask()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    Vec pos_add;
    Vec ang_add;
    int time = 3;
    float rate = 1.0f / 3.0f;
    int i;
    cObj* obj;

    SceAtSetEnable(5, false);
    SceEventStart(false);
    CamCtrl.CutCall(5);
    RoomSeCall(0, &pWork->obj->pos, 0, 0, NULL);
    pWork->obj->motionSet(DataAdr(pG->room_data, 33), 10, 0, 4, 0);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 0x10, 0, NULL, NULL);
    SceSleep(30);
    obj = SmdGetObjPtr(50);

    ang.x = -PI / 2;
    PSVECScale(&pos, &pos_add, rate);
    PSVECScale(&ang, &ang_add, rate);
    for (i = 0; i < time; i++) {
        PSVECAdd(&obj->pos, &pos_add, &obj->pos);
        PSVECAdd(&obj->parts->ang, &ang_add, &obj->parts->ang);
        if (i == 2) {
            ObjMgr.destroy(pWork->obj);
            EffectEspgenDelete(0x10, 0, NULL);
        }
        SceSleep(1);
    }
    SndCall(6, 20, &obj->pos, 0, 0, NULL);

    ang.x = PI / 6;
    time = 3;
    rate = 1.0f / 3.0f;
    PSVECScale(&pos, &pos_add, rate);
    PSVECScale(&ang, &ang_add, rate);
    for (i = 0; i < time; i++) {
        PSVECAdd(&obj->pos, &pos_add, &obj->pos);
        PSVECAdd(&obj->parts->ang, &ang_add, &obj->parts->ang);
        SceSleep(1);
    }

    ang.x = -PI / 6;
    time = 5;
    rate = 1.0f / 5.0f;
    PSVECScale(&pos, &pos_add, rate);
    PSVECScale(&ang, &ang_add, rate);
    for (i = 0; i < time; i++) {
        PSVECAdd(&obj->pos, &pos_add, &obj->pos);
        PSVECAdd(&obj->parts->ang, &ang_add, &obj->parts->ang);
        SceSleep(1);
    }
    SceSleep(10);
    SceMesSet(3, 0, 1, 100, mesBottom());
    RSF_ON(pG->room_no, RSF_OBJ_BROKEN);
    SceEventEnd(0);
    SceAtSetEnable(6, true);
    SceExit();
}

static void seTask()
{
    SceSleep(1);
    RoomSeCall(0, &pWork->obj->pos, 0, 0, NULL);
    SceExit();
}

static void doorLook()
{
    SceMesSet(4, 0, 1, 100, mesBottom());
    SceExit();
}

/* The others come when the first one is gone. */
static void guardTask()
{
    SceSleep(1);
    while (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        cEm* em = GetEmPtrFromList(183);
        if (em) {
            cEmWrap wrap;
            wrap.setPtr(em, true);
            if (!wrap.isActive()) {
                SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
                SceAtSetEnable(10, false);
                break;
            }
        }
        SceSleep(1);
    }
    SceExit();
}
