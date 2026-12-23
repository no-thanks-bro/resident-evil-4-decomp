#include "pl_damage.h"
#include "em_atck.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "sub.h"
#include "vu0math.h"

/* cPlayer::field_0x4f0 when the damage comes from no direction */
#define NO_DIRECTION 123.0f

static void Damage_normal(cPlayer* pl);
static void Damage_blow(cPlayer* pl);
static void Damage_small(cPlayer* pl);

/* Turns the player to where the damage comes from; his body follows in the next frames. */
static inline void turnToDamage(cPlayer* pl)
{
    if (pl->field_0x4f0 != NO_DIRECTION) {
        float turn = Muku2(pl->ang.y, pl->field_0x4f0, PI);

        pl->ang.y = turn + pl->ang.y;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        pl->getPartsPtr(0)->ang.y -= turn;
        pl->field_0x4d4 = 1;
    } else {
        pl->field_0x4d4 = 0;
    }
}

static inline void endDamage(cPlayer* pl)
{
    pl->dmg_info.flag = 0;
    pl->dmg_info.time = 5;
    EndPlDamage();
    pl->setRno(0, 0, 0, 0);
}

/* He lies on the ground and gets up. */
static inline void standUpInit(cPlayer* pl)
{
    MotionSetCore(pl, &pl->motion, (void*)PlData(79), (void*)PlData(80), 3, 5, 0);
    EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, ChkWaterEffectEnable(pl->pos) ? 0x10 : 0xF, 0, 0, pl, NULL);
    pl->r_no[2] = 11;
}

void Pl_R0_Damage(cPlayer* pl)
{
    static void (*tbl[])(cPlayer*) = { Damage_normal, Damage_blow, Damage_small };

    tbl[pl->r_no[1]](pl);
}

static void Damage_normal(cPlayer* pl)
{
    u32 mot;
    u32 seq = 0;
    Vec pos;
    Vec dir;
    float water;

    switch (pl->r_no[2]) {
    case 0:
        pl->beginDamage();
        if (pG->pl_life <= 0) {
            pl->r_no[3] = 6;
        }
        switch (pl->r_no[3]) {
        default:
            pl->r_no[3] = 0;
        case 0:
            mot = PlData(72);
            pl->field_0x4d0 = 30;
            break;
        case 1:
            mot = PlData(73);
            pl->field_0x4d0 = 35;
            break;
        case 2:
        case 4:
            mot = PlData(74);
            seq = PlData(100);
            pl->field_0x4d0 = 35;
            break;
        case 3:
        case 5:
            mot = PlData(75);
            seq = PlData(101);
            pl->field_0x4d0 = 35;
            break;
        case 6:
            mot = PlData(76);
            seq = PlData(77);
            pl->field_0x4d0 = 999;
            break;
        }
        MotionSetCore(pl, &pl->motion, (void*)mot, (void*)seq, 5, 1, 0);
        turnToDamage(pl);
        if (pl->r_no[3] != 6) {
            PlSetDamageSe(0);
        }
        pl->setFace(cPlayer::FACE_TYPE_1);
        pl->dmg_info.time |= 0x80;
        if (pG->field_0x7eea == 1 && pG->field_0x7eed == 2) {
            EmDmBloodSet2(pl, 3, 14, 0, 0, 0);
            if (EmGetDmPos(pl, &pos, &dir)) {
                SndCall(1, 0x4D, &pos, pl->id, 0, NULL);
            }
        }
        pl->r_no[2] = 1;
    case 1:
        if (pl->motion.field_0xd4 > 19.7f && pl->motion.field_0xd4 < 20.3f) {
            pl->setFace(cPlayer::FACE_TYPE_0);
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        }
        if (pl->motionMove() || (pl->field_0x4d0 == 0 && Key.on & 0x10F)) {
            if (pl->r_no[3] == 6) {
                pl->setRno(2, 2, 0, 0);
            } else {
                endDamage(pl);
            }
        }
        if (pl->field_0x4d4) {
            pl->getPartsPtr(0)->ang.y += Muku2(pl->getPartsPtr(0)->ang.y, 0.0f, PI / 10);
        }
        break;
    case 10:
        standUpInit(pl);
    case 11:
        if (pl->motion.field_0xd4 > 34.7f && pl->motion.field_0xd4 < 35.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, NULL);
        }
        if (pl->motion.field_0xd4 > 52.7f && pl->motion.field_0xd4 < 53.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, NULL);
        }
        if (pl->motion.field_0xd4 > 59.7f && pl->motion.field_0xd4 < 60.3f) {
            SndCall(1, 0x29, &pl->getPartsPtr(2)->world, 0, 0, NULL);
        }
        if (GetWaterHeight(pl->pos, &water) && water > pl->pos.y
            && (MotionCheckCrossFrame(&pl->motion, 48.0f) || MotionCheckCrossFrame(&pl->motion, 54.0f)
                || MotionCheckCrossFrame(&pl->motion, 65.0f))) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x23, 0, 0, pl, NULL);
        }
        if (GetWaterHeight(pl->pos, &water) && pl->parts->world.y < water
            && MotionCheckCrossFrame(&pl->motion, 18.0f)) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x24, 0, 0, pl, NULL);
        }
        if (pl->motionMove()) {
            endDamage(pl);
        }
        break;
    }
}

