/* Room 334: the second half of the ride on the bulldozer (r30f): it begins on the lift */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "area.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_atck.h"
#include "em_barrel.h"
#include "em_dmg.h"
#include "em_hit.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj_bull.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sub.h"
#include "vu0vec.h"

/* What the game remembers of this room. */
enum R334_SAVE_FLAG {
    RSF_LIFT_ON = 0,
    RSF_LIFT_REACHED = 1,
};

/* What holds until the player leaves; two more are in obj_bull.h. */
enum R334_ROOM_FLAG {
    RMF_GATE1_BROKEN = 0,
    RMF_GATE2_BROKEN = 1,
    RMF_GATE3_BROKEN = 2,
    RMF_GATE4_BROKEN = 3,
    RMF_ON_BULL = 6,                 /* the player stands on the bulldozer */
    RMF_LIFT_EM_SET = 7,             /* the enemies on the lift are there */
    RMF_TRUCK_CRASHED = 8,
    RMF_DOOR_OPEN = 10,
    RMF_DOOR_STARTED = 11,
    RMF_LIFT_ARRIVED = 12,
    RMF_TRUCK1_CAME = 13,
    RMF_TRUCK2_CAME = 14,
};

#define EM_NUM 90
#define TRUCK_HIT_NUM 2

/* The second half of the ride on the bulldozer (r30f): it begins on the lift. */
struct R334_WORK {
    cObj* truck;                     /* 0x000: the truck that attacks it */
    cObjBull* bull;                  /* 0x004 */
    cEmWrap em[EM_NUM];              /* 0x008 */
    u8 field_0x440[0x5C];            /* 0x440 */
    cSat* sat[5];                    /* 0x49C: the walls between the parts of the way */
    int lift_time;                   /* 0x4B0: since the bulldozer stands on the lift */
    int switch_time;                 /* 0x4B4 */
    int truck_no;                    /* 0x4B8: how many trucks have come */
    cEmHit* truck_hit[TRUCK_HIT_NUM]; /* 0x4BC: the cabin and what is behind it */
    u8 field_0x4c4[0x10];            /* 0x4C4 */
    int truck_hp;                    /* 0x4D4 */
    u8 field_0x4d8[0x18];            /* 0x4D8 */
    Vec old_pos;                     /* 0x4F0: of the bulldozer on the lift */
    int gate_est[2];                 /* 0x500 */
    u8 field_0x508[0x8];             /* 0x508 */
    Vec lift_add;                    /* 0x510 */
};

static R334_WORK* pWork;

static cEm* setem(int no, int limit);
static void leverMove(cObj* lever, float start, float end);
static void calcMatrix(cModel* model);
static void truckExplode();
static void truckDamage(int no);
static void truckCrashEvent();
static void truckDeadTask();
static void truckTask();
static void liftAdjust();
static void bullTask();
static void jumpMove(cPlayer* pl);
static void jumpToBull();
static void breakGate1();
static void breakGate2();
static void breakGate3();
static void breakGate4();
static void dispArea1();
static void dispArea2();
static void dispArea3();
static void dispArea4();
static void dispArea5();
static void changeArea(int no);
static void destroyEmInArea(int at_no);
static void destroyEmFar();
static void lookSwitchEvent();
static void liftTask();
static void lookBackEvent();
static void liftDownEvent();
static void leverEvent();
static void moveModel(const Vec* add, cModel* model);
static void moveArea(const Vec* add, SCE_AT_DATA* at);
static void moveLift(const Vec* add);
static void switchEnemyTask();
static void doorTask();

inline void moveLiftSat(int no, const Vec* add)
{
    SCE_AT_DATA* at = SceAtPtr(no);
    cSat* sat = at->scr_at.sat;
    if (sat) {
        Vec pos;
        pos.x = at->scr_at.sat->mat[3][0];
        pos.y = at->scr_at.sat->mat[3][1];
        pos.z = at->scr_at.sat->mat[3][2];
        PSVECAdd(&pos, add, &pos);
        sat->setCoord(pos, vecZero);
    }
}

inline void deleteEffects(u16 id, u8 no)
{
    EffectEspDelete(id, no, NULL, NULL);
    EffectEspgenDelete(id, no, NULL);
    EffectEfmDelete(id, no, NULL);
}

void R334Init()
{
    u32 start;

    RSF_ON(pG->room_no, RSF_LIFT_REACHED);
    RSF_ON(pG->room_no, RSF_LIFT_ON);
    adjust_add_set((Vec){ 0.0f, 0.0f, 0.0f });
    pWork = (R334_WORK*)mem_calloc(sizeof(R334_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(0x1F, NULL, 0);
    SceAtSetParent(0x17, SmdGetGroupObjPtr(0x1E), 0);
    start = 0;
    changeArea(1);
    SceAtSetEnable(6, false);
    SceAtSetEnable(12, false);
    SceAtSetEnable(13, false);
    SceAtSetEnable(14, false);
    SceAtSetEnable(16, false);
    SceAtSetEnable(20, false);
    SceAtSetEnable(19, false);
    SceAtSetEnable(17, false);
    SceAtSetEnable(18, false);
    SceAtDataSet_exec(15, SCE_LEVEL_ANY, 0, (void*)switchEnemyTask, NULL, 1);
    if (RSF_CK(pG->room_no, RSF_LIFT_REACHED)) {
        start = 2;
        changeArea(2);
        pWork->truck_no = 2;
        SceExec(SCE_TASK_ANY, (void*)bullTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (RSF_CK(pG->room_no, RSF_LIFT_ON)) {
            EstSet(NULL, -1, NULL, NULL, 1, 0, 0x801, 3, NULL, NULL);
        } else {
            EstSet(NULL, -1, NULL, NULL, 1, 1, 0x801, 3, NULL, NULL);
        }
        SceAtSetEnable(24, false);
        SceAtSetEnable(25, false);
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 0, 0x801, 3, NULL, NULL);
    }
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    pWork->bull = SetBull(DataAdr(pG->room_data, 4), DataAdr(pG->room_data, 5), &pos, &ang, start);
    if (pWork->bull) {
        u32 motion[12];
        motion[0] = DataAdr(pG->room_data, 6);
        motion[1] = DataAdr(pG->room_data, 7);
        motion[2] = DataAdr(pG->room_data, 8);
        motion[3] = DataAdr(pG->room_data, 9);
        motion[4] = DataAdr(pG->room_data, 10);
        motion[5] = DataAdr(pG->room_data, 11);
        motion[6] = DataAdr(pG->room_data, 14);
        motion[7] = DataAdr(pG->room_data, 15);
        motion[8] = DataAdr(pG->room_data, 16);
        motion[9] = DataAdr(pG->room_data, 17);
        motion[10] = DataAdr(pG->room_data, 18);
        motion[11] = DataAdr(pG->room_data, 27);
        pWork->bull->setMotion(motion);
        pWork->bull->setNoSuspend(0);
        if (pWork->bull->motion.attach_camera == NULL) {
            pWork->bull->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
        }
    }
    EstSet(pWork->bull, -1, NULL, NULL, 1, 17, 0x801, 0, NULL, NULL);
    EstSet(pWork->bull, -1, NULL, NULL, 1, 22, 1, 5, NULL, NULL);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)bullTask, NULL, 1);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)leverEvent, NULL, 1);
    {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        pWork->truck = SetObjSmd(DataAdr(pG->room_data, 21), DataAdr(pG->room_data, 22), zero, zero, 0x10, true);
        if (pWork->truck) {
            pWork->truck->light_info.flag = 4;
            pWork->truck->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
        }
    }
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 42), 0, &vecZero, &vecZero, 1);
}

