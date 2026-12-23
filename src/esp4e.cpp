#include "esp4e.h"
#include "cloth.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

cEsp* Esp4e_Create()
{
    return new cEsp4e;
}

void cEsp4e::move()
{
    ESP4E_WORK* wk = NULL;
    Vec old, wind;

    wk = &work;
    old = pos;
    if (!CommonMove()) {
        return;
    }
    pos = old;

    Cloth* cloth = wk->cloth;
    if (cloth == NULL) {
        return;
    }
    if (parent != pEffParentWorld) {
        Vec world, axis;
        Mtx m;

        PSMTXMultVec(parent->field_0x10, &pos, &world);
        low_RotMatrix(m, ang);
        PSMTXConcat(parent->field_0x10, m, m);
        Matrix2AxisAngle(m, axis);
        cloth->SetPosAng(axis, world);
    }

    Mtx inv;
    PSVECScale(&speed, &wind, 0.1f);
    RotMatrix(inv, ang);
    PSMTXInverse(inv, inv);
    PSMTXMultVec(inv, &wind, &wind);
    cloth->field_0x80 = (u8)r >> 1;
    cloth->field_0x81 = (u8)g >> 1;
    cloth->field_0x82 = (u8)b >> 1;
    cloth->field_0x83 = (u8)a >> 1;
    cloth->calcSpeed(0.98f);
    cloth->move();
    cloth->calcNormal();

    float rnd = wk->wave_rand;
    wk->gust_ang += wk->gust_speed;
    wk->gust_ang = LIMIT_ANGLE(wk->gust_ang);
    float power = wk->gust * SINF(wk->gust_ang) * SINF(wk->gust_ang * 0.3f) + 1.0f;
    wk->ang_y += wk->speed_y * 0.01f;
    wk->ang_x += wk->speed_x * 0.01f;
    float wave_y = wk->wave_y * 0.025f;
    float wave_x = wk->wave_x * 0.025f;
    float step_y = wk->num_y / cloth->y_num;
    float step_x = wk->num_x / cloth->x_num;
    float ang_y = wk->ang_y;
    PSVECScale(&wind, &wind, power);
    wk->ang_y = LIMIT_ANGLE(ang_y);
    wk->ang_x = LIMIT_ANGLE(wk->ang_x);
    for (u32 i = 0; i < cloth->y_num; i++) {
        float y = SINF(ang_y) * wave_y;
        ang_y += step_y + step_y * rnd * fRand0_1();
        float ang_x = wk->ang_x;
        for (u32 j = 0; j < cloth->x_num; j++) {
            float x = SINF(ang_x) * wave_x;
            ang_x += step_x + step_x * rnd * fRand0_1();
            cloth->disturbance(j, i, (y + x) * power + wk->push * power);
            PSVECAdd(&cloth->speed[cloth->x_num * i + j], &wind, &cloth->speed[cloth->x_num * i + j]);
        }
    }
}

void cEsp4e::Destruct()
{
    if (work.cloth) {
        work.cloth->Destroy();
    }
}

void Esp4e_Trans(cEsp*)
{
}

int cEsp4e::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP4E_WORK* wk = &work;
    u32 tpl;

    if (!EspGetTplAddr(tex_id, &tpl)) {
        return 0;
    }
    if (!PullCloth(&wk->cloth)) {
        return 0;
    }

    int has_tlut = ClothTexSetUp((u8*)tpl, &wk->tex, NULL, &wk->tlut);
    int x_num = (int)(width / 200.0f * 36.0f);
    int y_num = (int)(height / 200.0f * 24.0f);
    float scale_x = tbl->prm_vec[0].x * 0.1f + 1.0f;
    float scale_y = tbl->prm_vec[0].y * 0.1f + 1.0f;
    if (scale_x == 0.0f) {
        scale_x = 0.001f;
    }
    if (scale_y == 0.0f) {
        scale_y = 0.001f;
    }
    int mode = (tbl->flag & 1) ^ 1;
    if (x_num < 2) {
        x_num = 2;
    }
    if (y_num < 2) {
        y_num = 2;
    }
    if (x_num > 100) {
        x_num = 100;
    }
    if (y_num > 50) {
        y_num = 50;
    }
    if (has_tlut) {
        wk->cloth->Set(ang, pos, x_num, y_num, scale_x, scale_y * 2.1432946f, 60.857143f, &wk->tex, NULL, &wk->tlut, mode);
    } else {
        wk->cloth->Set(ang, pos, x_num, y_num, scale_x, scale_y * 2.1432946f, 60.857143f, &wk->tex, NULL, NULL, mode);
    }
    if (tbl->blend) {
        wk->cloth->field_0x8c = 1;
    }
    wk->speed_y = tbl->prm[0];
    wk->wave_y = tbl->prm[1];
    wk->speed_x = tbl->prm[2];
    wk->wave_x = tbl->prm[3];
    wk->num_y = (tbl->prm_int[0] + 1) * 0.5f;
    wk->num_x = (tbl->prm_int[1] + 1) * 0.5f;
    wk->push = tbl->prm_int[2] * 0.025f;
    wk->gust_speed = (tbl->prm_sub[0] + 1) * 0.0025f;
    wk->gust = (tbl->prm_sub[1] + 1) * 0.07f;
    wk->wave_rand = (tbl->prm_sub[2] + 1) * 0.2f;
    return 1;
}
