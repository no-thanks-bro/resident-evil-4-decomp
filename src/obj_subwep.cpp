/* What the player throws: grenades, fire bottles, flashes and eggs. */
#include "new.h"
#include "obj_subwep.h"
#include "at_check.h"
#include "at_eff_info.h"
#include "atari.h"
#include "dmg.h"
#include "em_atck.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"
#include "weapon.h"

static void SubWep_SpeedSet(Vec* speed, float pitch);

static void (cSubWep::*SubWep_move_tbl[])() = {
    &cSubWep::moveNormal,
    &cSubWep::moveWater,
};

void cSubWep::move()
{
    (this->*SubWep_move_tbl[r_no[0]])();
}

void cSubWep::moveNormal()
{
    if (time >= 0) {
        if (time > 0) {
            time--;
        } else {
            if (type == 0) {
                scrAdjust();
                explode();
            }
            ObjMgr.destroy(this);
            return;
        }
    }
    addSpeed();
    cParts* parts = getPartsPtr(0);
    if (parts) {
        PSVECAdd(&parts->ang, &rot, &parts->ang);
        parts->ang.x = LIMIT_ANGLE(parts->ang.x);
        parts->ang.y = LIMIT_ANGLE(parts->ang.y);
        parts->ang.z = LIMIT_ANGLE(parts->ang.z);
        RotMatrix(parts->local_mat, parts->ang);
        TransMatrix(parts->local_mat, parts->pos);
        ScaleMatrix(parts->local_mat, parts->sca);
    }
    matUpdate();
}

/* It sinks. */
void cSubWep::moveWater()
{
    time--;
    if (time <= 0) {
        if (est.id != EST_NONE || est.no != 1) {
            EstSet(NULL, -1, &pos, NULL, est.id, est.no, 0, 0, NULL, NULL);
            if (est.id == 0 && est.no == 0x15) {
                /* only where it is flat */
                Vec from;
                Vec to;
                Vec dir;

                from.x = pos.x;
                from.y = pos.y - 300.0f;
                from.z = pos.z;
                to.x = pos.x;
                to.y = pos.y + 300.0f;
                to.z = pos.z;
                if (!EatMgr.hitCheck(from, to, NULL, &dir, 0, 0) || dir.y > 0.9f) {
                    EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x28, 0, 0, NULL, NULL);
                }
            }
        }
        AddWaterPower(pos, 1.0f);
        waterExplode();
        ObjMgr.destroy(this);
    }
}

/* Away from a wall that is near: to is the end of the line */
#define SCR_ADJUST(dx, dz)                                     \
    to.x = from.x dx;                                          \
    to.y = from.y;                                             \
    to.z = from.z dz;                                          \
    if (EatMgr.hitCheck(from, to, &cross, &normal, 0, 0)) {    \
        dir.x = normal.x;                                      \
        dir.y = 0.0f;                                          \
        dir.z = normal.z;                                      \
        if (dir.x != 0.0f || dir.z != 0.0f) {                  \
            NORMALIZE(dir);                                    \
            PSVECScale(&dir, &dir, 400.0f);                    \
            PSVECAdd(&cross, &dir, &pos);                      \
        }                                                      \
    }

void cSubWep::scrAdjust()
{
    Vec from;
    Vec to;
    Vec cross;
    Vec dir;
    Vec normal;

    from.x = 0.0f;
    from.y = 300.0f;
    from.z = 0.0f;
    PSMTXMultVec(mat, &from, &from);
    SCR_ADJUST(+ 400.0f, )
    SCR_ADJUST(- 400.0f, )
    SCR_ADJUST(, + 400.0f)
    SCR_ADJUST(, - 400.0f)
}

/* Leaves a fire or a light that hurts. */
void cSubWep::dmgSet(u32 type)
{
    switch (type) {
    case DMG_TYPE_8:
        DmgMgr.set(DMG_TYPE_2, 2, &pos, 3000.0f, 3000.0f);
        DmgMgr.set(DMG_TYPE_8, 2, &pos, 15000.0f, 3000.0f);
        break;
    case DMG_TYPE_FIRE:
        DmgMgr.set((DMG_TYPE)type, 75, &pos, 2500.0f, 1500.0f);
        break;
    }
}

