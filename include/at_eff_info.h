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
    s32 field_0x00;                  /* 0x00 ? */
    s32 field_0x04;                  /* 0x04 ? */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    s32 field_0x1c;                  /* 0x1C */
    s32 field_0x20;                  /* 0x20 */
    s32 field_0x24;                  /* 0x24 */
    s32 field_0x28;                  /* 0x28 */
    s32 field_0x2c;                  /* 0x2C ? */
    s32 field_0x30;                  /* 0x30 ? */
    s32 field_0x34;                  /* 0x34 ? */
    s32 field_0x38;                  /* 0x38 ? */
    s32 field_0x3c;                  /* 0x3C */
    s32 field_0x40;                  /* 0x40 */
    /* size 0x44 */

    int getWepEff(u8, u32&, u32&) const;
};

#endif
