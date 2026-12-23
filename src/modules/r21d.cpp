/* Room 21d: the two mirrors that lead the light to the gate, and the traps behind it */
#include "fade_white.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "vu0math.h"

#define ENEMY_MAX 16
#define TRAP_NUM 5

/* What the game remembers of this room. */
enum R21D_SAVE_FLAG {
    RSF_GATE_OPEN = 0,
    RSF_LEFT = 4,
    RSF_UPPER_EM_SET = 5,
    RSF_RUSH_STARTED = 6,
    RSF_MIRROR_TURNED_0 = 7,
    RSF_MIRROR_TURNED_1 = 8,
    RSF_LEVER_PULLED = 9
};

/* What holds until the player leaves. */
enum R21D_ROOM_FLAG {
    RMF_SKIPPED = 0,
    RMF_TRAP_STOPPED = 1
};

struct TRAP_DATA {
    int obj;                         /* 0x0 */
    int at;                          /* 0x4 */
    int at_hit;                      /* 0x8 */
    int start_time;                  /* 0xC */
};

/* A block with spikes that goes up slowly and falls down */
struct TRAP {
    u8 step;                         /* 0x00 */
    u8 field_0x01;                   /* 0x01 */
    u8 field_0x02;                   /* 0x02 */
    u8 field_0x03;                   /* 0x03 */
    cObj* obj;                       /* 0x04 */
    float org_y;                     /* 0x08 */
    float speed;                     /* 0x0C */
    int time;                        /* 0x10 */
    int is_low;                      /* 0x14: it is in the way */
    int at;                          /* 0x18: the place that closes the way */
    int at_hit;                      /* 0x1C: who stands here is hit */
    int start_time;                  /* 0x20 */
    int stop_low;                    /* 0x24 */
    int add_time;                    /* 0x28 */
    int stop_high;                   /* 0x2C */

    void init(TRAP_DATA* data)
    {
        obj = SmdGetObjPtr(data->obj);
        obj->be_flag |= BE_MOVE;
        org_y = obj->pos.y;
        at = data->at;
        at_hit = data->at_hit;
        start_time = data->start_time;
        is_low = 1;
        stop_low = 0;
        add_time = 0;
        stop_high = 0;
        step = 0;
        field_0x01 = 0;
        field_0x02 = 0;
        field_0x03 = 0;
    }
    void stop(bool on);
    void move();
    void ckHit()
    {
        if (SceAtHitCheck(at_hit) == 1 && !STA_CK(STATUS_FLAG_0B)) {
            SndCall(6, 10, NULL, 0, 0, NULL);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
            pPL->dmg_info.set(0, 0x80);
            pPL->setNoSuspend(1);
            pPL->beginEvent(0);
            pPL->cModel::motionSet(DataAdr(pG->room_data, 34), 10, 0, 0x101, 0);
            DiedemoExec(30, 0);
        }
    }
};

struct R21D_WORK {
    u32 alive_max;                   /* 0x000: how many enemies at the same time */
    u32 em_num;                      /* 0x004 */
    u32 set_count;                   /* 0x008: how many have come */
    u32 set_max;                     /* 0x00C */
    u32 wait_time;                   /* 0x010: until a dead one comes back */
    int no_wait;                     /* 0x014 */
    cEmWrap em[ENEMY_MAX];           /* 0x018 */
    int is_reset[ENEMY_MAX];         /* 0x0D8: the enemy is about to come back */
    cSceObj gate[2];                 /* 0x120 */
    u8 core_kind;                    /* 0x3A0 */
    TRAP trap[TRAP_NUM];             /* 0x3A4 */
    u32 str_id;                      /* 0x494 */
    TexRenderMng* tex_render;        /* 0x498 */
    cSceObj* cur_mirror;             /* 0x49C */
    u8 field_0x4a0[0x10];            /* 0x4A0 */
    cSceObj lever;                   /* 0x4B0 */
    cSceObj mirror[2];               /* 0x5F0 */
};

TRAP_DATA data_tbl[TRAP_NUM] = {
    { 0xF, 1, 5, 0 },
    { 0x10, 2, 6, 0 },
    { 0x11, 3, 7, 10 },
    { 0x28, 4, 8, 5 },
    { 0x12, 0x11, 0x14, 0 }
};

