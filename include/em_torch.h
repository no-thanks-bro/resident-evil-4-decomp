#ifndef EM_TORCH_H
#define EM_TORCH_H

#include "types.h"
#include "em.h"

class cEm;
struct tagVec;

class cEmTorch : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 ? */
    u8 field_0x4d4[0x8];             /* 0x4D4 */
    cEm* field_0x4dc;                /* 0x4DC ? */
    s32 field_0x4e0;                 /* 0x4E0 ? */
    u8 field_0x4e4[0x70];            /* 0x4E4 */
    u8 field_0x554;                  /* 0x554 ? */
    u8 field_0x555;                  /* 0x555 ? */
    u8 field_0x556[0xa];             /* 0x556 */
    /* size 0x560 or more */

    virtual void move();

    void setBreak();
    void setDelete();
    void setEff(u8);
    void setParent(cEm*, u32, u32);
};

cEmTorch* SetTorch(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
