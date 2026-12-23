/* What an enemy throws or lets fall. */
#include "obj01.h"
#include "atari.h"
#include "dmg.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "motion.h"
#include "new.h"
#include "pl_wep.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"
#include "wep_no.h"


static int Obj01_Fall(cObj01* obj);

static void (cObj01::*Obj01_move_tbl[])() = {
    &cObj01::move00,
    &cObj01::move01,
};

void cObj01::move()
{
    (this->*Obj01_move_tbl[r_no[0]])();
}

void cObj01::move00()
{
    OBJ01_WORK* w = &wk;
    Vec hit;
    Vec d;
    float water;

    if (w->time) {
        if (w->kind != 2) {
            w->time--;
        }
    } else {
        if (w->est.id != 0xFFFFFFFF && w->est.no != 0xFFFFFFFF) {
            switch (w->kind) {
            case 0:
                break;
            case 1:
                STA_ON(STATUS_FLAG_08);
                if (GetWaterHeight(pos, &water) && pos.y <= water) {
                    if (w->water_est.id != 0xFFFFFFFF && w->water_est.no != 0xFFFFFFFF) {
                        EstSet(NULL, -1, &pos, NULL, w->water_est.id, w->water_est.no, 0, 0, NULL, NULL);
                    }
                    AddWaterPower(pos, 1.0f);
                    SndCall(1, 0x17, &pos, 0, 0, NULL);
                } else {
                    if (w->est.id != 0xFFFFFFFF && w->est.no != 0xFFFFFFFF) {
                        EstSet(NULL, -1, &pos, NULL, w->est.id, w->est.no, 0, 0, NULL, NULL);
                    }
                    SndCall(1, 0x14, &pos, 0, 0, NULL);
                }
                PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 0, 6000.0f);
                STA_ON(STATUS_FLAG_22);
                pG->sound_pos = pos;
                pG->sound_kind = 1;
                break;
            case 2:
                STA_ON(STATUS_FLAG_08);
                if (w->est.id != 0xFFFFFFFF && w->est.no != 0xFFFFFFFF) {
                    EstSet(NULL, -1, &pos, NULL, w->est.id, w->est.no, 0, 0, NULL, NULL);
                }
                if (w->est2.id != 0xFFFFFFFF && w->est2.no != 0xFFFFFFFF) {
                    EstSet(NULL, -1, &pos, NULL, w->est2.id, w->est2.no, 0, 0, NULL, NULL);
                }
                SndCall(1, 0x15, &pos, 0, 0, NULL);
                SndCall(1, 0x16, &pos, 0, 0, NULL);
                if (w->kind == 2) {
                    dmgSet(DMG_TYPE_FIRE_4);
                } else {
                    dmgSet(DMG_TYPE_FIRE_5);
                }
                r_no[0] = 1;
                return;
            case 3:
                STA_ON(STATUS_FLAG_08);
                if (w->est.id != 0xFFFFFFFF && w->est.no != 0xFFFFFFFF) {
                    EstSet(NULL, -1, &pos, NULL, w->est.id, w->est.no, 0, 0, NULL, NULL);
                }
                if (w->est2.id != 0xFFFFFFFF && w->est2.no != 0xFFFFFFFF) {
                    EstSet(this, -1, NULL, NULL, w->est2.id, w->est2.no, 0, 0, this, NULL);
                }
                SndCall(6, 0, &pos, 0, 0, NULL);
                if (w->kind == 2) {
                    dmgSet(DMG_TYPE_FIRE_4);
                } else {
                    dmgSet(DMG_TYPE_FIRE_5);
                }
                r_no[0] = 1;
                return;
            }
            ObjMgr.destroy(this);
            return;
        }
        alpha -= 0.2f;
        if (alpha <= 0.0f) {
            ObjMgr.destroy(this);
        }
        return;
    }
    if (w->flag & 1) {
        MotionSetCore(this, &motion, w->mot, NULL, 0, w->mot_flag, 0);
        w->flag = (w->flag & ~1) | 2;
    }
    if (w->flag & 2) {
        MotionMove(this, NULL);
    }
    if (w->oya) {
        if (w->release_time && --w->release_time == 0) {
            cParts* parts = GetPartsAddr(w->oya->parts, 0);
            if (SatMgr.hitCheck(parts->world, pos, &hit, NULL, 0, 0)) {
                PSVECSubtract(&parts->world, &hit, &d);
                VECNormalize(&d, &d);
                PSVECScale(&d, &d, w->radius);
                PSVECAdd(&hit, &d, &d);
                pos = d;
                TransMatrix(mat, pos);
            }
            old_pos = pos;
            w->oya = NULL;
        }
    }
    if (w->oya == NULL && Obj01_Fall(this)) {
        ObjMgr.destroy(this);
        return;
    }
    if ((w->flag & 8) && w->oya == NULL) {
        cParts* parts = GetPartsAddr(this->parts, 0);
        if (parts) {
            PSVECAdd(&parts->ang, &w->rot, &parts->ang);
            parts->ang.x = LIMIT_ANGLE(parts->ang.x);
            parts->ang.y = LIMIT_ANGLE(parts->ang.y);
            parts->ang.z = LIMIT_ANGLE(parts->ang.z);
            RotMatrix(parts->local_mat, parts->ang);
            TransMatrix(parts->local_mat, parts->pos);
            ScaleMatrix(parts->local_mat, parts->sca);
        }
    }
    if (w->oya && !w->oya->isAlive()) {
        w->oya = NULL;
    }
    if (w->oya) {
        cParts* parts = w->oya->getPartsPtr(w->parts_no);
        RotMatrix(mat, w->ang);
        TransMatrix(mat, w->offset);
        ScaleMatrix(mat, sca);
        PSMTXMultVec(parts->mat, &w->offset, &pos);
        PSMTXConcat(parts->mat, mat, mat);
        TransMatrix(mat, pos);
        alpha = w->oya->alpha;
        alpha2 = w->oya->alpha2;
    } else {
        RotMatrix(local_mat, ang);
        TransMatrix(local_mat, pos);
        ScaleMatrix(local_mat, sca);
        PSMTXCopy(local_mat, mat);
        alpha = 1.0f;
        alpha2 = 1.0f;
    }
    partsMatCalc();
    partsWorldCalc();
}

