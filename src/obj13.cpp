#include "obj13.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em.h"
#include "em_atck.h"
#include "dmg.h"
#include "em_window.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "sub.h"
#include "vu0math.h"

/* How much higher and further back its upper end is with each piece */
#define LADDER_STEP_Y 533.3329f
#define LADDER_STEP_Z -194.1173f

static void Ladder_Stand(cObjLadder* obj);
static void Ladder_Fall(cObjLadder* obj);
static void Ladder_Down(cObjLadder* obj);
static void Ladder_Reset(cObjLadder* obj);
static void Ladder_AtariCk(cObjLadder* obj);
static void Ladder_ClimbCk(cObjLadder* obj);
static void Ladder_ClimbAct(cObjLadder* obj);
static void Ladder_PlClimb(cPlayer* pl);
static void Ladder_SubClimb();
static void Ladder_ClimbCamera(cPlayer* pl);
static void Ladder_PushCk(cObjLadder* obj);
static void Ladder_PushAct(cObjLadder* obj);
static void Ladder_PlPush(cPlayer* pl);
static void Ladder_PushCamera(cPlayer* pl);
static void Ladder_ResetCk(cObjLadder* obj);
static void Ladder_ResetAct(cObjLadder* obj);
static void Ladder_PlReset(cPlayer* pl);
static void Ladder_ResetCamera(cPlayer* pl);

static void (*Ladder_move_tbl[])(cObjLadder*) = {
    Ladder_Stand,
    Ladder_Fall,
    Ladder_Down,
    Ladder_Reset,
};

cObjLadder* SetLadder(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 no)
{
    cObjLadder* obj;
    LADDER_WORK* wk;
    cParts* parts;
    u16* flg = GetEtcFlgPtr(no, pG->room_no);

    if (flg && *flg & 1) {
        return NULL;
    }
    obj = (cObjLadder*)ObjMgr.create(cObjMgr::ID_LADDER);
    if (obj == NULL) {
        return NULL;
    }
    wk = &obj->wk;
    wk->no = no;
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 5000.0f, 5000.0f }, 16);
    obj->atari_info.init(0.0f, 1000.0f, -700.0f, 330.0f, 600.0f, 600.0f, 1000.0f, 0, 2, 0);
    obj->atari_info.flag = (obj->atari_info.flag & ~0x100) | 8;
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
    }
    parts = obj->getPartsPtr(0);
    parts->ang.x = RAD(-110.0f);
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    wk->status = LADDER_STAND;
    wk->num = 6;
    wk->pos = obj->pos;
    wk->ang = obj->ang.y;
    wk->climb_wait = 0;
    wk->reset_wait = 0;
    wk->timer = 0;
    obj->field_0x11d = 0;
    wk->camera = -1;
    wk->field_0x08 = 0;
    wk->other = NULL;
    return obj;
}

void cObjLadder::move()
{
    cObjLadder* obj = this;
    LADDER_WORK* wk = &obj->wk;

    if (wk->climb_wait) {
        wk->climb_wait--;
    }
    if (wk->reset_wait) {
        wk->reset_wait--;
    }
    if (wk->flag & 2) {
        obj->atari_info.offOba();
        if (wk->other) {
            wk->other->atari_info.offOba();
        }
    } else {
        Ladder_move_tbl[obj->r_no[1]](obj);
        obj->atari_info.move();
    }
}

static void Ladder_Stand(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;
    cParts* parts;

    obj->pos = wk->pos;
    obj->ang.x = 0.0f;
    obj->ang.y = wk->ang;
    obj->ang.z = 0.0f;
    parts = obj->getPartsPtr(0);
    parts->ang.x = RAD(-110.0f);
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    obj->matUpdate();
    Ladder_AtariCk(obj);
    Ladder_ClimbCk(obj);
    Ladder_PushCk(obj);
    wk->flag &= ~4;
    obj->atari_info.onOba();
    if (wk->other) {
        wk->other->atari_info.onOba();
    }
}

static void Ladder_Fall(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;
    Vec pos;

    wk->status = LADDER_RESET;
    switch (obj->r_no[2]) {
    case 0:
        obj->r_no[2]++;
    case 1:
        if (wk->timer && --wk->timer == 0) {
            wk->status = LADDER_FALL2;
        }
        if (obj->motion.data) {
            if (obj->motion.field_0xcc & 1) {
                SndCall(6, 0x3F, &obj->pos, 0, 0, NULL);
            }
            if (MotionMove(obj, NULL)) {
                wk->status = LADDER_DOWN;
                obj->r_no[0] = 1;
                obj->r_no[1] = 2;
                obj->r_no[2] = 0;
                obj->r_no[3] = 0;
            }
        }
        break;
    }
    obj->partsWorldCalc();
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(obj->field_0x10, &pos, &pos);
    pos.y = obj->pos.y;
    DmgMgr.set((DMG_TYPE)3, 2, &pos, 1500.0f, 1000.0f);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 2000.0f;
    PSMTXMultVec(obj->field_0x10, &pos, &pos);
    pos.y = obj->pos.y;
    DmgMgr.set((DMG_TYPE)3, 2, &pos, 1500.0f, 1000.0f);
    Ladder_AtariCk(obj);
    obj->atari_info.offOba();
    if (wk->other) {
        wk->other->atari_info.offOba();
    }
}

