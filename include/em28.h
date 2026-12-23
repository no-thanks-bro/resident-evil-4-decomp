#ifndef EM28_H
#define EM28_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cCtrl;

/* What em28, a hen, has in addition to every enemy. */
struct EM28_WORK {
    u32 flag;                        /* 0x0: 0x10 = it flies, 0x20 = it has laid its egg, 0x40 = burnt */
    s32 timer;                       /* 0x4 */
    s32 turn_timer;                  /* 0x8 */
    u8 field_0xc[0x19c];             /* 0xC */
    float way_ang;                   /* 0x1A8: the direction in which it goes */
    s32 stop_time;                   /* 0x1AC: how long it does not come forward */
    s32 run_timer;                   /* 0x1B0: until it can be frightened again */
    u8 field_0x1b4[0xc];             /* 0x1B4 */
    Vec speed;                       /* 0x1C0 */
    cCtrl* ctrl12;                   /* 0x1D0 */
    cCtrl* ctrl11;                   /* 0x1D4 */
    s32 field_0x1d8;                 /* 0x1D8 */
};

class cEm28 : public cEm {
public:
    EM28_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
