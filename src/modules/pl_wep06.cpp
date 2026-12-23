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

class cObjGovernment : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();

    void setCartridge();
};

void Wep06_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x31);

    pl->field_0x958->field_0x34 = obj;
    obj->init(pl);
    obj->setMotion(pl);
    EspDataLoad(WepData(4), 0x3D, ESP_DATALOAD_FLG_1);
}

void ObjGovernment_init(cObj* obj)
{
    new (obj) cObjGovernment;
}

void cObjGovernment::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };
    u32 data;

    switch (pG->field_0x7ee3) {
    default:
        data = WepData(6);
        SetDataAdr(field_0x3f0, WepData(52));
        SetDataAdr(field_0x3f4, WepData(58));
        break;
    case 1:
        data = WepData(7);
        SetDataAdr(field_0x3f0, WepData(57));
        SetDataAdr(field_0x3f4, WepData(58));
        break;
    }
    field_0x414 = 0x2A;
    if (modelInit(data, WepData(5))) {
        atari_info.flag &= ~0x300;
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        field_0x410 = (cModel*)model;
        resetMotion();
        field_0x408 = 20;
        field_0x409 = 20;
        field_0x40a = 20;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjGovernment::moveFire()
{
    if (field_0x417 == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(50);
        } else {
            mot = WepData(53);
        }
        SndCall(2, 2, &pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x3D, 0, 0, 10, NULL, NULL);
        setCartridge();
        VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
        field_0x417 = 1;
    }
}

void cObjGovernment::moveReload()
{
    static const float reload_frame[3] = { 44.0f, 37.0f, 22.0f };

    if (field_0x417 == 0) {
        u32 mot;
        u16 se;

        if (ItemMgr.bulletNum()) {
            switch (pG->field_0x7eec) {
            default:
                mot = WepData(54);
                break;
            case 1:
                mot = WepData(61);
                break;
            case 2:
                mot = WepData(62);
                break;
            }
        } else {
            switch (pG->field_0x7eec) {
            default:
                mot = WepData(51);
                break;
            case 1:
                mot = WepData(59);
                break;
            case 2:
                mot = WepData(60);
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
        field_0x41c = SndCall(2, se, &parts->world, 0, 0, NULL);
        field_0x417 = 1;
    }
    if (MotionCheckCrossFrame(&motion, reload_frame[pG->field_0x7eec])) {
        ItemMgr.reload();
    }
}

void cObjGovernment::setCartridge()
{
    cParts* hand = pPL->getPartsPtr(10);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -163.0f;
    pos.y = -163.0f;
    pos.z = 100.0f;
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
    obj = SetObj10(WepData(63), WepData(64), &pos, &ang, &speed, 10.0f, 50.0f, 30, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 1;
    }
}

void cObjGovernment::setMotion(cPlayer* pl)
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
    pl->field_0x528[0x5B] = WepData(48);
    pl->field_0x528[0x57] = WepData(49);
    setHand();
}

void cObjGovernment::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(8));
    pl->setRightHand(1);
    pl->setLeftHand(WepData(9));
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep06_init;
    WeaponMoveFunc = PlHandgunMove;
    ObjInitFunc[0x31] = ObjGovernment_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x31] = NULL;
}

extern "C" void _unresolved()
{
}
