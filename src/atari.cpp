#include "atari.h"
#include "at_check.h"
#include "atari_info.h"
#include "include_asm.h"
#include "libc.h"
#include "main.h"
#include "main_mem.h"
#include "model.h"
#include "sub.h"
#include "vu0math.h"

cSatMgr SatMgr;
cEatMgr EatMgr;

/* One bit for each triangle of a model: already looked at in this check */
static u8 ck_flag[0x400];

s32 SEck;

/* The model that the last line has hit */
static cSat* ck_sat;

static int rectLineCk(tagVec* from, tagVec* to, const tagVec* ofs, cModel* model, u32 attr);
static int satSphereCk(cSat* sat, cSatBlock* block, tagVec* from, tagVec* to, float r, u32 attr, tagVec* normal, u32 flag);
static int blockSphereCk(cSat* sat, cSatBlock* block, tagVec* from, tagVec* to, float r, u32 attr, tagVec* normal, u32 flag);
static int satLineCk(cSat* sat, cSatBlock* block, const tagVec* from, const tagVec* to, u32 attr, u32 flag, tagVec* hit, tagVec** normal);
static int blockLineCk(cSat* sat, cSatBlock* block, const tagVec* from, const tagVec* to, u32 attr, u32 flag, tagVec* hit, tagVec** normal);
static void satLineCk2(cSat* sat, cSatBlock* block, const tagVec* from, const tagVec* to, u32 attr, u32 flag, int* hit);
static void blockLineCk2(cSat* sat, cSatBlock* block, const tagVec* from, const tagVec* to, u32 attr, u32 flag, int* hit);
static cSatFile* makeBox(const tagVec* pos, float height, u32 attr);
static cSatFile* makeWall(const tagVec* pos, float height, u32 attr);
static cSatFile* makeFloor(const tagVec* pos, u32 attr);

int cSatMgr::check(cModel* model, u32 flag)
{
    int hit = 0;
    cAtariInfo* info = &model->atari_info;

    if (!(info->flag & 0x100)) {
        return 0;
    }
    if (info->flag & 2) {
        hit = checkRect(model);
    } else {
        cAtariInfo* top = info;
        while (info->field_0x60) {
            info = (cAtariInfo*)info->field_0x60;
            if (scrAtCheckSphere(model, info, flag) != 0.0f) {
                hit = 1;
            }
        }
        info = top;
        if (scrAtCheckSphere(model, info, flag) != 0.0f) {
            hit = 1;
        }
    }
    return hit;
}

/* A thing with corners: lines from its middle axes to its sides */
int cSatMgr::checkRect(cModel* model)
{
    Vec from;
    Vec to;
    int hit = 0;
    cAtariInfo* info = &model->atari_info;

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = info->field_0x14 * 0.9f;
    to.x = info->field_0x10;
    to.y = 0.0f;
    to.z = info->field_0x14 * 0.9f;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = info->field_0x10;
    to.y = 0.0f;
    to.z = 0.0f;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = -info->field_0x14 * 0.9f;
    to.x = info->field_0x10;
    to.y = 0.0f;
    to.z = -info->field_0x14 * 0.9f;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = info->field_0x14 * 0.9f;
    to.x = -info->field_0x10;
    to.y = 0.0f;
    to.z = info->field_0x14 * 0.9f;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = -info->field_0x10;
    to.y = 0.0f;
    to.z = 0.0f;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = -info->field_0x14 * 0.9f;
    to.x = -info->field_0x10;
    to.y = 0.0f;
    to.z = -info->field_0x14 * 0.9f;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = info->field_0x10 * 0.9f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = info->field_0x10 * 0.9f;
    to.y = 0.0f;
    to.z = info->field_0x14;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = info->field_0x14;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = -info->field_0x10 * 0.9f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = -info->field_0x10 * 0.9f;
    to.y = 0.0f;
    to.z = info->field_0x14;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = info->field_0x10 * 0.9f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = info->field_0x10 * 0.9f;
    to.y = 0.0f;
    to.z = -info->field_0x14;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = -info->field_0x14;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);

    from.x = -info->field_0x10 * 0.9f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = -info->field_0x10 * 0.9f;
    to.y = 0.0f;
    to.z = -info->field_0x14;
    hit |= rectLineCk(&from, &to, &info->field_0x00, model, 0);
    return hit;
}

int cSatMgr::checkAir(cModel* model, u32 flag)
{
    int hit = 0;
    cAtariInfo* info = &model->atari_info;

    if (info->flag & 0x100) {
        cAtariInfo* top = info;
        while (info->field_0x60) {
            info = (cAtariInfo*)info->field_0x60;
            if (scrAtCheckSphereAir(model, info, flag) != 0.0f) {
                hit = 1;
            }
        }
        info = top;
        if (scrAtCheckSphereAir(model, info, flag) != 0.0f) {
            hit = 1;
        }
    }
    return hit;
}

/* A line of a thing against the room; the thing is moved out of the wall */
static int rectLineCk(tagVec* a, tagVec* b, const tagVec* ofs, cModel* model, u32 attr)
{
    Vec from;
    Vec to;
    Vec hit;
    Vec normal;
    Vec old;

    PSVECAdd((Vec*)a, (Vec*)ofs, &from);
    PSVECAdd((Vec*)b, (Vec*)ofs, &to);
    RotVector(&from, &model->ang, &from);
    RotVector(&to, &model->ang, &to);
    PSVECAdd(&from, &model->pos, &from);
    PSVECAdd(&to, &model->pos, &to);
    from.y = to.y = model->pos.y + 300.0f;
    if (SatMgr.hitCheck(from, to, &hit, &normal, attr, 0)) {
        old = model->pos;
        PSVECSubtract(&hit, &to, &to);
        PSVECAdd(&model->pos, &to, &model->pos);
        PSVECAdd(&model->pos, &normal, &model->pos);
        if (ABSF(model->pos.x - old.x) >= 1.0f || ABSF(model->pos.z - old.z) >= 1.0f) {
            return 1;
        }
    }
    return 0;
}