/* Where the enemies come back */
Vec em_set_pos1 = { -13483.0f, 5500.0f, -13353.0f };
Vec em_set_pos2 = { -12250.0f, -400.0f, -13718.0f };
Vec em_set_pos3 = { 1086.0f, 16068.0f, -22091.0f };
Vec em_set_pos4 = { -1827.0f, 16068.0f, 29113.0f };
Vec em_set_pos5 = { -28387.0f, 16068.0f, 25333.0f };

static TEXBLEND_TBL tex_blend;
static R21D_WORK* pWork;

static void initEnemy();
static void initMirror();
static void initGate();
static void liftTask(int leave);
static void liftLeave();
static void bgmTask();
static void setTexBlend();
static void trapTask();
static void lookLever();
static void initLever();

/* The player wants to skip what he sees, or did so before. */
#define IS_SKIP() ((Key.trg & 0x20000000) || RMF_CK(RMF_SKIPPED))

void R21dInit()
{
    pWork = (R21D_WORK*)mem_calloc(sizeof(R21D_WORK), NULL, 0, true, 13, 16);
    initEnemy();
    initMirror();
    initGate();
    if (!SceAtItemFlgCk(0x85)) {
        cObj* lift = SmdGetObjPtr(7);
        if (lift) {
            SceAtSetParent(0x17, lift, 0);
        }
        SceAtSetEnable(0x85, true);
        cModel* item = SceAtItemModelPtr(0x85);
        if (item) {
            item->setNoSuspend(1);
            item->light_info.flag |= 0x10;
        }
    }
    SceAtDataSet_exec(0xC, SCE_LEVEL_ANY, 0, (void*)liftLeave, NULL, 1);
    if (pG->room_no_old == 0x225) {
        if (!SYS_CK(SYSTEM_FLAG_17) && !SYS_CK(SYSTEM_FLAG_0C)) {
            SceExec(SCE_TASK_ANY, (void*)liftTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    PlRegistMotion(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0, 0, 0, 0, 0, DataAdr(pG->room_data, 35),
                   DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38));
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EmReadSearch(GetEmIdFromList(0x14) & 0xFF, NULL, 0);
}

void R21dMain()
{
}

/* A place that the player does not see */
static void getResetPos(Vec* pos, float* ang)
{
    if (pPL->pos.y < -3850.0f) {
        *pos = em_set_pos1;
        *ang = 0.243f;
    } else if (pPL->pos.y < 4028.0f) {
        switch (Rnd() & 1) {
        case 0:
            *pos = em_set_pos5;
            *ang = 2.371f;
            break;
        case 1:
            *pos = em_set_pos3;
            *ang = -0.7f;
            break;
        }
    } else if (!RSF_CK(pG->room_no, RSF_UPPER_EM_SET)) {
        switch ((u8)(Rnd() % 3)) {
        case 0:
            *pos = em_set_pos2;
            *ang = 0.243f;
            break;
        case 1:
            *pos = em_set_pos5;
            *ang = 2.371f;
            break;
        case 2:
            *pos = em_set_pos3;
            *ang = -0.7f;
            break;
        }
    } else {
        switch ((u8)(Rnd() % 3)) {
        case 0:
            *pos = em_set_pos5;
            *ang = 2.371f;
            break;
        case 1:
            *pos = em_set_pos4;
            *ang = 3.0f;
            break;
        case 2:
            *pos = em_set_pos3;
            *ang = -0.7f;
            break;
        }
    }
}

static void resetTask(int no)
{
    for (u32 i = 0; i < pWork->wait_time; i++) {
        if (pWork->no_wait == 1) {
            SceSleep(Rnd() & 0x1F);
            break;
        }
        SceSleep(1);
    }
    Vec pos;
    Vec ang = { 0.0f, 0.0f, 0.0f };
    getResetPos(&pos, &ang.y);
    pWork->em[no].setReset(&pos, &ang);
    pWork->is_reset[no] = 0;
    SceExit();
}

/* One of the dead enemies comes back. */
static void resetEnemy()
{
    for (u32 i = 0; i < pWork->em_num; i++) {
        if (pWork->em[i].ckResetEnable() == true) {
            if (pWork->is_reset[i] != 1) {
                pWork->is_reset[i] = 1;
                SceExec(SCE_TASK_ANY, (void*)resetTask, (void*)i, 0, SCE_PRIORITY_2, NULL);
                pWork->set_count++;
            }
            break;
        }
    }
}

static void enemyTask()
{
    SceSleep(10);
    for (;;) {
        if (pWork->set_count < pWork->set_max && SceCountEmAlive(0x2D, -1) < pWork->alive_max) {
            resetEnemy();
        }
        SceSleep(1);
    }
}

static void addEnemy(int no)
{
    pWork->em[pWork->em_num].setEm(no, -1, false, true, true);
    pWork->em_num++;
    pWork->set_count++;
}

/* The way is open: many come, first at once, then one after the other. */
static void rushTask()
{
    RSF_ON(pG->room_no, RSF_RUSH_STARTED);
    pWork->alive_max = 8;
    pWork->set_max = 6;
    pWork->set_count = 0;
    pWork->wait_time = 450;
    pWork->no_wait = 1;
    SceSleep(300);
    pWork->no_wait = 0;
    SceExit();
}

static void setMirrorEnemy0()
{
    setEm(0x26, -1, false, true, true);
    setEm(0x27, -1, false, true, true);
    pWork->set_count += 2;
}

static void setMirrorEnemy1()
{
    addEnemy(0x15);
    addEnemy(0x18);
    pWork->alive_max += 2;
}

static void setUpperEnemy()
{
    RSF_ON(pG->room_no, RSF_UPPER_EM_SET);
    SceAtSetEnable(0xD, false);
    SceAtSetEnable(0x10, false);
    addEnemy(0x1D);
    addEnemy(0x1E);
    SceExit();
}

static void initEnemy()
{
    pWork->alive_max = 3;
    pWork->set_max = 9;
    pWork->wait_time = 450;
    addEnemy(0x14);
    addEnemy(0x16);
    addEnemy(0x17);
    addEnemy(0x19);
    for (u32 i = 0; i < ENEMY_MAX; i++) {
        pWork->is_reset[i] = 0;
    }
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0xD, SCE_LEVEL_ANY, 0, (void*)setUpperEnemy, NULL, 1);
    SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)setUpperEnemy, NULL, 1);
}

