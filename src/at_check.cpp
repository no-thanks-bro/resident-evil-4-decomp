#include "at_check.h"
#include "atari.h"
#include "atari_info.h"
#include "em.h"
#include "eeregs.h"
#include "em_atck.h"
#include "math.h"
#include "motion.h"
#include "obj.h"
#include "player.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"

/* parts_no of the manager whose check is running */
extern s32 SEck;

static void yarareSet(YARARE_INFO* info, float x, float y, float z, float r, float h, short parts, u16 flag);
static int priorityCk(cModel* a, cModel* b);
static void modelHitCheck(cModel* a, cModel* b);
static int rectCrossCk(cModel* a, cModel* b);
static int rectSphereOut(cAtariInfo* rect, Vec* pos, float r);
inline float At_surface_point_rel(const tagVec* surface, const tagVec* normal, const tagVec* pos);

static void yarareSet(YARARE_INFO* info, float x, float y, float z, float r, float h, short parts, u16 flag)
{
    info->pos.x = x;
    info->pos.y = y;
    info->pos.z = z;
    info->r = r;
    info->h = h;
    info->parts_no = parts;
    info->flag = flag;
    info->next = NULL;
}

void YarareInit(cEm* em, float x, float y, float z, float r, float h, short parts, u16 flag)
{
    yarareSet(&em->yarare, x, y, z, r, h, parts, flag);
}

void YarareInitCube(cEm* em, float x, float y, float z, float w, float h, float d, short parts, u16 flag)
{
    yarareSet(&em->yarare, x, y, z, w, h, parts, flag);
    em->yarare.d = d;
    em->yarare.flag |= 8;
}

void YarareAdd(cEm* em, YARARE_INFO* info, float x, float y, float z, float r, float h, short parts, u16 flag)
{
    YARARE_INFO* p = &em->yarare;

    yarareSet(info, x, y, z, r, h, parts, flag);
    while (p->next) {
        if (p == info) {
            return;
        }
        p = p->next;
    }
    if (p != info) {
        p->next = info;
    }
}

void YarareAddCube(cEm* em, YARARE_INFO* info, float x, float y, float z, float w, float h, float d, short parts, u16 flag)
{
    YARARE_INFO* p = &em->yarare;

    yarareSet(info, x, y, z, w, h, parts, flag);
    info->d = d;
    info->flag |= 8;
    while (p->next) {
        p = p->next;
    }
    if (p->next != info) {
        p->next = info;
    }
}

/* A model against all the enemies and things */
void EmAtCheck(cModel* model)
{
    cEm* em;
    cObj* obj;

    if (!(model->atari_info.flag & 0x200) || model->atari_info.d == 0.0f) {
        model->atari_info.field_0x2a |= 1;
        return;
    }
    model->atari_info.getPos(model, model->atari_info.pos);

    for (em = EmMgr.getActiveWork(); em; em = EmMgr.getNext(em)) {
        if (!(em->atari_info.flag & 0x200)) {
            continue;
        }
        if (em->atari_info.d == 0.0f) {
            continue;
        }
        em->atari_info.getPos(em, em->atari_info.pos);
    }
    for (em = EmMgr.getActiveWork(); em; em = EmMgr.getNext(em)) {
        if (!(em->atari_info.flag & 0x200)) {
            continue;
        }
        if (em == model) {
            continue;
        }
        if (model == pSUB && em == pPL) {
            continue;
        }
        if (em->atari_info.d == 0.0f) {
            continue;
        }
        modelHitCheck(model, em);
    }
    for (em = EmMgr.getActiveWork(); em; em = EmMgr.getNext(em)) {
        if (!(em->atari_info.flag & 0x200)) {
            continue;
        }
        if (em->atari_info.d == 0.0f) {
            continue;
        }
        em->atari_info.old_pos = em->atari_info.pos;
    }

    for (obj = ObjMgr.getActiveWork(); obj; obj = ObjMgr.getNext(obj)) {
        if (!(obj->atari_info.flag & 0x200)) {
            continue;
        }
        if (obj->atari_info.d == 0.0f) {
            continue;
        }
        obj->atari_info.getPos(obj, obj->atari_info.pos);
    }
    for (obj = ObjMgr.getActiveWork(); obj; obj = ObjMgr.getNext(obj)) {
        if (!(obj->atari_info.flag & 0x200)) {
            continue;
        }
        if (obj == model) {
            continue;
        }
        if (obj->atari_info.d == 0.0f) {
            continue;
        }
        modelHitCheck(model, obj);
    }
    for (obj = ObjMgr.getActiveWork(); obj; obj = ObjMgr.getNext(obj)) {
        if (!(obj->atari_info.flag & 0x200)) {
            continue;
        }
        if (obj->atari_info.d == 0.0f) {
            continue;
        }
        obj->atari_info.old_pos = obj->atari_info.pos;
    }

    PartsWorldPosCalc(model);
    if (model->atari_info.field_0x2a & 1) {
        model->atari_info.old_pos = model->atari_info.pos;
    }
    model->atari_info.field_0x2a &= ~1;
}

/* a does not give way to b */
static int priorityCk(cModel* a, cModel* b)
{
    u32 pa;
    u32 pb;

    if (a->atari_info.flag & 0x10) {
        pa = 3;
    } else if (a->atari_info.flag & 0x8) {
        pa = 2;
    } else if (a->atari_info.flag & 0x4) {
        pa = 1;
    } else {
        pa = 0;
    }
    if (b->atari_info.flag & 0x10) {
        pb = 3;
    } else if (b->atari_info.flag & 0x8) {
        pb = 2;
    } else if (b->atari_info.flag & 0x4) {
        pb = 1;
    } else {
        pb = 0;
    }
    if (pa != 0 && pa >= pb) {
        return 1;
    }
    return 0;
}

