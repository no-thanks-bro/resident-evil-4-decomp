#include "esp0e.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "espgen01.h"
#include "global.h"
#include "include_asm.h"
#include "main_sub.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

cEsp* Esp0e_Create()
{
    return new cEsp0e;
}

void cEsp0e::move()
{
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }

        ESP0E_WORK* wk = &work;
        Vec dir, view, scr, d;
        Mtx rot;
        float z;

        if (wk->flag & 2) {
            if (STA_CK(STATUS_FLAG_43)) {
                wk->count = 2;
            }
            if (wk->count) {
                wk->count--;
                wk->field_0x48 = 0;
            }
        }
        if (parent == pEffParentWorld) {
            wk->pos = pos;
            dir = wk->dir;
        } else {
            if (parts_no >= model->parts_num) {
                PushEsp(this);
                return;
            }
            cParts* parts = model->getPartsPtr(parts_no);
            PSMTXMultVec(parts->field_0x10, &pos, &wk->pos);
            PSMTXCopy(parts->field_0x10, rot);
            rot[3][0] = 0.0f;
            rot[3][1] = 0.0f;
            rot[3][2] = 0.0f;
            PSMTXMultVec(rot, &wk->dir, &dir);
        }
        PSMTXMultVec(pG->camera.view, &wk->pos, &view);
        PSMTX44MultVec(pG->camera.view_proj, &view, &scr);
        PSVECScale(&scr, &scr, 1.0f / scr.w);
        scr.x = scr.x - 2048.0f + Screen.w * 0.5f;
        scr.y = -(scr.y - 2048.0f) + Screen.h * 0.5f;
        scr.z = 0.0f;
        z = view.z;
        wk->old_x = wk->x;
        wk->old_y = wk->y;
        wk->old_z = wk->z;
        wk->x = scr.x;
        wk->y = scr.y;
        if (z < 0.0f) {
            float alpha;

            view.x = Screen.w * 0.5f;
            view.y = Screen.h * 0.5f;
            view.z = 0.0f;
            PSVECSubtract(&view, &scr, &d);
            alpha = PSVECMag(&d) / (Screen.h * (wk->range * 0.7f));
            alpha *= alpha;
            alpha = 1.0f - alpha;
            if (wk->flag & 1) {
                alpha *= GetDirAlpha(wk->ang, &wk->pos, &dir);
            }
            alpha *= GetDistAlpha(wk->dist, &wk->pos);
            wk->alpha = alpha * 0.5f;
        } else {
            wk->alpha = 0.0f;
        }
        if (be_flag & 1) {
            wk->z = z;
        }
    }
}

void Esp0e_Trans(cEsp* esp)
{
    ESP0E_WORK* wk = &((cEsp0e*)esp)->work;

    if (wk->alpha > 0.01f) {
        cEsp copy;
        cEsp* p = &copy;
        float x, y;

        *p = *esp;
        p->id = 0;
        p->parts_no = 0xF8;
        p->model = NULL;
        p->life = 1;
        x = fRandSeed1_1(&wk->seed);
        y = fRandSeed1_1(&wk->seed);
        if (SPF_CK(STOP_FLAG_04)) {
            x = y = 0.0f;
        }
        p->pos.x = wk->x + wk->tbl->pos_rand.x * x;
        p->pos.y = wk->y + wk->tbl->pos_rand.y * y;
        p->a *= wk->alpha;
        if (wk->flag & 2) {
            p->pos.z = wk->z + 500.0f;
            p->flag2 |= 0x20;
        } else {
            p->pos.z = 1.0f;
        }
        if (wk->size_rate != 0.0f) {
            float rate = 1.0f - wk->size_rate + wk->alpha * wk->size_rate;
            if (rate < 0.0f) {
                rate = 0.0f;
            }
            p->width *= rate;
            p->height *= rate;
        }
        p->flag2 |= 0x100;
        p->height *= 4.0f / 3.0f;
        EspCommonTrans(p);
    }
}

INCLUDE_ASM(SetFreeWork__6cEsp0eP10cEspSeqTblPUi);