void cSubWep::addSpeed()
{
    Vec cross;
    Vec normal;
    Vec old;
    float water;

    VehicleAdjust(&pos);
    old = pos;
    speed.y -= gravity;
    PSVECAdd(&pos, &speed, &pos);
    if (type >= 3 && type <= 5) {
        u16 wep;

        switch (type) {
        default:
            wep = WEP_EGG;
            break;
        case 4:
            wep = WEP_EGG_BROWN;
            break;
        case 5:
            wep = WEP_EGG_GOLD;
            break;
        }
        if (PlWepHitCheck2(NULL, &old, &pos, wep, 1, 100.0f)) {
            flag |= 0x20;
            explode();
            ObjMgr.destroy(this);
            return;
        }
    }
    EatMgr.hitCheck(old, pos, &cross, NULL, 0, 0x4000);
    if (GetWaterHeight(pos, &water) && pos.y <= water && cross.y < water) {
        pos.y = water + 20.0f;
        AtEffInfo* info = EatMgr.getEffInfo(EAT_EFFECT_TYPE_WATER);
        est_flag = info->flag;
        switch (type) {
        case 0:
        default:
            est.id = info->grenade_file;
            est.no = info->grenade_no;
            break;
        case 1:
            est.id = info->fire_file;
            est.no = info->fire_no;
            break;
        case 2:
            est.id = info->light_file;
            est.no = info->light_no;
            break;
        case 3:
            est.id = info->light_file;
            est.no = info->light_no;
            break;
        case 4:
            est.id = info->light_file;
            est.no = info->light_no;
            break;
        case 5:
            est.id = info->light_file;
            est.no = info->light_no;
            break;
        }
        if (type >= 3) {
            if (info->splash_file != EST_NONE) {
                EstSet(NULL, -1, &pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
            } else if (info->splash_no != 1) {
                EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x3A, 0, 0, NULL, NULL);
            }
            SndCall(5, 0x24, &pos, 0, 0, NULL);
            AddWaterPower(pos, 0.5f);
            ObjMgr.destroy(this);
        } else if (type == 0) {
            if (info->splash_file != EST_NONE) {
                EstSet(NULL, -1, &pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
            } else if (info->splash_no != 1) {
                EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x3A, 0, 0, NULL, NULL);
            }
            SndCall(5, 0x24, &pos, 0, 0, NULL);
            AddWaterPower(pos, 0.5f);
            be_flag &= ~BE_TRANS;
            r_no[0] = 1;
        } else {
            time = 1;
            moveWater();
        }
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
        EatMgr.adjust(&normal, &old_pos, &pos, radius * 0.5f, 0x2001, 0x4000);
        if (normal.x == 0.0f && normal.y == 0.0f && normal.z == 0.0f) {
            return;
        }
        AtEffInfo* info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)getEffectType());
        if (info) {
            est_flag = info->flag | 0x80000000;
            switch (type) {
            case 0:
            default:
                est.id = info->grenade_file;
                est.no = info->grenade_no;
                break;
            case 1:
                est.id = info->fire_file;
                est.no = info->fire_no;
                break;
            case 2:
                est.id = info->light_file;
                est.no = info->light_no;
                break;
            }
        } else {
            est_flag = 0;
        }
        if ((est_flag & 1) && normal.y > 0.8f) {
            if (type >= 3) {
                if (info->splash_file != EST_NONE) {
                    EstSet(NULL, -1, &pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
                } else if (info->splash_no != 1) {
                    EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x3A, 0, 0, NULL, NULL);
                }
                SndCall(5, 0x24, &pos, 0, 0, NULL);
                AddWaterPower(pos, 0.5f);
                ObjMgr.destroy(this);
            } else if (type == 0) {
                if (info->splash_file != EST_NONE) {
                    EstSet(NULL, -1, &pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
                } else if (info->splash_no != 1) {
                    EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x3A, 0, 0, NULL, NULL);
                }
                SndCall(5, 0x24, &pos, 0, 0, NULL);
                be_flag &= ~BE_TRANS;
                r_no[0] = 1;
            } else {
                time = 1;
                moveWater();
            }
        } else {
            bounce(&normal);
        }
    }
}

