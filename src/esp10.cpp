/* An effect that is put on the ground, or on the water. */
#include "esp10.h"
#include "atari.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen42.h"
#include "light.h"
#include "new.h"

cEsp* Esp10_Create()
{
    return new cEsp10;
}

void cEsp10::move()
{
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}

/* Height of the ground under pos, searched from "up" above to "down" below. */
float getFloor_attr(tagVec* pos, tagVec** normal, float up, float down, u32 flag)
{
    Vec start, end, hit;

    start.x = pos->x;
    start.y = pos->y + up;
    start.z = pos->z;
    end.x = pos->x;
    end.y = pos->y - down;
    end.z = pos->z;
    int attr = SatMgr.hitCheck2(start, end, &hit, normal, 0x40, flag);
    float y = -100000.0f;
    if (attr != 0 && (attr & 4) == 0) {
        y = hit.y;
    }
    return y;
}

int cEsp10::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    tagVec* normal;

    if (parent != pEffParentWorld) {
        ApplyMatrix(&parent->mat);
        parent = pEffParentWorld;
    }
    pos.y = getFloor_attr(&pos, &normal, 600.0f, 100000.0f, 0) + 65.0f + tbl->prm_vec[0].y;
    switch (tbl->prm[3]) {
    case 0:
        break;
    case 1:
        if (EffAreaCheckInRoom(pos) == 1) {
            PushEsp(this);
        }
        break;
    case 2: {
        float height;
        if (GetWaterHeight(pos, &height)) {
            float y = height + tbl->prm_vec[0].y;
            if (pos.y < y) {
                pos.y = y;
            }
        }
        break;
    }
    default:
        return 0;
    }
    return 1;
}
