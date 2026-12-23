/* The Mine Thrower as an object. */
#include "weapon.h"
#include "global.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em_atck.h"
#include "em_mine.h"
#include "est.h"
#include "item.h"
#include "motion.h"
#include "obj10.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "vu0math.h"

/* The mine thrower */
class cObjMine : public cObjWep {
public:
    virtual void moveReady();
    virtual void moveFire();
    virtual void moveDown();
    virtual void moveReload();
    virtual void init(const cModel* model);
    virtual void setMotion(cPlayer* pl);
    virtual void setHand();
    virtual void interrupt();

    void setBullet();
    void setCartridge();
};

inline bool Mine_noScope()
{
    return (pG->wep_type & 1) == 0;
}

void ObjMine_init(cObj* obj)
{
    new (obj) cObjMine;
}

void cObjMine::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    item_id = 0x36;
    if (modelInit(WepData(8), WepData(7))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 100.0f, 100.0f, 100.0f, 1, 0, 0);
        atari_info.off();
        parts->parent = model->getPartsPtr(9);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        parent_model = (cModel*)model;
        SetDataAdr(rest_mot, WepData(33));
        resetMotion();
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

/* The left hand takes the grip. */
static void Mine_gripToHand(cObjMine* obj)
{
    cParts* parts;

    obj->getPartsPtr(1)->parent = pPL->getPartsPtr(10);
    parts = obj->getPartsPtr(1);
    parts->pos.x = 0.0f;
    parts->pos.y = 0.0f;
    parts->pos.z = 0.0f;
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
}

void cObjMine::moveReady()
{
    switch (step) {
    case 0:
        MotionSetCore(this, &motion, (void*)WepData(34), NULL, 0, 0, 0);
        getPartsPtr(1)->parent = parts;
        step = 1;
    case 1:
        if (MotionGetState(this)) {
            step = 2;
        }
        break;
    case 2:
        Mine_gripToHand(this);
        MotionSetCore(this, &motion, (void*)WepData(32), NULL, 0, 0, 0);
        step = 3;
        break;
    }
}

void cObjMine::moveFire()
{
    if (step == 0) {
        Mine_gripToHand(this);
        setBullet();
        MotionSetCore(this, &motion, (void*)WepData(30), NULL, 0, 0, 0);
        SndCall(2, 0, &pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        if (pG->wep_type == 0) {
            EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x4B, 0, 0, 10, NULL, NULL);
        }
        VibSetData(DataAdr(pG->core_data, 7), 0, 1);
        step = 1;
    }
    if (MotionCheckCrossFrame(&motion, 24.0f) && pG->wep_type == 0) {
        setCartridge();
    }
    if (MotionGetState(this)) {
        mode = 0;
        step = 0;
    }
}

void cObjMine::setBullet()
{
    static const Vec speed_tbl[2] = { { -1500.0f, 0.0f, 0.0f }, { -600.0f, 0.0f, 0.0f } };
    static Vec start;
    static Vec target;
    static Vec dir;
    Vec speed;
    Vec* from;

    if (Mine_noScope()) {
        cParts* hand = pPL->getPartsPtr(10);

        PSMTXMultVecSR(hand->mat, &speed_tbl[pG->bullet_type], &speed);
        from = &hand->world;
    } else {
        CamCtrl.getTrajectory(&start, &target);
        GetWepTargetPos(&start, &target, 0, 0, NULL, NULL);

        Vec ofs = { -100.0f, -100.0f, -300.0f };
        PSMTXMultVecSR(pPL->mat, &ofs, &ofs);
        PSVECAdd(&start, &ofs, &start);
        from = &start;
        PSVECSubtract(&target, &start, &dir);
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &speed, -speed_tbl[pG->bullet_type].x);
    }
    {
        Vec hit;
        Vec normal;

        /* not through a wall */
        if (EatMgr.hitCheck(pPL->getPartsPtr(0)->world, *from, &hit, &normal, 0, 0)) {
            PSVECScale(&normal, &normal, 500.0f);
            PSVECAdd(&hit, &normal, from);
            setPos(*from);
        }
    }
    SetMine(WepCommonData(114), WepCommonData(115), from, &speed, pG->power_level == 3);
}

