#include "obj_trolley.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em.h"
#include "em10.h"
#include "em_wep.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sscrn.h"
#include "sub.h"
#include "vu0math.h"

static void Trolley_Wait(cObjTrolley* obj);
static void Trolley_Run(cObjTrolley* obj);
static void Trolley_Crash(cObjTrolley* obj);
static void Trolley_SatOff(cObjTrolley* obj);
static void Trolley_SatSet(cObjTrolley* obj);
static void Trolley_JumpAct(cObjTrolley* obj);
static void Trolley_PlJump(cPlayer* pl);
static void Trolley_PlCrash(cPlayer* pl);
static void Trolley_MatSave(cObjTrolley* obj);
static int Trolley_RideCkOld(cObjTrolley* obj, tagVec* pos);
static int Trolley_RideCk(cObjTrolley* obj, tagVec* pos);
static void Trolley_MoveCalc(cObjTrolley* obj);
static void Trolley_Carry(cObjTrolley* obj, cEm* em);
static void Trolley_CarryPl(cObjTrolley* obj);
static void Trolley_CarryEm(cObjTrolley* obj);
static void Trolley_WepHitCk(cObjTrolley* obj);
static void Trolley_EmDie(cObjTrolley* obj);
static void Trolley_EmLost(cObjTrolley* obj);

/* The parts of the model that are the cars */
u8 Trolley_parts_tbl[3] = { 0, 4, 8 };

/* r_no[0] */
enum { TROLLEY_WAIT, TROLLEY_RUN, TROLLEY_CRASH };

#define TROLLEY_CAR_NUM 3

static void (*Trolley_move_tbl[])(cObjTrolley*) = {
    Trolley_Wait,
    Trolley_Run,
    Trolley_Crash,
};

Mtx Trolley_MatOld[TROLLEY_CAR_NUM]; /* the cars in the frame before */
Vec Trolley_vec[TROLLEY_CAR_NUM];    /* how far they have moved */
f32 Trolley_dir[TROLLEY_CAR_NUM];    /* and turned */

cObjTrolley* SetTrolley(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObjTrolley* obj = (cObjTrolley*)ObjMgr.create(cObjMgr::ID_TROLLEY);
    TROLLEY_WORK* wk = &obj->wk;
    u32 i;

    if (obj == NULL) {
        return NULL;
    }
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 5000.0f, 5000.0f }, 4);
    obj->atari_info.init(0.0f, 1000.0f, -700.0f, 350.0f, 700.0f, 700.0f, 1000.0f, 0, 2, 0);
    obj->atari_info.off();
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
    } else {
        obj->ang.x = 0.0f;
        obj->ang.y = 0.0f;
        obj->ang.z = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        wk->sat[i] = NULL;
        wk->eat[i] = NULL;
    }
    wk->ride = 0;
    for (i = 0; i < 9; i++) {
        wk->motion[i] = NULL;
    }
    obj->setRno(TROLLEY_WAIT, 0, 0, 0);
    Trolley_SatSet(obj);
    return obj;
}

void cObjTrolley::move()
{
    Trolley_SatOff(this);
    Trolley_move_tbl[r_no[0]](this);
}

static void Trolley_Wait(cObjTrolley* obj)
{
    TROLLEY_WORK* wk = &obj->wk;

    if (wk->motion[0]) {
        MotionSetCore(obj, &obj->motion, wk->motion[0], NULL, 0, 0x8001, 0);
        MotionMove(obj, NULL);
    } else {
        obj->matUpdate();
    }
    obj->partsWorldCalc();
    Trolley_MatSave(obj);
    Trolley_SatSet(obj);
    if (wk->flag & 1) {
        STA_ON(STATUS_FLAG_1A);
        wk->ride = 1;
        obj->r_no[0] = TROLLEY_RUN;
        obj->r_no[1] = 0;
        obj->r_no[2] = 0;
        obj->r_no[3] = 0;
    }
}

