/* Room 332: the fight with Saddler: cranes that hit him, hatches in the floor */
#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "cockpit.h"
#include "dvd.h"
#include "em.h"
#include "em31.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "eprintf.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "id_sys.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "obj_pillar.h"
#include "obj_rocket.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "st3.h"
#include "sub.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R332_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_END_DONE = 1,
    RSF_ROCKET_SEEN = 2,             /* the rocket launcher was thrown to the player */
    RSF_DEAD_BY_ROCKET = 3,
    RSF_DEAD = 4,
    RSF_DOWN_SEEN = 5,               /* how he goes down for the first time */
    RSF_CRANE0_BROKEN = 6,
    RSF_CRANE1_BROKEN = 7,
};

/* What holds until the player leaves. */
enum R332_ROOM_FLAG {
    RMF_CRANE0_HIT = 1,
    RMF_CRANE1_HIT = 2,
    RMF_JUMPS = 3,                   /* the player jumps over a hatch */
    RMF_ROCKET_HIT = 4,
    RMF_FIGHT_STARTED = 5,
    RMF_CANCEL_END = 6,
    RMF_HATCHES_SHUT = 7,            /* for good, after the fight */
    RMF_WAS_ON_HATCH0 = 8,
    RMF_WAS_ON_HATCH1 = 9,
    RMF_HATCHES_WAIT = 11,           /* during a scene */
    RMF_PL_FALLS = 12,
    RMF_MOVIE_SEEN = 15,             /* the film of the rocket */
    RMF_ON_HATCH0 = 64,              /* the areas of the room set these two */
    RMF_ON_HATCH1 = 65,
};

#define CRANE_NUM 2
#define BEAM_NUM 5
#define PILLAR_NUM 3

/* A place of the floor whose two halves open. */
struct R332_HATCH {
    int close;                       /* 0x00: how it is now */
    int timer;                       /* 0x04 */
};

struct R332_WORK {
    cObj* crane[CRANE_NUM];          /* 0x00 */
    cObj* beam[CRANE_NUM][BEAM_NUM]; /* 0x08: what a crane carries */
    cObjPillar* pillar[PILLAR_NUM];  /* 0x30 */
    cEmHit* crane_hit[CRANE_NUM];    /* 0x3C */
    cEmWrap saddler;                 /* 0x44 */
    cEmWrap body;                    /* 0x50 */
    u8 field_0x5c[0x4];              /* 0x5C */
    float fall_speed;                /* 0x60 */
    cObj* field_0x64;                /* 0x64 */
    u32 field_0x68;                  /* 0x68 */
    u8 field_0x6c[0x4];              /* 0x6C */
    Vec pl_pos;                      /* 0x70 */
    Vec pl_ang;                      /* 0x80 */
    int push_count;                  /* 0x90: how often the button was pressed */
    int hang_time;                   /* 0x94 */
    u8 field_0x98[0x4];              /* 0x98 */
    int side;                        /* 0x9C: from where the player jumps */
    SCE_TASK* hatch_task[2];         /* 0xA0 */
    R332_HATCH hatch[2];             /* 0xA8 */
    cSat* hatch_eat[4];              /* 0xB8 */
    u32 str_id;                      /* 0xC8 */
    u8 field_0xcc[0x4];              /* 0xCC */
    CAMERA camera;                   /* 0xD0 */
};

static R332_WORK* pWork;

static void arriveTask();
static void fallMove(cPlayer* pl);
static void jumpMove(cPlayer* pl);
static int getHatchSide();
static void setHatch(int no, int close);
static void initHatch(int no, int close);
static void moveHatch(int no, int close);
static void hatchTask(int no);
static void downTask();
static void downEnd();
static void dieTask(int type);
static void dieEnd(int type);
static void craneDown(int no);
static void craneUp(int no);
static void moveCraneSwitch(int no, int up);
static void craneTask(int no);
static void craneEnd(int no, u32 at);
static void eventS00();
static void eventS00End();
static void eventS10();
static void eventS20();
void Evt_R332S00_Func(Event* evt, u32 arg);
void Evt_R332S10_Func(Event* evt, u32 arg);
void Evt_R332S20_Func(Event* evt, u32 arg);

static ElevatorParam lift = {
    1, 36, { 0 }, { -45093.0f, 15811.0f, 47400.0f }, { -45120.0f, 15800.0f, 47200.0f }, { 0.0f, 1.54f, 0.0f }, 7, 5, { 0 }, 7, { 0 },
    { -44950.0f, 1745.0f, 47280.0f }, { 0.0f, 1.49f, 0.0f }, 0x331
};

/* Where the switch of a crane stands before and after. */
static float switch_top[CRANE_NUM] = { 21180.0f, 19670.0f };
static float switch_bottom[CRANE_NUM] = { 20910.0f, 19400.0f };

Vec posSTbl[4] = {
    { -49272.0f, 17311.0f, 59394.0f },
    { -38880.0f, 15811.0f, 59394.0f },
    { -49272.0f, 17311.0f, 83192.0f },
    { -38880.0f, 15811.0f, 83192.0f },
};

/* How far the two halves of a hatch turn. */
static const float hatch_ang[2] = { 83.0f * PI / 180.0f, 97.0f * PI / 180.0f };

/* A flag of this room in the saved game, its number from a table. */
inline u32 ckRoomFlag(int no, u16 room_no) { return RSF_CK(room_no, no); }

