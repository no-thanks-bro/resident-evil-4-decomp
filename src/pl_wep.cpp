#include "pl_wep.h"
#include "angle.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_atck.h"
#include "espgen42.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "math.h"
#include "new.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

void (*WeaponInitFunc)(cPlayer*) = NULL;

cPlWep::cPlWep()
{
    obj = NULL;
    obj2 = NULL;
    field_0x20 = 0;
}

/* Puts the weapon away: its objects, its effects and what it has switched on. */
void cPlayer::weaponRelease()
{
    cObj* obj = ObjMgr.getActiveWork();

    while (obj) {
        cObj* now = obj;
        obj = ObjMgr.getNext(obj);
        if (now->id == cObjMgr::ID_WEP_ITEM) {
            ObjMgr.destroy(now);
        }
    }
    if (wep->obj) {
        ObjMgr.destroyNow(wep->obj);
        wep->obj = NULL;
    }
    if (wep->obj2) {
        ObjMgr.destroyNow(wep->obj2);
        wep->obj2 = NULL;
    }
    if (STA_CK(STATUS_FLAG_06)) {
        endCamera();
    }
    Flg_off(&pl_flag, 27);
    if ((u32)body->knife >= 0x100000 && (u32)body->knife <= 0x7FFFFFF) {
        body->knife->be_flag &= ~INFO_BE_TRANS;
    }
    if ((pl_flag & 1) == 0) {
        switch (pG->loaded_wep_no) {
        case WEP_NONE:
            break;
        case WEP_FN57:
            EspDataRelease(0x38, 1, 1);
            break;
        case WEP_RUGER:
        case WEP_MAUSER:
        case 18:
            EspDataRelease(0x39, 1, 1);
            break;
        case WEP_XD9:
            EspDataRelease(0x3B, 1, 1);
            break;
        case WEP_CIVILIAN:
            EspDataRelease(0x3C, 1, 1);
            break;
        case WEP_GOVERNMENT:
            EspDataRelease(0x3D, 1, 1);
            break;
        case WEP_SHOTGUN:
        case WEP_RIOT_GUN:
            EspDataRelease(0x3E, 1, 1);
            break;
        case WEP_STRIKER:
            EspDataRelease(0x3F, 1, 1);
            break;
        case WEP_SNIPER:
            EspDataRelease(0x40, 1, 1);
            break;
        case WEP_HK_SNIPER:
            EspDataRelease(0x47, 1, 1);
            break;
        case WEP_MACHINEGUN:
        case 20:
            EspDataRelease(0x48, 1, 1);
            break;
        case WEP_TOMPSON:
            EspDataRelease(0x49, 1, 1);
            break;
        case WEP_LAUNCHER:
            EspDataRelease(0x4A, 1, 1);
            break;
        case WEP_MINE:
            EspDataRelease(0x4B, 1, 1);
            break;
        case WEP_MAGNUM:
            EspDataRelease(0x4C, 1, 1);
            break;
        case WEP_KNIFE:
            EspDataRelease(0x4D, 1, 1);
            break;
        case WEP_VP70:
            EspDataRelease(0x4E, 1, 1);
            break;
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            EspDataRelease(0x50, 1, 1);
            break;
        case WEP_KLAUSER_BOW:
        case WEP_ADA_BOW:
            EspDataRelease(0x53, 1, 1);
            break;
        case WEP_LASER:
            EspDataRelease(0x57, 1, 1);
            break;
        }
    }
    Flg_off(&pl_flag, 31);
    EffectEspDelete(0, 10, this, NULL);
    EffectEspgenDelete(0, 10, this);
    EffectEfmDelete(0, 10, this);
}

void cPlayer::weaponLoad(u32 no, u32 level)
{
    pG->wep_no = no;
    pG->wep_type = level;
    ReadWepData(no, level);
}

void cPlayer::weaponInit()
{
    for (u32 i = 0; i < 95; i++) {
        mot_tbl[i] = 0;
    }
    if (WeaponInitFunc) {
        WeaponInitFunc(this);
    }
    if (!STA_CK(STATUS_FLAG_2A)) {
        if (r_no[0] != PL_R0_MOVE || r_no[1] != PL_R1_SQUAT) {
            setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
            mot_hokan = 0;
            mot_frame = 0;
            Flg_off(&pl_flag, 25);
        } else if (r_no[2] == 20) {
            setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
            mot_hokan = 0;
            mot_frame = 0;
            Flg_off(&pl_flag, 25);
        }
    }
}

