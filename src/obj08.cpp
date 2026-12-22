#include "obj08.h"
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "em_atck.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "sub.h"
#include "vu0math.h"

static void Obj08_Speed(cObj08* obj);
static int Obj08_HitSat(cObj08* obj);
static int Obj08_AtkEm(cObj08* obj);
static int Obj08_AtkPl(cObj08* obj);
static void Obj08_HitEst(cObj08* obj, cEm* em, tagVec* from, YARARE_INFO* yarare);

/* The space it went through since the last frame. */
static Vec Obj08_box[8] = {
    { -500.0f, -500.0f, 0.0f },
    { 500.0f, -500.0f, 0.0f },
    { -500.0f, -500.0f, 500.0f },
    { 500.0f, -500.0f, 500.0f },
    { -500.0f, 500.0f, 0.0f },
    { 500.0f, 500.0f, 0.0f },
    { -500.0f, 500.0f, 500.0f },
    { 500.0f, 500.0f, 500.0f },
};

cObj* SetObj08(cEm* em, u32 model, u32 tpl, tagVec* pos, tagVec* ang, u32 type, ATK_INFO* atk)
{
    cObj08* obj = (cObj08*)ObjMgr.create(8);

    if (obj == NULL) {
        return NULL;
    }
    obj->id = 8;
    OBJ08_WORK* wk = &obj->wk;
    if (model == 0) {
        u32* data = pG->field_0x50;
        u32 dmy_model = data[8];
        u32 dmy_tpl = data[9];
        if (!obj->modelInit(dmy_model + (u32)data, dmy_tpl + (u32)data)) {
            ObjMgr.destroy(obj);
            return NULL;
        }
        obj->be_flag &= ~2;
    } else {
        if (!obj->modelInit(model, tpl)) {
            ObjMgr.destroy(obj);
            return NULL;
        }
    }
    obj->atari_info.off();
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 4);
    wk->em = em;
    obj->pos = *pos;
    obj->old_pos = *pos;
    obj->ang = *ang;
    wk->speed.x = 0.0f;
    wk->speed.y = 0.0f;
    wk->speed.z = 0.0f;
    wk->gravity = 0.0f;
    wk->size = 500.0f;
    wk->time = -1;
    wk->flag = 0;
    wk->se_type = 0xFFFF;
    wk->se_no = 0xFFFF;
    wk->est_parent = 0;
    if (type & 0x80000000) {
        wk->flag |= 0x10;
    }
    if (type & 0x40000000) {
        wk->flag |= 0x20;
    }
    wk->weapon = type & 0xFFFF;
    wk->atk = atk;
    return obj;
}

void SetObj08Spd(cObj* obj, tagVec* speed, float gravity, float size, int time)
{
    if (obj && obj->isAlive() && obj->id == 8) {
        OBJ08_WORK* wk = &((cObj08*)obj)->wk;
        wk->speed = *speed;
        wk->gravity = gravity;
        wk->size = size;
        wk->time = time;
        if (wk->size < 1.0f) {
            wk->size = 1.0f;
        }
    }
}

void SetObj08Est(cObj* obj, u32 fly, u32 fly_no, u32 wall, u32 wall_no, u32 floor, u32 floor_no, u32 hit, u32 hit_no,
                 u8 parent)
{
    if (obj && obj->isAlive() && obj->id == 8) {
        OBJ08_WORK* wk = &((cObj08*)obj)->wk;
        wk->est_fly = fly;
        wk->est_wall = wall;
        wk->est_floor = floor;
        wk->est_hit = hit;
        wk->est_fly_no = fly_no;
        wk->est_wall_no = wall_no;
        wk->est_floor_no = floor_no;
        wk->est_hit_no = hit_no;
        wk->est_parent = parent;
    }
}

void SetObj08Se(cObj* obj, u16 type, u16 no)
{
    if (obj && obj->isAlive() && obj->id == 8) {
        OBJ08_WORK* wk = &((cObj08*)obj)->wk;
        wk->se_type = type;
        wk->se_no = no;
    }
}

