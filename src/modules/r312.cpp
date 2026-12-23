#include "flag_rsf.h"
#include "main_mem.h"
#include "sce_com.h"
#include "sce_sys.h"

struct R312_WORK {
    u32 dummy;
};

static R312_WORK* pWork;

static void setOpenedBox(int no);
static void openBox(int no);

void R312Init()
{
    pWork = (R312_WORK*)mem_calloc(1, NULL, 0, true, 13, 16);
    SceSetItemEvent(6, 0x82, 2, 5, (void*)openBox, (void*)setOpenedBox, (void*)0x82, false);
}

void R312Main()
{
}

static void setOpenedBox(int no)
{
    if (no == 0x82) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_MINUS, true, 28, 56, -1, -1);
    }
    SceExit();
}

static void openBox(int no)
{
    if (no == 0x82) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_MINUS, false, 28, 56, -1, -1);
    }
}
