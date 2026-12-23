/* The Handgun as an object, with its silencer. */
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

class cObjRuger : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void setHand();
    virtual void moveFire();
    virtual void moveReload();

    void setCartridge();

    static const u8 ShotFrame[3];
};

const u8 cObjRuger::ShotFrame[3] = { 16, 14, 12 };

void ObjRuger_init(cObj* obj)
{
    new (obj) cObjRuger;
}

void cObjRuger::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };
    u32 data;

    switch (pG->wep_type) {
    default:
        data = WepData(6);
        item_id = ITEM_HANDGUN;
        break;
    case 1:
        data = WepData(7);
        item_id = ITEM_HANDGUN_SILENCER;
        break;
    }
    if (modelInit(data, WepData(5))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 100.0f, 100.0f, 100.0f, 1, 0, 0);
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        parent_model = (cModel*)model;
        SetDataAdr(rest_mot, WepData(54));
        SetDataAdr(empty_mot, WepData(59));
        resetMotion();
        shot_frame[0] = ShotFrame[0];
        shot_frame[1] = ShotFrame[1];
        shot_frame[2] = ShotFrame[2];
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjRuger::moveFire()
{
    if (step == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(52);
        } else {
            mot = WepData(57);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        if (pG->wep_type == 0) {
            SndCall(2, 0, &parts->world, 0, 0, NULL);
            SndCall(2, 1, &parts->world, 0, 0, NULL);
            SndCall(2, 2, &parts->world, 0, 0, NULL);
            STA_ON(STATUS_FLAG_08);
        } else {
            SndCall(2, 0x18, &parts->world, 0, 0, NULL);
        }
        EstSet(this, -1, NULL, NULL, 0x39, pG->wep_type != 0, 0, 10, NULL, NULL);
        setCartridge();
        VibSetData(DataAdr(pG->core_data, 7), 0, 1);
        step = 1;
    }
    if (MotionGetState(this)) {
        mode = 0;
        step = 0;
    }
}

void cObjRuger::moveReload()
{
    static const float reload_frame[3] = { 31.0f, 26.0f, 17.0f };

    if (step == 0) {
        u32 mot;
        u16 se;

        if (ItemMgr.bulletNum()) {
            switch (pG->reload_level) {
            default:
                mot = WepData(56);
                break;
            case 1:
                mot = WepData(62);
                break;
            case 2:
                mot = WepData(63);
                break;
            }
        } else {
            switch (pG->reload_level) {
            default:
                mot = WepData(53);
                break;
            case 1:
                mot = WepData(60);
                break;
            case 2:
                mot = WepData(61);
                break;
            }
        }
        motionSet(mot, 0, 0, 1, 0);
        switch (pG->reload_level) {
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
        snd_id = SndCall(2, se, &parts->world, 0, 0, NULL);
        step = 1;
    } else if (MotionCheckCrossFrame(&motion, reload_frame[pG->reload_level])) {
        ItemMgr.reload();
    }
}

void cObjRuger::setCartridge()
{
    cParts* hand = pPL->getPartsPtr(10);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -109.0f;
    pos.y = -22.0f;
    pos.z = 90.0f;
    PSMTXMultVec(hand->mat, &pos, &pos);
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    speed.x = 3.0f;
    speed.y = 60.0f;
    speed.z = 60.0f;
    speed.x += fRand1_1() * 15.0f;
    speed.y += fRand1_1() * 15.0f;
    speed.z += fRand1_1() * 15.0f;
    PSMTXMultVecSR(hand->mat, &speed, &speed);
    obj = SetObj10(WepData(8), WepData(9), &pos, &ang, &speed, 10.0f, 50.0f, 30, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->type = 1;
    }
}

void cObjRuger::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(11);
    pl->mot_tbl[0x01] = WepData(12);
    pl->mot_tbl[0x02] = WepData(17);
    pl->mot_tbl[0x03] = WepData(18);
    pl->mot_tbl[0x06] = WepData(21);
    pl->mot_tbl[0x07] = WepData(22);
    pl->mot_tbl[0x08] = WepData(19);
    pl->mot_tbl[0x09] = WepData(20);
    pl->mot_tbl[0x0B] = WepData(23);
    pl->mot_tbl[0x0C] = WepData(24);
    pl->mot_tbl[0x0D] = WepData(13);
    pl->mot_tbl[0x0E] = WepData(14);
    pl->mot_tbl[0x0F] = WepData(15);
    pl->mot_tbl[0x10] = WepData(16);
    pl->mot_tbl[0x5B] = WepData(50);
    pl->mot_tbl[0x57] = WepData(51);
    pl->mot_tbl[0x39] = WepData(25);
    pl->mot_tbl[0x3A] = WepData(26);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x41] = WepData(27);
    pl->mot_tbl[0x42] = WepData(28);
    pl->mot_tbl[0x3F] = WepData(29);
    pl->mot_tbl[0x40] = WepData(30);
    pl->mot_tbl[0x5D] = WepData(31);
    pl->mot_tbl[0x5E] = WepData(32);
    setHand();
}

void cObjRuger::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(10));
    pl->setRightHand(1);
    pl->setLeftHand(4);
}