/* Glass that keeps falling after a fire bottle */
void cObj01::move01()
{
    if (++r_no[2] > 30) {
        r_no[2] = 0;
        SndCall(1, 0x16, &pos, 0, 0, NULL);
        if (++r_no[3] > 5) {
            ObjMgr.destroy(this);
        }
    }
}

void cObj01::dmgSet(u32 type)
{
    switch (type) {
    case DMG_TYPE_8:
        DmgMgr.set(DMG_TYPE_2, 2, &pos, 3000.0f, 3000.0f);
        DmgMgr.set(DMG_TYPE_8, 2, &pos, 15000.0f, 3000.0f);
        break;
    case DMG_TYPE_FIRE_4:
        DmgMgr.set((DMG_TYPE)type, 90, &pos, 1500.0f, 3000.0f);
        break;
    case DMG_TYPE_FIRE_5:
        DmgMgr.set((DMG_TYPE)type, 90, &pos, 1500.0f, 3000.0f);
        break;
    }
}

/* Returns 1 when the thing has to go away. */
static int Obj01_Fall(cObj01* obj)
{
    OBJ01_WORK* wk = &obj->wk;
    Vec reflect;
    Vec normal;
    float water;

    wk->speed.y -= wk->gravity;
    PSVECAdd(&obj->pos, &wk->speed, &obj->pos);
    if (!(wk->flag & 4)) {
        return 0;
    }
    if (GetWaterHeight(obj->pos, &water) && obj->pos.y <= water) {
        obj->pos.y = water;
        if (!(wk->state & 8)) {
            if (wk->fall_est.id != 0xFFFFFFFF && wk->fall_est.no != 0xFFFFFFFF) {
                EstSet(NULL, -1, &obj->pos, NULL, wk->fall_est.id, wk->fall_est.no, 0, 0, NULL, NULL);
                switch (obj->type) {
                default:
                    SndCall(6, 0x64, &obj->pos, 0, 0, NULL);
                    break;
                case 1:
                    SndCall(2, 4, &obj->pos, 0, 0, NULL);
                    break;
                }
            }
            wk->state |= 8;
            AddWaterPower(obj->pos, 0.5f);
        }
        wk->time = 0;
        switch (wk->kind) {
        default:
            return 0;
        case 2:
        case 3:
            return 1;
        }
    }
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    EatMgr.adjust(&normal, &obj->old_pos, &obj->pos, wk->radius * 0.5f, 0x2001, 0);
    if (normal.x == 0.0f && normal.y == 0.0f && normal.z == 0.0f) {
        return 0;
    }
    float length = RootSumSquare3(&wk->speed);
    C_VECReflect(&wk->speed, &normal, &reflect);
    PSVECScale(&reflect, &wk->speed, length * 0.2f);
    PSVECScale(&wk->rot, &wk->rot, -0.8f);
    if (normal.y > 0.9f) {
        switch (wk->kind) {
        case 0:
            break;
        case 1:
            if (wk->speed.y > 50.0f && wk->se == 0) {
                wk->se = 3;
                SndCall(5, 6, &obj->pos, 0, 0, NULL);
            }
            break;
        case 2:
            obj->dmgSet(DMG_TYPE_FIRE_4);
            if (wk->est.id != 0xFFFFFFFF && wk->est.no != 0xFFFFFFFF) {
                EstSet(NULL, -1, &obj->pos, NULL, wk->est.id, wk->est.no, 0, 0, NULL, NULL);
            }
            if (wk->est2.id != 0xFFFFFFFF && wk->est2.no != 0xFFFFFFFF) {
                EstSet(NULL, -1, &obj->pos, NULL, wk->est2.id, wk->est2.no, 0, 0, NULL, NULL);
            }
            if (wk->kind == 3) {
                SndCall(6, 0, &obj->pos, 0, 0, NULL);
            } else {
                SndCall(1, 0x15, &obj->pos, 0, 0, NULL);
                SndCall(1, 0x16, &obj->pos, 0, 0, NULL);
            }
            obj->be_flag &= ~BE_TRANS;
            obj->r_no[0] = 1;
            return 0;
        case 3:
            obj->dmgSet(DMG_TYPE_FIRE_4);
            if (wk->est.id != 0xFFFFFFFF && wk->est.no != 0xFFFFFFFF) {
                EstSet(NULL, -1, &obj->pos, NULL, wk->est.id, wk->est.no, 0, 0, NULL, NULL);
            }
            if (wk->est2.id != 0xFFFFFFFF && wk->est2.no != 0xFFFFFFFF) {
                EstSet(obj, -1, NULL, NULL, wk->est2.id, wk->est2.no, 0, 0, obj, NULL);
            }
            if (wk->kind == 3) {
                SndCall(6, 0, &obj->pos, 0, 0, NULL);
            } else {
                SndCall(1, 0x15, &obj->pos, 0, 0, NULL);
                SndCall(1, 0x16, &obj->pos, 0, 0, NULL);
            }
            obj->be_flag &= ~BE_TRANS;
            obj->r_no[0] = 1;
            return 0;
        case 4:
            if (wk->se == 0) {
                wk->se = 1;
                SndCall(5, 5, &obj->pos, 0, 0, NULL);
            }
            break;
        }
    }
    return 0;
}

