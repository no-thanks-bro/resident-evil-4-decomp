/* An effect whose work is set but that draws nothing of its own. */
#include "esp11.h"
#include "esp_sub.h"
#include "light.h"
#include "new.h"

cEsp* Esp11_Create()
{
    return new cEsp11;
}

void cEsp11::move()
{
    PushEsp(this);
}

void Esp11_Trans(cEsp*)
{
}

void cEsp11::Destruct()
{
}

int cEsp11::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP11_WORK* wk = &work;

    wk->field_0x02 = tbl->prm[0];
    wk->field_0x00 = tbl->prm[1];
    wk->field_0x01 = tbl->prm[2];
    wk->field_0x03 = tbl->prm[3];
    wk->field_0x0c = tbl->prm_sub[0];
    if (wk->field_0x02 == 2) {
        wk->field_0x02 = 0;
        wk->field_0x00 = 8;
        wk->field_0x03 = 1;
        wk->field_0x01 = 0;
    }
    switch (wk->field_0x03) {
    case 0:
    case 1:
        break;
    default:
        return 0;
    }
    return 1;
}
