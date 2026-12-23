/* The reflections of a light in the lens. */
#include "espgen01.h"
#include "atari.h"
#include "eff_sys.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "espgen.h"
#include "global.h"
#include "light.h"
#include "main_sub.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "vu0math.h"

static void espgen01_MoveSub(cEspgen* gen);
static cEsp* espgen01_MakeEsp(cEspgen* gen, cEspSeqHead* head, u32 no);

void Espgen01_Move(cEspgen* gen)
{
    espgen01_MoveSub(gen);
}

void Espgen01_Trans(cEspgen*)
{
}

/* Puts one reflection where the light is. */
static inline void setEsp(cEsp* esp, ESPGEN01_WORK* wk, float alpha)
{
    esp->parts_no = 0xF8;
    esp->life = 1;
    esp->pos.x = wk->scr_x;
    esp->pos.y = wk->scr_y;
    esp->a *= alpha;
    if (wk->scale_rate != 0.0f) {
        float scale = (1.0f - wk->scale_rate) + alpha * wk->scale_rate;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        esp->width *= scale;
        esp->height *= scale;
    }
}

static void espgen01_MoveSub(cEspgen* gen)
{
    ESPGEN01_WORK* wk = (ESPGEN01_WORK*)gen->work;
    Vec view;
    Vec scr;
    Vec diff;
    Vec dir;
    cEspSeqHead* head = EspGetEstAddr(wk->est_no, wk->est_file, 0);

    if (head == NULL) {
        PushEspgen(gen);
        return;
    }
    u32 num = head->num;
    if (wk->model == NULL || wk->parts_no == 0xFE) {
        wk->pos = wk->ofs;
        dir = wk->dir;
    } else {
        if (wk->parts_no >= wk->model->parts_num) {
            PushEspgen(gen);
            return;
        }
        cParts* parts = wk->model->getPartsPtr(wk->parts_no);
        PSMTXMultVec(parts->mat, &wk->ofs, &wk->pos);
        Mtx mat;
        PSMTXCopy(parts->mat, mat);
        mat[3][0] = 0.0f;
        mat[3][1] = 0.0f;
        mat[3][2] = 0.0f;
        PSMTXMultVec(mat, &wk->dir, &dir);
    }
    PSMTXMultVec(pG->camera.view, &wk->pos, &view);
    PSMTX44MultVec(pG->camera.proj, &view, &scr);
    PSVECScale(&scr, &scr, 1.0f / ((float*)&scr)[3]);
    scr.x = scr.x - 2048.0f + Screen.w * 0.5f;
    scr.y = -(scr.y - 2048.0f) + Screen.h * 0.5f;
    scr.z = 0.0f;
    wk->scr_x = scr.x;
    wk->scr_y = scr.y;
    if (view.z < 0.0f) {
        view.x = Screen.w * 0.5f;
        view.y = Screen.h * 0.5f;
        view.z = 0.0f;
        PSVECSubtract(&view, &scr, &diff);
        float alpha = PSVECMag(&diff) / (Screen.h * (wk->size * 0.7f));
        alpha *= alpha;
        alpha = 1.0f - alpha;
        if (wk->flag & 1) {
            alpha *= GetDirAlpha(wk->ang, &wk->pos, &dir);
        }
        alpha *= GetDistAlpha(wk->dist, &wk->pos);
        if (wk->flag & 2) {
            if (alpha > 0.01f && SatMgr.hitCheck2(pPL->pos, wk->pos, NULL, NULL, 0x80, 0xFFFFFF)) {
                alpha = 0.0f;
            }
        }
        if (alpha > 0.01f) {
            cEsp* esp = espgen01_MakeEsp(gen, head, 0);
            if (esp == EspGetDmyPtr()) {
                return;
            }
            float x = esp->pos.x;
            setEsp(esp, wk, alpha);
            esp->flag2 |= 0x100;
            esp->height *= 4.0f / 3.0f;
            for (u32 i = 1; i < num; i++) {
                esp = espgen01_MakeEsp(gen, head, i);
                if (esp == EspGetDmyPtr()) {
                    return;
                }
                float pos = (esp->pos.x - x) / (Screen.w * 0.5f - x);
                PSVECScale(&diff, &view, pos);
                setEsp(esp, wk, alpha);
                PSVECAdd(&view, &esp->pos, &esp->pos);
                esp->flag2 |= 0x100;
                esp->height *= 4.0f / 3.0f;
            }
        }
    }
}

