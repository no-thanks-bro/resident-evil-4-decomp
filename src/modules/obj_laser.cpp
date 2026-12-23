#include "new.h"
#include "obj_laser.h"
#include "atari.h"
#include "esp01.h"
#include "esp_sub.h"
#include "est.h"
#include "motion.h"
#include "pl_class.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "vu0math.h"
#include "weapon.h"
#include "global.h"

static void Laser_beam(Vec from, Vec to, u8 r, u8 g, u8 b, u8 a, float len, u32 no);

void ObjLaser_init(cObj* obj)
{
    new (obj) cObjLaser;
}

void cObjLaser::init(const cModel* model)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 500.0f, 0.0f, 0.0f };

    field_0x414 = 0x41;
    if (modelInit(WepData(8), WepData(7))) {
        atari_info.init(0.0f, 100.0f, 0.0f, 0.0f, 100.0f, 100.0f, 100.0f, 1, 0, 0);
        atari_info.off();
        parts->parent = model->getPartsPtr(9);
        light_info.init2(1, 1, (Vec*)&light_pos, (Vec*)&light_area, 1);
        field_0x410 = (cModel*)model;
        SetDataAdr(field_0x3f0, WepData(36));
        resetMotion();
        wait = 0;
        wait_max = 60;
        charge = 0;
        charge_max = 60;
        setAbility(5.73f, 2.86f, 0.2864f, 0.2864f);
    }
}

/* The left hand takes the grip. */
static void Laser_gripToHand(cObjLaser* obj)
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

static void Laser_gripToBody(cObjLaser* obj)
{
    obj->getPartsPtr(1)->parent = obj->parts;
}

void cObjLaser::moveAll()
{
    if (!ckState(this, FLAG_READY)) {
        if (++wait >= wait_max) {
            wait = wait_max;
            field_0x419 |= FLAG_READY;
        }
    }
}

void cObjLaser::moveReady()
{
    switch (field_0x417) {
    case 0:
        MotionSetCore(this, &motion, (void*)WepData(48), NULL, 0, 0, 0);
        Laser_gripToBody(this);
        field_0x419 &= ~(FLAG_CHARGE | FLAG_FULL | FLAG_SCOPE);
        charge = 0;
        field_0x417 = 1;
    case 1:
        if (MotionGetState(this)) {
            field_0x417++;
        }
        break;
    }
}

void cObjLaser::moveSet()
{
    switch (field_0x417) {
    case 0:
        Laser_gripToHand(this);
        MotionSetCore(this, &motion, (void*)WepData(36), NULL, 0, 0, 0);
        field_0x417++;
        break;
    case 1:
        if (ckState(this, FLAG_CHARGE)) {
            if (sound) {
                SndStop(sound, 2);
                sound = 0;
            }
            sound = SndCall(2, 4, &pos, 0, 0, NULL);
            MotionSetCore(this, &motion, (void*)WepData(37), NULL, 0, 0, 0);
            EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x57, 3, 0, 10, pPL, NULL);
            field_0x417++;
            field_0x41a = 0;
        }
        break;
    case 2:
        if (field_0x41a % 6 == 0) {
            EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x57, 1, 0, 10, pPL, NULL);
        }
        if (field_0x41a % 12 == 0) {
            VibSetData(DataAdr(pG->field_0x50, 7), 10, 1);
        }
        field_0x41a++;
        if (ckState(this, FLAG_FULL)) {
            VibSetData(DataAdr(pG->field_0x50, 7), 0, 1);
            SndCall(2, 6, &pos, 0, 0, NULL);
            EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x57, 4, 0, 10, pPL, NULL);
            field_0x417++;
        }
        break;
    case 3:
        if (++field_0x41a > 8) {
            field_0x41a = 0;
            VibSetData(DataAdr(pG->field_0x50, 7), 10, 1);
        }
        break;
    }
}

