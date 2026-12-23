#include "pl0f.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em2f.h"
#include "em_atck.h"
#include "espgen42.h"
#include "est.h"
#include "flag.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "obj00.h"
#include "obj1b.h"
#include "obj1c.h"
#include "obj1d.h"
#include "obj_wep.h"
#include "pad.h"
#include "pen_cloth.h"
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

typedef void (*Pl0fFunc)(cPl0f*);
typedef void (*PlBoatFunc)(cPlayer*);

/* The boat he sits in. */
#define PL_BOAT(pl) ((cPl0f*)(pl)->field_0x630)

/* The next state of the boat. */
#define RNO_SET(em, no0, no1) \
    (em)->r_no[0] = no0;      \
    (em)->r_no[1] = no1;      \
    (em)->r_no[2] = 0;        \
    (em)->r_no[3] = 0

/* Is the motion at this frame? */
#define FRAME_CK(mot, no) ((mot).field_0xd4 > (no) - 0.3f && (mot).field_0xd4 < (no) + 0.3f)

void Pl0fInit(cEm* em);
static void Pl0f_R0_Init(cPl0f* em);
static void Pl0f_R0_Move(cPl0f* em);
static void Pl0f_R1_00(cPl0f* em);
static void Pl0f_R1_01(cPl0f* em);
static void Pl0f_R1_02(cPl0f* em);
static void Pl0f_R1_03(cPl0f* em);
static void Pl0f_R1_04(cPl0f* em);
static void Pl0f_R1_05(cPl0f* em);
static void Pl0f_R1_06(cPl0f* em);
static void Pl0f_R1_07(cPl0f* em);
static void Pl0f_R1_08(cPl0f* em);
static void Pl0f_R1_09(cPl0f* em);
static void Pl0f_R1_0A(cPl0f* em);
static void Pl0f_R1_0B(cPl0f* em);
static void Pl0f_R1_0C(cPl0f* em);
static void Pl0f_R1_0D(cPl0f* em);
static void Pl0fPointMove(cPl0f* em);
static void Pl0fSpeedCalc(cPl0f* em);
static void Pl0fEffect(cPl0f* em);
static void Pl0fShake(cPl0f* em);
static void Pl0fAddSpeed(cPl0f* em, u32 no, Vec* speed);
static void Pl0fEngine(cPl0f* em);
static void Pl0fTow(cPl0f* em);
static void Pl0fCamRide(cPl0f* em, float rate);
static void Pl0fCamLand(cPl0f* em);
static void Pl0fCamMove(cPl0f* em, int aim);
static void PlBoatCamStandSet(cPlayer* pl);
static void PlBoatCamStand(cPlayer* pl);
static void PlBoatCamEndSet(cPlayer* pl);
static void PlBoatCamEnd(cPlayer* pl);
static void Pl0fRideCk(cPl0f* em);
static void Pl0fLandCk(cPl0f* em);
static void Pl0fActRide(cPl0f* em);
static void Pl0fActRide1(cPl0f* em);
static void Pl0fActRide2(cPl0f* em);
static void Pl0fActRide4(cPl0f* em);
static void Pl0fActLand(cPl0f* em);
static int Pl0fHitCk(cPl0f* em);
static void Pl0fHitBack(cPl0f* em, Vec* pos, int back);
static void Pl0fSatMove(cPl0f* em);
static void PlBoatMove(cPlayer* pl);
static void PlBoat_00(cPlayer* pl);
static void PlBoat_01(cPlayer* pl);
static void PlBoat_02(cPlayer* pl);
static void PlBoat_03(cPlayer* pl);
static void PlBoat_04(cPlayer* pl);
static void PlBoat_05(cPlayer* pl);
static void PlBoat_06(cPlayer* pl);
static void PlBoat_07(cPlayer* pl);
static void PlBoat_08(cPlayer* pl);
static void PlBoat_09(cPlayer* pl);
static void PlBoat_0A(cPlayer* pl);
static void PlBoat_0B(cPlayer* pl);
static void PlBoat_0C(cPlayer* pl);
static void PlBoat_0D(cPlayer* pl);
static void PlBoat_0E(cPlayer* pl);
static void PlBoat_0F(cPlayer* pl);
static void PlBoat_10(cPlayer* pl);
static void PlBoat_11(cPlayer* pl);
static void PlBoat_12(cPlayer* pl);
static void PlSwimCamSet(cPlayer* pl);
static void PlSwimCam(cPlayer* pl);
static void PlSwimCamFarSet(cPlayer* pl);
static void PlSwimCamFar(cPlayer* pl);
static void PlEatenCamSet(cPlayer* pl);
static void PlEatenCam(cPlayer* pl);
static void PlFallCamSet(cPlayer* pl);
static void PlFallCam(cPlayer* pl);
static void PlBoatSpearSet(cPlayer* pl);
static void PlBoatMotionSet(cPlayer* pl, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r);
static void SubBoatMotionSet(cSubChar* sub, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r);
static void PlBoatPosSet(cPlayer* pl);
static void PlBoatSightPos(cPlayer* pl, Vec* pos);
static void PlBoatSight(cPlayer* pl);
static void PlBoatSpearThrow(cPlayer* pl);
static void Pl0fChainSet(cPl0f* em);
static void PlSwimStartSet(cPlayer* pl);
static void PlBoatStandPosSet(cPlayer* pl);
static void PlBoatEndPosSet(cPlayer* pl);
static void Pl0fAnchorSet(cPl0f* em);
static void Pl0fAnchorToBoss(cPl0f* em);
static void PlBoatArrow(cPlayer* pl);
static void SubBoatRide();
static void SubBoatLand();
static void SubBoat_08();
static void SubBoat_0A();
static void SubBoat_0C();
static void SubBoatPosSet(cSubChar* sub, cPl0f* boat);

/* By r_no[0]. */
static Pl0fFunc Pl0f_R0_tbl[] = {
    Pl0f_R0_Init, Pl0f_R0_Move, NULL, NULL, (Pl0fFunc)Em_R0_Scenario,
};

/* By r_no[1]. */
static Pl0fFunc Pl0f_R1_tbl[] = {
    Pl0f_R1_00, Pl0f_R1_01, Pl0f_R1_02, Pl0f_R1_03, Pl0f_R1_04, Pl0f_R1_05, Pl0f_R1_06,
    Pl0f_R1_07, Pl0f_R1_08, Pl0f_R1_09, Pl0f_R1_0A, Pl0f_R1_0B, Pl0f_R1_0C, Pl0f_R1_0D,
};

static CAMERA boat_cam = { };

/* Takes away the effects of something. */
static inline void EffectDelete(u8 kind, void* work)
{
    EffectEspDelete(0, kind, work, NULL);
    EffectEspgenDelete(0, kind, work);
    EffectEfmDelete(0, kind, work);
}

/* The camera looks from pos to target. */
#define CAM_CALC(cam)                                                 \
    (cam).up.x = 0.0f;                                                \
    (cam).up.y = -1.0f;                                               \
    (cam).up.z = 0.0f;                                                \
    (cam).distance = SQRTF(SquareDistance(&(cam).pos, &(cam).target)); \
    CameraSetOrientationUp(&(cam))

/* The monster that pulls the boat. */
static inline cEm* BoatBoss(cPl0f* boat)
{
    if (boat) {
        return boat->wk.boss;
    }
    return NULL;
}

extern "C" void _prolog()
{
    EmInitFunc = Pl0fInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Pl0fInit(cEm* em)
{
    new (em) cPl0f;
}

void cPl0f::move()
{
    cPl0f* em = this;
    PL0F_WORK* wk = &em->wk;
    Vec v;
    Mtx mat;
    float ang;

    wk->flag &= ~0xC;
    Pl0f_R0_tbl[em->r_no[0]](em);
    if (pG->room_no != 0x10D && pG->room_no != 0x10E) {
        if (wk->wave_time) {
            wk->wave_time--;
        } else {
            wk->wave_time = 29;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 7, 0, 0x35, em, NULL);
        }
    }
    if (wk->chain) {
        if (wk->anchor) {
            v.x = 0.0f;
            v.y = 1000.0f;
            v.z = 0.0f;
            PSMTXMultVec(wk->anchor->field_0x10, &v, &v);
            PenClothFixSet((cEm*)wk->chain, &wk->cloth, 28, &v);
        } else {
            PenClothFixClear((cEm*)wk->chain, &wk->cloth, 28);
        }
        if (!STA_CK(STATUS_FLAG_2C) && !(wk->flag & 8) && wk->boss) {
            wk->chain->be_flag |= 2;
            if (wk->boss && (wk->boss->field_0x4ac & 0x100)) {
                wk->chain->be_flag &= ~2;
            }
        } else {
            wk->chain->be_flag &= ~2;
        }
    }
    if (wk->boss && (wk->boss->field_0x4ac & 0x40)) {
        wk->shake.x = PI / 16.0f;
        wk->shake.y = 0.0f;
        wk->shake.z = PI / 16.0f;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 100.0f;
        ang = GetXZAngle(&wk->boss->pos, &em->pos);
        PSMTXRotRad(mat, 'y', ang);
        PSMTXMultVecSR(mat, &v, &v);
        SndCall(8, 0x17, &em->pos, 15, 0, NULL);
        for (u32 i = 0; i < 2; i++) {
            PL0F_POINT* p = &wk->point[i];

            p->speed = v;
        }
    }
}

void cPl0f::setTiller()
{
    PL0F_WORK* wk = &this->wk;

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

void cPl0f::setTillerFront()
{
    PL0F_WORK* wk = &this->wk;

    wk->tiller |= 1;
}

void cPl0f::setPos(tagVec* pos, float ang)
{
    cPl0f* em = this;
    PL0F_WORK* wk = &this->wk;

    for (u32 i = 0; i < 2; i++) {
        PL0F_POINT* p = &wk->point[i];

        p->speed.x = 0.0f;
        p->speed.y = 0.0f;
        p->speed.z = 0.0f;
    }
    this->pos = *(Vec*)pos;
    this->old_pos = this->pos;
    this->ang.y = ang;
    this->ang.x = 0.0f;
    this->ang.z = 0.0f;
    RotMatrix(this->field_0x10, this->ang);
    TransMatrix(this->field_0x10, this->pos);
    em->partsMatCalc();
    em->partsWorldCalc();
    EffectDelete(0x35, this);
}

static void Pl0f_R0_Init(cPl0f* em)
{
    static const Vec light_pos = { 0.0f, 0.0f, 0.0f };
    static const Vec light_area = { 2000.0f, 2000.0f, 2000.0f };
    PL0F_WORK* wk = &em->wk;
    u32 i;
    u32 j;

    em->modelInit(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 6));
    em->be_flag &= ~0x10;
    em->field_0x157 = 0;
    em->light_info.init2(0, 1, (Vec*)&light_pos, (Vec*)&light_area, 4);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus(EM_STATUS_3);
    em->atari_info.flag &= ~0x300;
    em->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    em->setStatus(EM_STATUS_1);
    EspDataLoad(DataAdr(em->field_0x480, 4), 15, ESP_DATALOAD_FLG_0);
    wk->point[0].offset.x = 0.0f;
    wk->point[0].offset.y = 0.0f;
    wk->point[0].offset.z = 2500.0f;
    wk->point[1].offset.x = 0.0f;
    wk->point[1].offset.y = 0.0f;
    wk->point[1].offset.z = -1500.0f;
    for (i = 0; i < 2; i++) {
        PL0F_POINT* p = &wk->point[i];

        p->dist[i] = 0.0f;
        p->len = 25000.0f;
        p->speed.x = 0.0f;
        p->speed.y = 0.0f;
        p->speed.z = 0.0f;
        for (j = i + 1; j < 2; j++) {
            PL0F_POINT* q = &wk->point[j];
            float dist = SQRTF(SquareDistance(&p->offset, &q->offset));

            p->dist[j] = dist;
            q->dist[i] = dist;
        }
    }
    wk->flag = 0;
    wk->roll = 0.0f;
    wk->pitch = 0.0f;
    wk->roll_wave = 0.0f;
    wk->pitch_wave = 0.0f;
    wk->field_0x68 = 0;
    wk->wave_time = 29;
    wk->towed = 0;
    wk->tiller = 0;
    wk->fell = 0;
    wk->arrow = 0;
    wk->shake.x = 0.0f;
    wk->shake.y = 0.0f;
    wk->shake.z = 0.0f;
    wk->shake_ang.x = 0.0f;
    wk->shake_ang.y = 0.0f;
    wk->shake_ang.z = 0.0f;
    wk->engine_se = 0;
    if (em->field_0x4ac & 0x80000000) {
        LightMgr.createBack(cLightMgr::LIT_TYPE_0, 3, 0, 0)->setParent(em);
    }
    wk->core = EspPullCoreKind();
    if (pG->room_no != 0x10D && pG->room_no != 0x10E) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 15, 0x800, 0, em, NULL);
    }
    Pl0fAnchorSet(em);
    Pl0fChainSet(em);
    switch (em->field_0x11d) {
    case 0:
    default:
        switch (em->field_0x4bd) {
        case 0:
        default:
            RNO_SET(em, 1, 0);
            break;
        case 1:
            RNO_SET(em, 1, 2);
            break;
        }
        break;
    case 1:
        RNO_SET(em, 1, 8);
        break;
    case 2:
        RNO_SET(em, 1, 10);
        break;
    case 3:
        em->field_0x11d = 2;
        RNO_SET(em, 1, 0);
        break;
    case 4:
        RNO_SET(em, 1, 12);
        break;
    case 5:
        em->field_0x11d = 4;
        RNO_SET(em, 1, 0);
        break;
    }
    Pl0f_R0_Move(em);
}

static void Pl0f_R0_Move(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    if (wk->speed > 30.0f) {
        cParts* screw = em->getPartsPtr(2);

        screw->ang.z += PI / 3.0f;
        screw->ang.z = LIMIT_ANGLE(screw->ang.z);
    }
    Pl0f_R1_tbl[em->r_no[1]](em);
    if (wk->boss) {
        wk->boss_pos[wk->boss_pos_no] = wk->boss->pos;
        wk->boss_pos_no++;
        if (wk->boss_pos_no >= 10) {
            wk->boss_pos_no = 0;
        }
    }
}

