#ifndef AT_EFF_INFO_H
#define AT_EFF_INFO_H

#include "types.h"

/* Files of effects */
enum {
    EST_COMMON = 0,
    EST_ROOM = 1,       /* the effects of the room */
    EST_SST = 0xD4,
    EST_CORE = 0xD5,
    EST_NONE = 0xD6
};

class AtEffInfo {
public:
    s32 flag;                        /* 0x00: 1 = a liquid, 2 = the laser sight stops at it */
    s32 splash_file;                 /* 0x04: a file and a number for EstSet(): when something falls into it */
    s32 splash_no;                   /* 0x08: 1 = no effect at all */
    s32 grenade_file;                /* 0x0C: when a grenade goes off */
    s32 grenade_no;                  /* 0x10 */
    s32 fire_file;                   /* 0x14: a fire grenade */
    s32 fire_no;                     /* 0x18 */
    s32 light_file;                  /* 0x1C: a light grenade, an egg */
    s32 light_no;                    /* 0x20 */
    s32 bullet_file;                 /* 0x24: a shot */
    s32 bullet_no;                   /* 0x28 */
    s32 field_0x2c;                  /* 0x2C ? */
    s32 field_0x30;                  /* 0x30 ? */
    s32 mine_file;                   /* 0x34: a mine, an arrow */
    s32 mine_no;                     /* 0x38 */
    s32 rocket_file;                 /* 0x3C: a rocket, an arrow with a bomb */
    s32 rocket_no;                   /* 0x40 */
    /* size 0x44 */

    int getWepEff(u8, u32&, u32&) const;
};

#endif
