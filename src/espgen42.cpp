/* A surface of water. */
#include "espgen42.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen45.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "vu0math.h"

extern cEspgen* g_pWater45; /* of espgen45 */

int g_bNoWater = 0;

cEspgen* g_pWater;
static float water_height;
static Vec water_pos;
static int water_found;
static Vec line_start;
static Vec line_end;
static Vec cross_pos;
static int cross_found;

void EspWaterInit()
{
    Estgen45SetTargetCamera(1);
    g_pWater = NULL;
    g_pWater45 = NULL;
    Espgen45_static_init();
    g_bNoWater = 0;
    Estgen45SetTargetCamera(1);
    Estgen45SetTargetHeight(0);
    Estgen45SetSizeOverWrite(0);
    Estgen45SetColorOverWrite(0);
    Estgen45SetColorMul(0);
    Estgen45SetParamOverWrite(0);
}

void AddWaterPower(tagVec&, float)
{
}

/* Is the point over this water? The highest one counts. */
static void GetWaterHeightSub(cEspgen* gen)
{
    if (gen->id != 0x42 && gen->id != 0x45) {
        return;
    }

    ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;
    Vec pos = water_pos;

    PSMTXMultVec(wk->inv, &pos, &pos);
    if (pos.x < -wk->width / 2 || pos.z < -wk->depth / 2 || pos.x > wk->width / 2 || pos.z > wk->depth / 2) {
        return;
    }
    pos.y = 0.0f;
    PSMTXMultVec(wk->mat, &pos, &pos);
    if (water_height < pos.y) {
        water_height = pos.y;
    }
    water_found = 1;
}

void Espgen42SetNoWater(int on)
{
    g_bNoWater = on;
}

int GetWaterHeight(tagVec& pos, float* height)
{
    if (!STA_CK(STATUS_FLAG_16) || g_bNoWater == 1) {
        return 0;
    }
    water_found = 0;
    water_height = -100000000.0f;
    water_pos = pos;
    if (g_pWater && (g_pWater->isEmpty() || g_pWater->be_flag & GEN_BE_DIE) && g_pWater45 && (g_pWater45->isEmpty() || g_pWater45->be_flag & GEN_BE_DIE)) {
        return 0;
    }
    if (g_pWater && g_pWater->be_flag & GEN_BE_ALIVE && !(g_pWater->be_flag & GEN_BE_DIE)) {
        GetWaterHeightSub(g_pWater);
    }
    if (g_pWater45 && g_pWater45->be_flag & GEN_BE_ALIVE && !(g_pWater45->be_flag & GEN_BE_DIE)) {
        ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)g_pWater45->work;
        if (wk->flag & 1) {
            GetWaterHeightSub(g_pWater45);
        } else {
            Vec v = { 0.0f, 0.0f, 0.0f };
            PSMTXMultVec(wk->mat, &v, &v);
            water_height = v.y;
            water_found = 1;
        }
    }
    *height = water_height;
    return water_found;
}

/* Where the line meets the water. */
static void GetWaterCrossPosSub(cEspgen* gen)
{
    if (gen->id == 0x42) {
        ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;
        Vec dir, pos, v;
        float t;

        PSVECSubtract(&line_end, &line_start, &dir);
        v.x = v.y = v.z = 0.0f;
        PSMTXMultVec(wk->mat, &v, &v);
        t = (v.y - line_start.y) / (line_end.y - line_start.y);
        if (t < 0.0f) {
            return;
        }
        PSVECScale(&dir, &dir, t);
        PSVECAdd(&line_start, &dir, &pos);
        PSMTXMultVec(wk->inv, &pos, &v);
        if (v.x < -wk->width / 2 || v.z < -wk->depth / 2 || v.x > wk->width / 2 || v.z > wk->depth / 2) {
            return;
        }
        cross_pos = pos;
        cross_found = 1;
    } else if (gen->id == 0x45) {
        ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;
        Vec dir, pos, v;
        float t;

        PSVECSubtract(&line_end, &line_start, &dir);
        v.x = v.y = v.z = 0.0f;
        PSMTXMultVec(wk->mat, &v, &v);
        t = (v.y - line_start.y) / (line_end.y - line_start.y);
        if (t < 0.0f) {
            return;
        }
        PSVECScale(&dir, &dir, t);
        PSVECAdd(&line_start, &dir, &pos);
        if (wk->flag & 1) {
            PSMTXMultVec(wk->inv, &pos, &v);
            if (v.x < -wk->width / 2 || v.z < -wk->depth / 2 || v.x > wk->width / 2 || v.z > wk->depth / 2) {
                return;
            }
        }
        cross_pos = pos;
        cross_found = 1;
    }
}

