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

class cObjMachinegun : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void setHand();
    virtual void moveFire();
    virtual void moveReload();

    void setCartridge();
};

void ObjMachinegun_init(cObj* obj)
{
    new (obj) cObjMachinegun;
}

void cObjMachinegun::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };
    u32 data;

    switch (pG->field_0x7ee3) {
    default:
        data = WepData(6);
        break;
    case 1:
        data = WepData(7);
        break;
    case 2:
        data = WepData(8);
        break;
    case 3:
        data = WepData(9);
        break;
    }
    if (!modelInit(data, WepData(5))) {
        ObjMgr.destroy(this);
        return;
    }
    atari_info.off();
    parts->parent = model->getPartsPtr(10);
    light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
    field_0x410 = (cModel*)model;
    switch (pG->field_0x7ee3) {
    case 0:
    default:
        SetDataAdr(field_0x3f0, WepData(42));
        SetDataAdr(field_0x3f4, WepData(47));
        field_0x414 = 0x30;
        setAbility(7.0f, 2.1f, 0.2864f * 0.7f, 0.2864f * 0.7f);
        break;
    case 1:
        SetDataAdr(field_0x3f0, WepData(42));
        SetDataAdr(field_0x3f4, WepData(47));
        field_0x414 = 0x30;
        setAbility(5.73f * 0.7f, 2.86f * 0.7f, 0.2864f * 0.7f, 0.2864f * 0.7f);
        break;
    case 2:
        SetDataAdr(field_0x3f0, WepData(43));
        SetDataAdr(field_0x3f4, WepData(47));
        field_0x414 = 0x32;
        setAbility(5.73f * 0.2f, 2.86f * 0.2f, 0.2864f * 0.5f, 0.2864f * 0.5f);
        break;
    case 3:
        SetDataAdr(field_0x3f0, WepData(43));
        SetDataAdr(field_0x3f4, WepData(47));
        field_0x414 = 0x32;
        setAbility(5.73f * 0.2f, 2.86f * 0.2f, 0.2864f * 0.5f, 0.2864f * 0.5f);
        break;
    }
    resetMotion();
}

void cObjMachinegun::moveFire()
{
    u8 eff = 0;

    if (field_0x417 == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(39);
        } else {
            mot = WepData(45);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        STA_ON(STATUS_FLAG_08);
        SndCall(2, 0x18, &pos, 0, 0, NULL);
        SndCall(2, 0x15, &pos, 0, 0, NULL);
        SndCall(2, 0, &pos, 0, 0, NULL);
        VibSetData(DataAdr(pG->field_0x50, 7), 10, 1);
        setCartridge();
        switch (pG->field_0x7ee3) {
        case 0:
        case 2:
            eff = 0;
            break;
        case 1:
        case 3:
            eff = 1;
            break;
        }
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x48, eff, 0, 10, NULL, NULL);
        field_0x417 = 1;
    }
    if (MotionGetState(this)) {
        field_0x416 = 0;
        field_0x417 = 0;
    }
}

void cObjMachinegun::setCartridge()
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
    obj = SetObj10(WepData(10), WepData(11), &pos, &ang, &speed, 10.0f, 50.0f, 30, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 1;
    }
}

void cObjMachinegun::moveReload()
{
    static const int reload_frame[][3] = {
        { 40, 33, 19 }, { 40, 33, 19 }, { 54, 43, 25 },
    };

    if (field_0x417 == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            switch (pG->field_0x7eec) {
            default:
                mot = WepData(41);
                break;
            case 1:
                mot = WepData(50);
                break;
            case 2:
                mot = WepData(51);
                break;
            }
        } else {
            switch (pG->field_0x7eec) {
            default:
                mot = WepData(40);
                break;
            case 1:
                mot = WepData(48);
                break;
            case 2:
                mot = WepData(49);
                break;
            }
        }
        motionSet(mot, 0, 0, 1, 0);
        field_0x41c = SndCall(2, 2, &parts->world, 0, 0, NULL);
        field_0x417 = 1;
    }
    if (MotionCheckCrossFrame(&motion, reload_frame[pG->field_0x7ee3][pG->field_0x7eec])) {
        SndCall(2, 4, &parts->world, 0, 0, NULL);
        ItemMgr.reload();
    }
}

void cObjMachinegun::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(13);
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
    pl->field_0x528[0x5B] = WepData(37);
    pl->field_0x528[0x57] = WepData(38);
    pl->field_0x528[0x3F] = WepData(52);
    pl->field_0x528[0x40] = WepData(53);
    pl->field_0x528[0x39] = WepData(54);
    pl->field_0x528[0x3A] = WepData(55);
    pl->field_0x528[0x3D] = DataAdr(pG->field_0x58, 93);
    pl->field_0x528[0x41] = WepData(56);
    pl->field_0x528[0x42] = WepData(57);
    setHand();
}

void cObjMachinegun::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(12));
    pl->setRightHand(1);
    pl->setLeftHand(3);
}
