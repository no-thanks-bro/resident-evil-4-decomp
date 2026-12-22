#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep46_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x23);

    obj->init(pl);
    pl->field_0x958->field_0x34 = obj;
    obj->setMotion(pl);
    EspDataLoad(WepData(6), 0x4A, ESP_DATALOAD_FLG_1);
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep46_init;
    WeaponMoveFunc = PlRocketMove;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
