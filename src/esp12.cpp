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

INCLUDE_ASM(move__6cEsp12);

INCLUDE_ASM(Esp12_Trans__FP4cEsp);

void cEsp12::Destruct()
{
    ESP12_WORK* wk = &work;

    if (wk->line && (wk->line->be_flag & 1)) {
        PushEsp(wk->line);
    }
}

INCLUDE_ASM(SetFreeWork__6cEsp12P10cEspSeqTblPUi);

/* inline functions */
INCLUDE_ASM(_$_6cEsp12);

INCLUDE_ASM(__tf6cEsp12);
