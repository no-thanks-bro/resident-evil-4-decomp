#include "cdataswap.h"

cDataSwap::cDataSwap()
{
    field_0x00 = 0;
    field_0x04 = 0;
    field_0x08 = 0;
    field_0x0c = 0;
}

cDataSwap::~cDataSwap()
{
}

int cDataSwap::SwapOut(u32, u32, u32)
{
    return 0;
}

void cDataSwap::SwapIn()
{
}
