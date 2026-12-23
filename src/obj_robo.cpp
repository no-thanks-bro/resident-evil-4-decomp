#include "flag_rsf.h"
#include "obj_robo.h"
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "em10.h"
#include "em_atck.h"
#include "em_hit.h"
#include "em_wep.h"
#include "est.h"
#include "global.h"
#include "libc.h"
#include "math.h"
#include "motion.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What can be shot at: the part it hangs on, and its size */
struct ROBO_HIT {
    u32 parts;
    float x;
    float y;
    float z;
    float w;
    float h;
};

enum { ROBO_HIT_NUM = 14 };

/* ROBO_WORK::mode */
enum {
    ROBO_MODE_INIT,
    ROBO_MODE_WAIT_GONDOLA,
    ROBO_MODE_WALK_PASSAGE,
    ROBO_MODE_WAIT_DOOR,
    ROBO_MODE_WALK_BRIDGE,
    ROBO_MODE_WAIT_BREAK,
    ROBO_MODE_WAIT_DIE,
    ROBO_MODE_EVENT
};

/* Parts of its model */
enum {
    ROBO_PARTS_HAND_1 = 5,
    ROBO_PARTS_HAND_0 = 10,
    ROBO_PARTS_FOOT_0 = 13,
    ROBO_PARTS_FOOT_1 = 16,
    ROBO_PARTS_LEVER_BACK = 21,
    ROBO_PARTS_LEVER_FRONT = 22
};

static void (*Robo_move_tbl[])(cObjRobo*) = {
    cObjRobo::R0Init,
    cObjRobo::R0WaitGondola,
    cObjRobo::R0WalkPassage,
    cObjRobo::R0WaitDoor,
    cObjRobo::R0WalkBridge,
    cObjRobo::R0WaitBreak,
    cObjRobo::R0WaitDie,
    cObjRobo::R0Event,
};

static float Robo_break_speed = -50.0f;
static float Robo_start_speed = -100.0f;
static float Robo_bridge_x = -63000.0f; /* where it steps on the bridge */
static float Robo_step_range = 6000.0f; /* who is nearer when it puts a foot down is hit */
static float Robo_hand_height = 500.0f; /* who is further above or below does not stand on the hand */

inline void Robo_setPos(cModel* model, float x, float y, float z)
{
    Vec pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    model->setPos(pos);
}

inline void Robo_setAng(cModel* model, float x, float y, float z)
{
    Vec ang;
    ang.x = x;
    ang.y = y;
    ang.z = z;
    model->setAng(ang);
}

cObjRobo* SetObjRobo(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObjRobo* obj = (cObjRobo*)ObjMgr.create(cObjMgr::ID_ROBO);
    ROBO_WORK* wk = &obj->wk;

    if (obj == NULL) {
        return NULL;
    }
    memset(wk, 0, sizeof(ROBO_WORK));
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 10000.0f, 5000.0f }, 0x10);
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
    RotMatrix(obj->local_mat, obj->ang);
    TransMatrix(obj->local_mat, obj->pos);
    ScaleMatrix(obj->local_mat, obj->sca);
    PSMTXCopy(obj->local_mat, obj->mat);
    obj->partsMatCalc();
    obj->partsWorldCalc();
    wk->mode = ROBO_MODE_INIT;
    wk->step = 0;
    return obj;
}

void cObjRobo::move()
{
    STA_OFF(STATUS_FLAG_1A);
    Robo_move_tbl[wk.mode](this);
}

void cObjRobo::SetBeginEvent(u32)
{
    ROBO_WORK* w = &wk;

    setNoSuspend(1);
    w->mode = ROBO_MODE_EVENT;
    w->step = 0;
}

void cObjRobo::SetEndEvent(u32)
{
    setNoSuspend(0);
}

