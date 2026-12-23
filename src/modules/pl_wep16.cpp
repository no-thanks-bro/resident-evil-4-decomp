/* The knife in Leon's hand. */
#include "new.h"
#include "light.h"
#include "weapon.h"
#include "eff_sys.h"
#include "motion.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "pl_event.h"
#include "pl_wep.h"
#include "player.h"

class cObjKnife : public cObjWep {
public:
    cObjKnife() {}
    virtual void setMotion(cPlayer* pl);
    virtual void setHand();

    void init();
};

void Wep16_init(cPlayer* pl)
{
    cObjKnife* obj = (cObjKnife*)ObjMgr.createBack(cObjMgr::ID_KNIFE);

    obj->init();
    pl->wep->obj = obj;
    ((cObjWep*)obj)->setMotion(pl);
    EspDataLoad(WepData(4), 0x4D, ESP_DATALOAD_FLG_1);
}

void cObjKnife::init()
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (modelInit(WepData(6), WepData(5))) {
        atari_info.off();
        parts->parent = pPL->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        parent_model = pPL;
        resetMotion();
        MotionSetCore(this, &motion, (void*)WepCommonData(27), NULL, 0, 0, 0);
    }
}

void ObjKnife_init(cObj* obj)
{
    new (obj) cObjKnife;
}

void cObjKnife::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(8);
    pl->mot_tbl[0x01] = 0;
    pl->mot_tbl[0x02] = WepData(9);
    pl->mot_tbl[0x03] = WepData(27);
    pl->mot_tbl[0x04] = WepData(9);
    pl->mot_tbl[0x05] = WepData(9);
    pl->mot_tbl[0x06] = WepData(12);
    pl->mot_tbl[0x07] = WepData(29);
    pl->mot_tbl[0x08] = WepData(10);
    pl->mot_tbl[0x09] = WepData(28);
    pl->mot_tbl[0x0A] = WepData(10);
    pl->mot_tbl[0x0B] = WepData(13);
    pl->mot_tbl[0x0C] = WepData(30);
    pl->mot_tbl[0x0D] = WepData(14);
    pl->mot_tbl[0x0E] = WepData(31);
    pl->mot_tbl[0x0F] = WepData(15);
    pl->mot_tbl[0x10] = WepData(32);
    pl->mot_tbl[0x12] = WepData(12);
    pl->mot_tbl[0x13] = WepData(12);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    setHand();
}

void cObjKnife::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(7));
    pl->setRightHand(1);
    pl->setLeftHand(0);
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep16_init;
    WeaponMoveFunc = PlKnifeMove;
    ObjInitFunc[cObjMgr::ID_KNIFE] = ObjKnife_init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
