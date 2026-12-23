/* The Striker in Leon's hand. */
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

class cObjStriker : public cObjWep {
public:
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void moveFire();
    virtual void moveReload();
    virtual void setHand();

    void setCartridge();
};

void Wep08_init(cPlayer* pl)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_STRIKER);

    if (obj != NULL) {
        pl->wep->obj = obj;
        obj->init(pl);
        obj->setMotion(pl);
        EspDataLoad(WepData(4), 0x3F, ESP_DATALOAD_FLG_1);
    }
}

void ObjStriker_init(cObj* obj)
{
    new (obj) cObjStriker;
}

void cObjStriker::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    if (modelInit(WepData(5), WepData(6))) {
        atari_info.off();
        parts->parent = model->getPartsPtr(10);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        parent_model = (cModel*)model;
        item_id = ITEM_STRIKER;
        SetDataAdr(rest_mot, WepData(49));
        resetMotion();
        shot_frame[0] = 46;
        shot_frame[1] = 46;
        shot_frame[2] = 46;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

void cObjStriker::moveFire()
{
    if (step == 0) {
        MotionSetCore(this, &motion, (void*)WepData(48), NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        SndCall(2, 4, &pos, 0, 0, NULL);
        VibSetData(DataAdr(pG->core_data, 7), 0, 1);
        STA_ON(STATUS_FLAG_08);
        EstSet(this, -1, NULL, NULL, 0x3F, 0, 0, 10, NULL, NULL);
        step = 1;
    } else if (MotionCheckCrossFrame(&motion, 21.0f)) {
        setCartridge();
    }
}

void cObjStriker::moveReload()
{
    if (step == 0) {
        u32 mot;
        u16 se;

        switch (pG->reload_level) {
        default:
            mot = WepData(43);
            break;
        case 1:
            mot = WepData(45);
            break;
        case 2:
            mot = WepData(47);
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
    } else if (MotionCheckCrossFrame(&motion, 35.0f)) {
        ItemMgr.reload();
    }
}

void cObjStriker::setCartridge()
{
    cParts* hand = pPL->getPartsPtr(10);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -163.31f;
    pos.y = -6.87f;
    pos.z = 83.13f;
    PSMTXMultVec(hand->mat, &pos, &pos);
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    speed.x = 3.0f;
    speed.y = 30.0f;
    speed.z = 20.0f;
    speed.x += fRand1_1() * 3.0f;
    speed.y += fRand1_1() * 5.0f;
    speed.z += fRand1_1() * 5.0f;
    PSMTXMultVecSR(hand->mat, &speed, &speed);
    obj = SetObj10(WepData(8), WepData(9), &pos, &ang, &speed, 10.0f, 50.0f, 40, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->type = 1;
    }
}

void cObjStriker::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(10);
    pl->mot_tbl[0x01] = 0;
    pl->mot_tbl[0x02] = WepData(16);
    pl->mot_tbl[0x03] = WepData(17);
    pl->mot_tbl[0x06] = WepData(20);
    pl->mot_tbl[0x07] = WepData(21);
    pl->mot_tbl[0x08] = WepData(18);
    pl->mot_tbl[0x09] = WepData(19);
    pl->mot_tbl[0x0B] = WepData(22);
    pl->mot_tbl[0x0C] = WepData(23);
    pl->mot_tbl[0x0D] = WepData(12);
    pl->mot_tbl[0x0E] = WepData(13);
    pl->mot_tbl[0x0F] = WepData(14);
    pl->mot_tbl[0x10] = WepData(15);
    pl->mot_tbl[0x5B] = WepData(51);
    pl->mot_tbl[0x57] = WepData(52);
    pl->mot_tbl[0x39] = WepData(38);
    pl->mot_tbl[0x3A] = WepData(39);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x41] = WepData(40);
    pl->mot_tbl[0x42] = WepData(41);
    pl->mot_tbl[0x3F] = WepData(36);
    pl->mot_tbl[0x40] = WepData(37);
    setHand();
}

void cObjStriker::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(7));
    pl->setRightHand(1);
    pl->setLeftHand(WepCommonData(25));
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep08_init;
    WeaponMoveFunc = PlShotgunMove;
    ObjInitFunc[cObjMgr::ID_STRIKER] = ObjStriker_init;
}

extern "C" void _epilog()
{
    ObjInitFunc[cObjMgr::ID_STRIKER] = NULL;
}

extern "C" void _unresolved()
{
}
