#ifndef PS2GLOBAL_H
#define PS2GLOBAL_H

#include "types.h"
#include "gx.h"
#include "ps2_dealtim2.h"

/* A picture of a texture file */
struct PS2TEXIMAGE {
    u8 field_0x00[0x30];
};

struct PS2TEXFILE {
    u32 field_0x00;
    u32 field_0x04;
    PS2TEXIMAGE* image; /* 0x8 */
};

/* A light in the form that the vector unit takes */
struct PS2LIGHT {
    f32 pos[3];
    f32 a0; /* 0x0C */
    f32 color[3];
    int on; /* 0x1C */
    f32 dir[3];
    f32 a1; /* 0x2C */
    f32 k2;
    f32 k1;
    f32 k0;
    f32 a2;
} __attribute__((aligned(16)));

/* A colour channel */
struct PS2CHAN {
    u32 id;
    u32 amb_src;
    u32 mat_src;
    _GXColor amb; /* 0x0C */
    _GXColor mat; /* 0x10 */
};

/* The state of the graphics hardware */
class PS2GLOBAL : public PS2SET {
public:
    PS2GLOBAL();
    ~PS2GLOBAL();

    f32 proj[4][4]; /* 0x1B0 */
    u8 field_0x1f0[0x40];
    f32 view_proj[4][4]; /* 0x230 */
    u8 field_0x270; /* 0x270: which of the two buffers for the next model */
    u8 field_0x271; /* 0x271: the same for the next highlight */
    u8 field_0x272[0xE];
    u32 light_mask; /* 0x280 */
    u32 light_flip; /* 0x284: which of the two places for the lights */
    u8 field_0x288[0x8];
    PS2LIGHT light[8]; /* 0x290 */
    PS2CHAN chan[2];   /* 0x490 */
    u32 field_0x4b8;
    u32 num_chans; /* 0x4BC */
};

extern PS2GLOBAL ps2gl;
extern f32 g_zmin; /* the depth of the nearest and of the farthest point in the buffer */
extern f32 g_zmax;

extern "C" {
PS2TEXIMAGE* PS2TEXGet(PS2TEXFILE* file, u32 no);
void MIXQuit();
void SEQQuit();
void SYNQuit();
}

#endif
