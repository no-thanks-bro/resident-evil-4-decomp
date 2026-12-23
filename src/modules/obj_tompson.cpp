/* The Chicago Typewriter as an object. */
#include "weapon.h"
#include "global.h"
#include "est.h"
#include "event.h"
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

/* Leon in his gangster's suit */
#define IS_GANGSTER (pG->pl_type == 0 && pG->sub_costume == 2)

class cObjTompson : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual int reloadable();
    virtual void interrupt();

    void setCartridge();
};

void ObjTompson_init(cObj* obj)
{
    new (obj) cObjTompson;
}

void cObjTompson::init(const cModel* model)
{
    static const Vec offset = { 0.0f, 0.0f, 0.0f }; /* not used */
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (modelInit(WepData(6), WepData(5))) {
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        parent_model = (cModel*)model;
        item_id = ITEM_CHICAGO_TYPEWRITER;
        SetDataAdr(rest_mot, WepData(41));
        resetMotion();
        voice_id = 0xffffffff;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjTompson::moveFire()
{
    if (step == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(39);
        } else {
            mot = WepData(42);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        EstSet(this, -1, NULL, NULL, 0x49, 0, 0, 0, this, NULL);
        SndCall(2, 0, &parts->world, 0, 0, NULL);
        SndCall(2, 0x15, &pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        setCartridge();
        VibSetData(DataAdr(pG->core_data, 7), 10, 1);
        step = 1;
    }
}

/* The gangster never has to reload. */
void cObjTompson::moveReload()
{
    static const float reload_frame[3] = { 40.0f, 34.0f, 28.0f };

    if (IS_GANGSTER) {
        return;
    }
    if (step == 0) {
        u32 mot;
        u16 se;

        switch (pG->reload_level) {
        default:
            mot = WepData(40);
            break;
        case 1:
            mot = WepData(43);
            break;
        case 2:
            mot = WepData(44);
            break;
        }
        motionSet(mot, 0, 0, 1, 0);
        switch (pG->reload_level) {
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
        snd_id = SndCall(2, se, &parts->world, 0, 0, NULL);
        step = 1;
    } else if (MotionCheckCrossFrame(&motion, reload_frame[pG->reload_level])) {
        ItemMgr.reload();
    }
}

void cObjTompson::setCartridge()
{
    cParts* hand = pPL->getPartsPtr(10);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -216.0f;
    pos.y = -24.0f;
    pos.z = 105.9f;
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
    obj = SetObj10(WepData(10), WepData(11), &pos, &ang, &speed, 10.0f, 50.0f, 40, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->type = 1;
    }
}

void cObjTompson::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(13);
    pl->mot_tbl[0x01] = 0;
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
    pl->mot_tbl[0x5D] = 0;
    pl->mot_tbl[0x5E] = 0;
    pl->mot_tbl[0x5B] = WepData(37);
    pl->mot_tbl[0x57] = WepData(38);
    pl->mot_tbl[0x52] = WepData(41);
    if (IS_GANGSTER) {
        pl->mot_tbl[0x39] = 0;
        pl->mot_tbl[0x3A] = 0;
        pl->mot_tbl[0x3D] = 0;
        pl->mot_tbl[0x41] = 0;
        pl->mot_tbl[0x42] = 0;
        pl->mot_tbl[0x3F] = 0;
        pl->mot_tbl[0x40] = 0;
    } else {
        pl->mot_tbl[0x39] = WepData(54);
        pl->mot_tbl[0x3A] = WepData(55);
        pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
        pl->mot_tbl[0x41] = WepData(56);
        pl->mot_tbl[0x42] = WepData(57);
        pl->mot_tbl[0x3F] = WepData(52);
        pl->mot_tbl[0x40] = WepData(53);
    }
    if (pG->pl_type == 2) {
        if (pG->pl_costume == 3) {
            pl->body->initWepHand(WepData(59));
        } else {
            pl->body->initWepHand(WepData(12));
        }
        pl->setRightHand(1);
        pl->setLeftHand(8);
    } else {
        pl->body->initWepHand(WepData(12));
        pl->setRightHand(1);
        pl->setLeftHand(2);
    }
}

int cObjTompson::reloadable()
{
    return cObjWep::reloadable();
}

/* Puts the violin case back in its place and stops the sound of the shots. */
void cObjTompson::interrupt()
{
    cObjWep::interrupt();
    if (IS_GANGSTER) {
        cParts* parts = pPL->getPartsPtr(69);

        if (parts != NULL) {
            if (IS_GANGSTER && pG->wep_no == WEP_TOMPSON) {
                if (voice_id != 0xffffffff) {
                    if (pPL->r_no[2] == 4) {
                        SndStrStopBlock(voice_id);
                        voice_id = 0xffffffff;
                    } else {
                        voice_id = 0xffffffff;
                    }
                }
            }
            parts->pos.x = 0.0f;
            parts->pos.y = 112.07f;
            parts->pos.z = 36.29f;
            parts->ang.x = 0.0f;
            parts->ang.y = 0.0f;
            parts->ang.z = 0.0f;
        }
    }
}
