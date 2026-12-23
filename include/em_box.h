#ifndef EM_BOX_H
#define EM_BOX_H

#include "types.h"
#include "at_check.h"
#include "em.h"

class cSat;
struct tagVec;

struct EM_BOX_WORK {
    u32 flag;                        /* 0x00 */
    YARARE_INFO yarare[10];          /* 0x10 */
    float w;                         /* 0x290 */
    float h;                         /* 0x294 */
    float d;                         /* 0x298 */
    u8 field_0x29c[0x4];             /* 0x29C */
    u32 item;                        /* 0x2A0: what is in it, 0xFFFFFFFF = nothing */
    u32 item_num;                    /* 0x2A4 */
    u16 field_0x2a8;                 /* 0x2A8 */
    u16 field_0x2aa;                 /* 0x2AA */
    cSat* sat;                       /* 0x2AC */
    cSat* eat;                       /* 0x2B0 */
    void* break_model;               /* 0x2B4: the broken box */
    void* break_tpl;                 /* 0x2B8 */
    s32 broken_time;                 /* 0x2BC */
    u8 eff;                          /* 0x2C0: number of the effects, 0xFF = none */
    u8 no;                           /* 0x2C1: number of its flag */
};

/* A box or a vase that breaks, with an item in it. */
class cEmBox : public cEm {
public:
    EM_BOX_WORK wk;                  /* 0x4D0 */

    virtual void move();

    void setEff(u8);
    void setItem(u32 item, u32 num, u16, u16, s8);
    void setBreakModel(u32 model, u32 tpl);
};

cEmBox* SetBox(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
