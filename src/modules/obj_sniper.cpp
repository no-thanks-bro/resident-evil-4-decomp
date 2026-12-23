#include "weapon.h"
#include "global.h"
#include "est.h"
#include "item.h"
#include "motion.h"
#include "obj10.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"

class cObjSniper : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();

    void setCartridge();

    static const u8 ShotFrame[3];
};

const u8 cObjSniper::ShotFrame[3] = { 20, 0, 0 };

void ObjSniper_init(cObj* obj)
{
    new (obj) cObjSniper;
}

void cObjSniper::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    field_0x414 = 0x2E;
    if (!modelInit(WepData(10), WepData(9))) {
        ObjMgr.destroy(this);
        return;
    }
    atari_info.off();
    parts->parent = model->getPartsPtr(10);
    light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
    field_0x410 = (cModel*)model;
    be_flag |= 0x1000;
    SetDataAdr(field_0x3f0, WepData(35));
    resetMotion();
    field_0x408 = ShotFrame[0];
    field_0x409 = ShotFrame[1];
    field_0x40a = ShotFrame[2];
    setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
}

void cObjSniper::moveFire()
{
    if (field_0x417 == 0) {
        MotionSetCore(this, &motion, (void*)WepData(33), NULL, 0, 0, 0);
        motion.field_0xd8 = 1.0f;
        SndCall(2, 4, &getPartsPtr(0)->world, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        field_0x417 = 1;
    } else {
        if (MotionCheckCrossFrame(&motion, 14.0f)) {
            setCartridge();
        }
        if (MotionGetState(this)) {
            field_0x416 = 0;
            field_0x417 = 0;
        }
    }
}

void cObjSniper::setCartridge()
{
    cParts* hand = getPartsPtr(1);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -240.0f;
    pos.y = -20.0f;
    pos.z = 70.0f;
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
    obj = SetObj10(WepData(11), WepData(12), &pos, &ang, &speed, 10.0f, 50.0f, 40, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 1;
    }
}

void cObjSniper::moveReload()
{
    if (field_0x417 == 0) {
        u32 mot;
        u16 se;

        switch (pG->field_0x7eec) {
        default:
            mot = WepData(34);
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
        field_0x41c = SndCall(2, se, &getPartsPtr(0)->world, 0, 0, NULL);
        field_0x417 = 1;
    }
    if (MotionCheckCrossFrame(&motion, 10.0f)) {
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x40, 0, 0, 10, NULL, NULL);
        ItemMgr.reload();
    }
}

void cObjSniper::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(14);
    pl->field_0x528[0x02] = WepData(17);
    pl->field_0x528[0x03] = WepData(41);
    pl->field_0x528[0x06] = WepData(19);
    pl->field_0x528[0x07] = WepData(43);
    pl->field_0x528[0x08] = WepData(18);
    pl->field_0x528[0x09] = WepData(42);
    pl->field_0x528[0x0B] = WepData(24);
    pl->field_0x528[0x0C] = WepData(45);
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
    pl->body->initWepHand(WepData(13));
    pl->setRightHand(1);
    pl->setLeftHand(2);
}