/* The ride: to the stop, on from there, and to the end of the rails, where the player must jump. */
static void Trolley_Run(cObjTrolley* obj)
{
    TROLLEY_WORK* wk = &obj->wk;

    Trolley_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        MotionSetCore(obj, &obj->motion, wk->motion[0], NULL, 0, 0x8001, 0);
        SndCall(6, 0, NULL, 0, 0, NULL);
        SndCall(6, 1, NULL, 0, 0, NULL);
        obj->r_no[2]++;
    case 1:
        if (MotionMove(obj, NULL)) {
            SndCall(6, 2, NULL, 0, 0, NULL);
            SndCall(6, 3, NULL, 0, 0, NULL);
            wk->flag |= 4;
            obj->r_no[2]++;
        }
        break;
    case 2:
        obj->r_no[2]++;
    case 3:
        MotionMove(obj, NULL);
        if (wk->flag & 2) {
            obj->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(obj, &obj->motion, wk->motion[1], NULL, 0, 0x8001, 0);
        SndCall(6, 0, NULL, 0, 0, NULL);
        SndCall(6, 1, NULL, 0, 0, NULL);
        wk->timer = 20;
        obj->r_no[3] = Rnd() & 1;
        obj->r_no[2]++;
    case 5:
        if (MotionMove(obj, NULL)) {
            if (wk->ride) {
                wk->ride = 0;
                SetPlDamage((cEm*)obj, Trolley_PlCrash);
                obj->setRno(TROLLEY_CRASH, 0, 0, 0);
                break;
            }
        }
        if (obj->motion.seq_frame > 2250.0f) {
            STA_ON(STATUS_FLAG_44);
        }
        if (obj->motion.seq_frame > 2300.0f) {
            EstSet(obj, -1, NULL, NULL, 1, 0x13, 0, 0, obj, NULL);
        }
        if (obj->motion.seq_frame > 2865.0f) {
            if (obj->r_no[3]) {
                ActBtn.set((ACTION_TYPE)0x1A, SCE_PRIORITY_11, (void*)Trolley_JumpAct, obj, 1,
                           (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_CALL, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)0x1A, SCE_PRIORITY_11, (void*)Trolley_JumpAct, obj, 1,
                           (ActionButton::DISP_FLAG)4, ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        break;
    }
    obj->partsWorldCalc();
    Trolley_MoveCalc(obj);
    if (wk->ride) {
        Trolley_CarryPl(obj);
    }
    Trolley_CarryEm(obj);
    Trolley_SatSet(obj);
    Trolley_WepHitCk(obj);
}

/* It falls down at the end of the rails; r_no[3]: the player has jumped. */
static void Trolley_Crash(cObjTrolley* obj)
{
    TROLLEY_WORK* wk = &obj->wk;

    Trolley_MatSave(obj);
    switch (obj->r_no[2]) {
    case 0:
        obj->pos.x = -201000.0f;
        obj->pos.y = -52400.0f;
        obj->pos.z = 78000.0f;
        obj->ang.y = 0.0f;
        if (obj->r_no[3]) {
            MotionSetCore(obj, &obj->motion, wk->motion[2], NULL, 0, 0x8001, 0);
        } else {
            MotionSetCore(obj, &obj->motion, wk->motion[3], NULL, 0, 0x8001, 0);
        }
        SndCall(6, 2, NULL, 0, 0, NULL);
        SndCall(6, 3, NULL, 0, 0, NULL);
        SndCall(6, 9, NULL, 0, 0, NULL);
        Trolley_EmDie(obj);
        obj->r_no[2]++;
    case 1:
        if (MotionMove(obj, NULL)) {
            Trolley_EmLost(obj);
            obj->be_flag &= ~BE_TRANS;
        }
        break;
    }
    obj->partsWorldCalc();
}

inline void Trolley_SatFlagOff(cSat* sat, u32 bit) { sat->flag &= ~bit; }

static void Trolley_SatOff(cObjTrolley* obj)
{
    TROLLEY_WORK* wk = &obj->wk;

    for (u32 i = 0; i < 5; i++) {
        if (wk->sat[i]) {
            Trolley_SatFlagOff(wk->sat[i], 4);
        }
        if (wk->eat[i]) {
            Trolley_SatFlagOff(wk->eat[i], 4);
        }
    }
}

/* Puts the hit models where the cars are now. */
static void Trolley_SatSet(cObjTrolley* obj)
{
    TROLLEY_WORK* wk = &obj->wk;

    for (u32 i = 0; i < TROLLEY_CAR_NUM; i++) {
        Vec pos;
        Vec ang;
        Vec dir;
        cParts* parts = obj->getPartsPtr(Trolley_parts_tbl[i]);
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        PSMTXMultVecSR(parts->mat, &dir, &dir);
        ang.x = 0.0f;
        ang.y = Vu0Atan2f(dir.x, dir.z);
        ang.z = 0.0f;
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->sat[i]) {
            wk->sat[i]->flag |= 4;
            wk->sat[i]->setCoord(pos, ang);
        } else {
            switch (i) {
            case 0:
            default:
                wk->sat[i] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
                break;
            case 1:
                wk->sat[i] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 2);
                break;
            case 2:
                wk->sat[i] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
                break;
            }
        }
        if (wk->eat[i]) {
            wk->eat[i]->flag |= 4;
            wk->eat[i]->setCoord(pos, ang);
        } else {
            switch (i) {
            case 0:
            default:
                wk->eat[i] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 6);
                break;
            case 1:
                wk->eat[i] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 5);
                break;
            case 2:
                wk->eat[i] = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 4);
                break;
            }
        }
    }
}