void R332Init()
{
    pWork = (R332_WORK*)mem_calloc(sizeof(R332_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_60);
    pWork->field_0x64 = NULL;
    pWork->field_0x68 = 0;
    pWork->hatch_task[0] = NULL;
    pWork->hatch_task[1] = NULL;
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)SceElevator, &lift, 1);
    SceAtSetActColor(0, (SCEAT_ACT_COL)1);
    EvtMgr.SetFunc("evt_r332s00_func", (u32)Evt_R332S00_Func);
    EvtMgr.SetFunc("evt_r332s10_func", (u32)Evt_R332S10_Func);
    EvtMgr.SetFunc("evt_r332s20_func", (u32)Evt_R332S20_Func);
    EvtMgr.SetFunc("evt_r332s97_func", (u32)Evt_R332S00_Func);
    EvtMgr.SetFunc("evt_r332s98_func", (u32)Evt_R332S10_Func);
    EvtMgr.SetFunc("evt_r332s99_func", (u32)Evt_R332S20_Func);
    if (!SCF_CK(SCENARIO_FLAG_36)) {
        SceExec(SCE_TASK_ANY, (void*)eventS00, NULL, 2, SCE_PRIORITY_2, NULL);
        u32 size;
        const char* file = strstr("event/evd/r332s00.evd", "evd/");
        if (file) {
            Dvd.FileExistCheck(file, &size);
        }
        u32 size2;
        file = strstr("event/evd/r332s10.evd", "evd/");
        if (file) {
            Dvd.FileExistCheck(file, &size2);
        }
        SceAtSetEnable(0, false);
        SceAtSetEnable(9, true);
        Flg_off(pG->door_flag, 0x74);
        EmReadSearch(GetEmIdFromList(0xA9) & 0xFF, NULL, 0);
        SmdSetTrans(7, 0);
    } else {
        SceExec(SCE_TASK_ANY, (void*)arriveTask, NULL, 0, SCE_PRIORITY_2, NULL);
        st3_startCountDown();
        SceAtSetEnable(0, true);
        SceAtSetEnable(9, false);
        Flg_on(pG->door_flag, 0x74);
        SmdSetTrans(10, 1);
        SndBgmTblSet(0x332, 1);
        SndRoomStrStart(1, 0, true);
        EstSet(NULL, -1, NULL, NULL, 1, 15, 1, 0, NULL, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_ROCKET_SEEN)) {
        SceAtSetEnable(0x84, false);
    }
    initHatch(0, 1);
    initHatch(1, 1);
    EstSet(NULL, -1, NULL, NULL, 1, 5, 1, 2, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 6, 1, 3, NULL, NULL);

    Vec eat_ang = { 0.0f, 0.0f, 0.0f };
    pWork->hatch_eat[0] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &posSTbl[0], &eat_ang, 2);
    pWork->hatch_eat[1] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &posSTbl[1], &eat_ang, 4);
    pWork->hatch_eat[2] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &posSTbl[2], &eat_ang, 3);
    pWork->hatch_eat[3] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &posSTbl[3], &eat_ang, 1);
    PlRegistMotion(DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

    Vec crane_pos[CRANE_NUM] = {};
    Vec crane_ang[CRANE_NUM] = {};
    u32 crane_mot[CRANE_NUM] = { DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34) };
    u32 beam_mot[BEAM_NUM] = { DataAdr(pG->room_data, 58), DataAdr(pG->room_data, 59), DataAdr(pG->room_data, 60),
                               DataAdr(pG->room_data, 61), DataAdr(pG->room_data, 62) };
    int flag_no[CRANE_NUM] = { RSF_CRANE0_BROKEN, RSF_CRANE1_BROKEN };
    int switch_no[CRANE_NUM] = { 33, 32 };
    for (int i = 0; i < CRANE_NUM; i++) {
        pWork->crane[i] = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), crane_pos[i], crane_ang[i], 16, false);
        cObj* crane = pWork->crane[i];
        if (crane) {
            cModelInfo* info = ModInfoMgr.create(DataAdr(pG->room_data, 63), DataAdr(pG->room_data, 32));
            if (info) {
                crane->addModel(info);
            }
            crane->be_flag |= BE_NO_CLIP;
            MotionSetCore(crane, &crane->motion, (void*)crane_mot[i], NULL, 0, 5, 0);
            crane->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(sizeof(ATTACH_CAMERA), NULL, 0, true, 13, 16);
            pWork->crane_hit[i] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), NULL, NULL, 1);
            if (pWork->crane_hit[i]) {
                pWork->crane_hit[i]->setParent((cEm*)crane, 4, 0);
            }
            if (!ckRoomFlag(flag_no[i], pG->room_no)) {
                for (int j = 0; j < BEAM_NUM; j++) {
                    Vec pos = { 0.0f, 0.0f, 0.0f };
                    Vec ang = { 0.0f, 0.0f, 0.0f };
                    pWork->beam[i][j] = SetObjSmd(DataAdr(pG->room_data, 56), DataAdr(pG->room_data, 57), pos, ang, 16, false);
                    cObj* beam = pWork->beam[i][j];
                    if (beam) {
                        beam->be_flag |= BE_NO_CLIP;
                        MotionSetCore(beam, &beam->motion, (void*)beam_mot[j], NULL, 0, 4, 0);
                        beam->setParent(crane, 4, pos, ang);
                    }
                }
                cObj* obj = SmdGetObjPtr(switch_no[i]);
                obj->setPos(obj->pos.x, switch_top[i], obj->pos.z);
            } else {
                ModelInfoSetTrans(crane, 1, false);
                cObj* obj = SmdGetObjPtr(switch_no[i]);
                obj->setPos(obj->pos.x, switch_bottom[i], obj->pos.z);
            }
        }
    }
    if (!SCF_CK(SCENARIO_FLAG_36)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)craneTask, (void*)0, 1);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)craneTask, (void*)1, 1);
    }

    Vec pillar_pos[PILLAR_NUM] = {
        { -32800.0f, 15811.0f, 63600.0f },
        { -32900.0f, 15811.0f, 73500.0f },
        { -55000.0f, 17311.0f, 72000.0f },
    };
    Vec pillar_ang[PILLAR_NUM] = {};
    for (int i = 0; i < PILLAR_NUM; i++) {
        pWork->pillar[i] = SetPillar(DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40), &pillar_pos[i], &pillar_ang[i]);
        if (pWork->pillar[i]) {
            pWork->pillar[i]->setMotion(DataAdr(pG->room_data, 41));
        }
    }
}

