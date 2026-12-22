#ifndef EM_ITEM_H
#define EM_ITEM_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmItem : public cEm {
public:
    u8 field_0x4d0[0xc];             /* 0x4D0 */
    s32 field_0x4dc;                 /* 0x4DC ? */
    cEm* field_0x4e0;                /* 0x4E0 ? */
    s32 field_0x4e4;                 /* 0x4E4 ? */
    s32 field_0x4e8;                 /* 0x4E8 ? */
    u8 field_0x4ec[0x2c4];           /* 0x4EC */
    u8 field_0x7b0;                  /* 0x7B0 ? */
    u8 field_0x7b1;                  /* 0x7B1 */
    u8 field_0x7b2[0xe];             /* 0x7B2 */
    /* size 0x7C0 or more */

    virtual void move();

    void setEff(u8);
    int ckStatus();
    void setParent(cEm*, u32, u32);
    void setRotType(u8);
};

cEmItem* SetEmItem(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
