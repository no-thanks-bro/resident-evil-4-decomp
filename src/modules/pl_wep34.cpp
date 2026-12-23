/* Ada without a weapon: her empty hand. */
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
        pl->wep->obj = obj;
        obj->setMotion(pl);
    }
}

void Wep34_move(cPlayer* pl)
{
}

static cObjWep* Hand_create(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_HAND);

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
    pl->mot_tbl[0x00] = WepData(4);
    pl->mot_tbl[0x02] = WepData(5);
    pl->mot_tbl[0x03] = WepData(11);
    pl->mot_tbl[0x08] = WepData(6);
    pl->mot_tbl[0x09] = WepData(12);
    pl->mot_tbl[0x06] = WepData(7);
    pl->mot_tbl[0x07] = WepData(13);
    pl->mot_tbl[0x0B] = WepData(8);
    pl->mot_tbl[0x0C] = WepData(14);
    pl->mot_tbl[0x0D] = WepData(9);
    pl->mot_tbl[0x0E] = WepData(15);
    pl->mot_tbl[0x0F] = WepData(10);
    pl->mot_tbl[0x10] = WepData(16);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x3F] = WepData(17);
    pl->mot_tbl[0x40] = WepData(18);
    pl->mot_tbl[0x39] = WepData(19);
    pl->mot_tbl[0x3A] = WepData(20);
    pl->mot_tbl[0x41] = WepData(21);
    pl->mot_tbl[0x42] = WepData(22);
    pl->mot_tbl[0x5B] = WepData(23);
    pl->mot_tbl[0x57] = 0;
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
    ObjInitFunc[cObjMgr::ID_HAND] = ObjHand_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_HAND] = NULL;
}

extern "C" void _unresolved()
{
}
