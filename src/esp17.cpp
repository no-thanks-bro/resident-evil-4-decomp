#include "esp17.h"
#include "global.h"
#include "new.h"
#include "ps2mtx.h"

cEsp* Esp17_Create()
{
    return new cEsp17;
}

void cEsp17::move()
{
    pos = work.pos;
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
        } else {
            Mtx inv;
            float* z = &pos.z; /* FAKE: pG is loaded after the store only when it goes through a pointer */

            work.pos = pos;
            *z = -*z;
            PSMTXInverse(pG->camera.view, inv);
            PSMTXMultVec(inv, &pos, &pos);
        }
    }
}

int cEsp17::SetFreeWork(cEspSeqTbl*, u32*)
{
    work.pos = pos;
    return 1;
}
