/* The glare filter. */
#include "new.h"
#include "filter.h"
#include "esp46.h"
#include "esp_sub.h"
#include "filter03.h"

cEsp* Esp46_Create()
{
    return new cEsp46;
}

void cEsp46::move()
{
    scale = 1.0e22f;
    CommonMove();
}

void Esp46_Trans(cEsp* esp)
{
    ESP46_WORK* wk = &((cEsp46*)esp)->work;
    float alpha = esp->a * (1.0f / 255.0f);

    Filter03SetParam(wk->type, (u8)(esp->r * alpha), (u8)(esp->g * alpha), (u8)(esp->b * alpha), wk->priority,
                     wk->filter_flag);
}

int cEsp46::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP46_WORK* wk = &work;

    wk->type = tbl->prm[0];
    wk->priority = tbl->prm[1];
    if (tbl->prm[2] < 2) {
        wk->filter_flag = tbl->prm[2];
    }
    parts_no = 0xF8;
    return 1;
}
