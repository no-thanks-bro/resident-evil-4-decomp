/* A sprite that draws a band behind it. */
#include "esp12.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp3f.h"
#include "esp_sub.h"
#include "global.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "TexSys.h"
#include "vu0math.h"
#include "vu0packet.h"

cEsp* Esp12_Create()
{
    return new cEsp12;
}

void cEsp12::move()
{
    ESP12_WORK* wk = &work;

    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }

        Vec world;
        u32 i;

        radius = 1.0e8f;
        if (parent == pEffParentWorld) {
            world = pos;
        } else {
            PSMTXMultVec(parent->mat, &pos, &world);
        }
        for (i = wk->num - 1; i != 0; i--) {
            *Esp3f_GetVecPtr(wk->line, i) = *Esp3f_GetVecPtr(wk->line, i - 1);
        }
        *Esp3f_GetVecPtr(wk->line, 0) = world;
    }
}

/* The band: two corners at each point of the trace, turned towards the camera. */
void Esp12_Trans(cEsp* esp)
{
    ESP12_WORK* wk = &((cEsp12*)esp)->work;
    cAnm* anm;
    _GXColor color;
    u32 num = esp->time < wk->num ? esp->time + 1 : wk->num;

    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (!esp->ColorSet(color)) {
        return;
    }
    CameraCurrentProjection();
    if (esp->parts_no >= 0xF8 && esp->parts_no < 0xFE) {
        return;
    }
    RotMatrix(esp->mat, esp->ang);
    PSMTXConcat(pG->camera.view, esp->mat, esp->mat);

    int vtx[2][4];
    Vec cam = pG->camera.pos;
    Vec line[2];
    Vec dir, to;
    Vec side = { 0.0f, 0.0f, 0.0f };
    Vec cross;
    Vec* p;
    Vec* next = NULL;
    float step = 1.0f / wk->num;
    u64 adr = 0;
    u32 i;

    EspTexSet(esp->tex_id, esp->anm_no, esp);
    float t = 0.0f;
    u64 prim = SCE_GS_PRIM;
    u64 rgbaq = SCE_GS_RGBAQ;
    esp->otw.Open();
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_TAG(num * 4 + 6, 1) | adr, nop, VIF_DIRECT(num * 4 + 6));
    AppendGifTag(&esp->otw, num * 4 + 5, 1, 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), prim);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), rgbaq);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    p = Esp3f_GetVecPtr(wk->line, 0);
    for (i = 0; i < num; i++) {
        if (i != num - 1) {
            next = Esp3f_GetVecPtr(wk->line, i + 1);
            PSVECSubtract(next, p, &dir);
        }
        PSVECSubtract(p, &cam, &to);
        PSVECCrossProduct(&dir, &to, &cross);
        if (cross.x != 0.0f || cross.y != 0.0f || cross.z != 0.0f) {
            VECNormalize(&cross, &side);
        }
        float rate = (float)i / (num - 1);
        float size = (rate * esp->height + (1.0f - rate) * esp->width) * esp->scale;
        PSVECScale(&side, &line[0], size);
        PSVECScale(&side, &line[1], -size);
        PSVECAdd(&line[0], p, &line[0]);
        PSVECAdd(&line[1], p, &line[1]);
        line[0].w = line[1].w = 1.0f;
        if (!EspCalcVertex2D(vtx, line, &esp->mat, 2)) {
            return;
        }
        AppendST(&esp->otw, 0.0f, t);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], vtx[0][2]), SCE_GS_XYZ2);
        t += step;
        AppendST(&esp->otw, 1.0f, t);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], vtx[1][2]), SCE_GS_XYZ2);
        p = next;
    }
    esp->otw.Close();
}

void cEsp12::Destruct()
{
    ESP12_WORK* wk = &work;

    if (wk->line && (wk->line->be_flag & ESP_BE_ALIVE)) {
        PushEsp(wk->line);
    }
}

int cEsp12::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP12_WORK* wk = &work;
    Vec world;
    int i;

    if (tbl->prm[0] < 0 || tbl->prm[0] > 123) {
        return 0;
    }
    wk->num = tbl->prm[0] + 2;
    if (!Esp3f_Alloc(sizeof(Vec), wk->num, &wk->line, &core)) {
        return 0;
    }
    radius = 1.0e8f;
    flag2 |= 2;
    if (parent == pEffParentWorld) {
        world = pos;
    } else {
        PSMTXMultVec(parent->mat, &pos, &world);
    }
    for (i = wk->num - 1; i >= 0; i--) {
        *Esp3f_GetVecPtr(wk->line, i) = world;
    }
    return 1;
}
