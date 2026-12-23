/* Room 303: an enemy throws something over; a voice */
#include "new.h"
#include "flag_rsf.h"
#include "em_wrap.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R303_SAVE_FLAG {
    RSF_THROWN_OVER = 0,
    RSF_CUPBOARD_OPEN = 2,
    RSF_VOICE_HEARD = 3,
    RSF_LOCKER_OPEN = 4,
    RSF_BOX_OPEN = 5,
};

struct R303_WORK {
    u32 dummy;
};

/* Where the thing lies that the enemy has thrown over */
Vec end_pos = { -15576.0f, 156.0f, 12168.0f };
Vec end_ang = { -0.0644f, 0.1753f, 1.57095f };

static R303_WORK* pWork;

static void openLid(int now);
static void openLidTask();
static void setLidOpen();
static void openLocker(int no);
static void setLockerOpen(int no);
static void openBox(int no);
static void setOpenedBox(int no);
static void voiceTask();
static void fallTask();

void R303Init()
{
    pWork = (R303_WORK*)mem_calloc(sizeof(R303_WORK), NULL, 0, true, 13, 16);
    Espgen42SetNoWater(1);
    if (!RSF_CK(pG->room_no, RSF_THROWN_OVER)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)fallTask, NULL, 1);
    } else {
        SmdGetObjPtr(11)->setPos(end_pos);
        SmdGetObjPtr(11)->setAng(end_ang);
    }
    SceSetItemEvent(5, 0x80, RSF_CUPBOARD_OPEN, 1, (void*)openLidTask, (void*)setLidOpen, NULL, false);
    SceSetItemEvent(7, 0x81, RSF_LOCKER_OPEN, 3, (void*)openLocker, (void*)setLockerOpen, (void*)0x19, false);
    SceSetItemEvent(8, 0x83, RSF_BOX_OPEN, 2, (void*)openBox, (void*)setOpenedBox, (void*)0x1B, false);
    if (!RSF_CK(pG->room_no, RSF_VOICE_HEARD)) {
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)voiceTask, NULL, 1);
    }
    SCF_ON(SCENARIO_FLAG_4A);
}

/* The door of the cupboard; `now` = without the movement. */
static void openLid(int now)
{
    cObj* obj = SmdGetObjPtr(0x17);

    obj->be_flag |= BE_MOVE;
    if (now == true) {
        obj->ang.y = 2.83f;
    } else {
        SndCall(6, 0x1C, &obj->pos, 0, 0, NULL);
        for (;;) {
            obj->ang.y += 0.09f;
            if (obj->ang.y > 2.83f) {
                obj->ang.y = 2.83f;
                break;
            }
            SceSleep(1);
        }
    }
}

static void openLidTask()
{
    openLid(false);
}

static void setLidOpen()
{
    openLid(true);
    SceExit();
}

static void openLocker(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, false, 0x18, no, -1, -1);
}

static void setLockerOpen(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, true, -1, no, -1, -1);
    SceExit();
}

static void openBox(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, false, 4, no, -1, -1);
}

static void setOpenedBox(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, true, -1, no, -1, -1);
    SceExit();
}

void R303Main()
{
}

static void voiceTask()
{
    RSF_ON(pG->room_no, RSF_VOICE_HEARD);
    SndStrReq(0, 0x34, 0x80000003, 0, 0, 0.0f);
    SceExit();
}

static void fallTask()
{
    RSF_ON(pG->room_no, RSF_THROWN_OVER);
    SmdGetObjPtr(11)->type = 0;
    cEm* em = setEm(0x24, -1, true, true, true);
    em->em_flag |= 1;
    EstSet(em, -1, NULL, NULL, 1, 0x10, 0, 0, em, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 2, 0, 0, NULL, NULL);
    float speed = 0.01f;
    u32 time = 0;
    SndCall(6, 2, &SmdGetObjPtr(11)->pos, 0, 0, NULL);
    for (;;) {
        if (time > 60) {
            em->hp = 0;
        } else {
            time++;
        }
        Vec pos = SmdGetObjPtr(11)->pos;
        Vec ang = SmdGetObjPtr(11)->ang;
        pos.x += (end_pos.x - pos.x) * 0.4f;
        pos.y += (end_pos.y - pos.y) * 0.4f;
        pos.z += (end_pos.z - pos.z) * 0.4f;
        ang.x += (end_ang.x - ang.x) * 0.05f;
        ang.y += (end_ang.y - ang.y) * 0.05f;
        ang.z += speed;
        if (ang.z > end_ang.z) {
            ang.z = end_ang.z;
        }
        speed += 0.03f;
        SmdGetObjPtr(11)->setPos(pos);
        SmdGetObjPtr(11)->setAng(ang);
        SceSleep(1);
    }
}
