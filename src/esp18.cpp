#include "esp18.h"
#include "esp_sub.h"
#include "include_asm.h"
#include "new.h"

cEsp* Esp18_Create()
{
    return new cEsp18;
}

void cEsp18::move()
{
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}

int cEsp18::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP18_WORK* wk = &work;

    wk->base = pos;
    wk->field_0x10 = -tbl->prm_vec[0].x;
    return 1;
}

INCLUDE_ASM(Esp18_Trans__FP4cEsp);
