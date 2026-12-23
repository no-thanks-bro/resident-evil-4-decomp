#include "new.h"
#include "obj_rocket.h"
#include "at_check.h"
#include "at_eff_info.h"
#include "atari.h"
#include "em.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sub.h"
#include "vu0math.h"
#include "weapon.h"


/* How far the explosion reaches. */
static f32 bomb_range = 8000.0f;

/* Where the rocket is in the launcher. */
static Vec rocket_pos = { -136.0f, -30.72f, 118.85f };
static Vec rocket_ang = { 1.57079633f, 0.0f, -1.57079633f };

void cObjRocket::init()
{
    cModelInfo* info = modelInit(WepCommonData(112), WepCommonData(113));

    if (info) {
        if (pG->field_0x7ee3 == 1) {
            info->color.r = 0xFF;
            info->color.g = 0x78;
            info->color.b = 0x80;
            info->color.a = 0xFF;
        }
        atari_info.off();
        light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
        field_0x11d = 0;
    }
}

void cObjRocket::move()
{
    cPlayer* pl = pPL;

    switch (r_no[0]) {
    case 0:
        if (pl->field_0x958->field_0x34 && pl->field_0x958->field_0x34->isTrans()) {
            be_flag |= 2;
        } else {
            be_flag &= ~2;
        }
        matUpdate();
        break;
    case 1: {
        f32 height;
        Vec hit;
        Vec ofs;

        last_pos = pos;
        motionMove();
        if (GetWaterHeight(pos, &height) && pos.y <= height) {
            pos.y = height;
            AtEffInfo* info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)2);
            EstSet(NULL, -1, &pos, NULL, info->field_0x3c, info->field_0x40, 0, 0, NULL, NULL);
            if (info->field_0x3c == 0 && info->field_0x40 == 0x15) {
                /* only where it is flat */
                Vec from;
                Vec to;
                Vec dir;
                Vec cross;

                from.x = pos.x;
                from.y = pos.y - 300.0f;
                from.z = pos.z;
                to.x = pos.x;
                to.y = pos.y + 300.0f;
                to.z = pos.z;
                if (!EatMgr.hitCheck(from, to, &cross, &dir, 0, 0) || dir.y > 0.9f) {
                    EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x28, 0, 0, NULL, NULL);
                }
            }
            AddWaterPower(pos, 1.0f);
            SndCall(1, 0x17, &pos, 0, 0, NULL);
            PlWepHitCheck2(NULL, &last_pos, &pos, 0x12, 0, bomb_range);
            r_no[0] = 2;
        } else if (PlWepHitCheck2(NULL, &last_pos, &pos, 0xD, 1, 3000.0f)) {
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = pos;
            pG->sound_kind = 1;
            PlWepHitCheck2(NULL, &last_pos, &pos, 0x12, 0, bomb_range);
            EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x27, 0, 10, NULL, NULL);
            SndCall(1, 0x14, &pos, 0, 0, NULL);
            r_no[0] = 2;
        } else {
            Vec normal;
            u32 attr = EatMgr.hitCheck(last_pos, pos, &hit, &normal, 0, 0);

            if (attr) {
                PSVECScale(&normal, &ofs, 0.0f);
                ofs.y = 0.0f;
                PSVECAdd(&hit, &ofs, &hit);
                AtEffInfo* info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)EatGetEffectType(attr));
                if (info && normal.y > 0.9f) {
                    EstSet(NULL, -1, &hit, NULL, info->field_0x3c, info->field_0x40, 0, 10, NULL, NULL);
                    if (info->field_0x3c == 0 && info->field_0x40 == 0x15) {
                        /* only where it is flat */
                        Vec from;
                        Vec to;
                        Vec dir;
                        Vec cross;

                        from.x = pos.x;
                        from.y = pos.y - 300.0f;
                        from.z = pos.z;
                        to.x = pos.x;
                        to.y = pos.y + 300.0f;
                        to.z = pos.z;
                        if (!EatMgr.hitCheck(from, to, &cross, &dir, 0, 0) || dir.y > 0.9f) {
                            EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x28, 0, 0, NULL, NULL);
                        }
                    }
                } else {
                    EstSet(NULL, -1, &hit, NULL, EST_COMMON, 0x27, 0, 10, NULL, NULL);
                    EstSet(NULL, -1, &hit, NULL, EST_COMMON, 0x1A, 0, 0, NULL, NULL);
                }
                STA_ON(STATUS_FLAG_22);
                pG->sound_pos = pos;
                pG->sound_kind = 1;
                SndCall(1, 0x14, &pos, 0, 0, NULL);
                PlWepHitCheck2(NULL, &last_pos, &pos, 0x12, 0, bomb_range);
                r_no[0] = 2;
            }
        }
        if (motion.field_0xd4 >= motion.field_0xdc - 1) {
            r_no[0] = 2;
        }
        if (--time < 0) {
            r_no[0] = 2;
        }
        break;
    }
    case 2:
        ObjMgr.destroy(this);
        r_no[0] = 3;
        break;
    }
}