void cObjRobo::R0Init(cObjRobo* obj)
{
    ROBO_WORK* wk = &obj->wk;

    MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x42), NULL, 0, 4, 0);

    Vec sat_pos = { 0.0f, 0.0f, 0.0f };
    Vec sat_ang = { 0.0f, 0.0f, 0.0f };
    for (int i = 0; i < 2; i++) {
        wk->sat[i] = NULL;
        wk->eat[i] = NULL;
    }
    wk->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &sat_pos, &sat_ang, 2);
    wk->sat[1] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &sat_pos, &sat_ang, 3);
    wk->eat[0] = EatMgr.create(DataAdr(pG->room_data, 0x12), 0, &sat_pos, &sat_ang, 6);
    wk->eat[1] = EatMgr.create(DataAdr(pG->room_data, 0x12), 0, &sat_pos, &sat_ang, 7);
    wk->body_eat = EatMgr.create(DataAdr(pG->room_data, 0x12), 0, &obj->pos, &sat_ang, 2);

    for (int i = 0; i < 2; i++) {
        Vec smd_pos = { 0.0f, 0.0f, 0.0f };
        Vec smd_ang = { 0.0f, 0.0f, 0.0f };
        u32* data = pG->core_data;
        u32 smd_model = data[8];
        u32 smd_tpl = data[9];
        cModel* smd = wk->smd[i] =
            SetObjSmd(smd_model + (u32)data, smd_tpl + (u32)data, smd_pos, smd_ang, 0x10, true);
        if (smd) {
            if (i == 0) {
                SceAtSetParent(0x26, smd, 0);
            } else {
                SceAtSetParent(0x27, smd, 0);
            }
            smd->be_flag &= ~BE_TRANS;
        }
    }
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)TaskSwitchBack, obj, 1);
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)TaskSwitchFront, obj, 1);
    if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        wk->mode = ROBO_MODE_WAIT_GONDOLA;
    } else {
        wk->mode = ROBO_MODE_EVENT;
    }
    wk->step = 0;

    ROBO_HIT hit_tbl[ROBO_HIT_NUM] = {
        { 0, 0.0f, 0.0f, 0.0f, 2900.0f, 3500.0f },
        { 1, 0.0f, 0.0f, 0.0f, 1300.0f, 0.0f },
        { 2, 0.0f, 1000.0f, 0.0f, 1200.0f, -2500.0f },
        { 3, 0.0f, 0.0f, 0.0f, 1200.0f, -3000.0f },
        { 6, 0.0f, 0.0f, 0.0f, 1300.0f, 0.0f },
        { 7, 0.0f, 1000.0f, 0.0f, 1200.0f, -2500.0f },
        { 8, 0.0f, 0.0f, 0.0f, 1200.0f, -3000.0f },
        { 11, 0.0f, 0.0f, 0.0f, 1800.0f, 0.0f },
        { 12, 0.0f, 0.0f, -500.0f, 1300.0f, 3500.0f },
        { 14, 0.0f, 0.0f, 0.0f, 1800.0f, 0.0f },
        { 15, 0.0f, 0.0f, -500.0f, 1300.0f, 3500.0f },
        { 19, 0.0f, 2000.0f, -1500.0f, 2000.0f, 0.0f },
        { ROBO_PARTS_LEVER_BACK, 0.0f, 100.0f, -300.0f, 1000.0f, 0.0f },
        { ROBO_PARTS_LEVER_FRONT, 0.0f, 0.0f, 200.0f, 1000.0f, 0.0f },
    };
    for (int i = 0; i < ROBO_HIT_NUM; i++) {
        wk->hit[i] = NULL;
        cEmHit* hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), NULL, NULL, 1);
        if (hit) {
            hit->setParent((cEm*)obj, hit_tbl[i].parts, 0);
            if (hit_tbl[i].parts == ROBO_PARTS_LEVER_BACK || hit_tbl[i].parts == ROBO_PARTS_LEVER_FRONT) {
                YarareInit(hit, hit_tbl[i].x, hit_tbl[i].y, hit_tbl[i].z, hit_tbl[i].w, hit_tbl[i].h, 0, 1);
            } else {
                YarareInit(hit, hit_tbl[i].x, hit_tbl[i].y, hit_tbl[i].z, hit_tbl[i].w, hit_tbl[i].h, 0, 0x41);
            }
            wk->hit[i] = hit;
        }
    }
}

