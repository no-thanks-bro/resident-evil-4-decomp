/* The Chicago Typewriter in Leon's hand. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

static cObjWep* Wep12_createObj(cPlayer* pl);

void Wep12_init(cPlayer* pl)
{
    cObjWep* obj = Wep12_createObj(pl);

    if (IsValidAdr(obj)) {
        pl->wep->obj = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x49, ESP_DATALOAD_FLG_1);
    }
}

static cObjWep* Wep12_createObj(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_TOMPSON);

    obj->init(pl);
    return obj;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep12_init;
    WeaponMoveFunc = PlMachineMove;
    ObjInitFunc[cObjMgr::ID_TOMPSON] = ObjTompson_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_TOMPSON] = NULL;
}

extern "C" void _unresolved()
{
}