/* Hits what stands in the box of eight points; returns how many. */
int PlWepHitCheck(cPlayer* pl, Vec* box, u16 no, u32 kind)
{
    tagTARGET_WK list[20];
    Vec pos;
    u32 max;
    u32 num;
    u32 i;

    PSVECAdd(&box[0], &box[1], &pos);
    PSVECAdd(&box[4], &pos, &pos);
    PSVECAdd(&box[5], &pos, &pos);
    PSVECScale(&pos, &pos, 0.25f);
    switch (no) {
    case WEP_FN57:
        max = 2;
        if (pG->power_level >= 6) {
            max = 5;
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
        max = 3;
        break;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MAGNUM:
        max = 5;
        break;
    case WEP_LAUNCHER:
    case WEP_KNIFE:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_KICK:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_KLAUSER_BLADE:
        max = 20;
        break;
    default:
        max = 1;
        break;
    }
    if (kind) {
        max *= 3;
    }
    if (max > 20) {
        max = 20;
    }
    num = GetWepTargetList(box, &pos, list, max, no);
    for (i = 0; i < num; i++) {
        YARARE_INFO* yarare = list[i].yarare;
        cDmgInfo* dmg = &list[i].em->dmg_info;

        switch (no) {
        case WEP_KICK:
        case WEP_GRE_LIGHT:
            if (list[i].em->id == 3) {
                continue;
            }
            break;
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
            if ((list[i].em->id == 3 || list[i].em->id == 4) && i != 0) {
                continue;
            }
            break;
        }
        if (!(dmg->flag & 1)) {
            dmg->set(0, 10, no, pos, yarare->dist2, yarare);
            if (kind == 1 || kind == 2) {
                dmg->flag |= 2;
            }
            if (kind == 3) {
                dmg->flag |= 0x10;
            }
        }
        if (no == WEP_FN57 && list[i].em->id == 3 && pG->sub_costume == 2) {
            break;
        }
    }
    return num;
}

static void checkWaterHit(Vec* start, Vec* end, u8 no);

/* Hits what is on the line of a shot, or near the start with the weapons that explode; returns how many.
   kind: bit 0 = no effect at the wall, bit 1 = does not count as a shot, bit 2 = not all enemies */
int PlWepHitCheck2(cPlayer* pl, Vec* start, Vec* end, u16 no, u32 kind, float range)
{
    tagTARGET_WK list[20];
    Vec hit;
    Vec norm;
    u32 type;
    u32 max;
    u32 num;
    u32 i;
    u32 part;

    switch (no) {
    case WEP_FN57:
        max = 2;
        if (pG->power_level >= 6) {
            max = 5;
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
        max = 3;
        break;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MAGNUM:
        max = 5;
        break;
    case WEP_KNIFE:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_KICK:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_KLAUSER_BLADE:
    case WEP_LASER:
        max = 20;
        break;
    case WEP_ADA_BOW:
    default:
        max = 1;
        break;
    }
    if (max > 20) {
        max = 20;
    }
    part = 0;
    if (kind & 4) {
        part = 1;
    }
    norm.x = 0.0f;
    norm.y = 0.0f;
    norm.z = 0.0f;
    switch (no) {
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_KICK:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_BLADE:
        num = GetWepTargetListBomb(start, range, list, max, no, part);
        break;
    case WEP_LASER:
        if (pPL->laser_full != 1) {
            num = GetWepTargetListBomb(start, range, list, max, no, part);
            break;
        }
    default:
        num = GetWepTargetList2(start, end, list, max, &hit, &norm, type, no, part);
        break;
    }
    for (i = 0; i < num; i++) {
        YARARE_INFO* yarare = list[i].yarare;
        cDmgInfo* dmg = &list[i].em->dmg_info;

        switch (no) {
        case WEP_KICK:
            if (list[i].em->id == 3) {
                continue;
            }
            break;
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
            if ((list[i].em->id == 3 || list[i].em->id == 4) && i != 0) {
                continue;
            }
            break;
        }
        if (!(dmg->flag & 1)) {
            dmg->set(0, 10, no, *start, yarare->dist2, yarare);
            if (yarare->flag & 0x20) {
                /* FAKE: the code shows that two branches did the same here, not what they asked for */
                if (i == 0) {
                    dmg->flag |= 0x20;
                } else {
                    dmg->flag |= 0x20;
                }
            }
        }
        switch (no) {
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            EmDmBloodSet2(list[i].em, 0, 0x44, 0, 0, 0);
            break;
        }
        if (list[i].em->id == 0x38) {
            break;
        }
        if (no == WEP_FN57 && list[i].em->id == 3 && pG->sub_costume == 2) {
            break;
        }
    }
    if (!(kind & 1) && (norm.x != 0.0f || norm.y != 0.0f || norm.z != 0.0f)) {
        float height;

        if (!GetWaterHeight(hit, &height) || hit.y > height) {
            EspSetEatEffect(hit, norm, (EAT_EFFECT_TYPE)EatGetEffectType(type), no);
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = hit;
            pG->sound_kind = 0;
        }
    }
    if (pl && !(kind & 1) && pl->wep->obj) {
        checkWaterHit(start, end, no);
        pG->sound_pos = pl->wep->obj->aim_pos;
        switch (no) {
        case WEP_LAUNCHER:
        case WEP_BLAST:
        case WEP_HAND_GRE:
            pG->sound_kind = 1;
            break;
        default:
            pG->sound_kind = 0;
            break;
        }
    }
    if (!(kind & 2) && num == 0) {
        STA_ON(STATUS_FLAG_47);
        switch (no) {
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_VP70:
            GameAddPoint(LVADD_4);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            GameAddPoint(LVADD_5);
            break;
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
            GameAddPoint(LVADD_7);
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
            if (ItemMgr.bulletNumCurrent() % 5 == 0) {
                GameAddPoint(LVADD_8);
            }
            break;
        case WEP_MAGNUM:
        case WEP_HAND_GRE:
            GameAddPoint(LVADD_6);
            break;
        }
    }
    if (pl && pl->id == 0 && !STA_CK(STATUS_FLAG_0E)) {
        switch (PlGetWeaponNo()) {
        case WEP_NONE:
        case WEP_LAUNCHER:
        case WEP_MINE:
        case WEP_KNIFE:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_KICK:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_KNIFE_26:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_LASER:
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (kind & 4) {
                break;
            }
        default:
            if (!(kind & 2)) {
                if (num) {
                    pG->hit_cnt++;
                    pG->hit_cnt_all++;
                }
                pG->shot_cnt++;
                pG->shot_cnt_all++;
            }
            break;
        }
    }
    return num;
}

/* Hits what stands near a point. */
int PlWepHitCheck3(Vec* pos, u16 no, float range, u32 max)
{
    tagTARGET_WK list[20];
    u32 num;
    u32 i;

    if (max > 20) {
        max = 20;
    }
    num = GetWepTargetListBomb(pos, range, list, max, no, 0);
    for (i = 0; i < num; i++) {
        cDmgInfo* dmg = &list[i].em->dmg_info;

        switch (no) {
        case WEP_KICK:
            if (list[i].em->id == 3) {
                continue;
            }
            break;
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
            if ((list[i].em->id == 3 || list[i].em->id == 4) && i != 0) {
                continue;
            }
            break;
        }
        YARARE_INFO* yarare = list[i].yarare;
        if (!(dmg->flag & 1)) {
            dmg->set(0, 10, no, *pos, yarare->dist2, yarare);
        }
    }
    return num;
}

float cPlWep::getAngle()
{
    if (pPL->r_no[0] != PL_R0_MOVE) {
        return 0.0f;
    }
    if (pPL->r_no[1] != PL_R1_WEAPON && pPL->r_no[1] != PL_R1_KNIFE) {
        return 0.0f;
    }
    if (pPL->r_no[2] == 3) {
        return 0.0f;
    }
    return aim_x;
}

float cPlWep::getPitch()
{
    if (pPL->r_no[0] != PL_R0_MOVE) {
        return 0.0f;
    }
    if (pPL->r_no[1] != PL_R1_WEAPON && pPL->r_no[1] != PL_R1_KNIFE) {
        return 0.0f;
    }
    if (pPL->r_no[2] == 3) {
        return 0.0f;
    }
    return m3r.now;
}

void cPlWep::move()
{
    if (obj) {
        obj->matUpdate();
    }
}

/* Shows or hides the weapon; no: bit 0 = the first of two, too */
void cPlWep::setTrans(bool on, u32 no)
{
    if (obj) {
        switch (pG->wep_no) {
        default:
            obj->setDisp(2, on);
            break;
        case WEP_LAUNCHER:
            no = 1;
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            if (no & 1) {
                obj->setDisp(2, on);
            }
            break;
        }
        if (obj2) {
            obj2->setDisp(2, on);
        }
    }
}

/* Looks for an enemy to aim at. */
int cPlWep::lockInit()
{
    cPlayer* pl = pPL;
    Vec pos;

    pl->lock_em = SearchLockEm(&pl->getPartsPtr(3)->world, NULL);
    if (pl->lock_em) {
        PSMTXMultVec(pl->lock_em->getPartsPtr(pl->lock_em->target_kind)->mat, &pl->lock_em->target, &pos);
        float ang = GetXZAngleLocal(&pl->pos, &pos, pl->ang.y);
        if (ang <= PI && ang >= -PI) {
            lock_time = 10;
        } else {
            lock_time = 0;
        }
    } else {
        lock_time = 0;
    }
    return (int)pl->lock_em;
}

/* The square of the distance to an enemy, with more added the less he is a target. */
float rangeDist(const Vec* pos, const cEm* em, float range)
{
    Vec target;
    float dist;

    PSMTXMultVec(em->getPartsPtr(em->target_kind)->mat, &em->target, &target);
    dist = GetDistance(pos, &target);
    if (range == 0.0f) {
        range = 100000000.0f;
    }
    if (dist > range) {
        return 1e12f;
    }
    if (dist > 225000000.0f) {
        dist += 160000000000.0f;
    } else if (ABSF(GetXZAngleLocal(pos, &target, pPL->ang.y)) < 50.0f * DEG_TO_RAD) {
        if (dist > 16000000.0f) {
            dist += 40000000000.0f;
        }
    } else {
        if (dist > 16000000.0f) {
            dist += 90000000000.0f;
        } else {
            dist += 10000000000.0f;
        }
    }
    return dist;
}

void cPlWep::lockMove()
{
    cPlayer* pl = pPL;

    if (Joy[0].on & 0xF0000) {
        lock_time = 0;
    }
    if (pl->lock_em && lock_time && pSys->option_flag & 0x20000000) {
        PlWepAutoTrack(pl, 1.0f, 0);
    }
}

/* Can the player see the enemy from this place, and is it one to aim at? */
static bool isLockTarget(cEm* em, Vec* pos)
{
    Vec target;

    if (!em->isAlive()) {
        return false;
    }
    if (!em->isMove()) {
        return false;
    }
    if (em->id < 0x10) {
        return false;
    }
    if (em->hp <= 0) {
        return false;
    }
    if (em->checkStatus(EM_STATUS_1)) {
        return false;
    }
    if (!em->checkStatus(EM_STATUS_5)) {
        return false;
    }
    if (!em->parts) {
        return false;
    }
    if (em->id == 0x53 || em->id == 0x51) {
        if (!Front_check(pPL, em, 60.0f * DEG_TO_RAD)) {
            return false;
        }
    }
    PSMTXMultVec(em->getPartsPtr(em->target_kind)->mat, &em->target, &target);
    return EatMgr.hitCheck(*pos, target, NULL, NULL, 0x800, 0) == 0;
}

int cPlWep::lockNext()
{
    cPlayer* pl = pPL;

    pl->lock_em = SearchLockEm(&pl->getPartsPtr(3)->world, pl->lock_em);
    if (pl->lock_em) {
        lock_time = 10;
    }
    return (int)pl->lock_em;
}

static cEm* searchEm(Vec* pos, float range, cEm* old);

cEm* SearchLockEm(Vec* pos, cEm* old)
{
    if (!(pSys->option_flag & 0x20000000)) {
        return NULL;
    }
    return searchEm(pos, 0.0f, old);
}

cEm* SearchTargetEm(Vec* pos, cEm* old, float range)
{
    return searchEm(pos, range, old);
}

/* The best target but for the old one, which is taken when there is no other. */
static cEm* searchEm(Vec* pos, float range, cEm* old)
{
    cEm* found = NULL;
    float min = 1e12f;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em != old && isLockTarget(em, pos)) {
            float dist = rangeDist(pos, em, range);
            if (dist < min) {
                found = em;
                min = dist;
            }
        }
    }
    /* FAKE: a loop that never goes round, for the registers */
    do {
        if (!found && old && isLockTarget(old, pos)) {
            found = old;
        }
    } while (0);
    return found;
}

