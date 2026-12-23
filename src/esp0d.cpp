/* An effect that does nothing. */
#include "esp0d.h"
#include "new.h"

cEsp* Esp0d_Create()
{
    return new cEsp0d;
}

void cEsp0d::move()
{
}

int cEsp0d::SetFreeWork(cEspSeqTbl*, u32*)
{
    return 0;
}