static void modelHitCheck(cModel* a, cModel* b)
{
    if (priorityCk(a, b) == 1) {
        return;
    }
    if (a->atari_info.flag & 2) {
        if (b->atari_info.flag & 2) {
            At_em_rect_rect_ck(a, b);
        } else {
            At_em_sphere_rect_ck(b, a);
        }
    } else {
        if (b->atari_info.flag & 2) {
            At_em_sphere_rect_ck(a, b);
        } else {
            At_em_sphere_sphere_ck(a, b);
        }
    }
}

int At_em_rect_rect_ck(cModel* a, cModel* b)
{
    Vec ofs_a;
    Vec ofs_b;
    Vec old;
    float wa, da;
    float wb, db;

    int hit = rectCrossCk(a, b);
    if (hit) {
        old = a->pos;

        if (!(Get_ang_dir(a->ang.y) & 1)) {
            wa = a->atari_info.r;
            da = a->atari_info.d;
        } else {
            wa = a->atari_info.d;
            da = a->atari_info.r;
        }
        RotVector(&a->atari_info.ofs, &a->ang, &ofs_a);
        if (!(Get_ang_dir(b->ang.y) & 1)) {
            wb = b->atari_info.r;
            db = b->atari_info.d;
        } else {
            wb = b->atari_info.d;
            db = b->atari_info.r;
        }
        RotVector(&b->atari_info.ofs, &b->ang, &ofs_b);

        u8 pa = a->atari_info.flag & 0x1C;
        u8 pb = b->atari_info.flag & 0x1C;
        if (pa > pb || (pa == 0 && pb == 0)) {
            if (a->pos.x != a->old_pos.x) {
                if (a->pos.x + ofs_a.x < b->pos.x + ofs_b.x) {
                    b->pos.x = a->pos.x + ofs_a.x + wa + wb + 1.0f - ofs_b.x;
                } else {
                    b->pos.x = a->pos.x + ofs_a.x - wa - wb - 1.0f - ofs_b.x;
                }
            } else if (a->pos.z != a->old_pos.z) {
                if (a->pos.z + ofs_a.z > b->pos.z + ofs_b.z) {
                    b->pos.z = a->pos.z + ofs_b.z + da + db + 1.0f - ofs_b.z;
                } else {
                    b->pos.z = a->pos.z + ofs_b.z - da - db - 1.0f - ofs_b.z;
                }
            }
        } else if (pa != pb) {
            if (a->pos.x != a->old_pos.x) {
                if (a->pos.x + ofs_a.x > b->pos.x + ofs_b.x) {
                    a->pos.x = b->pos.x + ofs_b.x + wb + wa + 1.0f - ofs_a.x;
                } else {
                    a->pos.x = b->pos.x + ofs_b.x - wb - wa - 1.0f - ofs_a.x;
                }
            } else if (a->pos.z != a->old_pos.z) {
                if (a->pos.z + ofs_a.z > b->pos.z + ofs_b.z) {
                    a->pos.z = b->pos.z + ofs_b.z + db + da + 1.0f - ofs_a.z;
                } else {
                    a->pos.z = b->pos.z + ofs_b.z - db - da - 1.0f - ofs_a.z;
                }
            }
        }
        if (ABSF(a->pos.x - old.x) >= 1.0f || ABSF(a->pos.z - old.z) >= 1.0f) {
            hit = 1;
        } else {
            hit = 0;
        }
    }
    return hit;
}

/* Two boxes seen from above */
static int rectCrossCk(cModel* a, cModel* b)
{
    Vec v;
    Vec rect_a[4];
    Vec rect_b[4];
    cAtariInfo* info_a = &a->atari_info;
    cAtariInfo* info_b = &b->atari_info;
    float w;
    float d;
    float nw;
    float nd;

    w = info_a->r;
    d = info_a->d;
    nw = -w;
    nd = -d;
    v.x = w;
    v.y = 0.0f;
    v.z = d;
    PSVECAdd(&v, &a->atari_info.ofs, &v);
    RotVector(&v, &a->ang, &v);
    PSVECAdd(&v, &a->pos, &rect_a[0]);
    v.x = w;
    v.y = 0.0f;
    v.z = nd;
    PSVECAdd(&v, &a->atari_info.ofs, &v);
    RotVector(&v, &a->ang, &v);
    PSVECAdd(&v, &a->pos, &rect_a[1]);
    v.x = nw;
    v.y = 0.0f;
    v.z = nd;
    PSVECAdd(&v, &a->atari_info.ofs, &v);
    RotVector(&v, &a->ang, &v);
    PSVECAdd(&v, &a->pos, &rect_a[2]);
    v.x = nw;
    v.y = 0.0f;
    v.z = d;
    PSVECAdd(&v, &a->atari_info.ofs, &v);
    RotVector(&v, &a->ang, &v);
    PSVECAdd(&v, &a->pos, &rect_a[3]);

    w = info_b->r;
    d = info_b->d;
    nw = -w;
    nd = -d;
    v.x = w;
    v.y = 0.0f;
    v.z = d;
    PSVECAdd(&v, &b->atari_info.ofs, &v);
    RotVector(&v, &b->ang, &v);
    PSVECAdd(&v, &b->pos, &rect_b[0]);
    v.x = w;
    v.y = 0.0f;
    v.z = nd;
    PSVECAdd(&v, &b->atari_info.ofs, &v);
    RotVector(&v, &b->ang, &v);
    PSVECAdd(&v, &b->pos, &rect_b[1]);
    v.x = nw;
    v.y = 0.0f;
    v.z = nd;
    PSVECAdd(&v, &b->atari_info.ofs, &v);
    RotVector(&v, &b->ang, &v);
    PSVECAdd(&v, &b->pos, &rect_b[2]);
    v.x = nw;
    v.y = 0.0f;
    v.z = d;
    PSVECAdd(&v, &b->atari_info.ofs, &v);
    RotVector(&v, &b->ang, &v);
    PSVECAdd(&v, &b->pos, &rect_b[3]);

    int hit;
    if (ABSF(rect_a[0].y - rect_b[0].y) > info_a->h + info_b->h) {
        hit = 0;
    } else {
        hit = At_rect_rect_ck(rect_a, rect_b) != 0;
    }
    return hit;
}

