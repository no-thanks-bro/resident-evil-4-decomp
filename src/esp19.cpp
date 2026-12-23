/* A line to a point, like the one of a laser sight. */
#include "esp19.h"
#include "camera.h"
#include "coord.h"
#include "esp_sub.h"
#include "global.h"
#include "new.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"
#include "vu0packet.h"

cEsp* Esp19_Create()
{
    return new cEsp19;
}

void cEsp19::move()
{
    if (CommonMove()) {
        radius = 1.0e8f;
        flag2 |= 2;
    }
}

int cEsp19::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP19_WORK* wk = &work;

    wk->end.x = tbl->prm_vec[0].x;
    wk->end.y = tbl->prm_vec[0].y;
    wk->end.z = tbl->prm_vec[0].z;
    if (tbl->prm_vec[1].x == 0.0f) {
        wk->range = 12000.0f;
    } else {
        wk->range = tbl->prm_vec[1].x;
    }
    return 1;
}

/* A strip with two corners at each end; it grows weaker towards the far end. */
static void draw_laser(tagVec* start, tagVec* end, Mtx view, u32 color, float range, cEsp* esp)
{
    Vec line[2];
    Vec dir;
    int vtx[2][4];
    Mtx mat;
    Vec side;
    u8 r = color >> 16;
    u8 g = color >> 8;
    u8 b = color;
    u8 a = 0xFF;
    float len, rate;
    int ztest;

    line[0] = *start;
    line[1] = *end;
    PSVECSubtract(end, start, &dir);
    len = PSVECMag(&dir);
    if (len > range) {
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, range);
        PSVECAdd(start, &dir, &line[1]);
        len = range;
    }
    rate = 1.0f - len / range;
    CameraCurrentProjection();
    PSMTXCopy(view, mat);
    if (!EspCalcVertex2D(vtx, line, &mat, 2)) {
        return;
    }
    side.x = -(float)(((vtx[1][1] & 0xFFFF) >> 4) - ((vtx[0][1] & 0xFFFF) >> 4));
    side.y = ((vtx[1][0] & 0xFFFF) >> 4) - ((vtx[0][0] & 0xFFFF) >> 4);
    side.z = 0.0f;
    ztest = (color >> 24) == 0xFE ? 1 : 2;
    if (side.x != 0.0f || side.y != 0.0f) {
        VECNormalize(&side, &side);
    }
    side.x *= 8.0f;
    side.y *= 8.0f;
    esp->otw.Open();
    u32 nop = 0;
    u64 prim = SCE_GS_PRIM;
    u64 rgbaq = SCE_GS_RGBAQ;
    AppendQuad(&esp->otw, DMA_CNT(0), nop, VIF_FLUSH);
    AppendQuad(&esp->otw, DMA_CNT(11), nop, VIF_DIRECT(11));
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(10, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 0, 1, 0, 0, 1, ztest), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 1, 0, 0, 1, 0, 0, 0, 0), prim);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000), rgbaq);
    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)(vtx[0][0] + (int)side.x), (u16)(vtx[0][1] + (int)side.y), vtx[0][2]), SCE_GS_XYZ3);
    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)(vtx[0][0] - (int)side.x), (u16)(vtx[0][1] - (int)side.y), vtx[0][2]), SCE_GS_XYZ3);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ((u8)(r * rate), (u8)(g * rate), (u8)(b * rate), (u8)(a * rate), 0x3F800000), rgbaq);
    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)(vtx[1][0] + (int)side.x), (u16)(vtx[1][1] + (int)side.y), vtx[1][2]), SCE_GS_XYZ2);
    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)(vtx[1][0] - (int)side.x), (u16)(vtx[1][1] - (int)side.y), vtx[1][2]), SCE_GS_XYZ2);
    esp->otw.Close();
}

void Esp19_Trans(cEsp* esp)
{
    ESP19_WORK* wk = &((cEsp19*)esp)->work;
    Vec start;
    u32 color;

    color = ((u32)esp->r << 16) + ((u32)esp->g << 8) + (u32)esp->b + ((u32)esp->a << 24);
    PSVECAdd(&esp->pos, &pG->camera_move, &start);
    draw_laser(&start, &wk->end, pG->camera.view, color, wk->range, esp);
}
