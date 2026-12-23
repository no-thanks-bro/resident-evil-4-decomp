/* An effect that stays in front of the camera. */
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

            work.pos = pos;
            pos.z = -pos.z;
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