int At_em_sphere_rect_ck(cModel* a, cModel* b)
{
    Vec pos_a = a->atari_info.pos;
    Vec pos_b = b->atari_info.pos;
    float ha = a->atari_info.h;
    float hb = b->atari_info.h;

    if (pos_a.y + ha < pos_b.y - hb) {
        return 0;
    }
    if (pos_a.y - ha > pos_b.y + hb) {
        return 0;
    }

    Mtx mat;
    Mtx inv;
    Vec ofs;
    cAtariInfo* rect = &b->atari_info;

    if (rect->parts_no) {
        PSMTXRotRad(mat, 'y', b->getPartsPtr(rect->parts_no - 1)->ang.y);
        PSMTXMultVecSR(mat, &rect->ofs, &ofs);
        PSVECAdd(&ofs, &pos_b, &ofs);
        TransMatrix(mat, ofs);
    } else {
        PSMTXRotRad(mat, 'y', b->ang.y);
        TransMatrix(mat, b->pos);
        PSMTXMultVec(mat, &rect->ofs, &ofs);
        mat[3][0] = ofs.x;
        mat[3][1] = ofs.y;
        mat[3][2] = ofs.z;
    }
    PSMTXInverse(mat, inv);

    float r = a->atari_info.r;
    Vec step;
    Vec pos;
    int num;
    ofs = a->atari_info.pos;
    if (!(a->atari_info.field_0x2a & 1)) {
        PSMTXMultVec(inv, &a->atari_info.pos, &step);
        PSMTXMultVec(inv, &a->atari_info.old_pos, &pos);
        if (r >= 200.0f) {
            num = (int)(GetDistance3(&step, &pos) / r) + 1;
        } else {
            num = 1;
        }
        PSVECSubtract(&step, &pos, &step);
        PSVECScale(&step, &step, 1.0f / num);
    } else {
        PSMTXMultVec(inv, &a->atari_info.pos, &pos);
        step.x = 0.0f;
        step.y = 0.0f;
        step.z = 0.0f;
        num = 1;
    }

    int hit = 0;
    for (int i = 0; i < num; i++) {
        PSVECAdd(&pos, &step, &pos);
        hit = rectSphereOut(rect, &pos, r);
        if (hit) {
            break;
        }
    }
    if (hit) {
        Vec move;
        pos.y = ofs.y;
        PSMTXMultVec(mat, &pos, &move);
        PSVECSubtract(&move, &ofs, &move);
        move.y = 0.0f;
        PSVECAdd(&a->pos, &move, &a->pos);
        a->atari_info.getPos(a, a->atari_info.pos);
    }
    return hit;
}

/* Puts a sphere that is in a box out of it, in the coordinates of the box */
static int rectSphereOut(cAtariInfo* rect, Vec* pos, float r)
{
    int hit = 0;
    float w = rect->r;
    float d = rect->d;
    float limit;
    Vec corner;
    Vec v;

    if (-d < pos->z && pos->z < d) {
        if (pos->x > 0.0f) {
            limit = w + r;
            if (pos->x < limit) {
                pos->x = limit;
                hit = 1;
            }
        } else {
            limit = -(w + r);
            if (pos->x > limit) {
                pos->x = limit;
                hit = 1;
            }
        }
    }
    if (-w < pos->x && pos->x < w) {
        if (pos->z > 0.0f) {
            limit = d + r;
            if (pos->z < limit) {
                pos->z = limit;
                hit = 1;
            }
        } else {
            limit = -(d + r);
            if (pos->z > limit) {
                pos->z = limit;
                hit = 1;
            }
        }
    }
    if (!hit) {
        float rr = r * r;
        pos->y = 0.0f;
        corner.x = w;
        corner.y = 0.0f;
        corner.z = d;
        if (GetDistance(&corner, pos) < rr) {
            PSVECSubtract(pos, &corner, &v);
            VECNormalize(&v, &v);
            PSVECScale(&v, &v, r);
            PSVECAdd(&corner, &v, pos);
            hit = 1;
        } else {
            corner.x = -w;
            corner.y = 0.0f;
            corner.z = d;
            if (GetDistance(&corner, pos) < rr) {
                PSVECSubtract(pos, &corner, &v);
                VECNormalize(&v, &v);
                PSVECScale(&v, &v, r);
                PSVECAdd(&corner, &v, pos);
                hit = 1;
            } else {
                corner.x = w;
                corner.y = 0.0f;
                corner.z = -d;
                if (GetDistance(&corner, pos) < rr) {
                    PSVECSubtract(pos, &corner, &v);
                    VECNormalize(&v, &v);
                    PSVECScale(&v, &v, r);
                    PSVECAdd(&corner, &v, pos);
                    hit = 1;
                } else {
                    corner.x = -w;
                    corner.y = 0.0f;
                    corner.z = -d;
                    if (GetDistance(&corner, pos) < rr) {
                        PSVECSubtract(pos, &corner, &v);
                        VECNormalize(&v, &v);
                        PSVECScale(&v, &v, r);
                        PSVECAdd(&corner, &v, pos);
                        hit = 1;
                    }
                }
            }
        }
    }
    return hit;
}