void R332Main()
{
    if (RSF_CK(pG->room_no, RSF_START_DONE) && !RMF_CK(RMF_PL_FALLS) && !RSF_CK(pG->room_no, RSF_END_DONE) &&
        !RSF_CK(pG->room_no, RSF_DEAD) && !RSF_CK(pG->room_no, RSF_DEAD_BY_ROCKET)) {
        cEm31* saddler = (cEm31*)pWork->saddler.getPtr();
        if (saddler) {
            if (!RSF_CK(pG->room_no, RSF_DEAD_BY_ROCKET) && RMF_CK(RMF_ROCKET_HIT)) {
                RSF_ON(pG->room_no, RSF_DEAD_BY_ROCKET);
                SceExec(SCE_TASK_ANY, (void*)dieTask, (void*)0, 0, SCE_PRIORITY_2, NULL);
                return;
            }
            if (!RSF_CK(pG->room_no, RSF_DEAD) && saddler->hp <= 0) {
                RSF_ON(pG->room_no, RSF_DEAD);
                SceExec(SCE_TASK_ANY, (void*)dieTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
                return;
            }
            if (!RSF_CK(pG->room_no, RSF_ROCKET_SEEN) && (saddler->ckRocketEnable() || DebugTrg(1))) {
                RSF_ON(pG->room_no, RSF_ROCKET_SEEN);
                SceExec(SCE_TASK_ANY, (void*)eventS20, NULL, 0, SCE_PRIORITY_2, NULL);
                return;
            }
        }
        cEm31* body = (cEm31*)pWork->body.getPtr();
        if (body) {
            if (!RSF_CK(pG->room_no, RSF_DOWN_SEEN) && body->ckDownEnable() == true) {
                RSF_ON(pG->room_no, RSF_DOWN_SEEN);
                SceExec(SCE_TASK_ANY, (void*)downTask, NULL, 0, SCE_PRIORITY_2, NULL);
                return;
            }
        }
        if (!SCF_CK(SCENARIO_FLAG_36) && Flg_ck(pG->item_flag, 36) && !RMF_CK(RMF_HATCHES_SHUT)) {
            RMF_ON(RMF_HATCHES_SHUT);
            if (pWork->hatch_task[0]) {
                SceKill(pWork->hatch_task[0]);
            }
            if (pWork->hatch_task[1]) {
                SceKill(pWork->hatch_task[1]);
            }
            pWork->hatch_task[0] = NULL;
            pWork->hatch_task[1] = NULL;
            initHatch(0, 0);
            initHatch(1, 0);
        }
    }
    st3_checkCountDown();
}

/* The room after the fight: the two are only made so that their files are there. */
static void arriveTask()
{
    SceSleep(1);
    pWork->saddler.setEm(0xA8, -1, true, true, true);
    pWork->body.setEm(0xA9, -1, true, true, true);
    pWork->saddler.destroy();
    pWork->body.destroy();
    CamCtrl.clearAttachCamera();
    SceExit();
}

/* The player falls through an open hatch. */
static void fallMove(cPlayer* pl)
{
    cModel* model = pl;
    float accel = 10.0f;

    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 47), NULL, 3, 0x201, 0);
        RMF_ON(RMF_PL_FALLS);
        KeyStop(0x540EFCF1000);
        pl->atari_info.off();
        pl->be_flag &= ~BE_FOOT_SHADOW;
        PlSetDamageSe(10);
        pWork->fall_speed = 100.0f;
        pl->r_no[2]++;
    case 1:
        if (model->motion.seq_frame > 22.7f && model->motion.seq_frame < 23.3f) {
            pl->r_no[2]++;
            pl->r_no[3] = 0;
        }
        MotionMove(pl, NULL);
        break;
    case 2:
        pl->r_no[3]++;
        FadeOut(2, 40);
        pl->r_no[2]++;
        pl->r_no[3] = 0;
        break;
    case 3:
        pl->r_no[3]++;
        if (pl->r_no[3] >= 40) {
            pl->be_flag &= ~BE_TRANS;
            STA_ON(STATUS_FLAG_67);
            DiedemoExec(0, 1);
            pl->r_no[2]++;
        }
        break;
    }
    pl->dmg_info.time = 120;
    pWork->fall_speed += accel;
    pl->setPos(pl->pos.x, pl->pos.y - pWork->fall_speed, pl->pos.z);

    Vec pos;
    Vec target;
    pos.x = pl->pos.x;
    pos.y = 30000.0f;
    pos.z = pl->pos.z + 2000.0f;
    target.x = pl->pos.x;
    target.y = pl->pos.y;
    target.z = pl->pos.z;
    SceCamMove(&pos, &target, 50.0f);
}