void cObjMine::moveDown()
{
    switch (step) {
    case 0:
        MotionSetCore(this, &motion, (void*)WepData(35), NULL, 0, 0, 0);
        getPartsPtr(1)->parent = parts;
        step = 1;
        break;
    case 1:
        if (MotionGetState(this)) {
            mode = 0;
            step = 0;
        }
        break;
    }
}

void cObjMine::moveReload()
{
    static const float reload_frame[2] = { 74.0f, 58.0f };

    if (step == 0) {
        u32 mot;

        Mine_gripToHand(this);
        switch (pG->reload_level) {
        default:
            mot = WepData(31);
            break;
        case 1:
            mot = WepData(37);
            break;
        }
        motionSet(mot, 0, 0, 1, 0);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x4B, 1, 0, 10, NULL, NULL);
        snd_id = SndCall(2, pG->reload_level != 1 ? 2 : 0x20, &parts->world, 0, 0, NULL);
        step = 1;
    } else {
        if (MotionCheckCrossFrame(&motion, reload_frame[pG->reload_level])) {
            ItemMgr.reload();
        }
        if (MotionGetState(this)) {
            parts->parent = pPL->getPartsPtr(9);
            mode = 0;
            step = 0;
        }
    }
}

void cObjMine::setCartridge()
{
    cParts* body = getPartsPtr(0);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -348.0f;
    pos.y = -63.0f;
    pos.z = 38.0f;
    PSMTXMultVec(body->mat, &pos, &pos);
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = RAD(90.0f);
    speed.x = 3.0f;
    speed.y = 60.0f;
    speed.z = 40.0f;
    speed.x += fRand1_1() * 15.0f;
    speed.y += fRand1_1() * 15.0f;
    speed.z += fRand1_1() * 15.0f;
    PSMTXMultVecSR(body->mat, &speed, &speed);
    obj = SetObj10(WepCommonData(122), WepCommonData(123), &pos, &ang, &speed, 10.0f, 50.0f, 30, 3);
    if (obj != NULL) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->type = 1;
    }
}

void cObjMine::interrupt()
{
    cObjWep::interrupt();
    getPartsPtr(1)->parent = parts;
    resetMotion();
    mode = 0;
    step = 0;
    wep14changeRightHand(pPL, WepData(9));
    pPL->setLeftHand(4);
}

void cObjMine::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(11);
    pl->mot_tbl[0x01] = WepData(38);
    pl->mot_tbl[0x02] = WepData(14);
    pl->mot_tbl[0x03] = WepData(39);
    pl->mot_tbl[0x06] = WepData(16);
    pl->mot_tbl[0x07] = WepData(40);
    pl->mot_tbl[0x08] = WepData(15);
    pl->mot_tbl[0x09] = WepData(41);
    pl->mot_tbl[0x0B] = WepData(17);
    pl->mot_tbl[0x0C] = WepData(42);
    pl->mot_tbl[0x0D] = WepData(12);
    pl->mot_tbl[0x0E] = WepData(43);
    pl->mot_tbl[0x0F] = WepData(13);
    pl->mot_tbl[0x10] = WepData(44);
    pl->mot_tbl[0x39] = WepData(49);
    pl->mot_tbl[0x3A] = WepData(50);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x41] = WepData(51);
    pl->mot_tbl[0x42] = WepData(52);
    pl->mot_tbl[0x3F] = WepData(47);
    pl->mot_tbl[0x40] = WepData(48);
    pl->mot_tbl[0x5B] = WepData(28);
    pl->mot_tbl[0x5C] = WepData(45);
    pl->mot_tbl[0x57] = WepData(29);
    pl->mot_tbl[0x58] = WepData(46);
}

void cObjMine::setHand()
{
    cPlayer* pl = pPL;

    wep14changeRightHand(pl, WepData(9));
    pl->setLeftHand(4);
}
