#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

static cObjWep* Wep51_createObj(cPlayer* pl);

void Wep51_init(cPlayer* pl)
{
    cObjWep* obj = Wep51_createObj(pl);

    if (IsValidAdr(obj)) {
        pl->field_0x958->field_0x34 = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(6), 0x57, ESP_DATALOAD_FLG_1);
        obj->setHand();
    }
}

static cObjWep* Wep51_createObj(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x42);

    obj->init(pl);
    return obj;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep51_init;
    WeaponMoveFunc = Wep51_move;
    ObjInitFunc[0x42] = ObjLaser_init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
