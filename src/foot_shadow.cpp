#include "foot_shadow.h"
#include "atari.h"
#include "camera.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "model.h"
#include "ps2_dealtim2.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "ps2vif1.h"
#include "vu0math.h"
#include "vu0packet.h"

/* Where a model has feet; the shadows between two of them are filled up with more. */
struct FOOT_SHADOW {
    u8 parts_no; /* 0x00 */
    u8 num;      /* 0x01: shadows between this one and the next */
    u8 flag;     /* 0x02: 0x1 = joined with the next one */
    u8 alpha;    /* 0x03 */
    f32 size;    /* 0x04 */
};

struct FOOT_SHADOW_DATA {
    u32 num;
    FOOT_SHADOW* foot;
};

struct FOOT_POINT {
    Vec pos;   /* 0x00 */
    f32 size;  /* 0x10 */
    f32 alpha; /* 0x14 */
    f32 pad[2];
};

/* The work of a light that throws shadows */
struct LIGHT_SHADOW_WORK {
    u8 field_0x00[2];
    u8 type;    /* 0x02 */
    s8 height;  /* 0x03 */
    s16 ang_x;  /* 0x04: degrees */
    s16 ang_y;  /* 0x06 */
    u8 spot;    /* 0x08: half the opening of a spot light, degrees */
};

void drawShadow(cModel* model, Vec* pos, f32 size, f32 alpha);

/* The farther from the light, the weaker */
inline void drawFoot(cModel* model, FOOT_POINT& foot, Vec& light_pos, f32 range, f32 bright)
{
    f32 rate = PSVECSquareDistance(&foot.pos, &light_pos) / range;

    rate *= rate;
    drawShadow(model, &foot.pos, foot.size, foot.alpha * bright * (1.0f - rate));
}

void DrawFootShadow(cModel* model)
{
    Vec dir;
    Vec light_pos;
    Vec floor;
    u32 cnt;

    if (DPF_CK(DISP_FLAG_06)) {
        return;
    }
    if (model->field_0x15c_b[0] == 0xFF) {
        return;
    }
    if (STA_CK(STATUS_FLAG_13)) {
        floor = model->parts->world;
        floor.y = SatMgr.getFloor(&floor, NULL, 600.0f, 100000.0f, 0);
    } else {
        floor = model->pos;
    }
    cnt = 0;
    cLight* light = LightMgr.getActiveWork();
    while (light) {
        if (cnt) {
            light = (cLight*)light->getNext();
            if (light == NULL) {
                break;
            }
        } else {
            cnt++;
        }
        LIGHT_SHADOW_WORK* wk = (LIGHT_SHADOW_WORK*)light->work;
        if (!(light->be_flag & 1) || !(light->be_flag & 2) || light->field_0x0e != 4) {
            continue;
        }
        if (!(light->field_0x0f & model->light_info.flag)) {
            continue;
        }
        if (STA_CK(STATUS_FLAG_18) && (s8)light->field_0x31 < 0) {
            continue;
        }
        if (wk->type != 5) {
            continue;
        }
        f32 bright = light->base_color.r / 255.0f;
        f32 range = light->field_0x10 == 0.0f ? 1000000000.0f : light->field_0x10;
        light_pos = light->field_0x90;
        range *= range;
        if (range < PSVECSquareDistance(&floor, &light_pos)) {
            continue;
        }
        if (light->field_0x0d == 1 || light->field_0x0d == 2) {
            Vec rot;
            Vec axis = { 0.0f, 1.0f, 0.0f };
            Mtx m;
            Mtx m2;

            dir.x = 0.0f;
            dir.y = -1.0f;
            dir.z = 0.0f;
            rot.x = wk->ang_x * 6.2831853f / 360.0f;
            rot.y = wk->ang_y * 6.2831853f / 360.0f;
            rot.z = 0.0f;
            PSMTXRotRad(m, 'x', rot.x);
            PSMTXRotAxisRad(m2, &axis, rot.y);
            PSMTXConcat(m2, m, m);
            PSMTXMultVecSR(m, &dir, &dir);
        } else if (light->field_0x0d == 0) {
            PSVECSubtract(&model->parts->world, &light_pos, &dir);
            if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                dir.x = dir.y = dir.z = 0.0f;
            } else {
                PSVECNormalize(&dir, &dir);
            }
        }
        if (light->field_0x0d == 2) {
            Vec v;

            PSVECSubtract(&model->parts->world, &light_pos, &v);
            f32 dot = PSVECDotProduct(&dir, &v);
            PSVECScale(&dir, &v, dot);
            PSVECAdd(&light_pos, &v, &v);
            f32 ang = wk->spot;
            f32 dist = PSVECSquareDistance(&floor, &v);
            if (ang == 0.0f) {
                ang = 90.0f;
            }
            f32 r = Vu0Sinf(ang * (PI / 180.0f)) * dot;
            if (r < dist) {
                continue;
            }
            range *= dist / r;
        }
        FOOT_SHADOW_DATA* data = (FOOT_SHADOW_DATA*)model->foot_shadow;
        if (!EspChkTexId(0x13)) {
            break;
        }
        bright *= (0xFF - model->field_0x15c_b[0]) / 255.0f;
        bool joined = false;
        u32 num = 0;
        FOOT_POINT old;
        for (u32 i = 0; i < data->num; i++) {
            FOOT_SHADOW* foot = &data->foot[i];
            FOOT_POINT now;
            FOOT_POINT mid;
            Vec v;

            now.pos = model->getPartsPtr(foot->parts_no)->world;
            PSVECScale(&dir, &v, -(now.pos.y - floor.y) * (1.0f / dir.y));
            PSVECAdd(&now.pos, &v, &now.pos);
            now.pos.y += wk->height * 10.0f + 50.0f;
            now.size = foot->size;
            now.alpha = foot->alpha;
            drawFoot(model, now, light_pos, range, bright);
            if (joined) {
                if (num == 1) {
                    PSVECAdd(&old.pos, &now.pos, &mid.pos);
                    PSVECScale(&mid.pos, &mid.pos, 0.5f);
                    mid.size = (old.size + now.size) * 0.5f;
                    mid.alpha = (old.alpha + now.alpha) * 0.5f;
                    drawFoot(model, mid, light_pos, range, bright);
                } else if (num) {
                    f32 t = 0.0f;
                    f32 step = 1.0f / (num + 1);
                    Vec w;
                    Vec d;

                    PSVECSubtract(&now.pos, &old.pos, &d);
                    for (u32 j = 0; j < num; j++) {
                        t += step;
                        PSVECScale(&d, &w, t);
                        PSVECAdd(&old.pos, &w, &mid.pos);
                        mid.size = old.size * (1.0f - t) + now.size * t;
                        mid.alpha = old.alpha * (1.0f - t) + now.alpha * t;
                        drawFoot(model, mid, light_pos, range, bright);
                    }
                }
            }
            if (foot->flag & 1) {
                joined = true;
                old = now;
                num = foot->num;
            } else {
                joined = false;
            }
        }
    }
}