/* Nobody is on board. */
static void Pl0f_R1_00(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    if (wk->flag & 2) {
        wk->flag &= ~2;
        if (wk->engine_time > 60) {
            SndCall(8, 0xB, &em->pos, 15, 0, NULL);
        } else {
            SndCall(8, 0x10, &em->pos, 15, 0, NULL);
        }
        wk->engine_time = 0;
        wk->tiller = 0;
    }
    wk->towed = 0;
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
    Pl0fRideCk(em);
}

/* He steers it. */
static void Pl0f_R1_01(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    wk->towed = 0;
    Pl0fEngine(em);
    Pl0fPointMove(em);
    ((cPlayer*)em)->checkCtrl();
    em->partsMatCalc();
    em->partsWorldCalc();
    if (wk->boss && (wk->boss->field_0x4ac & 0x10) && SQ_DIST_XZ(&wk->boss->pos, &em->pos) < 30000.0f * 30000.0f) {
        pPL->setRno(0, 15, 7, 0);
        RNO_SET(em, 1, 7);
    } else if (Pl0fHitCk(em)) {
        pPL->setRno(0, 15, 7, 0);
        RNO_SET(em, 1, 3);
    }
}

/* He is on board from the start. */
static void Pl0f_R1_02(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    cPlayer* pl = pPL;

    pl->body->initWepHand((u32)EmMotion(em, 8));
    pl->setRightHand(1);
    pl->field_0x958->setTrans(false, 0);
    pl->field_0x630 = em;
    BoatMoveFunc = PlBoatMove;
    pPL->setRno(0, 15, 2, 0);
    wk->flag |= 1;
    wk->engine_se = SndCall(8, 0x11, &em->pos, 15, 0, NULL);
    if (pSUB) {
        SetSubDamage(em, SubBoatRide);
        pSUB->r_no[2] = 2;
    }
    RNO_SET(em, 1, 1);
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* The monster pulls it. */
static void Pl0f_R1_06(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    wk->towed = 1;
    Pl0fTow(em);
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
    if (wk->boss && wk->boss->hp <= 0) {
        RNO_SET(em, 1, 1);
        wk->boss = NULL;
        wk->towed = 0;
        return;
    }
    switch (em->r_no[2]) {
    case 0:
        wk->time = 30;
        em->r_no[2]++;
    case 1:
        if (wk->boss && (wk->boss->field_0x4ac & 0x10) &&
            SQ_DIST_XZ(&wk->boss->pos, &em->pos) < 30000.0f * 30000.0f) {
            pPL->setRno(0, 15, 7, 0);
            RNO_SET(em, 1, 7);
            break;
        }
        if (wk->time) {
            wk->time--;
            break;
        }
        if (wk->boss && Pl0fHitCk(em)) {
            if (wk->speed > 200.0f || (wk->boss->field_0x4ac & 4)) {
                pPL->setRno(0, 15, 5, 0);
                cPlayer* pl = pPL;
                if (pl->field_0x634) {
                    pl->field_0x634->setLost();
                    pl->field_0x634 = NULL;
                }
                RNO_SET(em, 1, 4);
                wk->towed = 1;
            } else {
                pPL->setRno(0, 15, 7, 0);
                RNO_SET(em, 1, 7);
            }
        }
        break;
    }
}

/* It has hit something. */
static void Pl0f_R1_03(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 29), NULL, 0, 5, 0);
        SndCall(8, 0x17, &em->pos, 15, 0, NULL);
        VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            RNO_SET(em, 1, 1);
        }
        break;
    }
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
    if (wk->boss && (wk->boss->field_0x4ac & 0x10) && SQ_DIST_XZ(&wk->boss->pos, &em->pos) < 30000.0f * 30000.0f) {
        pPL->setRno(0, 15, 7, 0);
        RNO_SET(em, 1, 7);
    } else if (Pl0fHitCk(em)) {
        pPL->setRno(0, 15, 7, 0);
        RNO_SET(em, 1, 3);
    }
}

/* It turns over, and he falls into the water. */
static void Pl0f_R1_04(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    wk->flag |= 0xC;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 31), NULL, 0, 5, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 11, 0, 0x35, em, NULL);
        LifeDownSet2(em, 100, 0, 1);
        em->getPartsPtr(1)->ang.y = 0.0f;
        wk->time = 60;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            RNO_SET(em, 1, 0);
        } else if (wk->time) {
            float speed;

            wk->time--;
            speed = 300.0f;
            if (em->hp < 700) {
                speed = 350.0f;
            }
            if (em->hp < 400) {
                speed = 400.0f;
            }
            if (em->hp <= 0) {
                speed = 450.0f;
            }
            for (u32 i = 0; i < 2; i++) {
                PL0F_POINT* p = &wk->point[i];
                Vec v;

                v = p->speed;
                if (v.x != 0.0f && v.y != 0.0f && v.z != 0.0f) {
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = -1.0f;
                    PSMTXMultVecSR(em->field_0x10, &v, &v);
                }
                NORMALIZE(v);
                PSVECScale(&v, &v, speed);
                p->speed = v;
            }
        }
        break;
    }
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* He climbs into it again. */
static void Pl0f_R1_05(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 34), NULL, 0, 5, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 12, 0, 0x35, em, NULL);
        SndCall(8, 0x17, &em->pos, 15, 0, NULL);
        wk->time = 60;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            RNO_SET(em, 1, 6);
        }
        break;
    }
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* The monster has pushed it. */
static void Pl0f_R1_07(cPl0f* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 29), NULL, 0, 5, 0);
        SndCall(8, 0x17, &em->pos, 15, 0, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            RNO_SET(em, 1, 6);
        }
        break;
    }
    Pl0fTow(em);
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* It comes to the shore by itself. */
static void Pl0f_R1_08(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    cPlayer* pl = pPL;

    switch (em->r_no[2]) {
    case 0:
        pl->field_0x630 = em;
        BoatMoveFunc = PlBoatMove;
        pPL->setRno(0, 15, 13, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoat_08);
        }
        wk->time = 45;
        wk->time2 = 75;
        wk->count = 0;
        em->r_no[2]++;
    case 1:
        wk->count++;
        if (wk->count & 1) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 10, 0, 0x35, em, NULL);
        }
        if (wk->time) {
            wk->time--;
            wk->tiller |= 1;
        }
        break;
    }
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
    if (wk->time2) {
        wk->time2--;
    } else {
        cPlayer* p = pPL;

        p->field_0x4f0 = 1.47f;
        p->field_0x500.x = -500.0f;
        p->field_0x500.y = -2280.0f;
        p->field_0x500.z = -16870.0f;
        p->setRno(0, 15, 1, 0);
        RNO_SET(em, 1, 0);
        em->wk.flag &= ~1;
        SndStop(em->wk.engine_se, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoatLand);
        }
    }
}

/* He drives away from there. */
static void Pl0f_R1_09(cPl0f* em)
{
    em->wk.towed = 0;
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* The same in another room. */
static void Pl0f_R1_0A(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    cPlayer* pl = pPL;

    switch (em->r_no[2]) {
    case 0:
        pl->field_0x630 = em;
        BoatMoveFunc = PlBoatMove;
        pPL->setRno(0, 15, 15, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoat_0A);
        }
        wk->time = 65;
        wk->time2 = 95;
        wk->count = 0;
        em->r_no[2]++;
    case 1:
        wk->count++;
        if (wk->count & 1) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 10, 0, 0x35, em, NULL);
        }
        if (wk->time) {
            wk->time--;
            wk->tiller |= 1;
        }
        break;
    }
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
    if (wk->time2) {
        wk->time2--;
    } else {
        cPlayer* p = pPL;

        p->field_0x4f0 = 1.568879f;
        p->field_0x500.x = 38250.0f;
        p->field_0x500.y = -15000.0f;
        p->field_0x500.z = 52360.0f;
        p->setRno(0, 15, 1, 0);
        RNO_SET(em, 1, 0);
        em->wk.flag &= ~1;
        SndStop(em->wk.engine_se, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoatLand);
        }
    }
}

/* He drives away from there. */
static void Pl0f_R1_0B(cPl0f* em)
{
    em->wk.towed = 0;
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* The same on the other side. */
static void Pl0f_R1_0C(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    cPlayer* pl = pPL;

    switch (em->r_no[2]) {
    case 0:
        pl->field_0x630 = em;
        BoatMoveFunc = PlBoatMove;
        pPL->setRno(0, 15, 17, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoat_0C);
        }
        wk->time = 65;
        wk->time2 = 95;
        wk->count = 0;
        em->r_no[2]++;
    case 1:
        wk->count++;
        if (wk->count & 1) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 10, 0, 0x35, em, NULL);
        }
        if (wk->time) {
            wk->time--;
            wk->tiller |= 1;
        }
        break;
    }
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
    if (wk->time2) {
        wk->time2--;
    } else {
        cPlayer* p = pPL;

        p->field_0x4f0 = 1.57f;
        p->field_0x500.x = -46610.0f;
        p->field_0x500.y = -15000.0f;
        p->field_0x500.z = 39280.0f;
        p->setRno(0, 15, 1, 0);
        RNO_SET(em, 1, 0);
        em->wk.flag &= ~1;
        SndStop(em->wk.engine_se, 0);
        if (pSUB) {
            SetSubDamage(em, SubBoatLand);
        }
    }
}

/* He drives away from there. */
static void Pl0f_R1_0D(cPl0f* em)
{
    em->wk.towed = 0;
    Pl0fEngine(em);
    Pl0fPointMove(em);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* Moves its two points and sets it between them. */
static void Pl0fPointMove(cPl0f* em)
{
    static float speed_rate = 0.96f;
    PL0F_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    u32 i;
    u32 j;
    u32 n;
    PL0F_POINT* p;
    float dist;

    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, em->pos);
    for (i = 0; i < 2; i++) {
        p = &wk->point[i];
        PSMTXMultVec(mat, &p->offset, &p->pos);
        p->old_pos = p->pos;
        PSVECAdd(&p->pos, &p->speed, &p->pos);
        if (p->pull) {
            PSVECSubtract(&p->pos, &p->pull_pos, &v);
            dist = v.x * v.x + v.z * v.z;
            if (dist > p->len * p->len) {
                NORMALIZE(v);
                v.y = 0.0f;
                PSVECScale(&v, &v, p->len);
                PSVECAdd(&p->pull_pos, &v, &p->pos);
            }
        }
    }
    for (n = 0; n < 4; n++) {
        for (i = 0; i < 2; i++) {
            p = &wk->point[i];
            if (p->pull) {
                PSVECSubtract(&p->pos, &p->pull_pos, &v);
                dist = v.x * v.x + v.z * v.z;
                if (dist > p->len * p->len) {
                    NORMALIZE(v);
                    v.y = 0.0f;
                    PSVECScale(&v, &v, p->len);
                    PSVECAdd(&p->pull_pos, &v, &p->pos);
                }
            }
            for (j = 0; j < 2; j++) {
                if (i != j) {
                    PL0F_POINT* q = &wk->point[j];
                    float rate;

                    PSVECSubtract(&q->pos, &p->pos, &v);
                    dist = PSVECMag(&v);
                    rate = (p->dist[j] - dist) * 0.5f;
                    PSVECScale(&v, &v, 1.0f / dist * rate);
                    PSVECAdd(&q->pos, &v, &q->pos);
                    PSVECSubtract(&p->pos, &v, &p->pos);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        p = &wk->point[i];
        p->pull = 0;
        PSVECSubtract(&p->pos, &p->old_pos, &p->speed);
        PSVECScale(&p->speed, &p->speed, speed_rate);
    }
    Pl0fSatMove(em);
    PSVECSubtract(&wk->point[0].pos, &wk->point[1].pos, &v);
    em->ang.x = 0.0f;
    em->ang.y = Vu0Atan2f(v.x, v.z);
    RotMatrix(em->field_0x10, em->ang);
    p = &wk->point[0];
    PSVECScale(&p->offset, &v, -1.0f);
    TransMatrix(em->field_0x10, p->pos);
    PSMTXMultVec(em->field_0x10, &v, &v);
    TransMatrix(em->field_0x10, v);
    em->pos = v;
    Pl0fSpeedCalc(em);
    Pl0fEffect(em);
    Pl0fShake(em);
    if (wk->speed > 100.0f) {
        AddWaterPower(wk->point[0].pos, fRand1_1() * 0.3f);
        AddWaterPower(wk->point[1].pos, fRand1_1() * 0.3f);
    }
    cPlayer* pl = pPL;
    cParts* tiller = em->getPartsPtr(1);
    if (pPL->r_no[0] == 0 && pPL->r_no[1] == 15 && pPL->r_no[2] == 2) {
        tiller->ang.y = pl->field_0x624 * (1.0f / 255.0f) * (-PI / 6.0f);
    } else {
        tiller->ang.y *= 0.9f;
    }
}

static void Pl0fSpeedCalc(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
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

/* The spray, and the sounds of the water. */
static void Pl0fEffect(cPl0f* em)
{
    static u8 wave_count = 0;
    static u8 turn = 0;
    static u8 aim_count = 0;
    static u8 se_count = 0;
    PL0F_WORK* wk = &em->wk;

    if (pG->room_no == 0x10D || pG->room_no == 0x10E) {
        return;
    }
    if (wk->slip_abs > RAD(140.0f) && wk->speed > 30.0f && !(pG->field_0x8240[0] & 3)) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 0x1D, 0, 0x35, em, NULL);
    }
    if (wk->speed < 150.0f) {
        return;
    }
    if (wk->flag & 4) {
        return;
    }
    float ang = ABSF(wk->slip_ang);
    if (wk->slip_abs > PI / 16.0f && ang < PI * 2.0f / 3.0f) {
        if (!turn) {
            turn = 1;
            if (wk->slip_ang < 0.0f) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 3, 0, 0x35, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 4, 0, 0x35, em, NULL);
            }
            SndCall(8, 0xC, &em->pos, 15, 0, NULL);
        }
    } else {
        turn = 0;
    }
    wave_count++;
    if (wave_count & 1) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 0, 0, 0x35, em, NULL);
    }
    if (ang < PI * 2.0f / 3.0f) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 1, 0, 0x35, em, NULL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 2, 0, 0x35, em, NULL);
    }
    se_count++;
    if (se_count % 20 == 0) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 9, 0, 0x35, em, NULL);
        SndCall(8, 0x12, &em->pos, 15, 0, NULL);
    }
    if (STA_CK(STATUS_FLAG_28)) {
        if (aim_count < 5) {
            aim_count++;
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 5, 0, 0x35, em, NULL);
        }
    } else {
        if (aim_count) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 15, 8, 0, 0x35, em, NULL);
        }
        aim_count = 0;
    }
}