/* The wall that melts in the light of both mirrors */
static void setWall(int open)
{
    if (open == 0) {
        if (SmdGetObjPtr(0x1F)) {
            SmdGetObjPtr(0x1F)->be_flag |= BE_TRANS;
        }
        if (SmdGetObjPtr(0x20)) {
            SmdGetObjPtr(0x20)->be_flag |= BE_TRANS;
        }
        if (SmdGetObjPtr(4)) {
            SmdGetObjPtr(4)->be_flag &= ~BE_TRANS;
        }
    } else {
        if (SmdGetObjPtr(0x1F)) {
            SmdGetObjPtr(0x1F)->be_flag &= ~BE_TRANS;
        }
        if (SmdGetObjPtr(0x20)) {
            SmdGetObjPtr(0x20)->be_flag |= BE_TRANS;
        }
        if (SmdGetObjPtr(4)) {
            SmdGetObjPtr(4)->be_flag |= BE_TRANS;
        }
        SceAtSetEnable(0, false);
        SceAtSetEnable(0xA, false);
        setTexBlend();
    }
}

/* The mirror turns and its ray of light goes on; at once when it was turned before. */
static void turnMirror(int no, int at_once)
{
    cObj* obj = NULL;
    int cut = 0;
    int cut_light = 0;
    int est = 0;
    int est_light = 0;
    int light_kind = 0;

    switch (no) {
    case 0:
        pWork->cur_mirror = &pWork->mirror[0];
        obj = SmdGetObjPtr(0x1A);
        cut = 0x13;
        cut_light = 0x15;
        est = 0xD;
        est_light = 0xE;
        light_kind = 1;
        break;
    case 1:
        pWork->cur_mirror = &pWork->mirror[1];
        obj = SmdGetObjPtr(0x1A);
        cut = 0x14;
        cut_light = 0x16;
        est = 0xF;
        est_light = 0x10;
        light_kind = 2;
        break;
    }
    if (obj) {
        if (at_once == 0) {
            CamCtrl.CutCall(cut);
            for (u32 i = 0; i < 10; i++) {
                if (IS_SKIP()) {
                    RMF_ON(RMF_SKIPPED);
                    break;
                }
                SceSleep(1);
            }
        } else {
            pWork->cur_mirror->setEndPos();
        }
        EstSet(NULL, -1, NULL, NULL, 1, est, 1, pWork->core_kind, NULL, NULL);
        if (at_once == 0) {
            while (!CamCtrl.IsMotionEnd()) {
                if (IS_SKIP()) {
                    RMF_ON(RMF_SKIPPED);
                    break;
                }
                pWork->cur_mirror->move();
                SceSleep(1);
            }
            CamCtrl.CutCall(cut_light);
            for (u32 i = 0; i < 10; i++) {
                if (IS_SKIP()) {
                    RMF_ON(RMF_SKIPPED);
                    break;
                }
                SceSleep(1);
            }
        }
        EstSet(NULL, -1, NULL, NULL, 1, est_light, 1, pWork->core_kind, NULL, NULL);
        obj->model_info->blend_flag |= 1;
        obj->model_info->tex_speed_u = 0.01677f;
        obj->model_info->tex_speed_v = 0.01343f;
        LightMgr.onKind(light_kind);
        if (at_once == 0) {
            cLight* light = LightMgr.getKindLight(light_kind);
            float power = light->range;
            float add = power / 30.0f;
            light->range = 0.0f;
            while (!CamCtrl.IsMotionEnd()) {
                if (IS_SKIP()) {
                    RMF_ON(RMF_SKIPPED);
                    break;
                }
                if (light->range <= power) {
                    light->range += add;
                }
                SceSleep(1);
            }
            light->range = power;
        }
    }
}

