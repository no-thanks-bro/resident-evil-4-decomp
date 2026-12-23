#include "new.h"
#include "light.h"
#include "weapon.h"
#include "global.h"
#include "eff_sys.h"
#include "est.h"
#include "item.h"
#include "motion.h"
#include "obj10.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"

/* The same weapon as in obj_hksniper.cpp, in the same module as its player functions. */
class cObjHkSniper : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();
};

static void ObjHkSniper47_init(cObj* obj);

void Wep47_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x30);

    if (obj == NULL) {
        pl->field_0x958->field_0x34 = NULL;
    } else {
        pl->field_0x958->field_0x34 = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(8), 0x47, ESP_DATALOAD_FLG_1);
    }
}

static void ObjHkSniper47_init(cObj* obj)
{
    new (obj) cObjHkSniper;
}

void cObjHkSniper::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (!modelInit(WepData(10), WepData(9))) {
        ObjMgr.destroy(this);
        return;
    }
    atari_info.off();
    parts->parent = model->getPartsPtr(10);
    light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
    field_0x410 = (cModel*)model;
    SetDataAdr(field_0x3f0, WepData(34));
    resetMotion();
    setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
}

void cObjHkSniper::moveFire()
{
    if (field_0x417 == 0) {
        motion.data = NULL;
        SndCall(2, 0, &parts->world, 0, 0, NULL);
        SndCall(2, 4, &parts->world, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
        field_0x417 = 1;
    }
}

void cObjHkSniper::moveReload()
{
    if (field_0x417 == 0) {
        u32 mot;
        u16 se;

        switch (pG->field_0x7eec) {
        default:
            mot = WepData(33);
            break;
        case 1:
            mot = WepData(37);
            break;
        case 2:
            mot = WepData(38);
            break;
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        switch (pG->field_0x7eec) {
        default:
            se = 2;
            break;
        case 1:
            se = 0x20;
            break;
        case 2:
            se = 0x21;
            break;
        }
        field_0x41c = SndCall(2, se, &parts->world, 0, 0, NULL);
        field_0x417 = 1;
    }
    if (MotionCheckCrossFrame(&motion, 34.0f)) {
        ItemMgr.reload();
    }
}

void cObjHkSniper::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(14);
    pl->field_0x528[0x01] = 0;
    pl->field_0x528[0x02] = WepData(17);
    pl->field_0x528[0x03] = WepData(41);
    pl->field_0x528[0x06] = WepData(19);
    pl->field_0x528[0x07] = WepData(43);
    pl->field_0x528[0x08] = WepData(18);
    pl->field_0x528[0x09] = WepData(42);
    pl->field_0x528[0x0B] = WepData(24);
    pl->field_0x528[0x0C] = WepData(44);
    pl->field_0x528[0x0D] = WepData(15);
    pl->field_0x528[0x0E] = WepData(39);
    pl->field_0x528[0x0F] = WepData(16);
    pl->field_0x528[0x10] = WepData(40);
    pl->field_0x528[0x5B] = WepData(31);
    pl->field_0x528[0x57] = WepData(32);
    pl->field_0x528[0x39] = WepData(58);
    pl->field_0x528[0x3A] = WepData(59);
    pl->field_0x528[0x3D] = DataAdr(pG->field_0x58, 93);
    pl->field_0x528[0x41] = WepData(60);
    pl->field_0x528[0x42] = WepData(61);
    pl->field_0x528[0x3F] = WepData(56);
    pl->field_0x528[0x40] = WepData(57);
    setHand();
}

void cObjHkSniper::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(13));
    pl->setRightHand(1);
    pl->setLeftHand(2);
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep47_init;
    WeaponMoveFunc = PlRifleMove;
    ObjInitFunc[0x30] = ObjHkSniper47_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x30] = NULL;
}

extern "C" void _unresolved()
{
}