void cSubWep::bounce(tagVec* normal)
{
    Vec reflect;
    float len;

    len = RootSumSquare3(&speed);
    C_VECReflect(&speed, normal, &reflect);
    PSVECScale(&reflect, &speed, len * 0.5f);
    if (speed.y < 50.0f && normal->y > 0.7f) {
        speed.y = 50.0f;
    }
    PSVECScale(&rot, &rot, -0.8f);
    if (normal->y > 0.7f) {
        if (ABSF(speed.y) > 10.0f) {
            if (flag & 1) {
                scrAdjust();
                explode();
                ObjMgr.destroy(this);
            } else if (floor_se < 4) {
                SndCall(5, 6, &pos, 0, 0, NULL);
                floor_se++;
            }
        }
    } else {
        if ((flag & 2) || (type == 1 && normal->y > 0.7f) || (type >= 3 && normal->y > -0.5f)) {
            flag |= 0x10;
            explode();
            ObjMgr.destroy(this);
        } else if (wall_se < 4) {
            SndCall(1, 0x21, &pos, 0, 0, NULL);
            wall_se++;
        }
    }
}

/* The kind of the ground it flies to. */
int cSubWep::getEffectType()
{
    Vec dir;
    u32 attr;

    if (speed.x == 0.0f && speed.y == 0.0f && speed.z == 0.0f) {
        dir.x = dir.y = dir.z = 0.0f;
    } else {
        PSVECNormalize(&speed, &dir);
    }
    PSVECScale(&dir, &dir, 3000.0f);
    PSVECAdd(&dir, &pos, &dir);
    attr = EatMgr.hitCheck2(pos, dir, NULL, NULL, 0, 0);
    return (attr & 0x1000000) ? EatGetEffectType(attr) : 0;
}

cSubWep::cSubWep()
{
    atari_info.off();
    light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 4);
    gravity = 20.0f;
    radius = 50.0f;
    time = 10;
    field_0x494 = 3;
    floor_se = 0;
    wall_se = 0;
    flag = 0;
    rot.x = fRand0_1() * (PI / 16.0f) + PI / 32.0f;
    rot.y = 0.0f;
    rot.z = fRand0_1() * (PI / 32.0f) + PI / 32.0f;
    if (Rnd() & 1) {
        rot.x = -rot.x;
    }
    if (Rnd() & 1) {
        rot.z = -rot.z;
    }
}

/* pitch: how high the player aims, -1 to 1 */
int cSubWep::init(tagVec* dir, float pitch)
{
    Vec cross;
    Vec normal;
    u32 model;
    u32 tpl;
    cParts* from;
    cParts* to;

    switch (type) {
    case 0:
    default:
        model = WepCommonData(106);
        tpl = WepCommonData(107);
        break;
    case 1:
        model = WepCommonData(106);
        tpl = WepCommonData(109);
        break;
    case 2:
        model = WepCommonData(106);
        tpl = WepCommonData(111);
        break;
    case 3:
        model = WepCommonData(125);
        tpl = WepCommonData(126);
        break;
    case 4:
        model = WepCommonData(125);
        tpl = WepCommonData(127);
        break;
    case 5:
        model = WepCommonData(125);
        tpl = WepCommonData(128);
        break;
    }
    if (!modelInit(model, tpl)) {
        ObjMgr.destroy(this);
        return 0;
    }
    if (type >= 3 && type <= 5) {
        sca.x = 0.5f;
        sca.y = 0.5f;
        sca.z = 0.5f;
    }
    from = pPL->getPartsPtr(0);
    to = pPL->getPartsPtr(10);
    if (EatMgr.hitCheck(from->world, to->world, &cross, &normal, 0, 0) & 0x1000000) {
        PSVECScale(&normal, &normal, 500.0f);
        PSVECAdd(&cross, &normal, &cross);
    }
    setPos(cross);
    ang = *dir;
    SubWep_SpeedSet(&speed, pitch);
    switch (type) {
    case 0:
        time = 45;
        break;
    case 1:
        time = 300;
        break;
    case 2:
        time = 300;
        break;
    case 3:
        time = 300;
        break;
    case 4:
        time = 300;
        break;
    case 5:
        time = 300;
        break;
    }
    return 1;
}

