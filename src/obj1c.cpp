/* An island that floats on the water; it slides away after a crash. */
#include "new.h"
#include "obj1c.h"
#include "eff_sys.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

static void Obj1c_Normal(cObj1c* obj);
static void Obj1c_Crash(cObj1c* obj);
static void Obj1c_CrashBig(cObj1c* obj);
static void Obj1c_Slide(cObj1c* obj);

/* r_no[1]: what it does */
enum { OBJ1C_NORMAL, OBJ1C_CRASH, OBJ1C_CRASH_BIG };

static void (*Obj1c_move_tbl[])(cObj1c*) = {
    Obj1c_Normal,
    Obj1c_Crash,
    Obj1c_CrashBig,
};

cObj1c* SetFloatIsland(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObj1c* obj = (cObj1c*)ObjMgr.create(cObjMgr::ID_OBJ1C);

    if (obj) {
        OBJ1C_WORK* wk = &obj->wk;
        if (pos) {
            obj->pos = *pos;
        }
        if (ang) {
            obj->ang = *ang;
        }
        if (obj->modelInit(model, tpl)) {
            obj->atari_info.off();
            obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 0.0f }, 0x10);
            wk->field_0x00 = 0;
            wk->wave_time = (u8)(Rnd() % 30u);
            wk->splash_time = 0;
            wk->motion[0] = 0;
            wk->motion[1] = 0;
            wk->base = obj->pos;
            wk->speed.x = 0.0f;
            wk->speed.y = 0.0f;
            wk->speed.z = 0.0f;
            wk->core = EspPullCoreKind();
            obj->setRno(1, OBJ1C_NORMAL, 0, 0);
            RotMatrix(obj->mat, obj->ang);
            TransMatrix(obj->mat, obj->pos);
            ScaleMatrix(obj->mat, obj->sca);
            obj->partsMatCalc();
            obj->partsWorldCalc();
            return obj;
        }
        ObjMgr.destroy(obj);
    }
    return NULL;
}

void cObj1c::move()
{
    OBJ1C_WORK* w = &wk;

    be_flag &= ~0x4000;
    if (w->crash_time) {
        w->crash_time--;
    }
    if (w->splash_time) {
        w->splash_time--;
    }
    Obj1c_move_tbl[r_no[1]](this);
    if (isAlive()) {
        if (STA_CK(STATUS_FLAG_2C)) {
            be_flag &= ~BE_TRANS;
            EffectEspDelete(0, w->core, this, NULL);
            EffectEspgenDelete(0, w->core, this);
            EffectEfmDelete(0, w->core, this);
        } else {
            be_flag |= BE_TRANS;
        }
    }
}

