#ifndef EM_BAR_H
#define EM_BAR_H

#include "types.h"
#include "em.h"

struct tagVec;

class cEmBar : public cEm {
public:
    u8 field_0x4d0[0x15c];           /* 0x4D0 */
    s32 field_0x62c;                 /* 0x62C ? */
    u8 field_0x630;                  /* 0x630 ? */
    u8 field_0x631[0xf];             /* 0x631 */
    /* size 0x640 or more */

    virtual void move();

    void setEff(u8);
    void setMotion(u32);
};

cEmBar* SetBar(u32, u32, tagVec*, tagVec*, u8);

#endif