/* Sets an enemy; with limit only when there are not too many. */
static cEm* setem(int no, int limit)
{
    u32 num = SceCountEmAlive(0x10, 0x20);

    if (num < 6 || !limit) {
        pWork->em[no].setEm(no + 120, 6, false, true, true);
    }
    return pWork->em[no].getPtr();
}

#define BULL_FRAME(no, frame) (pWork->bull->r_no[0] == (no) && pWork->bull->getMoveFrameRtn() == (frame))
#define LIFT_FRAME(no, frame) (pWork->bull->r_no[0] == (no) && pWork->bull->getMoveFrameToLift() == (frame))

void R334Main()
{
    if (pWork->bull->ckGoal() == 1) {
        SceAtExecute(0);
    }
    if (pWork->bull->r_no[0] != 5 && (u32)pWork->bull->getMoveFrameRtn() % 30 == 0) {
        for (u32 i = 0; i < EM_NUM; i++) {
            if (pWork->em[i].isActive() == true) {
                if (pWork->em[i].getPtr()->pl_dist > 4000.0f) {
                    cPlayer* pl = pSUB;
                    if (pl == NULL) {
                        pl = pPL;
                    }
                    Vec pos = pl->pos;
                    pos.x += fRand1_1() * 3000.0f;
                    pos.z += fRand1_1() * 3000.0f;
                    pWork->em[i].setGoto(&pos, 12);
                }
            }
            if (pWork->em[i].isAlive() == true && pWork->em[i].ckResetEnable()) {
                pWork->em[i].destroy();
            }
        }
    }
    if (pWork->bull->getMoveFrameRtn() == 1) {
        SndRoomStrStart(1, 0, true);
    }
    if (BULL_FRAME(2, 480)) {
        SndStrReq(1, 0xE9, 0x80000003, 0, 0, 0.0f);
    }
    if (BULL_FRAME(2, 510)) {
        SceExec(SCE_TASK_ANY, (void*)lookBackEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (BULL_FRAME(2, 620)) {
        setem(82, 1);
        setem(83, 1);
    }
    if (BULL_FRAME(2, 720)) {
        setem(20, 1);
    }
    if (BULL_FRAME(2, 880)) {
        destroyEmFar();
    }
    if (BULL_FRAME(2, 900)) {
        setem(6, 1);
        setem(22, 1);
    }
    if (BULL_FRAME(4, 1)) {
        setem(59, 1);
        setem(60, 1);
    }
    if (BULL_FRAME(4, 99)) {
        setem(11, 1);
        setem(12, 1);
    }
    if (BULL_FRAME(4, 110)) {
        setem(14, 1);
        setem(63, 1);
    }
    if (BULL_FRAME(4, 239)) {
        setem(21, 0);
        pWork->em[21].setFlag(1);
    }
    if (BULL_FRAME(4, 248)) {
        u32 num = SceCountEmAlive(0x10, 0x20);
        if (num < 7) {
            setem(15, 0);
            pWork->em[15].setFlag(1);
        }
        changeArea(2);
    }
    if (BULL_FRAME(4, 510)) {
        setem(56, 1);
        setem(57, 1);
    }
    if (BULL_FRAME(4, 560)) {
        setem(77, 1);
        setem(64, 1);
    }
    if (BULL_FRAME(4, 830)) {
        destroyEmInArea(3);
        destroyEmFar();
    }
    if (BULL_FRAME(4, 1080)) {
        setem(73, 1);
        setem(74, 1);
        setem(75, 1);
        setem(76, 1);
    }
    if (BULL_FRAME(4, 1150)) {
        setem(7, 1);
        pWork->em[7].setFlag(1);
    }
    if (BULL_FRAME(4, 1200)) {
        setem(8, 1);
        pWork->em[8].setFlag(1);
    }
    if (BULL_FRAME(4, 1200)) {
        setem(62, 1);
        setem(58, 1);
        changeArea(2);
    }
    if (BULL_FRAME(4, 1800)) {
        changeArea(3);
    }
    if (BULL_FRAME(4, 1830)) {
        SceExec(SCE_TASK_ANY, (void*)liftDownEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (pWork->bull->r_no[0] == 5) {
        if (pWork->lift_time == 0) {
            destroyEmInArea(4);
            destroyEmFar();
            SceExec(SCE_TASK_ANY, (void*)liftTask, NULL, 0, SCE_PRIORITY_2, NULL);
            pWork->lift_time++;
        }
        if (RMF_CK(RMF_LIFT_EM_SET)) {
            pWork->lift_time++;
        }
        if (RSF_CK(pG->room_no, RSF_LIFT_ON) && Flg_ck(pG->loop_flag, 0) && pWork->switch_time == 0) {
            GameSave.save(pSaveData, -1);
            pWork->switch_time = 90;
            destroyEmInArea(21);
            SceAtSetEnable(8, false);
            SceAtSetEnable(9, false);
        }
        if (pWork->lift_time == 990) {
            setem(29, 1);
            pWork->em[29].setFlag(1);
            pWork->em[29].setFindPL();
            if (pWork->em[29].isActive()) {
                pWork->em[29].getPtr()->em_flag |= 0x40;
            }
        }
        if (pWork->lift_time == 1690) {
            setem(36, 1);
            pWork->em[36].setFlag(1);
            pWork->em[36].setFindPL();
            if (pWork->em[36].isActive()) {
                pWork->em[36].getPtr()->em_flag |= 0x40;
            }
        }
        if (pWork->switch_time) {
            pWork->switch_time--;
            if (pWork->switch_time == 0) {
                SndCall(6, 12, NULL, 0, 0, NULL);
                SndCall(6, 13, NULL, 0, 0, NULL);
                RMF_ON(RMF_LIFT_GOES);
                changeArea(4);
            }
            if (pWork->switch_time == 0 || pWork->switch_time == 30 || pWork->switch_time == 60 ||
                pWork->switch_time == 70 || pWork->switch_time == 80) {
                destroyEmInArea(21);
            }
        }
    }
    if (pWork->bull->ckLiftWait()) {
        if (!RMF_CK(RMF_LIFT_ARRIVED)) {
            RMF_ON(RMF_LIFT_ARRIVED);
            SndCall(6, 14, NULL, 0, 0, NULL);
            SndCall(6, 15, NULL, 0, 0, NULL);
        }
        cPlayer* pl = pPL;
        if (RMF_CK(RMF_ON_BULL) && !RMF_CK(RMF_DOOR_STARTED) && pl->checkEvent() == 1 && pPL->pos.y > -8800.0f) {
            RMF_ON(RMF_DOOR_STARTED);
            SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
            SceAtSetEnable(6, false);
            SceAtSetEnable(12, false);
            SceAtSetEnable(16, false);
            SceAtSetEnable(17, false);
            SceAtSetEnable(18, false);
        }
        if (RMF_CK(RMF_DOOR_OPEN)) {
            RMF_ON(RMF_LIFT_LEAVE);
        }
    }
    if (LIFT_FRAME(7, 1)) {
        changeArea(5);
    }
    if (LIFT_FRAME(7, 150)) {
        changeArea(6);
    }
    if (LIFT_FRAME(7, 1)) {
        setem(9, 1);
        setem(10, 1);
        setem(40, 1);
        setem(42, 1);
        destroyEmInArea(5);
        destroyEmFar();
    }
    if (LIFT_FRAME(7, 320)) {
        pWork->em[10].setFlag(1);
    }
    if (LIFT_FRAME(7, 450)) {
        pWork->em[9].setFlag(1);
    }
    if (LIFT_FRAME(7, 600)) {
        setem(16, 1);
    }
    if (LIFT_FRAME(7, 620)) {
        setem(17, 1);
        setem(23, 1);
    }
    if (LIFT_FRAME(7, 660)) {
        setem(39, 1);
        if (pG->rank >= 6) {
            setem(32, 1);
        }
    }
    if (LIFT_FRAME(8, 1)) {
        pWork->em[40].setFlag(1);
        pWork->em[42].setFlag(1);
    }
    if (LIFT_FRAME(9, 1)) {
        if (pG->rank >= 9) {
            setem(43, 1);
        }
        setem(44, 1);
        if (pG->rank >= 7) {
            setem(52, 1);
        }
        if (pG->rank >= 5) {
            setem(51, 1);
        }
    }
    if (LIFT_FRAME(9, 200)) {
        changeArea(7);
    }
    if (pG->rank >= 9 && LIFT_FRAME(9, 80)) {
        pWork->em[43].setFlag(1);
    }
    if (LIFT_FRAME(9, 170)) {
        pWork->em[44].setFlag(1);
    }
    if (LIFT_FRAME(9, 110) && pG->rank >= 7) {
        pWork->em[52].setFlag(1);
    }
    if (pG->rank >= 5 && LIFT_FRAME(9, 210)) {
        pWork->em[51].setFlag(1);
    }
    /* GUESS: nothing is left of what happened here, the frame is not known */
    if (LIFT_FRAME(9, 480)) {
    }
    if (LIFT_FRAME(9, 500) && pG->rank >= 3) {
        setem(54, 1);
    }
    /* GUESS: the same */
    if (LIFT_FRAME(4, 480)) {
    }
    if (pWork->bull->r_no[0] == 4 && (u32)pWork->bull->getMoveFrameToLift() > 768 && !RMF_CK(RMF_TRUCK1_CAME)) {
        RMF_ON(RMF_TRUCK1_CAME);
        SceExec(SCE_TASK_ANY, (void*)truckTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (pWork->bull->r_no[0] == 4 && (u32)pWork->bull->getMoveFrameToLift() >= 1459 && !RMF_CK(RMF_TRUCK2_CAME)) {
        RMF_ON(RMF_TRUCK2_CAME);
        SceExec(SCE_TASK_ANY, (void*)truckTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

static float leverAccel = 0.008f;

/* The lever falls over, faster and faster. */
static void leverMove(cObj* lever, float start, float end)
{
    float speed = 0.0f;

    if (lever == NULL) {
        SceExit();
        return;
    }
    lever->be_flag |= BE_MOVE;
    SndCall(6, 30, &lever->pos, 0, 0, NULL);
    float* ang = &lever->parts->ang.z;
    float accel = leverAccel;
    for (;;) {
        bool up = true;
        if (start < end) {
            *ang += speed;
        } else {
            *ang -= speed;
            up = false;
        }
        if (speed >= 0.0f) {
            if (up ? *ang < end : *ang > end) {
                speed += accel * 1.85f;
            } else {
                *ang = end;
                return;
            }
        }
        SceSleep(1);
    }
}

static void calcMatrix(cModel* model)
{
    RotMatrix(model->mat, model->ang);
    TransMatrix(model->mat, model->pos);
    ScaleMatrix(model->mat, model->sca);
    model->partsMatCalc();
    model->partsWorldCalc();
}

/* Everything around the truck is hit, but not the two on the bulldozer. */
static void truckExplode()
{
    pPL->dmg_info.set(0, 0x80);
    pSUB->dmg_info.set(0, 0x80);
    pWork->truck_hit[0]->hp = 0;
    pWork->truck_hit[1]->hp = 0;
    Vec pos = pWork->truck->parts->next_parts->world;
    pos.y += 1000.0f;
    PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 2, 15500.0f);
    pos.y += 2000.0f;
    PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 2, 15500.0f);
    pWork->truck_hit[0]->hp = 1;
    pWork->truck_hit[1]->hp = 1;
}

static void truckDamage(int no)
{
    u32 near = 0;

    if (pWork->truck_hit[no]->dmg_info.yarare->dist2 < 6.4e7f) {
        near = 1;
    }
    pWork->truck_hp -= GetWepDmVal(pWork->truck_hit[no], pWork->truck_hit[no]->dmg_info.kind, near);
    if (pWork->truck_hp >= 0) {
        EmDmBloodSet2(pWork->truck_hit[no], 1, 6, 0, 0, 0);
        EmDmBloodSet2(pWork->truck_hit[no], 1, 13, 0, 0, 0);
    }
}

static void truckCrashEvent()
{
    SceEventStart(true);
    CamCtrl.CutCall(18);
    deleteEffects(1, 4);
    if (pSUB) {
        pSUB->setNoSuspend(1);
    }
    pWork->truck->setNoSuspend(1);
    pWork->bull->setNoSuspend(1);
    EstSet(pWork->truck, -1, NULL, NULL, 1, 12, 0x801, 0, NULL, NULL);
    SceSleep((u32)MotionGetMaxFrame(&pWork->truck->motion));
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->bull->setNoSuspend(0);
    SceExit();
}

static void truckDeadTask()
{
    KeyStop(0x540EFCF1000);
    SPF_ON(STOP_FLAG_17);
    SceSleep(80);
    PlSetDamage(9, 0, 0);
    SceExit();
}

/* A truck comes: if it is not shot in time it runs into the bulldozer. */
static void truckTask()
{
    SceSleep(1);
    pWork->truck->be_flag |= BE_TRANS;
    if (pWork->truck_no == 1) {
        SceEventStart(true);
        CamCtrl.clearAttachCamera();
        pWork->truck->motionSet(DataAdr(pG->room_data, 38), 0, 0, 0x200, 0);
        pWork->truck->setNoSuspend(1);
        EstSet(pWork->truck, -1, NULL, NULL, 1, 21, 1, 6, NULL, NULL);
        SndCall(6, 18, &pWork->truck->parts->next_parts->world, 0, 0x80000000, NULL);
        SceSleep((u32)MotionGetMaxFrame(&pWork->truck->motion));
        deleteEffects(1, 6);
        SceEventEnd(0);
    }
    pWork->truck->setNoSuspend(0);
    pWork->truck->motion.seq_speed = 1.0f;
    if (pWork->truck_no == 0) {
        pWork->truck->motionSet(DataAdr(pG->room_data, 32), 0, 0, 0x200, 0);
    }
    if (pWork->truck_no == 1) {
        pWork->truck->motionSet(DataAdr(pG->room_data, 35), 0, 0, 0x200, 0);
    }
    if (pWork->truck_no == 2) {
        pWork->truck->motionSet(DataAdr(pG->room_data, 19), 0, 0, 0x200, 0);
    }
    EstSet(pWork->truck, -1, NULL, NULL, 1, 5, 0, 2, NULL, NULL);
    SndCall(6, 22, &pWork->truck->parts->next_parts->world, 0, 0, NULL);
    if (pWork->truck_no != 1) {
        SndCall(6, 18, &pWork->truck->parts->next_parts->world, 0, 0x80000000, NULL);
    }
    u32 max_frame = (u32)MotionGetMaxFrame(&pWork->truck->motion);
    static float x0 = 0.0f;
    static float y0 = 0.0f;
    static float z0 = -1600.0f;
    static float w0 = 1600.0f;
    static float h0 = 1800.0f;
    static float d0 = 3500.0f;
    static float x1 = 0.0f;
    static float y1 = 0.0f;
    static float z1 = -5100.0f;
    static float w1 = 1600.0f;
    static float h1 = 4000.0f;
    static float d1 = 5500.0f;
    pWork->truck_hit[0] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pWork->truck->pos,
                                   &pWork->truck->ang, 1);
    YarareInitCube(pWork->truck_hit[0], x0, y0, z0, w0, h0, d0, 0, 1);
    pWork->truck_hit[1] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pWork->truck->pos,
                                   &pWork->truck->ang, 1);
    YarareInitCube(pWork->truck_hit[1], x1, y1, z1, w1, h1, d1, 0, 1);
    pWork->truck_hp = 500;
    if (pG->rank >= 9) {
        pWork->truck_hp *= 2;
        if (pWork->truck_no == 2) {
            pWork->truck_hp = 900;
        }
    }
    u32 frame = 0;
    int crash_time = 0;
    int is_end = 0;
    for (;;) {
        Vec pos;
        if (pWork->truck_no != 2 && frame < max_frame) {
            pWork->truck_hit[0]->hp = 0;
            pWork->truck_hit[1]->hp = 0;
            pos = pWork->truck->parts->next_parts->world;
            pos.y += 1000.0f;
            PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 2, 5500.0f);
            pos.y += 2000.0f;
            PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 2, 5500.0f);
            pWork->truck_hit[0]->hp = 1;
            pWork->truck_hit[1]->hp = 1;
        }
        if (frame == 90) {
            SndCall(6, 22, &pWork->truck->parts->next_parts->world, 0, 0, NULL);
        }
        if (frame == 180) {
            SndCall(6, 22, &pWork->truck->parts->next_parts->world, 0, 0, NULL);
        }
        pos = pWork->truck->parts->next_parts->world;
        Vec ang;
        Vec from = { 0.0f, 0.0f, 0.0f };
        Vec to = { 0.0f, 0.0f, 1.0f };
        PSMTXMultVec(pWork->truck->parts->next_parts->mat, &to, &to);
        PSMTXMultVec(pWork->truck->parts->next_parts->mat, &from, &from);
        ang.x = ang.z = 0.0f;
        ang.y = GetXZAngle(&from, &to);
        pWork->truck_hit[0]->pos = pos;
        pWork->truck_hit[0]->ang = ang;
        calcMatrix(pWork->truck_hit[0]);
        pWork->truck_hit[1]->pos = pos;
        pWork->truck_hit[1]->ang = ang;
        calcMatrix(pWork->truck_hit[1]);
        int hp = pWork->truck_hp;
        if (frame < max_frame && pWork->truck_hit[0]->ckStatus() == 1) {
            truckDamage(0);
        } else if (frame < max_frame && pWork->truck_hit[1]->ckStatus() == 1) {
            truckDamage(1);
        }
        if (hp > 0 && pWork->truck_hp <= 0) {
            if (pWork->truck_no == 2) {
                EstSet(pWork->truck, -1, NULL, NULL, 1, 25, 1, 4, NULL, NULL);
            } else {
                EstSet(pWork->truck, -1, NULL, NULL, 1, 7, 1, 4, NULL, NULL);
            }
            SndCall(6, 19, &pWork->truck->parts->next_parts->world, 0, 0x80000000, NULL);
        }
        if (frame >= max_frame && is_end == 0) {
            is_end = 1;
            deleteEffects(0, 2);
            if (pWork->truck_hp <= 0) {
                if (pWork->truck_no == 0) {
                    pWork->truck->motionSet(DataAdr(pG->room_data, 33), 0, 0, 1, 0);
                    EstSet(NULL, -1, NULL, NULL, 1, 24, 0, 0, NULL, NULL);
                }
                if (pWork->truck_no == 1) {
                    pWork->truck->motionSet(DataAdr(pG->room_data, 36), 0, 0, 1, 0);
                    SceExec(SCE_TASK_ANY, (void*)truckCrashEvent, NULL, 0, SCE_PRIORITY_2, NULL);
                }
                if (pWork->truck_no == 2) {
                    pWork->truck->motionSet(DataAdr(pG->room_data, 20), 0, 0, 0x200, 0);
                    EstSet(pWork->truck, -1, NULL, NULL, 1, 20, 0, 0, pWork->truck, NULL);
                    truckExplode();
                    SceExec(SCE_TASK_ANY, (void*)truckDeadTask, NULL, 0, SCE_PRIORITY_2, NULL);
                }
                if (pWork->truck_no == 0) {
                    SndCall(6, 20, &pWork->truck->parts->next_parts->world, 0, 0x80000000, NULL);
                } else {
                    SndCall(6, 21, &pWork->truck->parts->next_parts->world, 0, 0x80000000, NULL);
                }
            } else {
                KeyStop(0x540EFCF1000);
                SPF_ON(STOP_FLAG_17);
                if (pWork->truck_no == 0) {
                    CamCtrl.CutCall(8);
                }
                if (pWork->truck_no == 1) {
                    CamCtrl.CutCall(9);
                }
                if (pWork->truck_no == 2) {
                    CamCtrl.CutCall(10);
                }
                RMF_ON(RMF_TRUCK_CRASHED);
                crash_time = 0;
                if (pWork->truck_no == 0) {
                    pWork->truck->motionSet(DataAdr(pG->room_data, 34), 0, 0, 1, 0);
                    EstSet(NULL, -1, NULL, NULL, 1, 8, 0, 0, NULL, NULL);
                    EstSet(pWork->truck, -1, NULL, NULL, 1, 9, 0, 0, pWork->truck, NULL);
                }
                if (pWork->truck_no == 1) {
                    pWork->truck->motionSet(DataAdr(pG->room_data, 37), 0, 0, 1, 0);
                    EstSet(NULL, -1, NULL, NULL, 1, 10, 0, 0, NULL, NULL);
                    EstSet(pWork->truck, -1, NULL, NULL, 1, 11, 0, 0, pWork->truck, NULL);
                }
                if (pWork->truck_no == 2) {
                    pWork->truck->motionSet(DataAdr(pG->room_data, 28), 0, 0, 1, 0);
                    EstSet(NULL, -1, NULL, NULL, 1, 16, 0, 0, NULL, NULL);
                }
                SndCall(6, 21, &pWork->truck->parts->next_parts->world, 0, 0x80000000, NULL);
            }
            pWork->truck_no++;
        }
        frame++;
        crash_time++;
        if (RMF_CK(RMF_TRUCK_CRASHED) && crash_time == 30) {
            PlWepHitCheck2(NULL, &pPL->pos, &pPL->pos, WEP_BLAST, 2, 6000.0f);
            pG->pl_life = 0;
            PlSetDamage(7, 0, 0);
            EstSet(NULL, -1, &pPL->pos, NULL, 0, 39, 0, 10, NULL, NULL);
            DiedemoExec(0, 0);
        }
        SceSleep(1);
    }
}

static float liftAddRate = 2.01f;

/* The lift takes along what stands on it. */
static void liftAdjust()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    adjust_add_set(zero);
    if (RMF_CK(RMF_LIFT_LEAVE)) {
        return;
    }
    cObj* lift = SmdGetGroupObjPtr(0x1E);
    if (lift == NULL) {
        return;
    }
    lift->be_flag |= BE_MOVE;
    PSVECSubtract(&pWork->bull->parts->pos, &pWork->old_pos, &pWork->lift_add);
    moveLift(&pWork->lift_add);
    pWork->lift_add.y *= liftAddRate;
    adjust_add_set(pWork->lift_add);
    pWork->old_pos = pWork->bull->parts->pos;
}

/* The two get on, and the ride begins. */
static void bullTask()
{
    cPlayer* pl = pPL;

    SCF_ON(SCENARIO_FLAG_18);
    if (!RSF_CK(pG->room_no, RSF_LIFT_REACHED)) {
        SceEventStart(false);
        SndStrReq(1, 0xE6, 0x80000003, 0, 0, 0.0f);
        pWork->bull->setNoSuspend(1);
        pl->setRightHand(1);
        pl->wep->setTrans(false, 0);
        PlSetHand(1, 0);
        SubCharCtrl(SCC_MODE_EVENT, 0);
        Vec pos = pWork->bull->parts->pos;
        Vec ang;
        Matrix2AxisAngle(pWork->bull->parts->next_parts->mat, ang);
        Vec ofs = { 0.0f, 0.0f, -4600.4004f };
        Mtx mat;
        PSMTXRotRad(mat, 'y', ang.y);
        PSMTXMultVec(mat, &ofs, &ofs);
        PSVECAdd(&pos, &ofs, &ofs);
        setPosAng(pPL, ofs, ang);
        if (pSUB) {
            setPosAng(pSUB, pos, ang);
        }
        pPL->setNoSuspend(1);
        if (pSUB) {
            pSUB->setNoSuspend(1);
        }
        MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 12), NULL, 0, 0x201, 0);
        if (pSUB) {
            if (pG->pl_costume == 2) {
                MotionSetCore(pSUB, &pSUB->motion, (void*)DataAdr(pG->room_data, 68), NULL, 0, 0x201, 0);
            } else {
                MotionSetCore(pSUB, &pSUB->motion, (void*)DataAdr(pG->room_data, 13), NULL, 0, 0x201, 0);
            }
        }
        SceSleep((u32)MotionGetMaxFrame(&pPL->motion));
        pPL->setNoSuspend(0);
        if (pSUB) {
            pSUB->setNoSuspend(0);
        }
        pWork->bull->setNoSuspend(0);
        SceEventEnd(0);
        PlSetHand(0, 0);
        pl->setRightHand(1);
        pl->wep->setTrans(true, 0);
    } else {
        SceEventStart(false);
        SceSleep(1);
        CamCtrl.Comeback(0x40);
        SceEventEnd(0);
    }
    RMF_ON(RMF_ON_BULL);
    if (RSF_CK(pG->room_no, RSF_LIFT_REACHED) && RSF_CK(pG->room_no, RSF_LIFT_ON)) {
        pWork->bull->setRide(1);
        pPL->setPos(22770.0f, -40523.0f, -25360.0f);
        pPL->setAng(0.0f, PI / 2, 0.0f);
    } else {
        pWork->bull->setRide(0);
    }
    pWork->bull->setSubBullDrive();
    SceAtSetEnable(24, false);
    SceAtSetEnable(25, false);
    SceAtSetEnable(26, false);
    int is_truck = 0;
    int is_lift = 0;
    for (;;) {
        if (LIFT_FRAME(1, 1) && pSUB) {
            SndCall(6, 31, &pSUB->pos, 0, 0, NULL);
        }
        if (LIFT_FRAME(3, 1) && pSUB) {
            SndCall(6, 31, &pSUB->pos, 0, 0, NULL);
        }
        if (LIFT_FRAME(3, 53)) {
            if ((u32)pWork->gate_est[0] < 2) {
                EstSet(NULL, -1, NULL, NULL, 1, 3, 0, 0, NULL, NULL);
                if (pSUB) {
                    SndCall(6, 33, &pSUB->pos, 0, 0, NULL);
                }
            }
            pWork->gate_est[0]++;
        }
        if (LIFT_FRAME(8, 1) && pSUB) {
            SndCall(6, 31, &pSUB->pos, 0, 0, NULL);
        }
        if (LIFT_FRAME(10, 1) && pSUB) {
            SndCall(6, 31, &pSUB->pos, 0, 0, NULL);
        }
        if (LIFT_FRAME(10, 53)) {
            if ((u32)pWork->gate_est[1] < 2) {
                EstSet(NULL, -1, NULL, NULL, 1, 18, 0, 0, NULL, NULL);
                if (pSUB) {
                    SndCall(6, 33, &pSUB->pos, 0, 0, NULL);
                }
            }
            pWork->gate_est[1]++;
        }
        if (pWork->truck_hp <= 0) {
            if (LIFT_FRAME(11, 220) && pSUB) {
                SndCall(6, 31, &pSUB->pos, 0, 0, NULL);
            }
            if (LIFT_FRAME(11, 245)) {
                SndStrReq(1, 0xEE, 0x80000003, 0, 0, 0.0f);
            }
        }
        if (LIFT_FRAME(11, 320)) {
            SceAtExecute(0);
        }
        if (pWork->bull->ckBreak1st() && !RMF_CK(RMF_GATE1_BROKEN)) {
            RMF_ON(RMF_GATE1_BROKEN);
            SceExec(SCE_TASK_ANY, (void*)breakGate1, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (pWork->bull->ckBreak2nd() && !RMF_CK(RMF_GATE2_BROKEN)) {
            RMF_ON(RMF_GATE2_BROKEN);
            SceExec(SCE_TASK_ANY, (void*)breakGate2, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (pWork->bull->ckBreak3rd() && !RMF_CK(RMF_GATE3_BROKEN)) {
            RMF_ON(RMF_GATE3_BROKEN);
            SceExec(SCE_TASK_ANY, (void*)breakGate3, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (pWork->bull->ckBreak4th() && !RMF_CK(RMF_GATE4_BROKEN)) {
            RMF_ON(RMF_GATE4_BROKEN);
            SceExec(SCE_TASK_ANY, (void*)breakGate4, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (pWork->bull->ckLift()) {
            pWork->bull->setAdjustMode(0, liftAdjust);
            if (is_lift == 0) {
                is_lift = 1;
                pWork->old_pos = pWork->bull->parts->pos;
                SceAtSetEnable(20, true);
                SceAtSetEnable(19, true);
            }
        } else {
            pWork->bull->setAdjustMode(1, NULL);
            adjust_add_set((Vec){ 0.0f, 0.0f, 0.0f });
        }
        if (pWork->bull->ckTruckGo()) {
            if (is_truck == 0) {
                is_truck = 1;
                SceExec(SCE_TASK_ANY, (void*)truckTask, NULL, 4, SCE_PRIORITY_2, NULL);
            }
            if (pWork->truck_hp <= 0) {
                pWork->bull->setBreakTruck();
            }
        }
        SceSleep(1);
    }
}

/* The player jumps down onto the bulldozer. */
static void jumpMove(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pPL->dmg_info.set(0, 0x80);
        pPL->atari_info.offSca();
        pPL->atari_info.setPriority(cAtariInfo::PRIORITY_2);
        MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 12), NULL, 0, 0x201, 0);
        pl->r_no[2]++;
        pl->r_no[3] = 0;
    case 1:
        pl->r_no[3]++;
        if (MotionMove(pl, NULL) || pl->r_no[3] == 60) {
            pPL->dmg_info.clear();
            pPL->atari_info.onSca();
            pPL->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            RMF_ON(RMF_ON_BULL);
        }
        break;
    }
}

static void jumpToBull()
{
    Vec pos = pWork->bull->parts->pos;
    Vec ang;
    ang.x = ang.z = 0.0f;
    ang.y = 1.572f;
    Vec ofs = { 0.0f, 0.0f, -4600.4004f };
    Mtx mat;
    PSMTXRotRad(mat, 'y', ang.y);
    PSMTXMultVec(mat, &ofs, &ofs);
    PSVECAdd(&pos, &ofs, &ofs);
    ofs.z += pPL->pos.z - pos.z;
    setPosAng(pPL, ofs, ang);
    pPL->dmg_info.time = 2;
    SetPlDamage(NULL, jumpMove);
    SceExit();
}

static void breakGate1()
{
    cObj* gate = SmdGetObjPtr(0x1B);

    if (gate == NULL) {
        SceExit();
        return;
    }
    SceSleep(50);
    EstSet(NULL, -1, NULL, NULL, 1, 2, 0, 0, NULL, NULL);
    gate->be_flag |= BE_MOVE;
    gate->pos.x = -38892.9f;
    gate->pos.y = -31964.8f;
    gate->pos.z = 108930.0f;
    SndCall(6, 32, &gate->pos, 0, 0, NULL);
    SceAtSetEnable(26, false);
    Vec speed = { 200.0f, 0.0f, 0.0f };
    float ang_speed = 0.0f;
    for (u32 i = 0; i < 12; i++) {
        PSVECAdd(&gate->pos, &speed, &gate->pos);
        speed.y -= 43.0f;
        gate->ang.z -= ang_speed;
        if (gate->ang.z < -1.657f) {
            gate->ang.z = -1.657f;
        }
        ang_speed += 0.03f;
        SceSleep(1);
    }
    SceExit();
}

static void breakGate2()
{
    cObj* gate = SmdGetObjPtr(0x1C);

    if (gate == NULL) {
        SceExit();
        return;
    }
    SceSleep(50);
    EstSet(NULL, -1, NULL, NULL, 1, 4, 0, 0, NULL, NULL);
    gate->be_flag |= BE_MOVE;
    gate->pos.x = -10455.8f;
    gate->pos.y = -38089.5f;
    gate->pos.z = 76813.7f;
    gate->ang.x = PI / 2;
    gate->ang.y = PI / 2;
    gate->ang.z = PI / 2;
    SndCall(6, 32, &gate->pos, 0, 0, NULL);
    SceAtSetEnable(27, false);
    Vec speed = { 0.0f, 0.0f, -200.0f };
    float ang_speed = 0.0f;
    for (u32 i = 0; i < 12; i++) {
        PSVECAdd(&gate->pos, &speed, &gate->pos);
        speed.y -= 40.0f;
        gate->ang.y += ang_speed;
        if (gate->ang.y > PI) {
            gate->ang.y = PI;
        }
        ang_speed += 0.03f;
        SceSleep(1);
    }
    SceExit();
}

static void breakGate3()
{
    SceSleep(50);
    SmdSetTrans(0x1D, 0);
    if (pSUB) {
        SndCall(6, 32, &pSUB->pos, 0, 0, NULL);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 15, 0, 0, NULL, NULL);
    SceAtSetEnable(28, false);
    Vec pos = { 40378.0f, -3424.0f, -56312.0f };
    PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 2, 7000.0f);
    SceExit();
}

static void breakGate4()
{
    cObj* gate = SmdGetObjPtr(0x1A);

    if (gate == NULL) {
        SceExit();
        return;
    }
    SceSleep(10);
    SndCall(6, 22, &pSUB->pos, 0, 0, NULL);
    SceSleep(40);
    EstSet(NULL, -1, NULL, NULL, 1, 19, 0, 0, NULL, NULL);
    gate->be_flag |= BE_MOVE;
    gate->pos.x = 3744.86f;
    gate->pos.y = -6478.23f;
    gate->pos.z = -56759.2f;
    gate->ang.x = PI / 2;
    gate->ang.y = PI / 2;
    gate->ang.z = PI / 2;
    SceAtSetEnable(29, false);
    SndCall(6, 32, &gate->pos, 0, 0, NULL);
    Vec speed = { 0.0f, 0.0f, -200.0f };
    float ang_speed = 0.0f;
    for (u32 i = 0; i < 12; i++) {
        PSVECAdd(&gate->pos, &speed, &gate->pos);
        speed.y -= 40.0f;
        gate->ang.y += ang_speed;
        if (gate->ang.y > PI) {
            gate->ang.y = PI;
        }
        ang_speed += 0.03f;
        SceSleep(1);
    }
    if (pSUB) {
        SndCall(6, 4, &pSUB->pos, 0, 0, NULL);
    }
    pWork->bull->setSubBullFinger();
    cMes.MesSet(6, 100, mesBottom(), 0x02000052, 0, 0, 4);
    SceSleep(15);
    SndCall(6, 22, &pSUB->pos, 0, 0, NULL);
    SceExit();
}

static void dispArea1()
{
    SmdSetTrans(0x1F, 1);
    SmdSetTrans(0x21, 0);
    SmdSetTrans(0x22, 0);
    SmdSetTrans(0x23, 0);
    SmdSetTrans(0x24, 0);
}

static void dispArea2()
{
    SmdSetTrans(0x1F, 0);
    SmdSetTrans(0x21, 1);
    SmdSetTrans(0x22, 0);
    SmdSetTrans(0x23, 0);
    SmdSetTrans(0x24, 0);
}

static void dispArea3()
{
    SmdSetTrans(0x1F, 0);
    SmdSetTrans(0x21, 1);
    SmdSetTrans(0x22, 1);
    SmdSetTrans(0x23, 1);
    SmdSetTrans(0x24, 0);
}

static void dispArea4()
{
    SmdSetTrans(0x1F, 0);
    SmdSetTrans(0x21, 0);
    SmdSetTrans(0x22, 1);
    SmdSetTrans(0x23, 1);
    SmdSetTrans(0x24, 1);
}

static void dispArea5()
{
    SmdSetTrans(0x1F, 0);
    SmdSetTrans(0x21, 0);
    SmdSetTrans(0x22, 0);
    SmdSetTrans(0x23, 1);
    SmdSetTrans(0x24, 1);
}

/* Shows the part of the way they are on, and closes what is behind them. */
static void changeArea(int no)
{
    switch (no) {
    case 1:
        dispArea1();
        pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 42), 0, &vecZero, &vecZero, 2);
        break;
    case 2:
        dispArea2();
        break;
    case 3:
        SatMgr.destroy(pWork->sat[0]);
        break;
    case 4:
        dispArea3();
        pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 42), 0, &vecZero, &vecZero, 6);
        break;
    case 5:
        SatMgr.destroy(pWork->sat[1]);
        pWork->sat[3] = SatMgr.create(DataAdr(pG->room_data, 42), 0, &vecZero, &vecZero, 7);
        break;
    case 6:
        dispArea4();
        SceAtSetEnable(14, false);
        SceAtSetEnable(20, false);
        SceAtSetEnable(19, false);
        break;
    case 7:
        dispArea5();
        break;
    }
}

