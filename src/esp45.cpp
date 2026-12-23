/* A light that spreads over the picture. */
#include "new.h"
#include "filter.h"
#include "esp45.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "espgen01.h"
#include "filter00.h"
#include "global.h"
#include "light.h"
#include "main_sub.h"
#include "model.h"
#include "ps2mtx.h"
#include "vu0math.h"

cEsp* Esp45_Create()
{
    return new cEsp45;
}

void cEsp45::move()
{
    ESP45_WORK* wk = &work;

    scale = 1.0e22f;
    if (CommonMove()) {
        wk->alpha = (u8)a;
        wk->size = scale_speed;
        if ((flag & 0x2000) && STA_CK(STATUS_FLAG_26)) {
            wk->alpha = 0;
        }
        if (be_flag & ESP_BE_ALIVE) {
            Vec view;
            PSMTXMultVec(pG->camera.view, &wk->pos, &view);
            wk->z = view.z;
        }
    }
}

void Esp45_Trans(cEsp* esp)
{
    ESP45_WORK* wk = &((cEsp45*)esp)->work;
    Vec view, scr;
    float x, y;
    u8 alpha;

    if (esp->parts_no >= 0xF8 && esp->parts_no <= 0xFD) {
        x = esp->pos.x * (1.0f / 512.0f);
        y = -esp->pos.y * (1.0f / 512.0f);
        Filter00SetAddSpread(wk->type, 1, (u8)esp->r, (u8)esp->g, (u8)esp->b, wk->alpha >> 1, wk->blend, x, y,
                             wk->size, 1);
        return;
    }
    if (esp->parent == pEffParentWorld) {
        wk->pos = esp->pos;
    } else {
        if (esp->parts_no >= esp->model->parts_num) {
            PushEsp(esp);
            return;
        }
        PSMTXMultVec(esp->model->getPartsPtr(esp->parts_no)->mat, &esp->pos, &wk->pos);
    }
    PSMTXMultVec(pG->camera.view, &wk->pos, &view);
    PSMTX44MultVec(pG->camera.proj, &view, &scr);
    PSVECScale(&scr, &scr, 1.0f / scr.w);
    x = (scr.x - 1792.0f) / Screen.w;
    y = -(scr.y - 1824.0f) / Screen.h;
    alpha = wk->alpha;
    if (wk->flag & 2) {
        alpha = (u8)(alpha * wk->rate);
        if (wk->speed != 0.0f) {
            wk->rate += wk->speed;
            wk->speed *= 0.4f;
        } else if (wk->rate < 0.5f) {
            wk->speed = 0.6f;
        }
        if (x < -1.0f || x > 1.0f) {
            alpha = 0;
        }
    }
    if (alpha) {
        alpha = (u8)(alpha * GetDistAlpha(wk->dist, &wk->pos));
    }
    Filter00SetAddSpread(wk->type, 1, (u8)esp->r, (u8)esp->g, (u8)esp->b, alpha >> 1, wk->blend, x, y, wk->size, 1);
    scr.x = scr.x - 2048.0f + Screen.w * 0.5f;
    scr.y = -(scr.y - 2048.0f) + Screen.h * 0.5f;
    scr.z = 0.0f;
    wk->old_x = wk->x;
    wk->old_y = wk->y;
    wk->old_z = wk->z;
    wk->x = scr.x;
    wk->y = scr.y;
}

int cEsp45::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP45_WORK* wk = &work;

    wk->type = tbl->prm[0];
    wk->blend = tbl->blend;
    wk->alpha = (u8)a;
    wk->size = scale_speed;
    wk->dist = tbl->prm_vec[0].z;
    if (tbl->prm_vec[1].x != 0.0f) {
        wk->prm = tbl->prm_vec[1].x;
        wk->flag |= 2;
    }
    wk->speed = 0.0f;
    return 1;
}
