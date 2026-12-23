/* The surface of the water (espgen45) with other colors and sizes. */
#include "esp4c.h"
#include "esp_sub.h"
#include "light.h"
#include "new.h"
#include "vu0math.h"

cEsp* Esp4c_Create()
{
    return new cEsp4c;
}

void cEsp4c::move()
{
    tagESP4C_WK* wk = &work;
    float old_r = r;
    float old_g = g;
    float old_b = b;
    float old_a = a;

    if (CommonMove()) {
        r = old_r;
        g = old_g;
        b = old_b;
        a = old_a;
        Estgen45SetTargetCamera(0);
        Estgen45SetTargetPos(pos.x, pos.z);
        if (flag & 2) {
            Estgen45SetTargetHeight(1);
            Estgen45SetHeight(pos.y);
        } else {
            Estgen45SetTargetHeight(0);
        }
        Estgen45SetSizeOverWrite(1);
        Estgen45SetSize(width * scale);
        Estgen45SetColorMul(1);
        Estgen45SetColor((u8)r, (u8)g, (u8)b, (u8)a, r_rate, g_rate, b_rate, a_rate);
        if (flag & 1) {
            Estgen45SetColorOverWrite(1);
            Estgen45SetParamOverWrite(1);
            Estgen45SetParam(wk);
        } else {
            Estgen45SetColorOverWrite(0);
            Estgen45SetParamOverWrite(0);
        }
    }
}

void cEsp4c::Destruct()
{
}

void Esp4c_Trans(cEsp*)
{
}

int cEsp4c::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    tagESP4C_WK* wk = &work;

    wk->flat = tbl->prm_sub[2];
    wk->type = tbl->prm[0];
    if (wk->type == 2) {
        wk->field_0x08 = 0.5f - tbl->prm[1] * 0.005f;
        if (wk->field_0x08 > 0.5f) {
            wk->field_0x08 = 0.5f;
        }
        if (wk->field_0x08 < 0.0f) {
            wk->field_0x08 = 0.0f;
        }
        wk->field_0x0c = 0.99f - (u8)tbl->prm[2] * 0.001f;
    }
    wk->tex_id = tbl->tex_id;
    wk->field_0x04 = tbl->prm_int[0];
    wk->field_0x06 = tbl->prm_int[1];
    wk->field_0x01 = tbl->prm[3];
    wk->ang.x = tbl->ang.x;
    wk->ang.y = tbl->ang.y;
    wk->ang.z = tbl->ang.z;
    PSVECScale(&wk->ang, &wk->ang, 3.14f / 180.0f);
    if (tbl->flag & 0x4000) {
        wk->flag |= 2;
        wk->mask_tex_id = tbl->mask_tex_id;
        wk->flag |= 1;
    }
    move();
    return 1;
}