/* Returns how far the walls have moved it. */
float cSatMgr::scrAtCheckSphere(cModel* model, cAtariInfo* info, u32 flag)
{
    Vec pos;
    Vec old_pos;
    Vec next;
    float len;
    float floor;

    info->getSpeedVector(model, &old_pos, &pos);
    next = pos;
    model->field_0x140.x = 0.0f;
    model->field_0x140.y = 0.0f;
    model->field_0x140.z = 0.0f;
    wallAdjust(&model->field_0x140, &old_pos, &next, info->field_0x10, info->flag, flag);
    PSVECSubtract(&next, &pos, &pos);
    len = PSVECMag(&pos);
    at_pos_calc(model, pos);
    floor = getFloor(&model->pos, &model->field_0x150, 600.0f, 100000.0f, flag);
    if (ABSF(floor - model->pos.y) < 1000.0f) {
        model->pos.y = floor;
    }
    cModel* sub = info->field_0x2c;
    if (sub) {
        at_pos_calc(sub, pos);
        floor = getFloor(&sub->pos, &sub->field_0x150, 600.0f, 100000.0f, flag);
        if (ABSF(floor - sub->pos.y) < 1000.0f) {
            sub->pos.y = floor;
        }
    }
    return len;
}

float cSatMgr::scrAtCheckSphereAir(cModel* model, cAtariInfo* info, u32 flag)
{
    Vec pos;
    Vec old_pos;
    Vec next;
    Vec move;
    float len = 0.0f;

    if (!(info->flag & 0x100)) {
        return 0.0f;
    }
    move = model->pos;
    info->getSpeedVector(model, &old_pos, &pos);
    next = pos;
    model->field_0x140.x = 0.0f;
    model->field_0x140.y = 0.0f;
    model->field_0x140.z = 0.0f;
    wallAdjust(&model->field_0x140, &old_pos, &next, info->field_0x10, model->atari_info.flag, flag);
    PSVECSubtract(&next, &pos, &pos);
    len = PSVECMag(&pos);
    at_pos_calc(model, pos);
    float y = model->pos.y;
    PSVECAdd(&model->pos, &pos, &model->pos);
    model->pos.y = y;
    if (info->field_0x2c) {
        PSVECSubtract(&model->pos, &move, &move);
        PSVECAdd(&info->field_0x2c->pos, &move, &info->field_0x2c->pos);
    }
    return len;
}

void cSatMgr::wallAdjust(tagVec* normal, tagVec* from, tagVec* to, float r, u32 attr, u32 flag)
{
    Vec hit;
    Vec v;
    Vec n;
    Vec move;
    Vec old;

    if (attr & 1 && hitCheck(*from, *to, &hit, &n, attr, flag)) {
        PSVECScale(&n, &v, r);
        PSVECAdd(&hit, &v, (Vec*)to);
        if (normal) {
            *normal = n;
        }
    }
    PSVECSubtract((Vec*)to, (Vec*)from, &move);
    old = *from;
    PSVECAdd((Vec*)from, &move, (Vec*)to);
    polySphereCk(&old, to, r, attr | 0xA0, normal, flag);
    polySphereCk(&old, to, r, attr | 0x80, normal, flag);
    if (attr & 1 && hitCheck(*from, *to, &hit, &n, attr, flag)) {
        PSVECScale(&n, &v, r);
        PSVECAdd(&hit, &v, (Vec*)to);
        if (normal) {
            *normal = n;
        }
    }
}

void cSatMgr::adjust(tagVec* normal, tagVec* from, tagVec* to, float r, u32 attr, u32 flag)
{
    Vec hit;
    Vec v;
    Vec n;
    Vec move;
    Vec old;

    if (attr & 1 && hitCheck(*from, *to, &hit, &n, attr, flag)) {
        PSVECScale(&n, &v, r);
        PSVECAdd(&hit, &v, (Vec*)to);
        if (normal) {
            *normal = n;
        }
    }
    PSVECSubtract((Vec*)to, (Vec*)from, &move);
    old = *from;
    PSVECAdd((Vec*)from, &move, (Vec*)to);
    polySphereCk(&old, to, r, attr, normal, flag);
    if (attr & 1 && hitCheck(*from, *to, &hit, &n, attr, flag)) {
        PSVECScale(&n, &v, r);
        PSVECAdd(&hit, &v, (Vec*)to);
        if (normal) {
            *normal = n;
        }
    }
}

/* The height of the floor between "up" above and "down" below a point; -100000 when there is none */
float cSatMgr::getFloor(tagVec* pos, tagVec** normal, float up, float down, u32 flag)
{
    Vec from;
    Vec to;
    Vec hit;

    from.x = pos->x;
    from.y = pos->y + up;
    from.z = pos->z;
    to.x = pos->x;
    to.y = pos->y - down;
    to.z = pos->z;
    if (hitCheck2(from, to, &hit, normal, 0x40, flag)) {
        return hit.y;
    }
    return -100000.0f;
}

void cSatMgr::log(char* format, ...)
{
}

static void setCkFlag(u16 no)
{
    ck_flag[no >> 3] |= 1 << (no & 7);
}

static int getCkFlag(u16 no)
{
    return ck_flag[no >> 3] & (1 << (no & 7));
}

/* A line seen from above, given by its middle, its half length as a vector, and the size of that */
int cSatBlock::lineOverlap(const tagVec& mid, const tagVec& half, const tagVec& abs_half)
{
    Vec d;
    Vec a;

    d.x = mid.x - pos.x - size.x * 0.5f;
    d.z = mid.z - pos.z - size.z * 0.5f;
    a.x = ABSF(d.x);
    a.z = ABSF(d.z);
    if (a.x > abs_half.x + size.x * 0.5f) {
        return 0;
    }
    if (a.z > abs_half.z + size.z * 0.5f) {
        return 0;
    }
    if (ABSF(d.x * half.z - d.z * half.x) > (size.x * abs_half.z + size.z * abs_half.x) * 0.5f) {
        return 0;
    }
    return 1;
}

