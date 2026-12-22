#ifndef EM_BARREL_H
#define EM_BARREL_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cSat;
struct tagVec;

class cEmBarrel : public cEm {
public:
    u8 field_0x4d0[0x50];            /* 0x4D0 */
    cSat* field_0x520;               /* 0x520 ? */
    u8 field_0x524[0x40];            /* 0x524 */
    s32 field_0x564;                 /* 0x564 ? */
    u8 field_0x568[0x8];             /* 0x568 */
    Vec field_0x570;                 /* 0x570 */
    float field_0x580;               /* 0x580 ? */
    u8 field_0x584;                  /* 0x584 ? */
    /* size 0x590 or more */

    virtual void move();

    void setEff(u8);
};

cEmBarrel* SetBarrel(u32, u32, tagVec*, tagVec*, u8, u8);
int SetR227Barrel(tagVec*, tagVec*);

#endif
