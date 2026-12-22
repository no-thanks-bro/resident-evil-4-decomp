#ifndef EM_TORCH_H
#define EM_TORCH_H

#include "types.h"
#include "em.h"

struct tagVec;

struct EM_TORCH_WORK {
    u32 flag;                        /* 0x00: 1 = takes the size of the parent too */
    s32 time;                        /* 0x04 */
    u8 field_0x08[0x4];              /* 0x08 */
    cEm* parent;                     /* 0x0C */
    u32 parent_parts;                /* 0x10 */
    u8 field_0x14[0x4C];             /* 0x14 */
    float w;                         /* 0x60 */
    float h;                         /* 0x64 */
    float d;                         /* 0x68 */
    Vec speed;                       /* 0x70 */
    s32 broken_time;                 /* 0x80 */
    u8 eff_id;                       /* 0x84: its effects are deleted by this number */
    u8 eff;                          /* 0x85: number of the effects, 0xFF = none */
    u8 no;                           /* 0x86: number of its flag */
};

/* A torch or a lamp. */
class cEmTorch : public cEm {
public:
    EM_TORCH_WORK wk;               /* 0x4D0 */

    virtual void move();

    void setBreak();
    void setDelete();
    void setEff(u8);
    void setParent(cEm* parent, u32 parts, u32 scale);
};

cEmTorch* SetTorch(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