/* FAKE: the sub model, found from the member two places in front of it. The game's code reads it a second time and
   keeps it in a second register; with a->atari_info.sub_model in both places the compiler sees that they are the same. */
inline cModel* subModelAgain(u16* aim_time)
{
    return *(cModel**)(aim_time + 2);
}

/* Two round ones: a is pushed out of b, then b out of a, each with the model that hangs on it */
int At_em_sphere_sphere_ck(cModel* a, cModel* b)
{
    Vec pos_a = a->atari_info.pos;
    Vec pos_b = b->atari_info.pos;
    float h = a->atari_info.h + b->atari_info.h;

    if (pos_a.y < pos_b.y - h) {
        return 0;
    }
    if (pos_a.y > pos_b.y + h) {
        return 0;
    }

    Vec d;
    PSVECSubtract(&pos_b, &pos_a, &d);
    d.y = 0.0f;
    float dist = RootSumSquare3(&d);
    float r = a->atari_info.d + b->atari_info.d;
    if (dist < r) {
        if (dist < 0.1f) {
            d.x += 0.1f;
        }
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, r - dist);
        PSVECSubtract(&a->pos, &d, &a->pos);
        a->atari_info.getPos(a, a->atari_info.pos);
        cModel* sub = a->atari_info.sub_model;
        if (sub) {
            cModel* model = subModelAgain(&a->atari_info.aim_time);
            PSVECSubtract(&model->pos, &d, &model->pos);
            model->atari_info.getPos(sub, sub->atari_info.pos);
        }
        if (!(b->atari_info.flag & 0x1C)) {
            if (a < b) {
                PSVECScale(&d, &d, 0.3f);
                PSVECAdd(&b->pos, &d, &b->pos);
                b->atari_info.getPos(b, b->atari_info.pos);
                sub = b->atari_info.sub_model;
                if (sub) {
                    cModel* model = subModelAgain(&b->atari_info.aim_time);
                    PSVECAdd(&model->pos, &d, &model->pos);
                    model->atari_info.getPos(sub, sub->atari_info.pos);
                }
            }
        }
        return 1;
    }
    return 0;
}

/* The nearest enemy that a line goes through. attr: 0x1 = boxes, 0x2 = capsules, 0x4 = the player too */
int EmHitCheck(tagVec* hit, tagVec* normal, tagVec* from, tagVec* to, u32 attr)
{
    Vec pos;
    Vec dir;
    float min = 100000.0f;
    int ret = 0;

    if (hit) {
        *hit = *to;
    }
    for (cEm* em = EmMgr.getActiveWork(); em; em = EmMgr.getNext(em)) {
        if (!(em->atari_info.flag & 0x200)) {
            continue;
        }
        if (!(attr & 4) && em == pPL) {
            continue;
        }
        if (ComnHitCheck(&pos, &dir, em, from, to, attr)) {
            float dist = GetDistance3(from, &pos);
            if (dist < min) {
                min = dist;
                if (hit) {
                    *hit = pos;
                }
                if (normal) {
                    *normal = dir;
                }
                ret = 1;
            }
        }
    }
    return ret;
}

/* The same with the things of the room */
int ObjHitCheck(tagVec* hit, tagVec* normal, tagVec* from, tagVec* to, u32 attr)
{
    Vec pos;
    Vec dir;
    float min = 10000000000.0f;
    int ret = 0;

    if (hit) {
        *hit = *to;
    }
    for (cObj* obj = ObjMgr.getActiveWork(); obj; obj = ObjMgr.getNext(obj)) {
        if (!(obj->atari_info.flag & 0x200)) {
            continue;
        }
        if (obj->id == 2) {
            continue;
        }
        if (ComnHitCheck(&pos, &dir, obj, from, to, attr)) {
            float dist = SQ_DIST(from, &pos);
            if (dist < min) {
                min = dist;
                if (hit) {
                    *hit = pos;
                }
                if (normal) {
                    *normal = dir;
                }
                ret = 1;
            }
        }
    }
    return ret;
}

/* normal is not set */
int ComnHitCheck(tagVec* hit, tagVec* normal, cModel* model, tagVec* from, tagVec* to, u32 attr)
{
    if (model->atari_info.flag & 2) {
        Mtx mat;
        Vec pos;

        if (!(attr & 1)) {
            return 0;
        }
        if (model->atari_info.parts_no > 0) {
            mat = model->getPartsPtr(model->atari_info.parts_no - 1)->mat;
        } else {
            mat = model->mat;
        }
        pos.x = model->atari_info.ofs.x;
        pos.y = model->atari_info.ofs.y - model->atari_info.h;
        pos.z = model->atari_info.ofs.z;
        if (emLineCubeCrossCk(from, to, mat, &pos, hit, model->atari_info.r,
                              model->atari_info.h + model->atari_info.h, model->atari_info.d)) {
            return 1;
        }
    } else if (attr & 2) {
        Vec top;

        top.x = model->pos.x;
        top.y = model->pos.y + model->atari_info.h;
        top.z = model->pos.z;
        if (emLineCapsuleCrossCk(from, to, &top, &model->pos, hit, model->atari_info.d)) {
            return 1;
        }
    }
    if (hit) {
        *hit = *to;
    }
    return 0;
}

