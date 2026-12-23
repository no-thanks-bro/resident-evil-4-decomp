#include "new.h"
#include "light.h"
#include "weapon.h"
#include "global.h"
#include "debug.h"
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

class cObjXd9 : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();

    void setCartridge();

    static const u8 ShotFrame[4];
};

const u8 cObjXd9::ShotFrame[4] = { 14, 12, 8, 8 };

static cObjWep* Xd9_create(cPlayer* pl);

void Wep04_init(cPlayer* pl)
{
    cObjWep* obj = Xd9_create(pl);

    if (IsValidAdr(obj)) {
        pl->field_0x958->field_0x34 = obj;
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x3B, ESP_DATALOAD_FLG_1);
    }
}

static cObjWep* Xd9_create(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(0x33);

    obj->init(pl);
    return obj;
}

void ObjXd9_init(cObj* obj)
{
    new (obj) cObjXd9;
}

void cObjXd9::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };
    u32 data;

    switch (pG->field_0x7ee3) {
    default:
        data = WepData(6);
        field_0x414 = 0x27;
        break;
    case 1:
        data = WepData(7);
        field_0x414 = 0x27;
        break;
    }
    if (modelInit(data, WepData(5))) {
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        field_0x410 = (cModel*)model;
        SetDataAdr(field_0x3f0, WepData(52));
        SetDataAdr(field_0x3f4, WepData(57));
        resetMotion();
        field_0x408 = ShotFrame[0];
        field_0x409 = ShotFrame[1];
        field_0x40a = ShotFrame[2];
        field_0x40b = ShotFrame[3];
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjXd9::moveFire()
{
    if (field_0x417 == 0) {
        u32 mot;
        u32 est;

        if (ItemMgr.bulletNum()) {
            switch (pG->field_0x7ee3) {
            case 0:
            default:
                mot = WepData(50);
                break;
            case 1:
                mot = WepData(53);
                break;
            }
        } else {
            switch (pG->field_0x7ee3) {
            case 0:
            default:
                mot = WepData(55);
                break;
            case 1:
                mot = WepData(56);
                break;
            }
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        SndCall(2, 2, &pos, 0, 0, NULL);
        SndCall(2, 4, &pos, 0, 0, NULL);
        SndCall(2, 0, &pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        est = 0;
        if (pG->field_0x7ee3 == 1) {
            est = 1;
        }
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x3B, est, 0, 10, NULL, NULL);
        setCartridge();
        VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
        field_0x417 = 1;
    } else {
        if (MotionGetState(this)) {
            field_0x416 = 0;
            field_0x417 = 0;
        }
    }
}

void cObjXd9::moveReload()
{
    static const float reload_frame[3] = { 32.0f, 27.0f, 17.0f };

    if (field_0x417 == 0) {
        u32 mot;
        u16 se;

        if (ItemMgr.bulletNum()) {
            switch (pG->field_0x7eec) {
            default:
                mot = WepData(54);
                break;
            case 1:
                mot = WepData(60);
                break;
            case 2:
                mot = WepData(61);
                break;
            }
        } else {
            switch (pG->field_0x7eec) {
            default:
                mot = WepData(51);
                break;
            case 1:
                mot = WepData(58);
                break;
            case 2:
                mot = WepData(59);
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
    } else if (MotionCheckCrossFrame(&motion, reload_frame[pG->field_0x7eec])) {
        ItemMgr.reload();
    }
}

void cObjXd9::setCartridge()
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

void cObjXd9::setMotion(cPlayer* pl)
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

void cObjXd9::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(10));
    pl->setRightHand(1);
    pl->setLeftHand(4);
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep04_init;
    WeaponMoveFunc = PlHandgunMove;
    ObjInitFunc[0x33] = ObjXd9_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[0x33] = NULL;
    OSReport("Wep04 XD9 epilog Ok\n");
}

extern "C" void _unresolved()
{
}
