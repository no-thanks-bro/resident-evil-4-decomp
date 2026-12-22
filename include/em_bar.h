#ifndef EM_BAR_H
#define EM_BAR_H

#include "types.h"
#include "em.h"

struct tagVec;

struct EM_BAR_WORK {
    u32 flag;                        /* 0x00 */
    s32 time;                        /* 0x04 */
    u8 field_0x08[0x148];            /* 0x08 */
    float w;                         /* 0x150 */
    float h;                         /* 0x154 */
    float d;                         /* 0x158 */
    void* motion;                    /* 0x15C: of the player who goes through under the bar */
    u8 eff;                          /* 0x160: the effect when it breaks, 0xFF = none */
    u8 used;                         /* 0x161: the player goes through now */
    u8 no;                           /* 0x162: number of its flag */
    };

/* A bar in the way, the player can break it. */
class cEmBar : public cEm {
public:
    EM_BAR_WORK wk;                  /* 0x4D0 */

    virtual void move();

    void setEff(u8);
    void setMotion(u32);
};

cEmBar* SetBar(u32, u32, tagVec*, tagVec*, u8);

#endif
