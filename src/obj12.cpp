#include "obj12.h"
#include "atari.h"
#include "em.h"
#include "em_atck.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

#define PI 3.1415927f

/* A corner of the triangle that falls. */
struct OBJ12_POINT {
    Vec pos;               /* 0x00 */
    Vec old_pos;           /* 0x10 */
    Vec speed;             /* 0x20 */
    float length;          /* 0x30: to the next point */
    u32 hit;               /* 0x34 */
};

static ATK_INFO Obj12_atk = { 300.0f, 8, 400, 0, 10 };

void cObj12::move()
{
    OBJ12_WORK* w = &wk;

    w->motion_end = 0;
    if (motion.data) {
        w->motion_end = MotionMove(this, NULL);
    }
    if (!(w->flag & 0x106)) {
        RotMatrix(field_0x50, ang);
        TransMatrix(field_0x50, pos);
        ScaleMatrix(field_0x50, sca);
        PSMTXCopy(field_0x50, field_0x10);
    }
    if (w->oya && !w->oya->isAlive()) {
        ObjMgr.destroy(this);
        return;
    }
    if (w->oya && w->oya->parts) {
        Mtx mat;
        Vec x;
        Vec y;
        Vec z;
        cParts* parts = w->oya->getPartsPtr(w->parts_no);
        PSMTXConcat(parts->field_0x10, field_0x10, mat);
        if (!(w->flag & 0x80)) {
            MtxNormalizeXYZ(mat, x, y, z);
        }
        if (w->ratio < 1.0f) {
            w->ratio += w->ratio_add;
            if (w->ratio >= 1.0f) {
                w->ratio = 1.0f;
                w->flag &= ~8;
            }
        }
        if (w->flag & 8) {
            Vec pos;
            Quaternion q1;
            Quaternion q2;
            Quaternion q;
            pos.x = mat[3][0] * w->ratio + (1.0f - w->ratio) * w->mat[3][0];
            pos.y = mat[3][1] * w->ratio + (1.0f - w->ratio) * w->mat[3][1];
            pos.z = mat[3][2] * w->ratio + (1.0f - w->ratio) * w->mat[3][2];
            C_QUATMtx(&q1, mat);
            C_QUATMtx(&q2, w->mat);
            C_QUATSlerp(&q1, &q2, &q, w->ratio);
            PSMTXQuat(field_0x10, &q);
            TransMatrix(field_0x10, pos);
            PSMTXCopy(field_0x10, w->mat);
        } else {
            PSMTXCopy(mat, field_0x10);
        }
    }
    if (w->oya && (w->oya->light_info.flag & 2)) {
        light_info.flag &= ~0x10;
        light_info.flag |= 0x02;
    }
    throwMove();
    fallMove();
    if (!isAlive()) {
        return;
    }
    if (!(w->flag & 2) && !(w->flag & 4)) {
        partsMatCalc();
    }
    partsWorldCalc();
    chainMove();
    if (w->oya) {
        field_0x188 = w->oya->field_0x188;
        field_0x18c = w->oya->field_0x18c;
        if (w->oya->be_flag & 2) {
            be_flag |= 2;
        } else {
            be_flag &= ~2;
        }
    }
    if ((pG->room_no == 0x30F || pG->room_no == 0x334) && (w->flag & 4)) {
        ObjMgr.destroy(this);
        return;
    }
    if (w->flag & 0x200) {
        if (w->time) {
            w->time--;
        } else {
            field_0x188 -= 0.1f;
            if (field_0x188 < 0.0f) {
                field_0x188 = 0.0f;
                be_flag &= ~2;
                ObjMgr.destroy(this);
            }
        }
    }
}

