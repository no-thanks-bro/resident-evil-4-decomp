#include "flag_rsf.h"
#include "noname.h"
#include "main_mem.h"

struct R531_WORK {
};

static R531_WORK* pWork;

void R531Init()
{
    pWork = (R531_WORK*)mem_calloc(sizeof(R531_WORK), NULL, 0, true, 13, 16);
}

void R531Main()
{
}
