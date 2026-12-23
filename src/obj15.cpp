/* The gatling gun on a stand that an enemy shoots with. */
#include "obj15.h"
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "em_atck.h"
#include "em_hit.h"
#include "esp_call.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "new.h"
#include "pad.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"


static void Gatling_Normal(cObjGatling* obj);
static void Gatling_Break(cObjGatling* obj);
static void Gatling_Aim(cObjGatling* obj);
static void Gatling_MatUpdate(cObjGatling* obj);
static int Gatling_Fire(cObjGatling* obj);
static void Gatling_DmgCk(cObjGatling* obj);

/* r_no[1]: what it does */
enum { GATLING_NORMAL, GATLING_BREAK };

static void (*Gatling_move_tbl[])(cObjGatling*) = {
    Gatling_Normal,
    Gatling_Break,
};

static ATK_INFO Gatling_atk = { 100.0f, 8, 600, 0, 10 };

cObjGatling* SetObjGatling(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObjGatling* obj = (cObjGatling*)ObjMgr.create(cObjMgr::ID_GATLING);
    OBJ15_WORK* wk = &obj->wk;

    if (obj == NULL) {
        return NULL;
    }
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 4);
    obj->atari_info.init(0.0f, 1000.0f, 0.0f, 600.0f, 600.0f, 600.0f, 1000.0f, 0, 0x2000, 10);
    obj->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    obj->atari_info.offSca();
    wk->ride = NULL;
    wk->bullet = 40;
    wk->break_mode = 0;
    wk->target = NULL;
    wk->snd_on = 0;
    wk->snd = 0;
    if (pos) {
        obj->pos = *pos;
    } else {
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
    }
    obj->old_pos = obj->pos;
    if (ang) {
        obj->ang = *ang;
    } else {
        obj->ang.x = 0.0f;
        obj->ang.y = 0.0f;
        obj->ang.z = 0.0f;
    }
    wk->base_ang = obj->ang.y;
    wk->max_rot = PI;

    Vec hit_pos;
    Vec hit_ang;
    hit_pos.x = 0.0f;
    hit_pos.y = 0.0f;
    hit_pos.z = 0.0f;
    hit_ang.x = 0.0f;
    hit_ang.y = 0.0f;
    hit_ang.z = 0.0f;
    {
        u32* data = pG->core_data;
        u32 hit_model = data[8];
        u32 hit_tpl = data[9];
        wk->hit[0] = SetEmHit(hit_model + (u32)data, hit_tpl + (u32)data, &hit_pos, &hit_ang, 1);
    }
    if (wk->hit[0]) {
        wk->hit[0]->setParent((cEm*)obj, 0, 0);
        YarareInitCube(wk->hit[0], 430.0f, 0.0f, 520.0f, 300.0f, 1600.0f, 50.0f, 1, 1);
    }
    {
        u32* data = pG->core_data;
        u32 hit_model = data[8];
        u32 hit_tpl = data[9];
        wk->hit[1] = SetEmHit(hit_model + (u32)data, hit_tpl + (u32)data, &hit_pos, &hit_ang, 1);
    }
    if (wk->hit[1]) {
        wk->hit[1]->setParent((cEm*)obj, 0, 0);
        YarareInitCube(wk->hit[1], -430.0f, 0.0f, 520.0f, 300.0f, 1600.0f, 50.0f, 1, 1);
    }
    {
        u32* data = pG->core_data;
        u32 hit_model = data[8];
        u32 hit_tpl = data[9];
        wk->hit[2] = SetEmHit(hit_model + (u32)data, hit_tpl + (u32)data, &hit_pos, &hit_ang, 1);
    }
    if (wk->hit[2]) {
        wk->hit[2]->setParent((cEm*)obj, 0, 0);
        YarareInitCube(wk->hit[2], 0.0f, 0.0f, 0.0f, 300.0f, 1600.0f, 300.0f, 1, 1);
    }
    wk->eat = NULL;
    obj->setRno(1, GATLING_NORMAL, 0, 0);
    return obj;
}

void cObjGatling::move()
{
    if (pG->room_no == 0x320 && STA_CK(STATUS_FLAG_3E)) {
        return;
    }
    OBJ15_WORK* w = &wk;
    if (w->ride && !w->ride->isAlive()) {
        w->ride = NULL;
    }
    if (w->ride && w->ride->hp <= 0) {
        w->ride = NULL;
    }
    Gatling_DmgCk(this);
    Gatling_move_tbl[r_no[1]](this);
    atari_info.move();
    if (w->eat) {
        if (be_flag & BE_TRANS) {
            w->eat->flag |= 4;
            w->eat->setCoord(pos, ang);
        } else {
            w->eat->flag &= ~4;
        }
    }
    if (w->target_time) {
        if (--w->target_time == 0) {
            w->target = NULL;
        }
    }
}