/* Whether two lines cross, seen from above */
static inline int lineCrossCk(const tagVec& from, const tagVec& to, const tagVec& p0, const tagVec& p1)
{
    f32 div = (to.x - from.x) * (p1.z - p0.z) - (to.z - from.z) * (p1.x - p0.x);
    f32 z;
    f32 x;
    f32 s;
    f32 t;

    if (div == 0.0f) {
        return 0;
    }
    z = from.z - p0.z;
    x = from.x - p0.x;
    s = z * (p1.x - p0.x) - x * (p1.z - p0.z);
    if (s < 0.0f) {
        if (div >= 0.0f) {
            return 0;
        }
        if (s < div) {
            return 0;
        }
    } else {
        if (div < 0.0f) {
            return 0;
        }
        if (div < s) {
            return 0;
        }
    }
    t = z * (to.x - from.x) - x * (to.z - from.z);
    if (t < 0.0f) {
        if (div >= 0.0f) {
            return 0;
        }
        if (t < div) {
            return 0;
        }
    } else {
        if (div < 0.0f) {
            return 0;
        }
        if (div < t) {
            return 0;
        }
    }
    return 1;
}

/* Whether a moving ball touches the block, seen from above */
int cSatBlock::hitCheckSphere(tagVec& from, tagVec& to, float r)
{
    f32 x0 = pos.x;
    f32 z0 = pos.z;
    f32 mid_x = (from.x + to.x) * 0.5f;
    f32 mid_z = (from.z + to.z) * 0.5f;
    f32 half_x = ABSF(from.x - to.x) * 0.5f + r;
    f32 half_z = ABSF(from.z - to.z) * 0.5f + r;
    Vec p0;
    Vec p1;

    if (x0 + size.x < mid_x - half_x) {
        return 0;
    }
    if (mid_x + half_x < x0 - size.x) {
        return 0;
    }
    if (z0 + size.z < mid_z - half_z) {
        return 0;
    }
    if (mid_z + half_z < z0 - size.z) {
        return 0;
    }
    if (!(from.x < x0 - r || x0 + size.x + r < from.x || from.z < z0 - r || z0 + size.z + r < from.z)) {
        return 1;
    }
    if (!(to.x < x0 - r || x0 + size.x + r < to.x || to.z < z0 - r || z0 + size.z + r < to.z)) {
        return 1;
    }
    f32 x1 = x0 + size.x + r;
    f32 z1 = z0 + size.z + r;
    p0.x = x0;
    p0.y = 0.0f;
    p0.z = z0;
    p1.x = x1;
    p1.y = 0.0f;
    p1.z = z0;
    if (lineCrossCk(from, to, p0, p1)) {
        return 1;
    }
    p0.z = z1;
    p1.z = z1;
    if (lineCrossCk(from, to, p0, p1)) {
        return 1;
    }
    p0.z = z0;
    p1.x = x0;
    if (lineCrossCk(from, to, p0, p1)) {
        return 1;
    }
    p0.x = x1;
    p1.x = x1;
    return lineCrossCk(from, to, p0, p1);
}

cSatMgr::cSatMgr() : cManager<cSat>(sizeof(cSat), 2)
{
}

cEatMgr::cEatMgr()
{
}

void cEatMgr::initEffInfo()
{
    for (int i = 0; i < EAT_EFFECT_MAX; i++) {
        memset(&eff_info[i], 0, sizeof(AtEffInfo));
        eff_info[i].field_0x04 = EST_NONE;
        eff_info[i].field_0x0c = EST_NONE;
        eff_info[i].field_0x14 = EST_NONE;
        eff_info[i].field_0x1c = EST_NONE;
        eff_info[i].field_0x24 = EST_NONE;
        eff_info[i].field_0x2c = EST_NONE;
        eff_info[i].field_0x34 = EST_NONE;
        eff_info[i].field_0x3c = EST_NONE;
        eff_regist[i] = 0;
    }
}

void cEatMgr::registEffInfo(EAT_EFFECT_TYPE type, const AtEffInfo* info)
{
    eff_regist[type] = 1;
    eff_info[type].field_0x00 = info->field_0x00;
    if (info->field_0x04 != EST_NONE || info->field_0x08 == 1) {
        eff_info[type].field_0x04 = info->field_0x04;
        eff_info[type].field_0x08 = info->field_0x08;
    }
    if (info->field_0x0c != EST_NONE || info->field_0x08 == 1) {
        eff_info[type].field_0x0c = info->field_0x0c;
        eff_info[type].field_0x10 = info->field_0x10;
    }
    if (info->field_0x14 != EST_NONE || info->field_0x08 == 1) {
        eff_info[type].field_0x14 = info->field_0x14;
        eff_info[type].field_0x18 = info->field_0x18;
    }
    if (info->field_0x1c != EST_NONE || info->field_0x08 == 1) {
        eff_info[type].field_0x1c = info->field_0x1c;
        eff_info[type].field_0x20 = info->field_0x20;
    }
    if (info->field_0x24 != EST_NONE || info->field_0x08 == 1) {
        eff_info[type].field_0x24 = info->field_0x24;
        eff_info[type].field_0x28 = info->field_0x28;
    }
    if (info->field_0x2c != EST_NONE || info->field_0x08 == 1) {
        eff_info[type].field_0x2c = info->field_0x2c;
        eff_info[type].field_0x30 = info->field_0x30;
    }
    if (info->field_0x34 != EST_NONE || info->field_0x08 == 1) {
        eff_info[type].field_0x34 = info->field_0x34;
        eff_info[type].field_0x38 = info->field_0x38;
    }
    if (info->field_0x3c != EST_NONE || info->field_0x08 == 1) {
        eff_info[type].field_0x3c = info->field_0x3c;
        eff_info[type].field_0x40 = info->field_0x40;
    }
}

AtEffInfo* cEatMgr::getEffInfo(EAT_EFFECT_TYPE type) const
{
    if (eff_regist[type]) {
        return (AtEffInfo*)&eff_info[type];
    }
    return NULL;
}

void cEatMgr::log(char* format, ...)
{
}

cSat* cSatMgr::create(u32 data, u32 attr, const tagVec* pos, const tagVec* ang, u8 no)
{
    cSatFile* file = (cSatFile*)data;
    cSat* sat = cManager<cSat>::create();

    if ((u32)sat < 0x100000 || (u32)sat > 0x7FFFFFF) {
        return NULL;
    }
    sat->field_0x64 = 0;
    if (file->type != 0xFF && (s8)file->type < 0) {
        file = ((cSatHeader*)file)->getSat(no);
    }
    sat->init(file, pos ? *pos : vecZero, ang ? *ang : vecZero);
    return sat;
}

