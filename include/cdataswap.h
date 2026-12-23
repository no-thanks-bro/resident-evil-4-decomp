#ifndef CDATASWAP_H
#define CDATASWAP_H

#include "types.h"

class cDataSwap {
public:
    u32 field_0x00;
    u32 field_0x04;
    u32 field_0x08;
    u32 field_0x0c;
    u8 field_0x10[0x8];
    /* size 0x18 */

    cDataSwap();

    ~cDataSwap();
    int SwapOut(u32, u32, u32);
    void SwapIn();
};

#endif
