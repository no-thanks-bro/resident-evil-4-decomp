#include "ctrl14.h"
#include "new.h"
#include "atari.h"
#include "eff_sys.h"
#include "em.h"
#include "est.h"
#include "global.h"
#include "obj.h"
#include "player.h"
#include "ps2snd.h"
#include "scr_smd.h"
#include "sub.h"
#include "vu0math.h"

/* The dragons that breathe fire: a body and a head of its own, and two more parts that move with them. */
enum {
    CTRL14_ID = 0x14,
    SE_BANK = 6
};

enum {
    DRAGON_MOVING = 0x1,
    DRAGON_MOVED = 0x2 /* in this frame */
};

struct CTRL14_WORK {
    cObj* obj[5];  /* 0x00: 0 = the body, 1 = the head */
    u8 type;       /* 0x14: which of the three */
    u8 eff_kind;   /* 0x15 */
    u8 flag;       /* 0x16 */
    int fire_time; /* 0x18: how long the fire still burns */
    int fire_wait; /* 0x1C: how long until it begins */
    cSat* eat[3];  /* 0x20 */
};

cCtrl* GetCtrlDragon(u32 type)
{
    cObj* obj[5];
    Vec pos;
    Vec ang;

    switch (type) {
    case 0:
        obj[0] = SmdGetObjPtr(0xA);
        obj[1] = SmdGetObjPtr(0xB);
        obj[3] = SmdGetObjPtr(0xD);
        obj[4] = SmdGetObjPtr(0xE);
        if (!obj[0]) {
            return NULL;
        }
        if (!obj[1]) {
            return NULL;
        }
        if (!obj[3]) {
            return NULL;
        }
        if (!obj[4]) {
            return NULL;
        }
        obj[0]->be_flag |= 0x20;
        obj[1]->be_flag |= 0x20;
        obj[3]->be_flag |= 0x20;
        obj[4]->be_flag |= 0x20;
        break;
    case 1:
        obj[0] = SmdGetObjPtr(0xF);
        obj[1] = SmdGetObjPtr(0x10);
        obj[3] = SmdGetObjPtr(0x12);
        obj[4] = SmdGetObjPtr(0x13);
        if (!obj[0]) {
            return NULL;
        }
        if (!obj[1]) {
            return NULL;
        }
        if (!obj[3]) {
            return NULL;
        }
        if (!obj[4]) {
            return NULL;
        }
        obj[0]->be_flag |= 0x20;
        obj[1]->be_flag |= 0x20;
        obj[3]->be_flag |= 0x20;
        obj[4]->be_flag |= 0x20;
        break;
    case 2:
        obj[0] = SmdGetObjPtr(0x14);
        obj[1] = SmdGetObjPtr(0x15);
        obj[3] = SmdGetObjPtr(0x16);
        obj[4] = SmdGetObjPtr(0x17);
        if (!obj[0]) {
            return NULL;
        }
        if (!obj[1]) {
            return NULL;
        }
        if (!obj[3]) {
            return NULL;
        }
        if (!obj[4]) {
            return NULL;
        }
        obj[0]->be_flag |= 0x20;
        obj[1]->be_flag |= 0x20;
        obj[3]->be_flag |= 0x20;
        obj[4]->be_flag |= 0x20;
        break;
    }

    cCtrl* ctrl = CtrlMgr.createBack(CTRL14_ID);
    if (!ctrl) {
        return NULL;
    }
    CTRL14_WORK* wk = (CTRL14_WORK*)ctrl->work;
    wk->obj[0] = obj[0];
    wk->obj[1] = obj[1];
    wk->obj[3] = obj[3];
    wk->obj[4] = obj[4];
    wk->type = type;
    wk->eff_kind = EspPullCoreKind();
    pos = wk->obj[1]->pos;
    ang = wk->obj[1]->ang;
    if (obj[0]) {
        wk->eat[0] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
    }
    wk->eat[1] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 2);
    wk->eat[2] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
    return ctrl;
}

