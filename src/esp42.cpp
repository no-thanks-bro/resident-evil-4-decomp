/* An effect that does nothing and cannot be made. */
#include "esp42.h"
#include "new.h"

cEsp* Esp42_Create()
{
    return new cEsp42;
}

void cEsp42::move()
{
}

int cEsp42::SetFreeWork(cEspSeqTbl*, u32*)
{
    return 0;
}