/* The player jumps over an open hatch, holds on to the edge and climbs up. */
static void jumpMove(cPlayer* pl)
{
    static int push_start = 40;
    int side = pWork->side;
    Vec start_pos[4] = {
        { -42094.2f, 15861.0f, 81852.7f },
        { -45909.1f, 17360.9f, 82094.8f },
        { -42094.0f, 15861.0f, 58030.1f },
        { -45909.1f, 17360.9f, 58270.8f },
    };
    Vec hang_pos[4] = {
        { -39097.2f, 15861.0f, 81905.4f },
        { -49058.3f, 17360.9f, 82042.0f },
        { -39097.2f, 15861.0f, 58083.3f },
        { -49058.3f, 17360.9f, 58271.2f },
    };
    Vec end_pos[4] = {
        { -39098.9f, 15861.0f, 81898.6f },
        { -48904.4f, 17360.9f, 82048.9f },
        { -39098.9f, 15861.0f, 58076.5f },
        { -48904.4f, 17360.9f, 58224.8f },
    };
    Vec ang[4] = {
        { 0.0f, PI / 2.0f, 0.0f },
        { 0.0f, -PI / 2.0f, 0.0f },
        { 0.0f, PI / 2.0f, 0.0f },
        { 0.0f, -PI / 2.0f, 0.0f },
    };

    cModel* model = pl;
    switch (pl->r_no[2]) {
    case 0:
        Cckpt.lifeMeterDisp(false);
        KeyStop(0x540EFCF1000);
        pl->atari_info.off();
        RMF_ON(RMF_JUMPS);
        pPL->pos.x = start_pos[side].x;
        pPL->pos.y = start_pos[side].y;
        pPL->pos.z = start_pos[side].z;
        pPL->ang.x = ang[side].x;
        pPL->ang.y = ang[side].y;
        pPL->ang.z = ang[side].z;
        pPL->be_flag &= ~BE_FOOT_SHADOW;
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 44), NULL, 10, 0x201, 0);
        pWork->push_count = 0;
        pWork->hang_time = 0;
        pl->r_no[2]++;
    case 1:
        pl->dmg_info.time = 120;
        if (model->motion.seq_frame >= push_start) {
            if (Key.trg & 0x10000000000) {
                pWork->push_count++;
            }
            ActBtn.set((ACTION_TYPE)0x19, SCE_PRIORITY_12, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL, NULL);
        }
        if (model->motion.seq_frame > 9.7f && model->motion.seq_frame < 10.3f) {
            SndCall(1, 0x10, &pPL->pos, 0, 0, NULL);
        }
        if (model->motion.seq_frame > 23.7f && model->motion.seq_frame < 24.3f) {
            SndCall(1, 0x34, &pPL->pos, 0, 0, NULL);
        }
        if (model->motion.seq_frame > 29.7f && model->motion.seq_frame < 30.3f) {
            SndCall(1, 0x4F, &pPL->pos, 0, 0, NULL);
        }
        if (MotionMove(pl, NULL)) {
            pPL->pos.x = hang_pos[side].x;
            pPL->pos.y = hang_pos[side].y;
            pPL->pos.z = hang_pos[side].z;
            pPL->ang.x = ang[side].x;
            pPL->ang.y = ang[side].y;
            pPL->ang.z = ang[side].z;
            MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 45), NULL, 10, 0x205, 0);
            MotionMove(pl, NULL);
            pl->r_no[2]++;
        }
        break;
    case 2:
        pl->dmg_info.time = 120;
        if (Key.trg & 0x10000000000) {
            pWork->push_count++;
        }
        ActBtn.set((ACTION_TYPE)0x19, SCE_PRIORITY_12, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL, NULL);
        MotionMove(pl, NULL);
        pWork->hang_time++;
        if (pWork->hang_time > 90) {
            pPL->pos.x = end_pos[side].x;
            pPL->pos.y = end_pos[side].y;
            pPL->pos.z = end_pos[side].z;
            pPL->ang.x = ang[side].x;
            pPL->ang.y = ang[side].y;
            pPL->ang.z = ang[side].z;
            if (pWork->push_count > 10) {
                MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 46), NULL, 3, 0x201, 0);
                MotionMove(pl, NULL);
                pWork->str_id = SndStrPlayBlock(1, 0x2F, 0.0f);
                pl->r_no[2]++;
            } else {
                DiedemoExec(40, 1);
                pl->atari_info.off();
                SndCall(1, 0x4A, &pPL->pos, 0, 0, NULL);
                MotionSetCore(pl, &pl->motion, (void*)DataAdr(pG->room_data, 47), NULL, 3, 0x201, 0);
                MotionMove(pl, NULL);
                pl->r_no[2] = 10;
            }
        }
        break;
    case 3:
        pl->dmg_info.time = 120;
        if (MotionMove(pl, NULL)) {
            pPL->be_flag |= BE_FOOT_SHADOW;
            RMF_OFF(RMF_JUMPS);
            pl->atari_info.on();
            SPF_OFF(STOP_FLAG_00);
            SceEventStart(false);
            SceEventEnd(0);
            EndPlDamage();
        }
        break;
    case 10:
        pl->dmg_info.time = 120;
        if (MotionMove(pl, NULL)) {
            pl->be_flag &= ~BE_TRANS;
            pl->r_no[2]++;
        }
        break;
    }
}

/* At which side of which hatch the player stands and looks at it, 4 = at none. */
static int getHatchSide()
{
    int side = 4;

    if (Flg_ck(pG->loop_flag, 0)) {
        side = 3;
        if (pPL->ang.y > 0.0f) {
            side = 2;
        }
    }
    if (Flg_ck(pG->loop_flag, 1)) {
        side = 1;
        if (pPL->ang.y > 0.0f) {
            side = 0;
        }
    }
    return side;
}

static void setHatch(int no, int close)
{
    pWork->hatch[no].close = close;
    pWork->hatch[no].timer = 0;
}

/* The walls on the two halves of a hatch turn with them. */
inline void setHatchEat(cObj* left, cObj* right, int eat_l, int eat_r)
{
    if (pWork->hatch_eat[eat_l]) {
        pWork->hatch_eat[eat_l]->setCoord(posSTbl[eat_l], left->ang);
    }
    if (pWork->hatch_eat[eat_r]) {
        pWork->hatch_eat[eat_r]->setCoord(posSTbl[eat_r], right->ang);
    }
}

static void initHatch(int no, int close)
{
    int left_no;
    int right_no;
    u32 at;
    int est_group;
    int eat_l;
    int eat_r;
    int est;

    pWork->hatch[no].close = close;
    pWork->hatch[no].timer = 0;
    if (no == 0) {
        left_no = 15;
        right_no = 16;
        at = 5;
        est_group = 2;
        eat_l = 0;
        eat_r = 1;
    } else {
        left_no = 17;
        right_no = 18;
        at = 6;
        est_group = 3;
        eat_l = 2;
        eat_r = 3;
    }
    if (no == 0) {
        est = pWork->hatch[0].close == 0 ? 7 : 5;
    } else {
        est = pWork->hatch[no].close == 0 ? 8 : 6;
    }
    cObj* left = SmdGetObjPtr(left_no);
    if (!left) {
        return;
    }
    cObj* right = SmdGetObjPtr(right_no);
    if (!right) {
        return;
    }
    if (pWork->hatch[no].close == 0) {
        EffectEspDelete(1, est_group, NULL, NULL);
        EffectEspgenDelete(1, est_group, NULL);
        EffectEfmDelete(1, est_group, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, est, 1, est_group, NULL, NULL);
        SceAtSetEnable(at, true);
        left->setAng(left->ang.x, left->ang.y, -hatch_ang[0]);
        right->setAng(right->ang.x, right->ang.y, hatch_ang[1]);
        setHatchEat(left, right, eat_l, eat_r);
    } else {
        left->setAng(left->ang.x, left->ang.y, -0.0f);
        right->setAng(right->ang.x, right->ang.y, 0.0f);
        setHatchEat(left, right, eat_l, eat_r);
        SceAtSetEnable(at, false);
        EffectEspDelete(1, est_group, NULL, NULL);
        EffectEspgenDelete(1, est_group, NULL);
        EffectEfmDelete(1, est_group, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, est, 1, est_group, NULL, NULL);
    }
}

/* The value on the way from start to end. */
#define LERP(start, end, frame, max) (((end) - (start)) * (frame) / (max) + (start))

