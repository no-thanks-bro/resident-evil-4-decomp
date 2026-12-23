/* An effect that does nothing. */
#include "esp0f.h"
#include "new.h"
#include "light.h"

cEsp* Esp0f_Create()
{
    return new cEsp0f;
}

void cEsp0f::move()
{
}

void Esp0f_Trans(cEsp*)
{
}

int cEsp0f::SetFreeWork(cEspSeqTbl*, u32*)
{
    return 0;
}
