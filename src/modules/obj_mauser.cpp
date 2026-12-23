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

class cObjMauser : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveReady();
    virtual void moveFire();
    virtual void moveDown();
    virtual void moveReload();
    virtual void setHand();

    void setCartridge();
    void setPin();

    static const u8 ShotFrame[3];
};

const u8 cObjMauser::ShotFrame[3] = { 14, 12, 10 };

static float reload_frame;
static float pin_frame;

void ObjMauser_init(cObj* obj)
{
    new (obj) cObjMauser;
}

void cObjMauser::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };
    u32 data;

    switch (pG->field_0x7ee3) {
    default:
        data = WepData(6);
        field_0x414 = 0x25;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
        break;
    case 2:
        data = WepData(7);
        field_0x414 = 0x26;
        setAbility(5.73f / 5.0f, 2.86f / 5.0f, 0.1432f, 0.1432f);
        break;
    }
    if (modelInit(data, WepData(5))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1, 0, 0);
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        field_0x410 = (cModel*)model;
        field_0x408 = ShotFrame[0];
        field_0x409 = ShotFrame[1];
        field_0x40a = ShotFrame[2];
        SetDataAdr(field_0x3f0, WepData(52));
        SetDataAdr(field_0x3f4, WepData(56));
        resetMotion();
    }
}

void cObjMauser::moveReady()
{
    if (field_0x417 == 0) {
        MotionSetCore(this, &motion, (void*)WepData(59), NULL, 0, 0, 0);
        field_0x417 = 1;
    } else if (MotionGetState(this)) {
        field_0x416 = 0;
        field_0x417 = 0;
    }
}

void cObjMauser::moveFire()
{
    if (field_0x417 == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(50);
        } else {
            mot = WepData(55);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        SndCall(2, 2, &pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x39, 0, 0, 10, NULL, NULL);
        setCartridge();
        VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
        field_0x417 = 1;
    }
    if (MotionGetState(this)) {
        field_0x416 = 0;
        field_0x417 = 0;
    }
}

void cObjMauser::moveDown()
{
    if (field_0x417 == 0) {
        MotionSetCore(this, &motion, (void*)WepData(60), NULL, 0, 0, 0);
        field_0x417 = 1;
    } else if (MotionGetState(this)) {
        field_0x416 = 0;
        field_0x417 = 0;
    }
}

void cObjMauser::setCartridge()
{
    cParts* hand = pPL->getPartsPtr(10);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -109.0f;
    pos.y = -22.0f;
    pos.z = 90.0f;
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
    obj = SetObj10(WepData(8), WepData(9), &pos, &ang, &speed, 10.0f, 50.0f, 30, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 1;
    }
}

void cObjMauser::moveReload()
{
    if (field_0x417 == 0) {
        u32 mot;
        u16 se;

        if (pG->field_0x7ee3 != 2) {
            if (ItemMgr.bulletNum()) {
                switch (pG->field_0x7eec) {
                default:
                    mot = WepData(54);
                    reload_frame = 44.0f;
                    pin_frame = 55.0f;
                    break;
                case 1:
                    mot = WepData(65);
                    reload_frame = 34.0f;
                    pin_frame = 51.0f;
                    break;
                case 2:
                    mot = WepData(66);
                    reload_frame = 24.0f;
                    pin_frame = 39.0f;
                    break;
                }
            } else {
                switch (pG->field_0x7eec) {
                default:
                    mot = WepData(51);
                    reload_frame = 44.0f;
                    pin_frame = 55.0f;
                    break;
                case 1:
                    mot = WepData(63);
                    reload_frame = 34.0f;
                    pin_frame = 51.0f;
                    break;
                case 2:
                    mot = WepData(64);
                    reload_frame = 24.0f;
                    pin_frame = 39.0f;
                    break;
                }
            }
        } else {
            if (ItemMgr.bulletNum()) {
                switch (pG->field_0x7eec) {
                default:
                    mot = WepData(54);
                    reload_frame = 44.0f;
                    pin_frame = 55.0f;
                    break;
                case 1:
                    mot = WepData(65);
                    reload_frame = 34.0f;
                    pin_frame = 51.0f;
                    break;
                case 2:
                    mot = WepData(66);
                    reload_frame = 24.0f;
                    pin_frame = 39.0f;
                    break;
                }
            } else {
                switch (pG->field_0x7eec) {
                default:
                    mot = WepData(51);
                    reload_frame = 44.0f;
                    pin_frame = 55.0f;
                    break;
                case 1:
                    mot = WepData(63);
                    reload_frame = 34.0f;
                    pin_frame = 51.0f;
                    break;
                case 2:
                    mot = WepData(64);
                    reload_frame = 24.0f;
                    pin_frame = 39.0f;
                    break;
                }
            }
        }
        switch (pG->field_0x7eec) {
        default:
            se = 0x16;
            break;
        case 1:
            se = 0x20;
            break;
        case 2:
            se = 0x21;
            break;
        }
        motionSet(mot, 0, 0, 1, 0);
        field_0x41c = SndCall(2, se, &getPartsPtr(0)->world, 0, 0, NULL);
        field_0x417 = 1;
    }
    if (MotionCheckCrossFrame(&motion, reload_frame)) {
        ItemMgr.reload();
    }
    if (MotionCheckCrossFrame(&motion, pin_frame)) {
        setPin();
    }
}

void cObjMauser::setPin()
{
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -270.0f;
    pos.y = 0.0f;
    pos.z = 100.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    speed.x = 1.0f;
    speed.y = 40.0f;
    speed.z = 40.0f;
    speed.x += fRand1_1() * 5.0f;
    speed.y += fRand1_1() * 5.0f;
    speed.z += fRand1_1() * 5.0f;
    PSMTXMultVecSR(parts->field_0x10, &speed, &speed);
    obj = SetObj10(WepData(67), WepData(68), &pos, &ang, &speed, 8.0f, 50.0f, 30, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 1;
    }
}

void cObjMauser::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(11);
    pl->field_0x528[0x01] = WepData(12);
    pl->field_0x528[0x02] = WepData(17);
    pl->field_0x528[0x03] = WepData(18);
    pl->field_0x528[0x06] = WepData(21);
    pl->field_0x528[0x07] = WepData(22);
    pl->field_0x528[0x08] = WepData(19);
    pl->field_0x528[0x09] = WepData(20);
    pl->field_0x528[0x0B] = WepData(23);
    pl->field_0x528[0x0C] = WepData(24);
    pl->field_0x528[0x0D] = WepData(13);
    pl->field_0x528[0x0E] = WepData(14);
    pl->field_0x528[0x0F] = WepData(15);
    pl->field_0x528[0x10] = WepData(16);
    pl->field_0x528[0x5B] = WepData(48);
    pl->field_0x528[0x57] = WepData(49);
    pl->field_0x528[0x39] = WepData(25);
    pl->field_0x528[0x3A] = WepData(26);
    pl->field_0x528[0x3D] = DataAdr(pG->field_0x58, 93);
    pl->field_0x528[0x41] = WepData(27);
    pl->field_0x528[0x42] = WepData(28);
    pl->field_0x528[0x3F] = WepData(29);
    pl->field_0x528[0x40] = WepData(30);
    pl->field_0x528[0x5D] = WepData(31);
    pl->field_0x528[0x5E] = WepData(32);
    setHand();
}

void cObjMauser::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(10));
    pl->setRightHand(1);
    pl->setLeftHand(4);
}
