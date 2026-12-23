/* A plain sprite: moves by its values and shows its picture. */
#include "esp00.h"
#include "new.h"

cEsp* Esp00_Create()
{
    return new cEsp00;
}

void cEsp00::move()
{
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}
