#include "obj_pillar.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em.h"
#include "em_atck.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

static void Pillar_Stand(cObjPillar* obj);
static void Pillar_Break(cObjPillar* obj);
static void Pillar_Throw(cObjPillar* obj);
static void Pillar_Stop(cObjPillar* obj);
static void Pillar_Fall(cObjPillar* obj);
static void Pillar_HitCk(cObjPillar* obj, tagVec* pos);
static void Pillar_BreakAct(cObjPillar* obj);
static void Pillar_PlAvoid(cPlayer* pl);
static void Pillar_Camera();
static void Pillar_ThrowAct(cObjPillar* obj);
static void Pillar_PlStop(cPlayer* pl);
static void Pillar_EatSet(cObjPillar* obj);

static void (*Pillar_move_tbl[])(cObjPillar*) = {
    Pillar_Stand,
    Pillar_Break,
    Pillar_Throw,
    Pillar_Stop,
    Pillar_Fall,
};

static CAMERA Pillar_cam;

cObjPillar* SetPillar(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObjPillar* obj = (cObjPillar*)ObjMgr.create(cObjMgr::ID_PILLAR);

    if (obj) {
        PILLAR_WORK* wk = &obj->wk;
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
        if (obj->modelInit(model, tpl)) {
            obj->setNoSuspend(1);
            obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 5000.0f, 5000.0f }, 0x10);
            obj->atari_info.init(0.0f, 0.0f, 0.0f, 400.0f, 400.0f, 400.0f, 5000.0f, 0, 2, 0);
            obj->atari_info.offSca();
            wk->pl_motion = NULL;
            wk->pl_seq = NULL;
            wk->from = obj->pos;
            wk->eat = NULL;
            obj->setRno(0, 0, 0, 0);
            return obj;
        }
        ObjMgr.destroy(obj);
    }
    return NULL;
}

void cObjPillar::move()
{
    if (wk.eat) {
        wk.eat->flag &= ~4;
    }
    Pillar_move_tbl[r_no[0]](this);
}

static void Pillar_Stand(cObjPillar* obj)
{
    obj->wk.flag |= 1;
    obj->wk.from = obj->pos;
    obj->matUpdate();
    obj->partsWorldCalc();
    Pillar_EatSet(obj);
}

