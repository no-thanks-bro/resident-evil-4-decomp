#include "esp08.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "gx.h"
#include "include_asm.h"
#include "libvu0.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "ps2global.h"
#include "ps2mtx.h"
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

/* The places in the picture of the four corners. */
struct ST4 {
    Vec v[4];
};

/* Draws what is behind the square again, moved a little. */
void Esp08_ShimmerTransPoly(cEsp* esp, tagVec* poly, tagVec* st, _GXColor color, float scale, int& num)
{
    Vec v;
    int scr[4][4];
    int cut = 0;
    int i;

    if (esp->field_0x13 == 2) {
        u32 flag = esp->flag2 & 0x100;
        EspCalcVertexScr(scr, poly, &esp->mat, 4, flag == 0);
    } else if ((esp->flag & 0x4000) && esp->mask_tex_id != 0xF7) {
        if (esp->field_0x13 == 1) {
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

INCLUDE_ASM(func_00289970);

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
