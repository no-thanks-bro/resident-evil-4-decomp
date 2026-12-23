#include "espgen45.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
#include "global.h"
#include "include_asm.h"
#include "main_mem.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "vu0math.h"

static int target_camera = 1;
static int target_height = 1;
static int size_over_write = 0;
static int color_over_write = 0;
static int color_mul = 0;
static int param_over_write = 0;
static f32 target_x = 0.0f;
static f32 surface_height = 0.0f;
static f32 target_z = 0.0f;
static f32 water_size = 0.0f;
static u8 water_r = 0;
static u8 water_g = 0;
static u8 water_b = 0;
static u8 water_a = 0;
static f32 water_r_rate = 0.0f;
static f32 water_g_rate = 0.0f;
static f32 water_b_rate = 0.0f;
static f32 water_a_rate = 0.0f;
static tagESP4C_WK water_param;
cEspgen* g_pWater45;

void Espgen45_static_init()
{
    target_camera = 1;
    target_height = 1;
    size_over_write = 0;
    color_over_write = 0;
    color_mul = 0;
    param_over_write = 0;
    target_x = 10000000000.0f;
    surface_height = -10000000000.0f;
    target_z = 100000000000.0f;
    water_size = 0.0f;
    water_r = 0;
    water_g = 0;
    water_b = 0;
    water_a = 0;
    water_r_rate = 0.0f;
    water_g_rate = 0.0f;
    water_b_rate = 0.0f;
    water_a_rate = 0.0f;
}

/* The water stays under what the camera looks at or where it was put. */
static void espgen45_R0_Move(cEspgen* gen)
{
    ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;
    f32 size;
    f32 rate;

    STA_ON(STATUS_FLAG_16);
    if (target_camera == 1) {
        target_x = pG->camera.target.x;
        target_z = pG->camera.target.z;
    }
    wk->pos.x = target_x;
    wk->pos.z = target_z;
    if (target_height == 1) {
        wk->pos.y = surface_height;
    } else {
        wk->pos.y = wk->height;
    }
    size = wk->size;
    if (size_over_write == 1) {
        size = water_size;
    }
    if (param_over_write == 0) {
        PSMTXScale(wk->mat, size, size * 0.05f + 100.0f, size);
    } else {
        Mtx scale;
        RotMatrix(wk->mat, water_param.ang);
        PSMTXScale(scale, size, size * 0.05f + 100.0f, size);
        PSMTXConcat(wk->mat, scale, wk->mat);
    }
    u8 flat = param_over_write == 0 ? wk->flat : water_param.field_0x03;
    rate = 1.0f - flat / 255.0f;
    if (rate == 0.0f) {
        rate = 0.0001f;
    }
    wk->mat[1][1] *= rate;
    PSMTXTransApply(wk->mat, wk->mat, wk->pos.x, wk->pos.y, wk->pos.z);
    EspMTXInverse(&wk->mat, &wk->inv);
}

static void (*espgen45_r0_tbl[1])(cEspgen*) = { espgen45_R0_Move };

void Espgen45_Move(cEspgen* gen)
{
    if (!SPF_CK((STOP_FLAG)0xD)) {
        espgen45_r0_tbl[gen->r_no](gen);
    }
}

void Espgen45_Trans(cEspgen*)
{
    STA_OFF(STATUS_FLAG_3A);
}

cEspgen* SetWaterWork45(cEspgen* gen, tagVec& pos, tagVec& ang, u32 width, u32 depth, float size, float rate)
{
    ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;

    gen->id = 0x45;
    wk->width = width;
    wk->depth = depth;
    wk->size = size;
    wk->field_0xc8 = 0.05f;
    wk->field_0xcc = 0.95f;
    wk->pos = pos;
    if (param_over_write == 0) {
        PSMTXScale(wk->mat, wk->size, wk->size * 0.05f + 100.0f, wk->size);
    } else {
        Mtx scale;
        RotMatrix(wk->mat, water_param.ang);
        PSMTXScale(scale, wk->size, wk->size * 0.05f + 100.0f, wk->size);
        PSMTXConcat(wk->mat, scale, wk->mat);
    }
    PSMTXTransApply(wk->mat, wk->mat, wk->pos.x, wk->pos.y, wk->pos.z);
    EspMTXInverse(&wk->mat, &wk->inv);
    if (rate == 0.0f) {
        rate = 0.0001f;
    }
    wk->mat[1][1] *= rate;
    return gen;
}

void Espgen45_Destruct(cEspgen* gen)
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
    g_pWater45 = NULL;
}

INCLUDE_ASM(Espgen45_SetFreeWork__FP7cEspgenP10cEspSeqTblP11cEspSeqHeadP6cModelUiPA3_A3_fP6tagVecT6P14ESPSEQ_CONTROL);

void Estgen45SetTargetCamera(int on)
{
    target_camera = on;
}

void Estgen45SetTargetHeight(int on)
{
    target_height = on;
}

void Estgen45SetSizeOverWrite(int on)
{
    size_over_write = on;
}

void Estgen45SetColorOverWrite(int on)
{
    color_over_write = on;
}

void Estgen45SetColorMul(int on)
{
    color_mul = on;
}

void Estgen45SetParamOverWrite(int on)
{
    param_over_write = on;
}

void Estgen45SetTargetPos(float x, float z)
{
    target_x = x;
    target_z = z;
    STA_ON(STATUS_FLAG_3A);
}

void Estgen45SetHeight(float height)
{
    surface_height = height;
    STA_ON(STATUS_FLAG_3A);
}

void Estgen45SetSize(float size)
{
    water_size = size;
    STA_ON(STATUS_FLAG_3A);
}

void Estgen45SetColor(u8 r, u8 g, u8 b, u8 a, float r_rate, float g_rate, float b_rate, float a_rate)
{
    water_r = r;
    water_g = g;
    water_b = b;
    water_a = a;
    water_r_rate = r_rate;
    water_g_rate = g_rate;
    water_b_rate = b_rate;
    water_a_rate = a_rate;
    STA_ON(STATUS_FLAG_3A);
}

void Estgen45SetParam(tagESP4C_WK* param)
{
    water_param = *param;
    STA_ON(STATUS_FLAG_3A);
}
