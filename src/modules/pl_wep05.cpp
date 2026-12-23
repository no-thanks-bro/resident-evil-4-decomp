/* The Broken Butterfly in Leon's hand. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep05_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_CIVILIAN);

    if (IsValidAdr(obj)) {
        pl->wep->obj = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x3C, ESP_DATALOAD_FLG_1);
    }
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep05_init;
    WeaponMoveFunc = PlHandgunMove;
    ObjInitFunc[cObjMgr::ID_CIVILIAN] = ObjCivilian_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_CIVILIAN] = NULL;
}

extern "C" void _unresolved()
{
}
