#include "pl_push.h"
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "em_rack.h"
#include "global.h"
#include "include_asm.h"
#include "math.h"
#include "motion.h"
#include "pl_class.h"
#include "player.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"

enum {
    PUSH_DIR_0,
    PUSH_DIR_1,
    PUSH_DIR_2,
    PUSH_DIR_3,
    PUSH_DIR_NONE
};

enum { PUSH_PULL = 1 };

/* Looks for a rack in front of him, and at which side of it he stands. */
int cPlPush::catchCheck()
{
    static const Vec speed = { 0.0f, 0.0f, 300.0f };
    cEm* em = pl;
    Vec pos = em->pos;

    AddSpeed(em, speed);
    target = NULL;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* rack = EmMgr.fastAt(i);

        if (rack->isAlive()) {
            if (rack->id != 0x55 || rack->field_0x11d == 4 || rack->hp <= 0) {
                continue;
            }
            if (ABSF(pl->pos.y - rack->pos.y) > 500.0f) {
                continue;
            }
            Vec to;
            to.x = rack->pos.x;
            to.y = rack->pos.y + 300.0f;
            to.z = rack->pos.z;
            if (SatMgr.hitCheck(pl->getPartsPtr(0)->world, to, NULL, NULL, 0, 0x800)) {
                continue;
            }
            if (At_em_rect_rect_ck(pl, rack)) {
                target = (cEmRack*)rack;
                break;
            }
        }
    }
    em->pos = pos;
    if (target == NULL) {
        return 0;
    }

    Vec d;
    Vec ang;
    PSVECSubtract(&em->pos, &target->pos, &d);
    ang.x = 0.0f;
    ang.y = -target->ang.y;
    ang.z = 0.0f;
    RotVector(&d, &ang, &d);

    float w = target->atari_info.field_0x10;
    float h = target->atari_info.field_0x14;
    dir = PUSH_DIR_NONE;
    if (d.z < h && d.z > -h) {
        if (d.x > w) {
            dir = PUSH_DIR_3;
        } else if (d.x < -w) {
            dir = PUSH_DIR_1;
        }
    }
    if (d.x < w && d.x > -w) {
        if (d.z > h) {
            dir = PUSH_DIR_0;
        } else if (d.z < -h) {
            dir = PUSH_DIR_2;
        }
    }
    if (dir == PUSH_DIR_NONE || target->field_0xec0 & 0x20) {
        return 0;
    }
    field_0x08 = 0;
    return 1;
}

void cPlPush::pushTargetInit(u8 mode)
{
    MotionSetCore(target, &target->motion, (void*)PlData(89), NULL, 0, 5, 0);
    flag = mode;
}

/* Moves the target by a frame. 1 = it hits something and stands still */
int cPlPush::pushTarget()
{
    switch (dir) {
    case PUSH_DIR_0:
        target->ang.y += PI;
        break;
    case PUSH_DIR_1:
        target->ang.y += PI / 2;
        break;
    case PUSH_DIR_2:
        break;
    case PUSH_DIR_3:
        target->ang.y += PI * 1.5f;
        break;
    case PUSH_DIR_NONE:
        break;
    }
    target->ang.y = LIMIT_ANGLE(target->ang.y);
    RotMatrix(target->field_0x10, target->ang);
    MotionMove(target, NULL);
    switch (dir) {
    case PUSH_DIR_0:
        target->ang.y -= PI;
        break;
    case PUSH_DIR_1:
        target->ang.y -= PI / 2;
        break;
    case PUSH_DIR_2:
        break;
    case PUSH_DIR_3:
        target->ang.y -= PI * 1.5f;
        break;
    case PUSH_DIR_NONE:
        break;
    }
    target->ang.y = LIMIT_ANGLE(target->ang.y);

    int hit = target->adjustRange(dir) != 0;
    Vec pos = target->pos;
    EmAtCheck(target);
    if (pos.x != target->pos.x || pos.y != target->pos.y || pos.z != target->pos.z) {
        hit = 1;
    }
    if (scrHitCheck()) {
        hit = 1;
    }
    if (objHitCheck()) {
        hit = 1;
    }
    target->cCoord::matUpdate();
    target->partsWorldCalc();
    if (hit == 1) {
        target->motion.data = NULL;
    }
    return hit;
}