/* It leans to the side in a turn, rises with its speed, and rocks. */
static void Pl0fShake(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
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

static void Pl0fAddSpeed(cPl0f* em, u32 no, Vec* speed)
{
    PL0F_WORK* wk = &em->wk;

    if (no < 2) {
        PL0F_POINT* p = &wk->point[no];

        PSVECAdd(&p->speed, speed, &p->speed);
    }
}

static void Pl0fEngine(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    Vec se_pos;

    se_pos = em->pos;
    se_pos.y += 500.0f;
    if (STA_CK(STATUS_FLAG_28)) {
        if (wk->flag & 2) {
            wk->flag &= ~2;
            if (wk->engine_time > 60) {
                SndCall(8, 0xB, &se_pos, 15, 0, NULL);
            } else {
                SndCall(8, 0x10, &se_pos, 15, 0, NULL);
            }
        }
        wk->engine_time = 0;
        return;
    }
    if (wk->tiller & 0xF) {
        if (!(wk->flag & 2)) {
            wk->flag |= 2;
            SndCall(8, 0xA, &se_pos, 15, 0, NULL);
            wk->engine_time = 0;
        }
        wk->engine_time++;
    } else {
        if (wk->flag & 2) {
            wk->flag &= ~2;
            if (wk->engine_time > 60) {
                SndCall(8, 0xB, &se_pos, 15, 0, NULL);
            } else {
                SndCall(8, 0x10, &se_pos, 15, 0, NULL);
            }
        }
        wk->engine_time = 0;
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (wk->tiller & 1) {
        switch (em->field_0x11d) {
        default:
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 50.0f;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 20.0f;
            break;
        }
    }
    if (wk->tiller & 2) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -15.0f;
    }
    if (wk->tiller & 0xC) {
        if (wk->tiller & 1) {
            if (wk->tiller & 4) {
                wk->tiller_ang = -PI / 20.0f;
            }
            if (wk->tiller & 8) {
                wk->tiller_ang = PI / 20.0f;
            }
        } else {
            if (wk->boss) {
                if (wk->tiller & 4) {
                    wk->tiller_ang = -PI / 16.0f;
                }
                if (wk->tiller & 8) {
                    wk->tiller_ang = PI / 16.0f;
                }
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 50.0f;
            } else {
                if (wk->tiller & 4) {
                    wk->tiller_ang = -PI / 8.0f;
                }
                if (wk->tiller & 8) {
                    wk->tiller_ang = PI / 8.0f;
                }
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 25.0f;
            }
            if (wk->tiller & 2) {
                v.z *= -0.5f;
            }
        }
    } else {
        wk->tiller_ang = 0.0f;
    }
    PSMTXRotRad(mat, 'y', em->ang.y + wk->tiller_ang);
    PSMTXMultVecSR(mat, &v, &v);
    Pl0fAddSpeed(em, 1, &v);
    wk->tiller = 0;
}

/* The rope to the monster holds the bow. */
static void Pl0fTow(cPl0f* em)
{
    cEm* boss = em->wk.boss;
    PL0F_POINT* p = &em->wk.point[0];

    if (boss) {
        Vec v;

        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -2000.0f;
        PSMTXMultVec(boss->field_0x10, &v, &v);
        v.y = p->pos.y;
        p->pull = 1;
        p->pull_pos = v;
        if (boss->field_0x4ac & 8) {
            p->len = 500000.0f;
        } else {
            Vec v2;
            float dist;

            v2.x = 0.0f;
            v2.y = 0.0f;
            v2.z = -2000.0f;
            PSMTXMultVec(boss->field_0x10, &v2, &v2);
            dist = SQRTF((p->pos.x - v2.x) * (p->pos.x - v2.x) + (p->pos.z - v2.z) * (p->pos.z - v2.z));
            if (dist < p->len && dist > 25000.0f) {
                p->len = dist;
            } else {
                p->len = p->len * 0.97f + 750.0f;
            }
        }
    }
}

static void Pl0fCamRide(cPl0f* em, float rate)
{
    static Vec cam_pos = { -1000.0f, 1500.0f, -5000.0f };
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec pos;
    Vec target;

    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, em->pos);
    PSMTXMultVec(mat, &cam_pos, &pos);
    pPL->cCoord::matUpdate();
    pPL->partsWorldCalc();
    target = pPL->getPartsPtr(0)->world;
    boat_cam.fovy = 40.0f;
    PosToPos(&cam->target, &target, &boat_cam.target, rate);
    PosToPos(&cam->pos, &pos, &boat_cam.pos, rate);
    CAM_CALC(boat_cam);
    CamCtrl.extra = &boat_cam;
}

static void Pl0fCamLand(cPl0f* em)
{
    static Vec cam_pos = { -1000.0f, 1500.0f, -5000.0f };
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec pos;
    Vec target;

    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, em->pos);
    PSMTXMultVec(mat, &cam_pos, &pos);
    pPL->cCoord::matUpdate();
    pPL->partsWorldCalc();
    target = pPL->getPartsPtr(0)->world;
    boat_cam.fovy = 40.0f;
    PosToPos(&cam->target, &target, &boat_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &boat_cam.pos, 1.0f);
    CAM_CALC(boat_cam);
    CamCtrl.extra = &boat_cam;
}

/* The camera while the boat moves; aim: he stands and holds the spear. */
static void Pl0fCamMove(cPl0f* em, int aim)
{
    static Vec tow_pos = { -1200.0f, 1400.0f, 0.0f };
    static float tow_target_y = -500.0f;
    static float tow_min_y = 1400.0f;
    static float tow_dist = 5000.0f;
    static float aim_target_y = -1000.0f;
    static float aim_y = 1600.0f;
    static float aim_dist = 1800.0f;
    static Vec aim_pos = { -400.0f, 0.0f, 0.0f };
    static Vec move_pos = { -1000.0f, 1500.0f, -5000.0f };
    static Vec move_target = { 0.0f, 1000.0f, 5000.0f };
    static Vec stand_pos = { -500.0f, 1900.0f, -1500.0f };
    static Vec stand_target = { 0.0f, 1500.0f, 5000.0f };
    PL0F_WORK* wk = &em->wk;
    cEm* boss = wk->boss;
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec boss_pos;
    Vec pos;
    Vec target;
    Vec v;
    Vec ang;

    if (pPL->field_0x524 & 4) {
        return;
    }
    if (boss && wk->towed) {
        if (aim) {
            boss_pos = boss->pos;
            boss_pos.y = em->pos.y + 1300.0f;
            pos = aim_pos;
            PSMTXMultVec(em->field_0x10, &pos, &pos);
            PSVECSubtract(&boss_pos, &pos, &v);
            ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
            ang.y = Vu0Atan2f(v.x, v.z);
            ang.z = 0.0f;
            ang.y = Muku2(em->ang.y, ang.y, PI / 4.0f) + em->ang.y;
            RotMatrix(mat, ang);
            TransMatrix(mat, pos);
            float len = SQRTF(v.x * v.x + v.y * v.y + v.z * v.z);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = len;
            PSMTXMultVec(mat, &v, &boss_pos);
            pos.y += aim_y;
            PSVECSubtract(&pos, &boss_pos, &v);
            NORMALIZE(v);
            PSVECScale(&v, &v, aim_dist);
            PSVECAdd(&pos, &v, &v);
            if (v.y < em->pos.y + aim_y) {
                v.y = em->pos.y + aim_y;
            }
            pos = v;
            target = boss_pos;
            if (target.y < em->pos.y + aim_target_y) {
                target.y = em->pos.y + aim_target_y;
            }
            PSVECSubtract(&target, &pos, &v);
            ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
            ang.y = Vu0Atan2f(v.x, v.z);
            ang.z = 0.0f;
            if (ang.x > PI / 12.0f) {
                ang.x = PI / 12.0f;
            }
            if (ang.x < -PI / 12.0f) {
                ang.x = -PI / 12.0f;
            }
            RotMatrix(mat, ang);
            TransMatrix(mat, pos);
            len = SQRTF(v.x * v.x + v.y * v.y + v.z * v.z);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = len;
            PSMTXMultVec(mat, &v, &target);
            boat_cam.fovy = boat_cam.fovy * 0.9f + 3.0f;
        } else {
            PSMTXRotRad(mat, 'y', em->ang.y);
            TransMatrix(mat, em->pos);
            PSMTXMultVec(mat, &tow_pos, &pos);
            boss_pos = wk->boss_pos[wk->boss_pos_no];
            boss_pos.y = em->pos.y + tow_target_y;
            PSVECSubtract(&pos, &boss_pos, &v);
            NORMALIZE(v);
            PSVECScale(&v, &v, tow_dist);
            PSVECAdd(&pos, &v, &v);
            if (v.y < em->pos.y + tow_min_y) {
                v.y = em->pos.y + tow_min_y;
            }
            pos = v;
            PSVECAdd(&em->pos, &boss_pos, &v);
            PSVECScale(&v, &v, 0.5f);
            target = v;
            boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
            PSVECSubtract(&target, &pos, &v);
            ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
            ang.y = Vu0Atan2f(v.x, v.z);
            ang.z = 0.0f;
            if (ang.x > PI / 12.0f) {
                ang.x = PI / 12.0f;
            }
            if (ang.x < -PI / 12.0f) {
                ang.x = -PI / 12.0f;
            }
            RotMatrix(mat, ang);
            TransMatrix(mat, pos);
            float len = SQRTF(v.x * v.x + v.y * v.y + v.z * v.z);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = len;
            PSMTXMultVec(mat, &v, &target);
        }
        PosToPos(&cam->target, &target, &boat_cam.target, 0.1f);
        PosToPos(&cam->pos, &pos, &boat_cam.pos, 0.5f);
    } else {
        Vec dir;

        PSMTXRotRad(mat, 'y', em->ang.y);
        TransMatrix(mat, em->pos);
        if (aim) {
            PSMTXMultVec(mat, &stand_pos, &pos);
            PSMTXMultVec(mat, &stand_target, &target);
        } else {
            PSMTXMultVec(mat, &move_pos, &pos);
            PSMTXMultVec(mat, &move_target, &target);
        }
        boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
        PosToPos(&cam->target, &target, &boat_cam.target, 0.3f);
        PosToPos(&cam->pos, &pos, &boat_cam.pos, 0.5f);
        PSVECSubtract(&boat_cam.target, &boat_cam.pos, &dir);
        NORMALIZE(dir);
        PSVECScale(&dir, &dir, 1500.0f);
        PSVECAdd(&boat_cam.pos, &dir, &dir);
        EatMgr.adjust(NULL, &dir, &boat_cam.pos, 500.0f, 0x2001, 0);
    }
    CAM_CALC(boat_cam);
    CamCtrl.extra = &boat_cam;
}

/* Where the camera stands behind him while he aims, and what it looks at. */
static Vec stand_cam_pos = { -500.0f, 1850.0f, -1800.0f };
static Vec stand_cam_target = { 0.0f, -200.0f, 10000.0f };

static void PlBoatCamStandSet(cPlayer* pl)
{
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec pos;
    Vec target;

    PSMTXRotRad(mat, 'y', pl->field_0x630->ang.y);
    TransMatrix(mat, pl->pos);
    PSMTXMultVec(mat, &stand_cam_pos, &pos);
    PSMTXMultVec(mat, &stand_cam_target, &target);
    boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
    PosToPos(&cam->target, &target, &boat_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &boat_cam.pos, 1.0f);
    CAM_CALC(boat_cam);
}

static void PlBoatCamStand(cPlayer* pl)
{
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec pos;
    Vec target;

    PSMTXRotRad(mat, 'y', pl->field_0x630->ang.y);
    TransMatrix(mat, pl->pos);
    PSMTXMultVec(mat, &stand_cam_pos, &pos);
    PSMTXMultVec(mat, &stand_cam_target, &target);
    boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
    PosToPos(&cam->target, &target, &boat_cam.target, 0.1f);
    PosToPos(&cam->pos, &pos, &boat_cam.pos, 0.1f);
    CAM_CALC(boat_cam);
    CamCtrl.extra = &boat_cam;
}

/* The same when the monster is dead. */
static Vec end_cam_pos = { -300.0f, 1700.0f, -2500.0f };
static Vec end_cam_target = { 0.0f, 1600.0f, 10000.0f };

static void PlBoatCamEndSet(cPlayer* pl)
{
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec pos;
    Vec target;

    PSMTXRotRad(mat, 'y', pl->field_0x630->ang.y);
    TransMatrix(mat, pl->pos);
    PSMTXMultVec(mat, &end_cam_pos, &pos);
    PSMTXMultVec(mat, &end_cam_target, &target);
    boat_cam.fovy = 40.0f;
    PosToPos(&cam->target, &target, &boat_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &boat_cam.pos, 1.0f);
    CAM_CALC(boat_cam);
}

static void PlBoatCamEnd(cPlayer* pl)
{
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec pos;
    Vec target;

    PSMTXRotRad(mat, 'y', pl->field_0x630->ang.y);
    TransMatrix(mat, pl->pos);
    PSMTXMultVec(mat, &end_cam_pos, &pos);
    PSMTXMultVec(mat, &end_cam_target, &target);
    boat_cam.fovy = 40.0f;
    PosToPos(&cam->target, &target, &boat_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &boat_cam.pos, 1.0f);
    CAM_CALC(boat_cam);
    CamCtrl.extra = &boat_cam;
}