/* A model made of four corners and a height: four walls, a box, or only a floor */
cSat* cSatMgr::create(const tagVec* pos, const tagVec* ang, const tagVec* corner, float height, u32 attr, u32 type)
{
    cSatFile* file;

    if (type & 0x200) {
        file = makeFloor(corner, attr);
    } else if (type & 0x100) {
        file = makeBox(corner, height, attr);
    } else {
        file = makeWall(corner, height, attr);
    }
    if (file == NULL) {
        return NULL;
    }
    cSat* sat = create((u32)file, type, pos, ang, 0);
    if (sat) {
        sat->flag |= 2;
    } else {
        Mem_free(file);
    }
    return sat;
}

int cSatMgr::polySphereCk(tagVec* from, tagVec* to, float r, u32 attr, tagVec* normal, u32 flag)
{
    Vec a;
    Vec b;
    int hit = 0;

    for (u32 i = 0; i < getArrayNum(); i++) {
        cSat* sat = fastAt(i);
        if (sat->isAlive()) {
            cSatBlock* block = sat->block;
            memset(ck_flag, 0, (sat->poly_num + 7) / 8);
            PSMTXMultVec(sat->inv_mat, (Vec*)from, &a);
            PSMTXMultVec(sat->inv_mat, (Vec*)to, &b);
            if (satSphereCk(sat, block, &a, &b, r, attr, normal, flag)) {
                PSMTXMultVec(sat->mat, &b, (Vec*)to);
                if (normal) {
                    PSMTXMultVecSR(sat->mat, (Vec*)normal, (Vec*)normal);
                }
                hit = 1;
            }
        }
    }
    return hit;
}

static int satSphereCk(cSat* sat, cSatBlock* block, tagVec* from, tagVec* to, float r, u32 attr, tagVec* normal, u32 flag)
{
    int hit = 0;

    for (; block; block = block->next) {
        if (block->hitCheckSphere(*from, *to, r)) {
            if (block->flag & 1) {
                if (satSphereCk(sat, block->child(), from, to, r, attr, normal, flag)) {
                    hit = 1;
                }
            } else {
                if (blockSphereCk(sat, block, from, to, r, attr, normal, flag)) {
                    hit = 1;
                }
            }
        }
    }
    return hit;
}

static int blockSphereCk(cSat* sat, cSatBlock* block, tagVec* from, tagVec* to, float r, u32 attr, tagVec* normal, u32 flag)
{
    int hit = 0;
    int start;
    int end;

    if (attr & 0x40) {
        start = 0;
        end = block->floor_num + block->slope_num;
    } else if (attr & 0x80) {
        start = block->floor_num + block->slope_num;
        end = start + block->wall_num;
    } else {
        start = 0;
        end = block->floor_num + block->slope_num + block->wall_num;
    }
    u16* no = &block->poly[start];
    for (int i = start; i < end; i++, no++) {
        SAT_POLY* poly = &sat->poly[*no];
        if (!getCkFlag(*no)) {
            setCkFlag(*no);
            if (At_poly_sphere_ck(sat, (u16*)poly, from, to, r, attr, flag)) {
                hit = 1;
                if (normal) {
                    *normal = *(tagVec*)&sat->normal[sat->poly[*no].normal];
                }
            }
        }
    }
    return hit;
}

static inline void rotNormal(const Mtx m, Vec v, Vec* normal)
{
    PSMTXMultVecSR(m, &v, normal);
}

int cSatMgr::hitCheck(const tagVec& from, tagVec& to, tagVec* pos, tagVec* normal, u32 attr, u32 flag)
{
    if (pos == NULL && normal == NULL) {
        return hitCheck3(from, to, attr, flag);
    }

    tagVec* n;
    int hit = hitCheck2(from, to, pos, &n, attr, flag);
    if (normal && hit) {
        rotNormal(ck_sat->mat, (Vec){ n->x, n->y, n->z, 1.0f }, (Vec*)normal);
    }
    return hit;
}

int cSatMgr::hitCheck2(const tagVec& from, tagVec& to, tagVec* pos, tagVec** normal, u32 attr, u32 flag)
{
    Vec hit;
    Vec a;
    Vec b;
    Vec c;
    Vec d;
    tagVec* n;
    int ret = 0;

    SEck = field_0x1c;
    hit = to;
    for (u32 i = 0; i < getArrayNum(); i++) {
        cSat* sat = fastAt(i);
        if (sat->isAlive()) {
            cSatBlock* block = sat->block;
            memset(ck_flag, 0, (sat->poly_num >> 3) + 1);
            PSMTXMultVec(sat->inv_mat, (Vec*)&from, &a);
            PSMTXMultVec(sat->inv_mat, (Vec*)&to, &b);
            PSMTXMultVec(sat->inv_mat, &hit, &c);
            int attr2 = satLineCk(sat, block, &a, &b, attr, flag, &c, &n);
            if (attr2) {
                PSMTXMultVec(sat->inv_mat, &hit, &d);
                if (GetDistance(&a, &c) < GetDistance(&a, &d)) {
                    PSMTXMultVec(sat->mat, &b, (Vec*)&to);
                    ret = attr2;
                    PSMTXMultVec(sat->mat, &c, &hit);
                    ck_sat = sat;
                }
            }
        }
    }
    if (pos) {
        *pos = hit;
    }
    if (ret && normal) {
        *normal = n;
    }
    return ret;
}

/* Only whether something is hit, not where */
int cSatMgr::hitCheck3(const tagVec& from, tagVec& to, u32 attr, u32 flag)
{
    Vec hit;
    Vec a;
    Vec b;
    int ret = 0;

    SEck = field_0x1c;
    hit = to;
    for (u32 i = 0; i < getArrayNum(); i++) {
        cSat* sat = fastAt(i);
        if (sat->isAlive()) {
            cSatBlock* block = sat->block;
            memset(ck_flag, 0, (sat->poly_num >> 3) + 1);
            PSMTXMultVec(sat->inv_mat, (Vec*)&from, &a);
            PSMTXMultVec(sat->inv_mat, (Vec*)&to, &b);
            satLineCk2(sat, block, &a, &b, attr, flag, &ret);
            if (ret) {
                break;
            }
        }
    }
    return ret;
}

