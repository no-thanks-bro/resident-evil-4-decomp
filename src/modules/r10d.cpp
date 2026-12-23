/* Room 10d: a store of the merchant; nothing happens here */
#include "flag_rsf.h"
#include "main_mem.h"

struct R10D_WORK {
};

static R10D_WORK* pWork;

void R10dInit()
{
    pWork = (R10D_WORK*)mem_calloc(sizeof(R10D_WORK), NULL, 0, true, 13, 16);
}

void R10dMain()
{
}
