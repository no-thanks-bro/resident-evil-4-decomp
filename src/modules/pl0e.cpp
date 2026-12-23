#include "pl0e.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "est.h"
#include "flag.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "obj00.h"
#include "obj_wep.h"
#include "pad.h"
#include "path.h"
#include "pl_class.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sscrn.h"
#include "sub.h"
#include "vu0math.h"

typedef void (*Pl0eFunc)(cPl0e*);
typedef void (*PlBoatFunc)(cPlayer*);

/* The boat he sits on. */
#define PL_BOAT(pl) ((cPl0e*)(pl)->field_0x630)

/* The next state of the boat. */
#define RNO_SET(em, no0, no1) \
    (em)->r_no[0] = no0;      \
    (em)->r_no[1] = no1;      \
    (em)->r_no[2] = 0;        \
    (em)->r_no[3] = 0

/* Is the motion at this frame? */
#define FRAME_CK(mot, no) ((mot).field_0xd4 > (no) - 0.3f && (mot).field_0xd4 < (no) + 0.3f)

/* The speed comes nearer to another one. */
#define SPEED_TO(speed, to)     \
    if (speed > to) {           \
        speed -= 25.0f;         \
        if (speed < to) {       \
            speed = to;         \
        }                       \
    } else {                    \
        speed += 25.0f;         \
        if (speed > to) {       \
            speed = to;         \
        }                       \
    }

void Pl0eInit(cEm* em);
static void Pl0e_R0_Init(cPl0e* em);
static void Pl0e_R0_Move(cPl0e* em);
static void Pl0e_R1_00(cPl0e* em);
static void Pl0e_R1_01(cPl0e* em);
static void Pl0e_R1_02(cPl0e* em);
static void Pl0e_R1_03(cPl0e* em);
static void Pl0e_R1_04(cPl0e* em);
static void Pl0e_R1_05(cPl0e* em);
static void Pl0e_R1_06(cPl0e* em);
static void Pl0eMatCalc(cPl0e* em);
static void Pl0eSpeedCalc(cPl0e* em);
static void Pl0eShake(cPl0e* em);
static void Pl0eCamMove(cPl0e* em);
static void Pl0eRideCk(cPl0e* em);
static void Pl0eActRide(cPl0e* em);
static void Pl0eSatMove(cPl0e* em);
static void PlBoatMove(cPlayer* pl);
static void PlBoat_00(cPlayer* pl);
static void PlBoat_01(cPlayer* pl);
static void PlBoat_02(cPlayer* pl);
static void PlBoat_03(cPlayer* pl);
static void PlBoat_04(cPlayer* pl);
static void PlBoat_05(cPlayer* pl);
static void PlBoat_06(cPlayer* pl);
static void PlBoatMotionSet(cPlayer* pl, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r);
static void SubBoatMotionSet(cSubChar* sub, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r);
static void PlBoatPosSet(cPlayer* pl);
static void SubBoat_00();
static void SubBoat_01();
static void SubBoat_02();
static void SubBoat_03();
static void SubBoat_04();
static void SubBoat_05();
static void SubBoat_06();
static void SubBoatPosSet(cSubChar* sub, cPl0e* boat);
static void Pl0eRailMove(cPl0e* em, int jump);
static void Pl0eRailPosGet(cPl0e* em, Vec* pos);
static int Pl0eFloorSet(cPl0e* em);
static void Pl0eMotionSet(cPl0e* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r);
static bool Pl0eJumpCk(cPl0e* em);
static bool Pl0eHitCk(cPl0e* em);
static bool Pl0eFloodCk(cPl0e* em);
static bool Pl0eDieCk(cPl0e* em);
static void Pl0eFloodMove(cPl0e* em);

static float speed_normal = 800.0f;
static float speed_fast = 1440.0f;
static float speed_slow = 600.0f;

/* By r_no[0]. */
static Pl0eFunc Pl0e_R0_tbl[] = {
    Pl0e_R0_Init, Pl0e_R0_Move, NULL, NULL, (Pl0eFunc)Em_R0_Scenario,
};

/* By r_no[1]. */
static Pl0eFunc Pl0e_R1_tbl[] = {
    Pl0e_R1_00, Pl0e_R1_01, Pl0e_R1_02, Pl0e_R1_03, Pl0e_R1_04, Pl0e_R1_05, Pl0e_R1_06,
};

static CAMERA boat_cam = { };

/* Takes away the effects of something. */
#define EFFECT_DELETE(no, kind, work)      \
    EffectEspDelete(no, kind, work, NULL); \
    EffectEspgenDelete(no, kind, work);    \
    EffectEfmDelete(no, kind, work)

/* Is the boat on the water? */
static inline bool OnWater(PL0E_WORK* wk)
{
    return !(wk->flag & 1);
}