static void playMovie()
{
    Sofdec.Initialize("movie/r21dc00.sfd", 0);
    SceSleep(1);
}

static void mirrorEnd(u32 num)
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SndRoomBgmMuteAll(false, 0);
    if (RMF_CK(RMF_SKIPPED)) {
        FadeIn(0, 10);
        SubScreenWait(20);
        if (pWork->str_id != 0xFFFFFFFF) {
            SndStrReq(pWork->str_id, 8, 0, 0);
        }
        pWork->cur_mirror->setEndPos();
    }
    switch (num) {
    case 0:
        break;
    case 1:
        setMirrorEnemy1();
        break;
    case 2:
        SceExec(SCE_TASK_ANY, (void*)rushTask, NULL, 0, SCE_PRIORITY_2, NULL);
        setWall(1);
        EffectEspDelete(0, pWork->core_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->core_kind, NULL);
        EffectEfmDelete(0, pWork->core_kind, NULL);
        break;
    }
    SceExit();
}

static void lookMirror(int no)
{
    u32 at = 0;

    switch (no) {
    case 0:
        at = 0xE;
        break;
    case 1:
        at = 0xF;
        break;
    }
    SceAtSetEnable(at, false);
    SceMesSet(2, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceAtSetEnable(at, true);
        SceExit();
        break;
    }
    switch (no) {
    case 0:
        RSF_ON(pG->room_no, RSF_MIRROR_TURNED_0);
        setMirrorEnemy0();
        break;
    case 1:
        RSF_ON(pG->room_no, RSF_MIRROR_TURNED_1);
        break;
    }
    u32 num = 0;
    if (RSF_CK(pG->room_no, RSF_MIRROR_TURNED_0)) {
        num++;
    }
    if (RSF_CK(pG->room_no, RSF_MIRROR_TURNED_1)) {
        num++;
    }
    pWork->str_id = 0xFFFFFFFF;
    RMF_OFF(RMF_SKIPPED);
    SceEventStart(true);
    switch (num) {
    case 0:
        break;
    case 1:
        pWork->str_id = SndStrReq(1, 0x2E, 0x80000003, 0, 0, 0.0f);
        turnMirror(no, 0);
        break;
    case 2:
        pWork->str_id = SndStrReq(1, 0x2D, 0x80000003, 0, 0, 0.0f);
        turnMirror(no, 0);
        playMovie();
        break;
    }
    mirrorEnd(num);
}

