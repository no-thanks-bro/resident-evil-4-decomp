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

/* The font in the memory of the GameCube */
struct OSFontHeader {
    u8 field_0x00[0x10];             /* 0x00 */
    u16 cellWidth;                   /* 0x10 */
    u16 cellHeight;                  /* 0x12 */
    u32 sheetSize;                   /* 0x14 */
    u16 sheetFormat;                 /* 0x18 */
    u16 sheetColumn;                 /* 0x1A */
    u16 sheetRow;                    /* 0x1C */
    u16 sheetWidth;                  /* 0x1E */
    u16 sheetHeight;                 /* 0x20 */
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
    u32 dummy[16];
};

struct _GXTlutObj {
    u32 dummy[3];
};

/* The colour channels */
enum _GXChannelID {
    GX_COLOR0,
    GX_COLOR1,
    GX_ALPHA0,
    GX_ALPHA1,
    GX_COLOR0A0,
    GX_COLOR1A1,
    GX_COLOR_ZERO,
    GX_ALPHA_BUMP,
    GX_ALPHA_BUMPN,
    GX_COLOR_NULL = 0xFF
};

#endif
