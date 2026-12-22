#ifndef GX_H
#define GX_H

#include "types.h"

struct _GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

enum _GXFogType { _GXFogType_0 };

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

struct OSModuleHeader {
    u8 field_0x00[0x20];             /* 0x00 */
    s32 field_0x20;                  /* 0x20 ? */
    u8 field_0x24[0x10];             /* 0x24 */
    s32 field_0x34;                  /* 0x34 */
    s32 field_0x38;                  /* 0x38 ? */
    /* size 0x3C or more */
};

struct _GXTexObj {
};

struct _GXTlutObj {
};

#endif