static void destroyEmInArea(int at_no)
{
    SCE_AT_DATA* at = SceAtPtr(at_no);

    for (u32 i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true && AreaHitCheck(&at->area, &pWork->em[i].getPtr()->pos)) {
            pWork->em[i].destroy();
        }
    }
}

static void destroyEmFar()
{
    for (u32 i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true && pWork->em[i].ckResetEnable()) {
            pWork->em[i].destroy();
        }
    }
}

/* Ashley points at the switch of the lift. */
static void lookSwitchEvent()
{
    SceEventStart(true);
    CamCtrl.CutCall(16);
    EstSet(pWork->bull, -1, NULL, NULL, 1, 22, 1, 5, NULL, NULL);
    if (pSUB) {
        SndCall(6, 1, &pSUB->pos, 0, 0, NULL);
        pSUB->setNoSuspend(1);
    }
    pWork->bull->setNoSuspend(1);
    pWork->bull->setSubBullFinger();
    cMes.MesSet(3, 100, mesBottom(), 0x02000052, 0, 0, 4);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(19);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    pWork->bull->setNoSuspend(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

/* The bulldozer waits until the lift is switched on. The switch is on from the start here, so that obj, first the gate and
   then the lever, is never moved. */
static void liftTask()
{
    cObj* obj = SmdGetObjPtr(0xD);

    if (obj == NULL) {
        SceExit();
        return;
    }
    obj->be_flag |= BE_MOVE;
    if (RSF_CK(pG->room_no, RSF_LIFT_REACHED)) {
        SceDestroyEm(0x10, 0x20);
        if (!RSF_CK(pG->room_no, RSF_LIFT_ON)) {
            pPL->ang.y -= 1.57f;
        } else {
            obj->pos.y = -36243.0f;
            SceAtSetEnable(13, true);
        }
        CamCtrl.Comeback(0);
    }
    RSF_ON(pG->room_no, RSF_LIFT_REACHED);
    GameSave.save(pSaveData, -1);
    obj = SmdGetObjPtr(0x12);
    if (obj) {
        obj->be_flag |= BE_MOVE;
    }
    if (!RSF_CK(pG->room_no, RSF_LIFT_ON)) {
        SmdGetObjPtr(0x12)->parts->ang.z = 1.38f;
    }
    SceAtSetEnable(14, true);
    SceAtSetEnable(16, true);
    SceAtSetEnable(17, true);
    SceAtSetEnable(18, true);
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)jumpToBull, NULL, 1);
    int time = 0;
    int is_shut = 0;
    while (!RMF_CK(RMF_DOOR_STARTED)) {
        time++;
        if (time == 60) {
            if (RSF_CK(pG->room_no, RSF_LIFT_REACHED) && RSF_CK(pG->room_no, RSF_LIFT_ON)) {
                deleteEffects(1, 4);
                pWork->truck->be_flag &= ~BE_TRANS;
            } else {
                lookSwitchEvent();
            }
        }
        if (!RSF_CK(pG->room_no, RSF_LIFT_ON)) {
            if (obj->pos.y > -36243.0f) {
                obj->pos.y -= 150.0f;
            } else {
                if (is_shut == 0) {
                    is_shut = 1;
                    EstSet(NULL, -1, NULL, NULL, 1, 14, 0, 0, NULL, NULL);
                    SndCall(6, 29, &obj->pos, 0, 0, NULL);
                    deleteEffects(1, 4);
                    pWork->truck->be_flag &= ~BE_TRANS;
                }
                obj->pos.y = -36243.0f;
                SceAtSetEnable(13, true);
            }
        }
        if (pWork->bull->r_no[0] == 6 && (u32)pWork->bull->getMoveFrameToLift() >= 551) {
            SceAtSetEnable(6, false);
            SceAtSetEnable(12, true);
        } else if (Flg_ck(pG->loop_flag, 0)) {
            RMF_OFF(RMF_ON_BULL);
            SceAtSetEnable(6, false);
            SceAtSetEnable(12, true);
        } else {
            SceAtSetEnable(6, true);
            SceAtSetEnable(12, false);
        }
        SceSleep(1);
    }
    SceExit();
}

