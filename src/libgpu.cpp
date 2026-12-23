#include "libgpu.h"
#include "include_asm.h"

#define OT_END 0xFFFFFFFF

void drawPolyG3(void* data);
void drawPolyG4(void* data);
static void drawPolyF3(void* data);
static void drawPolyF4(void* data);
static void drawTile(void* data);
void drawLineG2(void* data);
void drawLineG3(void* data);
void drawLineG4(void* data);
static void drawLineF2(void* data);
static void drawLineF3(void* data);
static void drawLineF4(void* data);

static void (*drawFunc[])(void*) = {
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
            drawFunc[prim[1] & 0x1F](prim);
        }
        ot = (u32*)*ot;
    }
}

INCLUDE_ASM(drawPolyG3__FPv);

INCLUDE_ASM(drawPolyG4__FPv);

/* The kinds with one colour are drawn as the kind with a colour for each point. */
static void drawPolyF3(void* data)
{
    POLY_F3*& p = (POLY_F3*&)data;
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
    drawPolyG3(&q);
}

static void drawPolyF4(void* data)
{
    POLY_F4*& p = (POLY_F4*&)data;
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
    drawPolyG4(&q);
}

static void drawTile(void* data)
{
    TILE*& p = (TILE*&)data;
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
        drawPolyG4(&q);
    }
}

INCLUDE_ASM(drawLineG2__FPv);

INCLUDE_ASM(drawLineG3__FPv);

INCLUDE_ASM(drawLineG4__FPv);

static void drawLineF2(void* data)
{
    LINE_F2*& p = (LINE_F2*&)data;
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
    drawLineG2(&q);
}

static void drawLineF3(void* data)
{
    POLY_F3*& p = (POLY_F3*&)data;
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
    drawLineG3(&q);
}

static void drawLineF4(void* data)
{
    POLY_F4*& p = (POLY_F4*&)data;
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
    drawLineG4(&q);
}