static cEsp* espgen01_MakeEsp(cEspgen* gen, cEspSeqHead* head, u32 no)
{
    ESPGEN01_WORK* wk = (ESPGEN01_WORK*)gen->work;
    cEspSeqTbl* tbl = head->tbl;
    tbl += no;
    Mtx mat;
    cEsp* esp;

    PSMTXIdentity(mat);
    EspSeqSet(tbl, &gen->core, &wk->seed, wk->model, &mat, 0, 0.0f, &esp, NULL, NULL);
    return esp;
}

/* Weaker the farther away the camera is, 0 from this distance on. */
float GetDistAlpha(float dist, tagVec* pos)
{
    Vec d;

    if (dist == 0.0f) {
        return 1.0f;
    }
    PSVECSubtract(pos, &pG->camera.pos, &d);
    float rate = PSVECMag(&d) / dist;
    if (rate > 1.0f) {
        rate = 1.0f;
    } else if (rate < 0.0f) {
        rate = 0.0f;
    }
    return 1.0f - rate;
}

/* 1 when the light shines at the camera, 0 at this angle beside it. */
float GetDirAlpha(float ang, tagVec* pos, tagVec* dir)
{
    Vec d;

    PSVECSubtract(pos, &pG->camera.pos, &d);
    VECNormalize(&d, &d);
    float ret = -PSVECDotProduct(&d, dir);
    float cos = Vu0Cosf(ang);
    ret -= cos;
    if (ret <= 0.0f) {
        ret = 0.0f;
    } else {
        ret /= 1.0f - cos;
    }
    return ret;
}

int Espgen01_SetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead*, cModel* model, u32 parts_no, float ((*)[4])[4], tagVec*, tagVec*,
                         ESPSEQ_CONTROL*, int)
{
    ESPGEN01_WORK* wk = (ESPGEN01_WORK*)gen->work;

    wk->ofs.x = tbl->pos.x;
    wk->ofs.y = tbl->pos.y;
    wk->ofs.z = tbl->pos.z;
    wk->est_no = tbl->prm[0];
    wk->est_file = tbl->prm[1];
    wk->field_0x44 = parts_no;
    wk->model = model;
    wk->flag = 0;
    wk->parts_no = tbl->parts_no;
    if (tbl->prm_vec[2].z != 0.0f) {
        Mtx mat, mat_x;
        wk->ang = tbl->prm_vec[2].z * PI_X_2 / 360.0f * 0.5f;
        wk->dir.x = 0.0f;
        wk->dir.y = 0.0f;
        wk->dir.z = 1.0f;
        wk->ang = LIMIT_ANGLE(wk->ang);
        float ang_x = tbl->prm_vec[2].x * PI_X_2 / 360.0f;
        float ang_y = tbl->prm_vec[2].y * PI_X_2 / 360.0f;
        ang_x = LIMIT_ANGLE(ang_x);
        ang_y = LIMIT_ANGLE(ang_y);
        PSMTXRotRad(mat, 'Y', ang_y);
        PSMTXRotRad(mat_x, 'X', ang_x);
        PSMTXConcat(mat, mat_x, mat);
        PSMTXMultVec(mat, &wk->dir, &wk->dir);
        VECNormalize(&wk->dir, &wk->dir);
        wk->flag |= 1;
    }
    wk->size = 1.0f - tbl->prm_vec[0].x * 0.01f;
    if (wk->size > 1.0f) {
        wk->size = 1.0f;
    }
    wk->scale_rate = tbl->prm_vec[0].y * 0.01f;
    wk->dist = tbl->prm_vec[0].z;
    if (tbl->prm_vec[1].x != 0.0f) {
        wk->field_0x5c = tbl->prm_vec[1].x;
        wk->flag |= 2;
    }
    return 1;
}