/* Ashley looks back: they are followed. */
static void lookBackEvent()
{
    u32 time = 0;
    cEm* em;

    em = setem(80, 1);
    if (em) {
        em->setNoSuspend(1);
    }
    em = setem(81, 1);
    if (em) {
        em->setNoSuspend(1);
    }
    em = setem(85, 1);
    if (em) {
        em->setNoSuspend(1);
    }
    em = setem(19, 1);
    if (em) {
        em->setNoSuspend(1);
    }
    em = setem(18, 1);
    if (em) {
        em->setNoSuspend(1);
    }
    SceSleep(10);
    SceEventStart(false);
    pWork->bull->setNoSuspend(1);
    if (pSUB) {
        pSUB->setNoSuspend(1);
    }
    CamCtrl.CutCall(20);
    if (pSUB) {
        SndCall(6, 3, &pSUB->pos, 0, 0, NULL);
    }
    pWork->bull->setSubBullLookBack();
    cMes.MesSet(5, 100, mesBottom(), 0x02000052, 0, 0, 4);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(5);
    while (time < 100) {
        time++;
        SceSleep(1);
    }
    pWork->em[80].setNoSuspend(false);
    pWork->em[81].setNoSuspend(false);
    pWork->em[84].setNoSuspend(false);
    pWork->em[85].setNoSuspend(false);
    pWork->em[18].setNoSuspend(false);
    pWork->em[19].setNoSuspend(false);
    pWork->bull->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The lift comes down, and its lever falls back. */
static void liftDownEvent()
{
    SceSleep(1);
    SceEventStart(true);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    pWork->bull->setNoSuspend(0);
    cObj* lift = SmdGetGroupObjPtr(0x1E);
    if (lift == NULL) {
        SceExit();
        return;
    }
    lift->be_flag |= BE_MOVE;
    Vec start = { 31033.0f, -33039.0f, -24540.0f };
    Vec end = { 28406.0f, -40949.0f, -24540.0f };
    float rate = 0.0f;
    int is_down = 0;
    CamCtrl.CutCall(6);
    SndCall(6, 12, NULL, 0, 0, NULL);
    SndCall(6, 13, NULL, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        if (rate < 1.0f) {
            rate += 0.0125f;
            Vec a;
            Vec b;
            PSVECScale(&start, &a, 1.0f - rate);
            PSVECScale(&end, &b, rate);
            PSVECAdd(&a, &b, &SmdGetGroupObjPtr(0x1E)->pos);
        } else {
            rate = 1.0f;
            if (is_down == 0) {
                is_down = 1;
                SndCall(6, 14, NULL, 0, 0, NULL);
                SndCall(6, 15, NULL, 0, 0, NULL);
            }
        }
        SceSleep(1);
    }
    SmdGetGroupObjPtr(0x1E)->pos = end;
    CamCtrl.CutCall(7);
    leverMove(SmdGetObjPtr(0x12), 0.0f, 1.38f);
    SceSleep(3);
    SndCall(6, 34, &SmdGetObjPtr(0x12)->pos, 0, 0, NULL);
    deleteEffects(0x801, 3);
    EstSet(NULL, -1, NULL, NULL, 1, 1, 0x801, 3, NULL, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    pWork->bull->setNoSuspend(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The lever of the lift */
static void leverEvent()
{
    SceEventStart(true);
    CamCtrl.CutCall(17);
    SceSleep(1);
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() == 1) {
        leverMove(SmdGetObjPtr(0x12), 1.38f, 0.0f);
        deleteEffects(0x801, 3);
        EstSet(NULL, -1, NULL, NULL, 1, 0, 0x801, 3, NULL, NULL);
        SndCall(6, 34, &SmdGetObjPtr(0x12)->pos, 0, 0, NULL);
        SceSleep(15);
        SceMesSet(1, 0, 1, 100, mesBottom());
        RSF_ON(pG->room_no, RSF_LIFT_ON);
        SceAtSetEnable(10, false);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void moveModel(const Vec* add, cModel* model)
{
    Vec pos = model->pos;

    PSVECAdd(&pos, add, &pos);
    model->setPos(pos);
}

static void moveArea(const Vec* add, SCE_AT_DATA* at)
{
    at->area.square.corner[0][0] += add->x;
    at->area.square.corner[0][1] += add->z;
    at->area.square.corner[1][0] += add->x;
    at->area.square.corner[1][1] += add->z;
    at->area.square.corner[2][0] += add->x;
    at->area.square.corner[2][1] += add->z;
    at->area.square.corner[3][0] += add->x;
    at->area.square.corner[3][1] += add->z;
    at->area.square.y += add->y;
}

/* Everything on the lift goes along with it. */
static void moveLift(const Vec* add)
{
    moveModel(add, pPL);
    Vec cam_add = *add;
    if (CamCtrl.extra) {
        PSVECAdd(&CamCtrl.extra->target, &cam_add, &CamCtrl.extra->target);
        PSVECAdd(&CamCtrl.extra->pos, &cam_add, &CamCtrl.extra->pos);
    }
    pG->camera_move = cam_add;
    if (pSUB) {
        moveModel(add, pSUB);
    }
    moveModel(add, SmdGetGroupObjPtr(0x1E));
    for (u32 i = 0; i < EM_NUM; i++) {
        if (pWork->em[i].isAlive() == true && pWork->em[i].getPtr()->be_flag & BE_TRANS) {
            moveModel(add, pWork->em[i].getPtr());
        }
    }
    {
        SCE_AT_DATA* at = SceAtPtr(7);
        cSat* sat = at->scr_at.sat;
        cSat* eat = at->scr_at.eat;
        if (sat) {
            Vec pos;
            pos.x = at->scr_at.sat->mat[3][0];
            pos.y = at->scr_at.sat->mat[3][1];
            pos.z = at->scr_at.sat->mat[3][2];
            PSVECAdd(&pos, add, &pos);
            sat->setCoord(pos, vecZero);
            if (eat) {
                eat->setCoord(pos, vecZero);
            }
        }
    }
    moveLiftSat(14, add);
    moveLiftSat(16, add);
    moveLiftSat(19, add);
    moveLiftSat(20, add);
    moveLiftSat(17, add);
    moveLiftSat(18, add);
    moveLiftSat(6, add);
    moveArea(add, SceAtPtr(6));
    moveArea(add, SceAtPtr(12));
    moveArea(add, SceAtPtr(11));
}

static void switchEnemyTask()
{
    if (!RSF_CK(pG->room_no, RSF_LIFT_ON)) {
        if (pG->rank >= 7) {
            setem(26, 1);
        }
        if (pG->rank >= 5) {
            setem(27, 1);
        }
        SceSleep(1);
        setem(28, 1);
        setem(30, 1);
        SceSleep(1);
        setem(31, 1);
        setem(37, 1);
        SceSleep(1);
        setem(50, 1);
        pWork->em[50].setGoto(&pPL->pos, 6);
        RMF_ON(RMF_LIFT_EM_SET);
    }
    SceExit();
}

/* The door above opens. */
static void doorTask()
{
    SceSleep(15);
    SndCall(6, 16, &SmdGetObjPtr(0x17)->pos, 0, 0, NULL);
    cObj* door = SmdGetObjPtr(0x17);
    if (door) {
        door->be_flag |= BE_MOVE;
    }
    door = SmdGetObjPtr(0x18);
    if (door) {
        door->be_flag |= BE_MOVE;
    }
    for (u32 i = 0; i < 60; i++) {
        SmdGetObjPtr(0x17)->pos.z += 100.0f;
        SmdGetObjPtr(0x18)->pos.z -= 100.0f;
        SceSleep(1);
    }
    RMF_ON(RMF_DOOR_OPEN);
    deleteEffects(1, 5);
    SceExit();
}
