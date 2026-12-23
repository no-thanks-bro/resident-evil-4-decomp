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
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"

class cObjShotgun : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();

    void setCartridge();
};

void Wep48_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x2B);

    if (obj != NULL) {
        pl->field_0x958->field_0x34 = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x3E, ESP_DATALOAD_FLG_1);
    }
}

void ObjShotgun_init(cObj* obj)
{
    new (obj) cObjShotgun;
}

void cObjShotgun::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (modelInit(WepData(5), WepData(6))) {
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        field_0x410 = (cModel*)model;
        field_0x414 = 0x2C;
        SetDataAdr(field_0x3f0, WepData(49));
        resetMotion();
        field_0x408 = 46;
        field_0x409 = 46;
        field_0x40a = 46;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjShotgun::moveFire()
{
    if (field_0x417 == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(48);
        } else {
            mot = WepData(50);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
        STA_ON(STATUS_FLAG_08);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x3E, 0, 0, 10, NULL, NULL);
        field_0x417 = 1;
    } else {
        if (MotionCheckCrossFrame(&motion, 20.0f)) {
            setCartridge();
            SndCall(2, 2, &getPartsPtr(0)->world, 0, 0, NULL);
        }
        if (MotionGetState(this)) {
            field_0x416 = 0;
            field_0x417 = 0;
        }
    }
}

void cObjShotgun::moveReload()
{
    static const float reload_frame[3] = { 30.0f, 26.0f, 17.0f };
    static const float shell_frame[3][2] = { { 20.0f, 36.0f }, { 20.0f, 36.0f }, { 20.0f, 36.0f } };
    static const float pump_frame[3] = { 59.0f, 57.0f, 40.0f };
    u8 level = pG->field_0x7eec;
    int i;

    if (field_0x417 == 0) {
        u32 mot;

        switch (level) {
        default:
            mot = WepData(43);
            break;
        case 1:
            mot = WepData(45);
            break;
        case 2:
            mot = WepData(47);
            break;
        }
        motionSet(mot, 0, 0, 0, 0);
        field_0x417 = 1;
    } else {
        if (MotionCheckCrossFrame(&motion, reload_frame[level])) {
            ItemMgr.reload();
        }
        for (i = 0; i < 2; i++) {
            if (MotionCheckCrossFrame(&motion, shell_frame[level][i])) {
                u16 se;

                switch (level) {
                default:
                    se = 7;
                    break;
                case 1:
                    se = 0x20;
                    break;
                case 2:
                    se = 0x21;
                    break;
                }
                field_0x41c = SndCall(2, se, &parts->world, 0, 0, NULL);
            }
        }
        if (MotionCheckCrossFrame(&motion, pump_frame[level])) {
            SndCall(2, 2, &getPartsPtr(0)->world, 0, 0, NULL);
        }
        if (MotionGetState(this)) {
            field_0x416 = 0;
            field_0x417 = 0;
        }
    }
}

void cObjShotgun::setCartridge()
{
    cParts* hand = pPL->getPartsPtr(10);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -201.0f;
    pos.y = -6.9f;
    pos.z = 1.8f;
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
    obj = SetObj10(WepData(8), WepData(9), &pos, &ang, &speed, 10.0f, 50.0f, 40, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 1;
    }
}

void cObjShotgun::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(10);
    pl->field_0x528[0x01] = WepData(11);
    pl->field_0x528[0x02] = WepData(16);
    pl->field_0x528[0x03] = WepData(17);
    pl->field_0x528[0x06] = WepData(20);
    pl->field_0x528[0x07] = WepData(21);
    pl->field_0x528[0x08] = WepData(18);
    pl->field_0x528[0x09] = WepData(19);
    pl->field_0x528[0x0A] = WepData(18);
    pl->field_0x528[0x0B] = WepData(22);
    pl->field_0x528[0x0C] = WepData(23);
    pl->field_0x528[0x0D] = WepData(12);
    pl->field_0x528[0x0E] = WepData(13);
    pl->field_0x528[0x0F] = WepData(14);
    pl->field_0x528[0x10] = WepData(15);
    pl->field_0x528[0x12] = WepData(20);
    pl->field_0x528[0x13] = WepData(20);
    pl->field_0x528[0x5B] = WepData(51);
    pl->field_0x528[0x57] = WepData(52);
    pl->field_0x528[0x39] = 0;
    pl->field_0x528[0x3A] = 0;
    pl->field_0x528[0x3D] = 0;
    pl->field_0x528[0x41] = 0;
    pl->field_0x528[0x42] = 0;
    pl->field_0x528[0x3F] = 0;
    pl->field_0x528[0x40] = 0;
    pl->field_0x528[0x5D] = WepData(28);
    pl->field_0x528[0x5E] = WepData(29);
    setHand();
}

void cObjShotgun::setHand()
{
    cPlayer* pl = pPL;

    if (pG->field_0x7eeb == 3) {
        pl->body->initWepHand(WepData(53));
    } else if (pG->field_0x7eeb == 1) {
        pl->body->initWepHand(WepData(7));
    } else {
        pl->body->initWepHand(WepData(7));
    }
    pl->setRightHand(1);
    pl->setLeftHand(5);
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep48_init;
    WeaponMoveFunc = PlShotgunMove;
    ObjInitFunc[0x2B] = ObjShotgun_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x2B] = NULL;
}

extern "C" void _unresolved()
{
}
