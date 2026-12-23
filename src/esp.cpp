#include "esp.h"
#include "eff_sys.h"
#include "esp_array.h"
#include "global.h"
#include "model.h"

/* For the kinds that cannot be drawn: removes the effect. */
void EspDummyTrans(cEsp* esp)
{
    PushEsp(esp);
}

void EspFuncTblInit()
{
    for (u32 i = 0; i < 0xFF; i++) {
        EspTransTbl[i] = EspDummyTrans;
        EspCreateTbl[i] = NULL;
    }
}

void EspFuncTblSet(u8 id, cEsp* (*create)(), void (*trans)(cEsp*))
{
    EspCreateTbl[id] = create;
    EspTransTbl[id] = trans;
}

static inline bool isStopped(const cEffectCore& core) { return (core.flag & 1) == 0; }
static inline bool isOff(const cModel* model, u32 flag) { return (model->be_flag & flag) == 0; }

/* Is it in use, and not stopped by an event? */
int ESP_IsActive(cEsp* esp)
{
    if (esp->isEmpty()) {
        return 0;
    }
    if (STA_CK(STATUS_FLAG_23)) {
        if (isStopped(esp->core)) {
            return 0;
        }
        if (esp->parent != pEffParentWorld && esp->model && isOff(esp->model, BE_NO_SUSPEND) == true) {
            return 0;
        }
    }
    return 1;
}