static int satLineCk(cSat* sat, cSatBlock* block, const tagVec* from, const tagVec* to, u32 attr, u32 flag, tagVec* hit, tagVec** normal)
{
    Vec mid;
    Vec half;
    Vec abs_half;
    int ret = 0;

    PSVECAdd((Vec*)from, (Vec*)to, &mid);
    PSVECScale(&mid, &mid, 0.5f);
    PSVECSubtract((Vec*)from, &mid, &half);
    abs_half.x = ABSF(half.x);
    abs_half.y = ABSF(half.y);
    abs_half.z = ABSF(half.z);
    mid.y = half.y = abs_half.y = 0.0f;
    for (; block; block = block->next) {
        if (block->lineOverlap(mid, half, abs_half)) {
            int r;
            if (block->flag & 1) {
                r = satLineCk(sat, block->child(), from, to, attr, flag, hit, normal);
                if (r) {
                    ret = r;
                }
            } else {
                r = blockLineCk(sat, block, from, to, attr, flag, hit, normal);
                if (r) {
                    ret = r;
                }
            }
        }
    }
    return ret;
}

/* The nearest hit in one box; "hit" is the end of the line, or the nearest hit so far */
static int blockLineCk(cSat* sat, cSatBlock* block, const tagVec* from, const tagVec* to, u32 attr, u32 flag, tagVec* hit, tagVec** normal)
{
    Vec pos;
    int ret = 0;
    int start;
    int end;

    if (attr & 0x40) {
        start = 0;
        end = block->floor_num + block->slope_num;
    } else if (attr & 0x80) {
        start = block->floor_num + block->slope_num;
        end = start + block->wall_num;
    } else {
        start = 0;
        end = block->floor_num + block->slope_num + block->wall_num;
    }
    float dist = GetDistance((Vec*)from, (Vec*)hit);
    int num = end - start;
    u16* no = &block->poly[start];
    no--;
    while (num--) {
        no++;
        SAT_POLY* poly = &sat->poly[*no];
        u8* p = &ck_flag[*no >> 3];
        int bit = 1 << (*no & 7);
        if (!(*p & bit)) {
            *p |= bit;
            int r = At_poly_line_ck(sat, &pos, (u16*)poly, from, to, attr, flag);
            if (r && GetDistance((Vec*)from, &pos) < dist) {
                *hit = pos;
                ret = r;
                dist = GetDistance((Vec*)from, (Vec*)hit);
                if (normal) {
                    *normal = (tagVec*)&sat->normal[sat->poly[*no].normal];
                }
            }
        }
    }
    return ret;
}

static void satLineCk2(cSat* sat, cSatBlock* block, const tagVec* from, const tagVec* to, u32 attr, u32 flag, int* hit)
{
    Vec mid;
    Vec half;
    Vec abs_half;

    PSVECAdd((Vec*)from, (Vec*)to, &mid);
    PSVECScale(&mid, &mid, 0.5f);
    PSVECSubtract((Vec*)from, &mid, &half);
    abs_half.x = ABSF(half.x);
    abs_half.y = ABSF(half.y);
    abs_half.z = ABSF(half.z);
    mid.y = half.y = abs_half.y = 0.0f;
    for (; block; block = block->next) {
        if (block->lineOverlap(mid, half, abs_half)) {
            if (block->flag & 1) {
                if (*hit == 0) {
                    satLineCk2(sat, block->child(), from, to, attr, flag, hit);
                }
            } else {
                if (*hit == 0) {
                    blockLineCk2(sat, block, from, to, attr, flag, hit);
                }
            }
        }
    }
}

static void blockLineCk2(cSat* sat, cSatBlock* block, const tagVec* from, const tagVec* to, u32 attr, u32 flag, int* hit)
{
    Vec pos;
    int start;
    int end;

    if (attr & 0x40) {
        start = 0;
        end = block->floor_num + block->slope_num;
    } else if (attr & 0x80) {
        start = block->floor_num + block->slope_num;
        end = start + block->wall_num;
    } else {
        start = 0;
        end = block->floor_num + block->slope_num + block->wall_num;
    }
    int num = end - start;
    u16* no = &block->poly[start];
    no--;
    while (num--) {
        no++;
        SAT_POLY* poly = &sat->poly[*no];
        u8* p = &ck_flag[*no >> 3];
        int bit = 1 << (*no & 7);
        if (!(*p & bit)) {
            *p |= bit;
            int r = At_poly_line_ck(sat, &pos, (u16*)poly, from, to, attr, flag);
            if (r) {
                *hit = r;
                return;
            }
        }
    }
}

void cSatMgr::destroy(cSat* sat)
{
    if ((u32)sat < 0x100000 || (u32)sat > 0x7FFFFFF) {
        return;
    }
    if (sat->flag & 2) {
        Mem_free(sat->file);
    }
    cManager<cSat>::destroy(sat);
}

int cSatMgr::construct(cSat* sat, u32 id)
{
    new (sat) cSat;
    return 1;
}

void cSat::init(cSatFile* sat_file, const tagVec& pos, const tagVec& ang)
{
    flag = 4;
    *this = *sat_file;
    setCoord(pos, ang);
    blockInit(block);
}

void cSat::setCoord(const tagVec& pos, const tagVec& ang)
{
    RotMatrix(mat, (const Vec&)ang);
    TransMatrix(mat, (const Vec&)pos);
    PSMTXInverse(mat, inv_mat);
}

void cSat::setMatrix(const float (*m)[4])
{
    memcpy(mat, m, sizeof(Mtx));
    PSMTXInverse(mat, inv_mat);
}

cSat& cSat::operator=(cSatFile& f)
{
    vertex_num = f.vertex_num;
    poly_num = f.poly_num;
    normal_num = f.normal_num;
    edge_num = f.edge_num;
    floor_num = f.floor_num;
    slope_num = f.slope_num;
    wall_num = f.wall_num;
    block_num = f.block_num;
    vertex = f.getVertexPtr();
    normal = vertex + vertex_num;
    edge = normal + normal_num;
    poly = (SAT_POLY*)(edge + edge_num);
    block = (cSatBlock*)(poly + poly_num);
    file = &f;
    field_0x64 = 0;
    return *this;
}