cObj* SetObj01(u32 model, u32 tpl, tagVec* pos, tagVec* ang, tagVec* speed, float gravity, float radius, int time, u32 flag)
{
    cObj01* obj = (cObj01*)ObjMgr.create(cObjMgr::ID_OBJ01);

    if (obj == NULL) {
        return NULL;
    }
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->atari_info.off();
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 4);
    obj->pos = *pos;
    obj->old_pos = *pos;
    obj->ang = *ang;
    OBJ01_WORK* wk = &obj->wk;
    wk->speed = *speed;
    wk->gravity = gravity;
    wk->radius = radius;
    wk->time = time;
    wk->oya = NULL;
    wk->est.id = 0xFFFFFFFF;
    wk->est.no = 0xFFFFFFFF;
    wk->est2.id = 0xFFFFFFFF;
    wk->est2.no = 0xFFFFFFFF;
    wk->fall_est.id = 0xFFFFFFFF;
    wk->fall_est.no = 0xFFFFFFFF;
    wk->water_est.id = 0xFFFFFFFF;
    wk->water_est.no = 0xFFFFFFFF;
    wk->kind = 0;
    wk->release_time = 0;
    wk->se = 0;
    if (flag & 1) {
        wk->flag |= 4;
    }
    if (flag & 2) {
        wk->flag |= 8;
        wk->rot.x = fRand0_1() * (PI / 16.0f) + PI / 32.0f;
        wk->rot.y = 0.0f;
        wk->rot.z = fRand0_1() * (PI / 32.0f) + PI / 32.0f;
        if (Rnd() & 1) {
            wk->rot.x = -wk->rot.x;
        }
        if (Rnd() & 1) {
            wk->rot.z = -wk->rot.z;
        }
    }
    if (flag & 4) {
        wk->flag |= 8;
        wk->rot.x = -(fRand0_1() * (PI / 64.0f) + PI / 16.0f);
        wk->rot.y = 0.0f;
        wk->rot.z = 0.0f;
    }
    if (flag & 0x10) {
        wk->flag |= 8;
        wk->rot.x = -(PI / 12.0f);
        wk->rot.y = 0.0f;
        wk->rot.z = 0.0f;
    }
    return obj;
}

void Obj01SetEst(cObj* obj, u32 id, u32 no, u32 kind, u32 id2, u32 no2, u32 id3, u32 no3, u32 water_id, u32 water_no)
{
    if (obj == NULL) {
        return;
    }
    OBJ01_WORK* wk = &((cObj01*)obj)->wk;
    wk->est.id = id;
    wk->est.no = no;
    wk->est2.id = id2;
    wk->est2.no = no2;
    wk->fall_est.id = id3;
    wk->fall_est.no = no3;
    wk->water_est.id = water_id;
    wk->water_est.no = water_no;
    wk->kind = kind;
}