static int checkCorner(Vec* pos, Vec* norm, float width, Vec* side, Vec* front);

static Vec corner_front = { 0.0f, 0.0f, 500.0f };
static Vec corner_side_ang = { 0.0f, PI_1_2, 0.0f };
static Vec corner_front_ang = { 0.0f, PI, 0.0f };

/* Stands the player at a wall with a way around it? 1 = on one side, 2 = on the other */
int PlCornerCheck()
{
    cParts* parts = pPL->getPartsPtr(3);
    Vec* pos = &parts->world;
    Vec ang = { 0.0f, pPL->ang.y, 0.0f };
    Vec front;
    Vec hit;
    Vec norm;
    Vec side_pos;
    Vec front_pos;

    if (pPL->r_no[0] == PL_R0_MOVE && pPL->r_no[1] == 0xD) {
        ang.y += PI;
        ang.y = LIMIT_ANGLE(ang.y);
    }
    RotVector(&corner_front, &ang, &front);
    PSVECAdd(&front, &parts->world, &front);
    if (SatMgr.hitCheck(*pos, front, &hit, &norm, 0, 0)) {
        if (checkCorner(pos, &norm, 500.0f, &side_pos, &front_pos)) {
            return 1;
        }
        if (checkCorner(pos, &norm, -500.0f, &side_pos, &front_pos)) {
            return 2;
        }
        if (checkCorner(pos, &norm, 1000.0f, &side_pos, &front_pos)) {
            return 1;
        }
        if (checkCorner(pos, &norm, -1000.0f, &side_pos, &front_pos)) {
            return 2;
        }
    }
    return 0;
}