/* The offsets to the next boxes become pointers */
void cSat::blockInit(cSatBlock* p)
{
    if ((u32)p->next >= 0x100000 && (u32)p->next <= 0x7FFFFFF) {
        return;
    }
    do {
        if (p->flag & 1) {
            blockInit(p->child());
        }
        if (p->next) {
            p->next = (cSatBlock*)((u32)p + (u32)p->next);
        }
        p = p->next;
    } while (p);
}

SAT_VEC* cSatFile::getVertexPtr()
{
    return (SAT_VEC*)(this + 1);
}

cSatFile* cSatHeader::getSat(u8 no)
{
    return (cSatFile*)((u32)this + offset[no]);
}

/* Four walls around four corners */
static cSatFile* makeWall(const tagVec* pos, float height, u32 attr)
{
    /* Four walls: 0 to 3 = the corners on the ground, 4 to 7 = above them */
    static const SAT_POLY wall_poly[8] = {
        { { 5, 2, 1 }, 0, { 0, 1, 2 }, 0, 0 },
        { { 2, 5, 6 }, 0, { 3, 4, 5 }, 0, 0 },
        { { 3, 4, 0 }, 1, { 6, 7, 8 }, 0, 0 },
        { { 3, 7, 4 }, 1, { 9, 10, 11 }, 0, 0 },
        { { 0, 4, 1 }, 2, { 12, 13, 14 }, 0, 0 },
        { { 1, 4, 5 }, 2, { 15, 16, 17 }, 0, 0 },
        { { 2, 7, 3 }, 3, { 18, 19, 20 }, 0, 0 },
        { { 2, 6, 7 }, 3, { 21, 22, 23 }, 0, 0 },
    };
    u32 size = sizeof(cSatFile) + 36 * sizeof(SAT_VEC) + 8 * sizeof(SAT_POLY) + sizeof(cSatBlock) + 6 * sizeof(u16);
    cSatFile* file = (cSatFile*)mem_alloc(size, NULL, 0, true, 13, 16);
    u32 i;

    file->type = 0xFF;
    file->vertex_num = 8;
    file->normal_num = 4;
    file->edge_num = 24;
    file->poly_num = 8;
    file->floor_num = 0;
    file->slope_num = 0;
    file->wall_num = 8;
    file->block_num = 1;

    SAT_VEC* vertex = (SAT_VEC*)(file + 1);
    vertex[0].x = pos[0].x;
    vertex[0].y = pos[0].y;
    vertex[0].z = pos[0].z;
    vertex[1].x = pos[1].x;
    vertex[1].y = pos[1].y;
    vertex[1].z = pos[1].z;
    vertex[2].x = pos[2].x;
    vertex[2].y = pos[2].y;
    vertex[2].z = pos[2].z;
    vertex[3].x = pos[3].x;
    vertex[3].y = pos[3].y;
    vertex[3].z = pos[3].z;
    vertex[4].x = pos[0].x;
    vertex[4].y = pos[0].y + height;
    vertex[4].z = pos[0].z;
    vertex[5].x = pos[1].x;
    vertex[5].y = pos[1].y + height;
    vertex[5].z = pos[1].z;
    vertex[6].x = pos[2].x;
    vertex[6].y = pos[2].y + height;
    vertex[6].z = pos[2].z;
    vertex[7].x = pos[3].x;
    vertex[7].y = pos[3].y + height;
    vertex[7].z = pos[3].z;

    SAT_VEC* normal = vertex + 8;
    for (i = 0; i < 4; i++) {
        Vec a;
        Vec b;
        Vec to;
        Vec from;
        Vec n;
        SAT_VEC* v1 = &vertex[wall_poly[i * 2].vertex[1]];
        SAT_VEC* v0 = &vertex[wall_poly[i * 2].vertex[0]];
        SAT_VEC* v2 = &vertex[wall_poly[i * 2].vertex[2]];

        to.x = v1->x;
        to.y = v1->y;
        to.z = v1->z;
        from.x = v0->x;
        from.y = v0->y;
        from.z = v0->z;
        PSVECSubtract(&to, &from, &a);
        to.x = v2->x;
        to.y = v2->y;
        to.z = v2->z;
        PSVECSubtract(&to, &from, &b);
        PSVECCrossProduct(&a, &b, &n);
        VECNormalize(&n, &n);
        normal[i].x = n.x;
        normal[i].y = n.y;
        normal[i].z = n.z;
    }

    SAT_VEC* edge = normal + 4;
    for (i = 0; i < 8; i++) {
        SAT_VEC* v1 = &vertex[wall_poly[i].vertex[1]];
        SAT_VEC* v0 = &vertex[wall_poly[i].vertex[0]];
        SAT_VEC* v2 = &vertex[wall_poly[i].vertex[2]];

        edge->x = v1->x - v0->x;
        edge->y = v1->y - v0->y;
        edge->z = v1->z - v0->z;
        edge++;
        edge->x = v2->x - v1->x;
        edge->y = v2->y - v1->y;
        edge->z = v2->z - v1->z;
        edge++;
        edge->x = v0->x - v2->x;
        edge->y = v0->y - v2->y;
        edge->z = v0->z - v2->z;
        edge++;
    }

    SAT_POLY* poly = (SAT_POLY*)edge;
    memcpy(poly, wall_poly, sizeof(wall_poly));
    for (i = 0; i < 8; i++) {
        poly[i].attr = attr;
    }

    cSatBlock* block = (cSatBlock*)(poly + 8);
    block->pos.x = vertex[0].x;
    block->pos.y = vertex[0].y;
    block->pos.z = vertex[0].z;
    block->size.x = vertex[0].x;
    block->size.y = vertex[0].y;
    block->size.z = vertex[0].z;
    for (i = 1; i < 4; i++) {
        if (vertex[i].x < block->pos.x) {
            block->pos.x = vertex[i].x - 10.0f;
        }
        if (vertex[i].z < block->pos.z) {
            block->pos.z = vertex[i].z - 10.0f;
        }
        if (vertex[i].x > block->size.x) {
            block->size.x = vertex[i].x + 10.0f;
        }
        if (vertex[i].z > block->size.z) {
            block->size.z = vertex[i].z + 10.0f;
        }
    }
    block->size.x -= block->pos.x;
    block->size.z -= block->pos.z;
    block->floor_num = 0;
    block->slope_num = 0;
    block->wall_num = 8;
    block->flag = 0;
    block->next = NULL;
    for (i = 0; i < 8; i++) {
        block->poly[i] = i;
    }
    return file;
}

