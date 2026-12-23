/* What the things of a room that are made like enemies have in common. */
#include "em_obj.h"
#include "at_check.h"
#include "atari.h"
#include "math.h"
#include "motion.h"
#include "vu0math.h"

void cEmObj::EmObjInit()
{
    EM_OBJ_WORK* p = &wk;

    p->flag = 0;
    p->sat = NULL;
    p->eat = NULL;
    p->eff = 0xFF;
    p->etc = 0xFF;
}

void cEmObj::EmObjMove()
{
    EM_OBJ_WORK* p = &wk;

    RotMatrix(mat, ang);
    TransMatrix(mat, pos);
    ScaleMatrix(mat, sca);
    if (wk.flag & 1) {
        MotionMove(this, NULL);
    } else {
        partsMatCalc();
        motion.end_state = 0;
    }
    partsWorldCalc();
    if (p->flag & 2) {
        setSatMain();
    }
    if (p->flag & 4) {
        setEatMain();
    }
}

void cEmObj::setSat(float w, float h, float d, tagVec* pos, u32 attr, u32 flag, u32)
{
    EM_OBJ_WORK* p = &wk;

    if (pos) {
        p->sat_pos = *(Vec*)pos;
    }
    p->sat_size.x = w;
    p->sat_size.y = h;
    p->sat_size.z = d;
    p->sat_attr = attr;
    p->sat_flag = flag;
    wk.flag |= 2;
    setSatMain();
}

void cEmObj::setSatMain()
{
    EM_OBJ_WORK* p = &wk;
    Vec v[4];

    if (p->sat) {
        p->sat->flag &= ~4;
    }
    v[0].x = p->sat_pos.x - p->sat_size.x;
    v[0].y = p->sat_pos.y;
    v[0].z = p->sat_pos.z - p->sat_size.z;
    v[1].x = p->sat_pos.x + p->sat_size.x;
    v[1].y = p->sat_pos.y;
    v[1].z = p->sat_pos.z - p->sat_size.z;
    v[2].x = p->sat_pos.x + p->sat_size.x;
    v[2].y = p->sat_pos.y;
    v[2].z = p->sat_pos.z + p->sat_size.z;
    v[3].x = p->sat_pos.x - p->sat_size.x;
    v[3].y = p->sat_pos.y;
    v[3].z = p->sat_pos.z + p->sat_size.z;
    if (p->sat == NULL) {
        p->sat = SatMgr.create(&pos, &ang, v, p->sat_size.y, p->sat_attr, p->sat_flag);
    } else {
        p->sat->flag |= 4;
        p->sat->setCoord(pos, ang);
    }
}

void cEmObj::clrSat()
{
    if (wk.sat) {
        wk.sat->flag &= ~4;
    }
    wk.flag &= ~2;
}

void cEmObj::setEat(float w, float h, float d, tagVec* pos, u32 attr, u32 flag, u32)
{
    EM_OBJ_WORK* p = &wk;

    if (pos) {
        p->eat_pos = *(Vec*)pos;
    }
    p->eat_size.x = w;
    p->eat_size.y = h;
    p->eat_size.z = d;
    p->eat_attr = attr;
    p->eat_flag = flag;
    wk.flag |= 4;
    setEatMain();
}

void cEmObj::setEatMain()
{
    EM_OBJ_WORK* p = &wk;
    Vec v[4];

    if (p->eat) {
        p->eat->flag &= ~4;
    }
    v[0].x = p->eat_pos.x - p->eat_size.x;
    v[0].y = p->eat_pos.y;
    v[0].z = p->eat_pos.z - p->eat_size.z;
    v[1].x = p->eat_pos.x + p->eat_size.x;
    v[1].y = p->eat_pos.y;
    v[1].z = p->eat_pos.z - p->eat_size.z;
    v[2].x = p->eat_pos.x + p->eat_size.x;
    v[2].y = p->eat_pos.y;
    v[2].z = p->eat_pos.z + p->eat_size.z;
    v[3].x = p->eat_pos.x - p->eat_size.x;
    v[3].y = p->eat_pos.y;
    v[3].z = p->eat_pos.z + p->eat_size.z;
    if (p->eat == NULL) {
        p->eat = EatMgr.create(&pos, &ang, v, p->eat_size.y, p->eat_attr, p->eat_flag);
    } else {
        p->eat->flag |= 4;
        p->eat->setCoord(pos, ang);
    }
}

void cEmObj::clrEat()
{
    if (wk.eat) {
        wk.eat->flag &= ~4;
    }
    wk.flag &= ~4;
}

void cEmObj::setYarare(u32 parts, float w, float h, float d, tagVec* pos, u32 flag, u32 type)
{
    Vec v;

    if (pos == NULL) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
    } else {
        v.x = pos->x;
        v.y = pos->y;
        v.z = pos->z;
    }
    flag |= 1;
    if (type == 0) {
        YarareInitCube(this, v.x, v.y, v.z, w, h, d, parts, flag);
    } else {
        YarareInit(this, v.x, v.y, v.z, w, h, parts, flag);
    }
}

void cEmObj::setEff(u8 no)
{
    wk.eff = no;
}

u8 cEmObj::getEff()
{
    return wk.eff;
}

void cEmObj::setEtc(u8 no)
{
    wk.etc = no;
}

u8 cEmObj::getEtc()
{
    return wk.etc;
}