/* It stands still; its hands carry whoever is on them, and the switches move them. */
void cObjRobo::R0WaitGondola(cObjRobo* obj)
{
    ROBO_WORK* wk = &obj->wk;
    cPlayer* pl = pPL;

    switch (wk->step) {
    case 0:
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x62),
                      (void*)DataAdr(pG->room_data, 0x67), 0, 4, 0);
        wk->step++;
    case 1:
        Vec pos[2];
        if (obj->motion.seq_flag & 1) {
            SndCall(6, 2, &obj->getPartsPtr(ROBO_PARTS_HAND_0)->world, 0, 0, NULL);
        }
        if (obj->motion.seq_flag & 2) {
            SndCall(6, 1, &obj->getPartsPtr(ROBO_PARTS_HAND_1)->world, 0, 0, NULL);
        }
        if (obj->motion.seq_flag & 4) {
            SndCall(6, 4, &obj->getPartsPtr(ROBO_PARTS_HAND_0)->world, 0, 0, NULL);
        }
        if (obj->motion.seq_flag & 8) {
            SndCall(6, 3, &obj->getPartsPtr(ROBO_PARTS_HAND_1)->world, 0, 0, NULL);
        }
        for (int i = 0; i < 2; i++) {
            cParts* parts = obj->getPartsPtr(i == 0 ? ROBO_PARTS_HAND_0 : ROBO_PARTS_HAND_1);
            pos[i].x = 0.0f;
            pos[i].y = 100.0f;
            pos[i].z = 0.0f;
            PSMTXMultVec(parts->mat, &pos[i], &pos[i]);
        }
        MotionMove(obj, NULL);
        obj->partsWorldCalc();
        if (pl->pl_flag & 0x80) {
            pl->setPos(pl->land_pos);
        }
        for (u32 j = 0; j < EmMgr.getArrayNum(); j++) {
            cEm* em = EmMgr.fastAt(j);
            if (em->isAlive() && em->model_type == 0) {
                em->be_flag &= ~BE_CARRIED;
                em->carry_flag &= ~1;
                Vec zero = { 0.0f, 0.0f, 0.0f };
                em->carry_move = zero;
                if (IsGanado(em->id) == 1 && em->id != 0x18) {
                    cEm* wep = ((cEm10*)em)->wk.wep;
                    if (wep) {
                        wep->be_flag &= ~BE_CARRIED;
                        wep->carry_flag &= ~1;
                        Vec zero = { 0.0f, 0.0f, 0.0f };
                        wep->carry_move = zero;
                    }
                }
            }
        }
        for (int i = 0; i < 2; i++) {
            obj->SatMove(obj, &pos[i], i);
        }
        if (wk->hit[13] && wk->hit[13]->ckStatus() == 1 && !RMF_CK(RMF_LEVER_FRONT_MOVES)) {
            SceExec(SCE_TASK_ANY, (void*)TaskSwitchFront, obj, 0, SCE_PRIORITY_2, NULL);
        }
        if (wk->hit[12] && wk->hit[12]->ckStatus() == 1 && !RMF_CK(RMF_LEVER_BACK_MOVES)) {
            SceExec(SCE_TASK_ANY, (void*)TaskSwitchBack, obj, 0, SCE_PRIORITY_2, NULL);
        }
        for (int i = 0; i < ROBO_HIT_NUM; i++) {
            cEmHit* hit = wk->hit[i];
            if (hit && hit->ckStatus() == 1) {
                Vec dm_pos;
                Vec dm_dir;
                EmDmBloodSet2(hit, 1, 0xF, 0, 0, 2);
                EmGetDmPos(hit, &dm_pos, &dm_dir);
            }
        }
        break;
    }
}

void cObjRobo::R0WalkPassage(cObjRobo* obj)
{
    ROBO_WORK* wk = &obj->wk;

    switch (wk->step) {
    case 0:
        EstSet(obj, -1, NULL, NULL, 1, 7, 1, 3, NULL, NULL);
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x25),
                      (void*)DataAdr(pG->room_data, 0x26), 60, 5, 0);
        wk->step++;
    case 1:
        obj->WalkSequence(obj, true);
        break;
    }
    if (obj->pos.x <= -60000.0f) {
        Robo_setPos(obj, -60000.0f, obj->pos.y, obj->pos.z);
    }
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
}

/* It walks up to the door and breaks it. */
void cObjRobo::R0WaitDoor(cObjRobo* obj)
{
    ROBO_WORK* wk = &obj->wk;

    switch (wk->step) {
    case 0:
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x25),
                      (void*)DataAdr(pG->room_data, 0x26), 60, 5, 0);
        wk->step++;
    case 1:
        obj->WalkSequence(obj, false);
        if (obj->pos.x <= -55597.9f) {
            EffectEspDelete(1, 3, NULL, NULL);
            EffectEspgenDelete(1, 3, NULL);
            EffectEfmDelete(1, 3, NULL);
            RMF_ON(RMF_ROBO_AT_DOOR);
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x5C),
                          (void*)DataAdr(pG->room_data, 0x65), 60, 4, 0);
            Robo_setPos(obj, -55597.9f, obj->pos.y, obj->pos.z);
            wk->door_timer = 0;
            wk->step++;
        }
        break;
    case 2:
        if (obj->motion.seq_flag & 1) {
            EstSet(obj, -1, NULL, NULL, 1, 0xC, 1, 4, NULL, NULL);
            wk->door_timer = 0;
        }
        wk->door_timer++;
        if (wk->door_timer == 10) {
            SndCall(6, 0x10, &obj->pos, 0, 0, NULL);
        }
        if (wk->door_timer == 30) {
            SndCall(6, 7, &obj->pos, 0, 0, NULL);
        }
        break;
    }
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
}