void cObjLaser::moveFire()
{
    if (field_0x417 == 0) {
        EffectEspDelete(0, 10, pPL, NULL);
        EffectEspgenDelete(0, 10, pPL);
        EffectEfmDelete(0, 10, pPL);
        if (sound) {
            SndStop(sound, 2);
            sound = 0;
        }
        Laser_gripToHand(this);
        setBullet();
        if (!ckState(this, FLAG_FULL)) {
            MotionSetCore(this, &motion, (void*)WepData(38), NULL, 5, 0, 0);
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        } else {
            MotionSetCore(this, &motion, (void*)WepData(34), NULL, 5, 0, 0);
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        STA_ON(STATUS_FLAG_08);
        field_0x419 &= ~(FLAG_CHARGE | FLAG_FULL | FLAG_SCOPE | FLAG_READY);
        charge = 0;
        wait = 0;
        field_0x417++;
    }
    if (MotionGetState(this)) {
        field_0x416 = 0;
        field_0x417 = 0;
    }
}

/* The beam: three sprites from the muzzle to the first wall, and the light where it ends. */
static void Laser_beam(Vec from, Vec to, u8 r, u8 g, u8 b, u8 a, float len, u32 no)
{
    Vec hit;
    Vec speed;
    cEsp* esp;
    u32 i;

    if (EatMgr.hitCheck(from, to, &hit, NULL, 0, 0)) {
        to = hit;
    }
    for (i = 0; i < 3; i++) {
        if (EspEstSetSelect(0x57, 2, i, &esp, 1)) {
            ((cEsp01*)esp)->work.pos = from;
            esp->pos = from;
            PSVECSubtract(&to, &from, &speed);
            esp->speed = speed;
            esp->r = r * esp->r;
            esp->g = g * esp->g;
            esp->b = b * esp->b;
            esp->a = a * esp->a;
            esp->r *= 1.0f / 255.0f;
            esp->g *= 1.0f / 255.0f;
            esp->b *= 1.0f / 255.0f;
            esp->a *= 1.0f / 255.0f;
            esp->flag2 |= 0x40;
            esp->core.field_0x00 = 0;
            esp->core.field_0x02 = 0;
            esp->core.owner = NULL;
        }
    }
    EstSet(NULL, 0xFFFFFFFF, &to, NULL, 0x57, 6, 0, 0, NULL, NULL);
}

void cObjLaser::setBullet()
{
    static Vec hit_pos;
    cPlayer* pl = pPL;
    int hits = 0;
    Vec from;
    Vec to;
    Vec ang;
    Vec dir;

    if (!ckState(this, FLAG_FULL)) {
        cParts* muzzle;

        pl->field_0x990 = 0;
        muzzle = getPartsPtr(8);
        ang.x = 800.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        PSMTXMultVec(muzzle->field_0x10, &ang, &ang);
        from.x = -3000.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        PSMTXMultVec(parts->field_0x10, &from, &from);
        hit_pos = from;
        dir = hit_pos;
        if (!EatMgr.hitCheck(ang, dir, &to, NULL, 0, 0)) {
            hits += PlWepHitCheck2(NULL, &dir, &dir, 0x2E, 0, 3300.0f);
        }
        from.x = -1500.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        PSMTXMultVec(parts->field_0x10, &from, &from);
        hit_pos = from;
        dir = hit_pos;
        if (!EatMgr.hitCheck(ang, dir, &to, NULL, 0, 0)) {
            hits += PlWepHitCheck2(NULL, &dir, &dir, 0x2E, 0, 1800.0f);
        }
        from.x = -300.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        PSMTXMultVec(parts->field_0x10, &from, &from);
        hit_pos = from;
        dir = hit_pos;
        if (!EatMgr.hitCheck(ang, dir, &to, NULL, 0, 0)) {
            hits += PlWepHitCheck2(NULL, &dir, &dir, 0x2E, 0, 800.0f);
        }
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x57, 0, 0, 0, NULL, NULL);
        SndCall(2, 2, &hit_pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        STA_ON(STATUS_FLAG_22);
        pG->sound_pos = hit_pos;
        pG->sound_kind = 1;
    } else {
        cParts* muzzle;
        int i;

        pl->field_0x990 = 1;
        pl->partsWorldCalc();
        muzzle = getPartsPtr(8);

        Vec offset[5] = {
            { 0.0f, 0.0f, 0.0f }, { 0.0f, 100.0f, 0.0f }, { 0.0f, -100.0f, 0.0f },
            { 0.0f, 0.0f, 100.0f }, { 0.0f, 0.0f, -100.0f },
        };
        Mtx mtx;

        for (i = 0; i < 5; i++) {
            from.x = offset[i].x + 800.0f;
            from.y = offset[i].y + 0.0f;
            from.z = offset[i].z + 0.0f;
            PSMTXMultVec(muzzle->field_0x10, &from, &from);
            to.x = offset[i].x + -50000.0f;
            to.y = offset[i].y + 0.0f;
            to.z = offset[i].z + 0.0f;
            PSMTXMultVecSR(muzzle->field_0x10, &to, &to);
            PSVECAdd(&from, &to, &to);
            hits += PlWepHitCheck2(pl, &from, &to, 0x2E, 0, 6000.0f);
        }
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        PSMTXMultVec(muzzle->field_0x10, &from, &from);
        to.x = -50000.0f;
        to.y = 0.0f;
        to.z = 0.0f;
        PSMTXMultVecSR(muzzle->field_0x10, &to, &to);
        PSVECAdd(&from, &to, &to);
        Laser_beam(from, to, 255, 255, 255, 255, 192000.0f, 0);

        dir.x = -1000.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        PSMTXMultVecSR(muzzle->field_0x10, &dir, &dir);
        ang.x = 0.0f;
        ang.y = LIMIT_ANGLE(Vu0Atan2f(dir.x, dir.z));
        ang.z = 0.0f;
        PSMTXRotRad(mtx, 'y', -ang.y);
        PSMTXMultVecSR(mtx, &dir, &dir);
        ang.x = LIMIT_ANGLE(-Vu0Atan2f(dir.y, dir.z));
        EstSet(this, 0xFFFFFFFF, &from, &ang, 0x57, 8, 0, 0, NULL, NULL);
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0x57, 5, 0, 0, NULL, NULL);
        SndCall(2, 0, &hit_pos, 0, 0, NULL);
        STA_ON(STATUS_FLAG_08);
        STA_ON(STATUS_FLAG_22);
        pG->sound_pos = from;
        pG->sound_kind = 1;
    }
    if (hits > 0) {
        pG->hit_cnt++;
        pG->hit_cnt_all++;
    }
    pG->shot_cnt++;
    pG->shot_cnt_all++;
}