/* The button was pressed in time. */
static void Trolley_JumpAct(cObjTrolley* obj)
{
    obj->wk.ride = 0;
    SetPlDamage((cEm*)obj, Trolley_PlJump);
    obj->r_no[0] = TROLLEY_CRASH;
    obj->r_no[1] = 0;
    obj->r_no[2] = 0;
    obj->r_no[3] = 1;
}

/* The player jumps off, hangs on the edge, and climbs up or falls. */
static void Trolley_PlJump(cPlayer* pl)
{
    TROLLEY_WORK* wk = &((cObjTrolley*)pl->catch_em)->wk;
    cParts* parts = pl->getPartsPtr(4);

    pl->motion_data = pPL->catch_em->motion_data;
    SubScreenWait(15);
    pl->dmg_info.set(0, 15);
    switch (pl->r_no[2]) {
    case 0:
        pl->pos.x = -201027.56f;
        pl->pos.y = -51832.78f;
        pl->pos.z = 73851.43f;
        pl->ang.y = 0.0f;
        MotionSetCore(pl, &pl->motion, wk->motion[4], NULL, 0, 0x201, 0);
        pl->atari_info.off();
        pl->be_flag &= ~BE_FOOT_SHADOW;
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
            break;
        }
        if (pl->motion.seq_frame > 15.7f && pl->motion.seq_frame < 16.3f) {
            SndCall(1, 0x10, &parts->world, 0, 0, pl);
        }
        if (pl->motion.seq_frame > 23.7f && pl->motion.seq_frame < 24.3f) {
            SndCall(1, 0x34, &parts->world, 0, 0, pl);
        }
        if (pl->motion.seq_frame > 29.7f && pl->motion.seq_frame < 30.3f) {
            SndCall(1, 0x4F, &parts->world, 0, 0, pl);
        }
        break;
    case 2:
        pl->pos.x = -201073.98f;
        pl->pos.y = -52360.738f;
        pl->pos.z = 95662.8f;
        pl->ang.y = 0.0f;
        MotionSetCore(pl, &pl->motion, wk->motion[6], NULL, 0, 0x201, 0);
        PlGachaInit();
        pl->work0 = 90;
        pl->work1 = 10;
        if (pG->rank < 3) {
            pl->work1 = 5;
        }
        if (pG->rank >= 8) {
            pl->work1 = 15;
        }
        pl->r_no[2]++;
    case 3:
        ActBtn.set((ACTION_TYPE)0x19, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)2,
                   ACTION_FUNC_TYPE_CALL, NULL);
        if (Key.trg & 0x80000000 && pl->work1) {
            pl->work1--;
        }
        MotionMove(pl, NULL);
        if (pl->work0) {
            pl->work0--;
        } else if (pl->work1) {
            pl->r_no[2] = 6;
        } else {
            pl->r_no[2] = 4;
        }
        break;
    case 4:
        pl->pos.x = -201078.39f;
        pl->pos.y = -52361.7f;
        pl->pos.z = 95633.43f;
        pl->ang.y = 0.0f;
        STA_OFF(STATUS_FLAG_44);
        MotionSetCore(pl, &pl->motion, wk->motion[7], NULL, 0, 0x201, 0);
        pl->r_no[2]++;
        SndRoomStrStop(2);
        SndStrReq(1, 0x2F, 0x80000003, 0, 0, 0.0f);
    case 5:
        if (MotionMove(pl, NULL)) {
            pl->be_flag |= BE_FOOT_SHADOW;
            pl->atari_info.on();
            EndPlDamage();
        } else {
            if (pl->motion.seq_frame == 140.0f) {
                FootSeCall(1, &pl->pos, 0, 0);
            }
            if (pl->motion.seq_frame == 173.0f) {
                FootSeCall(0, &pl->pos, 0, 0);
            }
        }
        break;
    case 6:
        pl->pos.x = -201078.39f;
        pl->pos.y = -52361.7f;
        pl->pos.z = 95633.43f;
        pl->ang.y = 0.0f;
        MotionSetCore(pl, &pl->motion, wk->motion[8], NULL, 0, 0x201, 0);
        SndCall(1, 0x4A, &pPL->getPartsPtr(4)->world, 0, 0, pl);
        DiedemoExec(2, 0);
        pG->pl_life = 0;
        pl->r_no[2]++;
    case 7:
        MotionMove(pl, NULL);
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* The player falls down with it. */
static void Trolley_PlCrash(cPlayer* pl)
{
    TROLLEY_WORK* wk = &((cObjTrolley*)pl->catch_em)->wk;

    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.set(0, 15);
    switch (pl->r_no[2]) {
    case 0:
        pl->pos.x = -201000.0f;
        pl->pos.y = -52400.0f;
        pl->pos.z = 87300.0f;
        pl->ang.y = 0.0f;
        MotionSetCore(pl, &pl->motion, wk->motion[5], NULL, 0, 1, 0);
        pl->atari_info.off();
        pG->pl_life = 0;
        SndCall(1, 0x4A, &pPL->getPartsPtr(4)->world, 0, 0, pl);
        pl->be_flag &= ~BE_FOOT_SHADOW;
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

void cObjTrolley::setMotion(u32* data)
{
    TROLLEY_WORK* w = &wk;

    for (u32 i = 0; i < 9; i++) {
        w->motion[i] = (void*)data[i];
    }
    if (w->motion[0]) {
        MotionSetCore(this, &motion, w->motion[0], NULL, 0, 0x8001, 0);
    }
}

static void Trolley_MatSave(cObjTrolley* obj)
{
    for (u32 i = 0; i < TROLLEY_CAR_NUM; i++) {
        PSMTXCopy(obj->getPartsPtr(Trolley_parts_tbl[i])->mat, Trolley_MatOld[i]);
    }
}

/* The car on which this place was in the frame before, -1 = none. */
static int Trolley_RideCkOld(cObjTrolley* obj, tagVec* pos)
{
    for (int i = 0; i < TROLLEY_CAR_NUM; i++) {
        Mtx inv;
        Vec v;
        PSMTXInverse(Trolley_MatOld[i], inv);
        PSMTXMultVec(inv, pos, &v);
        if (v.x > -900.0f && v.x < 900.0f && v.y > 0.0f && v.y < 1000.0f && v.z > -1950.0f && v.z < 1950.0f) {
            return i;
        }
    }
    return -1;
}

/* The same with the cars as they are now. */
static int Trolley_RideCk(cObjTrolley* obj, tagVec* pos)
{
    for (int i = 0; i < TROLLEY_CAR_NUM; i++) {
        Mtx inv;
        Vec v;
        PSMTXInverse(obj->getPartsPtr(Trolley_parts_tbl[i])->mat, inv);
        PSMTXMultVec(inv, pos, &v);
        if (v.x > -900.0f && v.x < 900.0f && v.y > 0.0f && v.y < 1000.0f && v.z > -1950.0f && v.z < 1950.0f) {
            return i;
        }
    }
    return -1;
}

static void Trolley_MoveCalc(cObjTrolley* obj)
{
    for (u32 i = 0; i < TROLLEY_CAR_NUM; i++) {
        Vec pos;
        Vec old;
        Vec dir;
        old.x = 0.0f;
        old.y = 500.0f;
        old.z = 0.0f;
        PSMTXMultVec(Trolley_MatOld[i], &old, &old);
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        PSMTXMultVecSR(Trolley_MatOld[i], &dir, &dir);
        f32 old_ang = Vu0Atan2f(dir.x, dir.z);
        cParts* parts = obj->getPartsPtr(Trolley_parts_tbl[i]);
        pos.x = 0.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        PSMTXMultVec(parts->mat, &pos, &pos);
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        PSMTXMultVecSR(parts->mat, &dir, &dir);
        f32 ang = Vu0Atan2f(dir.x, dir.z);
        PSVECSubtract(&pos, &old, &Trolley_vec[i]);
        Trolley_dir[i] = Muku2(old_ang, ang, PI);
    }
}

/* Moves somebody who stands on a car with it. */
static void Trolley_Carry(cObjTrolley* obj, cEm* em)
{
    int no = Trolley_RideCkOld(obj, &em->pos);

    if (no != -1) {
        Mtx inv;
        Vec pos;
        Vec move;
        em->be_flag |= BE_RIDE;
        cParts* parts = obj->getPartsPtr(Trolley_parts_tbl[no]);
        PSMTXInverse(Trolley_MatOld[no], inv);
        PSMTXMultVec(inv, &em->pos, &pos);
        PSMTXMultVec(parts->mat, &pos, &pos);
        PSVECSubtract(&pos, &em->pos, &move);
        PSVECAdd(&em->catch_pos, &move, &em->catch_pos);
        em->ang.y += Trolley_dir[no];
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        em->setPos(pos);
        if (em->id == 0) {
            if (CamCtrl.extra) {
                PSVECAdd(&CamCtrl.extra->target, &move, &CamCtrl.extra->target);
                PSVECAdd(&CamCtrl.extra->pos, &move, &CamCtrl.extra->pos);
            }
            pG->camera_move = move;
        }
    }
}

static void Trolley_CarryPl(cObjTrolley* obj)
{
    Trolley_Carry(obj, pPL);
}

static void Trolley_CarryEm(cObjTrolley* obj)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive()) {
            if (em->id == EM_ID_WEP) {
                ((cEmWep*)em)->setParentMatCalc(1);
            } else if (em->id >= 0x10) {
                if (em->id < EM_ID_DOOR) {
                    Trolley_Carry(obj, em);
                }
            }
        }
    }
}

