/* Room 326: a body that begins to move a while after a box of the room is opened; a shot ends it */
#include "flag_rsf.h"
#include "at_check.h"
#include "em.h"
#include "em_atck.h"
#include "em_hit.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "model.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R326_SAVE_FLAG {
    RSF_BOX0_OPEN = 0,
    RSF_BOX1_OPEN = 1,
    RSF_BOX2_OPEN = 2,               /* from then on the body moves */
    RSF_BODY_SHOT = 3,
};

struct R326_WORK {
    u8 field_0x00[0x4];              /* 0x00 */
    cObj* obj;                       /* 0x04 */
    cEmHit* hit;                     /* 0x08: takes the shots at it */
};

static R326_WORK* pWork;

static void subCharTask();
static void subCharLook();
static void objLight();
static void objTask();
static void openBoxMain(u32 no, int open);
static void setOpenedBox(u32 no);
static void openBox(u32 no);

void R326Init()
{
    pWork = (R326_WORK*)mem_calloc(sizeof(R326_WORK), NULL, 0, true, 13, 16);
    SceExec(SCE_TASK_ANY, (void*)objTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSetItemEvent(3, 0x80, RSF_BOX0_OPEN, 3, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(4, 0x81, RSF_BOX1_OPEN, 4, (void*)openBox, (void*)setOpenedBox, (void*)1, false);
    SceSetItemEvent(5, -1, RSF_BOX2_OPEN, 5, (void*)openBox, (void*)setOpenedBox, (void*)2, false);
    PlRegistMotion(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    SceExec(SCE_TASK_ANY, (void*)subCharTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R326Main()
{
}

static void subCharTask()
{
    SceSleep(1);
    if (pSUB) {
        SubCharRegistMotion(DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38));
        SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)subCharLook, NULL, 1);
    }
    SceExit();
}

static void subCharLook()
{
    SceUpCut(1, -1, -1, UP_CUT_ATTR_NONE);
    SceExit();
}

static void objLight()
{
    if (STA_CK(STATUS_FLAG_25)) {
        pWork->obj->light_info.flag = 0x80;
        if (!RSF_CK(pG->room_no, RSF_BODY_SHOT)) {
            pWork->obj->model_type = 0;
        }
    } else {
        pWork->obj->light_info.flag = 0x10;
        pWork->obj->model_type = 1;
    }
}

/* The body begins to move, when the player has been here; a shot ends it. */
static void objTask()
{
    Vec pos = { -3242.0f, 3863.0f, -1793.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    pWork->obj = SetObjSmd(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), pos, ang, 0x10, true);
    if (RSF_CK(pG->room_no, RSF_BODY_SHOT)) {
        for (;;) {
            objLight();
            SceSleep(1);
        }
    }
    SceAtSetEnable(6, false);
    if (!RSF_CK(pG->room_no, RSF_BOX2_OPEN)) {
        while (!RSF_CK(pG->room_no, RSF_BOX2_OPEN)) {
            objLight();
            SceSleep(1);
        }
        for (u32 i = 0; i < 90; i++) {
            objLight();
            SceSleep(1);
        }
    }
    RoomSeCall(0, &pWork->obj->pos, 0, 0, pWork->obj);
    pWork->obj->motionSet(DataAdr(pG->room_data, 35), 10, 0, 4, 0);
    Vec hit_pos = { 300.0f, 0.0f, 0.0f };
    Vec hit_ang = { 0.0f, 0.0f, 1.5707964f };
    pWork->hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &hit_pos, &hit_ang, 0);
    pWork->hit->setParent((cEm*)pWork->obj, 0, 0);
    YarareInit(pWork->hit, 0.0f, 0.0f, 0.0f, 260.0f, 600.0f, 0, 1);
    EstSet(NULL, -1, NULL, NULL, 1, 0, 0x10, 0, NULL, NULL);
    for (;;) {
        if (pWork->hit->ckStatus() == 1) {
            RSF_ON(pG->room_no, RSF_BODY_SHOT);
            RoomSeCall(1, &pWork->obj->pos, 0, 0, pWork->obj);
            pWork->obj->motionSet(DataAdr(pG->room_data, 36), 10, 0, 1, 0);
            EffectEspgenDelete(0x10, 0, NULL);
            EmDmBloodSet2(pWork->hit, 1, 1, 0, 0, 0);
            pG->kill_cnt++;
            pG->kill_cnt_all++;
            if (pG->kill_cnt >= 9999) {
                pG->kill_cnt = 9999;
            }
            if (pG->kill_cnt_all >= 9999) {
                pG->kill_cnt_all = 9999;
            }
            break;
        }
        objLight();
        SceSleep(1);
    }
    SceSleep(70);
    SceAtSetEnable(6, true);
    for (;;) {
        objLight();
        SceSleep(1);
    }
}

/* Opens a lid or a drawer, with what lies in it. */
static void openBoxMain(u32 no, int open)
{
    cModel* obj = NULL;
    cModel* item = NULL;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    int se = 0;

    switch (no) {
    case 0:
        obj = SmdGetObjPtr(0x30);
        item = SceAtItemModelPtr(0x80);
        pos.z = 300.0f;
        se = 27;
        break;
    case 1:
        obj = SmdGetObjPtr(0x31);
        ang.y = 2.7925267f;
        se = 24;
        break;
    case 2:
        obj = SmdGetObjPtr(0x32);
        ang.x = 1.5707964f;
        se = 19;
        break;
    default:
        SceExit();
        break;
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
        if (open == 1) {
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

static void setOpenedBox(u32 no)
{
    openBoxMain(no, 1);
    SceExit();
}

static void openBox(u32 no)
{
    openBoxMain(no, 0);
}