/* Is the way free to the side along the wall, and from there past it? */
static int checkCorner(Vec* pos, Vec* norm, float width, Vec* side, Vec* front)
{
    Vec side_pos;
    Vec front_pos;

    RotVector(norm, &corner_side_ang, &side_pos);
    PSVECScale(&side_pos, &side_pos, width);
    PSVECAdd(&side_pos, pos, &side_pos);
    if (SatMgr.hitCheck(*pos, side_pos, NULL, NULL, 0, 0)) {
        return 0;
    }
    RotVector(norm, &corner_front_ang, &front_pos);
    PSVECScale(&front_pos, &front_pos, 1000.0f);
    PSVECAdd(&front_pos, &side_pos, &front_pos);
    if (SatMgr.hitCheck(side_pos, front_pos, NULL, NULL, 0, 0)) {
        return 0;
    }
    *side = side_pos;
    *front = front_pos;
    return 1;
}

static float stick_time = 0.0f;

static float shake_x;
static float shake_y;
static float speed_x;
static float speed_y;
static float rand_x;
static float rand_y;
u8 lockCtr;
static float shake_rate;

/* Aims with the stick and the buttons. */
void PlWepLockCtrl(cPlayer* pl, u8)
{
    float turn;
    float limit;
    float pitch;
    float ratio;
    float add;
    u32 mode;

    switch (PlGetWeaponNo()) {
    default:
        turn = 1.0f;
        limit = 12.0f * DEG_TO_RAD;
        pitch = turn;
        break;
    case WEP_XD9:
        limit = PI * 0.02f;
        turn = 1.5f;
        pitch = 1.2f;
        break;
    case WEP_SHOTGUN:
        turn = 0.8f;
        limit = 6.0f * DEG_TO_RAD;
        pitch = turn;
        break;
    case WEP_STRIKER:
        turn = 0.9f;
        limit = 3.0f * DEG_TO_RAD;
        pitch = turn;
        break;
    case WEP_RIOT_GUN:
        turn = 1.04f;
        limit = 6.0f * DEG_TO_RAD;
        pitch = turn;
        break;
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        turn = 1.15f;
        limit = 0.375f * DEG_TO_RAD;
        pitch = turn;
        break;
    case WEP_MINE:
    case WEP_HAND_GRE:
        if (pG->wep_type == 0) {
            turn = 1.0f;
            limit = 12.0f * DEG_TO_RAD;
            pitch = turn;
        } else {
            limit = 0.375f * DEG_TO_RAD;
            turn = 1.2f;
            pitch = 1.5f;
        }
        break;
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_HUNK_HAND_GRE:
        limit = 0.375f * DEG_TO_RAD;
        turn = 1.2f;
        pitch = 1.5f;
        break;
    case WEP_KNIFE:
        limit = 6.0f * DEG_TO_RAD;
        turn = 1.2f;
        pitch = 1.5f;
        break;
    case WEP_LAUNCHER:
        turn = 1.0f;
        limit = 0.375f * DEG_TO_RAD;
        pitch = turn;
        break;
    }
    if (Joy[0].stick_x != 0 || Joy[0].stick_y != 0 || Joy[0].on & 0xF) {
        if (stick_time < 7.0f) {
            stick_time += 1.0f;
        }
    } else {
        stick_time = 0.0f;
    }
    mode = 0;
    if ((joyKamae() || joyLKamae()) && (pl->lock_em == NULL || lockCtr == 0)) {
        add = 0.0f;
        if (pSys->option_flag & 0x80000000) {
            if (Joy[0].on & 8) {
                add -= stick_time * 0.035f / 7.0f;
            }
            if (Joy[0].on & 4) {
                add += stick_time * 0.035f / 7.0f;
            }
            add -= pitch * Joy[0].stick_y * stick_time * 0.15f / 200.0f / 10.0f;
        } else {
            if (Joy[0].on & 8) {
                add += stick_time * 0.035f / 7.0f;
            }
            if (Joy[0].on & 4) {
                add -= stick_time * 0.035f / 7.0f;
            }
            add += pitch * Joy[0].stick_y * stick_time * 0.15f / 200.0f / 10.0f;
        }
        if (m3r.now > 0.0f) {
            add *= 0.8f;
        }
        if (add != 0.0f) {
            mode = 1;
        }
        m3r.set(m3r.target + add);
        m3r.limit(-1.0f, 1.0f);
        add = 0.0f;
        if (Joy[0].on & 2) {
            add -= 0.03f;
        }
        if (Joy[0].on & 1) {
            add += 0.03f;
        }
        add -= Joy[0].stick_x * stick_time * PI / 10.0f / 200.0f / 20.0f;
        if (add != 0.0f) {
            mode = 1;
        }
        pl->work_f += add;
        if (pl->work_f > limit) {
            pl->work_f = limit;
            if (Joy[0].on & 1) {
                pl->ang.y += turn * PI * stick_time / 80.0f / 7.0f;
            } else {
                pl->ang.y -= turn * Joy[0].stick_x * stick_time * PI / 10.0f / 200.0f / 20.0f;
            }
        }
        if (pl->work_f < -limit * 0.8f) {
            pl->work_f = -limit * 0.8f;
            if (Joy[0].on & 2) {
                pl->ang.y -= turn * PI * stick_time / 80.0f / 7.0f;
            } else {
                pl->ang.y -= turn * Joy[0].stick_x * stick_time * PI / 10.0f / 200.0f / 20.0f;
            }
        }
    }
    ratio = m3r.now;
    PlWepLockRand(pl, mode, ratio, pl->work_f);
    m3r.set(ratio);
    if (DBG_CK(DEBUG_FLAG_4D) && lockCtr) {
        PlWepAutoTrack(pl, 0.03f, 1);
    }
    mot3.move(m3r.move());
    pl->waist->set(pl->work_f, 0.4f);
}