/* Is this place on a car? Then local becomes the place in the car. */
int cObjTrolley::ckTrolleyRide(tagVec* pos, u8* parts, tagVec* local)
{
    int no = Trolley_RideCk(this, pos);

    if (no == -1) {
        return 0;
    } else {
        Mtx inv;
        getPartsPtr(Trolley_parts_tbl[no]);
        PSMTXInverse(Trolley_MatOld[no], inv);
        PSMTXMultVec(inv, pos, local);
        *parts = Trolley_parts_tbl[no];
        return 1;
    }
}

/* Where does the car take this place in this frame? */
int cObjTrolley::ckTrolleyRideAdjust(tagVec* pos, tagVec* moved)
{
    *moved = *pos;
    int no = Trolley_RideCkOld(this, pos);

    if (no == -1) {
        return 0;
    } else {
        Mtx inv;
        Vec v;
        cParts* parts = getPartsPtr(Trolley_parts_tbl[no]);
        PSMTXInverse(Trolley_MatOld[no], inv);
        PSMTXMultVec(inv, pos, &v);
        PSMTXMultVec(parts->mat, &v, moved);
        return 1;
    }
}

void cObjTrolley::setStart()
{
    wk.flag |= 1;
}

void cObjTrolley::set2ndStart()
{
    wk.flag |= 2;
    wk.flag &= ~4;
}

