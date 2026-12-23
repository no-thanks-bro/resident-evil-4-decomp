/* Rain in front of the camera. */
#include "filter06.h"
#include "camera.h"
#include "esp_sub.h"
#include "global.h"
#include "libgraph.h"
#include "main_mem.h"
#include "main_sub.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "rnd.h"
#include "vu0math.h"
#include "vu0packet.h"

#define PARTICLE_MAX 2048
#define AREA_SIZE 5000.0f

struct FILTER06::FIL06FREE {
    Vec move;              /* 0x00: of every drop in a frame */
    cParticle06* particle; /* 0x10 */
    u32 num;               /* 0x14 */
    u8 r;                  /* 0x18: the colour to reach */
    u8 g;
    u8 b;
    u8 a;
    _GXColor color;        /* 0x1C: the colour now */
    float now_r;             /* 0x20 */
    float now_g;             /* 0x24 */
    float now_b;             /* 0x28 */
    float now_a;             /* 0x2C */
    float speed;             /* 0x30: how fast the alpha changes */
    float length;            /* 0x34: of a drop, in frames of its movement */
    u8 alpha_min;          /* 0x38 */
};

Vec cam_vec_LR;

/* Puts a drop anywhere around the camera. */
void cParticle06::init(u32 no)
{
    pos = pG->camera.pos;
    pos.x += fRand1_1() * 50000.0f + no * 500.0f;
    pos.y += fRand1_1() * 50000.0f + no * 500.0f;
    pos.z += fRand1_1() * 50000.0f + no * 500.0f;
    alpha = 0x80;
    alpha_now = 0;
}

/* Moves the drop on. One that leaves the cube in front of the camera comes in again at the other side. */
void cParticle06::move()
{
    FILTER06::FIL06FREE* free = (FILTER06::FIL06FREE*)g_filter.get(FILTER_NO_06)->work;
    Vec diff;
    Vec dir;
    Vec back;
    float dist;
    float near;
    int n;

    PSVECAdd(&pos, &speed, &pos);

    PSVECSubtract(&pos, &pG->camera.pos, &diff);
    dist = PSVECDotProduct(&diff, &cam_vec_LR);
    if (dist >= 0.0f) {
        n = (dist + AREA_SIZE / 2) / AREA_SIZE;
    } else {
        n = (dist - AREA_SIZE / 2) / AREA_SIZE;
    }
    if (n) {
        PSVECScale(&cam_vec_LR, &dir, -(n * AREA_SIZE));
        PSVECAdd(&pos, &dir, &pos);
    }

    VECNormalize(&pG->camera.up, &dir);
    PSVECSubtract(&pos, &pG->camera.pos, &diff);
    dist = PSVECDotProduct(&diff, &dir);
    if (dist >= 0.0f) {
        n = (dist + AREA_SIZE / 2) / AREA_SIZE;
    } else {
        n = (dist - AREA_SIZE / 2) / AREA_SIZE;
    }
    if (n) {
        PSVECScale(&dir, &back, -(n * AREA_SIZE));
        PSVECAdd(&pos, &back, &pos);
    }

    PSVECSubtract(&pG->camera.target, &pG->camera.pos, &dir);
    VECNormalize(&dir, &dir);
    PSVECSubtract(&pos, &pG->camera.pos, &diff);
    dist = PSVECDotProduct(&diff, &dir);
    if (dist >= 0.0f) {
        n = dist / AREA_SIZE;
    } else {
        n = -1 - (int)(-dist / AREA_SIZE);
    }
    if (n) {
        PSVECScale(&dir, &back, -(n * AREA_SIZE));
        PSVECAdd(&pos, &back, &pos);
        PSVECSubtract(&pos, &pG->camera.pos, &diff);
        dist = PSVECDotProduct(&diff, &dir);
    }

    near = 255.0f / (dist / 800.0f);
    if (near > 255.0f) {
        near = 255.0f;
    }
    alpha_now = alpha * (u8)near / 256;
    alpha_now = (u32)(alpha_now * free->color.a) / 256;
    if (alpha_now < free->alpha_min) {
        alpha_now = free->alpha_min;
    }
}

void FILTER06::Init()
{
    FIL06FREE* free = (FIL06FREE*)work;

    free->particle = NULL;
    free->num = 0;
    free->move.x = 0.0f;
    free->move.y = 0.0f;
    free->move.z = 0.0f;
    free->r = 0;
    free->g = 0;
    free->b = 0;
    free->a = 0;
    free->color.r = 0;
    free->color.g = 0;
    free->color.b = 0;
    free->color.a = 0;
    free->now_r = 0.0f;
    free->now_g = 0.0f;
    free->now_b = 0.0f;
    free->now_a = 0.0f;
    free->speed = 0.0f;
    free->length = 0.0f;
    free->alpha_min = 0;
}