void PlWepLockRandInit()
{
    shake_rate = 0.2f;
}

/* The hand that aims is not still. mode: bit 0 = the player has moved it, bit 1 = around the place where it was */
void PlWepLockRand(cPlayer* pl, u8 mode, float& x, float& y)
{
    cPlWep* wep = pl->wep;

    x *= PI_1_2;
    wep->obj->getAbility(shake_x, shake_y, speed_x, speed_y);
    if (mode & 1) {
        wep->aim_x = x;
        wep->aim_y = y;
    } else if (mode & 2) {
        x = wep->aim_x + fRand1_1() * shake_x * shake_rate;
        y = wep->aim_y + fRand1_1() * shake_y * shake_rate;
    } else {
        rand_x = fRand1_1();
        rand_y = fRand1_1();
        x += speed_x * rand_x;
        y += speed_y * rand_y;
        if (x > wep->aim_x + shake_x) {
            x = wep->aim_x + shake_x;
        } else if (x < wep->aim_x - shake_x) {
            x = wep->aim_x - shake_x;
        }
        if (y > wep->aim_y + shake_x) {
            y = wep->aim_y + shake_x;
        } else if (y < wep->aim_y - shake_x) {
            y = wep->aim_y - shake_x;
        }
    }
    x *= 2.0f / PI;
}

