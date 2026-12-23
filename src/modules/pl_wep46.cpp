/* A Rocket Launcher as pl_wep13; no table of the weapon files uses it. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep46_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_LAUNCHER);

    obj->init(pl);
    pl->wep->obj = obj;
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