extern "C" void _prolog()
{
    EmInitFunc = Pl0eInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Pl0eInit(cEm* em)
{
    new (em) cPl0e;
}

void cPl0e::move()
{
    cPl0e* em = this;
    PL0E_WORK* wk = &em->wk;

    wk->flag &= ~1;
    wk->ang_old = em->ang.y;
    Pl0e_R0_tbl[em->r_no[0]](em);
    if (pG->room_no != 0x10D && pG->room_no != 0x10E) {
        if (wk->wave_time) {
            wk->wave_time--;
        } else {
            wk->wave_time = 29;
        }
    }
    Pl0eFloodMove(em);
}

void cPl0e::setTiller()
{
    PL0E_WORK* wk = &this->wk;

    if (Key.on & 1) {
        wk->tiller |= 1;
    }
    if (Key.on & 2) {
        wk->tiller |= 2;
    }
    if (Key.on & 8) {
        wk->tiller |= 4;
    }
    if (Key.on & 4) {
        wk->tiller |= 8;
    }
}

void cPl0e::setTillerFront()
{
    PL0E_WORK* wk = &this->wk;

    wk->tiller |= 1;
}

void cPl0e::setPos(tagVec* pos, float ang)
{
    cPl0e* em = this;

    this->pos = *(Vec*)pos;
    this->old_pos = this->pos;
    this->ang.y = ang;
    this->ang.x = 0.0f;
    this->ang.z = 0.0f;
    RotMatrix(this->field_0x10, this->ang);
    TransMatrix(this->field_0x10, this->pos);
    em->partsMatCalc();
    em->partsWorldCalc();
    EFFECT_DELETE(0, 0x35, this);
}

static void Pl0e_R0_Init(cPl0e* em)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 2000.0f, 2000.0f, 2000.0f };
    PL0E_WORK* wk = &em->wk;

    em->modelInit(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 6));
    em->be_flag &= ~0x10;
    em->field_0x157 = 0;
    em->light_info.init2(0, 1, (Vec*)&light_pos, (Vec*)&light_area, 4);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus(EM_STATUS_3);
    em->atari_info.flag &= ~0x300;
    em->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    em->setStatus(EM_STATUS_1);
    EspDataLoad(DataAdr(em->field_0x480, 4), 14, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->roll = 0.0f;
    wk->pitch = 0.0f;
    wk->roll_wave = 0.0f;
    wk->pitch_wave = 0.0f;
    wk->field_0x68 = 0;
    wk->wave_time = 29;
    wk->tiller = 0;
    wk->field_0x85 = 0;
    wk->field_0x86 = 0;
    wk->shake.x = 0.0f;
    wk->shake.y = 0.0f;
    wk->shake.z = 0.0f;
    wk->shake_ang.x = 0.0f;
    wk->shake_ang.y = 0.0f;
    wk->shake_ang.z = 0.0f;
    wk->flood_dist = 96000.0f;
    wk->field_0xf8 = 0.0f;
    wk->cam_rate = 0.0f;
    wk->jump_num = 0;
    wk->engine_se = 0;
    wk->engine_pitch = 0;
    wk->rail = NULL;
    wk->rail_obj = NULL;
    wk->ofs.x = 0.0f;
    wk->ofs.y = 0.0f;
    wk->ofs.z = 0.0f;
    wk->ofs_speed = 0.0f;
    wk->field_0xe8 = em->pos.y;
    wk->field_0xec = em->pos.y;
    wk->flood = SetObj00(DataAdr(pG->field_0x50, 8), DataAdr(pG->field_0x50, 9), NULL, NULL);
    wk->core = EspPullCoreKind();
    RNO_SET(em, 1, 0);
    Pl0e_R0_Move(em);
}

static void Pl0e_R0_Move(cPl0e* em)
{
    Pl0e_R1_tbl[em->r_no[1]](em);
}

/* Nobody is on board. */
static void Pl0e_R1_00(cPl0e* em)
{
    em->pos.y = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
    Pl0eMatCalc(em);
    em->partsMatCalc();
    em->partsWorldCalc();
    Pl0eRideCk(em);
}

/* He gets on. */
static void Pl0e_R1_01(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 10, 1, wk->core, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->pos.y = -26663.0f;
            em->ang.y = 2.2f;
            wk->engine_se = SndCall(8, 10, &em->pos, em->id, 0, em);
            EFFECT_DELETE(1, wk->core, em);
            RNO_SET(em, 1, 2);
        }
        break;
    }
    em->partsWorldCalc();
}

/* He drives. */
static void Pl0e_R1_02(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->mot_blend = 0;
        wk->mot_frame = 0;
        wk->mot_frame_old = 0;
        wk->lean = 0.0f;
        em->atari_info.off();
        wk->jump_speed = 0.0f;
        em->r_no[2]++;
    case 1:
        Pl0eRailMove(em, 0);
        Pl0eFloorSet(em);
        if (Pl0eHitCk(em)) {
            pG->pl_life = 0;
            RNO_SET(em, 1, 4);
        } else if (Pl0eFloodCk(em)) {
            pG->pl_life = 0;
            RNO_SET(em, 1, 5);
        } else if (Pl0eDieCk(em)) {
            pG->pl_life = 0;
            RNO_SET(em, 1, 6);
        } else if (Pl0eJumpCk(em)) {
            wk->jump_speed = 200.0f;
            RNO_SET(em, 1, 3);
        }
        break;
    }
    if (Key.on & 0xC) {
        if (Key.on & 8) {
            wk->lean += 31.875f;
            if (wk->lean > 255.0f) {
                wk->lean = 255.0f;
            }
        }
        if (Key.on & 4) {
            wk->lean -= 31.875f;
            if (wk->lean < -255.0f) {
                wk->lean = -255.0f;
            }
        }
    } else {
        wk->lean *= 0.9f;
    }
    wk->mot_frame_old = wk->mot_frame;
    Pl0eMotionSet(em, EmMotion(em, 8), EmMotion(em, 10), EmMotion(em, 9), NULL, NULL, NULL);
    MotionMove(em, NULL);
    em->partsWorldCalc();
}