/* It breaks; who stands at the wrong place must jump aside. */
static void Pillar_Break(cObjPillar* obj)
{
    PILLAR_WORK* wk = &obj->wk;

    switch (obj->r_no[2]) {
    case 0:
        wk->timer = (*(u16*)wk->motion & 0x3FFF) - 10;
        MotionSetCore(obj, &obj->motion, wk->motion, NULL, 0, 0x8001, 0);
        wk->button = Rnd() & 1;
        wk->hit = 0;
        wk->snd_id = 0;
        obj->r_no[2]++;
    case 1:
        if (MotionMove(obj, NULL)) {
            obj->be_flag &= ~2;
            obj->r_no[2]++;
            break;
        }
        Pillar_HitCk(obj, &obj->getPartsPtr(1)->world);
        Pillar_HitCk(obj, &obj->getPartsPtr(2)->world);
        if (wk->snd_id == 0) {
            cParts* parts = obj->getPartsPtr(1);
            if (SquareDistance(&parts->world, &pPL->pos) < 16000000.0f) {
                wk->snd_id = SndCall(8, 0x2C, &parts->world, 0x31, 0, obj);
            }
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            obj->field_0x188 -= 0.1f;
            if (obj->field_0x188 < 0.0f) {
                obj->field_0x188 = 0.0f;
                obj->be_flag &= ~2;
            }
        }
        break;
    }
    obj->partsWorldCalc();
    if (SCF_CK(SCENARIO_FLAG_36)) {
        ObjMgr.destroy(obj);
        return;
    }
    if (wk->hit == 0) {
        Mtx inv;
        Vec v;
        PSMTXInverse(obj->field_0x10, inv);
        PSMTXMultVec(inv, &pPL->pos, &v);
        if (v.x > -2000.0f && v.x < 2000.0f && v.z > -1000.0f) {
            if (wk->button) {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Pillar_BreakAct, obj, 1, (ActionButton::DISP_FLAG)3,
                           ACTION_FUNC_TYPE_CALL, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Pillar_BreakAct, obj, 1, (ActionButton::DISP_FLAG)4,
                           ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
    }
}

/* It is picked up and thrown at the player, who can catch it. */
static void Pillar_Throw(cObjPillar* obj)
{
    PILLAR_WORK* wk = &obj->wk;
    Vec d;
    Vec v;
    f32 len;

    switch (obj->r_no[2]) {
    case 0:
        MotionSetCore(obj, &obj->motion, wk->lift_motion, NULL, 0, 0x8001, 31);
        wk->button = Rnd() & 1;
        wk->hit = 1;
        EstSet(obj, -1, NULL, NULL, 0x29, 0x22, 0, 0, obj, NULL);
        wk->snd_id = 0;
        obj->r_no[2]++;
    case 1:
        if (MotionMove(obj, NULL)) {
            obj->r_no[2]++;
        }
        break;
    case 2: {
        obj->pos = obj->getPartsPtr(0)->world;
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 500.0f;
        v = pPL->pos;
        v.y += 1000.0f;
        PSVECSubtract(&v, &obj->pos, &d);
        len = SQRTF(d.x * d.x + d.z * d.z);
        len = len / 500.0f;
        if (len == 0.0f) {
            wk->speed.y = 0.0f;
        } else {
            wk->speed.y = d.y / len;
        }
        PSMTXMultVecSR(obj->field_0x10, &wk->speed, &wk->speed);
        MotionSetCore(obj, &obj->motion, wk->fly_motion, NULL, 0, 0x8005, 0);
        wk->button = Rnd() & 1;
        wk->hit = 0;
        wk->timer = 90;
        EstSet(obj, -1, NULL, NULL, 0x29, 0x23, 1, 0x40, obj, NULL);
        obj->r_no[2]++;
    }
    case 3:
        PSVECAdd(&obj->pos, &wk->speed, &obj->pos);
        MotionMove(obj, NULL);
        if (wk->snd_id == 0) {
            cParts* parts = obj->getPartsPtr(0);
            len = SquareDistance(&parts->world, &pPL->pos);
            if (len < 16000000.0f) {
                wk->snd_id = SndCall(8, 0x2C, &parts->world, 0x31, 0, obj);
            }
        }
        if (wk->timer == 0) {
            obj->field_0x188 -= 0.1f;
            if (obj->field_0x188 < 0.0f) {
                EffectEspDelete(1, 0x40, obj, NULL);
                EffectEspgenDelete(1, 0x40, obj);
                EffectEfmDelete(1, 0x40, obj);
                obj->field_0x188 = 0.0f;
                ObjMgr.destroy(obj);
                return;
            }
        } else {
            wk->timer--;
        }
        obj->getPartsPtr(0);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        PSMTXMultVec(obj->field_0x10, &v, &v);
        Pillar_HitCk(obj, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1000.0f;
        PSMTXMultVec(obj->field_0x10, &v, &v);
        Pillar_HitCk(obj, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 2000.0f;
        PSMTXMultVec(obj->field_0x10, &v, &v);
        Pillar_HitCk(obj, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 3000.0f;
        PSMTXMultVec(obj->field_0x10, &v, &v);
        Pillar_HitCk(obj, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -1000.0f;
        PSMTXMultVec(obj->field_0x10, &v, &v);
        Pillar_HitCk(obj, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -2000.0f;
        PSMTXMultVec(obj->field_0x10, &v, &v);
        Pillar_HitCk(obj, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -3000.0f;
        PSMTXMultVec(obj->field_0x10, &v, &v);
        Pillar_HitCk(obj, &v);
        break;
    }
    obj->partsWorldCalc();
    if (SCF_CK(SCENARIO_FLAG_36)) {
        ObjMgr.destroy(obj);
        return;
    }
    if (wk->hit == 0) {
        Mtx m;
        f32 ang = GetXZAngle(&obj->old_pos, &obj->pos);
        PSMTXRotRad(m, 'y', ang);
        TransMatrix(m, obj->pos);
        PSMTXInverse(m, m);
        PSMTXMultVec(m, &pPL->pos, &d);
        if (d.z < 1000.0f) {
            wk->hit = 1;
        }
        if (wk->button) {
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Pillar_ThrowAct, obj, 1, (ActionButton::DISP_FLAG)3,
                       ACTION_FUNC_TYPE_CALL, NULL);
        } else {
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Pillar_ThrowAct, obj, 1, (ActionButton::DISP_FLAG)4,
                       ACTION_FUNC_TYPE_CALL, NULL);
        }
    }
}

/* The player has caught it. */
static void Pillar_Stop(cObjPillar* obj)
{
    PILLAR_WORK* wk = &obj->wk;

    switch (obj->r_no[2]) {
    case 0:
        obj->pos = pPL->pos;
        obj->ang = pPL->ang;
        MotionSetCore(obj, &obj->motion, wk->stop_motion, NULL, 0, 0x8001, 0);
        SndStop(wk->snd_id, 0);
        wk->snd_id = SndCall(8, 0x2C, &obj->getPartsPtr(0)->world, 0x31, 0, obj);
        obj->r_no[2]++;
    case 1:
        if (MotionMove(obj, NULL)) {
            EffectEspDelete(1, 0x40, obj, NULL);
            EffectEspgenDelete(1, 0x40, obj);
            EffectEfmDelete(1, 0x40, obj);
            obj->field_0x188 = 0.0f;
            ObjMgr.destroy(obj);
            return;
        }
        break;
    }
    obj->partsWorldCalc();
    if (SCF_CK(SCENARIO_FLAG_36)) {
        ObjMgr.destroy(obj);
    }
}

static void Pillar_Fall(cObjPillar* obj)
{
    PILLAR_WORK* wk = &obj->wk;

    switch (obj->r_no[2]) {
    case 0:
        MotionSetCore(obj, &obj->motion, wk->fall_motion, NULL, 0, 0x8004, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = -100.0f;
        wk->speed.z = 0.0f;
        obj->r_no[2]++;
    case 1: {
        PSVECAdd(&obj->pos, &wk->speed, &obj->pos);
        wk->speed.y -= 15.0f;
        f32 floor = EatMgr.getFloor(&obj->old_pos, NULL, 600.0f, 100000.0f, 0);
        if (obj->pos.y < floor) {
            obj->pos.y = floor;
            SndCall(8, 0x26, &obj->pos, 0x31, 0, obj);
            MotionSetCore(obj, &obj->motion, wk->land_motion, NULL, 0, 0x8001, 0);
            MotionMove(obj, NULL);
            obj->r_no[2]++;
        } else {
            MotionMove(obj, NULL);
        }
        break;
    }
    case 2:
        obj->r_no[2]++;
        wk->timer = 30;
    case 3:
        MotionMove(obj, NULL);
        if (wk->timer == 0) {
            obj->field_0x188 -= 0.1f;
            if (obj->field_0x188 < 0.0f) {
                EffectEspDelete(1, 0x40, obj, NULL);
                EffectEspgenDelete(1, 0x40, obj);
                EffectEfmDelete(1, 0x40, obj);
                obj->field_0x188 = 0.0f;
                ObjMgr.destroy(obj);
                return;
            }
        } else {
            wk->timer--;
        }
        break;
    }
    obj->partsWorldCalc();
    if (SCF_CK(SCENARIO_FLAG_36)) {
        ObjMgr.destroy(obj);
    }
}

void cObjPillar::setMotion(u32 motion)
{
    wk.motion = (void*)motion;
}

int cObjPillar::ckSet()
{
    return wk.flag & 1;
}

/* It falls away from the enemy, but towards the player if he is on that side. */
void cObjPillar::setBreak(tagVec* em_pos, u32 pl_motion, u32 pl_seq)
{
    PILLAR_WORK* w = &wk;

    wk.flag &= ~1;
    ang.y = GetXZAngle(em_pos, &pos);
    if (ABSF(Muku(&pos, &pPL->pos, ang.y, 3.14159265f)) < 1.57079633f) {
        ang.y = GetXZAngle(&pos, &pPL->pos);
    }
    w->pl_motion = (void*)pl_motion;
    w->pl_seq = (void*)pl_seq;
    w->em_pos = *em_pos;
    atari_info.off();
    setRno(1, 0, 0, 0);
}

void cObjPillar::setThrow(u32 lift, u32 fly, u32 stop, u32 pl_motion, u32 pl_seq)
{
    PILLAR_WORK* w = &wk;

    wk.flag &= ~1;
    if (ABSF(Muku(&pos, &pPL->pos, ang.y, 3.14159265f)) < 0.523598776f) {
        ang.y = GetXZAngle(&pos, &pPL->pos);
    }
    w->lift_motion = (void*)lift;
    w->fly_motion = (void*)fly;
    w->stop_motion = (void*)stop;
    w->pl_motion = (void*)pl_motion;
    w->pl_seq = (void*)pl_seq;
    atari_info.off();
    setRno(2, 0, 0, 0);
}

void cObjPillar::setFall(u32 fall, u32 land)
{
    PILLAR_WORK* w = &wk;

    wk.flag &= ~1;
    pos = getPartsPtr(0)->world;
    w->fall_motion = (void*)fall;
    w->land_motion = (void*)land;
    atari_info.off();
    setRno(4, 0, 0, 0);
}

static ATK_INFO Pillar_atk = { 1000.0f, 8, 1000, 0, 10 };

/* Does it hit somebody at this place? */
static void Pillar_HitCk(cObjPillar* obj, tagVec* pos)
{
    PILLAR_WORK* wk = &obj->wk;
    ATK_INFO* atk = &Pillar_atk;

    if (pG->pl_life > 500) {
        atk->field_0x0a |= 4;
    } else {
        atk->field_0x0a &= ~4;
    }
    int hit = EmAtkHitCk(atk, pos, &wk->from, 1);
    if (hit) {
        if (hit & 1) {
            pPL->ang.y = GetXZAngle(&pPL->pos, &wk->from);
            PlSetDamage(8, 0, 0);
            EmPlBloodSet2((cEm*)obj, pos, 1, 0x29, 0x3D);
            if (pG->pl_life <= 0) {
                EstSet(pPL, -1, NULL, NULL, 0x29, 0x3A, 0, 0, pPL, NULL);
            } else {
                EstSet(pPL, -1, NULL, NULL, 0x29, 0x3B, 0, 0, pPL, NULL);
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
            SndCall(8, 0x25, &pPL->pos, 0x31, 0, pPL);
            wk->hit = 1;
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        }
        if (hit & 2) {
            QuakeExec(0, 0, 5, 22.0f, 2);
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        }
    }
}

/* The button was pressed in time. */
static void Pillar_BreakAct(cObjPillar* obj)
{
    PILLAR_WORK* wk = &obj->wk;

    if (!SCF_CK(SCENARIO_FLAG_36)) {
        wk->hit = 1;
        SetPlDamage((cEm*)obj, Pillar_PlAvoid);
        GameAddPoint(LVADD_9);
    }
}

static void Pillar_PlAvoid(cPlayer* pl)
{
    PILLAR_WORK* wk = &((cObjPillar*)pl->field_0x490)->wk;

    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        if (Muku(&pl->pos, &wk->em_pos, pl->ang.y, 3.14159265f) < 0.0f) {
            MotionSetCore(pl, &pl->motion, wk->pl_motion, wk->pl_seq, 3, 0x41, 0);
        } else {
            MotionSetCore(pl, &pl->motion, wk->pl_motion, wk->pl_seq, 3, 1, 0);
        }
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        memset(&Pillar_cam, 0, sizeof(Pillar_cam));
        pl->field_0x4d0 = 50;
        pl->field_0x4d4 = 15;
        pl->r_no[2]++;
    case 1:
        Pillar_Camera();
        if (pl->field_0x4d4) {
            pl->ang.y += Muku(&pl->pos, &wk->em_pos, pl->ang.y, 0.196349541f);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        MotionMove(pl, NULL);
        if (pl->motion.field_0xd4 > 11.7f && pl->motion.field_0xd4 < 12.3f) {
            EstSet(NULL, -1, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            EndPlDamage();
        }
        break;
    }
}

/* Looks at the player from the front. */
static void Pillar_Camera()
{
    GLOBAL_WORK* g = pG;
    Vec pos;
    Vec target;
    Vec hit;
    Vec d;

    Pillar_cam.fovy = g->camera.fovy;
    pos.x = -376.0f;
    pos.y = 575.0f;
    pos.z = -1831.0f;
    target.x = -244.0f;
    target.y = 809.0f;
    target.z = 52.6f;
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PSMTXMultVec(pPL->field_0x10, &target, &target);
    PosToPos(&g->camera.target, &target, &Pillar_cam.target, 1.0f);
    PosToPos(&g->camera.pos, &pos, &Pillar_cam.pos, 1.0f);
    if (EatMgr.hitCheck(Pillar_cam.target, Pillar_cam.pos, &hit, NULL, 0x8000, 0)) {
        PSVECSubtract(&hit, &Pillar_cam.target, &d);
        f32 len = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z) - 250.0f;
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, len);
        PSVECAdd(&Pillar_cam.target, &d, &Pillar_cam.pos);
    }
    Pillar_cam.up.x = 0.0f;
    Pillar_cam.up.y = -1.0f;
    Pillar_cam.up.z = 0.0f;
    Pillar_cam.distance = SQRTF(SquareDistance(&Pillar_cam.pos, &Pillar_cam.target));
    CameraSetOrientationUp(&Pillar_cam);
    CamCtrl.SetExtraCamera(&Pillar_cam);
}

static void Pillar_ThrowAct(cObjPillar* obj)
{
    PILLAR_WORK* wk = &obj->wk;

    if (!SCF_CK(SCENARIO_FLAG_36)) {
        wk->hit = 1;
        SetPlDamage((cEm*)obj, Pillar_PlStop);
        obj->setRno(3, 0, 0, 0);
    }
}

static void Pillar_PlStop(cPlayer* pl)
{
    PILLAR_WORK* wk = &((cObjPillar*)pl->field_0x490)->wk;

    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        pl->ang.y = GetXZAngle(&pl->pos, &wk->from);
        MotionSetCore(pl, &pl->motion, wk->pl_motion, wk->pl_seq, 0, 1, 0);
        EstSet(pl, -1, NULL, NULL, 0x29, 0x39, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            break;
        }
        if (pl->motion.field_0xd4 > 17.7f && pl->motion.field_0xd4 < 18.3f) {
            SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 18.7f && pl->motion.field_0xd4 < 19.3f) {
            SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 33.7f && pl->motion.field_0xd4 < 34.3f) {
            SndCall(5, 0x14, &pl->pos, 0, 0, pl);
        }
        break;
    }
}

/* Puts its box where it stands now. */
static void Pillar_EatSet(cObjPillar* obj)
{
    PILLAR_WORK* wk = &obj->wk;
    f32 r = 400.0f;

    if (wk->eat == NULL) {
        Vec v[4];
        v[0].x = -r;
        v[0].y = 0.0f;
        v[0].z = -r;
        v[1].x = r;
        v[1].y = 0.0f;
        v[1].z = -r;
        v[2].x = r;
        v[2].y = 0.0f;
        v[2].z = r;
        v[3].x = -r;
        v[3].y = 0.0f;
        v[3].z = r;
        wk->eat = EatMgr.create(&obj->pos, &obj->ang, v, 5000.0f, 0, 0);
    } else {
        wk->eat->flag |= 4;
        wk->eat->setCoord(obj->pos, obj->ang);
    }
}