/* Can he get into it? */
static void Pl0fRideCk(cPl0f* em)
{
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
    switch (em->field_0x11d) {
    case 0:
    default:
        ActBtn.set((ACTION_TYPE)0x23, (SCE_PRIORITY)5, (void*)Pl0fActRide, em, 0, (ActionButton::DISP_FLAG)1,
                   ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 1:
        ActBtn.set((ACTION_TYPE)0x23, (SCE_PRIORITY)5, (void*)Pl0fActRide1, em, 0, (ActionButton::DISP_FLAG)1,
                   ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 2:
    case 3:
        ActBtn.set((ACTION_TYPE)0x23, (SCE_PRIORITY)5, (void*)Pl0fActRide2, em, 0, (ActionButton::DISP_FLAG)1,
                   ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 4:
    case 5:
        ActBtn.set((ACTION_TYPE)0x23, (SCE_PRIORITY)5, (void*)Pl0fActRide4, em, 0, (ActionButton::DISP_FLAG)1,
                   ACTION_FUNC_TYPE_CALL, NULL);
        break;
    }
}

/* Can he go ashore here? */
static void Pl0fLandCk(cPl0f* em)
{
    static Vec area_pos[] = {
        { -48000.0f, -1300.0f, 22350.0f },
        { 124900.0f, -1300.0f, 148110.0f },
        { 0.0f, 0.0f, 0.0f },
    };
    static Vec land_pos[] = {
        { -48810.0f, -1300.0f, 24780.0f },
        { 127560.0f, -1300.0f, 149100.0f },
        { 0.0f, 0.0f, 0.0f },
    };
    static float land_ang[] = { 1.4666769f, 3.0898211f, 0.0f };
    PL0F_WORK* wk = &em->wk;

    if (!STA_CK(STATUS_FLAG_2A)) {
        return;
    }
    if (pG->room_no == 0x10B || pG->room_no == 0x11B) {
        for (u32 i = 0; i < 2; i++) {
            if (SQ_DIST_XZ(&pPL->pos, &area_pos[i]) < 7000.0f * 7000.0f) {
                wk->land_ang = land_ang[i];
                wk->land_pos = land_pos[i];
                ActBtn.set((ACTION_TYPE)0x24, (SCE_PRIORITY)5, (void*)Pl0fActLand, em, 0, (ActionButton::DISP_FLAG)1,
                           ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
    }
}

static void Pl0fActRide(cPl0f* em)
{
    pPL->field_0x630 = em;
    BoatMoveFunc = PlBoatMove;
    pPL->dmg_info.time = 30;
    pPL->setRno(0, 15, 0, 0);
    RNO_SET(em, 1, 1);
    if (pSUB) {
        pSUB->dmg_info.time = 30;
        SetSubDamage(em, SubBoatRide);
    }
}

static void Pl0fActRide1(cPl0f* em)
{
    pPL->field_0x630 = em;
    BoatMoveFunc = PlBoatMove;
    pPL->setRno(0, 15, 14, 0);
    RNO_SET(em, 1, 9);
    if (pSUB) {
        SetSubDamage(em, SubBoatRide);
    }
}

static void Pl0fActRide2(cPl0f* em)
{
    pPL->field_0x630 = em;
    BoatMoveFunc = PlBoatMove;
    pPL->setRno(0, 15, 16, 0);
    RNO_SET(em, 1, 11);
    if (pSUB) {
        SetSubDamage(em, SubBoatRide);
    }
}

static void Pl0fActRide4(cPl0f* em)
{
    pPL->field_0x630 = em;
    BoatMoveFunc = PlBoatMove;
    pPL->setRno(0, 15, 18, 0);
    RNO_SET(em, 1, 13);
    if (pSUB) {
        SetSubDamage(em, SubBoatRide);
    }
}

static void Pl0fActLand(cPl0f* em)
{
    cPlayer* pl = pPL;
    PL0F_WORK* wk = &em->wk;

    pl->field_0x4f0 = wk->land_ang;
    pl->field_0x500 = wk->land_pos;
    pl->setRno(0, 15, 1, 0);
    RNO_SET(em, 1, 0);
    wk->flag &= ~1;
    SndStop(wk->engine_se, 0);
    if (pSUB) {
        SetSubDamage(em, SubBoatLand);
    }
}

/* Does he aim? */
static inline int BoatAimCk()
{
    if (STA_CK(STATUS_FLAG_28)) {
        return 1;
    }
    return 0;
}

/* Has it hit the monster or an island? */
static int Pl0fHitCk(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    PL0F_POINT* p;
    u32 i;
    u32 j;
    s8 back;

    for (i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* boss = EmMgr.fastAt(i);

        if (boss->isAlive() && boss->id == 0x2F && boss->hp > 0) {
            for (j = 0; j < 2; j++) {
                Vec hit;

                p = &wk->point[j];
                if (EmYarareContactCk(boss, &p->pos, 800.0f, &hit)) {
                    back = BoatAimCk();
                    if (boss->field_0x4ac & 4) {
                        back = 1;
                    }
                    Pl0fHitBack(em, &hit, back);
                    return 1;
                }
            }
        }
    }
    for (i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObj* obj = ObjMgr.fastAt(i);

        if (obj->isAlive() && obj->id == 0x1C) {
            float size = obj->sca.x * 1800.0f;

            for (j = 0; j < 2; j++) {
                p = &wk->point[j];
                if (SQ_DIST_XZ(&p->pos, &obj->pos) < size * size) {
                    ((cObj1c*)obj)->setCrash();
                    back = BoatAimCk();
                    Pl0fHitBack(em, &obj->pos, back);
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* It is thrown away from pos, or straight back. */
static void Pl0fHitBack(cPl0f* em, Vec* pos, int back)
{
    PL0F_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;

    if (back) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -1.0f;
        PSMTXRotRad(mat, 'y', em->ang.y);
        PSMTXMultVecSR(mat, &v, &v);
        PSVECScale(&v, &v, 300.0f);
    } else {
        PSVECSubtract(&em->pos, pos, &v);
        v.y = 0.0f;
        if (v.x == 0.0f && v.z == 0.0f) {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -1.0f;
            PSMTXMultVecSR(em->field_0x10, &v, &v);
        }
        NORMALIZE(v);
        PSVECScale(&v, &v, 300.0f);
    }
    for (u32 i = 0; i < 2; i++) {
        PL0F_POINT* p = &wk->point[i];

        p->speed = v;
    }
}

/* It does not go through the shore. */
static void Pl0fSatMove(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    PL0F_POINT* p;

    if (em->field_0x11d == 1) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if (em->field_0x11d == 3) {
        return;
    }
    if (em->field_0x11d == 4) {
        return;
    }
    if (em->field_0x11d == 5) {
        return;
    }
    for (u32 i = 0; i < 2; i++) {
        Vec hit;
        Vec pos;
        Vec v;

        p = &wk->point[i];
        hit.x = 0.0f;
        hit.y = 0.0f;
        hit.z = 0.0f;
        pos = p->pos;
        SatMgr.adjust(&hit, &p->old_pos, &pos, 300.0f, 0x2081, 0);
        if (hit.x == 0.0f && hit.y == 0.0f && hit.z == 0.0f) {
            continue;
        }
        PSVECSubtract(&pos, &p->pos, &v);
        v.y = 0.0f;
        if (v.x == 0.0f && v.z == 0.0f) {
            continue;
        }
        float len = SQRTF(v.x * v.x + v.z * v.z) * 1.2f;
        NORMALIZE(v);
        PSVECScale(&v, &v, len);
        for (u32 j = 0; j < 2; j++) {
            p = &wk->point[j];
            PSVECAdd(&p->pos, &v, &p->pos);
            p->speed = v;
        }
        return;
    }
}

/* Moves the player while he has to do with the boat, by r_no[2]. */
static void PlBoatMove(cPlayer* pl)
{
    static PlBoatFunc move_tbl[] = {
        PlBoat_00, PlBoat_01, PlBoat_02, PlBoat_03, PlBoat_04, PlBoat_05, PlBoat_06, PlBoat_07, PlBoat_08, PlBoat_09,
        PlBoat_0A, PlBoat_0B, PlBoat_0C, PlBoat_0D, PlBoat_0E, PlBoat_0F, PlBoat_10, PlBoat_11, PlBoat_12,
    };

    if (pl->field_0x630) {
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
        PlBoatArrow(pl);
        pl->field_0x480 = pl->field_0x484;
    }
}

/* He gets in. */
static void PlBoat_00(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    Vec v;

    switch (pl->r_no[3]) {
    case 0:
        v.x = 1500.0f;
        v.y = 500.0f;
        v.z = 100.0f;
        PSMTXMultVec(boat->field_0x10, &v, &v);
        pl->pos.x = v.x;
        pl->pos.z = v.z;
        pl->field_0x4f0 = v.y - pl->pos.y;
        pl->field_0x4d0 = 20;
        pl->field_0x4ec = 1;
        pl->ang.y = boat->ang.y - PI_1_2;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 41), NULL, 0, 5, 0);
        pl->field_0x638 = 0.0f;
        pl->field_0x624 = 0.0f;
        pl->body->initWepHand((u32)EmMotion(pl, 8));
        pl->setRightHand(1);
        pl->setLeftHand(0);
        pl->field_0x958->setTrans(false, 0);
        pl->r_no[3]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            float down = pl->field_0x4f0 * 0.1f;

            pl->pos.y += down;
            pl->field_0x4f0 -= down;
        }
        if (FRAME_CK(pl->motion, 26.0f)) {
            SndCall(8, 4, &pl->pos, boat->id, 0, NULL);
        }
        if (FRAME_CK(pl->motion, 28.0f)) {
            SndCall(8, 5, &pl->pos, boat->id, 0, NULL);
        }
        if (MotionMove(pl, NULL)) {
            PL0F_WORK* wk = &boat->wk;

            wk->flag |= 1;
            v = boat->pos;
            v.y += 500.0f;
            wk->engine_se = SndCall(8, 0x11, &v, 15, 0, NULL);
            pPL->setRno(0, 15, 2, 0);
        }
        break;
    }
    if (pl->field_0x4ec) {
        pl->field_0x4ec--;
        Pl0fCamRide(boat, 1.0f);
    } else {
        Pl0fCamRide(boat, 0.05f);
    }
}

/* He goes ashore. */
static void PlBoat_01(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);

    switch (pl->r_no[3]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 42), NULL, 0, 5, 0);
        pl->pos = pl->field_0x500;
        pl->ang.y = pl->field_0x4f0;
        boat->setPos(&pl->pos, pl->ang.y);
        pl->field_0x624 = 0.0f;
        if (pSUB) {
            SubBoatPosSet((cSubChar*)pSUB, boat);
            pSUB->partsMatCalc();
            pSUB->partsWorldCalc();
        }
        pl->field_0x4f0 = 100.0f;
        pl->field_0x4d0 = 20;
        pl->r_no[3]++;
    case 1:
        Pl0fCamLand(boat);
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            float up = pl->field_0x4f0 * 0.1f;

            pl->pos.y += up;
            pl->field_0x4f0 -= up;
        }
        if (FRAME_CK(pl->motion, 31.0f)) {
            SndCall(5, 2, &pl->pos, pl->id, 0, NULL);
        }
        if (FRAME_CK(pl->motion, 46.0f)) {
            SndCall(5, 3, &pl->pos, pl->id, 0, NULL);
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            cPlayer* p = pPL;
            p->field_0x958->field_0x34->setMotion(p);
            p->field_0x958->setTrans(true, 0);
        } else {
            SubScreenWait(5);
        }
        break;
    }
}

/* He sits and steers. */
static void PlBoat_02(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    cEm* boss = BoatBoss(boat);

    switch (pl->r_no[3]) {
    case 0:
        pl->field_0x621 = 10;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        if (pl->field_0x634) {
            pl->field_0x634->setLost();
            pl->field_0x634 = NULL;
        }
        pl->r_no[3]++;
    case 1:
        PlBoatMotionSet(pl, EmMotion(pl, 9), EmMotion(pl, 11), EmMotion(pl, 10), NULL, NULL, NULL);
        if (Key.on & 0xC) {
            if (Key.on & 8) {
                pl->field_0x624 += 31.875f;
                if (pl->field_0x624 > 255.0f) {
                    pl->field_0x624 = 255.0f;
                }
            }
            if (Key.on & 4) {
                pl->field_0x624 -= 31.875f;
                if (pl->field_0x624 < -255.0f) {
                    pl->field_0x624 = -255.0f;
                }
            }
        } else {
            pl->field_0x624 *= 0.9f;
        }
        pl->field_0x638 *= 0.9f;
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        if (Key.on & 0x10) {
            pPL->setRno(0, 15, 3, 0);
        }
        break;
    }
    if (pl->field_0x630) {
        PL_BOAT(pl)->setTiller();
    }
    if (pl->field_0x630) {
        Pl0fCamMove(PL_BOAT(pl), 0);
    }
    if (boss && (boss->field_0x4ac & 0x20)) {
        pPL->setRno(0, 15, 10, 0);
    } else if (boss == NULL) {
        Pl0fLandCk(boat);
    }
}

/* Aims up and down with the stick or the keys. */
static inline void PlBoatAimY(cPlayer* pl)
{
    float add;

    if (Key.stick_y < -15 || Key.stick_y > 15) {
        if (pSys->field_0x00 & 0x80000000) {
            add = -Key.stick_y / 72.0f * 31.875f;
        } else {
            add = Key.stick_y / 72.0f * 31.875f;
        }
    } else if (Key.on & 3) {
        if (Key.on & 1) {
            add = (pSys->field_0x00 & 0x80000000) ? -31.875f : 31.875f;
        } else {
            add = (pSys->field_0x00 & 0x80000000) ? 31.875f : -31.875f;
        }
    } else {
        return;
    }
    pl->field_0x624 += add;
    if (pl->field_0x624 > 255.0f) {
        pl->field_0x624 = 255.0f;
    }
    if (pl->field_0x624 < -255.0f) {
        pl->field_0x624 = -255.0f;
    }
}

/* The same to the sides; behind the limit the boat turns. */
static inline void PlBoatAimX(cPlayer* pl, cPl0f* boat)
{
    float add;

    if (Key.stick_x < -15 || Key.stick_x > 15) {
        add = Key.stick_x / -72.0f * (PI / 64.0f);
    } else if (Key.on & 0xC) {
        add = PI / 64.0f;
        if (Key.on & 4) {
            add = -PI / 64.0f;
        }
    } else {
        return;
    }
    pl->field_0x638 += add;
    if (pl->field_0x638 > PI / 8.0f) {
        pl->field_0x638 = PI / 8.0f;
        boat->ang.y += add;
    }
    if (pl->field_0x638 < -PI / 8.0f) {
        pl->field_0x638 = -PI / 8.0f;
        boat->ang.y += add;
    }
}

/* He stands and aims with a spear. */
static void PlBoat_03(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    cEm* boss = BoatBoss(boat);

    switch (pl->r_no[3]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 12), NULL, 10, 1, 0);
        pl->field_0x621 = 10;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->field_0x4dc = 15;
        pl->r_no[3]++;
    case 1:
        PlBoatPosSet(pl);
        if (FRAME_CK(pl->motion, 7.0f)) {
            PlBoatSpearSet(pl);
        }
        if (MotionMove(pl, NULL)) {
            pl->r_no[3]++;
            break;
        }
        if (!(Key.on & 0x10)) {
            if (pl->field_0x634) {
                pl->field_0x634->setLost();
                pl->field_0x634 = NULL;
            }
            pl->field_0x624 = 0.0f;
            pPL->setRno(0, 15, 2, 0);
            break;
        }
        if (boss && (boss->field_0x4ac & 0x20)) {
            if (pl->field_0x634) {
                pl->field_0x634->setLost();
                pl->field_0x634 = NULL;
            }
            pl->field_0x624 = 0.0f;
            pPL->setRno(0, 15, 2, 0);
        }
        break;
    case 2:
        pl->field_0x621 = 10;
        pl->field_0x620 = 0;
        PlBoatSpearSet(pl);
        pl->r_no[3]++;
    case 3:
        PlBoatMotionSet(pl, EmMotion(pl, 14), EmMotion(pl, 15), EmMotion(pl, 13), NULL, NULL, NULL);
        PlBoatAimY(pl);
        PlBoatAimX(pl, boat);
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        PlBoatSight(pl);
        if ((boss && (boss->field_0x4ac & 0x20)) || !(Key.on & 0x10)) {
            pl->r_no[3]++;
        } else if (Key.trg & 0x80) {
            pPL->setRno(0, 15, 4, 0);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 19), NULL, 10, 1, 0);
        pl->field_0x4dc = 99999;
        pl->r_no[3]++;
    case 5:
        PlBoatPosSet(pl);
        if (FRAME_CK(pl->motion, 14.0f)) {
            if (pl->field_0x634) {
                pl->field_0x634->setLost();
                pl->field_0x634 = NULL;
            }
        }
        if (MotionMove(pl, NULL)) {
            pl->field_0x624 = 0.0f;
            pPL->setRno(0, 15, 2, 0);
        }
        break;
    }
    if (pl->field_0x630) {
        if (pl->field_0x4dc) {
            pl->field_0x4dc--;
            Pl0fCamMove(PL_BOAT(pl), 0);
        } else {
            STA_ON(STATUS_FLAG_28);
            Pl0fCamMove(PL_BOAT(pl), 1);
        }
    }
}