/* Turns the player to the enemy he aims at. */
void PlWepAutoTrack(cPlayer* pl, float rate, u32 waist)
{
    Vec target;

    if (pl->lock_em) {
        Vec* pos = &pl->getPartsPtr(10)->world;
        PSMTXMultVec(pl->lock_em->getPartsPtr(pl->lock_em->target_kind & 7)->mat, &pl->lock_em->target,
                     &target);
        float dist = GetDistance3(pos, &target);
        if (dist > 400.0f) {
            float ang = Muku(pos, &target, pl->ang.y + pl->work_f, rate * PI);
            if (ang > 30.0f * DEG_TO_RAD) {
                ang = 30.0f * DEG_TO_RAD;
            }
            if (ang < -30.0f * DEG_TO_RAD) {
                ang = -30.0f * DEG_TO_RAD;
            }
            if (waist) {
                if (pl->work_f + ang <= 12.0f * DEG_TO_RAD && pl->work_f + ang >= -12.0f * DEG_TO_RAD) {
                    pl->work_f += ang;
                } else if (pl->work_f + ang > 12.0f * DEG_TO_RAD) {
                    pl->ang.y += 3.0f * DEG_TO_RAD;
                } else {
                    pl->ang.y -= 3.0f * DEG_TO_RAD;
                }
            } else {
                pl->ang.y += ang;
                pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            }
        }
        float pitch = Vu0Atan2f(target.y - pos->y, dist);
        pitch = pitch / ANGLE_45 - m3r.get();
        if (pitch > 0.05f) {
            pitch = 0.05f;
        }
        if (pitch < -0.05f) {
            pitch = -0.05f;
        }
        m3r.set(m3r.target + pitch);
        m3r.limit(-1.0f, 1.0f);
    }
}