void cObjRocket::fire()
{
    MotionSetCore(this, &motion, (void*)WepCommonData(116), NULL, 0, 1, 0);
    MotionMove(this, NULL);
    EstSet(this, -1, NULL, NULL, EST_COMMON, 0x29, 0, 10, NULL, NULL);
    time = 300;
    field_0x11d = 1;
    r_no[0] = 1;
}

void cObjRocket::beginEvent(u32)
{
    if (r_no[0]) {
        ObjMgr.destroy(this);
    }
}

cObjLauncher::cObjLauncher()
{
    flag = 0;
    rocket = NULL;
}

cObjLauncher::~cObjLauncher()
{
    if (rocket) {
        ObjMgr.destroyNow(rocket);
    }
}

void cObjLauncher::init(const cModel* model)
{
    field_0x414 = 0x35;
    cModelInfo* info = modelInit(WepCommonData(118), WepCommonData(117));

    if (info) {
        if (pG->field_0x7ee3 == 1) {
            info->color.r = 0xA0;
            info->color.g = 0xD0;
            info->color.b = 0xE0;
            info->color.a = 0xFF;
        }
        atari_info.off();
        light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
        grip(false);
        field_0x410 = (cModel*)model;
        if (pG->field_0x7ee3 != 2) {
            field_0x3f0 = WepData(30);
            field_0x3f4 = WepData(30);
        } else {
            field_0x3f0 = WepData(29);
            field_0x3f4 = WepData(29);
        }
        resetMotion();
        if (ItemMgr.bulletNum()) {
            loadRocket();
        }
        if (bulletNum() == 0) {
            pPL->field_0x524 |= 0x400;
        }
    }
}

void cObjLauncher::loadRocket()
{
    if (rocket == NULL) {
        rocket = (cObjRocket*)ObjMgr.createBack(cObjMgr::ID_ROCKET);
        rocket->init();
        rocket->setParent(getPartsPtr(0), rocket_pos, rocket_ang);
        rocket->move();
    }
}

void cObjLauncher::moveFire()
{
    if (field_0x417 == 0) {
        if (rocket) {
            if (!ckBoss()) {
                launch();
                if (pG->field_0x7ee3 == 2) {
                    loadRocket();
                }
            }
            field_0x417 = 1;
        }
    } else if (MotionGetState(this)) {
        setMode(0);
    }
}

/* Does this shot end the fight with the boss the player looks at? */
bool cObjLauncher::ckBoss()
{
    cEm* em = pPL->field_0x8ec;

    if (pG->field_0x7ee3 != 1) {
        return false;
    }
    if (em && em->hp > 0) {
        f32 ang = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, 6.28318531f));

        if (!(ang > 0.523598776f)) {
            Vec from;
            Vec to;

            partsWorldCalc();
            getMarkerPos(from, to);
            PSVECSubtract(&to, &from, &from);
            SYS_ON(SYSTEM_FLAG_15);
            KeyStop(0x540EFCF1000);
            RMF_ON(pPL->field_0x8f0);
            return true;
        }
    }
    return false;
}

void cObjLauncher::launch()
{
    Vec dir;

    PSVECSubtract(&target, &start, &dir);
    rocket->ang.x = -VecElevation(dir);
    rocket->ang.y = Vu0Atan2f(dir.x, dir.z);
    rocket->ang.z = 0.0f;
    rocket->pos = start;
    rocket->parts->parent = rocket;
    rocket->be_flag |= 2;
    rocket->fire();
    rocket = NULL;
    flag |= 1;
    EstSet(this, -1, NULL, NULL, 0x4A, 0, 0, 10, NULL, NULL);
    SndCall(2, 0, &pos, 0, 0, NULL);
    STA_ON(STATUS_FLAG_08);
}

void cObjLauncher::moveDrop()
{
    switch (field_0x417) {
    case 0:
        drop(true);
        field_0x417 = 1;
        break;
    case 1:
        break;
    }
}