int cObjTrolley::ckStop()
{
    if (wk.flag & 4) {
        return 1;
    }
    return 0;
}

/* Hits what stands in front of it while it is fast. */
static void Trolley_WepHitCk(cObjTrolley* obj)
{
    cParts* parts = obj->getPartsPtr(0);
    Vec v;

    if (SquareDistance(&parts->world, &parts->older_world) < 2500.0f) {
        return;
    }
    v.x = 0.0f;
    v.y = 500.0f;
    v.z = 2700.0f;
    PSMTXMultVec(parts->mat, &v, &v);
    PlWepHitCheck2(NULL, &v, &v, WEP_BLAST, 3, 400.0f);
    v.x = 800.0f;
    v.y = 500.0f;
    v.z = 2700.0f;
    PSMTXMultVec(parts->mat, &v, &v);
    PlWepHitCheck2(NULL, &v, &v, WEP_BLAST, 3, 400.0f);
    v.x = -800.0f;
    v.y = 500.0f;
    v.z = 2700.0f;
    PSMTXMultVec(parts->mat, &v, &v);
    PlWepHitCheck2(NULL, &v, &v, WEP_BLAST, 3, 400.0f);
}

static void Trolley_EmDie(cObjTrolley* obj)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive() && IsGanado(em->id) && em->hp > 0) {
            ((cEm10*)em)->wk.dest_ang = em->ang.y;
            em->hp = 0;
            em->be_flag |= BE_NO_ITEM;
            em->setRno(2, 7, 0, 1);
        }
    }
}

static void Trolley_EmLost(cObjTrolley* obj)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive() && IsGanado(em->id) && em->be_flag & BE_TRANS) {
            ((cEm10*)em)->setLost();
        }
    }
}
