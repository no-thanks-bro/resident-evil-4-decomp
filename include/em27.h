#ifndef EM27_H
#define EM27_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cCtrl;

/* What em27, a fish, has in addition to every enemy. */
struct EM27_WORK {
    u32 flag;                        /* 0x0: 0x10 = it only drifts, 0x80 = it is dead, 0x100 = water_y is given from outside */
    s32 timer;                       /* 0x4 */
    s32 timer2;                      /* 0x8 */
    u8 field_0xc[0x18];              /* 0xC */
    float field_0x24;                /* 0x24 */
    u8 field_0x28[0x28];             /* 0x28 */
    Vec target;                      /* 0x50: where it swims to */
    u8 field_0x60[0x10];             /* 0x60 */
    Vec home;                        /* 0x70 */
    Vec speed;                       /* 0x80 */
    Vec to_speed;                    /* 0x90: speed goes over to this */
    Vec start_pos;                   /* 0xA0 */
    Vec start_ang;                   /* 0xB0 */
    u8 field_0xc0[0x20];             /* 0xC0 */
    float water_y;                   /* 0xE0: it stays below this height */
    s32 turn_timer;                  /* 0xE4: until it turns away quickly */
    s32 escape_timer;                /* 0xE8: it swims away from the player */
    s32 target_timer;                /* 0xEC */
    u8 field_0xf0;                   /* 0xF0 */
    u8 die_type;                     /* 0xF1 */
    cCtrl* ctrl12;                   /* 0xF4 */
    cCtrl* ctrl11;                   /* 0xF8 */
};

class cEm27 : public cEm {
public:
    EM27_WORK wk;                    /* 0x4D0 */

    virtual void move();

    void setWaterHeight(float y);
};

#endif