/* A box on four corners */
static cSatFile* makeBox(const tagVec* pos, float height, u32 attr)
{
    /* The four walls, a top and a bottom */
    static const SAT_POLY box_poly[12] = {
        { { 4, 6, 5 }, 0, { 0, 1, 2 }, 0, 0 },
        { { 6, 4, 7 }, 0, { 3, 4, 5 }, 0, 0 },
        { { 0, 1, 2 }, 1, { 6, 7, 8 }, 0, 0 },
        { { 0, 2, 3 }, 1, { 9, 10, 11 }, 0, 0 },
        { { 5, 2, 1 }, 2, { 12, 13, 14 }, 0, 0 },
        { { 2, 5, 6 }, 2, { 15, 16, 17 }, 0, 0 },
        { { 3, 4, 0 }, 3, { 18, 19, 20 }, 0, 0 },
        { { 3, 7, 4 }, 3, { 21, 22, 23 }, 0, 0 },
        { { 0, 4, 1 }, 4, { 24, 25, 26 }, 0, 0 },
        { { 1, 4, 5 }, 4, { 27, 28, 29 }, 0, 0 },
        { { 2, 7, 3 }, 5, { 30, 31, 32 }, 0, 0 },
        { { 2, 6, 7 }, 5, { 33, 34, 35 }, 0, 0 },
    };
    u32 size = sizeof(cSatFile) + 50 * sizeof(SAT_VEC) + 12 * sizeof(SAT_POLY) + sizeof(cSatBlock) + 10 * sizeof(u16);
    cSatFile* file = (cSatFile*)mem_alloc(size, NULL, 0, true, 13, 16);
    u32 i;

    file->type = 0xFF;
    file->vertex_num = 8;
    file->normal_num = 6;
    file->edge_num = 36;
    file->poly_num = 12;
    file->floor_num = 0;
    file->slope_num = 4;
    file->wall_num = 8;
    file->block_num = 1;

    SAT_VEC* vertex = (SAT_VEC*)(file + 1);
    vertex[0].x = pos[0].x;
    vertex[0].y = pos[0].y;
    vertex[0].z = pos[0].z;
    vertex[1].x = pos[1].x;
    vertex[1].y = pos[1].y;
    vertex[1].z = pos[1].z;
    vertex[2].x = pos[2].x;
    vertex[2].y = pos[2].y;
    vertex[2].z = pos[2].z;
    vertex[3].x = pos[3].x;
    vertex[3].y = pos[3].y;
    vertex[3].z = pos[3].z;
    vertex[4].x = pos[0].x;
    vertex[4].y = pos[0].y + height;
    vertex[4].z = pos[0].z;
    vertex[5].x = pos[1].x;
    vertex[5].y = pos[1].y + height;
    vertex[5].z = pos[1].z;
    vertex[6].x = pos[2].x;
    vertex[6].y = pos[2].y + height;
    vertex[6].z = pos[2].z;
    vertex[7].x = pos[3].x;
    vertex[7].y = pos[3].y + height;
    vertex[7].z = pos[3].z;

    SAT_VEC* normal = vertex + 8;
    for (i = 0; i < 6; i++) {
        Vec a;
        Vec b;
        Vec to;
        Vec from;
        Vec n;
        SAT_VEC* v1 = &vertex[box_poly[i * 2].vertex[1]];
        SAT_VEC* v0 = &vertex[box_poly[i * 2].vertex[0]];
        SAT_VEC* v2 = &vertex[box_poly[i * 2].vertex[2]];

        to.x = v1->x;
        to.y = v1->y;
        to.z = v1->z;
        from.x = v0->x;
        from.y = v0->y;
        from.z = v0->z;
        PSVECSubtract(&to, &from, &a);
        to.x = v2->x;
        to.y = v2->y;
        to.z = v2->z;
        PSVECSubtract(&to, &from, &b);
        PSVECCrossProduct(&a, &b, &n);
        VECNormalize(&n, &n);
        normal[i].x = n.x;
        normal[i].y = n.y;
        normal[i].z = n.z;
    }

    SAT_VEC* edge = normal + 6;
    for (i = 0; i < 12; i++) {
        SAT_VEC* v1 = &vertex[box_poly[i].vertex[1]];
        SAT_VEC* v0 = &vertex[box_poly[i].vertex[0]];
        SAT_VEC* v2 = &vertex[box_poly[i].vertex[2]];

        edge->x = v1->x - v0->x;
        edge->y = v1->y - v0->y;
        edge->z = v1->z - v0->z;
        edge++;
        edge->x = v2->x - v1->x;
        edge->y = v2->y - v1->y;
        edge->z = v2->z - v1->z;
        edge++;
        edge->x = v0->x - v2->x;
        edge->y = v0->y - v2->y;
        edge->z = v0->z - v2->z;
        edge++;
    }

    SAT_POLY* poly = (SAT_POLY*)edge;
    memcpy(poly, box_poly, sizeof(box_poly));
    for (i = 0; i < 12; i++) {
        poly[i].attr = attr;
    }

    cSatBlock* block = (cSatBlock*)(poly + 12);
    block->pos.x = vertex[0].x;
    block->pos.y = vertex[0].y;
    block->pos.z = vertex[0].z;
    block->size.x = vertex[0].x;
    block->size.y = vertex[0].y;
    block->size.z = vertex[0].z;
    for (i = 1; i < 4; i++) {
        if (vertex[i].x < block->pos.x) {
            block->pos.x = vertex[i].x - 10.0f;
        }
        if (vertex[i].z < block->pos.z) {
            block->pos.z = vertex[i].z - 10.0f;
        }
        if (vertex[i].x > block->size.x) {
            block->size.x = vertex[i].x + 10.0f;
        }
        if (vertex[i].z > block->size.z) {
            block->size.z = vertex[i].z + 10.0f;
        }
    }
    block->size.x -= block->pos.x;
    block->size.z -= block->pos.z;
    block->floor_num = 0;
    block->slope_num = 4;
    block->wall_num = 8;
    block->flag = 0;
    block->next = NULL;
    for (i = 0; i < 12; i++) {
        block->poly[i] = i;
    }
    return file;
}