inline void Launcher_flagOff(cObjLauncher* obj, u32 bit) { obj->flag &= ~bit; }

/* An empty launcher is left on the ground, and the one in the hand is not seen any more. */
void cObjLauncher::drop(bool sound)
{
    cObjWep* obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_LAUNCHER);

    if (obj) {
        obj->init(pPL);
        obj->parentRelease();
        obj->motion.data = NULL;
        obj->parts->ang.x = 0.0f;
        obj->parts->ang.y = 0.0f;
        obj->parts->ang.z = 0.0f;
        obj->field_0x416 = 6;
        obj->field_0x417 = 1;

        Vec from = obj->pos;
        Vec to;
        to.x = obj->pos.x;
        to.y = obj->pos.y - 10000.0f;
        to.z = obj->pos.z;
        Vec hit;
        u32 attr = EatMgr.hitCheck(from, to, &hit, NULL, 0, 0);
        if (!(attr & 0x1000000) || attr & 0x40) {
            ObjMgr.destroy(obj);
        } else {
            obj->pos = hit;
            obj->pos.y += 100.0f;
            obj->ang.x = obj->ang.z = 0.0f;
            obj->ang.y = LIMIT_ANGLE(pPL->ang.y + 1.57079633f);
            if (sound) {
                SndCall(2, 3, &obj->parts->world, 0, 0, NULL);
            }
        }
    }
    Launcher_flagOff(this, 1);
    setDisp(0, false);
}

/* In the hand, or on the back. */
void cObjLauncher::grip(bool hand)
{
    if (pG->field_0x7ee3 == 2) {
        parts->parent = pPL->getPartsPtr(10);
        motionSet(WepData(29), 0, 0, 1, 0);
    } else if (hand == true) {
        parts->parent = pPL->getPartsPtr(10);
        motionSet(WepData(29), 0, 0, 1, 0);
    } else {
        gripBack();
    }
}

void cObjLauncher::gripBack()
{
    parts->parent = pPL->getPartsPtr(2);
    motionSet(WepData(31), 0, 0, 1, 0);
}

int cObjLauncher::keyKamae()
{
    if (Key.on & 0x10 && ItemMgr.bulletNum()) {
        return 1;
    }
    return 0;
}

void cObjLauncher::interrupt()
{
    cObjWep::interrupt();
    if (pG->field_0x7ee3 == 2) {
        grip(true);
    } else if (flag & 1) {
        drop(true);
    } else {
        grip(false);
    }
}

void cObjLauncher::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(8);
    pl->field_0x528[0x02] = WepData(9);
    pl->field_0x528[0x06] = WepData(11);
    pl->field_0x528[0x08] = WepData(10);
    pl->field_0x528[0x0B] = WepData(12);
    pl->field_0x528[0x0D] = WepData(13);
    pl->field_0x528[0x0F] = WepData(14);
    pl->field_0x528[0x01] = WepData(33);
    pl->field_0x528[0x03] = WepData(34);
    pl->field_0x528[0x07] = WepData(36);
    pl->field_0x528[0x09] = WepData(35);
    pl->field_0x528[0x0C] = WepData(37);
    pl->field_0x528[0x0E] = WepData(38);
    pl->field_0x528[0x10] = WepData(39);
    pl->field_0x528[0x3D] = WepCommonData(93);
    if (pG->field_0x7ee3 != 2) {
        pl->field_0x528[0x39] = WepData(42);
        pl->field_0x528[0x3A] = WepData(43);
        pl->field_0x528[0x41] = WepData(44);
        pl->field_0x528[0x42] = WepData(45);
        pl->field_0x528[0x3F] = WepData(40);
        pl->field_0x528[0x40] = WepData(41);
    } else if (parts->parent == pPL->getPartsPtr(2)) {
        gripBack();
    } else {
        grip(true);
    }
    pl->field_0x528[0x55] = WepData(26);
    pl->field_0x528[0x59] = WepData(46);
    pl->field_0x528[0x5B] = WepData(27);
    pl->field_0x528[0x57] = WepData(28);
    setHand();
}

void cObjLauncher::setHand()
{
    cPlayer* pl = pPL;

    if (!(pl->field_0x524 & 0x400)) {
        pl->body->initWepHand(WepData(7));
        pl->setRightHand(1);
        pl->setLeftHand(4);
        setDisp(0, true);
        loadRocket();
    } else {
        pl->body->initWepHand(WepCommonData(18));
        pl->setRightHand(1);
        pl->setLeftHand(0);
        setDisp(0, false);
    }
}
