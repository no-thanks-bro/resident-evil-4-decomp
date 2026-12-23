/* An effect that is pushed away by the player. */
#include "esp41.h"
#include "esp_sub.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "vu0math.h"

cEsp* Esp41_Create()
{
    return new cEsp41;
}

void cEsp41::move()
{
    ESP41_WORK* wk = &work;

    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }
        if (wk->type == 0) {
            Vec dir, center;
            PSVECAdd(&pPL->pos, &wk->offset, &center);
            PSVECSubtract(&pos, &center, &dir);
            float dist = PSVECMag(&dir);
            if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                dir.y = 1.0f;
            }
            VECNormalize(&dir, &dir)
            if (dist < wk->range) {
                PSVECScale(&dir, &dir, (wk->range - dist) * wk->power);
                if (flag & 1) {
                    dir.y = 0.0f;
                }
                PSVECAdd(&speed, &dir, &speed);
            }
        }
    }
}

int cEsp41::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP41_WORK* wk = &work;

    wk->range = tbl->prm[0] * 100.0f;
    wk->power = tbl->prm[1] * 0.00005f;
    wk->type = tbl->prm_sub[0];
    wk->offset.x = tbl->prm_vec[0].x;
    wk->offset.y = tbl->prm_vec[0].y;
    wk->offset.z = tbl->prm_vec[0].z;
    if (wk->type != 0) {
        return 0;
    }
    return 1;
}
