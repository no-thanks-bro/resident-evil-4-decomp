/* An effect that calls a sound of the room. */
#include "esp44.h"
#include "eff_sys.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "light.h"
#include "new.h"

cEsp* Esp44_Create()
{
    return new cEsp44;
}

void cEsp44::move()
{
}

int cEsp44::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    if (EspGenGetMoveLoop()) {
        return 0;
    }
    EffCallRoomSeFunc(tbl->prm[0], &pos);
    return 0;
}