/* A blow that throws him to the ground */
static void Damage_blow(cPlayer* pl)
{
    u32 mot;
    u32 seq;
    float water;

    switch (pl->r_no[2]) {
    case 0:
        pl->beginDamage();
        pl->field_0x4d0 = pG->pl_life <= 0;
        if (pl->field_0x4d0) {
            mot = PlData(78);
            seq = PlData(102);
        } else {
            mot = PlData(81);
            seq = PlData(103);
        }
        MotionSetCore(pl, &pl->motion, (void*)mot, (void*)seq, 5, 1, 0);
        if (pl->field_0x4d0) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, ChkWaterEffectEnable(pl->pos) ? 0xE : 0xD, 0, 0, pl, NULL);
        } else {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, ChkWaterEffectEnable(pl->pos) ? 6 : 5, 0, 0, pl, NULL);
        }
        turnToDamage(pl);
        if (pl->field_0x4d0 == 0) {
            PlSetDamageSe(0);
        } else {
            SndCall(1, 0x4A, &pl->getPartsPtr(2)->world, 0, 0, NULL);
        }
        pl->setFace(cPlayer::FACE_TYPE_1);
        pl->dmg_info.time |= 0x80;
        pl->field_0x4d8 = 0;
        pl->r_no[2] = 1;
    case 1:
        if (MotionCheckCrossFrame(&pl->motion, 20.0f)) {
            pl->setFace(cPlayer::FACE_TYPE_0);
        }
        if (pl->field_0x4d0 == 0 && pl->motion.field_0xd4 > 9.7f && pl->motion.field_0xd4 < 10.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, NULL);
        }
        if (pl->motion.field_0xd4 >= 5.0f && pl->field_0x4d8 == 0 && GetWaterHeight(pl->parts->world, &water)
            && pl->parts->world.y < water + 400.0f) {
            pl->field_0x4d8 = 1;
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x24, 0, 0, pl, NULL);
        }
        if (pl->motionMove()) {
            if (pl->field_0x4d0) {
                pl->setRno(2, 2, 0, 0);
            } else {
                pl->r_no[2] = 10;
            }
        }
        break;
    case 10:
        standUpInit(pl);
    case 11:
        if (pl->motion.field_0xd4 > 34.7f && pl->motion.field_0xd4 < 35.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, NULL);
        }
        if (pl->motion.field_0xd4 > 52.7f && pl->motion.field_0xd4 < 53.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, NULL);
        }
        if (pl->motion.field_0xd4 > 59.7f && pl->motion.field_0xd4 < 60.3f) {
            SndCall(1, 0x29, &pl->getPartsPtr(2)->world, 0, 0, NULL);
        }
        if (GetWaterHeight(pl->pos, &water) && water > pl->pos.y
            && (MotionCheckCrossFrame(&pl->motion, 48.0f) || MotionCheckCrossFrame(&pl->motion, 54.0f)
                || MotionCheckCrossFrame(&pl->motion, 65.0f))) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x23, 0, 0, pl, NULL);
        }
        if (GetWaterHeight(pl->pos, &water) && pl->parts->world.y < water
            && MotionCheckCrossFrame(&pl->motion, 18.0f)) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x24, 0, 0, pl, NULL);
        }
        if (pl->motionMove()) {
            endDamage(pl);
        }
        break;
    }
}

static void Damage_small(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pl->beginDamage();
        MotionSetCore(pl, &pl->motion, (void*)PlData(82), NULL, 5, 1, 0);
        turnToDamage(pl);
        pl->setFace(cPlayer::FACE_TYPE_1);
        pl->dmg_info.time |= 0x80;
        pl->r_no[2] = 1;
    case 1:
        if (pl->motion.field_0xd4 > 19.7f && pl->motion.field_0xd4 < 20.3f) {
            pl->setFace(cPlayer::FACE_TYPE_0);
        }
        if (pl->motionMove()) {
            endDamage(pl);
        }
        break;
    }
}

void Pl_R0_Die(cPlayer* pl)
{
    switch (pl->r_no[1]) {
    case 0:
        pl->beginDamage();
        MotionSetCore(pl, &pl->motion, (void*)PlData(76), (void*)PlData(77), 5, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, ChkWaterEffectEnable(pl->pos) ? 4 : 3, 0, 0, pl, NULL);
        pl->dmg_info.time |= 0x80;
        if (pl->body->field_0x24) {
            SndCall(1, 0xD, &pl->getPartsPtr(4)->world, 0, 0, NULL);
            pl->setFace(cPlayer::FACE_TYPE_1);
        }
        pl->atari_info.field_0x1c = 4;
        pl->r_no[1] = 1;
        pl->field_0x4d0 = 0;
    case 1:
        switch (pG->field_0x7eea) {
        default:
            if (pl->motion.field_0xd4 > 39.7f && pl->motion.field_0xd4 < 40.3f) {
                VibSetData(DataAdr(pG->field_0x50, 7), 3, 1);
            }
            if (pl->motion.field_0xd4 > 69.7f && pl->motion.field_0xd4 < 70.3f) {
                VibSetData(DataAdr(pG->field_0x50, 7), 3, 1);
            }
            break;
        case 1:
        case 2:
            if (pl->motion.field_0xd4 > 32.7f && pl->motion.field_0xd4 < 33.3f) {
                VibSetData(DataAdr(pG->field_0x50, 7), 3, 1);
            }
            if (pl->motion.field_0xd4 > 58.7f && pl->motion.field_0xd4 < 59.3f) {
                VibSetData(DataAdr(pG->field_0x50, 7), 3, 1);
            }
            break;
        }
        if (pl->motionMove()) {
            pl->r_no[1] = 2;
        }
        break;
    case 2:
        pl->motionMove();
        break;
    }
}
