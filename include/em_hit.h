#ifndef EM_HIT_H
#define EM_HIT_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmHit : public cEm {
public:
    u8 field_0x4d0[0xc];             /* 0x4D0 */
    s32 field_0x4dc;                 /* 0x4DC */
    cEm* field_0x4e0;                /* 0x4E0 ? */
    s32 field_0x4e4;                 /* 0x4E4 ? */
    s32 field_0x4e8;                 /* 0x4E8 ? */
    u8 field_0x4ec[0x1e0];           /* 0x4EC */
    u8 field_0x6cc;                  /* 0x6CC ? */
    u8 field_0x6cd[0xbf];            /* 0x6CD */
    s32 field_0x78c;                 /* 0x78C ? */
    s32 field_0x790;                 /* 0x790 ? */
    s32 field_0x794;                 /* 0x794 ? */
    u8 field_0x798[0x8];             /* 0x798 */
    /* size 0x7A0 or more */

    virtual void move();

    int ckStatus();
    int ckDmgWeapon();
    void clearDmgWeapon();
    void setParent(cEm*, u32, u32);
    void setBeetle(u32, u32, u32);
};

cEmHit* SetEmHit(u32, u32, tagVec*, tagVec*, u8);

#endif
