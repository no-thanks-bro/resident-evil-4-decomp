/* The Rocket Launcher in Leon's hand. */
#include "new.h"
#include "light.h"
#include "flag.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep13_init(cPlayer* pl)
{
    Flg_off(&pl->pl_flag, 21);

    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_LAUNCHER);

    obj->init(pl);
    pl->wep->obj = obj;
    obj->setMotion(pl);
    EspDataLoad(WepData(6), 0x4A, ESP_DATALOAD_FLG_1);
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep13_init;
    WeaponMoveFunc = PlRocketMove;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