void cObj08::move()
{
    OBJ08_WORK* w = &wk;

    if (w->time == 0) {
        if (w->est_wall && w->est_wall_no) {
            EstSet(NULL, -1, &pos, &ang, w->est_wall, w->est_wall_no, 0, 0, NULL, NULL);
        }
        ObjMgr.destroy(this);
        return;
    }
    w->time--;
    if (w->flag & 1) {
        MotionSetCore(this, &motion, w->motion, NULL, 0, w->motion_flag, 0);
        w->flag &= ~1;
        w->flag |= 2;
    }
    if (w->flag & 2) {
        MotionMove(this, NULL);
    }
    Obj08_Speed(this);
    Obj08_AtkEm(this);
    Obj08_AtkPl(this);
    if (Obj08_HitSat(this)) {
        return;
    }
    if (w->flag & 8) {
        PSVECAdd(&ang, &w->ang_speed, &ang);
        ang.x = LIMIT_ANGLE(ang.x);
        ang.y = LIMIT_ANGLE(ang.y);
        ang.z = LIMIT_ANGLE(ang.z);
    }
    RotMatrix(field_0x10, ang);
    TransMatrix(field_0x10, pos);
    ScaleMatrix(field_0x10, sca);
    partsMatCalc();
    partsWorldCalc();
}

static void Obj08_Speed(cObj08* obj)
{
    OBJ08_WORK* wk = &obj->wk;

    wk->speed.y -= wk->gravity;
    PSVECAdd(&obj->pos, &wk->speed, &obj->pos);
}

static int Obj08_HitSat(cObj08* obj)
{
    OBJ08_WORK* wk = &obj->wk;
    Vec hit_pos;
    Vec normal;
    Vec ang;

    if (EatMgr.hitCheck(obj->old_pos, obj->pos, &hit_pos, &normal, 0, 0x4000)) {
        if (wk->se_type != 0xFFFF) {
            u8 em_id = 0;
            if (wk->em) {
                em_id = wk->em->id;
            }
            SndCall(wk->se_type, wk->se_no, &obj->pos, em_id, 0, NULL);
        }
        if (normal.y > 0.7f) {
            if (wk->est_floor && wk->est_floor_no) {
                ang.x = 0.0f;
                ang.y = obj->ang.y;
                ang.z = 0.0f;
                hit_pos.y += 10.0f;
                EstSet(NULL, -1, &hit_pos, &ang, wk->est_floor, wk->est_floor_no, 0, 0, NULL, NULL);
            }
        } else {
            if (wk->est_wall && wk->est_wall_no) {
                float length = SQRTF(normal.x * normal.x + normal.z * normal.z);
                ang.x = -Vu0Atan2f(-normal.y, length);
                ang.y = Vu0Atan2f(-normal.x, -normal.z);
                ang.z = 0.0f;
                EstSet(NULL, -1, &hit_pos, &ang, wk->est_wall, wk->est_wall_no, 0, 0, NULL, NULL);
            }
        }
        ObjMgr.destroy(obj);
        return 1;
    }
    return 0;
}