static void Ladder_Down(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;

    wk->status = LADDER_DOWN;
    obj->matUpdate();
    Ladder_ResetCk(obj);
    Ladder_AtariCk(obj);
    obj->atari_info.offOba();
    if (wk->other) {
        wk->other->atari_info.offOba();
    }
}

static void Ladder_Reset(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;

    wk->status = LADDER_RESET;
    switch (obj->r_no[2]) {
    case 0:
        obj->r_no[2]++;
    case 1:
        if (obj->motion.data) {
            if (obj->motion.field_0xcc & 1) {
                SndCall(6, 0x41, &obj->pos, 0, 0, NULL);
                obj->breakWindow();
            }
            if (MotionMove(obj, NULL)) {
                wk->status = LADDER_STAND;
                obj->r_no[0] = 1;
                obj->r_no[1] = 0;
                obj->r_no[2] = 0;
                obj->r_no[3] = 0;
            }
        }
        break;
    }
    obj->partsWorldCalc();
    Ladder_AtariCk(obj);
    obj->atari_info.offOba();
    if (wk->other) {
        wk->other->atari_info.offOba();
    }
}

int cObjLadder::getStatus()
{
    return wk.status;
}

int cObjLadder::getType()
{
    return field_0x11d;
}

int cObjLadder::ckClimb()
{
    LADDER_WORK* w = &wk;

    if (w->status) {
        return 0;
    }
    if (w->climb_wait) {
        return 0;
    }
    if (!(w->flag & 2)) {
        return 1;
    }
    return 0;
}

void cObjLadder::setClimb()
{
    wk.climb_wait = 90;
}

int cObjLadder::getLadderNum()
{
    return wk.num;
}

void cObjLadder::setLadderInfo(u32 num, u8 type)
{
    wk.num = num;
    field_0x11d = type;
}