/* The bridge breaks under it, piece by piece. */
void cObjRobo::R0WalkBridge(cObjRobo* obj)
{
    ROBO_WORK* wk = &obj->wk;
    int smd_no[] = { 0x43, 0x44, 0x4F, 0x50, 0x51, 0x52 };
    int break_flag[] = {
        RMF_BRIDGE_BREAKS, RMF_BRIDGE_BREAKS + 1, RMF_BRIDGE_BREAKS + 2,
        RMF_BRIDGE_BREAKS + 3, RMF_BRIDGE_BREAKS + 4, RMF_BRIDGE_BREAKS + 5
    };
    int fallen_flag[] = {
        RMF_BRIDGE_FALLEN, RMF_BRIDGE_FALLEN + 1, RMF_BRIDGE_FALLEN + 2,
        RMF_BRIDGE_FALLEN + 3, RMF_BRIDGE_FALLEN + 4, RMF_BRIDGE_FALLEN + 5
    };
    int eff_kind[] = { 3, 4, 5, 6, 7, 8 };
    int est_no[] = { 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C };
    int num = 6;

    switch (wk->step) {
    case 0: {
        Robo_setPos(obj, Robo_bridge_x, obj->pos.y, -16560.0f);
        EstSet(obj, -1, NULL, NULL, 1, 7, 1, 3, NULL, NULL);
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x25),
                      (void*)DataAdr(pG->room_data, 0x26), 0, 5, 0);
        for (int i = 0; i < num; i++) {
            wk->break_time[i] = 0;
        }
        wk->step++;
    }
    case 1: {
        obj->WalkSequence(obj, true);
        cObj* smd = SmdGetObjPtr(smd_no[0]);
        if (smd && obj->pos.x < smd->pos.x) {
            wk->timer = 0;
            wk->step++;
        }
        break;
    }
    case 2:
        wk->timer++;
        if (wk->timer < 10) {
            obj->WalkSequence(obj, true);
        }
        if (wk->timer == 10) {
            SndCall(6, 0xA, &obj->pos, 0, 0, NULL);
            EffectEspDelete(1, 3, NULL, NULL);
            EffectEspgenDelete(1, 3, NULL);
            EffectEfmDelete(1, 3, NULL);
            MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x63), NULL, 10, 1, 0);
            EstSet(obj, -1, NULL, NULL, 1, 0x20, 1, 0, NULL, NULL);
            wk->break_x = obj->pos.x;
            wk->speed = Robo_start_speed;
        }
        if (wk->timer == 90) {
            SndCall(6, 9, &obj->pos, 0, 0, NULL);
        }
        for (int i = 0; i < num; i++) {
            cObj* smd = SmdGetObjPtr(smd_no[i]);
            if (smd) {
                wk->break_x += Robo_break_speed;
                if (wk->break_x < smd->pos.x && !RMF_CK(break_flag[i])) {
                    RMF_ON(break_flag[i]);
                    EffectEspDelete(0x2001, eff_kind[i], NULL, NULL);
                    EffectEspgenDelete(0x2001, eff_kind[i], NULL);
                    EffectEfmDelete(0x2001, eff_kind[i], NULL);
                    EstSet(NULL, -1, NULL, NULL, 1, est_no[i], 1, 0, NULL, NULL);
                }
            }
            if (RMF_CK(break_flag[i])) {
                wk->break_time[i]++;
                if (wk->break_time[i] >= 15) {
                    RMF_ON(fallen_flag[i]);
                }
            }
        }
        break;
    }
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
}

void cObjRobo::R0WaitBreak(cObjRobo* obj)
{
    ROBO_WORK* wk = &obj->wk;

    switch (wk->step) {
    case 0:
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x3C), NULL, 0, 4, 0);
        wk->step++;
    case 1:
        break;
    }
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
}

