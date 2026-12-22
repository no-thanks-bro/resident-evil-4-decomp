#include "esp19.h"
#include "camera.h"
#include "coord.h"
#include "esp_sub.h"
#include "global.h"
#include "include_asm.h"
#include "new.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"
#include "vu0packet.h"

cEsp* Esp19_Create()
{
    return new cEsp19;
}

void cEsp19::move()
{
    if (CommonMove()) {
        field_0xd8 = 1.0e8f;
        flag2 |= 2;
    }
}

int cEsp19::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP19_WORK* wk = &work;

    wk->end.x = tbl->prm_vec[0].x;
    wk->end.y = tbl->prm_vec[0].y;
    wk->end.z = tbl->prm_vec[0].z;
    if (tbl->prm_vec[1].x == 0.0f) {
        wk->range = 12000.0f;
    } else {
        wk->range = tbl->prm_vec[1].x;
    }
    return 1;
}


/* A strip with two corners at each end; it grows weaker towards the far end. */
void draw_laser(tagVec* start, tagVec* end, Mtx view, u32 color, float range, cEsp* esp);
INCLUDE_ASM(draw_laser__FP6tagVecT0PA3_fUifP4cEsp);

void Esp19_Trans(cEsp* esp)
{
    ESP19_WORK* wk = &((cEsp19*)esp)->work;
    Vec start;
    u32 color;

    color = ((u32)esp->r << 16) + ((u32)esp->g << 8) + (u32)esp->b + ((u32)esp->a << 24);
    PSVECAdd(&esp->pos, &pG->field_0x7e80, &start);
    draw_laser(&start, &wk->end, pG->camera.view, color, wk->range, esp);
}
