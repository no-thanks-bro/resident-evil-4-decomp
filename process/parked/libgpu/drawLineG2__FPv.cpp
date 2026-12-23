/* drawPolyG3, drawPolyG4, drawLineG2, drawLineG3, drawLineG4 (main:0x221808, 0x221bc8, 0x222230, 0x222598, 0x222958): one form, best 94.95% [order]
   (G2). All instructions are there. Two things are left, the same in all five:
   - the constant 0x3F80000080000000 (alpha and q) is made in front of the loads of the colours and lies in $a2, ours behind them;
   - the last AddQuad and AddTag use the stack slot 0x20($sp) of the other packet writes, ours that of v.
   Settled: the reference cast of data; the packet writes directly in the function, right in front of pos and color; ox, oy, far as
   variables from the top; v aligned to 16 in the loop; the colours through color[i], not through a pointer.
   Tried for the constant: inline functions with four orders of parameters, alpha and q as variables. v outside of the loop is worse. */
#include "libgpu.h"
#include "ps2otw.h"
#include "vec.h"
#include "vu0packet.h"

enum GS_PRIM { PRIM_LINE = 1, PRIM_LINE_STRIP, PRIM_TRI, PRIM_TRI_STRIP };

#define GIF_PRIM(prim) ((u64)1 << 46 | (u64)(prim) << 47 | (u64)1 << 60)

inline void SetRegisters(OTW& otw)
{
    PutQuad(otw.vif1_ptr, 0x8000000064, 0x42);
    PutQuad(otw.vif1_ptr, 0x5001D, 0x47);
    PutQuad(otw.vif1_ptr, 0x310000E0, 0x4E);
    PutQuad(otw.vif1_ptr, 0xFF00000000080070, 0x4C);
}