void cPlPush::stopTarget()
{
    target->motion.data = NULL;
}

/* Half the width and depth of the target as he sees it, and its direction */
void cPlPush::getWHY(float& w, float& h, float& y)
{
    float d = target->atari_info.field_0x14;
    float r = target->atari_info.field_0x10;
    u8 side;

    if (flag & PUSH_PULL) {
        switch (dir) {
        case PUSH_DIR_0:
        default:
            side = PUSH_DIR_2;
            break;
        case PUSH_DIR_1:
            side = PUSH_DIR_3;
            break;
        case PUSH_DIR_2:
            side = PUSH_DIR_0;
            break;
        case PUSH_DIR_3:
            side = PUSH_DIR_1;
            break;
        }
    } else {
        side = dir;
    }
    switch (side) {
    case PUSH_DIR_0:
        w = r;
        h = d;
        y = target->ang.y + PI;
        break;
    case PUSH_DIR_1:
        w = d;
        h = r;
        y = target->ang.y + PI / 2;
        break;
    case PUSH_DIR_2:
        w = r;
        h = d;
        y = target->ang.y;
        break;
    case PUSH_DIR_3:
        w = d;
        h = r;
        y = target->ang.y + PI * 1.5f;
        break;
    }
    y = LIMIT_ANGLE(y);
}

int cPlPush::scrHitCheck()
{
    float w;
    float h;
    float y;

    getWHY(w, h, y);
    h += 10.0f;
    if (emSandCheck(w, h, y, target->pos)) {
        return 1;
    }

    int hit = 0;
    if (scrHitCheckSub(w, h, y, target->pos, 1.0f)) {
        hit = 1;
    }
    if (scrHitCheckSub(w, h, y, target->pos, -1.0f)) {
        hit = 1;
    }
    return hit;
}

/* One of the front corners of the target against the walls: `side` is 1 or -1. */
int cPlPush::scrHitCheckSub(float w, float h, float y, tagVec& pos, float side)
{
    Vec from;
    Vec to;
    Vec ofs;
    Vec back;
    Vec cross;
    Vec ang;

    ang.x = 0.0f;
    ang.y = y;
    ang.z = 0.0f;
    from.x = -side * w;
    from.y = 100.0f;
    from.z = h;
    RotVector(&from, &ang, &from);
    PSVECAdd(&from, &pos, &from);
    to.x = side * w * 2.0f;
    to.y = 0.0f;
    to.z = 0.0f;
    RotVector(&to, &ang, &to);
    PSVECAdd(&to, &from, &to);

    int hit = SatMgr.hitCheck(from, to, &cross, NULL, 0, 0x800);
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = h * 2.0f;
    RotVector(&ofs, &ang, &ofs);
    if (hit & 0x1000000) {
        to = cross;
    } else {
        to = from;
    }
    PSVECSubtract(&to, &ofs, &from);
    if (SatMgr.hitCheck(from, to, &cross, NULL, 0, 0x800)) {
        PSVECSubtract(&cross, &to, &back);
        PSVECAdd(&pos, &back, &pos);
        return 1;
    }
    PSVECSubtract(&cross, &ofs, &ofs);
    if (SatMgr.hitCheck(ofs, cross, &to, NULL, 0, 0x800)) {
        PSVECSubtract(&to, &cross, &ofs);
        PSVECAdd(&pos, &ofs, &pos);
        return 1;
    }
    return 0;
}

/* Does someone stand in front of the target? */
int cPlPush::emSandCheck(float w, float h, float y, tagVec& pos)
{
    Vec from;
    Vec to;
    Vec ang;
    Vec cross;

    ang.x = 0.0f;
    ang.y = y;
    ang.z = 0.0f;
    from.x = -w;
    from.y = 300.0f;
    from.z = h + 200.0f;
    RotVector(&from, &ang, &from);
    PSVECAdd(&from, &pos, &from);
    to.x = w * 2.0f;
    to.y = 0.0f;
    to.z = 0.0f;
    RotVector(&to, &ang, &to);
    PSVECAdd(&to, &from, &to);
    return EmHitCheck(&cross, NULL, &from, &to, 2) != 0;
}