static Vec SubWep_low_ang = { -0.261799388f, 0.0f, 0.0f };

/* How the player throws: as he looks, and with his own movement. */
static void SubWep_SpeedSet(Vec* speed, float pitch)
{
    static const Vec grenade_speed = { 0.0f, 30.000002f, 283.5f };
    static const Vec egg_speed = { 0.0f, 5.0f, 500.0f };
    Vec v;
    Vec ang;
    Vec d;

    switch (pG->wep_no) {
    default:
        v = grenade_speed;
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        v = egg_speed;
        break;
    }
    if (pitch > 0.1f) {
        PSVECScale(&v, &v, pitch + 1.0f);
    } else if (pitch < -0.2f) {
        PSVECScale(&v, &v, pitch * 0.4f + 1.0f);
    } else {
        RotVector(&v, &SubWep_low_ang, &v);
    }
    v.x = fRand1_1() * 15.0f;
    ang.y = ang.z = 0.0f;
    ang.x = pitch * (-PI / 4.0f);
    RotVector(&v, &ang, &v);
    PSMTXMultVecSR(pPL->mat, &v, speed);
    cParts* parts = pPL->getPartsPtr(0);
    PSVECSubtract(&parts->world, &parts->older_world, &d);
    PSVECAdd(speed, &d, speed);
}

void cSubWep::beginEvent(u32)
{
    ObjMgr.destroy(this);
}

cObjGrenade::cObjGrenade()
{
}

void cObjGrenade::explode()
{
    float water;

    if (GetWaterHeight(pos, &water) && pos.y <= water) {
        EspSetWaterBomb(pos);
        AddWaterPower(pos, 1.0f);
        SndCall(1, 0x17, &pos, 0, 0, NULL);
    } else {
        u8 id;
        u8 no;

        if (est.id == EST_NONE && est.no == 1) {
            return;
        }
        if ((est_flag & 0x80000000) && est.id != EST_NONE) {
            id = est.id;
            no = est.no;
        } else {
            Vec from;
            Vec to;
            Vec normal;

            from.x = pos.x;
            from.y = pos.y + 1000.0f;
            from.z = pos.z;
            to.x = pos.x;
            to.y = pos.y - 3000.0f;
            to.z = pos.z;
            u32 attr = EatMgr.hitCheck(from, to, NULL, &normal, 0, 0);
            if (normal.y > 0.9f && !(attr & 0x40)) {
                EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x1A, 0, 0, NULL, NULL);
            }
            id = EST_COMMON;
            no = 0xD;
        }
        EstSet(NULL, -1, &pos, NULL, id, no, 0, 0, NULL, NULL);
        SndCall(1, 0x14, &pos, 0, 0, NULL);
    }
    STA_ON(STATUS_FLAG_08);
    PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 0, 6000.0f);
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = pos;
    pG->sound_kind = 1;
}

void cObjGrenade::waterExplode()
{
    STA_ON(STATUS_FLAG_08);
    PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 0, 6000.0f);
    SndCall(1, 0x17, &pos, 0, 0, NULL);
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = pos;
    pG->sound_kind = 1;
}

cObjGreFire::cObjGreFire()
{
    flag |= 1;
}