/* The two ends of the capsule of a model */
static inline void capsulePos(const cAtariInfo* info, Vec* bottom, Vec* top)
{
    *bottom = info->ofs;
    *top = info->ofs;
    top->y += info->h;
}

/* A line against the capsule of a model: the nearest points of the two lines */
int ObaLineHitChk(cModel* model, cAtariInfo* info, const tagVec& from, const tagVec& to, tagVec& hit, tagVec& normal)
{
    Vec top;
    Vec bottom;
    Vec top_w;
    Vec bottom_w;
    Vec axis;
    Vec line;
    Vec ofs;
    Vec a;
    Vec b;
    Vec near_axis;
    Vec near_line;
    Vec v;

    capsulePos(info, &bottom, &top);
    if (info->parts_no) {
        model = (cModel*)model->getPartsPtr(info->parts_no - 1);
    }
    float r = info->r * 0.75f;
    PSMTXMultVec(model->mat, &top, &top_w);
    PSMTXMultVec(model->mat, &bottom, &bottom_w);
    PSVECSubtract(&bottom_w, &top_w, &axis);
    PSVECSubtract((Vec*)&to, (Vec*)&from, &line);
    PSVECSubtract((Vec*)&from, &top_w, &ofs);

    float aa = PSVECSquareMag(&axis);
    float ll = PSVECSquareMag(&line);
    float al = PSVECDotProduct(&axis, &line);
    float ao = PSVECDotProduct(&axis, &ofs);
    float lo = PSVECDotProduct(&line, &ofs);
    float s = (ll * ao - al * lo) / (aa * ll - al * al);
    float t = (al * ao - aa * lo) / (aa * ll - al * al);
    s = s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;

    PSVECScale(&top_w, &a, 1.0f - s);
    PSVECScale(&bottom_w, &b, s);
    PSVECAdd(&a, &b, &near_axis);
    PSVECScale((Vec*)&from, &a, 1.0f - t);
    PSVECScale((Vec*)&to, &b, t);
    PSVECAdd(&a, &b, &near_line);

    float rr = r * r;
    if (PSVECSquareDistance(&near_axis, &near_line) <= rr) {
        PSVECSubtract(&near_axis, &near_line, &v);
        float dist = PSVECMag(&v);
        float back = SQRTF(rr - dist * dist);
        VECNormalize(&line, &v);
        PSVECScale(&v, &v, -back);
        PSVECAdd(&near_line, &v, (Vec*)&hit);
        PSVECSubtract((Vec*)&hit, &bottom, (Vec*)&normal);
        normal.y = 0.0f;
        VECNormalize(&normal, &normal);
        return 1;
    }
    return 0;
}

int At_surface_line_ck(tagVec* hit, tagVec* surface, tagVec* normal, tagVec* from, tagVec* to)
{
    float a = At_surface_point_rel(surface, normal, from);
    float b = At_surface_point_rel(surface, normal, to);

    if (a * b < 0.0f) {
        a = ABSF(a);
        b = ABSF(b);
        InterVectorXYZ(hit, from, to, b / (a + b));
        return 1;
    }
    if (hit) {
        *hit = *to;
    }
    return 0;
}

/* The distance of a point from a surface: over 0 = in front of it */
inline float At_surface_point_rel(const tagVec* surface, const tagVec* normal, const tagVec* pos)
{
    return PSVECDotProduct((Vec*)normal, (Vec*)pos) - PSVECDotProduct((Vec*)normal, (Vec*)surface);
}

/* The point is over the triangle */
int At_poly_point_rel(tagVec* poly, Vec normal, Vec pos)
{
    int next[3] = { 1, 2, 0 };
    Vec cross;
    Vec v;
    Vec edge;

    for (u32 i = 0; i < 3; i++) {
        PSVECSubtract((Vec*)&poly[next[i]], (Vec*)&poly[i], &edge);
        PSVECSubtract(&pos, (Vec*)&poly[i], &v);
        PSVECCrossProduct(&edge, &v, &cross);
        if (PSVECDotProduct(&cross, &normal) < 0.0f) {
            return 0;
        }
    }
    return 1;
}

/* A box without lids. GUESS: the game removed this function; known are only its tables, normals and triangles. */
const SAT_POLY* At_side_poly(int no, tagVec* normal)
{
    static const Vec side_normal[4] = {
        { 0.0f, 0.0f, 5000.0f }, { 5000.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -5000.0f }, { -5000.0f, 0.0f, 0.0f },
    };
    static const SAT_POLY side_poly[8] = {
        { { 5, 4, 1 }, 0, { 0, 1, 2 } },    { { 4, 0, 1 }, 0, { 3, 4, 5 } },
        { { 6, 7, 3 }, 1, { 6, 7, 8 } },    { { 3, 2, 6 }, 1, { 9, 10, 11 } },
        { { 7, 5, 1 }, 2, { 12, 13, 14 } }, { { 1, 3, 7 }, 2, { 15, 16, 17 } },
        { { 4, 6, 2 }, 3, { 18, 19, 20 } }, { { 2, 0, 4 }, 3, { 21, 22, 23 } },
    };

    *normal = side_normal[side_poly[no].normal];
    return &side_poly[no];
}