int cPlPush::objHitCheck()
{
    float w;
    float h;
    float y;
    int hit = 0;

    if (target->atari_info.flag & 0x200) {
        getWHY(w, h, y);
        h += 10.0f;
        target->atari_info.flag &= ~0x200;
        if (objHitCheckSub(w, h, y, target->pos, 1.0f)) {
            hit = 1;
        }
        if (objHitCheckSub(w, h, y, target->pos, -1.0f)) {
            hit = 1;
        }
        target->atari_info.flag |= 0x200;
    }
    return hit;
}

/* The same as scrHitCheckSub against the things that stand in the room */
int cPlPush::objHitCheckSub(float w, float h, float y, tagVec& pos, float side)
{
    Vec from;
    Vec to;
    Vec ofs;
    Vec back;
    Vec cross;
    Vec ang;

    ang.x = 0.0f;
    ang.y = y;
    ang.z = 0.0f;
    from.x = -side * w;
    from.y = 100.0f;
    from.z = h;
    RotVector(&from, &ang, &from);
    PSVECAdd(&from, &pos, &from);
    to.x = side * w * 2.0f;
    to.y = 0.0f;
    to.z = 0.0f;
    RotVector(&to, &ang, &to);
    PSVECAdd(&to, &from, &to);

    int hit = EmHitCheck(&cross, NULL, &from, &to, 1);
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = h * 2.0f;
    RotVector(&ofs, &ang, &ofs);
    if (hit) {
        PSVECSubtract(&to, &ofs, &from);
        if (EmHitCheck(&cross, NULL, &from, &to, 1)) {
            PSVECSubtract(&cross, &to, &back);
            PSVECAdd(&pos, &back, &pos);
            return 1;
        }
    }
    PSVECSubtract(&cross, &ofs, &ofs);
    if (EmHitCheck(&to, NULL, &ofs, &cross, 1)) {
        PSVECSubtract(&to, &cross, &ofs);
        PSVECAdd(&pos, &ofs, &pos);
        return 1;
    }
    return 0;
}

/* Turns the player to the target and keeps him at its side. */
int cPlPush::plAdjust()
{
    float y;

    if (target == NULL) {
        return 0;
    }
    switch (dir) {
    case PUSH_DIR_0:
        y = target->ang.y + PI;
        break;
    case PUSH_DIR_1:
        y = target->ang.y + PI / 2;
        break;
    case PUSH_DIR_2:
        y = target->ang.y;
        break;
    case PUSH_DIR_3:
        y = target->ang.y + PI * 1.5f;
        break;
    default:
        return 0;
    }
    pl->ang.y += Muku2(pl->ang.y, y, PI / 12);

    Mtx inv;
    Vec pos;
    float w;
    float h;
    float ang;

    getWHY(w, h, ang);
    PSMTXInverse(target->field_0x10, inv);
    PSMTXMultVec(inv, &pPL->pos, &pos);
    w -= 400.0f;
    if (w < 0.0f) {
        w = 0.0f;
    }
    w += 40.0f;
    h -= 400.0f;
    if (h < 0.0f) {
        h = 0.0f;
    }
    h += 40.0f;
    switch (dir) {
    case PUSH_DIR_0:
    case PUSH_DIR_2:
        if (pos.x > w) {
            pos.x -= 40.0f;
        } else if (pos.x < -w) {
            pos.x += 40.0f;
        }
        break;
    case PUSH_DIR_1:
    case PUSH_DIR_3:
        if (pos.z > w) {
            pos.z -= 40.0f;
        } else if (pos.z < -w) {
            pos.z += 40.0f;
        }
        break;
    case PUSH_DIR_NONE:
        return 0;
    }
    PSMTXMultVec(target->field_0x10, &pos, &pPL->pos);
    return 1;
}