static void Gatling_Normal(cObjGatling* obj)
{
    OBJ15_WORK* wk = &obj->wk;

    if (wk->target == NULL) {
        wk->target = pPL;
    }
    switch (obj->r_no[2]) {
    case 0:
        wk->fire_time = 0;
        wk->fire = 0;
        if (wk->ride && wk->fire_req) {
            obj->getPartsPtr(2);
            Vec pos = wk->target->pos;
            pos.y += 2000.0f;
            wk->fire_req = 0;
            wk->fire = 1;
            wk->fire_time = 0;
            obj->r_no[2]++;
        } else {
            break;
        }
    case 1: {
        float dist = SQRTF((obj->pos.x - wk->target->pos.x) * (obj->pos.x - wk->target->pos.x) +
                           (obj->pos.z - wk->target->pos.z) * (obj->pos.z - wk->target->pos.z));
        if (dist < 5000.0f) {
            dist = 5000.0f;
        }
        float rate = dist * (1.0f / 5000.0f);
        float rot;
        if (wk->fire_time < 15) {
            rot = 1.0f / rate * (PI / 80.0f);
        } else {
            rot = 1.0f / rate * (PI / 160.0f);
        }
        rot = Muku(&obj->pos, &wk->target->pos, obj->ang.y, rot);
        if (wk->max_rot != PI) {
            float base = Muku(&obj->pos, &wk->target->pos, wk->base_ang, PI);
            float now = Muku(&obj->pos, &wk->target->pos, obj->ang.y, PI);
            float diff = LIMIT_ANGLE(obj->ang.y - wk->base_ang);
            /* not through the back */
            if (base < 0.0f && now > 0.0f && diff > 0.0f) {
                rot = -fabsf(rot);
            }
            if (base > 0.0f && now < 0.0f && diff < 0.0f) {
                rot = fabsf(rot);
            }
        }
        rot += obj->ang.y;
        rot = LIMIT_ANGLE(rot);
        obj->ang.y = wk->base_ang + Muku2(wk->base_ang, rot, wk->max_rot);
        obj->ang.y = LIMIT_ANGLE(obj->ang.y);
        Gatling_Aim(obj);
        if (wk->bullet == 0 || wk->ride == NULL || wk->fire == 0) {
            obj->r_no[2]++;
        }
        break;
    }
    case 2:
        wk->wait = 30;
        obj->r_no[2]++;
    case 3:
        if (wk->wait) {
            wk->wait--;
            Gatling_Aim(obj);
            obj->r_no[2] = 0;
        }
        break;
    }
    Gatling_MatUpdate(obj);
    if (wk->fire && pG->pl_life > 0) {
        if (++wk->fire_time > 30 && wk->fire_time % 3 == 0 && wk->bullet) {
            wk->bullet--;
            if (Gatling_Fire(obj) && wk->bullet > 10) {
                wk->bullet = 10;
            }
        }
    }
}

static void Gatling_Break(cObjGatling* obj)
{
    OBJ15_WORK* wk = &obj->wk;

    if (obj->r_no[2] == 0) {
        EstSet(NULL, -1, &obj->pos, &obj->ang, 1, 0xD, 0, 0, NULL, NULL);
        SndStop(wk->snd, 0);
        for (u32 i = 0; i < 3; i++) {
            if (wk->hit[i]) {
                wk->hit[i]->hp = 0;
                wk->hit[i] = NULL;
            }
        }
        obj->be_flag &= ~BE_TRANS;
        obj->atari_info.off();
        if (wk->eat) {
            wk->eat->flag &= ~4;
        }
        obj->r_no[2]++;
    }
}

/* Points the barrel at the target and turns it while it shoots. */
static void Gatling_Aim(cObjGatling* obj)
{
    OBJ15_WORK* wk = &obj->wk;

    if (wk->target == NULL) {
        wk->target = pPL;
    }
    Vec pos = wk->target->pos;
    pos.y += 1400.0f;
    if (wk->ride) {
        Vec d;
        cParts* parts = obj->getPartsPtr(2);
        PSVECSubtract(&pos, &parts->world, &d);
        float ang = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
        parts->ang.x = parts->ang.x * 0.9f + ang * 0.1f;
        if (wk->fire && pG->pl_life > 0) {
            parts = obj->getPartsPtr(3);
            parts->ang.z += PI / 15.0f;
            parts->ang.z = LIMIT_ANGLE(parts->ang.z);
            if (wk->snd_on == 0) {
                wk->snd_on = 1;
                wk->snd = SndCall(6, 0x24, &obj->pos, 0, 0, NULL);
            }
            return;
        }
    }
    if (wk->snd_on) {
        SndStop(wk->snd, 0);
        SndCall(6, 0x25, &obj->pos, 0, 0, NULL);
    }
    wk->snd_on = 0;
}

