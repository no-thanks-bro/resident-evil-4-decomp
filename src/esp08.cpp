#include "esp08.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "gx.h"
#include "include_asm.h"
#include "libvu0.h"
#include "light.h"
#include "main_sub.h"
#include "math.h"
#include "new.h"
#include "ps2global.h"
#include "ps2mtx.h"
#include "TexSys.h"
#include "vu0math.h"

cEsp* Esp08_Create()
{
    return new cEsp08;
}

void cEsp08::move()
{
    ESP08_WORK* wk = &work;

    if (wk->stop_time) {
        a = wk->a;
    }
    if (!CommonMove()) {
        return;
    }
    if (!AnmMove()) {
        PushEsp(this);
        return;
    }
    wk->scroll_x += wk->speed_x;
    wk->scroll_y += wk->speed_y;
    while (wk->scroll_x > 1.0f) {
        wk->scroll_x -= 1.0f;
    }
    while (wk->scroll_y > 1.0f) {
        wk->scroll_y -= 1.0f;
    }
    while (wk->scroll_x < 0.0f) {
        wk->scroll_x += 1.0f;
    }
    while (wk->scroll_y < 0.0f) {
        wk->scroll_y += 1.0f;
    }
    if (wk->stop_time) {
        if (STA_CK(STATUS_FLAG_26)) {
            wk->stop_count++;
        } else if (wk->stop_count) {
            wk->stop_count--;
        }
        if (wk->stop_count) {
            if (wk->stop_count >= wk->stop_time) {
                wk->stop_count = wk->stop_time;
            }
            float rate = (float)wk->stop_count / wk->stop_time;
            a = wk->a * (1.0f - rate);
        }
    }
}

INCLUDE_ASM(Esp08_Trans__FP4cEsp);

