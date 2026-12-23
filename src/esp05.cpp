/* An effect that floats, like dust. */
#include "esp05.h"
#include "esp_sub.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"

cEsp* Esp05_Create()
{
    return new cEsp05;
}

void cEsp05::move()
{
    ESP05_WORK* wk = &work;

    if (CommonMove()) {
        pos.x += wk->width * Vu0Sinf(wk->phase);
        pos.z += wk->width * Vu0Cosf(wk->phase * 1.7f);
        pos.y += wk->width * 0.3f * Vu0Cosf(wk->phase * 1.9f);
        wk->phase += wk->speed * (fRand0_1() + 0.2f);
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}

int cEsp05::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP05_WORK* wk = &work;

    wk->width = tbl->prm_vec[0].x;
    wk->speed = tbl->prm_vec[0].y * 0.05f;
    wk->width += wk->width * fRand0_1() * (tbl->prm_vec[0].z * 0.1f);
    wk->speed += wk->speed * fRand0_1() * (tbl->prm_vec[0].z * 0.1f);
    wk->phase = fRand0_1() * 3.1415927f * 2.0f;
    return 1;
}
