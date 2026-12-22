#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

static cObjWep* Wep09_createObj(cPlayer* pl);

void Wep09_init(cPlayer* pl)
{
    cObjWep* obj = Wep09_createObj(pl);

    if (IsValidAdr(obj)) {
        pl->field_0x958->field_0x34 = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(8), 0x40, ESP_DATALOAD_FLG_1);
    }
}

static cObjWep* Wep09_createObj(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x28);

    obj->init(pl);
    return obj;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep09_init;
    WeaponMoveFunc = PlRifleMove;
    ObjInitFunc[0x28] = ObjSniper_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x28] = NULL;
}

extern "C" void _unresolved()
{
}