static void initMirror()
{
    pWork->core_kind = EspPullCoreKind();

    Vec pos0 = { 0.0f, 0.0f, 0.0f };
    Vec pos1 = { 0.0f, 0.0f, 0.0f };
    Vec move;
    cObj* obj0 = SmdGetObjPtr(0x23);
    pos0.x = -43739.0f;
    pos0.y = 1389.0f;
    pos0.z = -11530.0f;
    cObj* obj1 = SmdGetObjPtr(0x24);
    pos1.x = 32504.002f;
    pos1.y = 5980.0f;
    pos1.z = 8967.0f;
    PSVECSubtract(&pos0, &obj0->pos, &move);
    pWork->mirror[0].initMove1_pos(obj0, 2, move, 0.0f, 0.0f);
    PSVECSubtract(&pos1, &obj1->pos, &move);
    pWork->mirror[1].initMove1_pos(obj1, 2, move, 0.0f, 0.0f);
    if (!RSF_CK(pG->room_no, RSF_MIRROR_TURNED_0) || !RSF_CK(pG->room_no, RSF_MIRROR_TURNED_1)) {
        if (!RSF_CK(pG->room_no, RSF_MIRROR_TURNED_0)) {
            SceAtDataSet_exec(0xE, SCE_LEVEL_ANY, 0, (void*)lookMirror, (void*)0, 1);
            LightMgr.offKind(1);
        } else {
            turnMirror(0, 1);
        }
        if (!RSF_CK(pG->room_no, RSF_MIRROR_TURNED_1)) {
            SceAtDataSet_exec(0xF, SCE_LEVEL_ANY, 0, (void*)lookMirror, (void*)1, 1);
            LightMgr.offKind(2);
        } else {
            turnMirror(1, 1);
        }
        setWall(0);
    } else {
        LightMgr.offKind(1);
        LightMgr.offKind(2);
        turnMirror(0, 1);
        turnMirror(1, 1);
        EffectEspDelete(0, pWork->core_kind, NULL, NULL);
        EffectEspgenDelete(0, pWork->core_kind, NULL);
        EffectEfmDelete(0, pWork->core_kind, NULL);
        setWall(1);
    }
}

