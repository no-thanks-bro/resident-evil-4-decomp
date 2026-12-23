/* An effect that does nothing. */
#include "esp13.h"
#include "new.h"

cEsp* Esp13_Create()
{
    return new cEsp13;
}

void cEsp13::move()
{
}

int cEsp13::SetFreeWork(cEspSeqTbl*, u32*)
{
    return 0;
}
