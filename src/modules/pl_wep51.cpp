/* The P.R.L. 412 in Leon's hand. */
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
        pl->wep->obj = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(6), 0x57, ESP_DATALOAD_FLG_1);
        obj->setHand();
    }
}

static cObjWep* Wep51_createObj(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_LASER);

    obj->init(pl);
    return obj;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep51_init;
    WeaponMoveFunc = Wep51_move;
    ObjInitFunc[cObjMgr::ID_LASER] = ObjLaser_init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
