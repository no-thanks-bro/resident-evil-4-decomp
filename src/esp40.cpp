/* An effect that floats on the water. */
#include "esp40.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "espgen42.h"
#include "light.h"
#include "new.h"
#include "ps2mtx.h"

cEsp* Esp40_Create()
{
    return new cEsp40;
}

void cEsp40::move()
{
    if (parent != pEffParentWorld && (parent_time == 0xFF || time < parent_time - 1)) {
        pos = work.pos;
    }
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }
        if (parent != pEffParentWorld && (parent_time == 0xFF || time < parent_time)) {
            ESP40_WORK* wk = &work;
            Vec world;
            Mtx inv;
            float height;

            wk->pos = pos;
            if (move_start == 0 || time >= move_start) {
                wk->y += wk->speed;
                wk->speed += wk->accel;
                wk->speed *= speed_rate;
            }
            PSMTXMultVec(parent->mat, &pos, &world);
            if (GetWaterHeight(world, &height)) {
                world.y = height + wk->height + wk->y;
                EspMTXInverse(&parent->mat, &inv);
                PSMTXMultVec(inv, &world, &pos);
            }
        }
    }
}

int cEsp40::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    if (parent != pEffParentWorld && parent_time == 0) {
        ApplyMatrix(&parent->mat);
        parent = pEffParentWorld;
    }
    if (parent != pEffParentWorld && (parent_time == 0xFF || time >= parent_time)) {
        ESP40_WORK* wk = &work;
        wk->height = tbl->pos.y;
        wk->pos = pos;
        wk->speed = speed.y;
        wk->accel = accel.y;
    } else {
        float height;
        if (GetWaterHeight(pos, &height)) {
            pos.y = height + tbl->pos.y;
        }
    }
    return 1;
}