void cObjRobo::R0WaitDie(cObjRobo* obj)
{
    ROBO_WORK* wk = &obj->wk;

    switch (wk->step) {
    case 0:
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x3C), NULL, 0, 4, 0);
        wk->step++;
    case 1:
        break;
    }
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
}

void cObjRobo::R0Event(cObjRobo* obj)
{
    MotionMove(obj, NULL);
    obj->partsWorldCalc();
}

/* Keeps it on its line, with the sounds and the dust of its steps; hit: they hurt the player. */
void cObjRobo::WalkSequence(cObjRobo* obj, bool hit)
{
    Robo_setPos(obj, obj->pos.x, obj->pos.y, -16560.0f);
    Robo_setAng(obj, 0.0f, -PI / 2, 0.0f);
    if (obj->motion.seq_flag & 4) {
        cParts* parts = obj->getPartsPtr(ROBO_PARTS_FOOT_0);
        if (parts) {
            SndCall(6, 7, &parts->world, 0, 0, NULL);
        }
    }
    if (obj->motion.seq_flag & 8) {
        cParts* parts = obj->getPartsPtr(ROBO_PARTS_FOOT_1);
        if (parts) {
            SndCall(6, 7, &parts->world, 0, 0, NULL);
        }
    }
    if (obj->motion.seq_flag & 1) {
        if (hit == true) {
            obj->WalkHitCk(obj);
        }
        EstSet(obj, -1, NULL, NULL, 1, 8, 1, 2, NULL, NULL);
        cParts* parts = obj->getPartsPtr(ROBO_PARTS_FOOT_0);
        if (parts) {
            SndCall(6, 8, &parts->world, 0, 0, NULL);
        }
    }
    if (obj->motion.seq_flag & 2) {
        if (hit == true) {
            obj->WalkHitCk(obj);
        }
        EstSet(obj, -1, NULL, NULL, 1, 9, 1, 2, NULL, NULL);
        cParts* parts = obj->getPartsPtr(ROBO_PARTS_FOOT_1);
        if (parts) {
            SndCall(6, 8, &parts->world, 0, 0, NULL);
        }
    }
}

/* The player turns a lever, by hand or with a shot: the hands go to their other place, and the lever turns with them. */
void cObjRobo::TaskSwitchFront(cObjRobo* obj)
{
    f32 on = RAD(-85.0f);
    f32 off = 0.0f;
    int time = 15;
    int i;
    cParts* parts = obj->getPartsPtr(ROBO_PARTS_LEVER_FRONT);

    if (RMF_CK(RMF_LEVER_FRONT_MOVES)) {
        SceExit();
    }
    RMF_ON(RMF_LEVER_FRONT_MOVES);
    SceAtSetEnable(4, false);
    if (parts) {
        SndCall(6, 5, &parts->pos, 0, 0, NULL);
    }
    if (!RMF_CK(RMF_LEVER_FRONT_ON)) {
        RMF_ON(RMF_LEVER_FRONT_ON);
        for (i = 0; i < time; i++) {
            parts->ang.y = (on - off) * i / time + off;
            SceSleep(1);
        }
        parts->ang.y = on;
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x61),
                      (void*)DataAdr(pG->room_data, 0x66), 0xF0, 4, 0);
    } else {
        RMF_OFF(RMF_LEVER_FRONT_ON);
        for (i = 0; i < time; i++) {
            parts->ang.y = (off - on) * i / time + on;
            SceSleep(1);
        }
        parts->ang.y = off;
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x62),
                      (void*)DataAdr(pG->room_data, 0x67), 0xF0, 4, 0);
    }
    RMF_OFF(RMF_LEVER_BACK_ON);
    obj->getPartsPtr(ROBO_PARTS_LEVER_BACK)->ang.x = 0.0f;
    SceSleep(1);
    RMF_OFF(RMF_LEVER_FRONT_MOVES);
    SceAtSetEnable(4, true);
    SceExit();
}

