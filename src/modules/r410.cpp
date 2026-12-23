#include "flag_rsf.h"
#include "global.h"
#include "main_mem.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "st4.h"

struct R410_WORK {
};

static R410_WORK* pWork;

static void openBox(int item);
static void setOpenedBox(int item);

void R410Init()
{
    pWork = (R410_WORK*)mem_calloc(sizeof(R410_WORK), NULL, 0, true, 13, 16);
    SceSetItemEvent(2, 0x82, 0, 3, (void*)openBox, (void*)setOpenedBox, (void*)0xF, false);
    SceSetItemEvent(3, 0x80, 1, 4, (void*)openBox, (void*)setOpenedBox, (void*)0x14, false);
}

void R410Main()
{
}

static void openBox(int item)
{
    if (item == 0xF) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 6, 0xF, 0x10, -1);
    } else {
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, false, 0x18, item, -1, -1);
    }
}

/* A box that is open already */
static void setOpenedBox(int item)
{
    if (item == 0xF) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 6, 0xF, 0x10, -1);
    } else {
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, true, 0x18, item, -1, -1);
    }
    SceExit();
}
