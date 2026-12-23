/* An effect that does nothing and cannot be made. */
#include "esp43.h"
#include "light.h"
#include "new.h"

cEsp* Esp43_Create()
{
    return new cEsp43;
}

void cEsp43::move()
{
}

int cEsp43::SetFreeWork(cEspSeqTbl*, u32*)
{
    return 0;
}
