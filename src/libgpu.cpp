#include "libgpu.h"
#include "ps2otw.h"
#include "vec.h"
#include "vu0packet.h"

#define OT_END 0xFFFFFFFF

enum GS_PRIM { PRIM_LINE = 1, PRIM_LINE_STRIP, PRIM_TRI, PRIM_TRI_STRIP };

#define GIF_PRIM(prim) ((u64)1 << 46 | (u64)(prim) << 47 | (u64)1 << 60)

static void drawPolyG3(u32 data);
static void drawPolyG4(u32 data);
static void drawPolyF3(u32 data);
static void drawPolyF4(u32 data);
static void drawTile(u32 data);
static void drawLineG2(u32 data);
static void drawLineG3(u32 data);
static void drawLineG4(u32 data);
static void drawLineF2(u32 data);
static void drawLineF3(u32 data);
static void drawLineF4(u32 data);

static void (*drawFunc[])(u32) = {
    drawPolyG3,
    drawPolyG4,
    drawPolyF3,
    drawPolyF4,
    drawTile,
    drawLineG2,
    drawLineG3,
    drawLineG4,
    drawLineF2,
    drawLineF3,
    drawLineF4,
};

void AddPrim(u32* ot, u32* prim)
{
    *prim = *ot;
    *ot = (u32)prim;
}

void DelPrim(u32* ot, u32* prim)
{
    u32* start = ot;

    while (*ot != OT_END) {
        if ((u32*)*ot > start && (u32*)*ot == prim) {
            *ot = *prim;
            return;
        }
        ot = (u32*)*ot;
    }
}

/* An empty table: each entry points to the one before it. */
void ClearOTagR(u32* ot, int num)
{
    *ot = OT_END;
    for (int i = 0; i < num - 1; i++) {
        ot[1] = (u32)ot & 0x7FFFFFFF;
        ot++;
    }
}

void DrawOTag(u32* ot)
{
    u32* end = ot - 4;
    u32* start = ot;

    while (*ot != OT_END) {
        u32* prim = (u32*)*ot;
        if (prim > start || prim < end) {
            drawFunc[prim[1] & 0x1F](*ot);
        }
        ot = (u32*)*ot;
    }
}