/* A dark spot that lies flat on the floor. */
void drawShadow(cModel* model, Vec* pos, f32 size, f32 alpha)
{
    u8 a = (u8)alpha >> 1;
    int scr[4][4];
    Vec poly[4];

    if (a == 0) {
        return;
    }
    CameraCurrentProjection();
    poly[0].x = pos->x - size;
    poly[0].z = pos->z - size;
    poly[0].w = 1.0f;
    poly[1].x = pos->x + size;
    poly[1].z = pos->z - size;
    poly[1].w = 1.0f;
    poly[2].x = pos->x + size;
    poly[2].z = pos->z + size;
    poly[2].w = 1.0f;
    poly[3].x = pos->x - size;
    poly[3].z = pos->z + size;
    poly[3].w = 1.0f;
    poly[0].y = poly[1].y = poly[2].y = poly[3].y = pos->y;
    if (!EspCalcVertex2D(scr, poly, &pG->camera.view, 4)) {
        return;
    }

    OTW otw;
    TEXHeader** header = EspGetTexObj(0x13, 0);
    PS2TEX::BuildTex(*header, &otw, 0);
    otw.Open();
    u32 nop = 0;
    AppendQuad(&otw, ((u64)(PS2VIF1::gs_setting & 0x0FFFFFFF) << 32) | 0x50000000, 0);
    AppendQuad(&otw, DMA_CNT(4), nop, VIF_DIRECT(4));
    AppendGifTag(&otw, 3, 1, 0xE);
    AppendQuad(&otw, SCE_GS_SET_ZBUF(0xE0, 0x31, 1), SCE_GS_ZBUF_1);
    AppendQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    AppendQuad(&otw, (*header)->tex0, SCE_GS_TEX0_1);
    AppendQuad(&otw, DMA_CNT(13), nop, VIF_DIRECT(13));
    AppendGifTag(&otw, 12, 1, 0xE);
    AppendQuad(&otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    AppendQuad(&otw, SCE_GS_SET_RGBAQ(0, 0, 0, a, 0x3F800000), SCE_GS_RGBAQ);
    AppendQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    AppendST(&otw, 0.0f, 0.0f);
    AppendQuad(&otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ2);
    AppendST(&otw, 1.0f, 0.0f);
    AppendQuad(&otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ2);
    AppendST(&otw, 0.0f, 1.0f);
    AppendQuad(&otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
    AppendST(&otw, 1.0f, 1.0f);
    AppendQuad(&otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
    otw.Close();
}
