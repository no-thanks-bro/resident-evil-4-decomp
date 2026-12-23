/* An effect that disappears in an area of the room. */
#include "esp4f.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "new.h"
#include "ps2mtx.h"

cEsp* Esp4f_Create()
{
    return new cEsp4f;
}

void cEsp4f::move()
{
    ESP4F_WORK* wk = &work;

    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
        } else {
            Vec world;
            if (parent == pEffParentWorld) {
                world = pos;
            } else {
                PSMTXMultVec(parent->mat, &pos, &world);
            }
            if (EffAreaCheckNo(world, wk->area_no)) {
                PushEsp(this);
            }
        }
    }
}

int cEsp4f::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    work.area_no = tbl->prm[0];
    return 1;
}
