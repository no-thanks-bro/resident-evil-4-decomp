/* The TMP as an object. */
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

    switch (pG->wep_type) {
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
    parent_model = (cModel*)model;
    switch (pG->wep_type) {
    case 0:
    default:
        SetDataAdr(rest_mot, WepData(42));
        SetDataAdr(empty_mot, WepData(47));
        item_id = ITEM_TMP;
        setAbility(7.0f, 2.1f, 0.2864f * 0.7f, 0.2864f * 0.7f);
        break;
    case 1:
        SetDataAdr(rest_mot, WepData(42));
        SetDataAdr(empty_mot, WepData(47));
        item_id = ITEM_TMP;
        setAbility(5.73f * 0.7f, 2.86f * 0.7f, 0.2864f * 0.7f, 0.2864f * 0.7f);
        break;
    case 2:
        SetDataAdr(rest_mot, WepData(43));
        SetDataAdr(empty_mot, WepData(47));
        item_id = ITEM_TMP_STOCK;
        setAbility(5.73f * 0.2f, 2.86f * 0.2f, 0.2864f * 0.5f, 0.2864f * 0.5f);
        break;
    case 3:
        SetDataAdr(rest_mot, WepData(43));
        SetDataAdr(empty_mot, WepData(47));
        item_id = ITEM_TMP_STOCK;
        setAbility(5.73f * 0.2f, 2.86f * 0.2f, 0.2864f * 0.5f, 0.2864f * 0.5f);
        break;
    }
    resetMotion();
}

void cObjMachinegun::moveFire()
{
    u8 eff = 0;

    if (step == 0) {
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
        VibSetData(DataAdr(pG->core_data, 7), 10, 1);
        setCartridge();
        switch (pG->wep_type) {
        case 0:
        case 2:
            eff = 0;
            break;
        case 1:
        case 3:
            eff = 1;
            break;
        }
        EstSet(this, -1, NULL, NULL, 0x48, eff, 0, 10, NULL, NULL);
        step = 1;
    }
    if (MotionGetState(this)) {
        mode = 0;
        step = 0;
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
    obj = SetObj10(WepData(10), WepData(11), &pos, &ang, &speed, 10.0f, 50.0f, 30, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->type = 1;
    }
}

void cObjMachinegun::moveReload()
{
    static const int reload_frame[][3] = {
        { 40, 33, 19 }, { 40, 33, 19 }, { 54, 43, 25 },
    };

    if (step == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            switch (pG->reload_level) {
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
            switch (pG->reload_level) {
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
        snd_id = SndCall(2, 2, &parts->world, 0, 0, NULL);
        step = 1;
    }
    if (MotionCheckCrossFrame(&motion, reload_frame[pG->wep_type][pG->reload_level])) {
        SndCall(2, 4, &parts->world, 0, 0, NULL);
        ItemMgr.reload();
    }
}

void cObjMachinegun::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(13);
    pl->mot_tbl[0x02] = WepData(18);
    pl->mot_tbl[0x03] = WepData(19);
    pl->mot_tbl[0x06] = WepData(22);
    pl->mot_tbl[0x07] = WepData(23);
    pl->mot_tbl[0x08] = WepData(20);
    pl->mot_tbl[0x09] = WepData(21);
    pl->mot_tbl[0x0B] = WepData(24);
    pl->mot_tbl[0x0C] = WepData(25);
    pl->mot_tbl[0x0D] = WepData(14);
    pl->mot_tbl[0x0E] = WepData(15);
    pl->mot_tbl[0x0F] = WepData(16);
    pl->mot_tbl[0x10] = WepData(17);
    pl->mot_tbl[0x5B] = WepData(37);
    pl->mot_tbl[0x57] = WepData(38);
    pl->mot_tbl[0x3F] = WepData(52);
    pl->mot_tbl[0x40] = WepData(53);
    pl->mot_tbl[0x39] = WepData(54);
    pl->mot_tbl[0x3A] = WepData(55);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x41] = WepData(56);
    pl->mot_tbl[0x42] = WepData(57);
    setHand();
}

void cObjMachinegun::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(12));
    pl->setRightHand(1);
    pl->setLeftHand(3);
}
