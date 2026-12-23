/* Room 515: a box and two drawers */
#include "flag_rsf.h"
#include "main_mem.h"
#include "ps2snd.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R515_SAVE_FLAG {
    RSF_BOX_OPEN = 1,
    RSF_DRAWER0_OPEN = 2,
    RSF_DRAWER1_OPEN = 3,
};

struct R515_WORK {
};

static R515_WORK* pWork;

static void openBox(int no);
static void setOpenedBox(int no);
static void openDrawer(int no);
static void setOpenedDrawer(int no);

void R515Init()
{
    pWork = (R515_WORK*)mem_calloc(sizeof(R515_WORK), NULL, 0, true, 13, 16);
    SceSetItemEvent(4, 0x83, RSF_BOX_OPEN, 4, (void*)openBox, (void*)setOpenedBox, (void*)20, false);
    SceSetItemEvent(3, 0x82, RSF_DRAWER1_OPEN, 3, (void*)openDrawer, (void*)setOpenedDrawer, (void*)31, false);
    SceSetItemEvent(2, 0x84, RSF_DRAWER0_OPEN, 2, (void*)openDrawer, (void*)setOpenedDrawer, (void*)34, false);
}

void R515Main()
{
}

static void openBox(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, false, 24, no, -1, -1);
}

static void setOpenedBox(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, true, -1, no, -1, -1);
    SceExit();
}

static void openDrawer(int no)
{
    float speed;
    u32 i;

    SmdGetObjPtr(no)->be_flag |= BE_MOVE;
    SndCall(6, 27, NULL, 0, 0, NULL);
    speed = 26.666666f;
    if (no == 31) {
        speed = -26.666666f;
    }
    for (i = 0; i < 30; i++) {
        SmdGetObjPtr(no)->pos.x -= speed;
        SceSleep(1);
    }
}

static void setOpenedDrawer(int no)
{
    float speed;
    u32 i;

    SmdGetObjPtr(no)->be_flag |= BE_MOVE;
    speed = 26.666666f;
    if (no == 31) {
        speed = -26.666666f;
    }
    for (i = 0; i < 30; i++) {
        SmdGetObjPtr(no)->pos.x -= speed;
    }
    SceExit();
}
