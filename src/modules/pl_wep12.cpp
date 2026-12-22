#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

static cObjWep* Wep12_createObj(cPlayer* pl);

void Wep12_init(cPlayer* pl)
{
    cObjWep* obj = Wep12_createObj(pl);

    if (IsValidAdr(obj)) {
        pl->field_0x958->field_0x34 = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x49, ESP_DATALOAD_FLG_1);
    }
}

static cObjWep* Wep12_createObj(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x25);

    obj->init(pl);
    return obj;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep12_init;
    WeaponMoveFunc = PlMachineMove;
    ObjInitFunc[0x25] = ObjTompson_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x25] = NULL;
}

extern "C" void _unresolved()
{
}
