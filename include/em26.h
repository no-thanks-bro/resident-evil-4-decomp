#ifndef EM26_H
#define EM26_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cCtrl;
class cSat;

/* What em26, an animal, has in addition to every enemy. */
struct EM26_WORK {
    u32 flag;                        /* 0x0: 0x10 = its motions are mirrored, 0x20 = burnt */
    u8 field_0x4[0xc];               /* 0x4 */
    YARARE_INFO field_0x10;          /* 0x10 */
    YARARE_INFO field_0x50;          /* 0x50 */
    u8 field_0x90[0x120];            /* 0x90 */
    Vec home;                        /* 0x1B0: it stays here */
    u8 field_0x1c0[0x28];            /* 0x1C0 */
    s32 eff_timer;                   /* 0x1E8 */
    s32 damage;                      /* 0x1EC: all of it together */
    u32 voice;                       /* 0x1F0 */
    s32 voice_timer;                 /* 0x1F4 */
    cCtrl* ctrl12;                   /* 0x1F8 */
    cCtrl* ctrl11;                   /* 0x1FC */
    cSat* sat;                       /* 0x200 */
    u8 atk_hit;                      /* 0x204: the blow has hit */
};

class cEm26 : public cEm {
public:
    EM26_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