/* He throws it. */
static void PlBoat_04(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0:
        pl->field_0x621 = 10;
        pl->field_0x620 = 0;
        pl->field_0x4d0 = 0;
        pl->r_no[3]++;
    case 1:
        PlBoatMotionSet(pl, EmMotion(pl, 17), EmMotion(pl, 18), EmMotion(pl, 16), NULL, NULL, NULL);
        PlBoatPosSet(pl);
        if (MotionMove(pl, NULL)) {
            pPL->setRno(0, 15, 3, 2);
        } else {
            if (FRAME_CK(pl->motion, 12.0f)) {
                PlBoatSpearThrow(pl);
            }
            if (FRAME_CK(pl->motion, 46.0f)) {
                PlBoatSpearSet(pl);
            }
            pl->field_0x4d0++;
            if (pl->field_0x4d0 > 20 && !(Key.on & 0x10)) {
                if (pl->field_0x4d0 > 30 && pl->field_0x4d0 < 50) {
                    pl->field_0x624 = 0.0f;
                    pPL->setRno(0, 15, 2, 0);
                } else {
                    pPL->setRno(0, 15, 3, 4);
                }
            }
        }
        break;
    }
    STA_ON(STATUS_FLAG_28);
    if (pl->field_0x630) {
        Pl0fCamMove(PL_BOAT(pl), 1);
    }
}

/* The monster comes with its mouth open: he has to throw. */
static void PlBoat_0A(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    cEm* boss = BoatBoss(boat);

    switch (pl->r_no[3]) {
    case 0:
        PlBoatStandPosSet(pl);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 39), NULL, 10, 1, 0);
        pl->field_0x621 = 10;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->field_0x4dc = 15;
        PlBoatCamStandSet(pl);
        pl->r_no[3]++;
    case 1:
        PlBoatPosSet(pl);
        if (FRAME_CK(pl->motion, 90.0f)) {
            PlBoatSpearSet(pl);
        }
        if (MotionMove(pl, NULL)) {
            pl->r_no[3]++;
        }
        break;
    case 2:
        pl->field_0x621 = 10;
        pl->field_0x620 = 0;
        PlBoatSpearSet(pl);
        pl->r_no[3]++;
    case 3:
        ActBtn.set((ACTION_TYPE)0x17, (SCE_PRIORITY)5, NULL, NULL, 0, (ActionButton::DISP_FLAG)1,
                   ACTION_FUNC_TYPE_CALL, NULL);
        PlBoatMotionSet(pl, EmMotion(pl, 14), EmMotion(pl, 15), EmMotion(pl, 13), NULL, NULL, NULL);
        PlBoatAimY(pl);
        PlBoatAimX(pl, boat);
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        PlBoatSight(pl);
        if (boss && !(boss->field_0x4ac & 0x20)) {
            pl->r_no[3]++;
        } else if (Key.trg & 0x80) {
            pPL->setRno(0, 15, 11, 0);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 19), NULL, 10, 1, 0);
        pl->field_0x4dc = 99999;
        pl->r_no[3]++;
    case 5:
        PlBoatPosSet(pl);
        if (FRAME_CK(pl->motion, 14.0f)) {
            if (pl->field_0x634) {
                pl->field_0x634->setLost();
                pl->field_0x634 = NULL;
            }
        }
        if (MotionMove(pl, NULL)) {
            pPL->setRno(0, 15, 2, 0);
        }
        break;
    }
    if (pl->field_0x630) {
        if (pl->field_0x4dc) {
            pl->field_0x4dc--;
            Pl0fCamMove(PL_BOAT(pl), 0);
        } else {
            STA_ON(STATUS_FLAG_28);
            PlBoatCamStand(pl);
        }
    }
}

static void PlBoat_0B(cPlayer* pl)
{
    ActBtn.set((ACTION_TYPE)0x17, (SCE_PRIORITY)5, NULL, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL,
               NULL);
    switch (pl->r_no[3]) {
    case 0:
        pl->field_0x621 = 10;
        pl->field_0x620 = 0;
        pl->field_0x4d0 = 0;
        pl->r_no[3]++;
    case 1:
        PlBoatMotionSet(pl, EmMotion(pl, 17), EmMotion(pl, 18), EmMotion(pl, 16), NULL, NULL, NULL);
        PlBoatPosSet(pl);
        if (MotionMove(pl, NULL)) {
            pPL->setRno(0, 15, 10, 2);
        } else {
            if (FRAME_CK(pl->motion, 12.0f)) {
                PlBoatSpearThrow(pl);
            }
            if (FRAME_CK(pl->motion, 46.0f)) {
                PlBoatSpearSet(pl);
            }
        }
        break;
    }
    STA_ON(STATUS_FLAG_28);
    PlBoatCamStand(pl);
}

/* The monster is dead: he sees it go down. */
static void PlBoat_0C(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0:
        PlBoatEndPosSet(pl);
        PlBoatSpearSet(pl);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 14), NULL, 0, 1, 0);
        PlBoatCamEndSet(pl);
        pl->field_0x4d0 = 300;
        pl->r_no[3]++;
    case 1:
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            pl->r_no[3]++;
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 19), NULL, 10, 1, 0);
        pl->field_0x4dc = 99999;
        pl->r_no[3]++;
    case 3:
        PlBoatPosSet(pl);
        if (FRAME_CK(pl->motion, 14.0f)) {
            if (pl->field_0x634) {
                pl->field_0x634->setLost();
                pl->field_0x634 = NULL;
            }
        }
        if (MotionMove(pl, NULL)) {
            pPL->setRno(0, 15, 2, 0);
        }
        break;
    }
    PlBoatCamEnd(pl);
}

/* The boat has hit something. */
static void PlBoat_07(cPlayer* pl)
{
    switch (pl->r_no[3]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 30), NULL, 10, 1, 0);
        pl->field_0x621 = 10;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        if (pl->field_0x634) {
            pl->field_0x634->setLost();
            pl->field_0x634 = NULL;
        }
        pl->r_no[3]++;
    case 1:
        PlBoatPosSet(pl);
        if (MotionMove(pl, NULL)) {
            pPL->setRno(0, 15, 2, 0);
        }
        break;
    }
    if (pl->field_0x630) {
        Pl0fCamMove(PL_BOAT(pl), 0);
    }
}

/* He falls into the water. */
static void PlBoat_05(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    Vec v;

    STA_ON(STATUS_FLAG_29);
    switch (pl->r_no[3]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 32), NULL, 3, 1, 0);
        pl->ang.x = 0.0f;
        pl->ang.z = 0.0f;
        pl->field_0x624 = 0.0f;
        LifeDownSet2(pl, 500, 0, 1);
        VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        if (pl->field_0x634) {
            pl->field_0x634->setLost();
            pl->field_0x634 = NULL;
        }
        pl->field_0x4d0 = 65;
        pl->field_0x4d4 = 23;
        pl->field_0x4dc = 0;
        pl->field_0x4f0 = pl->ang.y;
        pPL->endCamera();
        PlFallCamSet(pl);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 15, 0x15, 0, 0x35, boat, NULL);
        pl->field_0x4d8 = 26;
        pl->setRightHand(0);
        SndCall(8, 0x16, &pl->pos, 15, 0, NULL);
        if (pG->pl_life <= 0) {
            PlSetDamageSe(13);
        } else {
            PlSetDamageSe(0);
        }
        pl->r_no[3]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            pl->ang.y += Muku(&pl->pos, &pl->field_0x630->pos, pl->ang.y, PI / 32.0f);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        if (pl->field_0x4d4) {
            pl->field_0x4d4--;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            PSMTXMultVec(pl->field_0x630->field_0x10, &v, &pl->pos);
            if (pl->field_0x4d4 == 0) {
                pl->pos.y += 150.0f;
            }
        }
        if (pl->field_0x4d8) {
            pl->field_0x4d8--;
            if (pl->field_0x4d8 == 0) {
                EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 15, 0x14, 0, 0x35, pl, NULL);
                SndCall(8, 2, &pl->pos, 15, 0, NULL);
                SndStrVolSet(0, 5, 70, 1);
            }
        }
        if (FRAME_CK(pl->motion, 123.0f)) {
            SndCall(8, 3, &pl->pos, 15, 0, NULL);
            SndStrVolReset(0, 5, 1);
        }
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                pPL->setRno(0, 15, 6, 0);
            }
        }
        break;
    }
    PlFallCam(pl);
}

