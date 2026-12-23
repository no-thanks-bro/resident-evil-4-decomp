#include "new.h"
#include "light.h"
#include "weapon.h"
#include "global.h"
#include "eff_sys.h"
#include "est.h"
#include "item.h"
#include "motion.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"

class cObjMagnum : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();
};

void Wep15_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x2C);

    if (obj != NULL) {
        pl->field_0x958->field_0x34 = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x4C, ESP_DATALOAD_FLG_1);
    }
}

void ObjMagnum_init(cObj* obj)
{
    new (obj) cObjMagnum;
}

void cObjMagnum::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (modelInit(WepData(6), WepData(5))) {
        atari_info.flag &= ~0x300;
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        field_0x410 = (cModel*)model;
        SetDataAdr(field_0x3f0, WepData(52));
        resetMotion();
        field_0x408 = 32;
        field_0x409 = 32;
        field_0x40a = 32;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjMagnum::moveFire()
{
    if (field_0x417 == 0) {
        MotionSetCore(this, &motion, (void*)WepData(50), NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        SndCall(2, 2, &pos, 0, 0, NULL);
        SndCall(2, 4, &pos, 0, 0, NULL);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x4C, 0, 0, 10, NULL, NULL);
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        STA_ON(STATUS_FLAG_08);
        field_0x417 = 1;
    }
}

void cObjMagnum::moveReload()
{
    if (field_0x417 == 0) {
        u32 mot;
        u16 se;

        switch (pG->field_0x7eec) {
        default:
            mot = WepData(51);
            break;
        case 1:
            mot = WepData(54);
            break;
        case 2:
            mot = WepData(53);
            break;
        }
        motionSet(mot, 0, 0, 1, 0);
        switch (pG->field_0x7eec) {
        default:
            se = 0x16;
            break;
        case 1:
            se = 0x20;
            break;
        case 2:
            se = 0x18;
            break;
        }
        field_0x41c = SndCall(2, se, &parts->world, 0, 0, NULL);
        field_0x417 = 1;
    } else if (MotionCheckCrossFrame(&motion, 34.0f)) {
        ItemMgr.reload();
    }
}

void cObjMagnum::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(11);
    pl->field_0x528[0x01] = WepData(12);
    pl->field_0x528[0x02] = WepData(17);
    pl->field_0x528[0x03] = WepData(18);
    pl->field_0x528[0x06] = WepData(21);
    pl->field_0x528[0x07] = WepData(22);
    pl->field_0x528[0x08] = WepData(19);
    pl->field_0x528[0x09] = WepData(20);
    pl->field_0x528[0x0A] = WepData(19);
    pl->field_0x528[0x0B] = WepData(23);
    pl->field_0x528[0x0C] = WepData(24);
    pl->field_0x528[0x0D] = WepData(13);
    pl->field_0x528[0x0E] = WepData(14);
    pl->field_0x528[0x0F] = WepData(15);
    pl->field_0x528[0x10] = WepData(16);
    pl->field_0x528[0x39] = WepData(25);
    pl->field_0x528[0x3A] = WepData(26);
    pl->field_0x528[0x3D] = DataAdr(pG->field_0x58, 93);
    pl->field_0x528[0x41] = WepData(27);
    pl->field_0x528[0x42] = WepData(28);
    pl->field_0x528[0x3F] = WepData(29);
    pl->field_0x528[0x40] = WepData(30);
    pl->field_0x528[0x5D] = WepData(31);
    pl->field_0x528[0x5E] = WepData(32);
    pl->field_0x528[0x57] = WepData(49);
    pl->field_0x528[0x5B] = WepData(48);
    setHand();
}

void cObjMagnum::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(8));
    pl->setRightHand(1);
    pl->setLeftHand(WepData(9));
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep15_init;
    WeaponMoveFunc = PlHandgunMove;
    ObjInitFunc[0x2C] = ObjMagnum_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x2C] = NULL;
}

extern "C" void _unresolved()
{
}
