#include "obj1b.h"
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "em_atck.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

#define PI 3.1415927f

/* A corner of the triangle that falls. */
struct OBJ1B_POINT {
    Vec pos;               /* 0x00 */
    Vec old_pos;           /* 0x10 */
    Vec speed;             /* 0x20 */
    float length;          /* 0x30: to the next point */
    u32 hit;               /* 0x34 */
};

static void Spear_Normal(cObjSpear* obj);
static void Spear_Ground(cObjSpear* obj);
static void Spear_Lost(cObjSpear* obj);
static void Spear_Parent(cObjSpear* obj);
static void Spear_Fall(cObjSpear* obj);
static void Spear_Throw(cObjSpear* obj);
static int Spear_HitCk(cObjSpear* obj);

static void (*Spear_move_tbl[])(cObjSpear*) = {
    Spear_Normal,
    Spear_Ground,
    Spear_Lost,
    Spear_Parent,
    Spear_Fall,
    Spear_Throw,
};

cObjSpear* SetSpear(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObjSpear* obj = (cObjSpear*)ObjMgr.create(0x1B);
    if (obj) {
        OBJ1B_WORK* wk = &obj->wk;

        if (pos) {
            obj->pos = *pos;
        }
        if (ang) {
            obj->ang = *ang;
        }
        if (obj->modelInit(model, tpl)) {
            obj->atari_info.off();
            obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 0.0f }, 4);
            wk->flag = 0;
            wk->fall_time = 0;
            wk->blood_time = 0;
            wk->field_0x60 = 0;
            wk->type = 0;
            wk->se_bank = 0xFF;
            wk->se_no = 0xFF;
            wk->se_id = 0;
            wk->se_done = 0;
            wk->field_0x71 = 0xFF;
            wk->field_0x72 = 0xFF;
            wk->field_0x73 = 0;
            wk->field_0x74 = 0xFF;
            wk->field_0x75 = 0xFF;
            wk->field_0x76 = 0;
            wk->fly_se_bank = 0xFF;
            wk->fly_se_no = 0xFF;
            wk->fly_se_id = 0;
            wk->est_id = 0xFF;
            wk->est_no = 0xFF;
            wk->field_0x7e = 0xFF;
            wk->field_0x7f = 0xFF;
            wk->field_0x7c = 0xFF;
            wk->field_0x7d = 0xFF;
            wk->est_del_id = 50;
            obj->setRno(1, 0, 0, 0);
            RotMatrix(obj->field_0x10, obj->ang);
            TransMatrix(obj->field_0x10, obj->pos);
            ScaleMatrix(obj->field_0x10, obj->sca);
            obj->partsMatCalc();
            obj->partsWorldCalc();
            return obj;
        }
        ObjMgr.destroy(obj);
    }
    return NULL;
}

void cObjSpear::beginEvent(u32)
{
    if (wk.em == NULL) {
        ObjMgr.destroy(this);
    }
}

void cObjSpear::move()
{
    OBJ1B_WORK* w = &wk;

    if (w->em && !w->em->isAlive()) {
        ObjMgr.destroy(this);
        return;
    }
    Spear_move_tbl[r_no[1]](this);
    if (!isAlive()) {
        return;
    }
    if (w->em && (w->em->light_info.flag & 2)) {
        light_info.flag &= ~0x10;
        light_info.flag |= 0x02;
    }
    if (w->em) {
        field_0x188 = w->em->field_0x188;
        field_0x18c = w->em->field_0x18c;
        if (w->em->be_flag & 2) {
            be_flag |= 2;
        } else {
            be_flag &= ~2;
        }
    }
    if (w->em && w->em->id == 0 && STA_CK(STATUS_FLAG_15)) {
        be_flag &= ~2;
    }
}

