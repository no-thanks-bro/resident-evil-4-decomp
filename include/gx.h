#ifndef GX_H
#define GX_H

#include "types.h"

struct _GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

enum _GXFogType {
    GX_FOG_NONE = 0,
    GX_FOG_LIN = 2,
    GX_FOG_EXP = 4,
    GX_FOG_EXP2 = 5,
    GX_FOG_REVEXP = 6,
    GX_FOG_REVEXP2 = 7
};

struct OSFontHeader {
    u8 field_0x00[0x10];             /* 0x00 */
    u16 field_0x10;                  /* 0x10 ? */
    u16 field_0x12;                  /* 0x12 ? */
    u8 field_0x14[0x4];              /* 0x14 */
    u16 field_0x18;                  /* 0x18 ? */
    u8 field_0x1a[0x4];              /* 0x1A */
    u16 field_0x1e;                  /* 0x1E ? */
    u16 field_0x20;                  /* 0x20 ? */
    u8 field_0x22[0x2];              /* 0x22 */
    /* size 0x24 or more */
};

struct OSModuleHeader; /* ps2os.h */

/* A light, as the game sets it up */
struct _GXLightObj {
    f32 pos[3];
    f32 color[3]; /* 0x0C */
    u8 field_0x18[4];
    f32 a0; /* 0x1C: the cone */
    f32 a1;
    f32 a2;
    f32 k0; /* 0x28: the distance */
    f32 k1;
    f32 k2;
    f32 dir[3]; /* 0x34 */
};

struct _GXTexObj {
};

struct _GXTlutObj {
    u32 dummy[3];
};

#endif