void cCtrl14::move()
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;
    Vec pos;
    Vec ang;

    if (wk->fire_wait) {
        wk->fire_wait--;
        if (wk->fire_wait == 0) {
            EstSet(wk->obj[1], 0xFFFFFFFF, NULL, NULL, 1, 2, 0x201, wk->eff_kind, wk->obj[1], NULL);
            SndCall(SE_BANK, 2, &wk->obj[1]->pos, 0, 0, wk->obj[1]);
            wk->fire_time = 60;
        }
    }
    if (wk->fire_time) {
        wk->fire_time--;
        if (wk->fire_time == 0) {
            EffectEspgenDelete(0, wk->eff_kind, wk->obj[1]);
            EstSet(wk->obj[1], 0xFFFFFFFF, NULL, NULL, 1, 4, 0x201, 0, wk->obj[1], NULL);
        }
    }
    pos = wk->obj[1]->getPartsPtr(0)->world;
    ang = wk->obj[1]->ang;
    if (wk->obj[0]) {
        wk->eat[0]->setCoord(pos, ang);
    }
    wk->eat[1]->setCoord(pos, ang);
    wk->eat[2]->setCoord(pos, ang);

    if (wk->flag & DRAGON_MOVING) {
        if (!(wk->flag & DRAGON_MOVED)) {
            wk->flag &= ~DRAGON_MOVING;
            switch (wk->type) {
            case 0:
                SndCall(SE_BANK, 8, &wk->obj[1]->pos, 0, 0, wk->obj[1]);
                break;
            case 1:
                SndCall(SE_BANK, 10, &wk->obj[1]->pos, 0, 0, wk->obj[1]);
                break;
            case 2:
                SndCall(SE_BANK, 12, &wk->obj[1]->pos, 0, 0, wk->obj[1]);
                break;
            }
        }
    } else if (wk->flag & DRAGON_MOVED) {
        wk->flag |= DRAGON_MOVING;
        switch (wk->type) {
        case 0:
            SndCall(SE_BANK, 7, &wk->obj[1]->pos, 0, 0, wk->obj[1]);
            break;
        case 1:
            SndCall(SE_BANK, 9, &wk->obj[1]->pos, 0, 0, wk->obj[1]);
            break;
        case 2:
            SndCall(SE_BANK, 11, &wk->obj[1]->pos, 0, 0, wk->obj[1]);
            break;
        }
    }
    wk->flag &= ~DRAGON_MOVED;
}

void cCtrl14::getBaseMtx(Mtx m, u32 no)
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;

    if (wk->obj[no]) {
        PSMTXCopy(wk->obj[no]->field_0x10, m);
    }
}

void cCtrl14::getPos(Vec* pos)
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;

    if (wk->obj[1]) {
        *pos = wk->obj[1]->pos;
    }
}

float cCtrl14::getDir()
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;
    return wk->obj[1] ? wk->obj[1]->ang.y : 0.0f;
}

/* How far the head is turned against the body. */
float cCtrl14::getDir2()
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;
    if (!wk->obj[1]) {
        return 0.0f;
    }
    if (!wk->obj[0]) {
        return 0.0f;
    }
    return Muku2(wk->obj[0]->ang.y, wk->obj[1]->ang.y, 3.14159265f);
}

/* Move it to the side, as far as its room goes. */
void cCtrl14::addWidth(float width)
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;
    Vec move;
    Vec pos;

    if (wk->obj[0]) {
        move.x = width;
        move.y = 0.0f;
        move.z = 0.0f;
        PSMTXMultVecSR(wk->obj[0]->field_0x10, &move, &move);
        PSVECAdd(&wk->obj[0]->pos, &move, &pos);
        switch (wk->type) {
        case 0:
            if (pos.x > -6300.0f) {
                pos.x = -6300.0f;
            }
            if (pos.x < -65600.0f) {
                pos.x = -65600.0f;
            }
            break;
        case 1:
            if (pos.x > -32000.0f) {
                pos.x = -32000.0f;
            }
            if (pos.x < -65600.0f) {
                pos.x = -65600.0f;
            }
            break;
        case 2:
            return;
        }
        PSVECSubtract(&pos, &wk->obj[0]->pos, &move);
        move.y = 0.0f;
        if (wk->obj[0]) {
            PSVECAdd(&wk->obj[0]->pos, &move, &wk->obj[0]->pos);
        }
        if (wk->obj[1]) {
            PSVECAdd(&wk->obj[1]->pos, &move, &wk->obj[1]->pos);
        }
        if (wk->obj[3]) {
            PSVECAdd(&wk->obj[3]->pos, &move, &wk->obj[3]->pos);
        }
        if (wk->obj[4]) {
            PSVECAdd(&wk->obj[4]->pos, &move, &wk->obj[4]->pos);
        }
    }
}

void cCtrl14::addHeight(float height)
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;

    if (wk->type == 2) {
        if (wk->obj[0]->pos.y > 30000.0f && height > 0.0f) {
            return;
        }
    } else {
        if (wk->obj[0]->pos.y > 5000.0f && height > 0.0f) {
            return;
        }
    }
    if (wk->obj[0]) {
        wk->obj[0]->pos.y += height;
    }
    if (wk->obj[1]) {
        wk->obj[1]->pos.y += height;
    }
    if (wk->obj[3]) {
        wk->obj[3]->pos.y += height;
    }
    if (wk->obj[4]) {
        wk->obj[4]->pos.y += height;
    }
    height = ABSF(height);
    if (height > 1.0f) {
        wk->flag |= DRAGON_MOVED;
    }
}