void cObjLaser::moveDown()
{
    switch (field_0x417) {
    case 0:
        EffectEspDelete(0, 10, pPL, NULL);
        EffectEspgenDelete(0, 10, pPL);
        EffectEfmDelete(0, 10, pPL);
        if (sound) {
            SndStop(sound, 2);
            sound = 0;
        }
        MotionSetCore(this, &motion, (void*)WepData(49), NULL, 5, 0, 0);
        Laser_gripToBody(this);
        field_0x419 &= ~(FLAG_CHARGE | FLAG_FULL | FLAG_SCOPE);
        charge = 0;
        field_0x417 = 1;
        break;
    case 1:
        if (MotionGetState(this)) {
            field_0x416 = 0;
            field_0x417 = 0;
        }
        break;
    }
}

void cObjLaser::interrupt()
{
    cObjWep::interrupt();
    Laser_gripToBody(this);
    resetMotion();
    field_0x416 = 0;
    field_0x417 = 0;
    EffectEspDelete(0, 10, pPL, NULL);
    EffectEspgenDelete(0, 10, pPL);
    EffectEfmDelete(0, 10, pPL);
    if (sound) {
        SndStop(sound, 2);
        sound = 0;
    }
    MotionSetCore(this, &motion, (void*)WepData(36), NULL, 5, 0, 0);
    wep51changeRightHand(pPL, WepData(9));
    pPL->setLeftHand(4);
    field_0x419 &= ~(FLAG_CHARGE | FLAG_FULL | FLAG_SCOPE);
    charge = 0;
}

void cObjLaser::setMotion(cPlayer* pl)
{
    pl->field_0x528[0x00] = WepData(11);
    pl->field_0x528[0x01] = WepData(25);
    pl->field_0x528[0x02] = WepData(14);
    pl->field_0x528[0x03] = WepData(26);
    pl->field_0x528[0x06] = WepData(16);
    pl->field_0x528[0x07] = WepData(27);
    pl->field_0x528[0x08] = WepData(15);
    pl->field_0x528[0x09] = WepData(28);
    pl->field_0x528[0x0B] = WepData(17);
    pl->field_0x528[0x0C] = WepData(29);
    pl->field_0x528[0x0D] = WepData(12);
    pl->field_0x528[0x0E] = WepData(30);
    pl->field_0x528[0x0F] = WepData(13);
    pl->field_0x528[0x10] = WepData(31);
    pl->field_0x528[0x39] = 0;
    pl->field_0x528[0x3A] = 0;
    pl->field_0x528[0x3D] = 0;
    pl->field_0x528[0x41] = 0;
    pl->field_0x528[0x42] = 0;
    pl->field_0x528[0x3F] = 0;
    pl->field_0x528[0x40] = 0;
    pl->field_0x528[0x5B] = WepData(23);
    pl->field_0x528[0x5C] = WepData(32);
    pl->field_0x528[0x57] = WepData(24);
    pl->field_0x528[0x58] = WepData(33);
}

void cObjLaser::setHand()
{
    cPlayer* pl = pPL;

    wep51changeRightHand(pl, WepData(9));
    pl->setLeftHand(4);
}
