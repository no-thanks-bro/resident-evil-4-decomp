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

struct FOOT_POINT {
    Vec pos;   /* 0x00 */
    float size;  /* 0x10 */
    float alpha; /* 0x14 */
    float pad[2];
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

void drawShadow(cModel* model, Vec* pos, float size, float alpha);

/* The farther from the light, the weaker */
inline void drawFoot(cModel* model, FOOT_POINT& foot, Vec& light_pos, float range, float bright)
{
    float rate = PSVECSquareDistance(&foot.pos, &light_pos) / range;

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
    if (model->shadow_fade == 0xFF) {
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
        if (!(light->be_flag & BE_ALIVE) || !(light->be_flag & LIGHT_BE_TRANS) || light->id != 4) {
            continue;
        }
        if (!(light->mask & model->light_info.flag)) {
            continue;
        }
        if (STA_CK(STATUS_FLAG_18) && (s8)light->kind < 0) {
            continue;
        }
        if (wk->type != 5) {
            continue;
        }
        float bright = light->base_color.r / 255.0f;
        float range = light->range == 0.0f ? 1000000000.0f : light->range;
        light_pos = light->world_pos;
        range *= range;
        if (range < PSVECSquareDistance(&floor, &light_pos)) {
            continue;
        }
        if (light->type == 1 || light->type == 2) {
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
        } else if (light->type == 0) {
            PSVECSubtract(&model->parts->world, &light_pos, &dir);
            if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                dir.x = dir.y = dir.z = 0.0f;
            } else {
                PSVECNormalize(&dir, &dir);
            }
        }
        if (light->type == 2) {
            Vec v;

            PSVECSubtract(&model->parts->world, &light_pos, &v);
            float dot = PSVECDotProduct(&dir, &v);
            PSVECScale(&dir, &v, dot);
            PSVECAdd(&light_pos, &v, &v);
            float ang = wk->spot;
            float dist = PSVECSquareDistance(&floor, &v);
            if (ang == 0.0f) {
                ang = 90.0f;
            }
            float r = Vu0Sinf(ang * (PI / 180.0f)) * dot;
            if (r < dist) {
                continue;
            }
            range *= dist / r;
        }
        FOOT_SHADOW_TBL* data = (FOOT_SHADOW_TBL*)model->foot_shadow;
        if (!EspChkTexId(0x13)) {
            break;
        }
        bright *= (0xFF - model->shadow_fade) / 255.0f;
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
                    float t = 0.0f;
                    float step = 1.0f / (num + 1);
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
void drawShadow(cModel* model, Vec* pos, float size, float alpha)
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