void cObjLadder::setStand()
{
    wk.status = LADDER_STAND;
    r_no[0] = 1;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjLadder::setDowned()
{
    LADDER_WORK* w = &wk;
    cParts* p;

    w->status = LADDER_DOWN;
    atari_info.offOba();
    if (w->other) {
        w->other->atari_info.offOba();
    }
    p = getPartsPtr(0);
    p->ang.x = 0.0f;
    p->ang.y = 0.0f;
    p->ang.z = 0.0f;
    r_no[0] = 1;
    r_no[1] = 2;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjLadder::setDown(u32 mot, u32 seq)
{
    LADDER_WORK* w = &wk;

    w->status = LADDER_FALL;
    w->timer = 17;
    atari_info.offOba();
    if (w->other) {
        w->other->atari_info.offOba();
    }
    MotionSetCore(this, &motion, (void*)mot, (void*)seq, 0, 1, 0);
    r_no[0] = 1;
    r_no[1] = 1;
    r_no[2] = 0;
    r_no[3] = 0;
}

/* It falls from the angle it has now. */
void cObjLadder::setDown2()
{
    LADDER_WORK* w = &wk;
    void* mot;
    void* seq;
    cParts* p;
    int frame;

    w->status = LADDER_FALL2;
    w->timer = 0;
    mot = w->motion[10];
    seq = w->motion[15];
    p = getPartsPtr(0);
    frame = 0;
    if (p->ang.x > RAD(-90.0f)) {
        frame = 4;
    }
    if (p->ang.x > RAD(-80.0f)) {
        frame = 6;
    }
    if (p->ang.x > RAD(-70.0f)) {
        frame = 8;
    }
    if (p->ang.x > RAD(-60.0f)) {
        frame = 10;
    }
    if (p->ang.x > RAD(-50.0f)) {
        frame = 11;
    }
    if (p->ang.x > RAD(-40.0f)) {
        frame = 12;
    }
    if (p->ang.x > RAD(-30.0f)) {
        frame = 13;
    }
    if (p->ang.x > RAD(-20.0f)) {
        frame = 14;
    }
    atari_info.offOba();
    if (w->other) {
        w->other->atari_info.offOba();
    }
    MotionSetCore(this, &motion, mot, seq, 0, 1, frame);
    r_no[0] = 1;
    r_no[1] = 1;
    r_no[2] = 0;
    r_no[3] = 0;
}

int cObjLadder::ckReset()
{
    LADDER_WORK* w = &wk;

    if (w->status != LADDER_DOWN) {
        return 0;
    }
    if (w->reset_wait) {
        return 0;
    }
    return 1;
}

void cObjLadder::setReset(u32 type)
{
    LADDER_WORK* w = &wk;

    w->status = LADDER_RESET;
    switch (type) {
    case 0:
    default:
        MotionSetCore(this, &motion, w->motion[6], w->motion[11], 0, 1, 0);
        break;
    case 1:
        MotionSetCore(this, &motion, w->motion[8], w->motion[13], 0, 1, 0);
        break;
    }
    r_no[0] = 1;
    r_no[1] = 3;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObjLadder::setTransOld()
{
    LADDER_WORK* w = &wk;

    if (w->flag & 2) {
        w->flag |= 8;
    } else {
        w->flag &= ~8;
    }
}

void cObjLadder::getTransOld()
{
    if (wk.flag & 8) {
        setOff();
    } else {
        setOn();
    }
}

void cObjLadder::setOff()
{
    wk.flag |= 2;
    be_flag &= ~2;
}

void cObjLadder::setOn()
{
    wk.flag &= ~2;
    be_flag |= 2;
}

int cObjLadder::ckTrans()
{
    if (!(wk.flag & 2)) {
        return 1;
    }
    return 0;
}

void cObjLadder::setResetReserve()
{
    wk.reset_wait = 60;
}

static void Ladder_AtariCk(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;

    obj->atari_info.offOba();
    if (wk->other) {
        wk->other->atari_info.offOba();
    }
    if (wk->status == LADDER_STAND) {
        obj->atari_info.onOba();
        if (wk->other) {
            wk->other->atari_info.onOba();
        }
    }
}

/* Is the player in front of its lower end? */
static void Ladder_ClimbCk(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;
    bool none = !(wk->flag & 1);
    Mtx m;
    Vec vec;

    if (none) {
        return;
    }
    if (wk->status != LADDER_STAND) {
        return;
    }
    if (wk->climb_wait) {
        return;
    }
    if (pPL->r_no[0]) {
        return;
    }
    if (ABSF(Muku2(pPL->ang.y, obj->ang.y, PI)) < PI / 2.0f) {
        return;
    }
    PSMTXRotRad(m, 'y', obj->ang.y);
    TransMatrix(m, obj->pos);
    PSMTXInverse(m, m);
    PSMTXMultVec(m, &pPL->pos, &vec);
    if (vec.z > 1000.0f) {
        return;
    }
    if (vec.z < -500.0f) {
        return;
    }
    if (vec.x > 800.0f) {
        return;
    }
    if (vec.x < -800.0f) {
        return;
    }
    if (ABSF(vec.y) > 500.0f) {
        return;
    }
    ActBtn.set((ACTION_TYPE)8, (SCE_PRIORITY)5, (void*)Ladder_ClimbAct, obj, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
}

static void Ladder_ClimbAct(cObjLadder* obj)
{
    obj->setClimb();
    SetPlDamage((cEm*)obj, Ladder_PlClimb);
}

/* A step of the player; Ashley's armour sounds too. */
#define LADDER_SE(no)                                       \
    SndCall(6, no, &pl->pos, 0, 0, NULL);                   \
    if (pG->field_0x7eea == 1 && pG->field_0x7eed == 2) {   \
        SndCall(8, 0x53, &pl->pos, pl->id, 0, NULL);        \
    }

static void Ladder_PlClimb(cPlayer* pl)
{
    cObjLadder* obj = (cObjLadder*)pl->field_0x490;
    LADDER_WORK* wk = &obj->wk;
    Mtx m;
    Vec vec;
    f32 floor;

    pl->field_0x480 = pPL->field_0x490->field_0x480;
    STA_ON(STATUS_FLAG_2D);
    pl->dmg_info.set(0, 15);
    switch (pl->r_no[2]) {
    case 0:
        PSMTXRotRad(m, 'y', obj->ang.y);
        TransMatrix(m, obj->pos);
        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = 300.0f;
        PSMTXMultVec(m, &vec, &pl->pos);
        pl->ang.y = obj->ang.y + PI;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, wk->motion[0], NULL, 5, 1, 0);
        pl->atari_info.off();
        pl->field_0x4d0 = obj->getLadderNum();
        pl->be_flag &= ~0x10;
        if (wk->camera != -1) {
            CamCtrl.CutCall(wk->camera);
        }
        pl->r_no[2]++;
    case 1:
        if (pl->motion.field_0xd4 > 9.7f && pl->motion.field_0xd4 < 10.3f) {
            LADDER_SE(0x43);
        }
        if (pl->motion.field_0xd4 > 17.7f && pl->motion.field_0xd4 < 18.3f) {
            LADDER_SE(0x42);
        }
        if (MotionMove(pl, NULL)) {
            pl->field_0x4d0 -= 4;
            if (pl->field_0x4d0 > 0) {
                pl->r_no[2]++;
            } else {
                pl->r_no[2] = 4;
            }
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, wk->motion[1], NULL, 5, 5, 0);
        pl->r_no[2]++;
    case 3:
        if (pl->motion.field_0xd4 > 11.7f && pl->motion.field_0xd4 < 12.3f) {
            LADDER_SE(0x43);
        }
        if (pl->motion.field_0xd4 > 21.7f && pl->motion.field_0xd4 < 22.3f) {
            LADDER_SE(0x42);
        }
        if (MotionMove(pl, NULL)) {
            pl->field_0x4d0 -= 2;
            if (pl->field_0x4d0 <= 0) {
                pl->r_no[2] = 4;
            }
        }
        break;
    case 4:
        if (obj->getType() == 1) {
            MotionSetCore(pl, &pl->motion, wk->motion[3], NULL, 5, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, wk->motion[2], NULL, 5, 1, 0);
        }
        if (wk->camera != -1) {
            CamCtrl.Comeback(0);
        }
        pl->field_0x4d0 = 0;
        pl->r_no[2]++;
    case 5:
        if (obj->getType() == 1) {
            if (pl->motion.field_0xd4 > -0.3f && pl->motion.field_0xd4 < 0.3f) {
                LADDER_SE(0x42);
            }
            if (pl->motion.field_0xd4 > 10.7f && pl->motion.field_0xd4 < 11.3f) {
                LADDER_SE(0x43);
            }
            if (pl->motion.field_0xd4 > 32.7f && pl->motion.field_0xd4 < 33.3f) {
                LADDER_SE(0x42);
            }
            if (pl->motion.field_0xd4 > 35.7f && pl->motion.field_0xd4 < 36.3f) {
                LADDER_SE(0x43);
            }
        } else {
            if (pl->motion.field_0xd4 > -0.3f && pl->motion.field_0xd4 < 0.3f) {
                LADDER_SE(0x42);
            }
            if (pl->motion.field_0xd4 > 10.7f && pl->motion.field_0xd4 < 11.3f) {
                LADDER_SE(0x43);
            }
            if (pl->motion.field_0xd4 > 24.7f && pl->motion.field_0xd4 < 25.3f) {
                LADDER_SE(0x42);
            }
            if (pl->motion.field_0xd4 > 34.7f && pl->motion.field_0xd4 < 35.3f) {
                LADDER_SE(0x43);
            }
        }
        pl->field_0x4d0++;
        if (obj->getType() != 1 && pl->field_0x4d0 >= 24) {
            floor = SatMgr.getFloor(&pl->pos, NULL, 600.0f, 100000.0f, 0);
            if (pl->pos.y < floor) {
                pl->pos.y = pl->pos.y * 0.9f + floor * 0.1f;
            }
        }
        if (MotionMove(pl, NULL)) {
            floor = SatMgr.getFloor(&pl->pos, NULL, 600.0f, 100000.0f, 0);
            if (pl->pos.y < floor) {
                pl->pos.y = floor;
            }
            pl->be_flag |= 0x10;
            EndPlDamage();
            pl->atari_info.flag |= 0x100;
            pl->atari_info.flag &= ~8;
        }
        break;
    }
    if (wk->camera == -1) {
        Ladder_ClimbCamera(pl);
    }
    pl->field_0x480 = pl->field_0x484;
}

/* Sends the partner up a ladder that is near her. */
int SubLadderClimbCk(cEm* em)
{
    cSubChar* sub = (cSubChar*)pSUB;
    int i;

    if (sub == NULL) {
        return 0;
    }
    if (sub->field_0x754 < 1000.0f) {
        return 0;
    }
    if (ABSF(sub->pos.y - sub->field_0x520.y) < 1000.0f) {
        return 0;
    }
    for (i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObjLadder* obj = (cObjLadder*)ObjMgr.fastAt(i);

        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != cObjMgr::ID_LADDER) {
            continue;
        }
        if (!obj->ckClimb()) {
            continue;
        }
        if (SquareDistance(&em->pos, &obj->pos) > 1000.0f * 1000.0f) {
            continue;
        }
        if (ABSF(Muku(&em->old_pos, &obj->pos, em->ang.y, PI)) > PI / 2.0f) {
            continue;
        }
        if (ABSF(em->pos.y - obj->pos.y) > 40000.0f) {
            continue;
        }
        obj->wk.flag |= 4;
        SetSubDamage((cEm*)obj, Ladder_SubClimb);
        obj->setClimb();
        return 1;
    }
    return 0;
}

/* Is a ladder near that does not stand? */
int SubLadderClimbCk2(cEm* em)
{
    int i;

    for (i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObjLadder* obj = (cObjLadder*)ObjMgr.fastAt(i);

        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != cObjMgr::ID_LADDER) {
            continue;
        }
        if (obj->getStatus() == LADDER_STAND) {
            continue;
        }
        if (SquareDistance(&em->pos, &obj->pos) > 1000.0f * 1000.0f) {
            continue;
        }
        if (ABSF(em->pos.y - obj->pos.y) > 40000.0f) {
            continue;
        }
        return 1;
    }
    return 0;
}

static void Ladder_SubClimb()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cObjLadder* obj = (cObjLadder*)sub->field_0x490;
    LADDER_WORK* wk = &obj->wk;
    Mtx m;
    Vec pos;
    Vec ang;
    f32 floor;

    wk->flag |= 4;
    sub->dmg_info.set(0, 2);
    switch (sub->r_no[2]) {
    case 0:
        PSMTXRotRad(m, 'y', obj->ang.y);
        TransMatrix(m, obj->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 300.0f;
        PSMTXMultVec(m, &pos, &pos);
        ang.x = ang.z = 0.0f;
        ang.y = obj->ang.y + PI;
        ang.y = LIMIT_ANGLE(ang.y);
        sub->field_0x6f0.set(sub, pos, ang, 10);
        MotionSetCore(sub, &sub->motion, wk->motion[16], NULL, 5, 1, 0);
        sub->atari_info.flag = (sub->atari_info.flag & ~0x100) | 8;
        sub->field_0x500 |= 0x20;
        sub->field_0x67c = obj->getLadderNum();
        sub->field_0x680 = 8;
        sub->r_no[2]++;
    case 1:
        if (sub->field_0x680) {
            sub->field_0x680--;
        } else {
            STA_ON(STATUS_FLAG_3C);
        }
        if (sub->motion.field_0xd4 > 8.7f && sub->motion.field_0xd4 < 9.3f) {
            SndCall(6, 0x46, &sub->pos, 0, 0, NULL);
            if (pG->field_0x7eed == 2 && sub->id == 3) {
                SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
            }
        }
        if (sub->motion.field_0xd4 > 17.7f && sub->motion.field_0xd4 < 18.3f) {
            SndCall(6, 0x45, &sub->pos, 0, 0, NULL);
            if (pG->field_0x7eed == 2 && sub->id == 3) {
                SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
            }
        }
        if (MotionMove(sub, NULL)) {
            sub->field_0x67c -= 4;
            if (sub->field_0x67c > 0) {
                sub->r_no[2]++;
            } else {
                sub->r_no[2] = 4;
            }
        }
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, wk->motion[17], NULL, 5, 5, 0);
        sub->r_no[2]++;
    case 3:
        STA_ON(STATUS_FLAG_3C);
        if (sub->motion.field_0xd4 > 11.7f && sub->motion.field_0xd4 < 12.3f) {
            SndCall(6, 0x46, &sub->pos, 0, 0, NULL);
            if (pG->field_0x7eed == 2 && sub->id == 3) {
                SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
            }
        }
        if (sub->motion.field_0xd4 > 20.7f && sub->motion.field_0xd4 < 21.3f) {
            SndCall(6, 0x45, &sub->pos, 0, 0, NULL);
            if (pG->field_0x7eed == 2 && sub->id == 3) {
                SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
            }
        }
        if (MotionMove(sub, NULL)) {
            sub->field_0x67c -= 2;
            if (sub->field_0x67c <= 0) {
                sub->r_no[2] = 4;
            }
        }
        break;
    case 4:
        if (obj->getType() == 1) {
            MotionSetCore(sub, &sub->motion, wk->motion[19], NULL, 5, 1, 0);
            sub->field_0x680 = 40;
        } else {
            MotionSetCore(sub, &sub->motion, wk->motion[18], NULL, 5, 1, 0);
            sub->field_0x680 = 35;
        }
        sub->field_0x67c = 0;
        sub->r_no[2]++;
    case 5:
        if (sub->field_0x680) {
            sub->field_0x680--;
            STA_ON(STATUS_FLAG_3C);
        }
        if (obj->getType() == 1) {
            if (sub->motion.field_0xd4 > 11.7f && sub->motion.field_0xd4 < 12.3f) {
                SndCall(6, 0x43, &sub->pos, 0, 0, NULL);
                if (pG->field_0x7eed == 2 && sub->id == 3) {
                    SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
                }
            }
            if (sub->motion.field_0xd4 > 22.7f && sub->motion.field_0xd4 < 23.3f) {
                SndCall(6, 0x45, &sub->pos, 0, 0, NULL);
                if (pG->field_0x7eed == 2 && sub->id == 3) {
                    SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
                }
            }
            if (sub->motion.field_0xd4 > 42.7f && sub->motion.field_0xd4 < 43.3f) {
                SndCall(6, 0x46, &sub->pos, 0, 0, NULL);
                sub->field_0x500 &= ~0x20;
                if (pG->field_0x7eed == 2 && sub->id == 3) {
                    SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
                }
            }
        } else {
            if (sub->motion.field_0xd4 > 11.7f && sub->motion.field_0xd4 < 12.3f) {
                SndCall(6, 0x43, &sub->pos, 0, 0, NULL);
                if (pG->field_0x7eed == 2 && sub->id == 3) {
                    SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
                }
            }
            if (sub->motion.field_0xd4 > 22.7f && sub->motion.field_0xd4 < 23.3f) {
                SndCall(6, 0x45, &sub->pos, 0, 0, NULL);
                if (pG->field_0x7eed == 2 && sub->id == 3) {
                    SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
                }
            }
            if (sub->motion.field_0xd4 > 35.7f && sub->motion.field_0xd4 < 36.3f) {
                SndCall(6, 0x46, &sub->pos, 0, 0, NULL);
                sub->field_0x500 &= ~0x20;
                if (pG->field_0x7eed == 2 && sub->id == 3) {
                    SndCall(8, 0x53, &sub->pos, sub->id, 0, NULL);
                }
            }
        }
        sub->field_0x67c++;
        if (obj->getType() != 1 && sub->field_0x67c >= 24) {
            floor = SatMgr.getFloor(&sub->pos, NULL, 600.0f, 100000.0f, 0);
            if (sub->pos.y < floor) {
                sub->pos.y = sub->pos.y * 0.9f + floor * 0.1f;
            }
        }
        if (MotionMove(sub, NULL)) {
            floor = SatMgr.getFloor(&sub->pos, NULL, 600.0f, 100000.0f, 0);
            if (sub->pos.y < floor) {
                sub->pos.y = floor;
            }
            EndSubDamage();
            sub->field_0x500 &= ~0x20;
            sub->atari_info.flag |= 0x100;
            sub->atari_info.flag &= ~8;
        }
        break;
    }
}

