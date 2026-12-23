/* Waves on the water. */
#include "esp4d.h"
#include "esp_sub.h"
#include "espgen42.h"
#include "light.h"
#include "math.h"
#include "new.h"

cEsp* Esp4d_Create()
{
    return new cEsp4d;
}

/* Rings of waves around pos, weaker to the outside. */
void cEsp4d::move()
{
    if (CommonMove()) {
        ESP4D_WORK* wk = &work;
        float power = 1.0f;
        float dir = -1.0f;

        if (wk->type == 0) {
            dir = 1.0f;
        }
        if (flag & 0x20000) {
            dir *= 4.0f;
        }
        u32 ring_num = 5;
        for (u32 i = 0; i < ring_num; i++, power -= 1.0f / (float)ring_num) {
            float radius = width * scale * ((float)(i + 1) * 0.25f);
            float ang = 0.0f;
            u32 num = i + 3;
            for (u32 j = 0; j < num; j++, ang += 6.2831855f / (float)num) {
                Vec p = pos;
                p.x += SINF(ang) * radius;
                p.z += COSF(ang) * radius;
                AddWaterPower(p, a * 0.001f * power * dir);
            }
        }
    }
}

void Esp4d_Trans(cEsp*)
{
}

int cEsp4d::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    work.type = tbl->prm[0];
    if (work.type >= 2) {
        work.type = 0;
    }
    return 1;
}
