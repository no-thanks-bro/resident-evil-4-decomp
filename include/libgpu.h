#ifndef LIBGPU_H
#define LIBGPU_H

#include "types.h"
#include "gx.h"

/* Ordering tables: lists of addresses, the end is 0xFFFFFFFF */

void AddPrim(u32* ot, u32* prim);
void DelPrim(u32* ot, u32* prim);
void ClearOTagR(u32* ot, int num);
void DrawOTag(u32* ot);

enum PRIM_CODE {
    CODE_POLY_G3,
    CODE_POLY_G4,
    CODE_POLY_F3,
    CODE_POLY_F4,
    CODE_TILE,
    CODE_LINE_G2,
    CODE_LINE_G3, /* as POLY_G3 */
    CODE_LINE_G4, /* as POLY_G4 */
    CODE_LINE_F2,
    CODE_LINE_F3, /* as POLY_F3 */
    CODE_LINE_F4  /* as POLY_F4 */
};

/* Lines and faces over the picture, in a colour of their own for each point (G) or in one (F); tag[0] is the next one of
   the list, tag[1] & 0x1F the kind (PRIM_CODE). */
struct POLY_F3 {
    u32 tag[2];
    u8 r0, g0, b0, a0; /* 0x08 */
    s16 x0, y0;         /* 0x0C */
    s16 x1, y1;
    s16 x2, y2;
    s16 z0, z1, z2;     /* 0x18 */
};

struct POLY_G3 {
    u32 tag[2];
    u8 r0, g0, b0, a0; /* 0x08 */
    u8 r1, g1, b1, a1;
    u8 r2, g2, b2, a2;
    s16 x0, y0;         /* 0x14 */
    s16 x1, y1;
    s16 x2, y2;
    s16 z0, z1, z2;     /* 0x20 */
    u8 field_0x26[0xE]; /* size not certain */
};

struct POLY_F4 {
    u32 tag[2];
    u8 r0, g0, b0, a0; /* 0x08 */
    s16 x0, y0;         /* 0x0C */
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
    s16 z0, z1, z2, z3; /* 0x1C */
};

struct POLY_G4 {
    u32 tag[2];
    u8 r0, g0, b0, a0; /* 0x08 */
    u8 r1, g1, b1, a1;
    u8 r2, g2, b2, a2;
    u8 r3, g3, b3, a3;
    s16 x0, y0;         /* 0x18 */
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
    s16 z0, z1, z2, z3; /* 0x28 */
    u32 field_0x30;     /* size not certain */
};

struct TILE {
    u32 tag[2];
    u8 r0, g0, b0, a0; /* 0x08 */
    s16 x0, y0;         /* 0x0C */
    s16 w, h;
    s16 z0;             /* 0x14 */
};

struct LINE_F2 {
    u32 tag[2];
    u8 r0, g0, b0, a0; /* 0x08 */
    s16 x0, y0;         /* 0x0C */
    s16 x1, y1;
    s16 z0, z1;         /* 0x14 */
};

struct LINE_G2 {
    u32 tag[2];
    u8 r0, g0, b0, a0; /* 0x08 */
    u8 r1, g1, b1, a1;
    s16 x0, y0;         /* 0x10 */
    s16 x1, y1;
    s16 z0, z1;         /* 0x18 */
};

#endif
