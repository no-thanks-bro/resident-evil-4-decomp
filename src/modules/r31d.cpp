#include "flag_rsf.h"
#include "main_mem.h"
#include "sce_com.h"
#include "sce_sys.h"

struct R31D_WORK {
};

static R31D_WORK* pWork;

static void setOpenedBox();
static void openBox();

void R31dInit()
{
    pWork = (R31D_WORK*)mem_calloc(sizeof(R31D_WORK), NULL, 0, true, 13, 16);
    SceSetItemEvent(7, 0x85, 0, 2, (void*)setOpenedBox, (void*)openBox, (void*)53, false);
}

void R31dMain()
{
}

static void setOpenedBox()
{
    OpenBoxMain((OpenBoxType)0, false, 26, 53, 54, -1);
}

static void openBox()
{
    OpenBoxMain((OpenBoxType)0, true, 26, 53, 54, -1);
    SceExit();
}