static void openGate()
{
    EstSet(NULL, -1, NULL, NULL, 1, 8, 1, 0, NULL, NULL);
    SndCall(6, 5, NULL, 0, 0, NULL);
    CamCtrl.CutCall(0x10);
    for (;;) {
        if (IS_SKIP()) {
            RMF_ON(RMF_SKIPPED);
            pWork->gate[0].setEndPos();
            pWork->gate[1].setEndPos();
            break;
        }
        pWork->gate[1].move();
        if (!pWork->gate[0].move()) {
            break;
        }
        SceSleep(1);
    }
    SndCall(6, 6, NULL, 0, 0, NULL);
    for (u32 i = 0; i < 15; i++) {
        if (IS_SKIP()) {
            RMF_ON(RMF_SKIPPED);
            FadeIn(0, 10);
            SubScreenWait(20);
            break;
        }
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
}

static void lookGate()
{
    SceMesSet(3, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }
    RSF_ON(pG->room_no, RSF_GATE_OPEN);
    Flg_on(pG->door_flag, 0x49);
    SceAtSetEnable(0x13, false);
    RMF_OFF(RMF_SKIPPED);
    SceEventStart(true);
    openGate();
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(0x12, false);
    SceExec(SCE_TASK_ANY, (void*)trapTask, NULL, 6, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        SceAtDataSet_exec(0x15, SCE_LEVEL_ANY, 0, (void*)lookLever, NULL, 1);
    }
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void initGate()
{
    Vec move = { 0.0f, 2800.0f, 0.0f };
    cObj* obj0 = SmdGetObjPtr(0x13);
    cObj* obj1 = SmdGetObjPtr(0x21);
    if (obj0 && obj1) {
        pWork->gate[0].initMove1_pos(obj0, 60, move, 20.0f, 0.0f);
        pWork->gate[1].initMove1_pos(obj1, 60, move, 20.0f, 0.0f);
    }
    if (!RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        SceAtDataSet_exec(0x13, SCE_LEVEL_ANY, 0, (void*)lookGate, NULL, 1);
    } else {
        pWork->gate[0].setReverse(true);
        pWork->gate[1].setReverse(true);
        SceAtSetEnable(0x12, false);
        SceExec(SCE_TASK_ANY, (void*)trapTask, NULL, 6, SCE_PRIORITY_2, NULL);
        if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
            SceAtDataSet_exec(0x15, SCE_LEVEL_ANY, 0, (void*)lookLever, NULL, 1);
        }
    }
    initLever();
}

/* The lift to room 225: up, or down from there */
static void liftTask(int leave)
{
    cObj* obj = SmdGetObjPtr(7);

    if (obj == NULL) {
        if (leave == 1) {
            return;
        }
        SceExit();
    }
    obj->be_flag |= BE_MOVE;
    pPL->setNoSuspend(1);
    Vec move = { 0.0f, 3000.0f, 0.0f };
    cSceObj lift;
    lift.initMove1_pos(obj, 90, move, 10.0f, 0.0f);
    lift.setVibration(10, 10, 2.0f, 1.0f, 4.0f);
    lift.addChild(pPL);
    SceEventStart(false);
    DPF_ON(DISP_FLAG_06);
    if (leave == 1) {
        CamCtrl.CutCall(0xE);
        SndCall(6, 7, NULL, 0, 0, NULL);
        for (u32 i = 0; i < 90; i++) {
            lift.move();
            if (i == 60) {
                FadeOut(1, 30);
            }
            SceSleep(1);
        }
    } else {
        CamCtrl.CutCall(0xF);
        lift.setReverse(true);
        SndCall(6, 7, NULL, 0, 0, NULL);
        for (u32 i = 0; i < 90; i++) {
            lift.move();
            SceSleep(1);
        }
        SndCall(6, 8, NULL, 0, 0, NULL);
        SceSleep(15);
        CamCtrl.Comeback(0);
    }
    DPF_OFF(DISP_FLAG_06);
    SceEventEnd(0);
    if (leave == 0) {
        SceExit();
    }
}

static void liftLeave()
{
    liftTask(1);
    if (!RSF_CK(pG->room_no, RSF_LEFT)) {
        RSF_ON(pG->room_no, RSF_LEFT);
        SubScreenWait(20);
        SceSleep(16);
        SceSetChapterEnd((CHAPTER_NO)11, 0xC);
    } else {
        SceAtExecute(0xC);
    }
    SceExit();
}

/* The music from the moment an enemy finds the player until all are dead */
static void bgmTask()
{
    while (SceCkFindPL(NULL) != 1) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 3, true);
    while (SceCountEmAlive(0x2D, -1)) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

/* It stays up when it is there the next time. */
void TRAP::stop(bool on)
{
    stop_high = on;
}

void TRAP::move()
{
    if (start_time > 0) {
        start_time--;
        return;
    }
    switch (step) {
    case 0:
        SndCall(6, 2, &obj->pos, 0, 0, NULL);
        step = 1;
    case 1:
        obj->pos.y += 35.0f;
        if (is_low == 1) {
            if (obj->pos.y - org_y >= 1600.0f) {
                SceAtSetEnable(at, false);
                is_low = 0;
            }
            ckHit();
        }
        if (obj->pos.y > org_y + 2800.0f) {
            obj->pos.y = org_y + 2800.0f;
            speed = 0.0f;
            time = add_time + 12;
            step = 2;
        }
        break;
    case 2:
        if (stop_high != 1) {
            time--;
            if (time <= 0) {
                step = 3;
            }
        }
        break;
    case 3:
        obj->pos.y -= speed;
        speed += 40.0f;
        if (is_low == 0) {
            if (obj->pos.y - org_y <= 1600.0f) {
                SceAtSetEnable(at, true);
                is_low = 1;
            }
        }
        if (obj->pos.y < org_y) {
            Vec pos = { 0.0f, -4400.0f, 0.0f };
            PSVECAdd(&pos, &obj->pos, &pos);
            EstSet(NULL, -1, &pos, NULL, 1, 0, 1, 0, NULL, NULL);
            SndCall(6, 3, &obj->pos, 0, 0, NULL);
            obj->pos.y = org_y;
            time = 30;
            step = 4;
        }
        break;
    case 4:
        if (stop_low != 1) {
            time--;
            if (time <= 0) {
                step = 0;
            }
        }
        break;
    }
    if (is_low == 1) {
        ckHit();
    }
}

static void stopTrap()
{
    pWork->trap[0].stop(true);
    pWork->trap[1].stop(true);
    pWork->trap[3].stop(true);
    SceExit();
}

static void trapTask()
{
    u32 i;

    for (i = 0; i < TRAP_NUM; i++) {
        pWork->trap[i].init(&data_tbl[i]);
    }
    SceSleep(1);
    if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        SceExec(SCE_TASK_ANY, (void*)stopTrap, NULL, 2, SCE_PRIORITY_2, NULL);
    }
    while (!RSF_CK(pG->room_no, RSF_LEFT)) {
        for (i = 0; i < TRAP_NUM; i++) {
            pWork->trap[i].move();
        }
        SceSleep(1);
    }
    for (i = 0; i < TRAP_NUM; i++) {
        pWork->trap[i].stop(true);
    }
    SceExit();
}

