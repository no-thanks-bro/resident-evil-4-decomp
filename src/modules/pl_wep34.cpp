#include "weapon.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"

static cObjWep* Hand_create(cPlayer* pl);

void Wep34_init(cPlayer* pl)
{
    cObjWep* obj = Hand_create(pl);

    if (obj != NULL) {
        pl->field_0x958->field_0x34 = obj;
        obj->setMotion(pl);
    }
}

void Wep34_move(cPlayer* pl)
{
}

static cObjWep* Hand_create(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x3D);

    obj->init(pl);
    pl->body->initWepHand(WepCommonData(17));
    pl->setRightHand(1);
    pl->setLeftHand(0);
    return obj;
}

void ObjHand_init(cObj* obj)
{
    new (obj) cObjHand;
}

void cObjHand::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(4);
    pl->field_0x528[0x02] = WepData(5);
    pl->field_0x528[0x03] = WepData(11);
    pl->field_0x528[0x08] = WepData(6);
    pl->field_0x528[0x09] = WepData(12);
    pl->field_0x528[0x06] = WepData(7);
    pl->field_0x528[0x07] = WepData(13);
    pl->field_0x528[0x0B] = WepData(8);
    pl->field_0x528[0x0C] = WepData(14);
    pl->field_0x528[0x0D] = WepData(9);
    pl->field_0x528[0x0E] = WepData(15);
    pl->field_0x528[0x0F] = WepData(10);
    pl->field_0x528[0x10] = WepData(16);
    pl->field_0x528[0x3D] = DataAdr(pG->field_0x58, 93);
    pl->field_0x528[0x3F] = WepData(17);
    pl->field_0x528[0x40] = WepData(18);
    pl->field_0x528[0x39] = WepData(19);
    pl->field_0x528[0x3A] = WepData(20);
    pl->field_0x528[0x41] = WepData(21);
    pl->field_0x528[0x42] = WepData(22);
    pl->field_0x528[0x5B] = WepData(23);
    pl->field_0x528[0x57] = 0;
}

void cObjHand::setHand()
{
    cPlayer* pl = pPL;

    pl->setRightHand(1);
    pl->setLeftHand(0);
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep34_init;
    WeaponMoveFunc = Wep34_move;
    ObjInitFunc[0x3D] = ObjHand_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x3D] = NULL;
}

extern "C" void _unresolved()
{
}
