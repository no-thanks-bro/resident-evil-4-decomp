#include "dmg.h"
#include "sub.h"
#include "vu0math.h"

/* room for the members of each shape */
enum { DMG_WORK_SIZE = 0x100 };

cDmgMgr DmgMgr;

cDmgMgr::cDmgMgr() : cManager<cDmg>(sizeof(cDmg) + DMG_WORK_SIZE, 2)
{
}

int cDmgMgr::construct(cDmg* dmg, ID id)
{
    switch (id) {
    case ID_CYL:
    default:
        dmg = new (dmg) cDmgCyl;
        break;
    case ID_P4:
        dmg = new (dmg) cDmgP4;
        break;
    }
    dmg->id = id;
    return 1;
}

int cDmgMgr::construct(cDmg* dmg, u32 id)
{
    return construct(dmg, (ID)id);
}

void cDmgMgr::move()
{
    for (u32 i = 0; i < getArrayNum(); i++) {
        cDmg* dmg = fastAt(i);
        dieCheck();
        if (dmg->isAlive()) {
            if (--dmg->time == 0) {
                destroy(dmg);
            }
        }
    }
}

int cDmgMgr::set(DMG_TYPE type, u32 time, tagVec* pos, float radius, float height)
{
    cDmgCyl* dmg = (cDmgCyl*)create(ID_CYL);

    if (dmg == NULL) {
        return 0;
    }
    dmg->type = type;
    dmg->time = time;
    dmg->pos = *pos;
    dmg->radius = radius;
    dmg->height = height;
    return 1;
}

int cDmgMgr::set(DMG_TYPE type, u32 time, tagVec* point, float height)
{
    cDmgP4* dmg = (cDmgP4*)create(ID_P4);

    if (dmg == NULL) {
        return 0;
    }
    dmg->type = type;
    dmg->time = time;
    dmg->point[0] = point[0];
    dmg->point[1] = point[1];
    dmg->point[2] = point[2];
    dmg->point[3] = point[3];
    dmg->height = height;
    return 1;
}

/* Returns the kind of damage at a point, and the middle of its place. */
int cDmgMgr::hitCheck(tagVec* p, tagVec* center)
{
    for (u32 i = 0; i < getArrayNum(); i++) {
        cDmg* dmg = fastAt(i);
        if (dmg->isAlive() && dmg->hitCheck(p, center)) {
            return dmg->type;
        }
    }
    return 0;
}

int cDmgCyl::hitCheck(tagVec* p, tagVec* center)
{
    if (pos.y + height < p->y || pos.y - height > p->y) {
        return 0;
    }
    float x = p->x - pos.x;
    float z = p->z - pos.z;
    if (x * x + z * z > radius * radius) {
        return 0;
    }
    if (center) {
        *center = pos;
    }
    return type;
}

int cDmgP4::hitCheck(tagVec* p, tagVec* center)
{
    if (HitCheckPoint4(p, point)) {
        if (center) {
            center->x = 0.0f;
            center->y = 0.0f;
            center->z = 0.0f;
            for (u32 i = 0; i < 4; i++) {
                PSVECAdd(center, &point[i], center);
            }
            PSVECScale(center, center, 0.25f);
        }
        return type;
    }
    return 0;
}

void cDmg::beginEvent(u32)
{
    DmgMgr.destroy(this);
}