cObj12* SetObj12(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObj12* obj = (cObj12*)ObjMgr.createBack(0x12);
    OBJ12_WORK* wk = &obj->wk;

    if (obj) {
        if (obj->modelInit(model, tpl)) {
            obj->atari_info.off();
            obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 500.0f, 500.0f }, 2);
            obj->pos = *pos;
            obj->old_pos = *pos;
            obj->ang = *ang;
            wk->oya = NULL;
            wk->parts_no = 0;
            wk->ratio = 1.0f;
            wk->ratio_add = 0.0f;
            wk->motion_end = 0;
            wk->time = 0;
            return obj;
        }
        ObjMgr.destroy(obj);
    }
    return NULL;
}

void cObj12::setParent(cEm* em, u32 parts_no, u32 scale)
{
    OBJ12_WORK* w = &wk;

    w->oya = em;
    w->parts_no = parts_no;
    w->flag &= ~8;
    w->flag &= ~1;
    w->flag &= ~2;
    if (scale) {
        w->flag |= 0x80;
    } else {
        w->flag &= ~0x80;
    }
}

/* Nothing is left of it. */
void cObj12::chainMove()
{
    Mtx mat;
    Vec x;
    Vec y;
    Vec z;
}

void cObj12::setFall(tagVec* speed, u8 type)
{
    OBJ12_WORK* w = &wk;

    w->flag |= 4;
    w->oya = NULL;
    for (u32 i = 0; i < 3; i++) {
        if (speed) {
            if (i == 0) {
                w->speed[i].x = (s16)((speed->x * 0.5f + fRand0_1() * speed->x) * 10.0f);
                w->speed[i].y = (s16)((speed->y * 0.5f + fRand0_1() * speed->y) * 10.0f);
                w->speed[i].z = (s16)((speed->z * 0.5f + fRand0_1() * speed->z) * 10.0f);
            } else {
                w->speed[i].x = (s16)((speed->x * 0.5f + fRand0_1() * speed->x * 2.0f) * 10.0f);
                w->speed[i].y = (s16)((speed->y * 0.5f + fRand0_1() * speed->y * 2.0f) * 10.0f);
                w->speed[i].z = (s16)((speed->z * 0.5f + fRand0_1() * speed->z * 2.0f) * 10.0f);
            }
        } else {
            w->speed[i].x = (s16)(fRand1_1() * 100.0f);
            w->speed[i].y = (s16)(fRand1_1() * 100.0f) + 500;
            w->speed[i].z = (s16)(fRand1_1() * 100.0f);
        }
    }
    w->se_bank = 0xFF;
    w->se_no = 0xFF;
    w->se_id = 0;
    w->se_done = 0;
    w->type = type;
    w->time = 90;
    w->flag |= 0x200;
}

void cObj12::setFallSe(u8 bank, u8 no, u8 id)
{
    OBJ12_WORK* w = &wk;

    w->se_bank = bank;
    w->se_no = no;
    w->se_id = id;
    w->se_done = 0;
}