static void moveHatch(int no, int close)
{
    int left_no;
    int right_no;
    u32 at;
    int est_group;
    int eat_l;
    int eat_r;
    int est;
    int i;
    Vec pos;

    pWork->hatch[no].close = close;
    pWork->hatch[no].timer = 0;
    if (no == 0) {
        left_no = 15;
        right_no = 16;
        at = 5;
        est_group = 2;
        eat_l = 0;
        eat_r = 1;
    } else {
        left_no = 17;
        right_no = 18;
        at = 6;
        est_group = 3;
        eat_l = 2;
        eat_r = 3;
    }
    if (no == 0) {
        est = pWork->hatch[0].close == 0 ? 7 : 5;
    } else {
        est = pWork->hatch[no].close == 0 ? 8 : 6;
    }
    cObj* left = SmdGetObjPtr(left_no);
    if (!left) {
        return;
    }
    cObj* right = SmdGetObjPtr(right_no);
    if (!right) {
        return;
    }
    pos.x = (left->pos.x + right->pos.x) * 0.5f;
    pos.y = (left->pos.y + right->pos.y) * 0.5f;
    pos.z = (left->pos.z + right->pos.z) * 0.5f;
    if (pWork->hatch[no].close == 0) {
        EffectEspDelete(1, est_group, NULL, NULL);
        EffectEspgenDelete(1, est_group, NULL);
        EffectEfmDelete(1, est_group, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, est, 1, est_group, NULL, NULL);
        SndCall(6, 0, &pos, 0, 0, NULL);
        SceAtSetEnable(at, true);
        for (i = 0; i < 10; i++) {
            float ang_l = LERP(0.0f, hatch_ang[0], i, 10.0f);
            float ang_r = LERP(0.0f, hatch_ang[1], i, 10.0f);
            left->setAng(left->ang.x, left->ang.y, -ang_l);
            right->setAng(right->ang.x, right->ang.y, ang_r);
            setHatchEat(left, right, eat_l, eat_r);
            SceSleep(1);
        }
        left->setAng(left->ang.x, left->ang.y, -hatch_ang[0]);
        right->setAng(right->ang.x, right->ang.y, hatch_ang[1]);
        setHatchEat(left, right, eat_l, eat_r);
        for (i = 0; i < 5; i++) {
            left->setAng(left->ang.x, left->ang.y, -hatch_ang[0] + fRand1_1() * PI / 180.0f * 2.0f);
            right->setAng(right->ang.x, right->ang.y, fRand1_1() * PI / 180.0f * 2.0f + hatch_ang[1]);
            SceSleep(1);
        }
    } else {
        SndCall(6, 1, &pos, 0, 0, NULL);
        for (i = 0; i < 50; i++) {
            float ang_l = LERP(hatch_ang[0], 0.0f, i, 50.0f);
            float ang_r = LERP(hatch_ang[1], 0.0f, i, 50.0f);
            left->setAng(left->ang.x, left->ang.y, -ang_l);
            right->setAng(right->ang.x, right->ang.y, ang_r);
            setHatchEat(left, right, eat_l, eat_r);
            SceSleep(1);
        }
        left->setAng(left->ang.x, left->ang.y, -0.0f);
        right->setAng(right->ang.x, right->ang.y, 0.0f);
        setHatchEat(left, right, eat_l, eat_r);
        SceAtSetEnable(at, false);
        EffectEspDelete(1, est_group, NULL, NULL);
        EffectEspgenDelete(1, est_group, NULL);
        EffectEfmDelete(1, est_group, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, est, 1, est_group, NULL, NULL);
    }
}

