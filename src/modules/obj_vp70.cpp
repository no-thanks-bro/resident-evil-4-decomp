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

class cObjVp70 : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveReady();
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();

    void setCartridge();

    static const u8 ShotFrame[3];
};

const u8 cObjVp70::ShotFrame[3] = { 14, 12, 10 };

void ObjVp70_init(cObj* obj)
{
    new (obj) cObjVp70;
}

void cObjVp70::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (modelInit(WepData(6), WepData(5))) {
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        field_0x410 = (cModel*)model;
        field_0x414 = 3;
        SetDataAdr(field_0x3f0, WepData(54));
        SetDataAdr(field_0x3f4, WepData(56));
        resetMotion();
        field_0x408 = ShotFrame[0];
        field_0x409 = ShotFrame[1];
        field_0x40a = ShotFrame[2];
        setAbility(5.73f / 5.0f, 2.86f / 5.0f, 0.1432f, 0.1432f);
    }
}

void cObjVp70::moveReady()
{
    if (field_0x417 == 0) {
        MotionSetCore(this, &motion, (void*)WepData(57), NULL, 0, 0, 0);
        field_0x417 = 1;
    } else if (MotionGetState(this)) {
        field_0x416 = 0;
        field_0x417 = 0;
    }
}

void cObjVp70::moveFire()
{
    if (field_0x417 == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(53);
        } else {
            mot = WepData(55);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x4E, 0, 0, 10, NULL, NULL);
        setCartridge();
        VibSetData(DataAdr(pG->field_0x50, 7), 10, 1);
        field_0x417 = 1;
    }
}

void cObjVp70::moveReload()
{
    static const float reload_frame[3] = { 32.0f, 27.0f, 19.0f };

    if (field_0x417 == 0) {
        u32 mot;
        u16 se;

        if (ItemMgr.bulletNum()) {
            switch (pG->field_0x7eec) {
            default:
                mot = WepData(38);
                break;
            case 1:
                mot = WepData(43);
                break;
            case 2:
                mot = WepData(44);
                break;
            }
        } else {
            switch (pG->field_0x7eec) {
            default:
                mot = WepData(37);
                break;
            case 1:
                mot = WepData(40);
                break;
            case 2:
                mot = WepData(41);
                break;
            }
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
            se = 0x21;
            break;
        }
        field_0x41c = SndCall(2, se, &getPartsPtr(0)->world, 0, 0, NULL);
        field_0x417 = 1;
    }
    if (MotionCheckCrossFrame(&motion, reload_frame[pG->field_0x7eec])) {
        ItemMgr.reload();
    }
}

void cObjVp70::setCartridge()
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
    obj = SetObj10(WepData(7), WepData(8), &pos, &ang, &speed, 10.0f, 50.0f, 30, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 1;
    }
}

void cObjVp70::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(10);
    pl->field_0x528[0x01] = 0;
    pl->field_0x528[0x02] = WepData(13);
    pl->field_0x528[0x03] = WepData(29);
    pl->field_0x528[0x06] = WepData(15);
    pl->field_0x528[0x07] = WepData(31);
    pl->field_0x528[0x08] = WepData(14);
    pl->field_0x528[0x09] = WepData(30);
    pl->field_0x528[0x0B] = WepData(16);
    pl->field_0x528[0x0C] = WepData(32);
    pl->field_0x528[0x0D] = WepData(11);
    pl->field_0x528[0x0E] = WepData(27);
    pl->field_0x528[0x0F] = WepData(12);
    pl->field_0x528[0x10] = WepData(28);
    pl->field_0x528[0x5B] = WepData(65);
    pl->field_0x528[0x57] = WepData(66);
    pl->field_0x528[0x39] = WepData(69);
    pl->field_0x528[0x3A] = WepData(70);
    pl->field_0x528[0x3D] = DataAdr(pG->field_0x58, 93);
    pl->field_0x528[0x41] = WepData(71);
    pl->field_0x528[0x42] = WepData(72);
    pl->field_0x528[0x3F] = WepData(67);
    pl->field_0x528[0x40] = WepData(68);
    setHand();
}

void cObjVp70::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(9));
    pl->setRightHand(1);
    pl->setLeftHand(4);
}
