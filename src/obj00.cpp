#include "obj00.h"
#include "atari.h"
#include "em.h"
#include "global.h"
#include "motion.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "sub.h"
#include "vu0math.h"

#define MtxNormalizeXYZ(m, x, y, z)                                                \
    x.x = (m)[0][0];                                                            \
    x.y = (m)[0][1];                                                            \
    x.z = (m)[0][2];                                                            \
    y.x = (m)[1][0];                                                            \
    y.y = (m)[1][1];                                                            \
    y.z = (m)[1][2];                                                            \
    z.x = (m)[2][0];                                                            \
    z.y = (m)[2][1];                                                            \
    z.z = (m)[2][2];                                                            \
    if (x.x == 0.0f && x.y == 0.0f && x.z == 0.0f) {                            \
        x.x = 1.0f;                                                             \
    }                                                                           \
    VECNormalize(&x, &x);                                                       \
    if (y.x == 0.0f && y.y == 0.0f && y.z == 0.0f) {                            \
        y.y = 1.0f;                                                             \
    }                                                                           \
    VECNormalize(&y, &y);                                                       \
    if (z.x == 0.0f && z.y == 0.0f && z.z == 0.0f) {                            \
        z.z = 1.0f;                                                             \
    }                                                                           \
    VECNormalize(&z, &z);                                                       \
    (m)[0][0] = x.x;                                                            \
    (m)[0][1] = x.y;                                                            \
    (m)[0][2] = x.z;                                                            \
    (m)[1][0] = y.x;                                                            \
    (m)[1][1] = y.y;                                                            \
    (m)[1][2] = y.z;                                                            \
    (m)[2][0] = z.x;                                                            \
    (m)[2][1] = z.y;                                                            \
    (m)[2][2] = z.z;

/* A corner of the triangle that falls. */
struct OBJ00_POINT {
    Vec pos;               /* 0x00 */
    Vec old_pos;           /* 0x10 */
    Vec speed;             /* 0x20 */
    float length;          /* 0x30: to the next point */
    u32 hit;               /* 0x34 */
};

static void Obj00_Fall(cObj00* obj);
static void Obj00_ParentMove(cObj00* obj);

void cObj00::move()
{
    OBJ00_WORK* w = &wk;

    if (motion.data) {
        MotionMove(this, NULL);
    } else if (!(w->flag & 0x16)) {
        RotMatrix(field_0x50, ang);
        TransMatrix(field_0x50, pos);
        ScaleMatrix(field_0x50, sca);
        PSMTXCopy(field_0x50, field_0x10);
    }
    if (w->oya && !w->oya->isAlive()) {
        ObjMgr.destroy(this);
        return;
    }
    Obj00_ParentMove(this);
    Obj00_Fall(this);
    if (motion.data == NULL && !(w->flag & 0x16)) {
        partsMatCalc();
    }
    partsWorldCalc();
    atari_info.move();
    SatMgr.check(this, 0);
    if (w->flag & 0x20) {
        field_0x188 -= 0.1f;
        if (field_0x188 < 0.0f) {
            field_0x188 = 0.0f;
            be_flag &= ~2;
        }
    }
}

cObj* SetObj00(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObj00* obj = (cObj00*)ObjMgr.create(0);
    OBJ00_WORK* wk = &obj->wk;

    if (obj == NULL) {
        return NULL;
    }
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->atari_info.off();
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 0.0f }, 0x10);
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
    wk->oya = NULL;
    wk->parts_no = 0;
    wk->ratio = 1.0f;
    wk->ratio_speed = 0.0f;
    return obj;
}

void MotSetObj00(cObj* obj, u32 mot, u32 flag, u32 a3)
{
    OBJ00_WORK* wk = &((cObj00*)obj)->wk;

    if (obj == NULL) {
        return;
    }
    wk->mot = mot;
    wk->field_0x8 = a3;
    wk->mot_flag = flag;
    MotionSetCore(obj, &obj->motion, (void*)mot, (void*)a3, 0, wk->mot_flag, 0);
}

void OyaSetObj00(cObj* obj, cEm* oya, u32 parts_no)
{
    if (obj == NULL) {
        return;
    }
    OBJ00_WORK* wk = &((cObj00*)obj)->wk;
    wk->oya = oya;
    wk->parts_no = parts_no;
    wk->flag &= ~8;
    obj->motion.data = NULL;
}

