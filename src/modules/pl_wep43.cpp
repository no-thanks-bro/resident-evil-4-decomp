/* The Handgun in Wesker's hand. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep43_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_RUGER);

    if (obj != NULL) {
        pl->wep->obj = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x39, ESP_DATALOAD_FLG_1);
    }
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep43_init;
    WeaponMoveFunc = PlHandgunMove;
    ObjInitFunc[cObjMgr::ID_RUGER] = ObjRuger_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_RUGER] = NULL;
}

extern "C" void _unresolved()
{
}
