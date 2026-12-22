#ifndef CDATASWAP_H
#define CDATASWAP_H

#include "types.h"
#include "vec.h"

class cModel;
struct tagVec;

class cDataSwap {
public:
    s32 field_0x00;                  /* 0x00 ? */
    s32 field_0x04;                  /* 0x04 ? */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C ? */
    /* size 0x10 or more */

    cDataSwap();

    ~cDataSwap();
    int SwapOut(u32, u32, u32);
    void SwapIn();
};

class cMotBase {
public:
    cModel* field_0x00;              /* 0x00 */
    u8 field_0x04[0xc];              /* 0x04 */
    Vec field_0x10;                  /* 0x10 */
    Vec field_0x20;                  /* 0x20 */
    Vec field_0x30;                  /* 0x30 */
    u8 field_0x40[0x4];              /* 0x40 */
    float field_0x44;                /* 0x44 ? */
    u8 field_0x48[0x8];              /* 0x48 */
    u8 field_0x50;                   /* 0x50 */
    /* size 0x60 */

    cMotBase();

    void set(cModel*, u32, tagVec&, tagVec&, u8);
    void set(cModel*, tagVec&, tagVec&, u8);
    void adjust();
    void move();
};

#endif
