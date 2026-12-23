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

/* The weapon of obj_tompson.cpp in Ada's hands */
class cObjTompsonAda : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual int reloadable();
    virtual void interrupt();

    void setCartridge();
};

static cObjWep* TompsonAda_create(cPlayer* pl);

void Wep49_init(cPlayer* pl)
{
    cObjWep* obj = TompsonAda_create(pl);

    if (IsValidAdr(obj)) {
        pl->field_0x958->field_0x34 = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x49, ESP_DATALOAD_FLG_1);
    }
}

static cObjWep* TompsonAda_create(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x25);

    obj->init(pl);
    return obj;
}

void ObjTompsonAda_init(cObj* obj)
{
    new (obj) cObjTompsonAda;
}

void cObjTompsonAda::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (modelInit(WepData(6), WepData(5))) {
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        field_0x410 = (cModel*)model;
        field_0x414 = 0x34;
        SetDataAdr(field_0x3f0, WepData(41));
        resetMotion();
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjTompsonAda::moveFire()
{
    if (field_0x417 == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(39);
        } else {
            mot = WepData(42);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x49, 0, 0, 0, this, NULL);
        SndCall(2, 0, &parts->world, 0, 0, NULL);
        SndCall(2, 0x15, &pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        setCartridge();
        VibSetData(DataAdr(pG->field_0x50, 7), 10, 1);
        field_0x417 = 1;
    }
}

void cObjTompsonAda::moveReload()
{
    static const float reload_frame[3] = { 40.0f, 34.0f, 28.0f };

    if (field_0x417 == 0) {
        u32 mot;
        u16 se;

        switch (pG->field_0x7eec) {
        default:
            mot = WepData(40);
            break;
        case 1:
            mot = WepData(43);
            break;
        case 2:
            mot = WepData(44);
            break;
        }
        motionSet(mot, 0, 0, 1, 0);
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
    } else if (MotionCheckCrossFrame(&motion, reload_frame[pG->field_0x7eec])) {
        ItemMgr.reload();
    }
}

void cObjTompsonAda::setCartridge()
{
    cParts* hand = pPL->getPartsPtr(10);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -216.0f;
    pos.y = -24.0f;
    pos.z = 105.9f;
    PSMTXMultVec(hand->field_0x10, &pos, &pos);
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    speed.x = 3.0f;
    speed.y = 60.0f;
    speed.z = 60.0f;
    speed.x += fRand1_1() * 15.0f;
    speed.y += fRand1_1() * 15.0f;
    speed.z += fRand1_1() * 15.0f;
    PSMTXMultVecSR(hand->field_0x10, &speed, &speed);
    obj = SetObj10(WepData(10), WepData(11), &pos, &ang, &speed, 10.0f, 50.0f, 40, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 1;
    }
}

void cObjTompsonAda::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(13);
    pl->field_0x528[0x01] = 0;
    pl->field_0x528[0x02] = WepData(18);
    pl->field_0x528[0x03] = WepData(19);
    pl->field_0x528[0x06] = WepData(22);
    pl->field_0x528[0x07] = WepData(23);
    pl->field_0x528[0x08] = WepData(20);
    pl->field_0x528[0x09] = WepData(21);
    pl->field_0x528[0x0B] = WepData(24);
    pl->field_0x528[0x0C] = WepData(25);
    pl->field_0x528[0x0D] = WepData(14);
    pl->field_0x528[0x0E] = WepData(15);
    pl->field_0x528[0x0F] = WepData(16);
    pl->field_0x528[0x10] = WepData(17);
    pl->field_0x528[0x5D] = 0;
    pl->field_0x528[0x5E] = 0;
    pl->field_0x528[0x5B] = WepData(37);
    pl->field_0x528[0x57] = WepData(38);
    pl->field_0x528[0x52] = WepData(41);
    pl->field_0x528[0x39] = 0;
    pl->field_0x528[0x3A] = 0;
    pl->field_0x528[0x3D] = 0;
    pl->field_0x528[0x41] = 0;
    pl->field_0x528[0x42] = 0;
    pl->field_0x528[0x3F] = 0;
    pl->field_0x528[0x40] = 0;
    if (pG->field_0x7eeb == 3) {
        pl->body->initWepHand(WepData(59));
    } else if (pG->field_0x7eeb == 1) {
        pl->body->initWepHand(WepData(58));
    } else {
        pl->body->initWepHand(WepData(12));
    }
    pl->setRightHand(1);
    pl->setLeftHand(8);
}

int cObjTompsonAda::reloadable()
{
    return 0;
}

void cObjTompsonAda::interrupt()
{
    cObjWep::interrupt();
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep49_init;
    WeaponMoveFunc = PlMachineMove;
    ObjInitFunc[0x25] = ObjTompsonAda_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x25] = NULL;
}

extern "C" void _unresolved()
{
}