/* He jumps from the bank. */
static void Pl0e_R1_03(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->jump_num++;
        if ((Joy[0].on & 0x60) == 0x60) {
            if (wk->flag & 8) {
                MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 10, 1, 0);
                pPL->setRno(0, 15, 2, 0);
                pPL->field_0x4d0 = 2;
                if (pSUB) {
                    SetSubDamage(em, SubBoat_02);
                    pSUB->r_no[3] = 2;
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 10, 1, 0);
                pPL->setRno(0, 15, 2, 0);
                pPL->field_0x4d0 = 1;
                if (pSUB) {
                    SetSubDamage(em, SubBoat_02);
                    pSUB->r_no[3] = 1;
                }
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 11), NULL, 10, 1, 0);
            pPL->setRno(0, 15, 2, 0);
            pPL->field_0x4d0 = 0;
            if (pSUB) {
                SetSubDamage(em, SubBoat_02);
            }
        }
        wk->flag |= 8;
        SndCall(8, 8, &em->pos, em->id, 0, em);
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        wk->se_time = 5;
        wk->fall = 0;
        em->r_no[2]++;
    case 1:
        wk->flag |= 1;
        Pl0eRailMove(em, 1);
        Pl0eFloorSet(em);
        if (Pl0eJumpCk(em)) {
            wk->jump_speed = 200.0f;
        }
        if (wk->se_time) {
            wk->se_time--;
            if (wk->se_time == 0) {
                SndStop(wk->engine_se, 0);
            }
        }
        if (wk->jump_speed < -15.0f) {
            wk->fall = 1;
        }
        if (wk->fall && wk->jump_speed > -15.0f) {
            em->r_no[2]++;
        } else {
            MotionMove(em, NULL);
        }
        break;
    case 2:
        wk->mot_blend = 0;
        wk->mot_frame = 0;
        wk->mot_frame_old = 0;
        wk->lean = 0.0f;
        pPL->setRno(0, 15, 3, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoat_03);
        }
        if (em->be_flag & 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 4, 0, 0, em, NULL);
        }
        SndCall(8, 9, &em->pos, em->id, 0, em);
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        wk->engine_se = SndCall(8, 10, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 3:
        Pl0eRailMove(em, 0);
        Pl0eFloorSet(em);
        wk->mot_frame_old = wk->mot_frame;
        Pl0eMotionSet(em, EmMotion(em, 12), EmMotion(em, 17), EmMotion(em, 16), NULL, NULL, NULL);
        if (MotionMove(em, NULL)) {
            RNO_SET(em, 1, 2);
        } else if (Pl0eHitCk(em)) {
            pG->pl_life = 0;
            RNO_SET(em, 1, 4);
        } else if (Pl0eFloodCk(em)) {
            pG->pl_life = 0;
            RNO_SET(em, 1, 5);
        } else if (Pl0eDieCk(em)) {
            pG->pl_life = 0;
            RNO_SET(em, 1, 6);
        } else if (Pl0eJumpCk(em)) {
            wk->jump_speed = 200.0f;
            RNO_SET(em, 1, 3);
        }
        break;
    }
    em->partsWorldCalc();
}

/* He drives against a rock. */
static void Pl0e_R1_04(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), NULL, 3, 1, 0);
        if (wk->flag & 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 11, 0, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 5, 0, 0, em, NULL);
        }
        pPL->setRno(0, 15, 4, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoat_04);
        }
        SndStop(wk->engine_se, 0);
        SndStrReq(1, 0x38, 0x80000003, 0, 0, 0.0f);
        VibSetData(DataAdr(pG->field_0x50, 7), 13, 1);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
    em->partsWorldCalc();
}

/* The water reaches him. */
static void Pl0e_R1_05(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 12, 0, 0, em, NULL);
        wk->flag |= 4;
        pG->pl_life = 0;
        DiedemoExec(30, 0);
        wk->die_time = 20;
        pPL->setRno(0, 15, 5, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoat_05);
        }
        SndStop(wk->engine_se, 0);
        SndStrReq(1, 0x39, 0x80000003, 0, 0, 0.0f);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (FRAME_CK(em->motion, 18.0f)) {
            VibSetData(DataAdr(pG->field_0x50, 7), 13, 1);
        }
        break;
    }
    em->partsWorldCalc();
}

/* He falls. */
static void Pl0e_R1_06(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 13, 0, 0, em, NULL);
        pG->pl_life = 0;
        DiedemoExec(30, 0);
        wk->die_time = 20;
        pPL->setRno(0, 15, 6, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoat_06);
        }
        SndStop(wk->engine_se, 0);
        SndStrReq(1, 0x72, 0x80000003, 0, 0, 0.0f);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (FRAME_CK(em->motion, 33.0f)) {
            VibSetData(DataAdr(pG->field_0x50, 7), 13, 1);
        }
        break;
    }
    em->partsWorldCalc();
}

/* The place of the boat, and how it rocks. */
static void Pl0eMatCalc(cPl0e* em)
{
    Mtx mat;
    Vec v;

    PSMTXRotRad(em->field_0x10, 'y', em->ang.y);
    PSMTXMultVec(em->field_0x10, &em->wk.center, &v);
    PSVECAdd(&em->pos, &v, &em->pos);
    TransMatrix(mat, em->pos);
    em->cCoord::matUpdate();
    Pl0eSatMove(em);
    Pl0eSpeedCalc(em);
    Pl0eShake(em);
}

static void Pl0eSpeedCalc(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;
    Vec v;

    PSVECSubtract(&em->pos, &em->old_pos, &v);
    wk->speed = SQRTF(v.x * v.x + v.z * v.z);
    if (wk->speed > 100.0f) {
        wk->slip_ang = Vu0Atan2f(v.x, v.z);
        wk->slip_ang = Muku2(em->ang.y, wk->slip_ang, PI);
    } else {
        wk->slip_ang *= 0.9f;
    }
    wk->slip_abs = ABSF(wk->slip_ang);
}

static void Pl0eShake(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    float ang;
    float rate;

    if (wk->slip_abs < PI_1_2) {
        rate = wk->speed * 0.01f;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        ang = wk->slip_ang * 0.3f * rate;
        wk->roll = wk->roll * 0.9f + ang * 0.1f;
    } else {
        wk->roll *= 0.9f;
    }
    wk->roll_wave += fRand0_1() * (PI / 8.0f) + PI / 32.0f;
    Vu0Sinf(wk->roll_wave);
    PSMTXRotRad(mat, 'z', wk->roll);
    PSMTXConcat(em->field_0x10, mat, em->field_0x10);
    if (wk->slip_abs < PI_1_2) {
        ang = wk->speed * 0.005f;
        if (ang > 1.0f) {
            ang = 1.0f;
        }
        ang *= -PI / 16.0f;
        wk->pitch = wk->pitch * 0.9f + ang * 0.1f;
    } else {
        wk->pitch *= 0.9f;
    }
    ang = wk->pitch;
    wk->pitch_wave += fRand0_1() * (PI / 8.0f) + PI / 32.0f;
    ang += Vu0Sinf(wk->pitch_wave) * (PI / 256.0f);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(em->field_0x10, mat, em->field_0x10);
    v.x = Vu0Sinf(wk->shake_ang.x) * wk->shake.x;
    v.y = 0.0f;
    v.z = Vu0Sinf(wk->shake_ang.z) * wk->shake.z;
    PSVECScale(&wk->shake, &wk->shake, 0.96f);
    wk->shake_ang.x += PI / 10.0f;
    wk->shake_ang.z += PI / 9.0f;
    RotMatrix(mat, v);
    PSMTXConcat(em->field_0x10, mat, em->field_0x10);
}