static void Obj1c_Normal(cObj1c* obj)
{
    OBJ1C_WORK* wk = &obj->wk;

    Obj1c_Slide(obj);
    if (wk->wave_time) {
        wk->wave_time--;
    } else {
        wk->wave_time = 30;
        if (obj->be_flag & BE_TRANS) {
            EstSet(obj, -1, NULL, NULL, 1, 0, 0, wk->core, obj, NULL);
        }
    }
    if (obj->motion.data) {
        MotionMove(obj, NULL);
    } else {
        RotMatrix(obj->mat, obj->ang);
        TransMatrix(obj->mat, obj->pos);
        ScaleMatrix(obj->mat, obj->sca);
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

static void Obj1c_Crash(cObj1c* obj)
{
    OBJ1C_WORK* wk = &obj->wk;

    Obj1c_Slide(obj);
    if (obj->motion.data) {
        if (MotionMove(obj, NULL) && wk->motion[0]) {
            if (obj->sca.x >= 1.5f) {
                MotionSetCore(obj, &obj->motion, (void*)wk->motion[2], NULL, 0, 5, 0);
            } else {
                MotionSetCore(obj, &obj->motion, (void*)wk->motion[0], NULL, 0, 5, 0);
            }
            obj->setRno(1, OBJ1C_NORMAL, 0, 0);
        }
    } else {
        RotMatrix(obj->mat, obj->ang);
        TransMatrix(obj->mat, obj->pos);
        ScaleMatrix(obj->mat, obj->sca);
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

static void Obj1c_CrashBig(cObj1c* obj)
{
    OBJ1C_WORK* wk = &obj->wk;

    Obj1c_Slide(obj);
    if (obj->motion.data) {
        if (MotionMove(obj, NULL) && wk->motion[0]) {
            if (obj->sca.x >= 1.5f) {
                MotionSetCore(obj, &obj->motion, (void*)wk->motion[2], NULL, 0, 5, 0);
            } else {
                MotionSetCore(obj, &obj->motion, (void*)wk->motion[0], NULL, 0, 5, 0);
            }
            obj->setRno(1, OBJ1C_NORMAL, 0, 0);
        }
    } else {
        RotMatrix(obj->mat, obj->ang);
        TransMatrix(obj->mat, obj->pos);
        ScaleMatrix(obj->mat, obj->sca);
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

void cObj1c::setMotion(u32 normal, u32 crash, u32 normal_big, u32 crash_big)
{
    OBJ1C_WORK* w = &wk;

    w->motion[0] = normal;
    w->motion[1] = crash;
    w->motion[2] = normal_big;
    w->motion[3] = crash_big;
    if (sca.x >= 1.5f) {
        MotionSetCore(this, &motion, (void*)normal_big, NULL, 0, 5, 0);
    } else {
        MotionSetCore(this, &motion, (void*)normal, NULL, 0, 5, 0);
    }
}

void cObj1c::setCrash()
{
    OBJ1C_WORK* w = &wk;

    if (w->motion[1]) {
        if (sca.x >= 1.5f) {
            MotionSetCore(this, &motion, (void*)w->motion[3], NULL, 0, 1, 0);
        } else {
            MotionSetCore(this, &motion, (void*)w->motion[1], NULL, 0, 1, 0);
        }
        setRno(1, OBJ1C_CRASH, 0, 0);
    }
    if (w->splash_time == 0) {
        w->splash_time = 15;
        EstSet(this, -1, NULL, NULL, 1, 1, 0, w->core, this, NULL);
    }
}

void cObj1c::setCrashBig(tagVec* from)
{
    OBJ1C_WORK* w = &wk;
    Vec dir;

    PSVECSubtract(&pos, from, &dir);
    dir.y = 0.0f;
    if (dir.x == 0.0f && dir.z == 0.0f) {
        dir.z = 1.0f;
    } else {
        VECNormalize(&dir, &dir);
    }
    PSVECScale(&dir, &w->speed, 300.0f);
    if (w->motion[1]) {
        if (sca.x >= 1.5f) {
            MotionSetCore(this, &motion, (void*)w->motion[3], NULL, 0, 1, 0);
        } else {
            MotionSetCore(this, &motion, (void*)w->motion[1], NULL, 0, 1, 0);
        }
        r_no[0] = 1;
        r_no[1] = OBJ1C_CRASH_BIG;
        r_no[2] = 0;
        r_no[3] = 0;
    }
    if (w->splash_time == 0) {
        w->splash_time = 15;
        EstSet(this, -1, NULL, NULL, 1, 1, 0, w->core, this, NULL);
    }
    w->crash_time = 15;
}

int cObj1c::ckCrash()
{
    return wk.crash_time != 0;
}

/* Slides away after a crash, then comes back to its place. */
static void Obj1c_Slide(cObj1c* obj)
{
    OBJ1C_WORK* wk = &obj->wk;
    Vec d;
    float length;

    if (wk->speed.x == 0.0f || wk->speed.z == 0.0f) {
        PSVECSubtract(&wk->base, &obj->pos, &d);
        length = d.x * d.x + d.z * d.z;
        if (length > 2500.0f) {
            VECNormalize(&d, &d);
            PSVECScale(&d, &d, 50.0f);
            PSVECAdd(&obj->pos, &d, &obj->pos);
        }
    } else {
        length = wk->speed.x * wk->speed.x + wk->speed.z * wk->speed.z;
        if (length < 2500.0f) {
            wk->speed.x = 0.0f;
            wk->speed.z = 0.0f;
        } else {
            PSVECAdd(&obj->pos, &wk->speed, &obj->pos);
            PSVECScale(&wk->speed, &wk->speed, 0.9f);
        }
    }
}