int GetWaterCrossPos(const tagVec& start, const tagVec& dir, tagVec& cross)
{
    if (!STA_CK(STATUS_FLAG_16)) {
        return 0;
    }
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
        return 0;
    }
    cross_found = 0;
    line_start = start;
    PSVECAdd(&start, &dir, &line_end);
    if (g_pWater && (g_pWater->isEmpty() || g_pWater->be_flag & GEN_BE_DIE) && g_pWater45 && (g_pWater45->isEmpty() || g_pWater45->be_flag & GEN_BE_DIE)) {
        return 0;
    }
    if (g_pWater && g_pWater->be_flag & GEN_BE_ALIVE && !(g_pWater->be_flag & GEN_BE_DIE)) {
        GetWaterCrossPosSub(g_pWater);
    }
    if (g_pWater45 && g_pWater45->be_flag & GEN_BE_ALIVE && !(g_pWater45->be_flag & GEN_BE_DIE)) {
        GetWaterCrossPosSub(g_pWater45);
    }
    cross = cross_pos;
    return cross_found;
}

static void espgen42_R0_Move(cEspgen*)
{
    STA_ON(STATUS_FLAG_16);
}

static void (*espgen42_r0_tbl[1])(cEspgen*) = { espgen42_R0_Move };

void Espgen42_Move(cEspgen* gen)
{
    if (!SPF_CK(STOP_FLAG_0D)) {
        espgen42_r0_tbl[gen->r_no](gen);
    }
}

void Espgen42_Trans(cEspgen*)
{
}

cEspgen* SetWaterWork(cEspgen* gen, tagVec& pos, tagVec& ang, u32 width, u32 depth, float size, float rate)
{
    ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;
    Mtx scale;

    gen->id = 0x42;
    wk->width = width;
    wk->depth = depth;
    wk->size = size;
    wk->field_0xc8 = 0.05f;
    wk->field_0xcc = 0.95f;
    RotMatrix(wk->mat, ang);
    PSMTXScale(scale, wk->size, wk->size * 0.05f + 100.0f, wk->size);
    PSMTXConcat(wk->mat, scale, wk->mat);
    PSMTXTransApply(wk->mat, wk->mat, pos.x, pos.y, pos.z);
    EspMTXInverse(&wk->mat, &wk->inv);
    if (rate == 0.0f) {
        rate = 0.0001f;
    }
    wk->mat[1][1] *= rate;
    return gen;
}

void Espgen42_Destruct(cEspgen* gen)
{
    ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;

    if (wk->buf[0]) {
        Mem_free(wk->buf[0]);
        wk->buf[0] = NULL;
    }
    if (wk->buf[1]) {
        Mem_free(wk->buf[1]);
        wk->buf[1] = NULL;
    }
    if (wk->buf[3]) {
        Mem_free(wk->buf[3]);
        wk->buf[3] = NULL;
    }
    if (wk->buf[2]) {
        Mem_free(wk->buf[2]);
        wk->buf[2] = NULL;
    }
    if (wk->buf[6]) {
        Mem_free(wk->buf[6]);
        wk->buf[6] = NULL;
    }
    if (wk->buf[4]) {
        Mem_free(wk->buf[4]);
        wk->buf[4] = NULL;
    }
    g_pWater = NULL;
}

int Espgen42_SetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*)
{
    ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;
    u32 width = 0x40;
    u32 depth = 0x40;

    if (tbl->prm_sub[0]) {
        width = tbl->prm_sub[0];
        if (width > 0xB8) {
            width = 0xB8;
        }
    }
    if (tbl->prm_sub[1]) {
        depth = tbl->prm_sub[1];
        if (depth > 0xB8) {
            depth = 0xB8;
        }
    }
    u32 rest = width & 7;
    if (rest) {
        width -= rest;
    }
    rest = depth & 7;
    if (rest) {
        depth -= rest;
    }

    float rate = 1.0f - tbl->prm_sub[2] / 255.0f;
    Vec ang, pos;
    ang.x = tbl->ang.x;
    ang.y = tbl->ang.y;
    ang.z = tbl->ang.z;
    ang.w = 1.0f;
    PSVECScale(&ang, &ang, 3.14f / 180.0f);
    pos.x = tbl->pos.x;
    pos.y = tbl->pos.y;
    pos.z = tbl->pos.z;
    pos.w = 1.0f;
    if (SetWaterWork(gen, pos, ang, width, depth, tbl->width, rate)) {
        wk->color.r = tbl->color.r;
        wk->color.g = tbl->color.g;
        wk->color.b = tbl->color.b;
        wk->color.a = tbl->color.a;
        wk->rate.r = (u8)(tbl->r_rate * 255.0f);
        wk->rate.g = (u8)(tbl->g_rate * 255.0f);
        wk->rate.b = (u8)(tbl->b_rate * 255.0f);
        wk->rate.a = (u8)(tbl->a_rate * 255.0f);
        wk->type = tbl->prm[0];
        if (wk->type == 2) {
            wk->field_0xc8 = 0.5f - tbl->prm[1] * 0.005f;
            if (wk->field_0xc8 > 0.5f) {
                wk->field_0xc8 = 0.5f;
            }
            if (wk->field_0xc8 < 0.0f) {
                wk->field_0xc8 = 0.0f;
            }
            wk->field_0xcc = 0.99f - (u8)tbl->prm[2] * 0.001f;
        }
        wk->tex_id = tbl->tex_id;
        wk->field_0xc4 = tbl->prm_int[0];
        wk->field_0xc6 = tbl->prm_int[1];
        wk->field_0xc1 = tbl->prm[3];
        g_pWater = gen;
        Espgen42_Move(gen);
        return 1;
    }
    return 0;
}
