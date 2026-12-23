/* An effect that shakes the camera. */
#include "esp4a.h"
#include "esp_sub.h"
#include "global.h"
#include "light.h"
#include "new.h"
#include "quake.h"
#include "vu0math.h"

cEsp* Esp4a_Create()
{
    return new cEsp4a;
}

void cEsp4a::move()
{
    if (STA_CK(STATUS_FLAG_0B)) {
        PushEsp(this);
        return;
    }

    ESP4A_WORK* wk = &work;
    if (CommonMove()) {
        float power = a * 2.0f;
        if (wk->range != 0.0f) {
            float dist = PSVECDistance(&pG->camera.pos, &pos);
            if (dist < wk->range) {
                power *= (wk->range - dist) / wk->range;
            } else {
                power = 0.0f;
            }
        }
        QuakeExec(0, 0, 1, power, wk->type);
    }
}

void Esp4a_Trans(cEsp*)
{
}

int cEsp4a::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP4A_WORK* wk = &work;

    switch (tbl->prm[0]) {
    case 0:
        wk->type = 2;
        break;
    case 1:
        wk->type = 1;
        break;
    case 2:
        wk->type = 3;
        break;
    default:
        return 0;
    }
    wk->range = tbl->prm_vec[0].z;
    return 1;
}
