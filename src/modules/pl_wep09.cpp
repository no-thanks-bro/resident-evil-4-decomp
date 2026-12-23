/* The Rifle in Leon's hand. */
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
        pl->wep->obj = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(8), 0x40, ESP_DATALOAD_FLG_1);
    }
}

static cObjWep* Wep09_createObj(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_SNIPER);

    obj->init(pl);
    return obj;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep09_init;
    WeaponMoveFunc = PlRifleMove;
    ObjInitFunc[cObjMgr::ID_SNIPER] = ObjSniper_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_SNIPER] = NULL;
}

extern "C" void _unresolved()
{
}
