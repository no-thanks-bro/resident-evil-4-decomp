#include "flag_rsf.h"
#include "main_mem.h"

struct R534_WORK {
};

static R534_WORK* pWork;

void R534Init()
{
    pWork = (R534_WORK*)mem_calloc(sizeof(R534_WORK), NULL, 0, true, 13, 16);
}

void R534Main()
{
}
