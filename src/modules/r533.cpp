#include "flag_rsf.h"
#include "main_mem.h"

struct R533_WORK {
};

static R533_WORK* pWork;

void R533Init()
{
    pWork = (R533_WORK*)mem_calloc(sizeof(R533_WORK), NULL, 0, true, 13, 16);
}

void R533Main()
{
}
