/* Krauser's Bow. */
#include "new.h"
#include "light.h"
#include "atari.h"
#include "eff_sys.h"
#include "em_mine.h"
#include "global.h"
#include "item.h"
#include "motion.h"
#include "obj.h"
#include "obj_bow.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "pl_klauser.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "vu0math.h"
#include "weapon.h"

void Wep28_init(cPlayer* pl)
{
    cObjWep* bow = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_ADA_BOW);

    if (bow) {
        pl->wep->obj = bow;
        bow->init(pl);
        bow->setMotion(pl);

        cObjWep* allow = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_ADA_ALLOW);
        if (allow) {
            pl->wep->obj2 = allow;
            allow->init(pl);
            allow->setDisp(1, false);
            ((cObjBow*)pl->wep->obj)->allow = allow;
            EspDataLoad(WepData(4), 0x53, ESP_DATALOAD_FLG_1);
        }
    }
}

void cObjBow::moveReady()
{
    if (step == 0) {
        MotionSetCore(this, &motion, (void*)WepData(46), NULL, 0, 0, 0);
        if (allow) {
            allow->motionSet(WepCommonData(140), 0, 0, 1, 0);
        }
        step = 1;
    }
    if (MotionCheckCrossFrame(&motion, 10.0f)) {
        SndCall(2, 0, &parts->world, 0, 0, NULL);
        if (ItemMgr.bulletNum()) {
            cModelInfo* arrow = ((cPlKlauser*)pPL)->arrow;

            if (IsValidAdr(arrow)) {
                arrow->be_flag |= INFO_BE_TRANS;
            }
        }
    }
    if (MotionGetState(this)) {
        mode = 0;
        step = 0;
    }
}

void cObjBow::moveFire()
{
    if (step == 0) {
        u32 mot;

        if (ItemMgr.bulletNum()) {
            mot = WepData(47);
        } else {
            mot = WepData(44);
        }
        MotionSetCore(this, &motion, (void*)mot, NULL, 0, 0, 0);
        setDispAllow(false);
        setAllow();
        if (ItemMgr.bulletNum() == 0) {
            cModelInfo* arrow = ((cPlKlauser*)pPL)->arrow;

            if (IsValidAdr(arrow)) {
                arrow->be_flag &= ~INFO_BE_TRANS;
            }
        }
        SndCall(2, 1, &parts->world, 0, 0, NULL);
        step = 1;
    }
    if (MotionGetState(this)) {
        mode = 0;
        step = 0;
    }
}

void cObjBow::moveDown()
{
    if (step == 0) {
        setDispAllow(false);
        resetMotion();
        step = 1;
    }
    if (MotionGetState(this)) {
        mode = 0;
        step = 0;
    }
}

