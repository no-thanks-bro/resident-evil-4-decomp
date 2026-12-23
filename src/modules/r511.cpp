#include "flag_rsf.h"
#include "noname.h"
#include "main_mem.h"

struct R511_WORK {
};

static R511_WORK* pWork;

void R511Init()
{
    pWork = (R511_WORK*)mem_calloc(sizeof(R511_WORK), NULL, 0, true, 13, 16);
}

void R511Main()
{
}