/* Draws what is behind the square again, moved a little. */
void Esp08_ShimmerTransPoly(cEsp* esp, tagVec* poly, tagVec* st, _GXColor color, float scale, int& num)
{
    Vec v;
    int scr[4][4];
    int cut = 0;
    int i;

    if (esp->field_0x13 == ESP_POS_SCREEN) {
        u32 flag = esp->flag2 & 0x100;
        EspCalcVertexScr(scr, poly, &esp->mat, 4, flag == 0);
    } else if ((esp->flag & 0x4000) && esp->mask_tex_id != 0xF7) {
        if (esp->field_0x13 == ESP_POS_3D) {
            ST4 old = *(ST4*)st;
            if (!EspCalcVertex3D(scr, poly, st, &esp->mat, 4)) {
                *(ST4*)st = old;
                cut = EspCalcVertexScissor(poly, st, &esp->mat, 4);
                if (cut < 3) {
                    return;
                }
            }
        } else {
            if (!EspCalcVertex2D(scr, poly, &esp->mat, 4)) {
                cut = EspCalcVertexScissor(poly, st, &esp->mat, 4);
                if (cut < 3) {
                    return;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            PSMTXMultVec(esp->mat, &poly[i], &v);
            PSMTXMultVec(ps2gl.proj, &v, &v);
            PSVECScale(&v, &v, 1.0f / v.w);
            sceVu0FTOI4Vector(scr[i], (float*)&v);
        }
    } else {
        for (i = 0; i < 4; i++) {
            PSMTXMultVec(esp->mat, &poly[i], &v);
            PSMTXMultVec(ps2gl.proj, &v, &v);
            PSVECScale(&v, &v, 1.0f / v.w);
            sceVu0FTOI4Vector(scr[i], (float*)&v);
        }
    }

    Vec center = { 0.0f, 0.0f, 0.0f, 1.0f };
    for (i = 0; i < 4; i++) {
        float ofs_x = 1792.0f;
        float ofs_y = 1824.0f;
        float half = 0.5f;
        int* p = scr[i];
        v.x = ((u16)p[0] >> 4) - ofs_x;
        v.y = ((u16)p[1] >> 4) - ofs_y;
        center.x += v.x / 512.0f;
        center.y += v.y / 448.0f;
        if ((esp->flag & 0x4000) && esp->mask_tex_id != 0xF7) {
            v.x = v.x * half + ofs_x;
            v.y = v.y * half + ofs_y;
            sceVu0FTOI4Vector(p, (float*)&v);
        }
    }
    center.x *= 0.25f;
    center.y *= 0.25f;
    if ((esp->flag & 0x4000) && esp->mask_tex_id != 0xF7) {
        EspTexSetShimmer(esp->mask_tex_id, esp->mask_no, esp, scr, st, cut);
    }
    if (Esp08_CalcVertexSimmer(esp, poly, center, &esp->mat, scale, color, num)) {
        EspTransMesh(esp, 4, 4, color, 0);
    }
}

/*
 * Bends the picture behind the square. The picture that is repeated on it gives the pieces: first the ones
 * that are cut off at the upper and left edge by the scrolling, then the whole ones.
 */
void func_00289970(cEsp08* esp, u8 no)
{
    ESP08_WORK* wk = &esp->work;
    _GXColor color;
    cAnm* anm;
    int num;
    float x, y, s0, t0, s1, t1;
    float scale = no / 32.0f + 1.0f;

    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (!esp->ColorSet(color)) {
        return;
    }

    if (IS_SCREEN_PARTS(esp->parts_no)) {
        PSMTXRotRad(esp->mat, 'z', esp->ang.z);
        TransMatrix(esp->mat, esp->pos);
        esp->field_0x13 = ESP_POS_SCREEN;
    } else {
        CameraCurrentProjection();
        if (!(esp->flag & 1) && !(esp->flag & 0x80000)) {
            Vec pos;
            Mtx view;

            PSMTXRotRad(esp->mat, 'z', esp->ang.z);
            esp->mat[0][0] = -esp->mat[0][0];
            esp->mat[3][0] = -esp->mat[3][0];
            esp->mat[1][1] = -esp->mat[1][1];
            esp->mat[3][1] = -esp->mat[3][1];
            PSMTXConcat(pG->camera.view, esp->parent->field_0x10, view);
            PSMTXMultVec(view, &esp->pos, &pos);
            esp->mat[3][0] = pos.x;
            esp->mat[3][1] = pos.y;
            esp->mat[3][2] = pos.z;
            esp->field_0x13 = ESP_POS_2D;
        } else if (esp->flag & 0x80000) {
            Mtx pan;
            Mtx view;

            RotMatrix(esp->mat, esp->ang);
            PSMTXRotRad(pan, 'y', RAD(EspGetCameraPan()));
            PSMTXConcat(pan, esp->mat, esp->mat);
            esp->mat[3][0] += esp->pos.x;
            esp->mat[3][1] += esp->pos.y;
            esp->mat[3][2] += esp->pos.z;
            PSMTXConcat(pG->camera.view, esp->parent->field_0x10, view);
            PSMTXConcat(view, esp->mat, esp->mat);
            esp->field_0x13 = ESP_POS_3D;
        } else {
            Mtx view;

            RotMatrix(esp->mat, esp->ang);
            TransMatrix(esp->mat, esp->pos);
            PSMTXConcat(pG->camera.view, esp->parent->field_0x10, view);
            PSMTXConcat(view, esp->mat, esp->mat);
            esp->field_0x13 = ESP_POS_3D;
        }
    }

    float s = 0.0f;
    float t = 0.0f;
    float sw = 1.0f;
    float th = 1.0f;
    float w = esp->width * esp->scale;
    float h = esp->height * esp->scale;
    float px = anm->ofs_x ? -anm->ofs_x : -anm->width * 0.5f;
    float py = anm->ofs_y ? anm->ofs_y : anm->height * 0.5f;
    x = px * w / anm->width;
    y = py * h / anm->height;
    float z = 1.0f;
    if (esp->flag & 2) {
        if ((IS_SCREEN_PARTS(esp->parts_no) && !(esp->flag & 4)) || (!IS_SCREEN_PARTS(esp->parts_no) && (esp->flag & 4))) {
            s0 = s + sw;
            s1 = s;
            t0 = t + th;
            t1 = t;
        } else {
            s0 = s + sw;
            s1 = s;
            t0 = t;
            t1 = t + th;
        }
    } else {
        if ((IS_SCREEN_PARTS(esp->parts_no) && !(esp->flag & 4)) || (!IS_SCREEN_PARTS(esp->parts_no) && (esp->flag & 4))) {
            s0 = s;
            s1 = s + sw;
            t0 = t + th;
            t1 = t;
        } else {
            s0 = s;
            s1 = s + sw;
            t0 = t;
            t1 = t + th;
        }
    }

    Vec poly[4];
    Vec st[4];
    float st_w = s1 - s0;
    float st_h = t1 - t0;
    scale *= esp->a * (1.0f / 255.0f) * 0.04f * 1000.0f / 2500.0f;
    num = 0;
    poly[0].z = poly[1].z = poly[2].z = poly[3].z = z;
    poly[0].w = poly[1].w = poly[2].w = poly[3].w = 1.0f;

    float rest_x = 1.0f - (wk->rep_x - (u32)wk->rep_x);
    float rest_y = 1.0f - (wk->rep_y - (u32)wk->rep_y);
    u32 num_x = (u32)wk->rep_x + 1;
    u32 num_y = (u32)wk->rep_y + 1;
    if (rest_x == 1.0f) {
        rest_x = 0.0f;
        num_x--;
    }
    if (rest_y == 1.0f) {
        rest_y = 0.0f;
        num_y--;
    }
    float step_x = w / wk->rep_x;
    float step_y = -h / wk->rep_y;
    float xa, xb, ya, yb, sa, sb, ta, tb;
    u32 i, j;

    if (!(esp->flag & 0x4000) || esp->mask_tex_id == 0xF7) {
        EspTexSetShimmer(0, 0, esp, NULL, NULL, 0);
    }
    if (wk->scroll_x != 0.0f) {
        if (wk->scroll_y != 0.0f) {
            ya = y;
            yb = ya + step_y * wk->scroll_y;
            xa = x;
            xb = xa + step_x * wk->scroll_x;
            ta = t0 + st_h * (1.0f - wk->scroll_y);
            tb = t1;
            sa = s0 + st_w * (1.0f - wk->scroll_x);
            sb = s1;
            poly[0].x = xa;
            poly[0].y = ya;
            poly[1].x = xb;
            poly[1].y = ya;
            poly[2].x = xb;
            poly[2].y = yb;
            poly[3].x = xa;
            poly[3].y = yb;
            st[0].x = sa;
            st[0].y = ta;
            st[1].x = sb;
            st[1].y = ta;
            st[2].x = sb;
            st[2].y = tb;
            st[3].x = sa;
            st[3].y = tb;
            st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
            st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
            Esp08_ShimmerTransPoly(esp, poly, st, color, scale, num);
        }
        ya = y + step_y * wk->scroll_y;
        for (i = 0; i < num_y; i++) {
            if (i == num_y - 1) {
                yb = y - h;
                tb = t1 - st_h * (rest_y + wk->scroll_y);
            } else {
                yb = ya + step_y;
                tb = t1;
            }
            xa = x;
            xb = xa + step_x * wk->scroll_x;
            sa = s0 + st_w * (1.0f - wk->scroll_x);
            ta = t0;
            sb = s1;
            poly[0].x = xa;
            poly[0].y = ya;
            poly[1].x = xb;
            poly[1].y = ya;
            poly[2].x = xb;
            poly[2].y = yb;
            poly[3].x = xa;
            poly[3].y = yb;
            st[0].x = sa;
            st[0].y = ta;
            st[1].x = sb;
            st[1].y = ta;
            st[2].x = sb;
            st[2].y = tb;
            st[3].x = sa;
            st[3].y = tb;
            st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
            st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
            Esp08_ShimmerTransPoly(esp, poly, st, color, scale, num);
            ya = yb;
        }
    }
    if (wk->scroll_y != 0.0f) {
        ya = y;
        yb = ya + step_y * wk->scroll_y;
        ta = t0 + st_h * (1.0f - wk->scroll_y);
        tb = t1;
        xa = x + step_x * wk->scroll_x;
        for (i = 0; i < num_x; i++) {
            if (i == num_x - 1) {
                xb = x + w;
                sb = s1 - st_w * (rest_x + wk->scroll_x);
            } else {
                xb = xa + step_x;
                sb = s1;
            }
            sa = s0;
            poly[0].x = xa;
            poly[0].y = ya;
            poly[1].x = xb;
            poly[1].y = ya;
            poly[2].x = xb;
            poly[2].y = yb;
            poly[3].x = xa;
            poly[3].y = yb;
            st[0].x = sa;
            st[0].y = ta;
            st[1].x = sb;
            st[1].y = ta;
            st[2].x = sb;
            st[2].y = tb;
            st[3].x = sa;
            st[3].y = tb;
            st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
            st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
            Esp08_ShimmerTransPoly(esp, poly, st, color, scale, num);
            xa = xb;
        }
    }
    ya = y + step_y * wk->scroll_y;
    for (i = 0; i < num_y; i++) {
        if (i == num_y - 1) {
            yb = y - h;
            tb = t1 - st_h * (rest_y + wk->scroll_y);
        } else {
            yb = ya + step_y;
            tb = t1;
        }
        if (esp->type == 4) {
            num = i & 1;
        }
        xa = x + step_x * wk->scroll_x;
        for (j = 0; j < num_x; j++) {
            if (j == num_x - 1) {
                xb = x + w;
                sb = s1 - st_w * (rest_x + wk->scroll_x);
            } else {
                xb = xa + step_x;
                sb = s1;
            }
            poly[0].x = xa;
            poly[0].y = ya;
            poly[1].x = xb;
            poly[1].y = ya;
            poly[2].x = xb;
            poly[2].y = yb;
            poly[3].x = xa;
            poly[3].y = yb;
            st[0].x = s0;
            st[0].y = t0;
            st[1].x = sb;
            st[1].y = t0;
            st[2].x = sb;
            st[2].y = tb;
            st[3].x = s0;
            st[3].y = tb;
            st[0].z = st[1].z = st[2].z = st[3].z = 0.0f;
            st[0].w = st[1].w = st[2].w = st[3].w = 1.0f;
            Esp08_ShimmerTransPoly(esp, poly, st, color, scale, num);
            xa = xb;
            num ^= 1;
        }
        ya = yb;
        if (esp->type == 3) {
            num ^= 0x10;
        }
    }
    if (esp->flag & 0x10000) {
        SetScissorState();
    }
}

int cEsp08::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP08_WORK* wk = &work;

    wk->rep_x = (u8)tbl->prm[0] * 0.1f + 1.0f;
    wk->rep_y = (u8)tbl->prm[1] * 0.1f + 1.0f;
    if (wk->rep_x < 1.0f) {
        wk->rep_x = 1.0f;
    }
    if (wk->rep_y < 1.0f) {
        wk->rep_y = 1.0f;
    }
    wk->speed_x = tbl->prm_int[0] * 0.001f;
    wk->speed_y = tbl->prm_int[1] * 0.001f;
    wk->scroll_x = 0.0f;
    wk->scroll_y = 0.0f;
    wk->stop_time = tbl->prm[3];
    wk->a = a;
    wk->type = tbl->prm[2];
    if (wk->type >= 2) {
        return 0;
    }
    if (pG->room_no == 0x222 && width > 100000.0f && height > 100000.0f) {
        flag2 |= 0x200;
    }
    return 1;
}