void cObjBow::init(const cModel* model)
{
    if (modelInit(WepData(5), WepData(6))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 100.0f, 100.0f, 100.0f, 1, 0, 0);
        atari_info.off();
        parts->parent = model->getPartsPtr(16);
        light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
        parent_model = (cModel*)model;
        SetDataAdr(rest_mot, WepData(45));
        SetDataAdr(empty_mot, WepData(45));
        resetMotion();
        setDispAllow(false);
        allow = NULL;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

/* The arrow that lies on the bow is a part of its model. */
void cObjBow::setDispAllow(bool disp)
{
    cParts* parts = getPartsPtr(4);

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

void cObjBow::setMotion(cPlayer* pl)
{
    pl->mot_tbl[0x00] = WepData(10);
    pl->mot_tbl[0x02] = WepData(11);
    pl->mot_tbl[0x03] = WepData(17);
    pl->mot_tbl[0x06] = WepData(13);
    pl->mot_tbl[0x07] = WepData(19);
    pl->mot_tbl[0x08] = WepData(12);
    pl->mot_tbl[0x09] = WepData(18);
    pl->mot_tbl[0x0B] = WepData(14);
    pl->mot_tbl[0x0C] = WepData(20);
    pl->mot_tbl[0x0D] = WepData(15);
    pl->mot_tbl[0x0E] = WepData(21);
    pl->mot_tbl[0x0F] = WepData(16);
    pl->mot_tbl[0x10] = WepData(22);
    pl->mot_tbl[0x39] = WepData(25);
    pl->mot_tbl[0x3A] = WepData(26);
    pl->mot_tbl[0x3D] = DataAdr(pG->pl_data, 93);
    pl->mot_tbl[0x41] = WepData(27);
    pl->mot_tbl[0x42] = WepData(28);
    pl->mot_tbl[0x3F] = WepData(23);
    pl->mot_tbl[0x40] = WepData(24);
    setHand();
    if (ItemMgr.bulletNum()) {
        cModelInfo* arrow = ((cPlKlauser*)pPL)->arrow;

        if (IsValidAdr(arrow)) {
            arrow->be_flag |= INFO_BE_TRANS;
        }
    } else {
        cModelInfo* arrow = ((cPlKlauser*)pPL)->arrow;

        if (IsValidAdr(arrow)) {
            arrow->be_flag &= ~INFO_BE_TRANS;
        }
    }
}

void cObjBow::setHand()
{
    cPlayer* pl = pPL;

    pl->body->initWepHand(WepData(7));
    pl->setRightHand(0);
    pl->setLeftHand(7);
}

/* Sends off the arrow. */
void cObjBow::setAllow()
{
    static const Vec allow_speed = { -1500.0f, 0.0f, 0.0f };
    cParts* hand = pPL->getPartsPtr(10);
    Vec speed;
    Vec hit;
    Vec normal;
    Vec* from;

    PSMTXMultVecSR(hand->mat, &allow_speed, &speed);
    from = &hand->world;
    if (EatMgr.hitCheck(pPL->getPartsPtr(0)->world, *from, &hit, &normal, 0, 0)) {
        PSVECScale(&normal, &normal, 2000.0f);
        PSVECAdd(&hit, &normal, from);
        setPos(*from);
    }
    SetMine(WepCommonData(137), WepCommonData(138), from, &speed, 2);
}

int cObjBow::keyKamae()
{
    if (STA_CK(STATUS_FLAG_68)) {
        return cObjWep::keyKamae();
    }
    if ((Key.on & 0x10) && ItemMgr.bulletNum()) {
        return 1;
    }
    return 0;
}

void cObjBow::interrupt()
{
    cObjWep::interrupt();
    setDispAllow(false);
    if (allow) {
        allow->setDisp(1, false);
    }
    resetMotion();
    mode = 0;
    step = 0;
}

void ObjKlauBow_init(cObj* obj)
{
    new (obj) cObjBow;
}

void cObjAllow::moveFire()
{
}

void cObjAllow::init(const cModel* model)
{
    if (modelInit(WepCommonData(137), WepCommonData(138))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 100.0f, 100.0f, 100.0f, 1, 0, 0);
        atari_info.off();
        light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
        pos.x = -850.0f;
        pos.y = 5.0f;
        pos.z = 24.0f;
        ang.x = 0.0f;
        ang.y = RAD(-90.0f);
        ang.z = 0.0f;
        parentSet(model, 10, &pos, &ang);
    }
}

void cObjAllow::setMotion(cPlayer* pl)
{
}

void ObjKlauAllow_init(cObj* obj)
{
    new (obj) cObjAllow;
}

extern "C" void _prolog()
{
    WeaponInitFunc = Wep28_init;
    WeaponMoveFunc = PlBowMove;
    ObjInitFunc[cObjMgr::ID_ADA_BOW] = ObjKlauBow_init;
    ObjInitFunc[cObjMgr::ID_ADA_ALLOW] = ObjKlauAllow_init;
}

extern "C" void _epilog()
{
    cModelInfo* arrow = ((cPlKlauser*)pPL)->arrow;

    if (IsValidAdr(arrow)) {
        arrow->be_flag &= ~INFO_BE_TRANS;
    }
    ObjInitFunc[cObjMgr::ID_ADA_BOW] = NULL;
    ObjInitFunc[cObjMgr::ID_ADA_ALLOW] = NULL;
}

extern "C" void _unresolved()
{
}
