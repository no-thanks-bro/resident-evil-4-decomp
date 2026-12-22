#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep05_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x2E);

    if (IsValidAdr(obj)) {
        pl->field_0x958->field_0x34 = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x3C, ESP_DATALOAD_FLG_1);
    }
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep05_init;
    WeaponMoveFunc = PlHandgunMove;
    ObjInitFunc[0x2E] = ObjCivilian_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x2E] = NULL;
}

extern "C" void _unresolved()
{
}