/* A whole box. GUESS: the game removed this function; known are only its tables, normals and triangles. */
const SAT_POLY* At_box_poly(int no, tagVec* normal)
{
    static const Vec box_normal[6] = {
        { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -1.0f }, { -1.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },  { 0.0f, -1.0f, 0.0f },
    };
    static const SAT_POLY box_poly[12] = {
        { { 1, 0, 2 }, 4, { 0, 1, 2 } },
        { { 3, 1, 2 }, 4, { 3, 4, 5 } },
        { { 5, 4, 1 }, 0, { 6, 7, 8 } },
        { { 4, 0, 1 }, 0, { 9, 10, 11 } },
        { { 6, 7, 3 }, 1, { 12, 13, 14 } },
        { { 3, 2, 6 }, 1, { 15, 16, 17 } },
        { { 7, 5, 1 }, 2, { 18, 19, 20 } },
        { { 1, 3, 7 }, 2, { 21, 22, 23 } },
        { { 4, 6, 2 }, 3, { 24, 25, 26 } },
        { { 2, 0, 4 }, 3, { 27, 28, 29 } },
        { { 4, 5, 6 }, 5, { 30, 31, 32 } },
        { { 7, 6, 5 }, 5, { 33, 34, 35 } },
    };

    *normal = box_normal[box_poly[no].normal];
    return &box_poly[no];
}

/* A square. GUESS: the game removed this function; known are only its tables, normals and triangles. */
const SAT_POLY* At_square_poly(int no, tagVec* normal)
{
    static const Vec all_normal[6] = {
        { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -1.0f }, { -1.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },  { 0.0f, -1.0f, 0.0f },
    };
    static const SAT_POLY square_poly[2] = {
        { { 1, 0, 2 }, 0, { 0, 1, 2 } }, { { 3, 1, 2 }, 0, { 3, 4, 5 } },
    };
    static const tagVec up = { 0.0f, 1.0f, 0.0f };

    *normal = no < 2 ? up : all_normal[no];
    return &square_poly[no];
}

/* The corners of one triangle for each side of a box */
static int box_side[6][3] = {
    { 0, 2, 1 }, { 4, 5, 6 }, { 2, 6, 3 }, { 0, 1, 4 }, { 1, 3, 5 }, { 2, 0, 6 },
};

int At_box_sphere_ck(tagVec* box, tagVec* pos, float r)
{
    Vec tri[3];
    Vec normal;

    for (int i = 0; i < 6; i++) {
        tri[0] = box[box_side[i][0]];
        tri[1] = box[box_side[i][1]];
        tri[2] = box[box_side[i][2]];
        Get_normal(tri, &normal);
        if (PSVECDotProduct(&normal, (Vec*)pos) - PSVECDotProduct(&normal, &tri[0]) > r) {
            return 0;
        }
    }
    return 1;
}

void Get_normal(tagVec* tri, tagVec* normal)
{
    Vec a;
    Vec b;

    PSVECSubtract((Vec*)&tri[2], (Vec*)&tri[0], &a);
    PSVECSubtract((Vec*)&tri[1], (Vec*)&tri[0], &b);
    PSVECCrossProduct(&a, &b, (Vec*)normal);
    PSVECNormalize((Vec*)normal, (Vec*)normal);
}

int AtBoxCapsuleCk3(tagVec* box, tagVec* from, tagVec* to, float r)
{
    Vec step;
    Vec pos;

    if (At_box_sphere_ck(box, from, r)) {
        return 1;
    }
    if (At_box_sphere_ck(box, to, r)) {
        return 1;
    }
    PSVECSubtract((Vec*)from, (Vec*)to, &step);
    float len = RootSumSquare3(&step);
    u32 num = (u32)(len / (r + r)) + 2;
    len /= num;
    if (len < 0.01f) {
        return 0;
    }
    VECNormalize(&step, &step);
    PSVECScale(&step, &step, len);
    pos = *to;
    num--;
    while (num--) {
        PSVECAdd(&pos, &step, &pos);
        if (At_box_sphere_ck(box, &pos, r)) {
            return 1;
        }
    }
    return 0;
}

int AtSphereCapsuleCk(tagVec* pos, float r, tagVec* from, tagVec* to, float capsule_r)
{
    Vec step;
    Vec p;
    float rr = (r + capsule_r) * (r + capsule_r);

    if (SQ_DIST(pos, from) < rr) {
        return 1;
    }
    if (SQ_DIST(pos, to) < rr) {
        return 1;
    }
    PSVECSubtract((Vec*)from, (Vec*)to, &step);
    float len = RootSumSquare3(&step);
    u32 num = (u32)(len / (capsule_r + capsule_r)) + 2;
    len /= num;
    if (len < 0.01f) {
        return 0;
    }
    VECNormalize(&step, &step);
    PSVECScale(&step, &step, len);
    if (capsule_r < 0.01f) {
        num = 2;
    }
    p = *to;
    num--;
    while (num--) {
        PSVECAdd(&p, &step, &p);
        if (SQ_DIST(pos, &p) < rr) {
            return 1;
        }
    }
    return 0;
}

/* What At_poly_line_ck keeps in the scratch pad */
struct POLY_LINE_WORK {
    Vec vertex0;                     /* 0x00 */
    Vec normal;                      /* 0x10 */
    Vec vertex1;                     /* 0x20 */
    Vec vertex2;                     /* 0x30 */
    Vec edge0;                       /* 0x40 */
    Vec edge1;                       /* 0x50 */
    Vec edge2;                       /* 0x60 */
    Vec ofs;                         /* 0x70 */
    Vec cross;                       /* 0x80 */
    Vec from;                        /* 0x90 */
    Vec to;                          /* 0xA0 */
    Vec line;                        /* 0xB0 */
};

