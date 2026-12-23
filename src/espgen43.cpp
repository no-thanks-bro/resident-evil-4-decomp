/* A surface of sand. */
#include "espgen43.h"
#include "esp_sub.h"
#include "espgen.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "vu0math.h"

static float sand_height;
static Vec sand_pos;
static int sand_found;

void AddSandPower(tagVec&, float)
{
}

/* Is the point over this sand? The highest one counts. */
void GetSandHeightSub(cEspgen* gen)
{
    if (gen->id != 0x43) {
        return;
    }

    ESPGEN43_WORK* wk = (ESPGEN43_WORK*)gen->work;
    Vec pos = sand_pos;

    PSMTXMultVec(wk->inv, &pos, &pos);
    if (pos.x < -wk->width / 2 || pos.z < -wk->depth / 2 || pos.x > wk->width / 2 || pos.z > wk->depth / 2) {
        return;
    }
    pos.y = 0.0f;
    PSMTXMultVec(wk->mat, &pos, &pos);
    if (sand_height < pos.y) {
        sand_height = pos.y;
    }
    sand_found = 1;
}

int GetSandHeight(tagVec& pos, float* height)
{
    if (!STA_CK(STATUS_FLAG_1E)) {
        return 0;
    }
    sand_found = 0;
    sand_height = -100000000.0f;
    sand_pos = pos;
    EspgenApplyFunc(GetSandHeightSub);
    *height = sand_height;
    return sand_found;
}

static void espgen43_R0_Move(cEspgen*)
{
    STA_ON(STATUS_FLAG_1E);
}

static void (*espgen43_r0_tbl[1])(cEspgen*) = { espgen43_R0_Move };

void Espgen43_Move(cEspgen* gen)
{
    espgen43_r0_tbl[gen->r_no](gen);
}

void Espgen43_Trans(cEspgen* gen)
{
    if (gen->be_flag & GEN_BE_ALIVE && !(gen->be_flag & GEN_BE_DIE)) {
        Espgen43_TransSub(gen);
    }
}

void Espgen43_TransSub(cEspgen*)
{
}

cEspgen* SetSandWork(cEspgen* gen, tagVec& pos, tagVec& ang, u32 width, u32 depth, float size, float rate)
{
    ESPGEN43_WORK* wk = (ESPGEN43_WORK*)gen->work;
    Mtx scale;

    gen->id = 0x43;
    wk->width = width;
    wk->depth = depth;
    wk->size = size;
    RotMatrix(wk->mat, ang);
    PSMTXScale(scale, wk->size, wk->size * rate, wk->size);
    PSMTXConcat(wk->mat, scale, wk->mat);
    PSMTXTransApply(wk->mat, wk->mat, pos.x, pos.y, pos.z);
    EspMTXInverse(&wk->mat, &wk->inv);
    return gen;
}

void Espgen43_Destruct(cEspgen* gen)
{
    ESPGEN43_WORK* wk = (ESPGEN43_WORK*)gen->work;

    if (wk->buf[1]) {
        Mem_free(wk->buf[1]);
        wk->buf[1] = NULL;
    }
    if (wk->buf[0]) {
        Mem_free(wk->buf[0]);
        wk->buf[0] = NULL;
    }
    if (wk->buf[2]) {
        Mem_free(wk->buf[2]);
        wk->buf[2] = NULL;
    }
}

int Espgen43_SetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*)
{
    ESPGEN43_WORK* wk = (ESPGEN43_WORK*)gen->work;
    u32 width = 0x40;
    u32 depth = 0x40;
    Vec ang;

    if (tbl->prm_int[0]) {
        width = tbl->prm_int[0];
        if (width > 0x100) {
            width = 0x100;
        }
    }
    if (tbl->prm_int[1]) {
        depth = tbl->prm_int[1];
        if (depth > 0x100) {
            depth = 0x100;
        }
    }
    wk->color.r = tbl->color.r;
    wk->color.g = tbl->color.g;
    wk->color.b = tbl->color.b;
    wk->color.a = tbl->color.a;
    wk->rate.r = (u8)(tbl->r_rate * 255.0f);
    wk->rate.g = (u8)(tbl->g_rate * 255.0f);
    wk->rate.b = (u8)(tbl->b_rate * 255.0f);
    wk->rate.a = (u8)(tbl->a_rate * 255.0f);
    wk->tex_id = tbl->tex_id;
    wk->field_0xa5 = 1 << tbl->prm[0];

    Vec v;
    v.x = tbl->ang.x;
    v.y = tbl->ang.y;
    v.z = tbl->ang.z;
    v.w = 1.0f;
    PSVECScale(&v, &ang, 3.14f / 180.0f);
    v.x = tbl->pos.x;
    v.y = tbl->pos.y;
    v.z = tbl->pos.z;
    v.w = 1.0f;
    if (SetSandWork(gen, v, ang, width, depth, tbl->width, tbl->scale_speed + 1.0f) == NULL) {
        return 0;
    }
    Espgen43_Move(gen);
    return 1;
}