/* Turn the head; the body lets it go an eighth of a turn. */
void cCtrl14::addDir(float dir)
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;

    if (wk->obj[1]) {
        wk->obj[1]->ang.y += dir;
        if (wk->obj[0]) {
            wk->obj[1]->ang.y = Muku2(wk->obj[0]->ang.y, wk->obj[1]->ang.y, 3.14159265f / 4.0f) + wk->obj[0]->ang.y;
            wk->obj[1]->ang.y = LIMIT_ANGLE(wk->obj[1]->ang.y);
        }
    }
}

void cCtrl14::setDir(float dir)
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;

    if (wk->obj[1] && wk->obj[0]) {
        wk->obj[1]->ang.y = dir + wk->obj[0]->ang.y;
        wk->obj[1]->ang.y = LIMIT_ANGLE(wk->obj[1]->ang.y);
    }
}

/* Turn the head back, a little in each frame. */
void cCtrl14::resetDir()
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;

    if (wk->obj[1]) {
        wk->obj[1]->ang.y += Muku2(wk->obj[1]->ang.y, wk->obj[0]->ang.y, 3.14159265f / 512.0f);
        wk->obj[1]->ang.y = LIMIT_ANGLE(wk->obj[1]->ang.y);
    }
}

void cCtrl14::setFire()
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;

    if (wk->obj[1]) {
        if (wk->fire_time) {
            wk->fire_time = 0;
            EffectEspgenDelete(0, wk->eff_kind, wk->obj[1]);
            EstSet(wk->obj[1], 0xFFFFFFFF, NULL, NULL, 1, 4, 0x201, 0, wk->obj[1], NULL);
        }
        wk->fire_wait = 30;
        EstSet(wk->obj[1], 0xFFFFFFFF, NULL, NULL, 1, 3, 0x201, wk->eff_kind, wk->obj[1], NULL);
        SndCall(SE_BANK, 1, &wk->obj[1]->pos, 0, 0, wk->obj[1]);
    }
}

/* Whether the point is in the fire. */
int cCtrl14::ckHitFire(Vec* pos)
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;
    Mtx inv;
    Vec v;

    if (!wk->obj[1]) {
        return 0;
    }
    if (wk->fire_time == 0) {
        return 0;
    }
    PSMTXInverse(wk->obj[1]->field_0x10, inv);
    PSMTXMultVec(inv, pos, &v);
    if (v.z < 5000.0f) {
        return 0;
    }
    if (v.z > 15000.0f) {
        return 0;
    }
    if (v.x < -1500.0f) {
        return 0;
    }
    if (v.x > 1500.0f) {
        return 0;
    }
    if (v.y < -5000.0f) {
        return 0;
    }
    if (v.y > 5000.0f) {
        return 0;
    }
    return 1;
}

/* Whether nothing stands in the way of the fire, on its left, in its middle or on its right. */
int cCtrl14::ckHitFireBlocked()
{
    CTRL14_WORK* wk = (CTRL14_WORK*)work;
    Vec from;
    Vec to;

    if (!wk->obj[1]) {
        return 0;
    }
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 6000.0f;
    to.x = -2000.0f;
    to.y = 0.0f;
    to.z = 15000.0f;
    PSMTXMultVec(wk->obj[1]->field_0x10, &from, &from);
    PSMTXMultVec(wk->obj[1]->field_0x10, &to, &to);
    from.y = pPL->pos.y + 1600.0f;
    to.y = pPL->pos.y + 1600.0f;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0x400000)) {
        return 0;
    }
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 6000.0f;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = 15000.0f;
    PSMTXMultVec(wk->obj[1]->field_0x10, &from, &from);
    PSMTXMultVec(wk->obj[1]->field_0x10, &to, &to);
    from.y = pPL->pos.y + 1600.0f;
    to.y = pPL->pos.y + 1600.0f;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0x400000)) {
        return 0;
    }
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 6000.0f;
    to.x = 2000.0f;
    to.y = 0.0f;
    to.z = 15000.0f;
    PSMTXMultVec(wk->obj[1]->field_0x10, &from, &from);
    PSMTXMultVec(wk->obj[1]->field_0x10, &to, &to);
    from.y = pPL->pos.y + 1600.0f;
    to.y = pPL->pos.y + 1600.0f;
    return EatMgr.hitCheck(from, to, NULL, NULL, 0, 0x400000) == 0;
}
