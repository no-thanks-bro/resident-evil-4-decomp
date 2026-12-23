/* An effect that starts another effect on the ground, or on the water. */
#include "esp0c.h"
#include "atari.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
#include "est.h"
#include "libc.h"
#include "light.h"
#include "new.h"

cEsp* Esp0c_Create()
{
    return new cEsp0c;
}

void cEsp0c::move()
{
    ESP0C_WORK* wk = &work;
    ESPSEQ_CONTROL control;

    memset(&control, 0, sizeof(control));
    control.add |= 1;
    control.mul |= 6;
    control.width = width * 0.005f;
    control.height = height * 0.005f;
    control.color.r = start_color.r;
    control.color.g = start_color.g;
    control.color.b = start_color.b;
    control.color.a = start_color.a;
    control.speed = speed;
    if (wk->in_water == 1) {
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, wk->water_eff_no, wk->water_est_no, core.flag, core.kind,
               core.owner, &control);
    } else {
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, wk->eff_no, wk->est_no, core.flag, core.kind, core.owner,
               &control);
    }
    PushEsp(this);
}

void Esp0c_Trans(cEsp*)
{
}

int cEsp0c::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP0C_WORK* wk = &work;
    tagVec* normal;

    wk->eff_no = tbl->prm[0];
    wk->est_no = tbl->prm[1];
    wk->water_eff_no = tbl->prm_int[0];
    wk->water_est_no = tbl->prm_int[1];
    if (parent != pEffParentWorld) {
        ApplyMatrix(&parent->mat);
        parent = pEffParentWorld;
    }
    /* the height: 1 = on the ground, 2 = on the water where there is some, else on the ground */
    switch (tbl->prm[2]) {
    case 0:
        break;
    case 1:
        pos.y = SatMgr.getFloor(&pos, &normal, 600.0f, 100000.0f, 0) + 65.0f + tbl->prm_vec[0].y;
        break;
    case 2: {
        float height;
        pos.y = SatMgr.getFloor(&pos, &normal, 600.0f, 100000.0f, 0) + 65.0f;
        if (GetWaterHeight(pos, &height)) {
            float y = height + tbl->prm_vec[0].y;
            if (pos.y < y) {
                pos.y = y;
                wk->in_water = 1;
            }
        }
        break;
    }
    default:
        return 0;
    }
    /* 1 = not inside of a building */
    switch (tbl->prm[3]) {
    case 0:
        break;
    case 1:
        if (EffAreaCheckInRoom(pos) == 1) {
            PushEsp(this);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