/* Copies the numbers as words */
static inline void copyVec(Vec* dst, const SAT_VEC* src)
{
    s32 x = ((s32*)src)[0];
    s32 y = ((s32*)src)[1];
    s32 z = ((s32*)src)[2];
    ((s32*)dst)[0] = x;
    ((s32*)dst)[1] = y;
    ((s32*)dst)[2] = z;
}

int At_poly_line_ck(const cSat* sat, tagVec* hit, const u16* p, const tagVec* from, const tagVec* to, u32 attr, u32 mask)
{
    POLY_LINE_WORK* wk;
    const SAT_POLY* poly = (const SAT_POLY*)p;
    u32 poly_attr = poly->attr;

    if (mask & poly_attr) {
        return 0;
    }
    wk = (POLY_LINE_WORK*)SCRATCH_PAD;
    copyVec(&wk->vertex0, &sat->vertex[poly->vertex[0]]);
    PSVECSubtract((Vec*)from, &wk->vertex0, &wk->from);
    PSVECSubtract((Vec*)to, &wk->vertex0, &wk->to);
    copyVec(&wk->normal, &sat->normal[poly->normal]);
    float a = wk->from.x * wk->normal.x;
    a += wk->from.y * wk->normal.y;
    a += wk->from.z * wk->normal.z;
    float b = wk->to.x * wk->normal.x;
    b += wk->to.y * wk->normal.y;
    b += wk->to.z * wk->normal.z;
    if (a * b > 0.0f) {
        return 0;
    }

    PSVECSubtract((Vec*)to, (Vec*)from, &wk->line);
    copyVec(&wk->edge0, &sat->edge[poly->edge[0]]);
    PSVECCrossProduct(&wk->edge0, &wk->line, &wk->cross);
    if (PSVECDotProduct(&wk->cross, &wk->from) < 0.0f) {
        return 0;
    }
    copyVec(&wk->vertex1, &sat->vertex[poly->vertex[1]]);
    PSVECSubtract((Vec*)from, &wk->vertex1, &wk->ofs);
    copyVec(&wk->edge1, &sat->edge[poly->edge[1]]);
    PSVECCrossProduct(&wk->edge1, &wk->line, &wk->cross);
    if (PSVECDotProduct(&wk->cross, &wk->ofs) < 0.0f) {
        return 0;
    }
    copyVec(&wk->vertex2, &sat->vertex[poly->vertex[2]]);
    PSVECSubtract((Vec*)from, &wk->vertex2, &wk->ofs);
    copyVec(&wk->edge2, &sat->edge[poly->edge[2]]);
    PSVECCrossProduct(&wk->edge2, &wk->line, &wk->cross);
    if (PSVECDotProduct(&wk->cross, &wk->ofs) < 0.0f) {
        return 0;
    }
    float t = -a / PSVECDotProduct(&wk->line, &wk->normal);
    if (t >= 1.0f || t < 0.0f) {
        return 0;
    }

    float c = At_surface_point_rel(&wk->vertex0, &wk->normal, from);
    float d = At_surface_point_rel(&wk->vertex0, &wk->normal, to);
    if (c * d < 0.0f) {
        float aa = ABSF(c);
        float bb = ABSF(d);
        InterVectorXYZ(hit, from, to, bb / (aa + bb));
    } else if (hit) {
        *hit = *to;
    }

    if (SEck == 0) {
        if (attr & 0x1000 && poly_attr & 0x400000) {
            return 0;
        }
        if (attr & 0x2000 && poly_attr & 0x4000) {
            return 0;
        }
        if (attr & 0x4000 && poly_attr & 0x40) {
            return 0;
        }
        if (poly_attr & 0x400 && !(attr & 0x8000)) {
            return 0;
        }
        if (attr & 0x800 && poly_attr & 0x8000) {
            return 0;
        }
        if (attr & 0x8000 && poly_attr & 0x800000) {
            return 0;
        }
    } else {
        if (attr & 0x400 && poly_attr & 0x4000) {
            return 0;
        }
        if (attr & 0x800 && poly_attr & 0x400000) {
            return 0;
        }
    }
    return poly_attr | 0x1000000;
}

int At_poly_sphere_ck(cSat* sat, u16* p, tagVec* from, tagVec* to, float r, u32 attr, u32 mask)
{
    SAT_POLY* poly = (SAT_POLY*)p;
    Vec vertex[3];
    Vec normal;

    vertex[0].x = sat->vertex[poly->vertex[0]].x;
    vertex[0].y = sat->vertex[poly->vertex[0]].y;
    vertex[0].z = sat->vertex[poly->vertex[0]].z;
    vertex[1].x = sat->vertex[poly->vertex[1]].x;
    vertex[1].y = sat->vertex[poly->vertex[1]].y;
    vertex[1].z = sat->vertex[poly->vertex[1]].z;
    vertex[2].x = sat->vertex[poly->vertex[2]].x;
    vertex[2].y = sat->vertex[poly->vertex[2]].y;
    vertex[2].z = sat->vertex[poly->vertex[2]].z;
    normal.x = sat->normal[poly->normal].x;
    normal.y = sat->normal[poly->normal].y;
    normal.z = sat->normal[poly->normal].z;
    return At_poly_sphere_ck2(vertex, &normal, poly->attr, from, to, r, attr, mask);
}