/* He swims back to the boat, faster with the button. */
static void PlBoat_06(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    int first = 0;
    Vec v;
    float height;

    if (boat) {
        PL0F_WORK* wk = &boat->wk;

        if (wk->fell == 0) {
            wk->fell = 1;
            first = 1;
        }
    }
    STA_ON(STATUS_FLAG_29);
    switch (pl->r_no[3]) {
    case 0:
        pl->ang.x = 0.0f;
        pl->ang.z = 0.0f;
        PlSwimStartSet(pl);
        EffectDelete(0x34, pl);
        STA_OFF(STATUS_FLAG_2B);
        pl->field_0x4d0 = 0;
        pl->field_0x4d4 = 1;
        pl->field_0x4d8 = 4;
        pl->field_0x4e0 = 0;
        pl->field_0x4e4 = 15;
        if ((Rnd() & 1) || first) {
            PlSwimCamSet(pl);
            pl->field_0x4dc = 0;
        } else {
            PlSwimCamFarSet(pl);
            pl->field_0x4dc = 90;
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 15, 14, 0, 0x34, pl, NULL);
            STA_ON(STATUS_FLAG_2B);
        }
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 20), EmMotion(pl, 21), 5, 5, 0);
        pl->field_0x500.x = 0.0f;
        pl->field_0x500.y = 0.0f;
        pl->field_0x500.z = 50.0f;
        pl->ang.y += Muku(&pl->pos, &pl->field_0x630->pos, pl->ang.y, PI);
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        pl->r_no[3]++;
    case 1: {
        int level = pl->field_0x4d0 / 20;

        if (level >= 8) {
            level = 7;
        }
        if (level != pl->field_0x4d4) {
            void* seq;
            float rate;
            u32 num;
            u32 frame;

            pl->field_0x4d4 = level;
            switch (level) {
            case 0:
            default:
                seq = EmMotion(pl, 21);
                pl->field_0x500.z = 50.0f;
                break;
            case 1:
                seq = EmMotion(pl, 22);
                pl->field_0x500.z = 62.5f;
                break;
            case 2:
                seq = EmMotion(pl, 23);
                pl->field_0x500.z = 75.0f;
                break;
            case 3:
                seq = EmMotion(pl, 24);
                pl->field_0x500.z = 87.5f;
                break;
            case 4:
                seq = EmMotion(pl, 25);
                pl->field_0x500.z = 100.0f;
                break;
            case 5:
                seq = EmMotion(pl, 26);
                pl->field_0x500.z = 120.5f;
                break;
            case 6:
                seq = EmMotion(pl, 27);
                pl->field_0x500.z = 140.0f;
                break;
            case 7:
                seq = EmMotion(pl, 28);
                pl->field_0x500.z = 170.0f;
                break;
            }
            rate = pl->motion.field_0xd4 / (float)pl->motion.field_0xdc;
            num = *(u16*)seq;
            frame = (u32)((float)num * rate) + 1;
            if (frame >= num) {
                frame = 0;
            }
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 20), seq, pl->motion.hokan_count, 5, frame);
        }
        if (pl->motion.field_0xcc & 0x40) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 15, 0x11, 0, 0x35, boat, NULL);
            SndCall(8, 0x1A, &pl->pos, 15, 0, NULL);
        }
        if (pl->motion.field_0xcc & 0x80) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 15, 0x12, 0, 0x35, boat, NULL);
            SndCall(8, 0x19, &pl->pos, 15, 0, NULL);
        }
        if (pl->field_0x4d8) {
            pl->field_0x4d8--;
        } else {
            pl->field_0x4d8 = 3;
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 15, 0x10, 0, 0x35, boat, NULL);
        }
        int wait = 8;

        if (pG->rank <= 3) {
            wait = 12;
        }
        if (pG->rank >= 7) {
            wait = 4;
        }
        pl->field_0x4e0++;
        if (pl->field_0x4e0 > wait) {
            pl->field_0x4e0 = wait;
            if (pl->field_0x4d0) {
                pl->field_0x4d0--;
            }
        }
        if (Key.trg & 0x10000000000) {
            if (pG->pl_life < 2) {
                pl->field_0x4d0 += pl->field_0x4e0 - pl->field_0x4e0 / 2;
            } else {
                pl->field_0x4d0 += pl->field_0x4e0;
            }
            pl->field_0x4e0 = 0;
            if (pl->field_0x4d0 >= 160) {
                pl->field_0x4d0 = 159;
            }
        }
        PSMTXMultVecSR(pl->field_0x10, &pl->field_0x500, &v);
        PSVECAdd(&pl->pos, &v, &pl->pos);
        MotionMove(pl, NULL);
        break;
    }
    }
    if (GetWaterHeight(pl->pos, &height)) {
        pl->pos.y = height - 100.0f;
    }
    if (pl->field_0x4e4) {
        pl->field_0x4e4--;
    } else if (pl->field_0x630->pl_dist < 1800.0f * 1800.0f) {
        pPL->setRno(0, 15, 8, 0);
        RNO_SET(pl->field_0x630, 1, 5);
    }
    if (pl->field_0x4dc) {
        pl->field_0x4dc--;
        if (pl->field_0x4dc == 0) {
            PlSwimCamSet(pl);
            EffectDelete(0x34, pl);
            STA_OFF(STATUS_FLAG_2B);
        }
    }
    if (pl->field_0x4dc) {
        PlSwimCamFar(pl);
    } else {
        PlSwimCam(pl);
    }
    ActBtn.set((ACTION_TYPE)0x11, (SCE_PRIORITY)5, NULL, NULL, 0, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL,
               NULL);
}

/* He climbs into the boat. */
static void PlBoat_08(cPlayer* pl)
{
    static Vec boat_pos_old;
    static float boat_ang_old;
    cPl0f* boat = PL_BOAT(pl);
    Mtx mat;
    Vec v;

    switch (pl->r_no[3]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 33), NULL, 15, 5, 0);
        pl->field_0x638 = 0.0f;
        pl->field_0x624 = 0.0f;
        PSMTXRotRad(mat, 'y', boat->ang.y);
        TransMatrix(mat, boat->pos);
        v.x = 1604.49f;
        v.y = 0.0f;
        v.z = -50.0f;
        PSMTXMultVec(mat, &v, &v);
        PSVECSubtract(&v, &pl->pos, &pl->field_0x500);
        pl->ang.y = pl->field_0x630->ang.y - PI_1_2;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 15, 0x16, 0, 0x35, boat, NULL);
        boat_pos_old = boat->pos;
        boat_ang_old = boat->ang.y;
        pl->r_no[3]++;
    case 1:
        PSVECScale(&pl->field_0x500, &v, 0.3f);
        PSVECAdd(&pl->pos, &v, &pl->pos);
        PSVECSubtract(&pl->field_0x500, &v, &pl->field_0x500);
        PSVECSubtract(&boat->pos, &boat_pos_old, &v);
        boat_pos_old = boat->pos;
        PSVECAdd(&pl->pos, &v, &pl->pos);
        pl->ang.y += Muku2(boat_ang_old, boat->ang.y, PI);
        boat_ang_old = boat->ang.y;
        if (MotionMove(pl, NULL)) {
            pl->body->initWepHand((u32)EmMotion(pl, 8));
            pl->setRightHand(1);
            pl->field_0x958->setTrans(false, 0);
            pPL->setRno(0, 15, 2, 0);
        }
        break;
    }
    PlSwimCam(pl);
}

/* The monster has him in its mouth. */
static void PlBoat_09(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    cEm* boss = BoatBoss(boat);

    switch (pl->r_no[3]) {
    case 0: {
        int far;

        MotionSetCore(pl, &pl->motion, EmMotion(pl, 40), NULL, 0, 5, 0);
        far = 0;
        if (boss && (boss->field_0x4ac & 0x80)) {
            far = Rnd() & 1;
        }
        if (far) {
            PlEatenCamSet(pl);
            pl->field_0x4d0 = 1;
            pl->field_0x4d4 = 60;
            if (boss) {
                EM2F_WORK* wk = &((cEm2f*)boss)->wk;

                EffectEspDelete(0, wk->eff_kind, boss, NULL);
                EffectEspgenDelete(0, wk->eff_kind, boss);
                EffectEfmDelete(0, wk->eff_kind, boss);
                EstSet(boss, 0xFFFFFFFF, NULL, NULL, 0x27, 10, 0, 0, boss, NULL);
            }
        } else {
            pl->field_0x4d0 = 0;
            pl->field_0x4d4 = 1;
        }
        VibSetData(DataAdr(pG->field_0x50, 7), 13, 1);
        pl->r_no[3]++;
    }
    case 1:
        if (boss) {
            pl->pos.x = 0.0f;
            pl->pos.y = -300.0f;
            pl->pos.z = 700.0f;
            pl->ang.x = PI_1_2;
            pl->ang.y = 0.0f;
            pl->ang.z = 0.0f;
            RotMatrix(pl->field_0x10, pl->ang);
            TransMatrix(pl->field_0x10, pl->pos);
            ScaleMatrix(pl->field_0x10, pl->sca);
            PSMTXConcat(boss->getPartsPtr(8)->field_0x10, pl->field_0x10, pl->field_0x10);
            pl->motion.state |= 0x40000000;
        }
        MotionMove(pl, NULL);
        if (pl->field_0x4d4) {
            pl->field_0x4d4--;
            if (pl->field_0x4d4 == 0) {
                pG->pl_life = 0;
            }
        }
        break;
    }
    if (pl->field_0x4d0) {
        PlEatenCam(pl);
    } else {
        PlSwimCam(pl);
    }
}

/* He comes to the shore. */
static void PlBoat_0D(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);

    switch (pl->r_no[3]) {
    case 0:
        pl->body->initWepHand((u32)EmMotion(pl, 8));
        pl->setRightHand(1);
        pl->field_0x958->setTrans(false, 0);
        pl->field_0x4ec = 1;
        pl->field_0x621 = 0;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->r_no[3]++;
    case 1:
        PlBoatMotionSet(pl, EmMotion(pl, 9), EmMotion(pl, 11), EmMotion(pl, 10), NULL, NULL, NULL);
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        break;
    }
    if (pl->field_0x4ec) {
        pl->field_0x4ec--;
        Pl0fCamRide(boat, 1.0f);
    } else {
        Pl0fCamRide(boat, 0.3f);
    }
}

/* He gets in there and drives away. */
static void PlBoat_0E(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    Vec v;

    switch (pl->r_no[3]) {
    case 0:
        v.x = 1500.0f;
        v.y = 500.0f;
        v.z = 100.0f;
        PSMTXMultVec(boat->field_0x10, &v, &v);
        pl->pos.x = v.x;
        pl->pos.z = v.z;
        pl->field_0x4f0 = v.y - pl->pos.y;
        pl->field_0x4d0 = 20;
        pl->field_0x4ec = 1;
        pl->ang.y = boat->ang.y - PI_1_2;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 41), NULL, 0, 5, 0);
        pl->field_0x638 = 0.0f;
        pl->field_0x624 = 0.0f;
        pl->body->initWepHand((u32)EmMotion(pl, 8));
        pl->setRightHand(1);
        pl->field_0x958->setTrans(false, 0);
        pl->r_no[3]++;
    case 1:
        if (pl->field_0x4ec) {
            pl->field_0x4ec--;
            Pl0fCamRide(boat, 1.0f);
        } else {
            Pl0fCamRide(boat, 0.05f);
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            float down = pl->field_0x4f0 * 0.1f;

            pl->pos.y += down;
            pl->field_0x4f0 -= down;
        }
        if (FRAME_CK(pl->motion, 26.0f)) {
            SndCall(8, 4, &pl->pos, boat->id, 0, NULL);
        }
        if (FRAME_CK(pl->motion, 28.0f)) {
            SndCall(8, 5, &pl->pos, boat->id, 0, NULL);
        }
        if (MotionMove(pl, NULL)) {
            PL0F_WORK* wk = &boat->wk;

            wk->flag |= 1;
            v = boat->pos;
            v.y += 500.0f;
            wk->engine_se = SndCall(8, 0x11, &v, 15, 0, NULL);
            pl->r_no[3]++;
        }
        break;
    case 2:
        pl->field_0x621 = 0;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->pos.x = 30.0f;
        pl->pos.y = -2490.0f;
        pl->pos.z = -14520.0f;
        pl->ang.y = -0.05043f;
        boat->setPos(&pl->pos, pl->ang.y);
        EffectDelete(0x35, boat);
        pl->field_0x4d0 = 0;
        pl->r_no[3]++;
    case 3:
        pl->field_0x4d0++;
        if (pl->field_0x4d0 & 1) {
            EstSet(boat, 0xFFFFFFFF, NULL, NULL, 1, 10, 0, 0x35, boat, NULL);
        }
        if (pl->field_0x4d0 % 20 == 0) {
            Vec se_pos;

            se_pos = pl->pos;
            se_pos.y += 500.0f;
            SndCall(8, 0x12, &se_pos, 15, 0, NULL);
        }
        boat->setTillerFront();
        Pl0fCamRide(boat, 1.0f);
        PlBoatMotionSet(pl, EmMotion(pl, 9), EmMotion(pl, 11), EmMotion(pl, 10), NULL, NULL, NULL);
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        break;
    }
}

/* The same in another room. */
static void PlBoat_0F(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);

    switch (pl->r_no[3]) {
    case 0:
        pl->body->initWepHand((u32)EmMotion(pl, 8));
        pl->setRightHand(1);
        pl->field_0x958->setTrans(false, 0);
        pl->field_0x4ec = 1;
        pl->field_0x621 = 0;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->r_no[3]++;
    case 1:
        PlBoatMotionSet(pl, EmMotion(pl, 9), EmMotion(pl, 11), EmMotion(pl, 10), NULL, NULL, NULL);
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        break;
    }
    if (pl->field_0x4ec) {
        pl->field_0x4ec--;
        Pl0fCamRide(boat, 1.0f);
    } else {
        Pl0fCamRide(boat, 0.3f);
    }
}

/* He gets in there and drives away. */
static void PlBoat_10(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    Vec v;

    switch (pl->r_no[3]) {
    case 0:
        v.x = 1500.0f;
        v.y = 500.0f;
        v.z = 100.0f;
        PSMTXMultVec(boat->field_0x10, &v, &v);
        pl->pos.x = v.x;
        pl->pos.z = v.z;
        pl->field_0x4f0 = v.y - pl->pos.y;
        pl->field_0x4d0 = 20;
        pl->field_0x4ec = 1;
        pl->ang.y = boat->ang.y - PI_1_2;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 41), NULL, 0, 5, 0);
        pl->field_0x638 = 0.0f;
        pl->field_0x624 = 0.0f;
        pl->body->initWepHand((u32)EmMotion(pl, 8));
        pl->setRightHand(1);
        pl->field_0x958->setTrans(false, 0);
        pl->r_no[3]++;
    case 1:
        if (pl->field_0x4ec) {
            pl->field_0x4ec--;
            Pl0fCamRide(boat, 1.0f);
        } else {
            Pl0fCamRide(boat, 0.05f);
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            float down = pl->field_0x4f0 * 0.1f;

            pl->pos.y += down;
            pl->field_0x4f0 -= down;
        }
        if (FRAME_CK(pl->motion, 26.0f)) {
            SndCall(8, 4, &pl->pos, boat->id, 0, NULL);
        }
        if (FRAME_CK(pl->motion, 28.0f)) {
            SndCall(8, 5, &pl->pos, boat->id, 0, NULL);
        }
        if (MotionMove(pl, NULL)) {
            PL0F_WORK* wk = &boat->wk;

            wk->flag |= 1;
            v = boat->pos;
            v.y += 500.0f;
            wk->engine_se = SndCall(8, 0x11, &v, 15, 0, NULL);
            pl->r_no[3]++;
        }
        break;
    case 2:
        pl->field_0x621 = 0;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->pos.x = 36030.0f;
        pl->pos.y = -15000.0f;
        pl->pos.z = 54920.0f;
        pl->ang.y = -1.570221f;
        boat->setPos(&pl->pos, pl->ang.y);
        EffectDelete(0x35, boat);
        pl->field_0x4d0 = 0;
        pl->r_no[3]++;
    case 3:
        pl->field_0x4d0++;
        if (pl->field_0x4d0 & 1) {
            EstSet(boat, 0xFFFFFFFF, NULL, NULL, 1, 10, 0, 0x35, boat, NULL);
        }
        if (pl->field_0x4d0 % 20 == 0) {
            Vec se_pos;

            se_pos = pl->pos;
            se_pos.y += 500.0f;
            SndCall(8, 0x12, &se_pos, 15, 0, NULL);
        }
        boat->setTillerFront();
        Pl0fCamRide(boat, 1.0f);
        PlBoatMotionSet(pl, EmMotion(pl, 9), EmMotion(pl, 11), EmMotion(pl, 10), NULL, NULL, NULL);
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        break;
    }
}

