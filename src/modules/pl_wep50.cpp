#include "new.h"
#include "light.h"
#include "atari.h"
#include "eff_sys.h"
#include "em_mine.h"
#include "global.h"
#include "item.h"
#include "motion.h"
#include "obj.h"
#include "obj_adabow.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "vu0math.h"
#include "weapon.h"

void Wep50_init(cPlayer*);

cMot3 mot3Wep50;

void Wep50_init(cPlayer* pl)
{
    cObjWep* bow = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_ADA_BOW);

    if (bow) {
        pl->field_0x958->field_0x34 = bow;
        bow->init(pl);
        bow->setMotion(pl);

        cObjWep* allow = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_ADA_ALLOW);
        if (allow) {
            pl->field_0x958->field_0x38 = allow;
            allow->init(pl);
            allow->setDisp(1, false);
            ((cObjAdaBow*)pl->field_0x958->field_0x34)->allow = allow;

            u32* data = pG->field_0x4c;
            u32 eff = data[4];
            EspDataLoad(eff + (u32)data, 0x53, (ESP_DATALOAD_FLG)1);
        }
    }
}

void cObjAdaBow::moveReady()
{
}

void cObjAdaBow::moveFire()
{
    switch (field_0x417) {
    case 0:
        if (ItemMgr.bulletNum()) {
            mot3Wep50.set(this, WepData(38), WepData(41), WepData(42), 0, 0, cMot3::MODE_0, 4, 0);
        } else {
            u32 mot = WepData(39);

            mot3Wep50.set(this, mot, mot, mot, 0, 0, cMot3::MODE_0, 4, 0);
        }
        mot3Wep50.move(m3r.now);
        motion.flag &= ~4;
        VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
        SndCall(2, 0, &parts->world, 0, 0, NULL);
        field_0x417 = 1;
        r_no[2] = 0;
    case 1:
        if (++r_no[2] >= 2) {
            setDispAllow(false);
            setAllow();
            field_0x417++;
        }
        break;
    default:
        if (MotionGetState(this)) {
            field_0x416 = 0;
            field_0x417 = 0;
            MotionBlendOff(this);
        }
        break;
    }
}

void cObjAdaBow::moveReload()
{
    static const float reload_frame[3] = { 23.0f, 23.0f, 23.0f };
    u32 mot = WepData(40);

    if (field_0x417 == 0) {
        if (ItemMgr.bulletNum()) {
            if (pG->field_0x7eec == 1) {
                mot = WepData(40);
            }
        } else {
            if (pG->field_0x7eec == 1) {
                mot = WepData(40);
            }
        }
        motionSet(mot, 0, 0, 1, 0);
        field_0x417 = 1;
    } else if (MotionCheckCrossFrame(&motion, reload_frame[pG->field_0x7eec])) {
        ItemMgr.reload();
    }
}

void cObjAdaBow::moveDown()
{
    if (field_0x417 == 0) {
        resetMotion();
        MotionBlendOff(this);
        field_0x417 = 1;
    }
    if (MotionGetState(this)) {
        field_0x416 = 0;
        field_0x417 = 0;
    }
}

void cObjAdaBow::init(const cModel* model)
{
    cPlayer* pl = pPL;

    if (modelInit(WepData(5), WepData(6))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 100.0f, 100.0f, 100.0f, 1, 0, 0);
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
        field_0x410 = (cModel*)model;
        if (ItemMgr.bulletNum()) {
            setDispAllow(true);
            pl->field_0x958->field_0x34->field_0x419 &= ~1;
            motionSet(WepData(43), 0, 0, 1, 0);
        } else {
            setDispAllow(false);
            pl->field_0x958->field_0x34->field_0x419 |= 1;
            motionSet(WepData(44), 0, 0, 1, 0);
        }
        allow = NULL;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

/* The arrow that lies on the bow is a part of its model. */
void cObjAdaBow::setDispAllow(bool disp)
{
    cParts* parts = getPartsPtr(3);

    if (disp == true) {
        parts->sca.x = 1.0f;
        parts->sca.y = 1.0f;
        parts->sca.z = 1.0f;
    } else {
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    }
}

void cObjAdaBow::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(10);
    pl->field_0x528[0x02] = WepData(11);
    pl->field_0x528[0x03] = WepData(20);
    pl->field_0x528[0x06] = WepData(13);
    pl->field_0x528[0x07] = WepData(22);
    pl->field_0x528[0x08] = WepData(12);
    pl->field_0x528[0x09] = WepData(21);
    pl->field_0x528[0x0B] = WepData(14);
    pl->field_0x528[0x0C] = WepData(23);
    pl->field_0x528[0x0D] = WepData(15);
    pl->field_0x528[0x0E] = WepData(18);
    pl->field_0x528[0x0F] = WepData(16);
    pl->field_0x528[0x10] = WepData(19);
    pl->field_0x528[0x5B] = WepData(24);
    pl->field_0x528[0x57] = WepData(25);
    pl->field_0x528[0x39] = 0;
    pl->field_0x528[0x3A] = 0;
    pl->field_0x528[0x3D] = 0;
    pl->field_0x528[0x41] = 0;
    pl->field_0x528[0x42] = 0;
    pl->field_0x528[0x3F] = 0;
    pl->field_0x528[0x40] = 0;
    setHand();
}