static int Obj08_AtkEm(cObj08* obj)
{
    OBJ08_WORK* wk = &obj->wk;
    Vec box[8];
    tagTARGET_WK target[10];
    Vec ang;
    Vec dir;

    if (!(wk->flag & 0x10)) {
        return 0;
    }
    if (wk->weapon == 0) {
        return 0;
    }
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    float length = GetDistance3(&obj->pos, &obj->old_pos);
    if (length < 1.0f) {
        length = wk->size;
    } else {
        PSVECSubtract(&obj->pos, &obj->old_pos, &dir);
        ang.x = -Vu0Atan2f(dir.y, length);
        ang.y = Vu0Atan2f(dir.x, dir.z);
    }
    if (length < wk->size) {
        length = wk->size;
    }
    Obj08_box[0].x = -wk->size;
    Obj08_box[1].x = wk->size;
    Obj08_box[2].x = -wk->size;
    Obj08_box[3].x = wk->size;
    Obj08_box[4].x = -wk->size;
    Obj08_box[5].x = wk->size;
    Obj08_box[6].x = -wk->size;
    Obj08_box[7].x = wk->size;
    Obj08_box[0].y = -wk->size;
    Obj08_box[1].y = -wk->size;
    Obj08_box[2].y = -wk->size;
    Obj08_box[3].y = -wk->size;
    Obj08_box[4].y = wk->size;
    Obj08_box[5].y = wk->size;
    Obj08_box[6].y = wk->size;
    Obj08_box[7].y = wk->size;
    Obj08_box[2].z = length;
    Obj08_box[3].z = length;
    Obj08_box[6].z = length;
    Obj08_box[7].z = length;
    BoxWorldCalc(Obj08_box, box, &obj->old_pos, &ang);
    u32 num = GetWepTargetList(box, &obj->pos, target, 3, wk->weapon);
    if (num == 0) {
        return 0;
    }
    for (u32 i = 0; i < num; i++) {
        cEm* em = target[i].em;
        YARARE_INFO* yarare = target[i].yarare;
        em->dmg_info.set(0, 10, wk->weapon, obj->pos, yarare->field_0x30, yarare);
        if (wk->est_hit && wk->est_hit_no) {
            Obj08_HitEst(obj, pPL, &obj->old_pos, yarare);
        }
    }
    wk->flag &= ~0x10;
    return 1;
}

static int Obj08_AtkPl(cObj08* obj)
{
    OBJ08_WORK* wk = &obj->wk;

    if (wk->em == NULL) {
        return 0;
    }
    if (wk->atk == NULL) {
        return 0;
    }
    if (wk->flag & 0x20) {
        tagVec* from = &obj->old_pos;
        u32 hit = EmAtkHitCk(wk->atk, &obj->pos, from, 0);
        if (hit == 0) {
            return 0;
        }
        if (wk->est_hit && wk->est_hit_no) {
            if (hit & 1) {
                Obj08_HitEst(obj, pPL, from, (YARARE_INFO*)pPL->field_0x3e0);
            }
            if (hit & 2) {
                if (pSUB) {
                    Obj08_HitEst(obj, pSUB, &obj->old_pos, (YARARE_INFO*)pSUB->field_0x3e0);
                }
            }
        } else {
            if (wk->se_type != 0xFFFF) {
                u8 em_id = 0;
                if (wk->em) {
                    em_id = wk->em->id;
                }
                SndCall(wk->se_type, wk->se_no, &obj->pos, em_id, 0, NULL);
            }
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        }
        wk->flag &= ~0x20;
        return 1;
    }
    return 0;
}

static void Obj08_HitEst(cObj08* obj, cEm* em, tagVec* from, YARARE_INFO* yarare)
{
    OBJ08_WORK* wk = &obj->wk;
    Mtx mat;
    Vec center;
    Vec pos;
    Vec ang;

    if (wk->se_type != 0xFFFF) {
        u8 em_id = 0;
        if (wk->em) {
            em_id = wk->em->id;
        }
        SndCall(wk->se_type, wk->se_no, &obj->pos, em_id, 0, NULL);
    }
    if (wk->est_parent) {
        EstSet(em, -1, NULL, NULL, wk->est_hit, wk->est_hit_no, 0, 0, em, NULL);
        return;
    }
    if (yarare->field_0x2e) {
        center = em->getPartsPtr(yarare->field_0x2e - 1)->world;
    } else {
        center = em->pos;
    }
    float height = from->y - center.y;
    if (height > yarare->field_0x24 * 0.7f) {
        height = yarare->field_0x24 * 0.7f;
    }
    if (height < -(yarare->field_0x24 * 0.7f)) {
        height = -(yarare->field_0x24 * 0.7f);
    }
    ang.x = 0.0f;
    ang.y = GetXZAngle(&center, (Vec*)from);
    ang.z = 0.0f;
    RotMatrix(mat, ang);
    TransMatrix(mat, center);
    pos.x = 0.0f;
    pos.y = height;
    pos.z = yarare->field_0x20 * 0.5f;
    PSMTXMultVec(mat, &pos, &pos);
    EstSet(NULL, -1, &pos, &ang, wk->est_hit, wk->est_hit_no, 0, 0, NULL, NULL);
}