void FILTER06::Trans()
{
    if (STA_CK(STATUS_FLAG_26)) {
        return;
    }
    if (!use_blur || !Render_checkBlurPermission()) {
        return;
    }

    FIL06FREE* free = (FIL06FREE*)work;
    if (free->num == 0) {
        return;
    }

    PSVECSubtract(&pG->camera.target, &pG->camera.pos, &cam_vec_LR);
    PSVECCrossProduct(&cam_vec_LR, &pG->camera.up, &cam_vec_LR);
    VECNormalize(&cam_vec_LR, &cam_vec_LR);

    if (!SPF_CK(STOP_FLAG_04)) {
        for (u32 i = 0; i < free->num; i++) {
            free->particle[i].move();
        }
        free->now_r = free->r;
        free->now_g = free->g;
        free->now_b = free->b;
        free->now_a += (free->a - free->now_a) * free->speed;
        free->color.r = free->now_r;
        free->color.g = free->now_g;
        free->color.b = free->now_b;
        free->color.a = free->now_a;
    }

    OTW otw;
    otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 7);
}

void FILTER06::Draw()
{
    OTW otw;
    FIL06FREE* free = (FIL06FREE*)work;

    CameraCurrentProjection();
    otw.Open();
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    if (!rain_render(&otw, free)) {
        return;
    }
    gif_end(&otw);
    dma_end(&otw);
    otw.Close();
}

void FILTER06::Render(void*)
{
    g_filter.get(FILTER_NO_06)->Draw();
}

/* A line for each drop, brighter at its lower end. Is there anything to see? */
int FILTER06::rain_render(OTW* otw, FIL06FREE* free)
{
    Vec line[2];
    int screen[2][4];
    _GXColor from;
    _GXColor to;
    int count = 0;

    line[0].w = line[1].w = 1.0f;
    from.r = free->color.r >> 2;
    from.g = free->color.g >> 2;
    from.b = free->color.b >> 2;
    to.r = free->color.r;
    to.g = free->color.g;
    to.b = free->color.b;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(1, 1, 0, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);

    cParticle06* p = free->particle;
    float length = free->length;
    for (u32 i = 0; i < free->num; i++, p++) {
        from.a = p->alpha_now >> 2;
        to.a = p->alpha_now;
        line[0].x = p->pos.x;
        line[0].y = p->pos.y;
        line[0].z = p->pos.z;
        line[1].x = p->pos.x + p->speed.x * length;
        line[1].y = p->pos.y + p->speed.y * length;
        line[1].z = p->pos.z + p->speed.z * length;
        if (EspCalcVertex2D(screen, line, &pG->camera.view, 2)) {
            count++;
            PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(from.r, from.g, from.b, from.a, 0x3F800000), SCE_GS_RGBAQ);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((u16)screen[0][0], (u16)screen[0][1], screen[0][2]), SCE_GS_XYZ2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(to.r, to.g, to.b, to.a, 0x3F800000), SCE_GS_RGBAQ);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((u16)screen[1][0], (u16)screen[1][1], screen[1][2]), SCE_GS_XYZ2);
        }
    }
    return count > 0;
}

void Filter06SetParam(int num, u8 r, u8 g, u8 b, u8 a, float speed, float alpha, tagVEC& move, tagVEC& random, float length,
                      u8 alpha_min)
{
    FILTER06::FIL06FREE* free = (FILTER06::FIL06FREE*)g_filter.get(FILTER_NO_06)->work;

    free->num = num;
    if (free->num > PARTICLE_MAX) {
        free->num = PARTICLE_MAX;
    }
    if (free->particle == NULL) {
        free->particle = (cParticle06*)mem_alloc(PARTICLE_MAX * sizeof(cParticle06), NULL, 0, true, 13, 16);
        if (free->particle == NULL) {
            free->num = 0;
            return;
        }
    }
    for (u32 i = 0; i < free->num; i++) {
        free->particle[i].init(i);
        free->particle[i].speed.x = move.x;
        free->particle[i].speed.y = move.y;
        free->particle[i].speed.z = move.z;
        free->particle[i].speed.w = 1.0f;
        free->particle[i].speed.x += random.x * fRand1_1();
        free->particle[i].speed.y += random.y * fRand1_1();
        free->particle[i].speed.z += random.z * fRand1_1();
        free->particle[i].speed.w = 1.0f;
    }
    free->r = r;
    free->g = g;
    free->b = b;
    free->a = a;
    free->now_a = alpha;
    free->speed = speed;
    free->move.x = move.x;
    free->move.y = move.y;
    free->move.z = move.z;
    free->move.w = 1.0f;
    free->length = length;
    free->alpha_min = alpha_min;
}
