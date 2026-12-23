/* The Broken Butterfly as an object. */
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

class cObjCivilian : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();

    static const u8 ShotFrame[3];
};

const u8 cObjCivilian::ShotFrame[3] = { 20, 20, 20 };

void ObjCivilian_init(cObj* obj)
{
    new (obj) cObjCivilian;
}

void cObjCivilian::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (modelInit(WepData(6), WepData(5))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 100.0f, 100.0f, 100.0f, 1, 0, 0);
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        parent_model = (cModel*)model;
        item_id = ITEM_BROKEN_BUTTERFLY;
        SetDataAdr(rest_mot, WepData(52));
        resetMotion();
        shot_frame[0] = ShotFrame[0];
        shot_frame[1] = ShotFrame[1];
        shot_frame[2] = ShotFrame[2];
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjCivilian::moveFire()
{
    if (step == 0) {
        MotionSetCore(this, &motion, (void*)WepData(50), NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        SndCall(2, 2, &pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        EstSet(this, -1, NULL, NULL, 0x3C, 0, 0, 10, NULL, NULL);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        step = 1;
    }
    if (MotionGetState(this)) {
        mode = 0;
        step = 0;
    }
}

void cObjCivilian::moveReload()
{
    static const float reload_frame[3] = { 75.0f, 48.0f, 28.0f };

    if (step == 0) {
        u32 mot;
        u16 se;

        switch (pG->reload_level) {
        default:
            mot = WepData(51);
            break;
        case 1:
            mot = WepData(53);
            break;
        case 2:
            mot = WepData(54);
            break;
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

void cObjCivilian::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(11);
    pl->mot_tbl[0x01] = WepData(12);
    pl->mot_tbl[0x02] = WepData(17);
    pl->mot_tbl[0x03] = WepData(18);
    pl->mot_tbl[0x06] = WepData(21);
    pl->mot_tbl[0x07] = WepData(22);
    pl->mot_tbl[0x08] = WepData(19);
    pl->mot_tbl[0x09] = WepData(20);
    pl->mot_tbl[0x0A] = WepData(19);
    pl->mot_tbl[0x0B] = WepData(23);
    pl->mot_tbl[0x0C] = WepData(24);
    pl->mot_tbl[0x0D] = WepData(13);
    pl->mot_tbl[0x0E] = WepData(14);
    pl->mot_tbl[0x0F] = WepData(15);
    pl->mot_tbl[0x10] = WepData(16);
    pl->mot_tbl[0x39] = WepData(25);
    pl->mot_tbl[0x3A] = WepData(26);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x41] = WepData(27);
    pl->mot_tbl[0x42] = WepData(28);
    pl->mot_tbl[0x3F] = WepData(29);
    pl->mot_tbl[0x40] = WepData(30);
    pl->mot_tbl[0x5D] = WepData(31);
    pl->mot_tbl[0x5E] = WepData(32);
    pl->mot_tbl[0x57] = WepData(49);
    pl->mot_tbl[0x5B] = WepData(48);
    setHand();
}

void cObjCivilian::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(8));
    pl->setRightHand(1);
    pl->setLeftHand(WepData(9));
}