inline void ClosePacket(OTW& otw, u64* dma, u64* gif, u64 tag)
{
    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64 num = size;
    AddQuad(gif, (u64)((size - 1) | 0x8000) | tag, 0xE);
    AddTag(dma, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
}

static void drawPolyG3(void* data)
{
    POLY_G3*& p = (POLY_G3*&)data;
    OTW otw;

    float ox = 1792.0f;
    float oy = 1824.0f;
    int far = 0xFFFFFF;

    otw.Open();
    u64* dma = (u64*)otw.vif1_ptr;
    u64* gif = dma + 2;
    otw.vif1_ptr = (u128*)(dma + 4);
    PutQuad(otw.vif1_ptr, 0x8000000064, 0x42);
    PutQuad(otw.vif1_ptr, 0x5001D, 0x47);
    PutQuad(otw.vif1_ptr, 0x310000E0, 0x4E);
    PutQuad(otw.vif1_ptr, 0xFF00000000080070, 0x4C);
    Vec pos[3];
    _GXColor color[3];
    pos[0].x = p->x0;
    pos[0].y = p->x0;
    pos[0].z = p->z0;
    pos[1].x = p->x1;
    pos[1].y = p->x1;
    pos[1].z = p->z1;
    pos[2].x = p->x2;
    pos[2].y = p->x2;
    pos[2].z = p->z2;
    color[0].r = p->r0;
    color[0].g = p->g0;
    color[0].b = p->b0;
    color[0].a = 0;
    color[1].r = p->r1;
    color[1].g = p->g1;
    color[1].b = p->b1;
    color[1].a = 0;
    color[2].r = p->r2;
    color[2].g = p->g2;
    color[2].b = p->b2;
    color[2].a = 0;
    for (int i = 0; i < 3; i++) {
        int v[4] __attribute__((aligned(16)));
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr, (u64)color[i].r >> 1 | (u64)color[i].g >> 1 << 8 | (u64)color[i].b >> 1 << 16 | ((u64)0x80 << 24 | (u64)0x3F800000 << 32), 1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    ClosePacket(otw, dma, gif, GIF_PRIM(PRIM_TRI));
}

static void drawPolyG4(void* data)
{
    POLY_G4*& p = (POLY_G4*&)data;
    OTW otw;

    float ox = 1792.0f;
    float oy = 1824.0f;
    int far = 0xFFFFFF;

    otw.Open();
    u64* dma = (u64*)otw.vif1_ptr;
    u64* gif = dma + 2;
    otw.vif1_ptr = (u128*)(dma + 4);
    PutQuad(otw.vif1_ptr, 0x8000000064, 0x42);
    PutQuad(otw.vif1_ptr, 0x5001D, 0x47);
    PutQuad(otw.vif1_ptr, 0x310000E0, 0x4E);
    PutQuad(otw.vif1_ptr, 0xFF00000000080070, 0x4C);
    Vec pos[4];
    _GXColor color[4];
    pos[0].x = p->x0;
    pos[0].y = p->y0;
    pos[0].z = p->z0;
    pos[1].x = p->x1;
    pos[1].y = p->y1;
    pos[1].z = p->z1;
    pos[2].x = p->x2;
    pos[2].y = p->y2;
    pos[2].z = p->z2;
    pos[3].x = p->x3;
    pos[3].y = p->y3;
    pos[3].z = p->z3;
    color[0].r = p->r0;
    color[0].g = p->g0;
    color[0].b = p->b0;
    color[0].a = 0;
    color[1].r = p->r1;
    color[1].g = p->g1;
    color[1].b = p->b1;
    color[1].a = 0;
    color[2].r = p->r2;
    color[2].g = p->g2;
    color[2].b = p->b2;
    color[2].a = 0;
    color[3].r = p->r3;
    color[3].g = p->g3;
    color[3].b = p->b3;
    color[3].a = 0;
    for (int i = 0; i < 4; i++) {
        int v[4] __attribute__((aligned(16)));
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr, (u64)color[i].r >> 1 | (u64)color[i].g >> 1 << 8 | (u64)color[i].b >> 1 << 16 | ((u64)0x80 << 24 | (u64)0x3F800000 << 32), 1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    ClosePacket(otw, dma, gif, GIF_PRIM(PRIM_TRI_STRIP));
}

static void drawLineG2(void* data)
{
    LINE_G2*& p = (LINE_G2*&)data;
    OTW otw;

    float ox = 1792.0f;
    float oy = 1824.0f;
    int far = 0xFFFFFF;

    otw.Open();
    u64* dma = (u64*)otw.vif1_ptr;
    u64* gif = dma + 2;
    otw.vif1_ptr = (u128*)(dma + 4);
    PutQuad(otw.vif1_ptr, 0x8000000064, 0x42);
    PutQuad(otw.vif1_ptr, 0x5001D, 0x47);
    PutQuad(otw.vif1_ptr, 0x310000E0, 0x4E);
    PutQuad(otw.vif1_ptr, 0xFF00000000080070, 0x4C);
    Vec pos[2];
    _GXColor color[2];
    pos[0].x = p->x0;
    pos[0].y = p->x0;
    pos[0].z = p->z0;
    pos[1].x = p->x1;
    pos[1].y = p->x1;
    pos[1].z = p->z1;
    color[0].r = p->r0;
    color[0].g = p->g0;
    color[0].b = p->b0;
    color[0].a = 0;
    color[1].r = p->r1;
    color[1].g = p->g1;
    color[1].b = p->b1;
    color[1].a = 0;
    for (int i = 0; i < 2; i++) {
        int v[4] __attribute__((aligned(16)));
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr, (u64)color[i].r >> 1 | (u64)color[i].g >> 1 << 8 | (u64)color[i].b >> 1 << 16 | ((u64)0x80 << 24 | (u64)0x3F800000 << 32), 1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    ClosePacket(otw, dma, gif, GIF_PRIM(PRIM_LINE));
}

static void drawLineG3(void* data)
{
    POLY_G3*& p = (POLY_G3*&)data;
    OTW otw;

    float ox = 1792.0f;
    float oy = 1824.0f;
    int far = 0xFFFFFF;

    otw.Open();
    u64* dma = (u64*)otw.vif1_ptr;
    u64* gif = dma + 2;
    otw.vif1_ptr = (u128*)(dma + 4);
    PutQuad(otw.vif1_ptr, 0x8000000064, 0x42);
    PutQuad(otw.vif1_ptr, 0x5001D, 0x47);
    PutQuad(otw.vif1_ptr, 0x310000E0, 0x4E);
    PutQuad(otw.vif1_ptr, 0xFF00000000080070, 0x4C);
    Vec pos[3];
    _GXColor color[3];
    pos[0].x = p->x0;
    pos[0].y = p->x0;
    pos[0].z = p->z0;
    pos[1].x = p->x1;
    pos[1].y = p->x1;
    pos[1].z = p->z1;
    pos[2].x = p->x2;
    pos[2].y = p->x2;
    pos[2].z = p->z2;
    color[0].r = p->r0;
    color[0].g = p->g0;
    color[0].b = p->b0;
    color[0].a = 0;
    color[1].r = p->r1;
    color[1].g = p->g1;
    color[1].b = p->b1;
    color[1].a = 0;
    color[2].r = p->r2;
    color[2].g = p->g2;
    color[2].b = p->b2;
    color[2].a = 0;
    for (int i = 0; i < 3; i++) {
        int v[4] __attribute__((aligned(16)));
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr, (u64)color[i].r >> 1 | (u64)color[i].g >> 1 << 8 | (u64)color[i].b >> 1 << 16 | ((u64)0x80 << 24 | (u64)0x3F800000 << 32), 1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    ClosePacket(otw, dma, gif, GIF_PRIM(PRIM_LINE_STRIP));
}

static void drawLineG4(void* data)
{
    POLY_G4*& p = (POLY_G4*&)data;
    OTW otw;

    float ox = 1792.0f;
    float oy = 1824.0f;
    int far = 0xFFFFFF;

    otw.Open();
    u64* dma = (u64*)otw.vif1_ptr;
    u64* gif = dma + 2;
    otw.vif1_ptr = (u128*)(dma + 4);
    PutQuad(otw.vif1_ptr, 0x8000000064, 0x42);
    PutQuad(otw.vif1_ptr, 0x5001D, 0x47);
    PutQuad(otw.vif1_ptr, 0x310000E0, 0x4E);
    PutQuad(otw.vif1_ptr, 0xFF00000000080070, 0x4C);
    Vec pos[4];
    _GXColor color[4];
    pos[0].x = p->x0;
    pos[0].y = p->x0;
    pos[0].z = p->z0;
    pos[1].x = p->x1;
    pos[1].y = p->x1;
    pos[1].z = p->z1;
    pos[2].x = p->x2;
    pos[2].y = p->x2;
    pos[2].z = p->z2;
    pos[3].x = p->x3;
    pos[3].y = p->x3;
    pos[3].z = p->z3;
    color[0].r = p->r0;
    color[0].g = p->g0;
    color[0].b = p->b0;
    color[0].a = 0;
    color[1].r = p->r1;
    color[1].g = p->g1;
    color[1].b = p->b1;
    color[1].a = 0;
    color[2].r = p->r2;
    color[2].g = p->g2;
    color[2].b = p->b2;
    color[2].a = 0;
    color[3].r = p->r3;
    color[3].g = p->g3;
    color[3].b = p->b3;
    color[3].a = 0;
    for (int i = 0; i < 4; i++) {
        int v[4] __attribute__((aligned(16)));
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr, (u64)color[i].r >> 1 | (u64)color[i].g >> 1 << 8 | (u64)color[i].b >> 1 << 16 | ((u64)0x80 << 24 | (u64)0x3F800000 << 32), 1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    ClosePacket(otw, dma, gif, GIF_PRIM(PRIM_LINE_STRIP));
}