/* A hatch opens and closes for ever. */
static void hatchTask(int no)
{
    u32 on_flag;
    u32 old_flag;
    int i;

    if (no == 0) {
        on_flag = RMF_ON_HATCH0;
        old_flag = RMF_WAS_ON_HATCH0;
    } else {
        on_flag = RMF_ON_HATCH1;
        old_flag = RMF_WAS_ON_HATCH1;
    }
    if (pWork->hatch[no].close == 0) {
        for (pWork->hatch[no].timer = 0; pWork->hatch[no].timer < 180; pWork->hatch[no].timer++) {
            while (RMF_CK(RMF_HATCHES_WAIT)) {
                SceSleep(1);
            }
            if (pWork->hatch[no].timer == 90) {
                int est;
                int est_group;
                if (no == 0) {
                    est = 2;
                    est_group = 2;
                } else {
                    est = 4;
                    est_group = 3;
                }
                EffectEspDelete(1, est_group, NULL, NULL);
                EffectEspgenDelete(1, est_group, NULL);
                EffectEfmDelete(1, est_group, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, est, 1, est_group, NULL, NULL);
            }
            if (RMF_CK(on_flag) && pWork->hatch[no].timer >= 120) {
                pWork->side = getHatchSide();
                if (pWork->side != 4) {
                    ActBtn.set((ACTION_TYPE)12, SCE_PRIORITY_12, NULL, NULL, 0x42, (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_TASK, NULL);
                    if (((Key.trg & 0x400000) && (Key.on & 0x800000)) || ((Key.on & 0x400000) && (Key.trg & 0x800000))) {
                        SetPlDamage(NULL, jumpMove);
                        RMF_ON(RMF_JUMPS);
                        break;
                    }
                    if (pWork->hatch[no].timer >= 150 && !RMF_CK(old_flag)) {
                        pWork->hatch[no].timer = 150;
                    }
                }
            }
            if (RMF_CK(on_flag)) {
                RMF_ON(old_flag);
            } else {
                RMF_OFF(old_flag);
            }
            SceSleep(1);
        }
        if (!RMF_CK(RMF_JUMPS) && RMF_CK(on_flag)) {
            SetPlDamage(NULL, fallMove);
        }
    } else {
        for (i = 0; i < 120; i++) {
            SceSleep(1);
        }
    }
    moveHatch(no, pWork->hatch[no].close);
    while (RMF_CK(RMF_JUMPS)) {
        SceSleep(1);
    }
    if (pWork->hatch[no].close == 0) {
        setHatch(no, 1);
    } else {
        setHatch(no, 0);
    }
    pWork->hatch_task[no] = SceExec(SCE_TASK_ANY, (void*)hatchTask, (void*)no, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* He goes down for a while. */
static void downTask()
{
    SceEventStart(true);
    RMF_ON(RMF_HATCHES_WAIT);
    EffectEventDelete();
    cEm31* em = (cEm31*)pWork->body.getPtr();
    if (em) {
        CamCtrl.deleteAttachCamera(em->motion.attach_camera, em);
        em->setNoSuspend(1);
        em->setDownBody();
    }
    em = (cEm31*)pWork->saddler.getPtr();
    if (em) {
        em->setNoSuspend(1);
    }
    CamCtrl.clearAttachCamera();
    SceSetEventCancel(true, (void*)downEnd, NULL, -1, true);
    em = (cEm31*)pWork->body.getPtr();
    if (em) {
        while (!MotionGetState(em)) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    downEnd();
}

static void downEnd()
{
    cEm31* em = (cEm31*)pWork->body.getPtr();
    if (em) {
        em->setNoSuspend(0);
        em->setDownCancel();
    }
    em = (cEm31*)pWork->saddler.getPtr();
    if (em) {
        em->setNoSuspend(0);
    }
    RMF_OFF(RMF_HATCHES_WAIT);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* His end; type 0: by the rocket. */
static void dieTask(int type)
{
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    EffectEspgenDelete(1, 5, NULL);
    SndRoomStrStop(3);
    SndRoomBgmStop(0, 3);
    SndEventStrStop(0);
    if (!RSF_CK(pG->room_no, RSF_ROCKET_SEEN)) {
        EvtMgr.EvtFree("event/evd/r332s20.evd");
    }
    EvtMgr.EvtReadMram("event/evd/r332s10.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
    STA_ON(STATUS_FLAG_46);
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SCF_ON(SCENARIO_FLAG_36);
    if (pWork->hatch_task[0]) {
        SceKill(pWork->hatch_task[0]);
    }
    if (pWork->hatch_task[1]) {
        SceKill(pWork->hatch_task[1]);
    }
    pWork->hatch_task[0] = NULL;
    pWork->hatch_task[1] = NULL;
    initHatch(0, 1);
    initHatch(1, 1);
    pWork->str_id = 0xFFFFFFFF;
    pWork->pl_pos = pPL->pos;
    pWork->pl_ang = pPL->ang;
    pPL->atari_info.off();
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    CamCtrl.deleteAttachCamera(pPL->motion.attach_camera, pPL);
    cEm31* em = (cEm31*)pWork->body.getPtr();
    if (em) {
        CamCtrl.deleteAttachCamera(em->motion.attach_camera, em);
        em->setNoSuspend(1);
    }
    em = (cEm31*)pWork->saddler.getPtr();
    if (em) {
        CamCtrl.deleteAttachCamera(em->motion.attach_camera, em);
        em->setNoSuspend(1);
    }
    CamCtrl.clearAttachCamera();
    em = (cEm31*)pWork->body.getPtr();
    if (em) {
        if (type == 0) {
            em->setDie();
        } else {
            em->setDieNormal();
        }
    }
    RMF_ON(RMF_CANCEL_END);
    pPL->setNoSuspend(1);
    pPL->be_flag &= ~BE_TRANS;
    SYS_OFF(SYSTEM_FLAG_15);
    if (type == 0) {
        RMF_ON(RMF_MOVIE_SEEN);
        Sofdec.Initialize("movie/r332s41.sfd", 0);
    } else {
        Sofdec.Initialize("movie/r332s40.sfd", 0);
    }
    SceSleep(1);
    RMF_OFF(RMF_CANCEL_END);
    dieEnd(type);
}

static void dieEnd(int type)
{
    SYS_ON(SYSTEM_FLAG_15);
    cEm31* em = (cEm31*)pWork->body.getPtr();
    if (em) {
        em->setNoSuspend(0);
        em->setDieCancel();
    }
    em = (cEm31*)pWork->saddler.getPtr();
    if (em) {
        em->setNoSuspend(0);
    }
    if (pWork->field_0x64) {
        ObjMgr.destroy(pWork->field_0x64);
        pWork->field_0x64 = NULL;
    }
    pPL->setNoSuspend(0);
    pPL->be_flag |= BE_TRANS;
    pPL->endEvent(0);
    pPL->pos.x = -53000.0f;
    pPL->pos.y = 17500.0f;
    pPL->pos.z = 82500.0f;
    pPL->ang.x = 0.0f;
    pPL->ang.y = 3.14f;
    pPL->ang.z = 0.0f;
    pPL->atari_info.on();
    if (type == 0) {
        pPL->wep->obj->setDisp(0, false);
        pPL->wep->obj->setDisp(1, false);
        pPL->wep->obj->setDisp(2, false);
        cObjLauncher* launcher = (cObjLauncher*)pPL->wep->obj;
        if (launcher) {
            launcher->grip(false);
            launcher->drop(false);
            launcher->pos.x = pPL->pos.x;
            launcher->pos.y = pPL->pos.y + 200.0f;
            launcher->pos.z = pPL->pos.z;
        }
        pPL->wep->obj->setNoSuspend(0);
    }
    EffectEspDelete(0x2001, 7, NULL, NULL);
    EffectEspgenDelete(0x2001, 7, NULL);
    EffectEfmDelete(0x2001, 7, NULL);
    SceExec(SCE_TASK_ANY, (void*)eventS10, NULL, 0, SCE_PRIORITY_2, NULL);
    SYS_OFF(SYSTEM_FLAG_15);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    SceExit();
}

static void craneDown(int no)
{
    moveCraneSwitch(no, 0);
    SceExit();
}

static void craneUp(int no)
{
    u32 at = no == 0 ? 1 : 2;

    moveCraneSwitch(no, 1);
    SceAtSetEnable(at, true);
    SceExit();
}

static void moveCraneSwitch(int no, int up)
{
    cObj* obj = SmdGetObjPtr(no == 1 ? 32 : 33);
    float accel = 6.475f;
    float speed = 0.0f;

    SndCall(6, 2, &obj->pos, 0, 0, NULL);
    obj->be_flag |= BE_MOVE;
    for (;;) {
        speed += accel;
        if (up == 1) {
            obj->pos.y += speed;
            if (obj->pos.y >= switch_top[no]) {
                obj->pos.y = switch_top[no];
                break;
            }
        } else {
            obj->pos.y -= speed;
            if (obj->pos.y <= switch_bottom[no]) {
                obj->pos.y = switch_bottom[no];
                break;
            }
        }
        SceSleep(1);
    }
}

/* The player swings a crane at him. */
static void craneTask(int no)
{
    static float hit_distance = SQRTF(80000000.0f);
    Vec pos;
    Vec ang;
    cParts* hook;
    cParts* base;
    u32 at;
    void* mot;
    int hit_flag;
    int broken_flag;
    int hit = 0;
    int ended = 0;
    float ang_min;
    float ang_max;
    int est;

    if (no == 0) {
        at = 1;
        mot = (void*)DataAdr(pG->room_data, 35);
        hit_flag = RMF_CRANE0_HIT;
        broken_flag = RSF_CRANE0_BROKEN;
        pos.x = -51330.0f;
        pos.y = 19311.3f;
        pos.z = 51790.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        ang_min = -15.0f;
        ang_max = 35.0f;
        est = 19;
    } else {
        at = 2;
        mot = (void*)DataAdr(pG->room_data, 36);
        hit_flag = RMF_CRANE1_HIT;
        broken_flag = RSF_CRANE1_BROKEN;
        pos.x = -36800.0f;
        pos.y = 17811.0f;
        pos.z = 88220.0f;
        ang.x = 0.0f;
        ang.y = 3.14f;
        ang.z = 0.0f;
        ang_min = 165.0f;
        ang_max = -145.0f;
        est = 18;
    }
    cObj* crane = pWork->crane[no];
    if (!crane) {
        SceExit();
    }
    cEm31* em = (cEm31*)pWork->body.getPtr();
    if (!em) {
        SceExit();
    }
    base = crane->getPartsPtr(0);
    if (!base) {
        SceExit();
    }
    hook = crane->getPartsPtr(4);
    if (!hook) {
        SceExit();
    }
    SceAtSetEnable(at, false);
    pPL->beginEvent(0);
    pPL->setPos(pos.x, pos.y, pos.z);
    pPL->setAng(ang.x, ang.y, ang.z);

    int loop = 1;
    int step = 0;
    while (loop) {
        if (!(PlGetStatus() & 0x20000)) {
            craneEnd(no, at);
            SceAtSetEnable(at, true);
            SceExit();
        }
        if (Key.trg & 0x40000000) {
            craneEnd(no, at);
            SceAtSetEnable(at, true);
            SceExit();
        }
        switch (step) {
        case 0:
            pPL->atari_info.off();
            pPL->cModel::motionSet(DataAdr(pG->room_data, 52), 3, 0, 0x200, 0);
            step++;
            break;
        case 1:
            if (MotionGetState(pPL)) {
                pPL->cModel::motionSet(DataAdr(pG->room_data, 53), 5, 0, 0x204, 0);
                pWork->camera = pG->camera;
                step++;
            }
            break;
        case 2: {
            ActBtn.set((ACTION_TYPE)0x14, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
            CAMERA* cam = &pWork->camera;
            float turn = 0.0f;
            Vec dir;
            Mtx mtx;
            dir.x = cam->target.x - cam->pos.x;
            dir.y = cam->target.y - cam->pos.y;
            dir.z = cam->target.z - cam->pos.z;
            float deg = Vu0Atan2f(dir.x, dir.z) * (180.0f / PI);
            eprintf(332, 200, 0, 0, "%f", deg);
            if (no == 0) {
                if (deg < ang_max && (Key.on & 8)) {
                    turn += 2.5f;
                }
                if (deg > ang_min && (Key.on & 4)) {
                    turn -= 2.5f;
                }
            } else {
                if ((deg >= 0.0f || deg < ang_max) && (Key.on & 8)) {
                    turn += 2.5f;
                }
                if ((deg <= 0.0f || deg > ang_min) && (Key.on & 4)) {
                    turn -= 2.5f;
                }
            }
            PSMTXRotRad(mtx, 'y', RAD(turn));
            PSMTXMultVecSR(mtx, &dir, &dir);
            PSVECAdd(&dir, &cam->pos, &cam->target);
            cam->roll = 0.0f;
            CameraSetOrientationRoll(cam);
            CamCtrl.SetExtraCamera(cam);
            if (Key.trg & 0x10000000000) {
                pPL->dmg_info.set(0, 0x80);
                pPL->cModel::motionSet(DataAdr(pG->room_data, 54), 5, 0, 0x200, 0);
                SceExec(SCE_TASK_ANY, (void*)craneDown, (void*)no, 0, SCE_PRIORITY_2, NULL);
                loop = 0;
                step++;
            }
            break;
        }
        }
        SceSleep(1);
    }
    while (!MotionGetState(pPL)) {
        SceSleep(1);
    }
    pPL->cModel::motionSet(DataAdr(pG->room_data, 55), 5, 0, 0x200, 0);
    float reach = SQRTF(GetDistanceXZ(&base->world, &hook->world));
    float distance = SQRTF(GetDistance(&base->world, &em->pos));
    if (distance < reach + hit_distance && em->hp > 0) {
        hit = 1;
        em->setCranePos(no);
        CamCtrl.deleteAttachCamera(pPL->motion.attach_camera, pPL);
        MotionSetCore(crane, &crane->motion, mot, NULL, 3, 0x201, 0);
        while (!MotionGetState(pPL)) {
            SceSleep(1);
        }
        pPL->motionSet(pPL->mot_tbl[0], pPL->mot_tbl[1], pPL->mot_tbl[95], pPL->mot_tbl[96], 12, 0, 0);
    } else {
        MotionSetCore(crane, &crane->motion, mot, NULL, 3, 0x301, 0);
        while (!MotionGetState(pPL)) {
            SceSleep(1);
        }
        ended = 1;
        craneEnd(no, at);
    }
    SndCall(6, 3, &pPL->pos, 0, 0, NULL);
    while (!MotionGetState(crane)) {
        if (!RMF_CK(hit_flag) && hit == 1) {
            cEmHit* crane_hit = pWork->crane_hit[no];
            if (crane_hit && em && SQRTF(GetDistance(&crane_hit->parts->world, &em->pos)) < hit_distance) {
                em->setHitCrane(&crane_hit->parts->world);
                RMF_ON(hit_flag);
                RSF_ON(pG->room_no, broken_flag);
                for (int i = 0; i < BEAM_NUM; i++) {
                    pWork->beam[no][i]->be_flag &= ~BE_TRANS;
                }
                ModelInfoSetTrans(crane, 1, false);
                EstSet(crane, -1, NULL, NULL, 1, 14, 1, 0, NULL, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, est, 1, 0, NULL, NULL);
                SndCall(6, 9, &pPL->pos, 0, 0, NULL);
            }
        }
        SceSleep(1);
    }
    if (ended == 0) {
        CamCtrl.deleteAttachCamera(crane->motion.attach_camera, crane);
        craneEnd(no, at);
    }
    if (!RSF_CK(pG->room_no, broken_flag)) {
        SceExec(SCE_TASK_ANY, (void*)craneUp, (void*)no, 0, SCE_PRIORITY_2, NULL);
    }
    RMF_OFF(hit_flag);
    SceExit();
}

/* The player can move again. */
static void craneEnd(int no, u32 at)
{
    cPlayer* pl = pPL;

    pl->dmg_info.clear();
    pl->endEvent(0);
    pl->mot_hokan = 12;
    pPL->atari_info.on();
}

static void eventS00()
{
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_START_DONE);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r332s00.evd", 0, 0);
    EvtMgr.EvtPosSet(-38832.0f, 15811.3f, 48203.7f, 0.274f);
    GamePointBossReset();
    pWork->saddler.setEm(0xA8, -1, true, true, true);
    pWork->body.setEm(0xA9, -1, true, true, true);
    if (pWork->body.getPtr()) {
        SceSetEventCancel(false, NULL, NULL, -1, true);
        eventS00End();
    }
    SceExit();
}

static void eventS00End()
{
    pWork->body.setNoSuspend(false);
    pWork->saddler.setNoSuspend(false);
    cEm31* em = (cEm31*)pWork->body.getPtr();
    if (em) {
        em->setAppearCancel();
        PlRegistBoss(em, 4);
    }
    em = (cEm31*)pWork->saddler.getPtr();
    if (em) {
        em->setAppearCancel();
    }
    setHatch(0, 0);
    setHatch(1, 0);
    pWork->hatch_task[0] = SceExec(SCE_TASK_ANY, (void*)hatchTask, (void*)0, 0, SCE_PRIORITY_2, NULL);
    pWork->hatch_task[1] = SceExec(SCE_TASK_ANY, (void*)hatchTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
    pPL->setNoSuspend(0);
    pPL->setPos(-32900.0f, 15811.0f, 47140.0f);
    pPL->setAng(0.0f, 0.766f, 0.0f);
    pPL->endEvent(0);
    EvtMgr.EvtReadMram("event/evd/r332s20.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
    em = (cEm31*)pWork->saddler.getPtr();
    if (em) {
        Cckpt.life_meter.boss = em;
    }
    SndRoomBgmStart(0, 0);
    EstSet(pPL, -1, NULL, NULL, 1, 9, 1, 4, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 4, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 11, 1, 5, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 12, 1, 5, NULL, NULL);
    SceUpCut(2, 6, 8, (UP_CUT_ATTR)0);
    Cckpt.lifeMeterDisp(true);
    IdSys.dispSw((ID_CLASS)0x21, true);
    IdSys.dispSw((ID_CLASS)0x32, true);
    SceExit();
}

static void eventS10()
{
    if (RSF_CK(pG->room_no, RSF_END_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_END_DONE);
    EffectEspDelete(0x2001, 6, NULL, NULL);
    EffectEspgenDelete(0x2001, 6, NULL);
    EffectEfmDelete(0x2001, 6, NULL);
    if (pWork->hatch_task[0]) {
        SceKill(pWork->hatch_task[0]);
    }
    if (pWork->hatch_task[1]) {
        SceKill(pWork->hatch_task[1]);
    }
    pWork->hatch_task[0] = NULL;
    pWork->hatch_task[1] = NULL;
    initHatch(0, 1);
    initHatch(1, 1);
    if (!RMF_CK(RMF_CANCEL_END)) {
        if (!RMF_CK(RMF_MOVIE_SEEN)) {
            EvtMgr.EvtReadExec("event/evd/r332s10.evd", 0, 0);
        } else {
            EvtMgr.EvtReadExec("event/evd/r332s30.evd", 0, 0);
        }
    }
    st3_setCountDownTimer(4733);
    st3_startCountDown();
    SCF_ON(SCENARIO_FLAG_36);
    SceAtSetEnable(0, true);
    SceAtSetEnable(9, false);
    Flg_on(pG->door_flag, 0x74);
    SceAtSetEnable(1, false);
    SceAtSetEnable(2, false);
    SceSleep(1);
    SceAtExecute(0x85);
    SCF_ON(SCENARIO_FLAG_55);
    while (!SceAtItemFlgCk(0x85)) {
        SceSleep(1);
    }
    SceUpCut(3, 6, 8, (UP_CUT_ATTR)0);
    SndBgmTblSet(0x332, 1);
    SndRoomStrStart(1, 0, true);
    SndRoomBgmStart(1, 0);
    SndBgmTblSet(0x331, 2);
    GameSave.save(pSaveData, -1);
    EstSet(NULL, -1, NULL, NULL, 1, 15, 1, 0, NULL, NULL);
    SceExit();
}

/* The rocket launcher is thrown to the player. */
static void eventS20()
{
    RSF_ON(pG->room_no, RSF_ROCKET_SEEN);
    RMF_ON(RMF_HATCHES_WAIT);
    EvtMgr.EvtReadExec("event/evd/r332s20.evd", GetEmIdFromList(0xA9) & 0xFF, 0x2A0);
    RMF_OFF(RMF_HATCHES_WAIT);
    SceAtSetEnable(0x84, true);
    SceExit();
}

void Evt_R332S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 0 && evt->frame == 0) {
            FadeIn(2, 40);
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        SndBgmTblSet(0x332, 0);
        SndRoomStrStart(1, 0, true);
        RMF_ON(RMF_FIGHT_STARTED);
        break;
    }
}

void Evt_R332S10_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (evt->cut == 13 && evt->frame == 24) {
            st3_setCountDownTimer(5400);
            st3_startCountDown();
        }
        break;
    case EVT_FUNC_END:
        st3_setCountDownTimer(4733);
        st3_startCountDown();
        break;
    case EVT_FUNC_CANCEL:
        RMF_ON(RMF_CANCEL_END);
        break;
    }
}

void Evt_R332S20_Func(Event* evt, u32 arg)
{
}