/* The same on the other side. */
static void PlBoat_11(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);

    switch (pl->r_no[3]) {
    case 0:
        pl->body->initWepHand((u32)EmMotion(pl, 8));
        pl->setRightHand(1);
        pl->field_0x958->setTrans(false, 0);
        pl->field_0x4ec = 1;
        pl->field_0x621 = 0;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->r_no[3]++;
    case 1:
        PlBoatMotionSet(pl, EmMotion(pl, 9), EmMotion(pl, 11), EmMotion(pl, 10), NULL, NULL, NULL);
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        break;
    }
    if (pl->field_0x4ec) {
        pl->field_0x4ec--;
        Pl0fCamRide(boat, 1.0f);
    } else {
        Pl0fCamRide(boat, 0.3f);
    }
}

/* He gets in there and drives away. */
static void PlBoat_12(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    Vec v;

    switch (pl->r_no[3]) {
    case 0:
        v.x = 1500.0f;
        v.y = 500.0f;
        v.z = 100.0f;
        PSMTXMultVec(boat->field_0x10, &v, &v);
        pl->pos.x = v.x;
        pl->pos.z = v.z;
        pl->field_0x4f0 = v.y - pl->pos.y;
        pl->field_0x4d0 = 20;
        pl->field_0x4ec = 1;
        pl->ang.y = boat->ang.y - PI_1_2;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 41), NULL, 0, 5, 0);
        pl->field_0x638 = 0.0f;
        pl->field_0x624 = 0.0f;
        pl->body->initWepHand((u32)EmMotion(pl, 8));
        pl->setRightHand(1);
        pl->field_0x958->setTrans(false, 0);
        pl->r_no[3]++;
    case 1:
        if (pl->field_0x4ec) {
            pl->field_0x4ec--;
            Pl0fCamRide(boat, 1.0f);
        } else {
            Pl0fCamRide(boat, 0.05f);
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            float down = pl->field_0x4f0 * 0.1f;

            pl->pos.y += down;
            pl->field_0x4f0 -= down;
        }
        if (FRAME_CK(pl->motion, 26.0f)) {
            SndCall(8, 4, &pl->pos, boat->id, 0, NULL);
        }
        if (FRAME_CK(pl->motion, 28.0f)) {
            SndCall(8, 5, &pl->pos, boat->id, 0, NULL);
        }
        if (MotionMove(pl, NULL)) {
            PL0F_WORK* wk = &boat->wk;

            wk->flag |= 1;
            v = boat->pos;
            v.y += 500.0f;
            wk->engine_se = SndCall(8, 0x11, &v, 15, 0, NULL);
            pl->r_no[3]++;
        }
        break;
    case 2:
        pl->field_0x621 = 0;
        pl->field_0x620 = 0;
        pl->field_0x624 = 0.0f;
        pl->pos.x = -42720.0f;
        pl->pos.y = -15000.0f;
        pl->pos.z = 42580.0f;
        pl->ang.y = 1.57f;
        boat->setPos(&pl->pos, pl->ang.y);
        EffectDelete(0x35, boat);
        pl->field_0x4d0 = 0;
        pl->r_no[3]++;
    case 3:
        pl->field_0x4d0++;
        if (pl->field_0x4d0 & 1) {
            EstSet(boat, 0xFFFFFFFF, NULL, NULL, 1, 10, 0, 0x35, boat, NULL);
        }
        if (pl->field_0x4d0 % 20 == 0) {
            Vec se_pos;

            se_pos = pl->pos;
            se_pos.y += 500.0f;
            SndCall(8, 0x12, &se_pos, 15, 0, NULL);
        }
        boat->setTillerFront();
        Pl0fCamRide(boat, 1.0f);
        PlBoatMotionSet(pl, EmMotion(pl, 9), EmMotion(pl, 11), EmMotion(pl, 10), NULL, NULL, NULL);
        PlBoatPosSet(pl);
        MotionMove(pl, NULL);
        break;
    }
}

static void PlSwimCamSet(cPlayer* pl)
{
    static Vec cam_pos = { -3500.0f, 2000.0f, -2000.0f };
    static Vec cam_target = { 5000.0f, -500.0f, 500.0f };
    Mtx mat;

    PSMTXRotRad(mat, 'y', pl->field_0x630->ang.y);
    TransMatrix(mat, pl->field_0x630->pos);
    PSMTXMultVec(mat, &cam_pos, &boat_cam.pos);
    PSMTXMultVec(mat, &cam_target, &boat_cam.target);
    boat_cam.fovy = 40.0f;
    CAM_CALC(boat_cam);
}

static void PlSwimCam(cPlayer* pl)
{
    CAMERA* cam = &pG->camera;

    STA_ON(STATUS_FLAG_2C);
    if (pG->pl_life <= 0) {
        cEm* boss = BoatBoss(PL_BOAT(pl));
        Vec pos;
        Vec target;

        if (boss) {
            target = boss->getPartsPtr(7)->world;
        } else {
            target = cam->target;
        }
        pos = cam->pos;
        PosToPos(&cam->target, &target, &boat_cam.target, 1.0f);
        PosToPos(&cam->pos, &pos, &boat_cam.pos, 1.0f);
    }
    boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
    CAM_CALC(boat_cam);
    CamCtrl.extra = &boat_cam;
}

static void PlSwimCamFarSet(cPlayer* pl)
{
    static Vec cam_pos = { 0.0f, -2000.0f, -40000.0f };
    Mtx mat;

    boat_cam.target = pl->pos;
    PSMTXRotRad(mat, 'y', pl->ang.y);
    TransMatrix(mat, pl->pos);
    PSMTXMultVec(mat, &cam_pos, &boat_cam.pos);
    boat_cam.fovy = 40.0f;
    CAM_CALC(boat_cam);
}

static void PlSwimCamFar(cPlayer* pl)
{
    Vec v;

    STA_ON(STATUS_FLAG_2C);
    boat_cam.target = pl->pos;
    PSVECSubtract(&boat_cam.target, &boat_cam.pos, &v);
    v.y = 0.0f;
    NORMALIZE(v);
    PSVECScale(&v, &v, 260.0f);
    PSVECAdd(&boat_cam.pos, &v, &boat_cam.pos);
    boat_cam.fovy = boat_cam.fovy * 0.9f + 4.0f;
    CAM_CALC(boat_cam);
    CamCtrl.extra = &boat_cam;
}

static void PlEatenCamSet(cPlayer* pl)
{
    Mtx mat;
    Vec v;

    boat_cam.pos = pPL->pos;
    boat_cam.target = pPL->pos;
    boat_cam.pos.y = 23000.0f;
    boat_cam.fovy = 40.0f;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    PSMTXRotRad(mat, 'y', pl->ang.y);
    PSMTXMultVecSR(mat, &v, &boat_cam.up);
    boat_cam.distance = SQRTF(SquareDistance(&boat_cam.pos, &boat_cam.target));
    CameraSetOrientationUp(&boat_cam);
}

static void PlEatenCam(cPlayer* pl)
{
    Mtx mat;
    Vec v;
    cParts* parts;

    STA_ON(STATUS_FLAG_2C);
    parts = pPL->getPartsPtr(0);
    boat_cam.pos = parts->world;
    boat_cam.target = parts->world;
    boat_cam.pos.y = 14000.0f;
    boat_cam.fovy = 40.0f;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    PSMTXRotRad(mat, 'y', pl->ang.y);
    PSMTXMultVecSR(mat, &v, &boat_cam.up);
    boat_cam.distance = SQRTF(SquareDistance(&boat_cam.pos, &boat_cam.target));
    CameraSetOrientationUp(&boat_cam);
    CamCtrl.extra = &boat_cam;
}

static void PlFallCamSet(cPlayer* pl)
{
    Vec v;
    Mtx mat;

    PSMTXRotRad(mat, 'y', pl->ang.y);
    TransMatrix(mat, pl->pos);
    if (Rnd() & 1) {
        v.x = 1500.0f;
        v.y = 0.0f;
        v.z = -9000.0f;
    } else {
        v.x = 8000.0f;
        v.y = 0.0f;
        v.z = -4000.0f;
    }
    PSMTXMultVec(mat, &v, &boat_cam.pos);
    boat_cam.target = pl->pos;
    boat_cam.fovy = 40.0f;
    CAM_CALC(boat_cam);
}

/* Follows him into the water; effects while the camera is under it. */
static void PlFallCam(cPlayer* pl)
{
    static CAMERA fall_cam = { };
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    float height;

    pos = boat_cam.pos;
    pos.y = pl->pos.y + 1000.0f;
    target = pl->pos;
    fall_cam.fovy = 40.0f;
    PosToPos(&cam->target, &target, &fall_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &fall_cam.pos, 1.0f);
    CAM_CALC(fall_cam);
    CamCtrl.extra = &fall_cam;
    STA_OFF(STATUS_FLAG_2B);
    if (GetWaterHeight(pos, &height)) {
        switch (pl->field_0x4dc) {
        case 0:
            if (height > pos.y) {
                EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 15, 10, 0, 0x34, pl, NULL);
                STA_ON(STATUS_FLAG_2B);
                pl->field_0x4e0 = 10;
                pl->field_0x4dc++;
            }
            break;
        case 1:
            if (pl->field_0x4e0) {
                pl->field_0x4e0--;
            } else {
                STA_ON(STATUS_FLAG_2B);
                if (height <= pos.y - 300.0f) {
                    pl->field_0x4dc++;
                }
            }
            break;
        case 2:
            STA_ON(STATUS_FLAG_2B);
            if (height <= pos.y) {
                EffectDelete(0x34, pl);
                STA_OFF(STATUS_FLAG_2B);
                pl->field_0x4dc++;
            }
            break;
        }
    }
}

/* Puts a spear into his hand. */
static void PlBoatSpearSet(cPlayer* pl)
{
    if (pl->field_0x634 == NULL) {
        Vec pos;
        Vec ang;

        SndCall(8, 0, &pl->pos, 15, 0, NULL);
        pos.x = -70.0f;
        pos.y = -30.0f;
        pos.z = -500.0f;
        ang.x = 0.0f;
        ang.y = PI;
        ang.z = 0.0f;
        cObjSpear* spear = SetSpear((u32)EmMotion(pl, 7), (u32)EmMotion(pl, 6), &pos, &ang);
        pl->field_0x634 = spear;
        if (spear) {
            spear->setParent(pl, 10, 0);
        }
    }
}

/* Mixes a motion with the one for the left or the right. */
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
    pl->waist->set(pl->field_0x638, 0.4f);
}

/* Ties the boat to the monster, if there is one. */
bool testSearchEm2f(cEm* p)
{
    cPl0f* em = (cPl0f*)p;
    PL0F_WORK* wk = &em->wk;

    wk->boss = NULL;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* boss = EmMgr.fastAt(i);

        if (boss->isAlive() && boss->id == 0x2F && boss->hp > 0 && boss->field_0x4bd == 1) {
            EM2F_WORK* boss_wk = &((cEm2f*)em)->wk;

            wk->boss = boss;
            RNO_SET(em, 1, 6);
            boss_wk->boat = em;
            for (u32 j = 0; j < 10; j++) {
                wk->boss_pos[j] = boss->pos;
            }
            wk->boss_pos_no = 0;
            PL0F_POINT* point = &wk->point[0];
            Vec v;
            float dist;

            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -2000.0f;
            PSMTXMultVec(wk->boss->field_0x10, &v, &v);
            dist = SQRTF((point->pos.x - v.x) * (point->pos.x - v.x) + (point->pos.z - v.z) * (point->pos.z - v.z));
            if (dist > 25000.0f) {
                point->len = dist;
            } else {
                point->len = 25000.0f;
            }
            return true;
        }
    }
    return false;
}

/* Where on the screen he aims. */
static void PlBoatSightPos(cPlayer* pl, Vec* pos)
{
    pos->x = 256.0f - pl->field_0x638 * 488.92398f;
    pos->y = 180.0f - pl->field_0x624 * 0.390625f;
    pos->z = 0.0f;
}

static void PlBoatSight(cPlayer* pl)
{
    Vec pos;

    PlBoatSightPos(pl, &pos);
    EstSet(NULL, 0xFFFFFFFF, &pos, NULL, 15, 6, 0, 0x35, pl, NULL);
}

static void PlBoatSpearThrow(cPlayer* pl)
{
    cObjSpear* spear = pl->field_0x634;
    CAMERA* cam = &pG->camera;

    if (spear) {
        Vec sight;
        Vec dir;
        Vec target;
        Vec pos;

        PlBoatSightPos(pl, &sight);
        CamPos2ScrnVec(sight.x, sight.y, dir);
        NORMALIZE(dir);
        PSVECScale(&dir, &dir, 25000.0f);
        PSVECAdd(&cam->pos, &dir, &target);
        pos.x = -70.0f;
        pos.y = -30.0f;
        pos.z = -500.0f;
        cParts* hand = pl->getPartsPtr(10);
        PSMTXMultVec(hand->field_0x10, &pos, &pos);
        PSVECSubtract(&target, &pos, &dir);
        NORMALIZE(dir);
        PSVECScale(&dir, &dir, 2000.0f);
        dir.y += 50.0f;
        SndCall(8, 1, &hand->world, 15, 0, NULL);
        spear->setThrow(&dir);
        pl->field_0x634 = NULL;
    }
}

/* The parts of the rope, and what each one hangs on and holds. */
static u8 chain_parts_no[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
};
static u8 chain_parent_no[] = {
    0xFF, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
};
static u8 chain_child_no[] = {
    2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 0xFF,
};