/* The camera behind the boat, farther away when it is fast. */
static void Pl0eCamMove(cPl0e* em)
{
    static Vec target_ofs = { 0.0f, 0.0f, 5000.0f };
    static float cam_y = 1500.0f;
    static float cam_dist = 5000.0f;
    static Vec near_pos = { -1500.0f, 0.0f, -3000.0f };
    static Vec far_pos = { -1500.0f, 0.0f, -5000.0f };
    PL0E_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec pos;
    Vec target;
    Vec v;

    if (pPL->field_0x524 & 4) {
        return;
    }
    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, em->pos);
    PSMTXMultVec(mat, &target_ofs, &target);
    Pl0eRailPosGet(em, &target);
    pos = em->pos;
    PSVECSubtract(&pos, &target, &v);
    NORMALIZE(v);
    PSVECScale(&v, &v, cam_dist);
    PSVECAdd(&em->pos, &v, &pos);
    if (wk->rail_speed > speed_normal * 0.8f + speed_fast * 0.2f) {
        wk->cam_rate = wk->cam_rate * 0.9f + 0.1f;
    } else {
        wk->cam_rate *= 0.9f;
    }
    PosToPos(&near_pos, &far_pos, &v, wk->cam_rate);
    PSMTXMultVec(em->field_0x10, &v, &v);
    pos.x = pos.x * 0.5f + v.x * 0.5f;
    pos.z = pos.z * 0.5f + v.z * 0.5f;
    pos.y += cam_y;
    PosToPos(&cam->target, &target, &boat_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &boat_cam.pos, 1.0f);
    boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
    PSMTXRotRad(mat, 'z', -Muku2(wk->ang_old, em->ang.y, PI) * 3.0f);
    v.x = 0.0f;
    v.y = -1.0f;
    v.z = 0.0f;
    PSMTXMultVecSR(mat, &v, &boat_cam.up);
    boat_cam.distance = SQRTF(SquareDistance(&boat_cam.pos, &boat_cam.target));
    CameraSetOrientationUp(&boat_cam);
    CamCtrl.extra = &boat_cam;
}

/* Where he could get on. Nothing comes behind the checks: only setRide puts him on the boat. */
static void Pl0eRideCk(cPl0e* em)
{
    Vec v;

    if (STA_CK(STATUS_FLAG_2A)) {
        return;
    }
    if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > PI / 4.0f) {
        return;
    }
    if (ABSF(em->pos.y - pPL->pos.y) > 10000.0f) {
        return;
    }
    if (em->pl_dist > 3000.0f * 3000.0f) {
        return;
    }
}

/* He gets on; the button that would call it is not there. */
static void Pl0eActRide(cPl0e* em)
{
    cPlayer* pl = pPL;

    RNO_SET(em, 1, 1);
    pl->field_0x630 = em;
    BoatMoveFunc = PlBoatMove;
    pPL->setRno(0, 15, 0, 0);
    if (pSUB) {
        SetSubDamage(em, SubBoat_00);
    }
}

void cPl0e::setRide()
{
    cPlayer* pl = pPL;

    if (this->wk.rail_obj) {
        RNO_SET(this, 1, 1);
        pl->field_0x630 = this;
        BoatMoveFunc = PlBoatMove;
        pPL->setRno(0, 15, 0, 0);
        if (pSUB) {
            SetSubDamage(this, SubBoat_00);
        }
    }
}

/* The walls push it back. */
static void Pl0eSatMove(cPl0e* em)
{
    Vec hit;
    Vec pos;
    Vec v;

    hit.x = 0.0f;
    hit.y = 0.0f;
    hit.z = 0.0f;
    pos = em->pos;
    SatMgr.adjust(&hit, &em->old_pos, &pos, 600.0f, 0x2081, 0);
    if (hit.x == 0.0f && hit.y == 0.0f && hit.z == 0.0f) {
        return;
    }
    PSVECSubtract(&pos, &em->pos, &v);
    v.y = 0.0f;
    if (v.x == 0.0f && v.z == 0.0f) {
        return;
    }
    PSVECAdd(&em->pos, &v, &em->pos);
}

/* Moves the player while he is on the boat, by r_no[2]. */
static void PlBoatMove(cPlayer* pl)
{
    static PlBoatFunc move_tbl[] = {
        PlBoat_00, PlBoat_01, PlBoat_02, PlBoat_03, PlBoat_04, PlBoat_05, PlBoat_06,
    };

    if (pl->field_0x630) {
        SubScreenWait(15);
        STA_ON(STATUS_FLAG_2A);
        PlSetNeck(2);
        pl->atari_info.flag &= ~0x300;
        pl->dmg_info.time = 30;
        pl->field_0x480 = pl->field_0x630->field_0x480;
        pl->motion.state &= ~0x40000000;
        pl->field_0x530.state &= ~0x40000000;
        move_tbl[pl->r_no[2]](pl);
        pl->motion.state &= ~0x40000000;
        pl->field_0x530.state &= ~0x40000000;
        pl->field_0x480 = pl->field_0x484;
    }
}

