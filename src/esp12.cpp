#include "esp12.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp3f.h"
#include "esp_sub.h"
#include "include_asm.h"
#include "new.h"
#include "ps2mtx.h"

cEsp* Esp12_Create()
{
    return new cEsp12;
}

void cEsp12::move()
{
    ESP12_WORK* wk = &work;

    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }

        Vec world;
        u32 i;

        field_0xd8 = 1.0e8f;
        if (parent == pEffParentWorld) {
            world = pos;
        } else {
            PSMTXMultVec(parent->field_0x10, &pos, &world);
        }
        for (i = wk->num - 1; i != 0; i--) {
            *Esp3f_GetVecPtr(wk->line, i) = *Esp3f_GetVecPtr(wk->line, i - 1);
        }
        *Esp3f_GetVecPtr(wk->line, 0) = world;
    }
}

INCLUDE_ASM(Esp12_Trans__FP4cEsp);

void cEsp12::Destruct()
{
    ESP12_WORK* wk = &work;

    if (wk->line && (wk->line->be_flag & 1)) {
        PushEsp(wk->line);
    }
}

int cEsp12::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP12_WORK* wk = &work;
    Vec world;
    int i;

    if (tbl->prm[0] < 0 || tbl->prm[0] > 123) {
        return 0;
    }
    wk->num = tbl->prm[0] + 2;
    if (!Esp3f_Alloc(sizeof(Vec), wk->num, &wk->line, &core)) {
        return 0;
    }
    field_0xd8 = 1.0e8f;
    flag2 |= 2;
    if (parent == pEffParentWorld) {
        world = pos;
    } else {
        PSMTXMultVec(parent->field_0x10, &pos, &world);
    }
    for (i = wk->num - 1; i >= 0; i--) {
        *Esp3f_GetVecPtr(wk->line, i) = world;
    }
    return 1;
}
