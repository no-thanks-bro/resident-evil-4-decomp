/* The Handgun in Leon's hand; the module also holds the Red9 and its stock. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"

void Wep02_init(cPlayer* pl)
{
    u32 id;

    switch (pG->wep_no) {
    case WEP_RUGER:
    default:
        id = 0x21;
        break;
    case WEP_MAUSER:
        id = 0x27;
        break;
    }

    cObjWep* obj = (cObjWep*)ObjMgr.createBack(id);

    if (obj != NULL) {
        pl->wep->obj = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x39, ESP_DATALOAD_FLG_1);
    }
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep02_init;
    WeaponMoveFunc = PlHandgunMove;
    ObjInitFunc[cObjMgr::ID_RUGER] = ObjRuger_init;
    ObjInitFunc[cObjMgr::ID_MAUSER] = ObjMauser_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_RUGER] = NULL;
    ObjInitFunc[cObjMgr::ID_MAUSER] = NULL;
}

extern "C" void _unresolved()
{
}
