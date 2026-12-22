#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep10_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x30);

    if (obj == NULL) {
        pl->field_0x958->field_0x34 = NULL;
    } else {
        pl->field_0x958->field_0x34 = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(8), 0x47, ESP_DATALOAD_FLG_1);
    }
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep10_init;
    WeaponMoveFunc = PlRifleMove;
    ObjInitFunc[0x30] = ObjHkSniper_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x30] = NULL;
}

extern "C" void _unresolved()
{
}
