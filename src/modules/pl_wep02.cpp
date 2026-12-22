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

    switch (pG->field_0x7ee2) {
    case 2:
    default:
        id = 0x21;
        break;
    case 3:
        id = 0x27;
        break;
    }

    cObjWep* obj = (cObjWep*)ObjMgr.createBack(id);

    if (obj != NULL) {
        pl->field_0x958->field_0x34 = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x39, ESP_DATALOAD_FLG_1);
    }
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep02_init;
    WeaponMoveFunc = PlHandgunMove;
    ObjInitFunc[0x21] = ObjRuger_init;
    ObjInitFunc[0x27] = ObjMauser_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x21] = NULL;
    ObjInitFunc[0x27] = NULL;
}

extern "C" void _unresolved()
{
}
