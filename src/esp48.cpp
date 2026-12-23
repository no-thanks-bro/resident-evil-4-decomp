/* An effect that swings. */
#include "esp48.h"
#include "esp_sub.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

cEsp* Esp48_Create()
{
    return new cEsp48;
}

void cEsp48::move()
{
    ESP48_WORK* wk = &work;

    PSVECSubtract(&ang, &wk->ang, &ang);
    if (CommonMove()) {
        wk->time += 0.01f;
        wk->ang.x = wk->x_width * Vu0Sinf(wk->time * wk->x_speed);
        wk->ang.y = wk->y_width * Vu0Sinf(wk->time * wk->y_speed);
        wk->ang.z = wk->z_width * Vu0Sinf(wk->time * wk->z_speed);
        PSVECAdd(&ang, &wk->ang, &ang);
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}

int cEsp48::SetFreeWork(cEspSeqTbl* tbl, u32* seed)
{
    ESP48_WORK* wk = &work;

    wk->x_width = tbl->prm_vec[0].x * 0.1f;
    wk->x_speed = tbl->prm_vec[0].y;
    wk->y_width = tbl->prm_vec[1].x * 0.1f;
    wk->y_speed = tbl->prm_vec[1].y;
    wk->z_width = tbl->prm_vec[2].x * 0.1f;
    wk->z_speed = tbl->prm_vec[2].y;
    wk->time = fRandSeed1_1(seed) * 2.0f * 3.1415927f;
    return 1;
}