/* He gets on. */
static void PlBoat_00(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0:
        pl->pos.x = 0.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = 0.0f;
        pl->ang.x = 0.0f;
        pl->ang.y = 0.0f;
        pl->ang.z = 0.0f;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 29), NULL, 0, 0x201, 0);
        pl->field_0x624 = 0.0f;
        pl->atari_info.off();
        pl->waist->field_0x04 = 0.0f;
        pl->be_flag |= 0x200000;
        pl->body->initWepHand((u32)EmMotion(pl, 7));
        pl->setRightHand(1);
        pl->body->initWepHand(PlData(21));
        pl->setLeftHand(1);
        pl->field_0x958->setTrans(false, 0);
        if (IsValidAdr(pl->body->knife)) {
            pl->body->knife->be_flag &= ~8;
        }
        pl->r_no[3]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            pPL->setRno(0, 15, 1, 0);
        }
        break;
    }
}

/* He drives. */
static void PlBoat_01(cPlayer* pl)
{
    cPl0e* boat = PL_BOAT(pl);
    PL0E_WORK* wk = &boat->wk;

    switch (pl->r_no[3]) {
    case 0:
        pl->field_0x621 = 0;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->body->initWepHand((u32)EmMotion(pl, 7));
        pl->setRightHand(1);
        pl->body->initWepHand(PlData(21));
        pl->setLeftHand(1);
        pl->field_0x958->setTrans(false, 0);
        pl->r_no[3]++;
    case 1:
        PlBoatMotionSet(pl, EmMotion(pl, 22), EmMotion(pl, 24), EmMotion(pl, 23), NULL, NULL, NULL);
        pl->field_0x624 = wk->lean;
        pl->field_0x620 = wk->mot_frame_old;
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        break;
    }
    if (pl->field_0x630) {
        Pl0eCamMove(PL_BOAT(pl));
    }
}

/* He jumps. */
static void PlBoat_02(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0:
        switch (pl->field_0x4d0) {
        case 0:
        default:
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 25), NULL, 10, 1, 0);
            break;
        case 1:
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 28), NULL, 10, 1, 0);
            break;
        case 2:
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 35), NULL, 10, 1, 0);
            break;
        }
        pl->r_no[3]++;
    case 1:
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        break;
    }
    if (pl->field_0x630) {
        Pl0eCamMove(PL_BOAT(pl));
    }
}

/* He comes down. */
static void PlBoat_03(cPlayer* pl)
{
    cPl0e* boat = PL_BOAT(pl);
    PL0E_WORK* wk = &boat->wk;

    switch (pl->r_no[3]) {
    case 0:
        pl->field_0x621 = 0;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->r_no[3]++;
    case 1:
        PlBoatMotionSet(pl, EmMotion(pl, 26), EmMotion(pl, 31), EmMotion(pl, 30), NULL, NULL, NULL);
        pl->field_0x624 = wk->lean;
        pl->field_0x620 = wk->mot_frame_old;
        PlBoatPosSet(pl);
        if (MotionMove(pl, NULL)) {
            pPL->setRno(0, 15, 1, 0);
        }
        break;
    }
    if (pl->field_0x630) {
        Pl0eCamMove(PL_BOAT(pl));
    }
}

/* He drives against a rock. */
static void PlBoat_04(cPlayer* pl)
{
    cPl0e* boat = PL_BOAT(pl);
    PL0E_WORK* wk = &boat->wk;

    switch (pl->r_no[3]) {
    case 0:
        if (wk->ofs.x > 0.0f) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 27), NULL, 3, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 32), NULL, 3, 1, 0);
        }
        PlBoatPosSet(pl);
        pG->pl_life = 0;
        pl->r_no[3]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
}

/* The water reaches him. */
static void PlBoat_05(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0:
        pl->pos.x = 0.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = 0.0f;
        pl->ang.x = 0.0f;
        pl->ang.y = 0.0f;
        pl->ang.z = 0.0f;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 33), NULL, 0, 0x201, 0);
        pl->field_0x624 = 0.0f;
        pl->atari_info.off();
        pG->pl_life = 0;
        pl->r_no[3]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
}

/* He falls. */
static void PlBoat_06(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0:
        pl->pos.x = 0.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = 0.0f;
        pl->ang.x = 0.0f;
        pl->ang.y = 0.0f;
        pl->ang.z = 0.0f;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 34), NULL, 0, 0x201, 0);
        pl->field_0x624 = 0.0f;
        pl->atari_info.off();
        pG->pl_life = 0;
        pl->r_no[3]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
}

static void PlBoatMotionSet(cPlayer* pl, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r)
{
    float ratio = ABSF(pl->field_0x624);

    MotionSetCore(pl, &pl->motion, mot, seq, pl->field_0x621, 4, pl->field_0x620);
    void* mot2;
    void* seq2;
    if (pl->field_0x624 < 0.0f) {
        mot2 = mot_l;
        seq2 = seq_l;
    } else {
        mot2 = mot_r;
        seq2 = seq_r;
    }
    MOTION_INFO* info = &pl->field_0x530;
    MotionSetCore(pl, info, mot2, seq2, pl->field_0x621, 4, pl->field_0x620);
    pl->field_0x310 = info;
    info->blend_ratio = ratio * (1.0f / 256.0f);
    if (pl->field_0x621) {
        pl->field_0x621--;
    }
    pl->field_0x620++;
    if (pl->field_0x620 >= pl->motion.field_0xdc) {
        pl->field_0x620 = 0;
    }
}

static void SubBoatMotionSet(cSubChar* sub, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r)
{
    float ratio = ABSF(sub->field_0x50c);

    MotionSetCore(sub, &sub->motion, mot, seq, sub->field_0x509, 4, sub->field_0x508);
    void* mot2;
    void* seq2;
    if (sub->field_0x50c < 0.0f) {
        mot2 = mot_l;
        seq2 = seq_l;
    } else {
        mot2 = mot_r;
        seq2 = seq_r;
    }
    MOTION_INFO* info = &sub->field_0x580;
    MotionSetCore(sub, info, mot2, seq2, sub->field_0x509, 4, sub->field_0x508);
    sub->field_0x310 = info;
    info->blend_ratio = ratio * (1.0f / 256.0f);
    if (sub->field_0x509) {
        sub->field_0x509--;
    }
    sub->field_0x508++;
    if (sub->field_0x508 >= sub->motion.field_0xdc) {
        sub->field_0x508 = 0;
    }
}

