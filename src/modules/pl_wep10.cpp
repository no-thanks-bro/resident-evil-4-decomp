/* The semi-automatic Rifle in Leon's hand. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep10_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_HK_SNIPER);

    if (obj == NULL) {
        pl->wep->obj = NULL;
    } else {
        pl->wep->obj = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(8), 0x47, ESP_DATALOAD_FLG_1);
    }
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep10_init;
    WeaponMoveFunc = PlRifleMove;
    ObjInitFunc[cObjMgr::ID_HK_SNIPER] = ObjHkSniper_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_HK_SNIPER] = NULL;
}

extern "C" void _unresolved()
{
}
