#include "flag_rsf.h"
#include "main_mem.h"

struct R530_WORK {
};

static R530_WORK* pWork;

void R530Init()
{
    pWork = (R530_WORK*)mem_calloc(sizeof(R530_WORK), NULL, 0, true, 13, 16);
}

void R530Main()
{
}
