/* Room 40c: a box with a lock */
#include "new.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "ps2snd.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R40C_SAVE_FLAG {
    RSF_BOX_OPEN = 1,
};

struct R40C_WORK {
};

static R40C_WORK* pWork;

static void setOpenedBox(int no);
static void openBox(int no);

void R40cInit()
{
    pWork = (R40C_WORK*)mem_calloc(sizeof(R40C_WORK), NULL, 0, true, 13, 16);
    SceSetItemEvent(1, 0x80, RSF_BOX_OPEN, 3, (void*)openBox, (void*)setOpenedBox, (void*)0x80, true);
}

void R40cMain()
{
}

/* A box with a lock: before it opens, the lock (obj_no2) turns by itself, with its own sound. */
static void openLockBox(OpenBoxType type, bool opened, short se_no, int obj_no, int obj_no2, int item_at, short lock_se)
{
    cModel* obj = NULL;
    cModel* obj2 = NULL;

    if (obj_no != -1) {
        obj = SmdGetObjPtr(obj_no);
    }
    if (obj_no2 != -1) {
        obj2 = SmdGetObjPtr(obj_no2);
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
    }
    if (obj2) {
        obj2->be_flag |= BE_MOVE;
    }
    switch (type) {
    case 19:
    case 20:
        if (obj && obj2) {
            Vec d;
            Vec ang = { 0.0f, 0.0f, 0.0f };
            PSVECSubtract(&obj2->pos, &obj->pos, &d);
            obj2->setParent(obj, d, ang);
        }
        break;
    }
    if (!opened) {
        if (lock_se != -1) {
            SndCall(6, lock_se, NULL, 0, 0, NULL);
        }
        switch (type) {
        case 19:
        case 20:
            if (obj && obj2) {
                cSceObj lock;
                Vec ang = { 0.0f, 0.0f, -PI };
                lock.initMove1_ang(obj2, 40, ang, 20.0f, 20.0f, SCE_OBJ_PARTS_ANG);
                while (lock.move() == 1) {
                    SceSleep(1);
                }
                SceSleep(15);
            }
            break;
        }
        OpenBoxMain(type, opened, se_no, obj_no, obj_no2, item_at);
    } else {
        OpenBoxMain(type, opened, se_no, obj_no, obj_no2, item_at);
    }
}

static void setOpenedBox(int no)
{
    if (no == 0x80) {
        openLockBox(OPEN_BOX_DOOR_Y_MINUS_2, true, 10, 0x15, 0x14, -1, 9);
    }
    SceExit();
}

static void openBox(int no)
{
    if (no == 0x80) {
        openLockBox(OPEN_BOX_DOOR_Y_MINUS_2, false, 10, 0x15, 0x14, -1, 9);
    }
}
