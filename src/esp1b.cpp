/* A sprite whose work holds a number from 2 to 64 and three vectors; what they are for is not clear. */
#include "esp1b.h"
#include "esp_sub.h"
#include "new.h"
#include "vu0math.h"

cEsp* Esp1b_Create()
{
    return new cEsp1b;
}

/* From the units of the effect file. */
static float vec_scale = 0.005f;

static inline void ScaleVec(Vec* v, const float& scale)
{
    PSVECScale(v, v, scale);
}

void cEsp1b::move()
{
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}

int cEsp1b::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP1B_WORK* wk = &work;
    int num = tbl->prm[0] + 4;

    flag2 |= 0x10;    if (num < 2) {
        num = 2;
    }
    if (num > 0x40) {
        num = 0x40;
    }
    wk->num = num;
    wk->vec[0].x = tbl->prm_vec[0].x;
    wk->vec[0].y = tbl->prm_vec[0].y;
    wk->vec[0].z = tbl->prm_vec[0].z;
    wk->vec[1].x = tbl->prm_vec[1].x;
    wk->vec[1].y = tbl->prm_vec[1].y;
    wk->vec[1].z = tbl->prm_vec[1].z;
    wk->vec[2].x = tbl->prm_vec[2].x;
    wk->vec[2].y = tbl->prm_vec[2].y;
    wk->vec[2].z = tbl->prm_vec[2].z;
    ScaleVec(&wk->vec[0], vec_scale);
    ScaleVec(&wk->vec[1], vec_scale);
    ScaleVec(&wk->vec[2], vec_scale);
    return 1;
}