/* Lets the model fall: three points around it that keep their distances. */
static void Obj00_Fall(cObj00* obj)
{
    OBJ00_WORK* wk = &obj->wk;
    Vec base[3] = {
        { 0.0f, 0.0f, 300.0f },
        { 0.0f, 0.0f, -300.0f },
        { 300.0f, 0.0f, 0.0f },
    };
    OBJ00_POINT point[3];
    OBJ00_POINT* p;
    OBJ00_POINT* next;
    Vec x;
    Vec y;
    Vec z;
    Vec d;
    u32 i;
    u32 j;

    if (!(wk->flag & 4)) {
        return;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.x = wk->speed[i][0] * 0.1f;
        p->speed.y = wk->speed[i][1] * 0.1f;
        p->speed.z = wk->speed[i][2] * 0.1f;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        PSMTXMultVec(obj->field_0x10, &base[i], &p->pos);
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
            float length = PSVECMag(&d);
            float move = (p->length - length) * 0.5f;
            PSVECScale(&d, &d, 1.0f / length * move);
            PSVECAdd(&next->pos, &d, &next->pos);
            PSVECSubtract(&p->pos, &d, &p->pos);
            if (p->pos.y < 30.0f) {
                p->pos.y = 30.0f;
                p->hit = 1;
            }
            if (next->pos.y < 30.0f) {
                next->pos.y = 30.0f;
                next->hit = 1;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        if (i == 2) {
            next = &point[0];
        } else {
            next = &point[i + 1];
        }
        if (p->hit) {
            p->speed.x *= 0.8f;
            p->speed.y *= -0.8f;
            p->speed.z *= 0.8f;
            if (wk->se_done == 0) {
                wk->se_done = 1;
                SndCall(wk->se_bank, wk->se_no, &obj->pos, wk->se_id, 0, NULL);
            }
        } else {
            PSVECSubtract(&p->pos, &p->old_pos, &p->speed);
        }
        PSVECScale(&p->speed, &p->speed, 0.999f);
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        wk->speed[i][0] = (s16)(p->speed.x * 10.0f);
        wk->speed[i][1] = (s16)(p->speed.y * 10.0f);
        wk->speed[i][2] = (s16)(p->speed.z * 10.0f);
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
    PSVECAdd(&point[0].pos, &point[1].pos, &d);
    PSVECScale(&d, &d, 0.5f);
    TransMatrix(obj->field_0x10, d);
    obj->pos = d;
}

static void Obj00_ParentMove(cObj00* obj)
{
    OBJ00_WORK* wk = &obj->wk;
    Mtx mat;
    Vec x;
    Vec y;
    Vec z;

    if (wk->oya == NULL || wk->oya->parts == NULL) {
        return;
    }
    cParts* parts = wk->oya->getPartsPtr(wk->parts_no);
    PSMTXCopy(parts->field_0x10, mat);
    MtxNormalizeXYZ(mat, x, y, z);
    PSMTXConcat(mat, obj->field_0x10, mat);
    if (wk->ratio < 1.0f) {
        wk->ratio += wk->ratio_speed;
        if (wk->ratio >= 1.0f) {
            wk->ratio = 1.0f;
            wk->flag &= ~8;
        }
    }
    if (wk->flag & 8) {
        Vec pos;
        Quaternion q1;
        Quaternion q2;
        Quaternion q;
        pos.x = mat[3][0] * wk->ratio + (1.0f - wk->ratio) * wk->mat[3][0];
        pos.y = mat[3][1] * wk->ratio + (1.0f - wk->ratio) * wk->mat[3][1];
        pos.z = mat[3][2] * wk->ratio + (1.0f - wk->ratio) * wk->mat[3][2];
        C_QUATMtx(&q1, mat);
        C_QUATMtx(&q2, wk->mat);
        C_QUATSlerp(&q1, &q2, &q, wk->ratio);
        PSMTXQuat(obj->field_0x10, &q);
        TransMatrix(obj->field_0x10, pos);
        PSMTXCopy(obj->field_0x10, wk->mat);
    } else {
        PSMTXCopy(mat, obj->field_0x10);
    }
    if (wk->oya && (wk->oya->light_info.field_0x78 & 2)) {
        obj->light_info.field_0x78 &= ~0x10;
        obj->light_info.field_0x78 |= 0x02;
    }
}

void cObj00::setScrAtari(float size)
{
    atari_info.init(0.0f, 0.0f, 0.0f, size, size, size * 0.8f, size, 1, 0x2000, 10);
    atari_info.offOba();
    atari_info.onSca();
}