/* 1 = the sphere touches the triangle, 2 = one of its edges; to is then moved out of it */
int At_poly_sphere_ck2(tagVec* poly, tagVec* normal, u32 poly_attr, tagVec* from, tagVec* to, float r, u32 attr, u32 mask)
{
    Vec pos;
    Vec ofs;
    Vec v;
    Vec edge;

    if (At_surface_point_rel(poly, normal, from) < 0.0f) {
        return 0;
    }
    int hit = 99;
    float dist = At_surface_point_rel(poly, normal, to);
    if (ABSF(dist) > r) {
        if (At_surface_line_ck(&pos, poly, normal, from, to)) {
            ofs = *normal;
            hit = At_poly_point_rel(poly, ofs, pos) != 0;
        } else {
            hit = 0;
        }
    } else {
        PSVECScale((Vec*)normal, &pos, dist);
        PSVECSubtract((Vec*)to, &pos, &pos);
        ofs = *normal;
        if (At_poly_point_rel(poly, ofs, pos)) {
            hit = 1;
        } else if (attr & 0x20) {
            hit = 0;
        } else {
            u32 i;
            for (i = 0; i < 3; i++) {
                if (poly_attr & (1 << (i + 29))) {
                    continue;
                }
                PSVECSubtract((Vec*)&poly[(i + 1) % 3], (Vec*)&poly[i], &edge);
                PSVECSubtract((Vec*)to, (Vec*)&poly[i], &v);
                float dot = PSVECDotProduct(&v, &edge);
                float len = PSVECSquareMag(&edge);
                if (dot < 0.01f) {
                    continue;
                }
                if (dot > len) {
                    continue;
                }
                PSVECScale(&edge, &pos, dot / len);
                PSVECAdd(&pos, (Vec*)&poly[i], &pos);
                if (PSVECSquareDistance((Vec*)to, &pos) < r * r) {
                    hit = 2;
                    break;
                }
            }
            if (i == 3) {
                hit = 0;
            }
        }
    }

    if (hit) {
        if (SEck == 0) {
            if (attr & 0x1000 && poly_attr & 0x400000) {
                hit = 0;
            } else if (attr & 0x2000 && poly_attr & 0x4000) {
                hit = 0;
            } else if (attr & 0x4000 && poly_attr & 0x40) {
                hit = 0;
            } else if (poly_attr & 0x400 && !(attr & 0x8000)) {
                hit = 0;
            } else if (attr & 0x8000 && poly_attr & 0x800000) {
                hit = 0;
            } else if (attr & 0x800 && poly_attr & 0x8000) {
                hit = 0;
            }
        } else {
            if (attr & 0x400 && poly_attr & 0x4000) {
                hit = 0;
            } else if (attr & 0x800 && poly_attr & 0x400000) {
                hit = 0;
            }
        }
        if (mask & poly_attr) {
            hit = 0;
        }
    }

    switch (hit) {
    case 1:
        PSVECScale((Vec*)normal, &ofs, r);
        PSVECAdd(&pos, &ofs, (Vec*)to);
        break;
    case 2:
        PSVECSubtract((Vec*)to, &pos, &ofs);
        if (PSVECDotProduct(&ofs, (Vec*)normal) > 0.0f) {
            PSVECNormalize(&ofs, &ofs);
            PSVECScale(&ofs, &ofs, r * 0.99f);
            PSVECAdd(&pos, &ofs, (Vec*)to);
        }
        break;
    }
    return hit;
}

/* A point in a rectangle, seen from above */
int At_rect_point_ck(tagVec* rect, tagVec* pos)
{
    float x = rect[0].x;
    float z = rect[0].z;
    float px = pos->x - x;
    float pz = pos->z - z;
    float ax = rect[1].x - x;
    float az = rect[1].z - z;
    float bx = rect[3].x - x;
    float bz = rect[3].z - z;
    if (ax * pz > az * px || bx * pz < bz * px) {
        return 0;
    }
    x = rect[2].x;
    z = rect[2].z;
    px = pos->x - x;
    pz = pos->z - z;
    ax = rect[1].x - x;
    az = rect[1].z - z;
    bx = rect[3].x - x;
    bz = rect[3].z - z;
    if (ax * pz < az * px || bx * pz > bz * px) {
        return 0;
    }
    return 1;
}

int At_rect_rect_ck(tagVec* a, tagVec* b)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (At_rect_point_ck(a, &b[i])) {
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (At_rect_point_ck(b, &a[i])) {
            return 1;
        }
    }

    Vec center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    for (i = 0; i < 4; i++) {
        PSVECAdd(&center, (Vec*)a, &center);
    }
    PSVECScale(&center, &center, 0.25f);
    return At_rect_point_ck(b, &center) != 0;
}

/* The nearest of the four directions: 0 = ahead, 1 and 3 = to the sides, 2 = back */
int Get_ang_dir(float ang)
{
    if (ang > 2.3561945f || ang < -2.3561945f) {
        return 2;
    }
    if (ang > 0.7853982f) {
        return 1;
    }
    return ang < -0.7853982f ? 3 : 0;
}

void InterVectorXYZ(tagVec* out, const tagVec* a, const tagVec* b, float t)
{
    Vec v;

    PSVECScale((Vec*)a, &v, t);
    PSVECScale((Vec*)b, (Vec*)out, 1.0f - t);
    PSVECAdd((Vec*)out, &v, (Vec*)out);
}

int EatGetEffectType(u32 attr)
{
    int type = 0;

    if (attr & 0x800000) {
        type = 1;
    }
    if (attr & 0x8000) {
        type += 2;
    }
    if (attr & 0x80) {
        type += 4;
    }
    return type;
}
