#ifndef EM24_H
#define EM24_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

/* What em24, a snake, has in addition to every enemy. */
struct EM24_WORK {
    u32 flag;                        /* 0x0: 0x4 = it jumps out, 0x10 = it is gone, 0x20 = it is in water */
    s32 timer;                       /* 0x4 */
    s32 turn_timer;                  /* 0x8 */
    u8 field_0xc[0x14];              /* 0xC */
    s32 field_0x20;                  /* 0x20 */
    u8 field_0x24[0x1c];             /* 0x24 */
    YARARE_INFO field_0x40;          /* 0x40 */
    YARARE_INFO field_0x80;          /* 0x80 */
    YARARE_INFO field_0xc0;          /* 0xC0 */
    YARARE_INFO field_0x100;         /* 0x100 */
    YARARE_INFO field_0x140;         /* 0x140 */
    u8 field_0x180[0x140];           /* 0x180 */
    Vec speed;                       /* 0x2C0 */
    u8 field_0x2d0[0x60];            /* 0x2D0 */
    Vec slope;                       /* 0x330: how the ground lies under it */
    float way_ang;                   /* 0x340: the direction in which it creeps */
    s32 stop_time;                   /* 0x344: how long it does not come forward */
    s32 water_timer;                 /* 0x348 */
    u8 atk_hit;                      /* 0x34C: the bite has hit */
};

class cEm24 : public cEm {
public:
    EM24_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
