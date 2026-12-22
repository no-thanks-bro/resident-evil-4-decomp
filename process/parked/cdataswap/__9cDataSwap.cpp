/* cDataSwap::cDataSwap(): 33%. The game copies a0 to v0 first and makes all four stores through v0.
   Tried: plain, init list, inline clear(), chain, pointer variable. Next idea: a base class with its own inline constructor. */
#include "cdataswap.h"

cDataSwap::cDataSwap()
{
    field_0x00 = 0;
    field_0x04 = 0;
    field_0x08 = 0;
    field_0x0c = 0;
}
