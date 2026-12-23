#include "flag_rsf.h"
#include "main_mem.h"

struct R328_WORK {
};

static R328_WORK* pWork;

void R328Init()
{
    pWork = (R328_WORK*)mem_calloc(sizeof(R328_WORK), NULL, 0, true, 13, 16);
}

void R328Main()
{
}
