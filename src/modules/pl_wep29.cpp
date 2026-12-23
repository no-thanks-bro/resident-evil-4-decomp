/* The TMP in the hand of Hunk or Wesker. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep29_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_MACHINEGUN);

    if (obj != NULL) {
        pl->wep->obj = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x48, ESP_DATALOAD_FLG_1);
    }
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep29_init;
    WeaponMoveFunc = PlMachineMove;
    ObjInitFunc[cObjMgr::ID_MACHINEGUN] = ObjMachinegun_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_MACHINEGUN] = NULL;
}

extern "C" void _unresolved()
{
}