static CAMERA Ladder_climb_cam = { { { 0.0f } } };

/* Looks at the player from behind. */
static void Ladder_ClimbCamera(cPlayer* pl)
{
    GLOBAL_WORK* g = pG;
    Vec pos;
    Vec target;
    cParts* parts = pl->getPartsPtr(0);

    pos.x = 0.0f;
    pos.y = 300.0f;
    pos.z = -1800.0f;
    target.x = 0.0f;
    target.y = 300.0f;
    target.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    PSMTXMultVec(parts->field_0x10, &target, &target);
    PosToPos(&g->camera.target, &target, &Ladder_climb_cam.target, 1.0f);
    PosToPos(&g->camera.pos, &pos, &Ladder_climb_cam.pos, 1.0f);
    Ladder_climb_cam.up.x = 0.0f;
    Ladder_climb_cam.up.y = -1.0f;
    Ladder_climb_cam.up.z = 0.0f;
    Ladder_climb_cam.distance = SQRTF(SquareDistance(&Ladder_climb_cam.pos, &Ladder_climb_cam.target));
    Ladder_climb_cam.fovy = 55.0f;
    CameraSetOrientationUp(&Ladder_climb_cam);
    CamCtrl.SetExtraCamera(&Ladder_climb_cam);
}

/* Is the player at its upper end? */
static void Ladder_PushCk(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;
    bool none = !(wk->flag & 1);
    Mtx m;
    Vec vec;

    if (none) {
        return;
    }
    if (wk->status != LADDER_STAND) {
        return;
    }
    if (pPL->r_no[0]) {
        return;
    }
    if (ABSF(Muku2(pPL->ang.y, obj->ang.y, PI)) > PI / 2.0f) {
        return;
    }
    PSMTXRotRad(m, 'y', obj->ang.y);
    vec.x = 0.0f;
    vec.y = wk->num * LADDER_STEP_Y;
    vec.z = wk->num * LADDER_STEP_Z;
    PSMTXMultVecSR(m, &vec, &vec);
    PSVECAdd(&obj->pos, &vec, &vec);
    if (obj->field_0x11d == 1) {
        vec.y -= 1000.0f;
    }
    TransMatrix(m, vec);
    PSMTXInverse(m, m);
    PSMTXMultVec(m, &pPL->pos, &vec);
    if (vec.z < -1100.0f) {
        return;
    }
    if (vec.z > 600.0f) {
        return;
    }
    if (vec.x > 800.0f) {
        return;
    }
    if (vec.x < -800.0f) {
        return;
    }
    if (ABSF(vec.y) > 500.0f) {
        return;
    }
    if (wk->flag & 4) {
        ActBtn.set((ACTION_TYPE)0xA, (SCE_PRIORITY)5, (void*)Ladder_PushAct, obj, 0x20, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    } else {
        ActBtn.set((ACTION_TYPE)0xA, (SCE_PRIORITY)5, (void*)Ladder_PushAct, obj, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    }
}

static void Ladder_PushAct(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;

    if (!(wk->flag & 4)) {
        SetPlDamage((cEm*)obj, Ladder_PlPush);
        wk->climb_wait = 90;
    }
}

/* The player pushes it over. */
static void Ladder_PlPush(cPlayer* pl)
{
    cObjLadder* obj = (cObjLadder*)pl->field_0x490;
    LADDER_WORK* wk = &obj->wk;
    Mtx m;
    Vec vec;

    pl->field_0x480 = pPL->field_0x490->field_0x480;
    pl->dmg_info.set(0, 15);
    switch (pl->r_no[2]) {
    case 0:
        PSMTXRotRad(m, 'y', obj->ang.y);
        vec.x = 0.0f;
        vec.y = wk->num * LADDER_STEP_Y;
        vec.z = wk->num * LADDER_STEP_Z;
        PSMTXMultVecSR(m, &vec, &vec);
        PSVECAdd(&obj->pos, &vec, &vec);
        TransMatrix(m, vec);
        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = -700.0f;
        PSMTXMultVec(m, &vec, &vec);
        pl->pos.x = vec.x;
        pl->pos.z = vec.z;
        pl->ang.y = obj->ang.y;
        if (obj->getType() == 1) {
            MotionSetCore(pl, &pl->motion, wk->motion[5], NULL, 5, 1, 0);
            obj->setDown((u32)wk->motion[7], (u32)wk->motion[12]);
        } else {
            MotionSetCore(pl, &pl->motion, wk->motion[9], NULL, 5, 1, 0);
            obj->setDown((u32)wk->motion[10], (u32)wk->motion[14]);
        }
        pl->atari_info.off();
        pl->r_no[2]++;
    case 1:
        if (obj->getType() == 1) {
            if (pl->motion.field_0xd4 > 16.7f && pl->motion.field_0xd4 < 17.3f) {
                SndCall(6, 0x40, &pl->pos, 0, 0, NULL);
            }
        } else {
            if (pl->motion.field_0xd4 > 12.7f && pl->motion.field_0xd4 < 13.3f) {
                SndCall(6, 0x44, &pl->pos, 0, 0, NULL);
            }
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            pl->atari_info.on();
        }
        break;
    }
    Ladder_PushCamera(pl);
    pl->field_0x480 = pl->field_0x484;
}

static CAMERA Ladder_push_cam = { { { 0.0f } } };

static void Ladder_PushCamera(cPlayer* pl)
{
    GLOBAL_WORK* g = pG;
    Vec pos;
    Vec target;

    pos.x = 0.0f;
    pos.y = 2500.0f;
    pos.z = -500.0f;
    target.x = 0.0f;
    target.y = 1000.0f;
    target.z = 500.0f;
    PSMTXMultVec(pl->field_0x10, &pos, &pos);
    PSMTXMultVec(pl->field_0x10, &target, &target);
    PosToPos(&g->camera.target, &target, &Ladder_push_cam.target, 1.0f);
    PosToPos(&g->camera.pos, &pos, &Ladder_push_cam.pos, 1.0f);
    Ladder_push_cam.up.x = 0.0f;
    Ladder_push_cam.up.y = -1.0f;
    Ladder_push_cam.up.z = 0.0f;
    Ladder_push_cam.distance = SQRTF(SquareDistance(&Ladder_push_cam.pos, &Ladder_push_cam.target));
    Ladder_push_cam.fovy = 55.0f;
    CameraSetOrientationUp(&Ladder_push_cam);
    CamCtrl.SetExtraCamera(&Ladder_push_cam);
}

/* Is the player near when it lies? */
static void Ladder_ResetCk(cObjLadder* obj)
{
    LADDER_WORK* wk = &obj->wk;
    bool none = !(wk->flag & 1);

    if (none) {
        return;
    }
    if (wk->status != LADDER_DOWN) {
        return;
    }
    if (pPL->r_no[0]) {
        return;
    }
    if ((obj->pos.x - pPL->pos.x) * (obj->pos.x - pPL->pos.x) + (obj->pos.z - pPL->pos.z) * (obj->pos.z - pPL->pos.z) >
        1500.0f * 1500.0f) {
        return;
    }
    if (ABSF(obj->pos.y - pPL->pos.y) > 500.0f) {
        return;
    }
    ActBtn.set((ACTION_TYPE)0xB, (SCE_PRIORITY)5, (void*)Ladder_ResetAct, obj, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
}

static void Ladder_ResetAct(cObjLadder* obj)
{
    SetPlDamage((cEm*)obj, Ladder_PlReset);
    obj->setResetReserve();
}

/* The player puts it up again. */
static void Ladder_PlReset(cPlayer* pl)
{
    cObjLadder* obj = (cObjLadder*)pl->field_0x490;
    LADDER_WORK* wk = &obj->wk;
    Mtx m;
    Vec vec;

    pl->field_0x480 = pPL->field_0x490->field_0x480;
    pl->dmg_info.set(0, 15);
    switch (pl->r_no[2]) {
    case 0: {
        u32 flag;

        PSMTXRotRad(m, 'y', obj->ang.y);
        TransMatrix(m, obj->pos);
        if (Muku2(obj->ang.y, pl->ang.y, PI) < 0.0f) {
            flag = 1;
            vec.x = 890.014f;
            vec.y = 0.0f;
            vec.z = 1450.51f;
            pl->ang.y = obj->ang.y - PI / 2.0f;
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        } else {
            vec.x = -890.014f;
            vec.y = 0.0f;
            vec.z = 1450.51f;
            flag = 0x41;
            pl->ang.y = obj->ang.y + PI / 2.0f;
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        PSMTXMultVec(m, &vec, &pl->pos);
        MotionSetCore(pl, &pl->motion, wk->motion[4], NULL, 5, flag, 0);
        obj->setReset(0);
        pl->atari_info.flag |= 8;
        pl->r_no[2]++;
    }
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            pl->atari_info.flag &= ~8;
        }
        break;
    }
    Ladder_ResetCamera(pl);
    pl->field_0x480 = pl->field_0x484;
}

static CAMERA Ladder_reset_cam = { { { 0.0f } } };

static void Ladder_ResetCamera(cPlayer* pl)
{
    GLOBAL_WORK* g = pG;
    Vec pos;
    Vec target;

    pos.x = 0.0f;
    pos.y = 1300.0f;
    pos.z = -1000.0f;
    target.x = 0.0f;
    target.y = 1800.0f;
    target.z = 0.0f;
    PSMTXMultVec(pl->field_0x10, &pos, &pos);
    PSMTXMultVec(pl->field_0x10, &target, &target);
    PosToPos(&g->camera.target, &target, &Ladder_reset_cam.target, 1.0f);
    PosToPos(&g->camera.pos, &pos, &Ladder_reset_cam.pos, 1.0f);
    Ladder_reset_cam.up.x = 0.0f;
    Ladder_reset_cam.up.y = -1.0f;
    Ladder_reset_cam.up.z = 0.0f;
    Ladder_reset_cam.distance = SQRTF(SquareDistance(&Ladder_reset_cam.pos, &Ladder_reset_cam.target));
    Ladder_reset_cam.fovy = 55.0f;
    CameraSetOrientationUp(&Ladder_reset_cam);
    CamCtrl.SetExtraCamera(&Ladder_reset_cam);
}

void cObjLadder::setMotion(u32* data)
{
    LADDER_WORK* w = &wk;

    w->motion[0] = (void*)*data++;
    w->motion[1] = (void*)*data++;
    w->motion[2] = (void*)*data++;
    w->motion[3] = (void*)*data++;
    w->motion[4] = (void*)*data++;
    w->motion[5] = (void*)*data++;
    w->motion[6] = (void*)*data++;
    w->motion[7] = (void*)*data++;
    w->motion[8] = (void*)*data++;
    w->motion[9] = (void*)*data++;
    w->motion[10] = (void*)*data++;
    w->motion[11] = (void*)*data++;
    w->motion[12] = (void*)*data++;
    w->motion[13] = (void*)*data++;
    w->motion[14] = (void*)*data++;
    w->motion[15] = (void*)*data++;
    w->motion[16] = (void*)*data++;
    w->motion[17] = (void*)*data++;
    w->motion[18] = (void*)*data++;
    w->motion[19] = (void*)*data++;
    w->flag |= 1;
}

/* Is no ladder's upper end near? */
int LadderNearCk(tagVec* pos)
{
    int i;

    for (i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObjLadder* obj = (cObjLadder*)ObjMgr.fastAt(i);
        LADDER_WORK* wk = &obj->wk;
        Mtx m;
        Vec vec;

        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != cObjMgr::ID_LADDER) {
            continue;
        }
        if (wk->status != LADDER_STAND) {
            continue;
        }
        if (wk->flag & 2) {
            continue;
        }
        PSMTXRotRad(m, 'y', obj->ang.y);
        vec.x = 0.0f;
        vec.y = wk->num * LADDER_STEP_Y;
        vec.z = wk->num * LADDER_STEP_Z;
        PSMTXMultVecSR(m, &vec, &vec);
        PSVECAdd(&obj->pos, &vec, &vec);
        if (obj->field_0x11d == 1) {
            vec.y -= 1000.0f;
        }
        if (SquareDistance(pos, &vec) < 2000.0f * 2000.0f) {
            return 0;
        }
    }
    return 1;
}

/* Takes all ladders away for an event, and brings them back. */
void LadderEventTrans(bool on)
{
    int i;

    for (i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObjLadder* obj = (cObjLadder*)ObjMgr.fastAt(i);

        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != cObjMgr::ID_LADDER) {
            continue;
        }
        if (on == true) {
            obj->getTransOld();
        } else {
            obj->setTransOld();
            obj->setOff();
        }
    }
}

/* Breaks the window that its upper end falls against. */
void cObjLadder::breakWindow()
{
    LADDER_WORK* w = &wk;
    Mtx m;
    Vec vec;
    int i;

    PSMTXRotRad(m, 'y', ang.y);
    TransMatrix(m, pos);
    vec.x = 0.0f;
    vec.y = w->num * LADDER_STEP_Y;
    vec.z = w->num * LADDER_STEP_Z;
    PSMTXMultVec(m, &vec, &vec);
    if (field_0x11d == 1) {
        vec.y -= 1000.0f;
    }
    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);

        if (!em->isAlive()) {
            continue;
        }
        if (em->id != 0x56) {
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        if (((cEmWindow*)em)->ChkStatus() & 1) {
            continue;
        }
        if (SquareDistance(&em->pos, &vec) < 2000.0f * 2000.0f) {
            ((cEmWindow*)em)->SetBreakAll(&vec, 0, cEmWindow::EspBreakType_0);
        }
    }
}

void cObjLadder::setCamera(int no)
{
    wk.camera = no;
}