/* The packet is drawn at once. In some kinds x also stands in the place of y. */
static void drawPolyG3(u32 data)
{
    POLY_G3* p = (POLY_G3*)data;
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
        int v[4];
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr,
                (u64)(color[i].r * 0x80 / 256) | (u64)(color[i].g * 0x80 / 256) << 8 | (u64)(color[i].b * 0x80 / 256) << 16 |
                    (u64)0x80 << 24 | (u64)0x3F800000 << 32,
                1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64 num = size;
    u64* tag = gif;
    AddQuad(tag, (u64)((size - 1) | 0x8000) | GIF_PRIM(PRIM_TRI), 0xE);
    tag = dma;
    AddTag(tag, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
}

static void drawPolyG4(u32 data)
{
    POLY_G4* p = (POLY_G4*)data;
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
        int v[4];
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr,
                (u64)(color[i].r * 0x80 / 256) | (u64)(color[i].g * 0x80 / 256) << 8 | (u64)(color[i].b * 0x80 / 256) << 16 |
                    (u64)0x80 << 24 | (u64)0x3F800000 << 32,
                1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64 num = size;
    u64* tag = gif;
    AddQuad(tag, (u64)((size - 1) | 0x8000) | GIF_PRIM(PRIM_TRI_STRIP), 0xE);
    tag = dma;
    AddTag(tag, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
}

/* The kinds with one colour are drawn as the kind with a colour for each point. */
static void drawPolyF3(u32 data)
{
    POLY_F3* p = (POLY_F3*)data;
    POLY_G3 q;

    q.x0 = p->x0;
    q.y0 = p->y0;
    q.z0 = p->z0;
    q.x1 = p->x1;
    q.y1 = p->y1;
    q.z1 = p->z1;
    q.x2 = p->x2;
    q.y2 = p->y2;
    q.z2 = p->z2;
    q.r0 = q.r1 = q.r2 = p->r0;
    q.g0 = q.g1 = q.g2 = p->g0;
    q.b0 = q.b1 = q.b2 = p->b0;
    q.a0 = q.a1 = q.a2 = p->a0;
    drawPolyG3((u32)&q);
}

static void drawPolyF4(u32 data)
{
    POLY_F4* p = (POLY_F4*)data;
    POLY_G4 q;

    q.x0 = p->x0;
    q.y0 = p->y0;
    q.z0 = p->z0;
    q.x1 = p->x1;
    q.y1 = p->y1;
    q.z1 = p->z1;
    q.x2 = p->x2;
    q.y2 = p->y2;
    q.z2 = p->z2;
    q.x3 = p->x3;
    q.y3 = p->y3;
    q.z3 = p->z3;
    q.r0 = q.r1 = q.r2 = q.r3 = p->r0;
    q.g0 = q.g1 = q.g2 = q.g3 = p->g0;
    q.b0 = q.b1 = q.b2 = q.b3 = p->b0;
    q.a0 = q.a1 = q.a2 = q.a3 = p->a0;
    drawPolyG4((u32)&q);
}

static void drawTile(u32 data)
{
    TILE* p = (TILE*)data;
    POLY_G4 q;

    if (p->w > 0 && p->h > 0) {
        q.x0 = q.x2 = p->x0;
        q.x1 = q.x3 = p->x0 + p->w;
        q.y0 = q.y1 = p->y0;
        q.y2 = q.y3 = p->y0 + p->h;
        q.z0 = q.z1 = q.z2 = q.z3 = p->z0;
        q.r0 = q.r1 = q.r2 = q.r3 = p->r0;
        q.g0 = q.g1 = q.g2 = q.g3 = p->g0;
        q.b0 = q.b1 = q.b2 = q.b3 = p->b0;
        q.a0 = q.a1 = q.a2 = q.a3 = p->a0;
        drawPolyG4((u32)&q);
    }
}

static void drawLineG2(u32 data)
{
    LINE_G2* p = (LINE_G2*)data;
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
        int v[4];
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr,
                (u64)(color[i].r * 0x80 / 256) | (u64)(color[i].g * 0x80 / 256) << 8 | (u64)(color[i].b * 0x80 / 256) << 16 |
                    (u64)0x80 << 24 | (u64)0x3F800000 << 32,
                1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64 num = size;
    u64* tag = gif;
    AddQuad(tag, (u64)((size - 1) | 0x8000) | GIF_PRIM(PRIM_LINE), 0xE);
    tag = dma;
    AddTag(tag, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
}

static void drawLineG3(u32 data)
{
    POLY_G3* p = (POLY_G3*)data;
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
        int v[4];
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr,
                (u64)(color[i].r * 0x80 / 256) | (u64)(color[i].g * 0x80 / 256) << 8 | (u64)(color[i].b * 0x80 / 256) << 16 |
                    (u64)0x80 << 24 | (u64)0x3F800000 << 32,
                1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64 num = size;
    u64* tag = gif;
    AddQuad(tag, (u64)((size - 1) | 0x8000) | GIF_PRIM(PRIM_LINE_STRIP), 0xE);
    tag = dma;
    AddTag(tag, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
}

static void drawLineG4(u32 data)
{
    POLY_G4* p = (POLY_G4*)data;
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
        int v[4];
        v[0] = (u32)(pos[i].x + ox) << 4;
        v[1] = (u32)(pos[i].y + oy) << 4;
        v[2] = far - ((u32)pos[i].z << 4);
        PutQuad(otw.vif1_ptr,
                (u64)(color[i].r * 0x80 / 256) | (u64)(color[i].g * 0x80 / 256) << 8 | (u64)(color[i].b * 0x80 / 256) << 16 |
                    (u64)0x80 << 24 | (u64)0x3F800000 << 32,
                1);
        PutQuad(otw.vif1_ptr, (u64)(u16)v[0] | (u64)(u16)v[1] << 16 | (u64)v[2] << 32, 5);
    }

    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64 num = size;
    u64* tag = gif;
    AddQuad(tag, (u64)((size - 1) | 0x8000) | GIF_PRIM(PRIM_LINE_STRIP), 0xE);
    tag = dma;
    AddTag(tag, num | 0x10000000, 0x10000000, size | 0x50000000);
    otw.Close();
}

static void drawLineF2(u32 data)
{
    LINE_F2* p = (LINE_F2*)data;
    LINE_G2 q;

    q.x0 = p->x0;
    q.y0 = p->y0;
    q.z0 = p->z0;
    q.x1 = p->x1;
    q.y1 = p->y1;
    q.z1 = p->z1;
    q.r0 = q.r1 = p->r0;
    q.g0 = q.g1 = p->g0;
    q.b0 = q.b1 = p->b0;
    q.a0 = q.a1 = p->a0;
    drawLineG2((u32)&q);
}

static void drawLineF3(u32 data)
{
    POLY_F3* p = (POLY_F3*)data;
    POLY_G3 q;

    q.x0 = p->x0;
    q.y0 = p->y0;
    q.z0 = p->z0;
    q.x1 = p->x1;
    q.y1 = p->y1;
    q.z1 = p->z1;
    q.x2 = p->x2;
    q.y2 = p->y2;
    q.z2 = p->z2;
    q.r0 = q.r1 = q.r2 = p->r0;
    q.g0 = q.g1 = q.g2 = p->g0;
    q.b0 = q.b1 = q.b2 = p->b0;
    q.a0 = q.a1 = q.a2 = p->a0;
    drawLineG3((u32)&q);
}

static void drawLineF4(u32 data)
{
    POLY_F4* p = (POLY_F4*)data;
    POLY_G4 q;

    q.x0 = p->x0;
    q.y0 = p->y0;
    q.z0 = p->z0;
    q.x1 = p->x1;
    q.y1 = p->y1;
    q.z1 = p->z1;
    q.x2 = p->x2;
    q.y2 = p->y2;
    q.z2 = p->z2;
    q.x3 = p->x3;
    q.y3 = p->y3;
    q.z3 = p->z3;
    q.r0 = q.r1 = q.r2 = q.r3 = p->r0;
    q.g0 = q.g1 = q.g2 = q.g3 = p->g0;
    q.b0 = q.b1 = q.b2 = q.b3 = p->b0;
    q.a0 = q.a1 = q.a2 = q.a3 = p->a0;
    drawLineG4((u32)&q);
}