void cObj12::fallMove()
{
    OBJ12_WORK* w = &wk;
    Vec base[5][3] = {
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
        {
            { 140.0f, -140.0f, 0.0f },
            { -140.0f, -140.0f, 0.0f },
            { 0.0f, 200.0f, 0.0f },
        },
    };
    OBJ12_POINT point[3];
    OBJ12_POINT* p;
    OBJ12_POINT* next;
    Vec x;
    Vec y;
    Vec z;
    Vec d;
    u32 i;
    u32 j;
    float length;

    if (!(w->flag & 4)) {
        return;
    }
    float ground = EatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0) + 50.0f;
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.x = w->speed[i].x * 0.1f;
        p->speed.y = w->speed[i].y * 0.1f;
        p->speed.z = w->speed[i].z * 0.1f;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        PSMTXMultVec(field_0x10, &base[w->type][i], &p->pos);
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
        if (p->hit) {
            if (w->se_done == 0 && p->speed.y < -50.0f) {
                w->se_done = 1;
                if (w->se_bank != 0xFF) {
                    SndCall(w->se_bank, w->se_no, &pos, w->se_id, 0, NULL);
                }
            }
            switch (w->type) {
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
        w->speed[i].x = (s16)(p->speed.x * 10.0f);
        w->speed[i].y = (s16)(p->speed.y * 10.0f);
        w->speed[i].z = (s16)(p->speed.z * 10.0f);
    }

    switch (w->type) {
    default:
        PSVECSubtract(&point[0].pos, &point[1].pos, &z);
        PSVECSubtract(&point[2].pos, &point[1].pos, &x);
        PSVECCrossProduct(&z, &x, &y);
        PSVECCrossProduct(&y, &z, &x);
        VECNormalize(&x, &x);
        VECNormalize(&y, &y);
        VECNormalize(&z, &z);
        break;
    case 4:
        PSVECSubtract(&point[0].pos, &point[1].pos, &x);
        PSVECSubtract(&point[2].pos, &point[1].pos, &y);
        PSVECCrossProduct(&x, &y, &z);
        PSVECCrossProduct(&z, &x, &y);
        VECNormalize(&x, &x);
        VECNormalize(&y, &y);
        VECNormalize(&z, &z);
        break;
    }
    field_0x10[0][0] = x.x;
    field_0x10[0][1] = x.y;
    field_0x10[0][2] = x.z;
    field_0x10[1][0] = y.x;
    field_0x10[1][1] = y.y;
    field_0x10[1][2] = y.z;
    field_0x10[2][0] = z.x;
    field_0x10[2][1] = z.y;
    field_0x10[2][2] = z.z;
    PSVECScale(&base[w->type][0], &d, -1.0f);
    TransMatrix(field_0x10, point[0].pos);
    PSMTXMultVec(field_0x10, &d, &d);
    TransMatrix(field_0x10, d);
    pos = d;
    length = point[0].speed.x * point[0].speed.x + point[0].speed.y * point[0].speed.y + point[0].speed.z * point[0].speed.z +
             point[1].speed.x * point[1].speed.x + point[1].speed.y * point[1].speed.y + point[1].speed.z * point[1].speed.z +
             point[2].speed.x * point[2].speed.x + point[2].speed.y * point[2].speed.y + point[2].speed.z * point[2].speed.z;
    if (length < 25.0f) {
        pos.x = field_0x10[3][0];
        pos.y = field_0x10[3][1];
        pos.z = field_0x10[3][2];
        Matrix2AxisAngle(field_0x10, ang);
        w->flag &= ~4;
    }
}

void cObj12::throwMove()
{
    OBJ12_WORK* w = &wk;

    if (!(w->flag & 0x100)) {
        return;
    }
    Vec speed;
    w->speed[0].y -= 15;
    speed.x = w->speed[0].x;
    speed.y = w->speed[0].y;
    speed.z = w->speed[0].z;
    PSVECAdd(&pos, &speed, &pos);
    if (EatMgr.hitCheck(old_pos, pos, NULL, NULL, 0, 0)) {
        w->flag &= ~0x100;
        setFall(NULL, 0);
    } else if (EmAtkHitCk(&Obj12_atk, &pos, &old_pos, 1)) {
        u32* data = pG->field_0x50;
        u32 vib = data[7];
        VibSetData(vib + (u32)data, 7, 1);
        w->flag &= ~0x100;
        setFall(NULL, 0);
    }

    /* turns towards the ground */
    Mtx mat;
    Vec up;
    Vec dir;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    PSMTXRotRad(mat, 'y', ang.y);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(mat, &dir, &dir);
    if (dir.x == 0.0f) {
        dir.y = 0.0f;
    }
    VECNormalize(&dir, &dir);
    float rad = acosf(PSVECDotProduct(&up, &dir));
    if (rad > 0.01f && rad < PI - 0.01f) {
        PSVECCrossProduct(&up, &dir, &up);
        PSMTXRotAxisRad(mat, &up, PI / 5.0f);
        PSMTXConcat(mat, field_0x10, field_0x10);
    }
    TransMatrix(field_0x10, pos);
}

void cObj12::setBurn()
{
    for (cModelInfo* info = model_info; info; info = info->next_info) {
        info->color.r = 0x20;
        info->color.g = 0x20;
        info->color.b = 0x20;
    }
}