static void Pl0fChainSet(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->chain = SetChain((u32)EmMotion(em, 35), (u32)EmMotion(em, 36), &pos, &ang);
    if (wk->chain) {
        wk->cloth.num = 30;
        wk->cloth.parts_no = chain_parts_no;
        wk->cloth.left = NULL;
        wk->cloth.right = NULL;
        wk->cloth.left2 = NULL;
        wk->cloth.right2 = NULL;
        wk->cloth.parent_no = chain_parent_no;
        wk->cloth.child_no = chain_child_no;
        wk->cloth.limit_ang = NULL;
        wk->cloth.wind_phase = NULL;
        wk->cloth.wind_rate = NULL;
        wk->cloth.at = NULL;
        wk->cloth.gravity_tbl = NULL;
        wk->cloth.resist_tbl = NULL;
        wk->cloth.at_num = 0;
        wk->cloth.at_em = em;
        wk->cloth.gravity = 5.0f;
        wk->cloth.resist = 0.9f;
        wk->cloth.repeat = 75;
        wk->cloth.wind_ang = 0.0f;
        wk->cloth.spring = 0.1f;
        wk->cloth.move_rate = 0.0f;
        wk->cloth.flag = 0x108;
        wk->cloth.parts = NULL;
        wk->chain->setChain(&wk->cloth);
        pos.x = 0.0f;
        pos.y = 600.0f;
        pos.z = 2550.0f;
        wk->chain->setParent(em, 0, &pos, 0);
    }
}

/* Where the boat and he are when he comes up again. */
static void PlSwimStartSet(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    Vec v;
    float ang;
    float dist;

    v.x = 37460.0f;
    v.y = boat->pos.y;
    v.z = 63360.0f;
    ang = (Rnd() & 1) ? -2.0f : 1.0f;
    ang += fRand1_1() * (PI / 64.0f);
    boat->setPos(&v, ang);
    dist = 15000.0f;
    if (boat->hp < 900) {
        if (pG->pl_life < 800) {
            dist = (Rnd() & 1) ? 17000.0f : 19000.0f;
        }
        if (pG->pl_life < 400) {
            dist = (Rnd() & 1) ? 24000.0f : 26000.0f;
        }
        if (pG->pl_life < 2) {
            dist = (Rnd() & 1) ? 26000.0f : 28000.0f;
        }
    }
    v.x = dist;
    v.y = pl->pos.y;
    v.z = 0.0f;
    PSMTXMultVec(boat->field_0x10, &v, &pl->pos);
    pl->old_pos = pl->pos;
    pl->ang.y = GetXZAngle(&pl->pos, &boat->pos);
    RotMatrix(pl->field_0x10, pl->ang);
    TransMatrix(pl->field_0x10, pl->pos);
    pl->cCoord::matUpdate();
    EffectDelete(0x35, boat);
}

static void PlBoatStandPosSet(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    Vec v;
    float ang;

    v.x = 40000.0f;
    v.y = boat->pos.y;
    v.z = 40000.0f;
    ang = (Rnd() & 1) ? -2.45f : 0.59f;
    ang += fRand1_1() * (PI / 64.0f);
    boat->setPos(&v, ang);
    pl->pos = boat->pos;
    pl->ang.y = boat->ang.y;
    EffectDelete(0x35, boat);
}

static void PlBoatEndPosSet(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);
    Vec v;

    v.x = 24250.0f;
    v.y = boat->pos.y;
    v.z = 92250.0f;
    pl->ang.y = 2.8464928f;
    pl->ang.y = LIMIT_ANGLE(pl->ang.y);
    boat->setPos(&v, pl->ang.y);
    pl->pos = boat->pos;
    EffectDelete(0x35, boat);
}

/* The anchor lies in the boat. */
static void Pl0fAnchorSet(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    if (wk->anchor == NULL && pG->room_no == 0x10B) {
        Vec pos;
        Vec ang;

        pos.x = 0.0f;
        pos.y = 700.0f;
        pos.z = 2300.0f;
        ang.x = 2.3f;
        ang.y = 3.14f;
        ang.z = 0.0f;
        wk->anchor = SetObj00((u32)EmMotion(em, 37), (u32)EmMotion(em, 38), &pos, &ang);
        OyaSetObj00(wk->anchor, em, 0);
    }
}

/* It sticks in the monster. */
static void Pl0fAnchorToBoss(cPl0f* em)
{
    PL0F_WORK* wk = &em->wk;

    if (wk->boss && wk->anchor) {
        wk->anchor->pos.x = 0.0f;
        wk->anchor->pos.y = 1000.0f;
        wk->anchor->pos.z = 0.0f;
        wk->anchor->ang.x = 0.0f;
        wk->anchor->ang.y = 0.0f;
        wk->anchor->ang.z = 0.0f;
        OyaSetObj00(wk->anchor, wk->boss, 26);
    }
}

/* An arrow shows to which side of him the monster is. */
static void PlBoatArrow(cPlayer* pl)
{
    cPl0f* boat = PL_BOAT(pl);

    if (boat) {
        PL0F_WORK* wk = &boat->wk;
        cEm* boss = wk->boss;
        float ang;

        if (boss == NULL || !(boss->field_0x4ac & 0x20)) {
            EffectDelete(0x36, pl);
            wk->arrow = 0;
            return;
        }
        if (!(boss->field_0x4ac & 4) || (ang = Muku(&pl->pos, &boss->pos, pl->ang.y, PI), ABSF(ang) < PI / 8.0f)) {
            EffectDelete(0x36, pl);
            wk->arrow = 0;
            return;
        }
        if (ang < 0.0f) {
            if (wk->arrow != 1) {
                EffectDelete(0x36, pl);
                wk->arrow = 1;
                EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 15, 0x1F, 0, 0x36, pl, NULL);
            }
        } else {
            if (wk->arrow != 2) {
                EffectDelete(0x36, pl);
                wk->arrow = 2;
                EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 15, 0x1E, 0, 0x36, pl, NULL);
            }
        }
    }
}

/* The partner gets in and sits down. */
static void SubBoatRide()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0f* boat = (cPl0f*)sub->field_0x490;
    PL0F_WORK* wk = &boat->wk;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0: {
        Vec v;

        MotionSetCore(sub, &sub->motion, EmMotion(sub, 43), NULL, 5, 5, 0);
        v.x = 984.32f;
        v.y = 500.0f;
        v.z = 731.88f;
        PSMTXMultVec(boat->field_0x10, &v, &v);
        sub->pos.x = v.x;
        sub->pos.z = v.z;
        sub->field_0x678 = v.y - sub->pos.y;
        sub->field_0x67c = 20;
        sub->ang.y = boat->ang.y - PI_1_2;
        sub->ang.y = LIMIT_ANGLE(sub->ang.y);
        sub->atari_info.flag &= ~0x300;
        sub->r_no[2]++;
    }
    case 1:
        if (sub->field_0x67c) {
            sub->field_0x67c--;
        } else {
            float down = sub->field_0x678 * 0.1f;

            sub->pos.y += down;
            sub->field_0x678 -= down;
        }
        if (MotionMove(sub, NULL)) {
            sub->r_no[2]++;
        } else {
            if (FRAME_CK(sub->motion, 22.0f)) {
                SndCall(8, 6, &sub->pos, boat->id, 0, NULL);
            }
            if (FRAME_CK(sub->motion, 23.0f)) {
                SndCall(8, 6, &sub->pos, boat->id, 0, NULL);
            }
        }
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 5, 5, 0);
        sub->atari_info.flag &= ~0x300;
        sub->field_0x67c = 0;
        sub->r_no[2]++;
    case 3:
        if (sub->field_0x67c) {
            if (wk->speed < 50.0f) {
                sub->field_0x67c = 0;
                MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 5, 5, 0);
            }
        } else {
            if (wk->speed > 30.0f) {
                sub->field_0x67c = 1;
                sub->field_0x4d0->field_0x509 = 5;
                sub->field_0x508 = 0;
                sub->field_0x50c = 0.0f;
            }
        }
        if (sub->field_0x67c) {
            cPlayer* pl = pPL;

            sub->field_0x50c = sub->field_0x50c * 0.9f + pl->field_0x624 * 0.1f;
            SubBoatMotionSet(sub, EmMotion(sub, 46), EmMotion(sub, 47), EmMotion(sub, 48), NULL, NULL, NULL);
        }
        SubBoatPosSet(sub, boat);
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The partner goes ashore. */
static void SubBoatLand()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0f* boat = (cPl0f*)sub->field_0x490;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 45), NULL, 5, 5, 0);
        sub->field_0x678 = 100.0f;
        sub->field_0x67c = 20;
        sub->r_no[2]++;
    case 1:
        if (sub->field_0x67c) {
            sub->field_0x67c--;
        } else {
            float up = sub->field_0x678 * 0.1f;

            sub->pos.y += up;
            sub->field_0x678 -= up;
        }
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
        }
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The partner sits in the boat that comes to the shore. */
static void SubBoat_08()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0f* boat = (cPl0f*)sub->field_0x490;
    PL0F_WORK* wk = &boat->wk;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 0, 5, 0);
        sub->atari_info.flag &= ~0x300;
        sub->field_0x67c = 0;
        sub->r_no[2]++;
    case 1:
        if (sub->field_0x67c) {
            if (wk->speed < 50.0f) {
                sub->field_0x67c = 0;
                MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 5, 5, 0);
            }
        } else {
            if (wk->speed > 30.0f) {
                sub->field_0x67c = 1;
                sub->field_0x4d0->field_0x509 = 5;
                sub->field_0x508 = 0;
                sub->field_0x50c = 0.0f;
            }
        }
        if (sub->field_0x67c) {
            cPlayer* pl = pPL;

            sub->field_0x50c = sub->field_0x50c * 0.9f + pl->field_0x624 * 0.1f;
            SubBoatMotionSet(sub, EmMotion(sub, 46), EmMotion(sub, 47), EmMotion(sub, 48), NULL, NULL, NULL);
        }
        SubBoatPosSet(sub, boat);
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The same in another room. */
static void SubBoat_0A()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0f* boat = (cPl0f*)sub->field_0x490;
    PL0F_WORK* wk = &boat->wk;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 0, 5, 0);
        sub->atari_info.flag &= ~0x300;
        sub->field_0x67c = 0;
        sub->r_no[2]++;
    case 1:
        if (sub->field_0x67c) {
            if (wk->speed < 50.0f) {
                sub->field_0x67c = 0;
                MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 5, 5, 0);
            }
        } else {
            if (wk->speed > 30.0f) {
                sub->field_0x67c = 1;
                sub->field_0x4d0->field_0x509 = 5;
                sub->field_0x508 = 0;
                sub->field_0x50c = 0.0f;
            }
        }
        if (sub->field_0x67c) {
            cPlayer* pl = pPL;

            sub->field_0x50c = sub->field_0x50c * 0.9f + pl->field_0x624 * 0.1f;
            SubBoatMotionSet(sub, EmMotion(sub, 46), EmMotion(sub, 47), EmMotion(sub, 48), NULL, NULL, NULL);
        }
        SubBoatPosSet(sub, boat);
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The same on the other side. */
static void SubBoat_0C()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cPl0f* boat = (cPl0f*)sub->field_0x490;
    PL0F_WORK* wk = &boat->wk;

    sub->field_0x480 = boat->field_0x480;
    sub->motion.state &= ~0x40000000;
    sub->dmg_info.time = 30;
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 0, 5, 0);
        sub->atari_info.flag &= ~0x300;
        sub->field_0x67c = 0;
        sub->r_no[2]++;
    case 1:
        if (sub->field_0x67c) {
            if (wk->speed < 50.0f) {
                sub->field_0x67c = 0;
                MotionSetCore(sub, &sub->motion, EmMotion(sub, 44), NULL, 5, 5, 0);
            }
        } else {
            if (wk->speed > 30.0f) {
                sub->field_0x67c = 1;
                sub->field_0x4d0->field_0x509 = 5;
                sub->field_0x508 = 0;
                sub->field_0x50c = 0.0f;
            }
        }
        if (sub->field_0x67c) {
            cPlayer* pl = pPL;

            sub->field_0x50c = sub->field_0x50c * 0.9f + pl->field_0x624 * 0.1f;
            SubBoatMotionSet(sub, EmMotion(sub, 46), EmMotion(sub, 47), EmMotion(sub, 48), NULL, NULL, NULL);
        }
        SubBoatPosSet(sub, boat);
        MotionMove(sub, NULL);
        break;
    }
    sub->motion.state &= ~0x40000000;
    sub->field_0x480 = sub->field_0x484;
}

/* The partner sits behind him, looking back. */
static void SubBoatPosSet(cSubChar* sub, cPl0f* boat)
{
    Mtx mat;
    Vec v;

    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1217.69f;
    PSMTXMultVec(boat->field_0x10, &v, &sub->pos);
    PSMTXCopy(boat->field_0x10, sub->field_0x10);
    PSMTXRotRad(mat, 'y', PI);
    PSMTXConcat(sub->field_0x10, mat, sub->field_0x10);
    TransMatrix(sub->field_0x10, sub->pos);
    sub->ang = boat->ang;
    sub->ang.y += PI;
    sub->ang.y = LIMIT_ANGLE(sub->ang.y);
    sub->motion.state |= 0x40000000;
}

/* The fight begins: he is on board, and the monster pulls the boat. */
void cPl0f::setBossStart(tagVec* pos, float ang)
{
    cPl0f* em = this;

    if (testSearchEm2f(em)) {
        Pl0fAnchorToBoss(em);
        em->setPos(pos, ang);
        pPL->ang.y = ang;
        pPL->pos = em->pos;
        EffectDelete(0x35, em);
        pPL->setRno(0, 15, 2, 0);
        RNO_SET(em, 1, 6);
        cPlayer* pl = pPL;
        pl->body->initWepHand((u32)EmMotion(em, 8));
        pl->setRightHand(1);
        pl->field_0x958->setTrans(false, 0);
    }
}

void cPl0f::stopEngine()
{
    SndStop(this->wk.engine_se, 0);
}