static void Spear_Normal(cObjSpear* obj)
{
    if (obj->motion.data) {
        MotionMove(obj, NULL);
    } else {
        RotMatrix(obj->field_0x10, obj->ang);
        TransMatrix(obj->field_0x10, obj->pos);
        ScaleMatrix(obj->field_0x10, obj->sca);
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

/* It lies there for a time and fades out, or goes as soon as it is out of view. */
static void Spear_Ground(cObjSpear* obj)
{
    OBJ1B_WORK* wk = &obj->wk;
    Vec screen;

    switch (obj->r_no[2]) {
    case 0:
        wk->time = 120;
        obj->r_no[2]++;
    case 1:
        if (wk->time) {
            wk->time--;
        } else {
            obj->field_0x188 -= 0.1f;
            if (obj->field_0x188 <= 0.0f) {
                obj->field_0x188 = 0.0f;
                obj->r_no[0] = 1;
                obj->r_no[1] = 2;
                obj->r_no[2] = 0;
                obj->r_no[3] = 0;
                break;
            }
        }
        GetScreenPos(obj->pos, &screen);
        if (screen.z > 1.0f) {
            obj->r_no[0] = 1;
            obj->r_no[1] = 2;
            obj->r_no[2] = 0;
            obj->r_no[3] = 0;
        }
        break;
    }
    RotMatrix(obj->field_0x10, obj->ang);
    TransMatrix(obj->field_0x10, obj->pos);
    ScaleMatrix(obj->field_0x10, obj->sca);
    obj->partsMatCalc();
    obj->partsWorldCalc();
}

static void Spear_Lost(cObjSpear* obj)
{
    if (obj->r_no[2] == 0) {
        obj->be_flag &= ~2;
        obj->be_flag &= ~0x20;
        ObjMgr.destroy(obj);
        obj->r_no[2]++;
    }
}

/* It moves with the one who holds it. */
static void Spear_Parent(cObjSpear* obj)
{
    OBJ1B_WORK* wk = &obj->wk;
    cEm* em = wk->em;

    RotMatrix(obj->field_0x10, obj->ang);
    TransMatrix(obj->field_0x10, obj->pos);
    ScaleMatrix(obj->field_0x10, obj->sca);
    if (em && em->parts) {
        Mtx mat;
        cParts* parts = em->getPartsPtr(wk->parts_no);
        PSMTXConcat(parts->field_0x10, obj->field_0x10, mat);
        if (!(obj->wk.flag & 1)) {
            MtxNormalize(mat);
        }
        PSMTXCopy(mat, obj->field_0x10);
        ScaleMatrix(obj->field_0x10, obj->sca);
    }
    if (obj->motion.data) {
        obj->motion.state |= 0x40000000;
        MotionMove(obj, NULL);
    } else {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
    if (wk->fall_time) {
        wk->fall_time--;
        if (wk->fall_time == 0) {
            obj->setFall(0, NULL);
            return;
        }
    }
    if (em && em->id == 0x2F) {
        if (wk->blood_time) {
            wk->blood_time--;
            if ((wk->blood_time & 1) == 0) {
                if (STA_CK(STATUS_FLAG_2B)) {
                    Vec pos;
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.0f;
                    PSMTXMultVec(obj->field_0x10, &pos, &pos);
                    EstSet(NULL, -1, &pos, NULL, 0x27, 0xB, 0, 0, NULL, NULL);
                } else {
                    Vec pos;
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.0f;
                    PSMTXMultVec(obj->field_0x10, &pos, &pos);
                    EstSet(NULL, -1, &pos, NULL, 0x27, 0xB, 0, 0, NULL, NULL);
                }
            }
        }
    }
}

static void Spear_Fall(cObjSpear* obj)
{
    OBJ1B_WORK* wk = &obj->wk;
    Vec base[4][3] = {
        {
            { 0.0f, 0.0f, 600.0f },
            { 0.0f, 0.0f, -600.0f },
            { 300.0f, 0.0f, 0.0f },
        },
        {
            { 0.0f, 0.0f, 1500.0f },
            { 0.0f, 0.0f, 0.0f },
            { 300.0f, 0.0f, 1300.0f },
        },
        {
            { -140.0f, 60.0f, 140.0f },
            { -140.0f, 60.0f, -140.0f },
            { 200.0f, 60.0f, 0.0f },
        },
        {
            { -140.0f, 30.0f, 140.0f },
            { -140.0f, 30.0f, -140.0f },
            { 200.0f, 30.0f, 0.0f },
        },
    };
    OBJ1B_POINT point[3];
    OBJ1B_POINT* p;
    OBJ1B_POINT* next;
    Vec x;
    Vec y;
    Vec z;
    Vec d;
    u32 i;
    u32 j;
    float length;

    float ground = EatMgr.getFloor(&obj->pos, NULL, 600.0f, 100000.0f, 0) + 50.0f;
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.x = wk->speed[i].x;
        p->speed.y = wk->speed[i].y;
        p->speed.z = wk->speed[i].z;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        PSMTXMultVec(obj->field_0x10, &base[wk->type][i], &p->pos);
        p->old_pos = p->pos;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        if (i == 2) {
            next = &point[0];
        } else {
            next = &point[i + 1];
        }
        p->length = GetDistance3(&p->pos, &next->pos);
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.y -= 20.0f;
        PSVECAdd(&p->pos, &p->speed, &p->pos);
        p->hit = 0;
    }
    for (j = 0; j < 30; j++) {
        for (i = 0; i < 3; i++) {
            p = &point[i];
            if (i == 2) {
                next = &point[0];
            } else {
                next = &point[i + 1];
            }
            PSVECSubtract(&next->pos, &p->pos, &d);
            length = PSVECMag(&d);
            float move = (p->length - length) * 0.5f;
            PSVECScale(&d, &d, 1.0f / length * move);
            PSVECAdd(&next->pos, &d, &next->pos);
            PSVECSubtract(&p->pos, &d, &p->pos);
            if (p->pos.y < ground) {
                p->pos.y = ground;
                p->hit = 1;
            }
            if (next->pos.y < ground) {
                next->pos.y = ground;
                next->hit = 1;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        next = &point[i + 1]; /* FAKE: not used; without it the address of point is not kept in a register */
        if (p->hit) {
            if (wk->se_done == 0 && p->speed.y < -50.0f) {
                wk->se_done = 1;
                if (wk->se_bank != 0xFF) {
                    SndCall(wk->se_bank, wk->se_no, &obj->pos, wk->se_id, 0, NULL);
                }
                if (wk->est_id != 0xFF && wk->est_no != 0xFF) {
                    EstSet(obj, -1, NULL, NULL, wk->est_id, wk->est_no, 0, 0, obj, NULL);
                }
                EffectEspDelete(0, wk->est_del_id, obj, NULL);
                EffectEspgenDelete(0, wk->est_del_id, obj);
                EffectEfmDelete(0, wk->est_del_id, obj);
            }
            switch (wk->type) {
            default:
                p->speed.x *= fRand0_1() * 0.2f + 0.5f;
                p->speed.y *= -(fRand0_1() * 0.2f + 0.5f);
                p->speed.z *= fRand0_1() * 0.2f + 0.5f;
                break;
            case 2:
            case 3:
                p->speed.x *= fRand0_1() * 0.2f + 0.4f;
                p->speed.y *= -(fRand0_1() * 0.1f + 0.3f);
                p->speed.z *= fRand0_1() * 0.2f + 0.4f;
                break;
            }
            if (p->speed.y <= 20.0f && p->speed.y > 0.0f) {
                p->speed.y = 0.0f;
            }
        } else {
            PSVECSubtract(&p->pos, &p->old_pos, &p->speed);
        }
        PSVECScale(&p->speed, &p->speed, 0.999f);
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        wk->speed[i].x = p->speed.x;
        wk->speed[i].y = p->speed.y;
        wk->speed[i].z = p->speed.z;
    }

    PSVECSubtract(&point[0].pos, &point[1].pos, &z);
    PSVECSubtract(&point[2].pos, &point[1].pos, &x);
    PSVECCrossProduct(&z, &x, &y);
    PSVECCrossProduct(&y, &z, &x);
    VECNormalize(&x, &x);
    VECNormalize(&y, &y);
    VECNormalize(&z, &z);
    obj->field_0x10[0][0] = x.x;
    obj->field_0x10[0][1] = x.y;
    obj->field_0x10[0][2] = x.z;
    obj->field_0x10[1][0] = y.x;
    obj->field_0x10[1][1] = y.y;
    obj->field_0x10[1][2] = y.z;
    obj->field_0x10[2][0] = z.x;
    obj->field_0x10[2][1] = z.y;
    obj->field_0x10[2][2] = z.z;
    PSVECScale(&base[wk->type][0], &d, -1.0f);
    TransMatrix(obj->field_0x10, point[0].pos);
    PSMTXMultVec(obj->field_0x10, &d, &d);
    TransMatrix(obj->field_0x10, d);
    obj->pos = d;
    length = point[0].speed.x * point[0].speed.x + point[0].speed.y * point[0].speed.y + point[0].speed.z * point[0].speed.z +
             point[1].speed.x * point[1].speed.x + point[1].speed.y * point[1].speed.y + point[1].speed.z * point[1].speed.z +
             point[2].speed.x * point[2].speed.x + point[2].speed.y * point[2].speed.y + point[2].speed.z * point[2].speed.z;
    if (length < 25.0f) {
        obj->pos.x = obj->field_0x10[3][0];
        obj->pos.y = obj->field_0x10[3][1];
        obj->pos.z = obj->field_0x10[3][2];
        Matrix2AxisAngle(obj->field_0x10, obj->ang);
        obj->setRno(1, 1, 0, 0);
    }
    obj->partsWorldCalc();
}

static void Spear_Throw(cObjSpear* obj)
{
    OBJ1B_WORK* wk = &obj->wk;
    Vec d;
    Vec hit;

    switch (obj->r_no[2]) {
    case 0:
        wk->time = 0;
        wk->life = 60;
        obj->r_no[2]++;
    case 1:
        if (wk->time) {
            wk->time--;
        } else {
            wk->time = 4;
            if (wk->fly_se_bank != 0xFF && wk->fly_se_no != 0xFF) {
                SndCall(wk->fly_se_bank, wk->fly_se_no, &obj->pos, wk->fly_se_id, 0, NULL);
            }
        }
        if (wk->life == 0) {
            obj->r_no[0] = 1;
            obj->r_no[1] = 2;
            obj->r_no[2] = 0;
            obj->r_no[3] = 0;
            return;
        }
        wk->life--;
        break;
    }
    wk->throw_speed.y -= 15.0f;
    PSVECAdd(&obj->pos, &wk->throw_speed, &obj->pos);
    if (EatMgr.hitCheck(obj->old_pos, obj->pos, &hit, NULL, 0, 0)) {
        obj->pos = hit;
        SndCall(6, 1, &obj->pos, 0, 0, NULL);
        obj->setRno(1, 1, 0, 0);
        return;
    }
    PSVECSubtract(&obj->pos, &obj->old_pos, &d);
    obj->ang.x = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
    obj->ang.y = Vu0Atan2f(d.x, d.z);
    obj->ang.z = 0.0f;
    RotMatrix(obj->field_0x10, obj->ang);
    TransMatrix(obj->field_0x10, obj->pos);
    obj->partsWorldCalc();

    Vec pos;
    float water;
    if (GetWaterHeight(obj->pos, &water)) {
        if (obj->pos.y > water - 3000.0f) {
            if (Spear_HitCk(obj)) {
                return;
            }
        }
        if (water < obj->old_pos.y && obj->pos.y < water) {
            pos = obj->pos;
            pos.y = water;
            EstSet(NULL, -1, &pos, NULL, 0xF, 0x13, 0, 0, NULL, NULL);
            SndCall(6, 0, &pos, 0, 0, NULL);
        }
    } else {
        Spear_HitCk(obj);
    }
}

/* Does it hit somebody? Then it stays in him. */
static int Spear_HitCk(cObjSpear* obj)
{
    OBJ1B_WORK* wk = &obj->wk;
    tagTARGET_WK target;
    Vec hit;
    Vec normal;

    u32 attr;
    if (GetWepTargetList2(&obj->old_pos, &obj->pos, &target, 1, &hit, &normal, attr, 0x15, 0)) {
        cEm* em = target.em;
        YARARE_INFO* yarare = target.yarare;
        em->dmg_info.set(0, 10, 0x15, em->old_pos, yarare->field_0x30, yarare);
        int parts_no = 0;
        if (yarare->field_0x2c & 0x4000) {
            Mtx mat;
            Vec dir;
            parts_no = yarare->field_0x2e ? yarare->field_0x2e - 1 : 0;
            cParts* parts = em->getPartsPtr(parts_no);
            EspMTXInverse(&parts->field_0x10, &mat);
            PSMTXMultVec(mat, &yarare->field_0x10, &obj->pos);
            VECNormalize(&obj->pos, &dir);
            PSVECScale(&dir, &dir, -50.0f);
            PSVECAdd(&obj->pos, &dir, &obj->pos);
            float dist = SQRTF(obj->pos.x * obj->pos.x + obj->pos.z * obj->pos.z);
            obj->ang.x = -Vu0Atan2f(-obj->pos.y, dist);
            obj->ang.y = Vu0Atan2f(-obj->pos.x, -obj->pos.z);
            obj->ang.z = 0.0f;
        } else {
            obj->pos.x = 0.0f;
            obj->pos.y = 0.0f;
            obj->pos.z = 0.0f;
            obj->ang.x = 0.0f;
            obj->ang.y = 0.0f;
            obj->ang.z = 0.0f;
        }
        obj->sca.x = 1.5f;
        obj->sca.y = 1.5f;
        obj->sca.z = 1.5f;
        obj->setParent(em, parts_no, 0);
        Spear_Parent(obj);
        if (em->id == 0x2F) {
            ESPSEQ_CONTROL control;
            Vec speed;
            PSVECSubtract(&em->pos, &em->old_pos, &speed);
            memset(&control, 0, sizeof(control));
            control.add = 1;
            control.speed = speed;
            EstSet(obj, -1, NULL, NULL, 0x27, 0, 0, 0, obj, &control);
            EstSet(obj, -1, NULL, NULL, 0x27, 5, 0, 0, obj, NULL);
            SndCall(8, 4, &obj->old_pos, em->id, 0, NULL);
            wk->blood_time = 600;
        }
        wk->fall_time = 1800;
        return 1;
    }
    return 0;
}

void cObjSpear::setParent(cEm* em, u32 parts_no, u32 scale)
{
    OBJ1B_WORK* w = &wk;

    w->em = em;
    w->parts_no = parts_no;
    if (scale) {
        wk.flag |= 1;
    } else {
        w->flag &= ~1;
    }
    r_no[0] = 1;
    r_no[1] = 3;
    r_no[2] = 0;
    r_no[3] = 0;
}

/* The direction of a vector on the ground. */
inline float GetDirY(tagVec* v)
{
    float ret = 0.0f;
    if (v->x == ret && v->z == ret) {
        return ret;
    }
    return Vu0Atan2f(v->x, v->z);
}

void cObjSpear::setFall(u8 type, tagVec* speed)
{
    OBJ1B_WORK* w = &wk;
    Mtx mat;
    Vec v;

    motion.data = NULL;
    for (u32 i = 0; i < 3; i++) {
        if (speed) {
            switch (i) {
            case 0:
            default:
                w->speed[i].x = speed->x;
                w->speed[i].y = speed->y;
                w->speed[i].z = speed->z;
                break;
            case 1:
                PSMTXRotRad(mat, 'y', GetDirY(speed) + PI / 2);
                PSMTXMultVec(mat, speed, &v);
                w->speed[i].x = v.x;
                w->speed[i].y = v.y;
                w->speed[i].z = v.z;
            case 2:
                PSMTXRotRad(mat, 'y', GetDirY(speed) - PI / 2);
                PSMTXMultVec(mat, speed, &v);
                w->speed[i].x = v.x;
                w->speed[i].y = v.y;
                w->speed[i].z = v.z;
                break;
            }
        } else {
            w->speed[i].x = fRand1_1() * 10.0f;
            w->speed[i].y = fRand1_1() * 10.0f + 50.0f;
            w->speed[i].z = fRand1_1() * 10.0f;
            break;
        }
    }
    w->type = type;
    w->em = NULL;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    Matrix2AxisAngle(field_0x10, ang);
    r_no[0] = 1;
    r_no[1] = 4;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjSpear::setThrow(tagVec* speed)
{
    OBJ1B_WORK* w = &wk;
    Vec v;

    if (speed) {
        w->throw_speed.x = speed->x;
        w->throw_speed.y = speed->y;
        w->throw_speed.z = speed->z;
    } else {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1000.0f;
        PSMTXMultVecSR(field_0x10, &v, &w->throw_speed);
    }
    ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
    ang.y = Vu0Atan2f(w->throw_speed.x, w->throw_speed.z);
    ang.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    old_pos = pos;
    RotMatrix(field_0x10, ang);
    TransMatrix(field_0x10, pos);
    w->em = NULL;
    r_no[0] = 1;
    r_no[1] = 5;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjSpear::setLost()
{
    r_no[0] = 1;
    r_no[1] = 2;
    r_no[2] = 0;
    r_no[3] = 0;
}