/* He is where the boat is. */
static void PlBoatPosSet(cPlayer* pl)
{
    Vec v;

    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    PSMTXMultVec(pl->field_0x630->field_0x10, &v, &pl->pos);
    PSMTXCopy(pl->field_0x630->field_0x10, pl->field_0x10);
    pl->ang = pl->field_0x630->ang;
    pl->motion.state |= 0x40000000;
    pl->field_0x530.state |= 0x40000000;
}

/* The partner gets on. */
static void SubBoat_00()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0e* boat = (cPl0e*)sub->field_0x490;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        sub->pos.x = 0.0f;
        sub->pos.y = 0.0f;
        sub->pos.z = 0.0f;
        sub->ang.x = 0.0f;
        sub->ang.y = 0.0f;
        sub->ang.z = 0.0f;
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 0, 1, 0);
        sub->be_flag |= 0x200000;
        sub->atari_info.off();
        sub->r_no[2]++;
    case 1:
        if (MotionMove(sub, NULL)) {
            SetSubDamage(boat, SubBoat_01);
        } else {
            if (FRAME_CK(sub->motion, 22.0f)) {
                SndCall(5, 0x16, &sub->pos, 0, 0, NULL);
            }
            if (FRAME_CK(sub->motion, 23.0f)) {
                SndCall(5, 0x17, &sub->pos, 0, 0, NULL);
            }
        }
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* She sits behind him. */
static void SubBoat_01()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0e* boat = (cPl0e*)sub->field_0x490;
    PL0E_WORK* wk = &boat->wk;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.flag &= ~0x300;
        sub->field_0x509 = 0;
        sub->field_0x508 = 0;
        sub->field_0x50c = 0.0f;
        sub->r_no[2]++;
    case 1:
        sub->field_0x50c = wk->lean;
        sub->field_0x508 = wk->mot_frame_old;
        SubBoatPosSet(sub, boat);
        SubBoatMotionSet(sub, EmMotion(sub, 37), EmMotion(sub, 39), EmMotion(sub, 38), NULL, NULL, NULL);
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The boat jumps. */
static void SubBoat_02()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0e* boat = (cPl0e*)sub->field_0x490;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        switch (sub->r_no[3]) {
        case 0:
        default:
            MotionSetCore(sub, &sub->motion, EmMotion(sub, 40), NULL, 10, 1, 0);
            break;
        case 1:
            MotionSetCore(sub, &sub->motion, EmMotion(sub, 43), NULL, 10, 1, 0);
            break;
        case 2:
            MotionSetCore(sub, &sub->motion, EmMotion(sub, 49), NULL, 10, 1, 0);
            break;
        }
        sub->atari_info.flag &= ~0x300;
        sub->r_no[2]++;
    case 1:
        SubBoatPosSet(sub, boat);
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The boat comes down. */
static void SubBoat_03()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0e* boat = (cPl0e*)sub->field_0x490;
    PL0E_WORK* wk = &boat->wk;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.flag &= ~0x300;
        sub->field_0x509 = 0;
        sub->field_0x508 = 0;
        sub->field_0x50c = 0.0f;
        sub->r_no[2]++;
    case 1:
        sub->field_0x50c = wk->lean;
        sub->field_0x508 = wk->mot_frame_old;
        SubBoatPosSet(sub, boat);
        SubBoatMotionSet(sub, EmMotion(sub, 41), EmMotion(sub, 46), EmMotion(sub, 45), NULL, NULL, NULL);
        if (MotionMove(sub, NULL)) {
            SetSubDamage(boat, SubBoat_01);
        }
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The boat is broken. */
static void SubBoat_04()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0e* boat = (cPl0e*)sub->field_0x490;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 42), NULL, 3, 1, 0);
        sub->atari_info.flag &= ~0x300;
        sub->r_no[2]++;
    case 1:
        SubBoatPosSet(sub, boat);
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The water reaches her. */
static void SubBoat_05()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0e* boat = (cPl0e*)sub->field_0x490;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        sub->pos.x = 0.0f;
        sub->pos.y = 0.0f;
        sub->pos.z = 0.0f;
        sub->ang.x = 0.0f;
        sub->ang.y = 0.0f;
        sub->ang.z = 0.0f;
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 47), NULL, 0, 1, 0);
        sub->r_no[2]++;
    case 1:
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* She falls. */
static void SubBoat_06()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0e* boat = (cPl0e*)sub->field_0x490;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        sub->pos.x = 0.0f;
        sub->pos.y = 0.0f;
        sub->pos.z = 0.0f;
        sub->ang.x = 0.0f;
        sub->ang.y = 0.0f;
        sub->ang.z = 0.0f;
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 48), NULL, 0, 1, 0);
        sub->r_no[2]++;
    case 1:
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* She is where the boat is. */
static void SubBoatPosSet(cSubChar* sub, cPl0e* boat)
{
    Vec v;

    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    PSMTXMultVec(boat->field_0x10, &v, &sub->pos);
    PSMTXCopy(boat->field_0x10, sub->field_0x10);
    TransMatrix(sub->field_0x10, sub->pos);
    sub->ang = boat->ang;
    sub->motion.state |= 0x40000000;
}

/* Puts the boat at the beginning of a way. */
void cPl0e::setRail(u32 rail)
{
    cPl0e* em = this;
    PL0E_WORK* wk = &em->wk;

    wk->rail_obj = SetObj00(DataAdr(pG->field_0x50, 8), DataAdr(pG->field_0x50, 9), NULL, NULL);
    if (wk->rail_obj) {
        wk->rail = (tagPATH_HEADER*)rail;
        wk->rail_key = 0;
        wk->rail_pos = 0.0f;
        wk->rail_speed = speed_normal;
        wk->rail_len = PathGetLength((tagPATH_HEADER*)rail);
        wk->rail_now = em->pos;
        wk->rail_old = em->pos;
    }
}