void cObjRobo::TaskSwitchBack(cObjRobo* obj)
{
    f32 on = RAD(-85.0f);
    f32 off = 0.0f;
    int time = 15;
    int i;
    cParts* parts = obj->getPartsPtr(ROBO_PARTS_LEVER_BACK);

    if (RMF_CK(RMF_LEVER_BACK_MOVES)) {
        SceExit();
    }
    RMF_ON(RMF_LEVER_BACK_MOVES);
    SceAtSetEnable(3, false);
    if (parts) {
        SndCall(6, 5, &parts->pos, 0, 0, NULL);
    }
    if (!RMF_CK(RMF_LEVER_BACK_ON)) {
        RMF_ON(RMF_LEVER_BACK_ON);
        for (i = 0; i < time; i++) {
            parts->ang.x = (on - off) * i / time + off;
            SceSleep(1);
        }
        parts->ang.x = on;
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x22),
                      (void*)DataAdr(pG->room_data, 0x45), 0xF0, 4, 0);
    } else {
        RMF_OFF(RMF_LEVER_BACK_ON);
        for (i = 0; i < time; i++) {
            parts->ang.x = (off - on) * i / time + on;
            SceSleep(1);
        }
        parts->ang.x = off;
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 0x62),
                      (void*)DataAdr(pG->room_data, 0x67), 0xF0, 4, 0);
    }
    RMF_OFF(RMF_LEVER_FRONT_ON);
    obj->getPartsPtr(ROBO_PARTS_LEVER_FRONT)->ang.y = 0.0f;
    SceSleep(1);
    RMF_OFF(RMF_LEVER_BACK_MOVES);
    SceAtSetEnable(3, true);
    SceExit();
}

/* Is the player so near that its step kills him? */
int cObjRobo::WalkHitCk(cObjRobo* obj)
{
    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    f32 dist = sqrtf((obj->pos.x - pPL->pos.x) * (obj->pos.x - pPL->pos.x)
                     + (obj->pos.z - pPL->pos.z) * (obj->pos.z - pPL->pos.z));
    if (dist > Robo_step_range) {
        return 0;
    }
    RMF_ON(RMF_PL_CRUSHED);
    return 1;
}

/* Moves the hit models of a hand, and all who stand on it. */
void cObjRobo::SatMove(cObjRobo* obj, tagVec* old_pos, u32 no)
{
    ROBO_WORK* wk = &obj->wk;
    cPlayer* pl = pPL;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    Vec now;
    Vec move;
    cParts* parts = obj->getPartsPtr(no == 0 ? ROBO_PARTS_HAND_0 : ROBO_PARTS_HAND_1);

    pos.x = old_pos->x - 2000.0f;
    pos.y = old_pos->y;
    pos.z = old_pos->z;
    now.x = 0.0f;
    now.y = 100.0f;
    now.z = 0.0f;
    PSMTXMultVec(parts->mat, &now, &now);
    PSVECSubtract(&now, (Vec*)old_pos, &move);
    if (!(pl->pl_flag & 0x100)) {
        if (SatMoveSub(pl, &pos, &move) == 1) {
            pG->camera_move = move;
            STA_ON(STATUS_FLAG_1A);
        }
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive() && IsGanado(em->id) && em->id != 0x18) {
            SatMoveSub(em, &pos, &move);
        }
    }
    if (wk->sat[no]) {
        wk->sat[no]->setCoord(pos, ang);
    }
    if (wk->eat[no]) {
        wk->eat[no]->setCoord(pos, ang);
    }
    if (wk->smd[no]) {
        wk->smd[no]->setPos(pos);
    }
}

int cObjRobo::SatMoveSub(cModel* model, tagVec* pos, tagVec* move)
{
    if (pos->x - 1000.0f <= model->pos.x && model->pos.x <= pos->x + 1000.0f
        && pos->z - 1000.0f <= model->pos.z && model->pos.z <= pos->z + 1000.0f
        && fabsf(pos->y - model->pos.y) <= Robo_hand_height) {
        Vec new_pos;
        PSVECAdd(&model->pos, (Vec*)move, &new_pos);
        model->setPos(new_pos);
        if (model->model_type == 0 && IsGanado(model->id) == 1 && model->id != 0x18) {
            if (((cEm10*)model)->wk.wep) {
                cEm* wep = ((cEm10*)model)->wk.wep;
                for (cParts* parts = (cParts*)(cCoord*)((cEm10*)model)->wk.wep; parts; parts = parts->next_parts) {
                    Vec trans;
                    trans.x = parts->mat[3][0];
                    trans.y = parts->mat[3][1];
                    trans.z = parts->mat[3][2];
                    PSVECAdd(&trans, (Vec*)move, &trans);
                    parts->mat[3][0] = trans.x;
                    parts->mat[3][1] = trans.y;
                    parts->mat[3][2] = trans.z;
                    parts->mat[3][3] = 1.0f;
                }
                wep->be_flag |= BE_CARRIED;
                wep->carry_flag |= 1;
                wep->carry_move = *move;
            }
        }
        return 1;
    }
    return 0;
}
