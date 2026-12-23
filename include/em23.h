#ifndef EM23_H
#define EM23_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cCtrl;
class cModelInfo;

/* What em23, the crow, has in addition to every enemy. */
struct EM23_WORK {
    u32 flag;                        /* 0x0 */
    s32 timer;                       /* 0x4 */
    s32 turn_timer;                  /* 0x8 */
    u32 turn_type;                   /* 0xC: 1 = it turns slowly */
    float goal;                      /* 0x10: the angle it takes off to; while it falls the height of the last frame */
    u8 field_0x14[0xc];              /* 0x14 */
    Vec speed;                       /* 0x20 */
    s32 field_0x30;                  /* 0x30 */
    s32 field_0x34;                  /* 0x34 */
    u8 field_0x38[0x14];             /* 0x38 */
    float field_0x4c;                /* 0x4C */
    u8 field_0x50[0x30];             /* 0x50 */
    cEm* target;                     /* 0x80: what it flies to */
    float turn;                      /* 0x84: for each frame while it falls */
    float dir;                       /* 0x88: the angle it falls to */
    float height;                    /* 0x8C: how far above the player it flies */
    s32 wall_timer;                  /* 0x90: it was pushed back a moment ago */
    s32 wait_timer;                  /* 0x94 */
    u8 wing_type;                    /* 0x98: 0 = the open wings, 1 = the closed ones */
    cCtrl* ctrl12;                   /* 0x9C */
    cCtrl* ctrl11;                   /* 0xA0 */
    cModelInfo* wing;                /* 0xA4 */
};

class cEm23 : public cEm {
public:
    EM23_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