/* Moves it along the way, and to the side as the player wants; jump: it is in the air. */
static void Pl0eRailMove(cPl0e* em, int jump)
{
    PL0E_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    float ang;

    if (wk->rail_obj == NULL) {
        return;
    }
    wk->rail_old = wk->rail_now;
    PathGetPosEm(wk->rail, wk->rail_obj, wk->rail_pos, &wk->rail_key, &wk->rail_now);
    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, wk->rail_now);
    if ((Key.on & 0xC) && !jump) {
        if (Key.on & 8) {
            wk->ofs_speed += 80.0f;
            if (wk->ofs_speed > 400.0f) {
                wk->ofs_speed = 400.0f;
            }
        } else {
            wk->ofs_speed -= 50.0f;
            if (wk->ofs_speed < -400.0f) {
                wk->ofs_speed = -400.0f;
            }
        }
    } else {
        wk->ofs_speed *= 0.87f;
    }
    wk->ofs.x += wk->ofs_speed;
    PSMTXMultVec(mat, &wk->ofs, &v);
    em->pos.x = v.x;
    em->pos.z = v.z;
    if ((wk->rail_now.x - em->pos.x) * (wk->rail_now.x - em->pos.x) +
            (wk->rail_now.z - em->pos.z) * (wk->rail_now.z - em->pos.z) > 100.0f * 100.0f) {
        Vec from;
        Vec to;
        Vec hit;
        Mtx inv;
        Vec dir;

        PSVECSubtract(&em->pos, &wk->rail_now, &dir);
        dir.y = 0.0f;
        NORMALIZE(dir);
        PSVECScale(&dir, &dir, 500.0f);
        from = wk->rail_now;
        to = em->pos;
        from.y = em->pos.y;
        PSVECAdd(&to, &dir, &to);
        if (SatMgr.hitCheck(from, to, &hit, NULL, 0, 0x80800)) {
            PSVECSubtract(&from, &to, &dir);
            NORMALIZE(dir);
            PSVECScale(&dir, &dir, 500.0f);
            em->pos.x = hit.x + dir.x;
            em->pos.z = hit.z + dir.z;
            PSMTXInverse(mat, inv);
            PSMTXMultVec(inv, &em->pos, &wk->ofs);
            wk->ofs.y = 0.0f;
            wk->ofs.z = 0.0f;
            wk->ofs_speed = 0.0f;
        }
    }
    wk->rail_pos += wk->rail_speed;
    if (jump) {
        if (wk->jump_num < 2) {
            SPEED_TO(wk->rail_speed, speed_normal);
        }
    } else if (Key.on & 3) {
        if (Key.on & 1) {
            wk->rail_speed += 25.0f;
            if (wk->rail_speed > speed_fast) {
                wk->rail_speed = speed_fast;
            }
            wk->engine_pitch += 4;
            if (wk->engine_pitch > 500) {
                wk->engine_pitch = 500;
            }
        } else {
            SPEED_TO(wk->rail_speed, speed_slow);
            if (wk->engine_pitch >= 5) {
                wk->engine_pitch -= 4;
            } else {
                wk->engine_pitch = 0;
            }
        }
    } else {
        SPEED_TO(wk->rail_speed, speed_normal);
        if (wk->engine_pitch >= 5) {
            wk->engine_pitch -= 4;
        } else {
            wk->engine_pitch = 0;
        }
    }
    if (wk->rail_pos >= wk->rail_len) {
        wk->rail_pos = wk->rail_len;
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 15000.0f;
    PSMTXMultVec(mat, &v, &v);
    Pl0eRailPosGet(em, &v);
    ang = GetXZAngle(&wk->rail_now, &v);
    em->ang.y += Muku2(em->ang.y, ang, PI / 32.0f);
    em->ang.y = LIMIT_ANGLE(em->ang.y);
    if (OnWater(wk) && (em->be_flag & 2)) {
        if (wk->rail_speed > 100.0f) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, (u8)0, 0, 0, em, NULL);
        }
        if (wk->rail_speed > speed_normal + 100.0f) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 3, 0, 0, em, NULL);
        }
        if (Key.trg & 8) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 1, 0, 0, em, NULL);
            SndCall(8, 12, &em->pos, em->id, 0, em);
        }
        if (Key.trg & 4) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 14, 2, 0, 0, em, NULL);
            SndCall(8, 12, &em->pos, em->id, 0, em);
        }
    }
    if (wk->flag & 2) {
        wk->flood_dist -= speed_fast - wk->rail_speed;
        if (wk->flood_dist <= 0.0f) {
            wk->flood_dist = 0.0f;
        }
    }
    if (OnWater(wk) && pG->pl_life > 0) {
        static u8 se_count = 0;

        se_count++;
        if (se_count % 20 == 0) {
            SndCall(8, 18, &em->pos, em->id, 0, em);
        }
    }
    SndSetDopPitch(wk->engine_se, wk->engine_pitch);
}

/* The second way begins, the water comes after him. */
void cPl0e::set2ndRail()
{
    cPl0e* em = this;
    cPlayer* pl = pPL;
    PL0E_WORK* wk = &em->wk;

    pl->field_0x630 = em;
    wk->flag |= 2;
    SndStop(wk->engine_se, 0);
    wk->engine_se = SndCall(8, 10, &em->pos, em->id, 0, em);
    wk->flood_dist = 96000.0f;
    wk->rail_pos += 50000.0f;
    wk->ofs.x = 0.0f;
    wk->ofs.y = 0.0f;
    wk->ofs.z = 0.0f;
    wk->ofs_speed = 0.0f;
    RNO_SET(em, 1, 2);
    BoatMoveFunc = PlBoatMove;
    pPL->setRno(0, 15, 1, 0);
    if (pSUB) {
        SetSubDamage(em, SubBoat_01);
    }
    if (wk->flood) {
        EstSet(wk->flood, 0xFFFFFFFF, NULL, NULL, 14, 9, 1, 0, wk->flood, NULL);
    }
}