void cObjGreFire::explode()
{
    float water;

    if (GetWaterHeight(pos, &water) && pos.y <= water) {
        EspSetWaterBomb(pos);
        AddWaterPower(pos, 1.0f);
        SndCall(1, 0x17, &pos, 0, 0, NULL);
    } else {
        u8 id;
        u8 no;

        if (est.id == EST_NONE && est.no == 1) {
            return;
        }
        if ((est_flag & 0x80000000) && est.id != EST_NONE) {
            id = est.id;
            no = est.no;
        } else {
            Vec from;
            Vec to;
            Vec normal;

            from.x = pos.x;
            from.y = pos.y + 1000.0f;
            from.z = pos.z;
            to.x = pos.x;
            to.y = pos.y - 3000.0f;
            to.z = pos.z;
            u32 attr = EatMgr.hitCheck(from, to, NULL, &normal, 0, 0);
            if (normal.y > 0.9f && !(attr & 0x40)) {
                if (pos.y - SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0) < 200.0f) {
                    EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x26, 0, 0, NULL, NULL);
                }
            }
            id = EST_COMMON;
            no = 0xB;
        }
        EstSet(NULL, -1, &pos, NULL, id, no, 0, 0, NULL, NULL);
        SndCall(1, 0x22, &pos, 0, 0, NULL);
        dmgSet(DMG_TYPE_FIRE);
    }
    STA_ON(STATUS_FLAG_08);
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = pos;
    pG->sound_kind = 1;
}

void cObjGreFire::waterExplode()
{
    SndCall(1, 0x23, &pos, 0, 0, NULL);
}

cObjGreLight::cObjGreLight()
{
    flag |= 1;
}

void cObjGreLight::explode()
{
    float water;

    if (GetWaterHeight(pos, &water) && pos.y <= water) {
        EspSetWaterBomb(pos);
        AddWaterPower(pos, 1.0f);
        SndCall(1, 0x17, &pos, 0, 0, NULL);
    } else {
        u8 id;
        u8 no;

        if (est.id == EST_NONE && est.no == 1) {
            return;
        }
        if ((est_flag & 0x80000000) && est.id != EST_NONE) {
            id = est.id;
            no = est.no;
        } else {
            EstSet(NULL, -1, NULL, NULL, EST_COMMON, 0x3F, 0, 0, NULL, NULL);
            id = EST_COMMON;
            no = 0xC;
        }
        EstSet(NULL, -1, &pos, NULL, id, no, 0, 0, NULL, NULL);
        SndCall(1, 0x13, &pos, 0, 0, NULL);
    }
    STA_ON(STATUS_FLAG_08);
    Vec center = pos;
    center.y += 500.0f;
    PlWepHitCheck2(NULL, &center, &center, WEP_GRE_LIGHT, 0, 15000.0f);
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = pos;
    pG->sound_kind = 1;
}

void cObjGreLight::waterExplode()
{
    SndCall(1, 0x24, &pos, 0, 0, NULL);
}

cObjEgg::cObjEgg()
{
    flag |= 1;
}

void cObjEgg::explode()
{
    float water;

    if (GetWaterHeight(pos, &water) && pos.y <= water) {
        AddWaterPower(pos, 1.0f);
    } else {
        if (!(flag & 0x20)) {
            if (flag & 0x10) {
                Vec to;
                Vec cross;
                Vec normal;

                to.x = 0.0f;
                to.y = 0.0f;
                to.z = 1000.0f;
                RotVector(&to, &ang, &to);
                PSVECAdd(&to, &pos, &to);
                if (EatMgr.hitCheck(pos, to, &cross, &normal, 0, 0) & 0x1000000) {
                    ang.y = Vu0Atan2f(normal.x, normal.z);
                }
                EstSet(NULL, -1, &pos, &ang, EST_COMMON, 0x43, 0, 0, NULL, NULL);
            } else {
                EstSet(NULL, -1, &pos, NULL, EST_COMMON, 0x42, 0, 0, NULL, NULL);
            }
        }
        SndCall(1, 6, &pos, 0, 0, NULL);
    }
    STA_ON(STATUS_FLAG_08);
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = pos;
    pG->sound_kind = 1;
}

void cObjEgg::waterExplode()
{
}
