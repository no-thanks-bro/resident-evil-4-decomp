#ifndef EM_BOX_H
#define EM_BOX_H

#include "types.h"
#include "vec.h"
#include "em.h"

struct tagVec;

class cEmBox : public cEm {
public:
    u8 field_0x4d0[0x290];           /* 0x4D0 */
    Vec field_0x760;                 /* 0x760 ? */
    s32 field_0x770;                 /* 0x770 ? */
    s32 field_0x774;                 /* 0x774 */
    u16 field_0x778;                 /* 0x778 ? */
    u16 field_0x77a;                 /* 0x77A ? */
    void* field_0x77c;               /* 0x77C ? */
    void* field_0x780;               /* 0x780 ? */
    s32 field_0x784;                 /* 0x784 */
    s32 field_0x788;                 /* 0x788 */
    u8 field_0x78c[0x4];             /* 0x78C */
    u8 field_0x790;                  /* 0x790 */
    /* size 0x7A0 or more */

    virtual void move();

    void setEff(u8);
    void setItem(u32, u32, u16, u16, s8);
    void setBreakModel(u32, u32);
};

cEmBox* SetBox(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