static void Gatling_MatUpdate(cObjGatling* obj)
{
    OBJ15_WORK* wk = &obj->wk;

    if (wk->target == NULL) {
        wk->target = pPL;
    }
    RotMatrix(obj->local_mat, obj->ang);
    TransMatrix(obj->local_mat, obj->pos);
    ScaleMatrix(obj->local_mat, obj->sca);
    PSMTXCopy(obj->local_mat, obj->mat);
    if (obj->motion.data == NULL) {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

/* One shot; returns 1 when it hits the player. */
static int Gatling_Fire(cObjGatling* obj)
{
    Vec start;
    Vec end;
    ATK_INFO atk;
    Vec hit;
    Vec normal;
    u32 attr;

    EstSet(obj, -1, NULL, NULL, 1, 0x1F, 0, 0, obj, NULL);
    SndCall(6, 9, &obj->pos, 0, 0, NULL);
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 1000.0f;
    end.x = fRand1_1() * 5000.0f;
    end.y = fRand1_1() * 5000.0f;
    end.z = 50000.0f;
    cParts* parts = obj->getPartsPtr(2);
    PSMTXMultVec(parts->mat, &start, &start);
    PSMTXMultVec(parts->mat, &end, &end);
    PlWepHitCheck2(NULL, &start, &end, WEP_TOMPSON, 3, 6000.0f);
    YARARE_INFO* yarare = EmAtkLineHitCk(&start, &end, &hit, &normal, &attr);
    if (yarare == NULL) {
        bool effect = false;
        if (EatGetEffectType(attr)) {
            effect = true;
        }
        if (pG->room_no == 0x320) {
            effect = true;
        }
        if (effect) {
            Vec d;
            Vec ang;
            Vec dir;
            ang.x = -Vu0Atan2f(normal.y, SQRTF(normal.x * normal.x + normal.z * normal.z));
            ang.y = Vu0Atan2f(normal.x, normal.z);
            ang.z = 0.0f;
            PSVECScale(&normal, &d, 30.0f);
            PSVECAdd(&hit, &d, &hit);
            EstSet(NULL, -1, &hit, &ang, 1, 0x1E, 0, 0, NULL, NULL);
            PSVECSubtract(&hit, &start, &dir);
            EspSetGatling(start, dir);
            SndCall(6, 0xA, &hit, 0, 0, NULL);
        }
    }
    if (yarare) {
        u32* data = pG->core_data;
        u32 vib = data[7];
        VibSetData(vib + (u32)data, 7, 1);
        SndCall(6, 0x15, &pPL->pos, 0, 0, NULL);
        QuakeExec(0, 0, 5, 22.0f, 2);
        EmPlBloodSet2((cEm*)obj, &obj->pos, 1, 1, 0x1C);
        atk = Gatling_atk;
        EmAtkSetDamagePL(yarare, &atk, &start, &end);
        return 1;
    }
    return 0;
}

void cObjGatling::setRide(cEm* em)
{
    wk.ride = em;
}

void cObjGatling::setFire()
{
    wk.fire_req = 1;
}

void cObjGatling::stopFire()
{
    wk.fire = 0;
}

int cObjGatling::ckReload()
{
    return wk.bullet == 0;
}

void cObjGatling::setReload()
{
    wk.bullet = 40;
}

/* Only something heavy breaks it, all other hits bounce off. */
static void Gatling_DmgCk(cObjGatling* obj)
{
    OBJ15_WORK* wk = &obj->wk;

    if (obj->r_no[0] == 1 && obj->r_no[1] == GATLING_BREAK) {
        return;
    }
    for (u32 i = 0; i < 3; i++) {
        if (wk->hit[i] == NULL) {
            continue;
        }
        u32 dmg = wk->hit[i]->ckDmgWeapon();
        wk->hit[i]->clearDmgWeapon();
        switch (dmg) {
        case WEP_NONE:
            break;
        default:
            EmDmBloodSet2(wk->hit[i], 1, 0x1D, 0, 0, 0);
            SndCall(6, 0x16, &obj->pos, 0, 0, NULL);
            break;
        case WEP_LAUNCHER:
        case WEP_BLAST:
            if (wk->break_mode == 0) {
                obj->setRno(1, GATLING_BREAK, 0, 0);
                return;
            }
            break;
        }
    }
}

void cObjGatling::setEat(u32 file, u32 type)
{
    OBJ15_WORK* w = &wk;

    w->eat = EatMgr.create(file, 0, &pos, &ang, type);
}

void cObjGatling::setMaxRot(float rot)
{
    wk.max_rot = rot;
}

int cObjGatling::ckBreak()
{
    if (r_no[0] == 1 && r_no[1] == GATLING_BREAK) {
        return 1;
    }
    return 0;
}

void cObjGatling::setBreakMode(u8 mode)
{
    wk.break_mode = mode;
}

void cObjGatling::setBreak()
{
    OBJ15_WORK* w = &wk;

    if (r_no[0] == 1 && r_no[1] == GATLING_BREAK) {
        return;
    }
    SndStop(w->snd, 0);
    for (u32 i = 0; i < 3; i++) {
        if (w->hit[i]) {
            w->hit[i]->hp = 0;
            w->hit[i] = NULL;
        }
    }
    be_flag &= ~BE_TRANS;
    if (w->eat) {
        w->eat->flag &= ~4;
    }
    setRno(1, GATLING_BREAK, 1, 0);
}