static void setWaterHit(Vec* pos);

/* The splash where a shot goes into the water; those of the shotguns are more than one. */
static void checkWaterHit(Vec* start, Vec* end, u8 no)
{
    Vec dir;
    Vec cross;

    PSVECSubtract(end, start, &dir);
    if (GetWaterCrossPos(*start, dir, cross) && !EatMgr.hitCheck(*start, cross, NULL, NULL, 0x800, 0)) {
        setWaterHit(&cross);
    }
    switch (no) {
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_MAGNUM:
    case WEP_WESKER_GOVERNMENT:
        for (int i = 0; i < 3; i++) {
            Vec pos;

            pos.x = end->x + fRand1_1() * 2000.0f;
            pos.y = end->y + fRand1_1() * 2000.0f;
            pos.z = end->z + fRand1_1() * 2000.0f;
            checkWaterHit(start, &pos, WEP_RUGER);
        }
        break;
    }
}

static void setWaterHit(Vec* pos)
{
    EspSetWaterHitmark(*pos);
    AddWaterPower(*pos, 0.6f);
    SndCall(2, 0xB, pos, 0, 0, NULL);
}

/* Lets the weapon point to where the player looks. */
void PlSetLockPitch(cPlayer* pl)
{
    float pitch;

    if (pSys->option_flag & 0x20000000) {
        if (pl->lock_em) {
            Vec dir;

            PSVECSubtract(&pl->lock_em->getPartsPtr(pl->lock_em->target_kind)->world, &pl->parts->world, &dir);
            pitch = VecElevation(dir);
        } else {
            pitch = 0.0f;
        }
        pl->wep->aim_x = pitch;
        pitch *= 2.0f / PI;
    } else {
        pitch = CamCtrl.getCameraPitch();
        if (pitch > 0.0f) {
            pitch *= 2.0f;
        }
        pl->wep->aim_x = pitch;
        pitch *= 2.0f / PI;
    }
    m3r.setKeep(0.0f);
    m3r.set(pitch);
    m3r.move();
}

int GetWepSizeGroup(u8 no)
{
    switch (no) {
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_VP70:
    case WEP_GRE_LIGHT:
    case WEP_ENEMY:
    case WEP_EGG:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_KLAUSER_BOW:
    case WEP_HUNK_MACHINEGUN:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_WESKER_RUGER:
        return 0;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_SPEAR:
    case WEP_GRE_FIRE:
    case WEP_ADA_HAND_GRE:
    case WEP_RIOT_GUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_LASER:
    case WEP_ADA_BOW:
        return 1;
    case WEP_KNIFE:
    case WEP_KNIFE_26:
        return 2;
    case WEP_NONE:
    default:
        return 3;
    }
}
