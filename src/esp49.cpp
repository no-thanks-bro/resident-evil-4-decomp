#include "esp49.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "espgen42.h"
#include "est.h"
#include "light.h"
#include "new.h"
#include "ps2mtx.h"

cEsp* Esp49_Create()
{
    return new cEsp49;
}

void cEsp49::move()
{
    ESP49_WORK* wk = &work;

    a = wk->a;
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }

        Vec world;
        float height;
        *(float*)&wk->a = a; /* FAKE: with a plain store pEffParentWorld is loaded before it */
        if (parent != pEffParentWorld && (parent_time == 0xFF || time >= parent_time)) {
            PSMTXMultVec(parent->field_0x10, &pos, &world);
        } else {
            world = pos;
        }
        if (GetWaterHeight(pos, &height)) {
            float depth = height - pos.y;
            if (depth < wk->depth_min) {
                if (wk->type & 1) {
                    Vec est_ang, est_pos;
                    est_ang.x = est_ang.y = est_ang.z = 0.0f;
                    est_pos = pos;
                    EstSet(NULL, 0xFFFFFFFF, &est_pos, &est_ang, wk->eff_no, wk->est_no, core.field_0x00,
                           core.field_0x02, core.owner, NULL);
                }
                PushEsp(this);
            } else if (depth < wk->depth_max) {
                float rate = depth - wk->depth_min;
                rate /= wk->depth_max;
                a *= rate;
            }
        }
    }
}

int cEsp49::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP49_WORK* wk = &work;

    wk->depth_min = tbl->prm_vec[0].x;
    wk->depth_max = tbl->prm_vec[0].z;
    if (wk->depth_max < wk->depth_min) {
        wk->depth_max = wk->depth_min;
    }
    wk->eff_no = tbl->prm[0];
    wk->est_no = tbl->prm[1];
    wk->type = tbl->prm[2];
    if (wk->type >= 2) {
        return 0;
    }
    wk->a = a;
    return 1;
}