void cObjAdaBow::setHand()
{
    cPlayer* pl = pPL;

    if (pG->field_0x7eeb == 3) {
        pl->body->initWepHand(WepData(46));
    } else if (pG->field_0x7eeb == 1) {
        pl->body->initWepHand(WepData(45));
    } else {
        pl->body->initWepHand(WepData(7));
    }
    pl->setRightHand(1);
    pl->setLeftHand(2);
}

/* Sends off the arrow. */
void cObjAdaBow::setAllow()
{
    static const Vec allow_speed = { -1500.0f, 0.0f, 0.0f };
    static const Vec allow_pos = { 0.0f, 0.0f, 140.0f };
    cParts* hand = pPL->getPartsPtr(10);
    Vec speed;
    Vec pos;
    Vec hit;
    Vec normal;
    Vec* from;

    PSMTXMultVecSR(hand->field_0x10, &allow_speed, &speed);
    PSMTXMultVec(hand->field_0x10, &allow_pos, &pos);
    from = &pos;
    if (EatMgr.hitCheck(pPL->getPartsPtr(0)->world, *from, &hit, &normal, 0, 0)) {
        PSVECScale(&normal, &normal, 2000.0f);
        PSVECAdd(&hit, &normal, from);
        setPos(*from);
    }
    SetMine(WepCommonData(137), WepCommonData(138), from, &speed, 3);
}

void cObjAdaBow::interrupt()
{
    cPlayer* pl = pPL;

    cObjWep::interrupt();
    if (pl->field_0x958->field_0x34->bulletNum()) {
        setDispAllow(true);
        pl->field_0x958->field_0x34->field_0x419 &= ~1;

        u32* data = pG->field_0x4c;
        u32 mot = data[43];
        motionSet(mot + (u32)data, 0, 0, 1, 0);
    } else {
        setDispAllow(false);
        pl->field_0x958->field_0x34->field_0x419 |= 1;

        u32* data = pG->field_0x4c;
        u32 mot = data[44];
        motionSet(mot + (u32)data, 0, 0, 1, 0);
    }
    if (allow) {
        allow->setDisp(1, false);
    }
    resetMotion();
    field_0x416 = 0;
    field_0x417 = 0;
}

void cObjAdaAllow::init(const cModel* model)
{
    field_0x414 = 0x2B;
    if (modelInit(WepCommonData(137), WepCommonData(138))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 100.0f, 100.0f, 100.0f, 1, 0, 0);
        atari_info.off();
        light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
        pos.x = -385.78f;
        pos.y = -35.69f;
        pos.z = 8.67f;
        ang.x = 0.0f;
        ang.y = RAD(-90.0f);
        ang.z = 0.0f;
        parentSet(model, 10, &pos, &ang);
    }
}

void cObjAdaAllow::moveFire()
{
}

void cObjAdaAllow::setMotion(cPlayer* pl)
{
}

void ObjAdaBow_init(cObj* obj)
{
    new (obj) cObjAdaBow;
}

void ObjAdaAllow_init(cObj* obj)
{
    new (obj) cObjAdaAllow;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep50_init;
    WeaponMoveFunc = PlAdaBowMove;
    ObjInitFunc[cObjMgr::ID_ADA_BOW] = ObjAdaBow_init;
    ObjInitFunc[cObjMgr::ID_ADA_ALLOW] = ObjAdaAllow_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_ADA_BOW] = NULL;
    ObjInitFunc[cObjMgr::ID_ADA_ALLOW] = NULL;
}

extern "C" void _unresolved()
{
}




