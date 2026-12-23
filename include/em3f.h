#ifndef EM3F_H
#define EM3F_H

#include "types.h"
#include "em.h"

struct EM3F_WORK {
    u32 flag;                        /* 0x00 */
    u8 field_0x04[0x9C];             /* 0x04 */
    s16 mode;                        /* 0xA0: what it does */
    u8 field_0xa2[0x4];              /* 0xA2 */
    s16 field_0xa6;                  /* 0xA6 */
    u8 field_0xa8[0x8];              /* 0xA8 */
    u8 est_id;                       /* 0xB0: its effects */
    u8 est_del_id;                   /* 0xB1: the effects that are deleted again */
    u8 field_0xb2[0x3];              /* 0xB2 */
    u8 obj_damage;                   /* 0xB5: a cObj41 was hit */
    u8 pl_hit;                       /* 0xB6: the player was hit in this blow */
    u8 field_0xb7;                   /* 0xB7 */
};

class cEm3f : public cEm {
public:
    EM3F_WORK wk;                    /* 0x4D0 */
};

#endif
