#ifndef EM3B_H
#define EM3B_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cEm10;

struct EM3B_WORK {
    u32 flag;                        /* 0x0 */
    s32 timer;                       /* 0x4 */
    u8 field_0x8[0x8];               /* 0x8 */
    YARARE_INFO yarare;              /* 0x10: the other parts of the body that can be hit */
    u8 field_0x50[0x294];            /* 0x50 */
    s32 voice_timer;                 /* 0x2E4 */
    s32 fire_timer;                  /* 0x2E8: it burns */
    u8 core_kind;                    /* 0x2EC: of its fire effects */
    u32 se;                          /* 0x2F0 */
    u32 se2;                         /* 0x2F4 */
    cEm10* rider;                    /* 0x2F8: who sits on it */
    /* size 0x2FC or more */
};

/* The walking statue. */
class cEm3b : public cEm {
public:
    EM3B_WORK wk;                    /* 0x4D0 */

    virtual void move();
    virtual int ckFire();
};

#endif