static void lookLeverEnd()
{
    if (RMF_CK(RMF_SKIPPED)) {
        pWork->lever.setEndPos();
        if (!RMF_CK(RMF_TRAP_STOPPED)) {
            SceExec(SCE_TASK_ANY, (void*)stopTrap, NULL, 2, SCE_PRIORITY_2, NULL);
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The lever that stops the traps */
static void lookLever()
{
    SceMesSet(4, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }
    RSF_ON(pG->room_no, RSF_LEVER_PULLED);
    SceAtSetEnable(0x15, false);
    RMF_OFF(RMF_TRAP_STOPPED);
    SceSetEventCancel(true, (void*)lookLeverEnd, NULL, RMF_SKIPPED, true);
    SceEventStart(true);
    CamCtrl.CutCall(0x19);
    SceSleep(15);
    SndCall(6, 9, NULL, 0, 0, NULL);
    while (pWork->lever.move()) {
        SceSleep(1);
    }
    RMF_ON(RMF_TRAP_STOPPED);
    SceExec(SCE_TASK_ANY, (void*)stopTrap, NULL, 2, SCE_PRIORITY_2, NULL);
    SceSleep(150);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    lookLeverEnd();
    SceExit();
}

static void initLever()
{
    Vec ang = { 0.0f, 0.0f, 1.3f };
    cObj* obj = SmdGetObjPtr(0x26);
    pWork->lever.initMove1_ang(obj, 8, ang, 30.0f, 0.0f, SCE_OBJ_PARTS_ANG);
    pWork->lever.setVibration(2, 2, 3.0f, 0.0f, 3.0f);
    if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        pWork->lever.setEndPos();
    }
}

/* The hole in the wall shows a picture that the game draws itself. */
static void setTexBlend()
{
    TEXBLEND_TBL* tbl = &tex_blend;

    if (GetTexRenderMgr(&pWork->tex_render)) {
        tbl->num = 1;
        tbl->field_0x01 = 0;
        tbl->tex[0].no = 0xF7;
        tbl->tex[0].render_no = pWork->tex_render->no;
        pWork->tex_render->type = (RTX_REPTYPE)1;
        EstSet(NULL, -1, NULL, NULL, 1, 0x12, pWork->tex_render->est_flag | 1, 0, NULL, NULL);
    }
    cObj* obj = SmdGetObjPtr(4);
    obj->model_info->alpha_type = 1;
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->setBlendType((TEXANM_BLND_TYPE)1);
}
