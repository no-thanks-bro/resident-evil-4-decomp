#include "main_mem.h"

struct R534_WORK {
    u32 dummy;
};

static R534_WORK* pWork;

void R534Init()
{
    pWork = (R534_WORK*)mem_calloc(1, NULL, 0, true, 13, 16);
}

void R534Main()
{
}