void cPl0e::stopEngine()
{
    SndStop(this->wk.engine_se, 0);
}

/* The way a little ahead of the boat. */
static void Pl0eRailPosGet(cPl0e* em, Vec* pos)
{
    PL0E_WORK* wk = &em->wk;
    Vec v;
    u16 key;

    if (wk->rail_obj == NULL) {
        return;
    }
    float next = wk->rail_pos + 15000.0f;
    if (next >= wk->rail_len) {
        return;
    }
    key = 0;
    PathGetPosEm(wk->rail, wk->rail_obj, next, &key, &v);
    pos->x = v.x;
    pos->z = v.z;
}

/* It falls to the water; returns 1 while it is in the air. */
static int Pl0eFloorSet(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    float floor[4];
    float y;

    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, em->pos);
    wk->jump_speed -= 15.0f;
    em->pos.y += wk->jump_speed;
    v.x = 200.0f;
    v.y = 0.0f;
    v.z = 1500.0f;
    PSMTXMultVec(mat, &v, &v);
    floor[0] = SatMgr.getFloor(&v, NULL, 10000.0f, 100000.0f, 0);
    v.x = -200.0f;
    v.y = 0.0f;
    v.z = 1500.0f;
    PSMTXMultVec(mat, &v, &v);
    floor[1] = SatMgr.getFloor(&v, NULL, 10000.0f, 100000.0f, 0);
    v.x = 200.0f;
    v.y = 0.0f;
    v.z = -1500.0f;
    PSMTXMultVec(mat, &v, &v);
    floor[2] = SatMgr.getFloor(&v, NULL, 10000.0f, 100000.0f, 0);
    v.x = -200.0f;
    v.y = 0.0f;
    v.z = -1500.0f;
    PSMTXMultVec(mat, &v, &v);
    floor[3] = SatMgr.getFloor(&v, NULL, 10000.0f, 100000.0f, 0);
    if (floor[0] < floor[1]) {
        floor[0] = floor[1];
    }
    if (floor[2] < floor[3]) {
        floor[2] = floor[3];
    }
    y = (floor[0] + floor[2]) * 0.5f;
    if (em->pos.y < y) {
        wk->jump_speed = 0.0f;
        em->pos.y = y;
        return 0;
    }
    return 1;
}

static void Pl0eMotionSet(cPl0e* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r)
{
    PL0E_WORK* wk = &em->wk;
    float ratio = ABSF(wk->lean);

    MotionSetCore(em, &em->motion, mot, seq, wk->mot_blend, 4, wk->mot_frame);
    void* mot2;
    void* seq2;
    if (wk->lean < 0.0f) {
        mot2 = mot_l;
        seq2 = seq_l;
    } else {
        mot2 = mot_r;
        seq2 = seq_r;
    }
    MOTION_INFO* info = &wk->lean_mot;
    MotionSetCore(em, info, mot2, seq2, wk->mot_blend, 4, wk->mot_frame);
    em->field_0x310 = info;
    info->blend_ratio = ratio * (1.0f / 256.0f);
    if (wk->mot_blend) {
        wk->mot_blend--;
    }
    wk->mot_frame++;
    if (wk->mot_frame >= em->motion.field_0xdc) {
        wk->mot_frame = 0;
    }
}

/* Is there a place to jump from below it? */
static bool Pl0eJumpCk(cPl0e* em)
{
    Vec top;
    Vec bottom;

    if (pG->pl_life <= 0) {
        return false;
    }
    top = em->pos;
    bottom = em->pos;
    top.y += 1000.0f;
    bottom.y -= 10000.0f;
    u32 hit = SatMgr.hitCheck2(top, bottom, NULL, NULL, 0, 0) & 0x80000;
    return hit != 0;
}

/* Is a wall in front of it? */
static bool Pl0eHitCk(cPl0e* em)
{
    Vec from;
    Vec to;

    if (pG->pl_life <= 0) {
        return false;
    }
    from.x = 400.0f;
    from.y = 1000.0f;
    from.z = 0.0f;
    to.x = 400.0f;
    to.y = 1000.0f;
    to.z = 3500.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x800) {
        return true;
    }
    from.x = -400.0f;
    from.y = 1000.0f;
    from.z = 0.0f;
    to.x = -400.0f;
    to.y = 1000.0f;
    to.z = 3500.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    if (SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x800) {
        return true;
    }
    from.x = 0.0f;
    from.y = 1000.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 1000.0f;
    to.z = 3500.0f;
    PSMTXMultVec(em->field_0x10, &from, &from);
    PSMTXMultVec(em->field_0x10, &to, &to);
    u32 hit = SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x800;
    return hit != 0;
}

/* Has the water reached him? */
static bool Pl0eFloodCk(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;

    if (pG->pl_life <= 0) {
        return false;
    }
    if (wk->flood_dist <= 0.0f) {
        return true;
    }
    return false;
}

/* Is there a place where he dies below it? */
static bool Pl0eDieCk(cPl0e* em)
{
    Vec top;
    Vec bottom;

    if (pG->pl_life <= 0) {
        return false;
    }
    top = em->pos;
    bottom = em->pos;
    top.y += 1000.0f;
    bottom.y -= 10000.0f;
    u32 hit = SatMgr.hitCheck2(top, bottom, NULL, NULL, 0, 0) & 0x2000;
    return hit != 0;
}

/* The water follows the boat. */
static void Pl0eFloodMove(cPl0e* em)
{
    PL0E_WORK* wk = &em->wk;
    Vec v;
    float dist;

    if (wk->flood) {
        dist = wk->flood_dist / 96000.0f * 4000.0f + 4000.0f;
        if (dist < 4000.0f) {
            dist = 4000.0f;
        }
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -dist;
        PSMTXMultVec(em->field_0x10, &v, &v);
        wk->flood->pos = v;
        wk->flood->ang = em->ang;
    }
}