/* A floor between four corners */
static cSatFile* makeFloor(const tagVec* pos, u32 attr)
{
    /* Only the ground */
    static const SAT_POLY floor_poly[2] = {
        { { 0, 2, 1 }, 0, { 0, 1, 2 }, 0, 0 },
        { { 2, 0, 3 }, 0, { 3, 4, 5 }, 0, 0 },
    };
    u32 size = sizeof(cSatFile) + 11 * sizeof(SAT_VEC) + 2 * sizeof(SAT_POLY) + sizeof(cSatBlock);
    cSatFile* file = (cSatFile*)mem_alloc(size, NULL, 0, true, 13, 16);
    u32 i;

    file->type = 0xFF;
    file->vertex_num = 4;
    file->normal_num = 1;
    file->edge_num = 6;
    file->poly_num = 2;
    file->floor_num = 2;
    file->slope_num = 0;
    file->wall_num = 0;
    file->block_num = 1;

    SAT_VEC* vertex = (SAT_VEC*)(file + 1);
    vertex[0].x = pos[0].x;
    vertex[0].y = pos[0].y;
    vertex[0].z = pos[0].z;
    vertex[1].x = pos[1].x;
    vertex[1].y = pos[1].y;
    vertex[1].z = pos[1].z;
    vertex[2].x = pos[2].x;
    vertex[2].y = pos[2].y;
    vertex[2].z = pos[2].z;
    vertex[3].x = pos[3].x;
    vertex[3].y = pos[3].y;
    vertex[3].z = pos[3].z;

    SAT_VEC* normal = vertex + 4;
    for (i = 0; i < 1; i++) {
        Vec a;
        Vec b;
        Vec to;
        Vec from;
        Vec n;
        SAT_VEC* v1 = &vertex[floor_poly[i * 2].vertex[1]];
        SAT_VEC* v0 = &vertex[floor_poly[i * 2].vertex[0]];
        SAT_VEC* v2 = &vertex[floor_poly[i * 2].vertex[2]];

        to.x = v1->x;
        to.y = v1->y;
        to.z = v1->z;
        from.x = v0->x;
        from.y = v0->y;
        from.z = v0->z;
        PSVECSubtract(&to, &from, &a);
        to.x = v2->x;
        to.y = v2->y;
        to.z = v2->z;
        PSVECSubtract(&to, &from, &b);
        PSVECCrossProduct(&a, &b, &n);
        VECNormalize(&n, &n);
        normal[i].x = n.x;
        normal[i].y = n.y;
        normal[i].z = n.z;
    }

    SAT_VEC* edge = normal + 1;
    for (i = 0; i < 2; i++) {
        SAT_VEC* v1 = &vertex[floor_poly[i].vertex[1]];
        SAT_VEC* v0 = &vertex[floor_poly[i].vertex[0]];
        SAT_VEC* v2 = &vertex[floor_poly[i].vertex[2]];

        edge->x = v1->x - v0->x;
        edge->y = v1->y - v0->y;
        edge->z = v1->z - v0->z;
        edge++;
        edge->x = v2->x - v1->x;
        edge->y = v2->y - v1->y;
        edge->z = v2->z - v1->z;
        edge++;
        edge->x = v0->x - v2->x;
        edge->y = v0->y - v2->y;
        edge->z = v0->z - v2->z;
        edge++;
    }

    SAT_POLY* poly = (SAT_POLY*)edge;
    memcpy(poly, floor_poly, sizeof(floor_poly));
    for (i = 0; i < 2; i++) {
        poly[i].attr = attr;
    }

    cSatBlock* block = (cSatBlock*)(poly + 2);
    block->pos.x = vertex[0].x;
    block->pos.y = vertex[0].y;
    block->pos.z = vertex[0].z;
    block->size.x = vertex[0].x;
    block->size.y = vertex[0].y;
    block->size.z = vertex[0].z;
    for (i = 1; i < 4; i++) {
        if (vertex[i].x < block->pos.x) {
            block->pos.x = vertex[i].x - 10.0f;
        }
        if (vertex[i].z < block->pos.z) {
            block->pos.z = vertex[i].z - 10.0f;
        }
        if (vertex[i].x > block->size.x) {
            block->size.x = vertex[i].x + 10.0f;
        }
        if (vertex[i].z > block->size.z) {
            block->size.z = vertex[i].z + 10.0f;
        }
    }
    block->size.x -= block->pos.x;
    block->size.z -= block->pos.z;
    block->floor_num = 2;
    block->slope_num = 0;
    block->wall_num = 0;
    block->flag = 0;
    block->next = NULL;
    for (i = 0; i < 2; i++) {
        block->poly[i] = i;
    }
    return file;
}

/* Moves a model with all its parts */
void at_pos_calc(cModel* model, tagVec& move)
{
    cParts* p = model->parts;

    if (PSVECMag((Vec*)&move) != 0.0f) {
        PSVECAdd(&model->pos, (Vec*)&move, &model->pos);
        for (; p; p = p->next_parts) {
            PSVECAdd(&p->world, (Vec*)&move, &p->world);
            p->field_0x10[3][0] += move.x;
            p->field_0x10[3][1] += move.y;
            p->field_0x10[3][2] += move.z;
        }
        model->field_0x10[3][0] = model->pos.x;
        model->field_0x10[3][1] = model->pos.y;
        model->field_0x10[3][2] = model->pos.z;
        model->motion.field_0x70 = model->pos;
    } else {
        model->field_0x10[3][0] = model->pos.x;
        model->field_0x10[3][1] = model->pos.y;
        model->field_0x10[3][2] = model->pos.z;
    }
}
