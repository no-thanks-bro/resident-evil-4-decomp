#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em3a.h"
#include "atari.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "esp_call.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "obj_missile.h"
#include "pad.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"

/* The functions of this file in their order; Em3a_R1_01 = the state r_no[1] 1. */
void Em3aInit(cEm* em);
static void Em3aDamageCk(cEm3a* em);
static void Em3a_R0_Init(cEm3a* em);
static void Em3a_R0_Move(cEm3a* em);
static void Em3a_R1_00(cEm3a* em);
static void Em3a_R1_01(cEm3a* em);
static void Em3a_R1_02(cEm3a* em);
static void Em3a_R1_03(cEm3a* em);
static void Em3a_R1_04(cEm3a* em);
static void Em3a_R1_05(cEm3a* em);
static void Em3a_R1_06(cEm3a* em);
static void Em3a_R1_07(cEm3a* em);
static void Em3a_R1_08(cEm3a* em);
static void Em3a_R1_09(cEm3a* em);
static void Em3a_R1_0A(cEm3a* em);
static void Em3a_R1_0B(cEm3a* em);
static void Em3a_R1_0C(cEm3a* em);
static void Em3a_R1_0D(cEm3a* em);
static void Em3aHoverMove(cEm3a* em);
static void Em3aGunMove(cEm3a* em);
static int Em3aGetDamage(cEm3a* em);
static void Em3aPointInit(cEm3a* em);
static bool Em3aPointMove(cEm3a* em);
static void Em3aPropellerMove(cEm3a* em);
static bool Em3aFindCk(cEm3a* em);
static bool Em3aHitCk(cEm3a* em);
static bool Em3aGunShoot(cEm3a* em);
static void Em3aMissileShoot(cEm3a* em);
static bool Em3aAimCk(cEm3a* em);
static bool Em3aNearCk(cEm3a* em);
static void Em3aSeMove(cEm3a* em);

typedef void (*Em3aFunc)(cEm3a* em);

/* By r_no[0]. */
static Em3aFunc Em3a_R0_tbl[] = { Em3a_R0_Init, Em3a_R0_Move, NULL, NULL };

/* By r_no[1]: 0 to 5 the two that fly, 6 to 13 the one on legs. */
static Em3aFunc Em3a_R1_tbl[] = {
    Em3a_R1_00, Em3a_R1_01, Em3a_R1_02, Em3a_R1_03, Em3a_R1_04,
    Em3a_R1_05, Em3a_R1_06, Em3a_R1_07, Em3a_R1_08, Em3a_R1_09,
    Em3a_R1_0A, Em3a_R1_0B, Em3a_R1_0C, Em3a_R1_0D,
};

static s16 Em3a_parts_tbl[] = {
    0, 3, 4, 1, 2, 7, 8, 5, 6, 9, 10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
    80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95,
    96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

/* A shot of its gun. */
static ATK_INFO Em3a_atk = { 100.0f, 8, 600, 0, 10 };

/* It keeps between 1800 and 2000 above the floor. */
#define EM3A_HEIGHT(em, wk, floor)                                                                                     \
    if ((em)->pos.y < (floor) + 1800.0f) {                                                                             \
        (wk)->speed.y += 10.0f;                                                                                        \
        if ((wk)->speed.y > 20.0f) {                                                                                   \
            (wk)->speed.y = 20.0f;                                                                                     \
        }                                                                                                              \
    }                                                                                                                  \
    if ((em)->pos.y > (floor) + 2000.0f) {                                                                             \
        (wk)->speed.y -= 10.0f;                                                                                        \
        if ((wk)->speed.y < -20.0f) {                                                                                  \
            (wk)->speed.y = -20.0f;                                                                                    \
        }                                                                                                              \
    }

extern "C" void _prolog()
{
    EmInitFunc = Em3aInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void cEm3a::setNoSuspend(int on)
{
    if (on) {
        be_flag |= 0x800;
    } else {
        be_flag &= ~0x800;
    }
}

void Em3aInit(cEm* em)
{
    em = EmMgr.cknew<cEm3a>(em);
}

static void Em3aDamageCk(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    YARARE_INFO* yarare;

    if (em->hp > 0 && em->field_0x11d == 2) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case 1:
        case 4:
        case 5:
        case 7:
            em->hp = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 13;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (em->dmg_info.kind == 0x19 || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
            return;
        }
        em->dmg_info.time = 1;
        if (em->dmg_info.kind == 0x10) {
            em->dmg_info.time = 0x11;
        }
        yarare = em->dmg_info.yarare;
        if (em->field_0x11d == 2) {
            EmDmBloodSet2(em, 2, 1, 0, 0, 0);
            if (wk->flag & 8) {
                switch (em->dmg_info.kind) {
                case 0x13:
                case 0x29:
                case 0x2D:
                    if (yarare->field_0x30 > 1000000.0f) {
                        return;
                    }
                }
                em->hp = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (yarare->field_0x2e == 11) {
                em->hp = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
        }
        LifeDownSet(em, Em3aGetDamage(em), 0);
        EmDmBloodSet2(em, 2, 1, 0, 0, 0);
        if (em->field_0x11d != 2 && !(wk->flag & 4)) {
            wk->flag |= 4;
            EstSet(em, -1, NULL, NULL, 2, 2, 1, wk->eff_id, em, NULL);
        }
        if (em->hp <= 0) {
            if (em->field_0x11d == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 13;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
    }
}

void cEm3a::move()
{
    EM3A_WORK* w = &wk;
    float floor;

    if (r_no[0]) {
        Em3aDamageCk(this);
    }
    if (w->atk_wait) {
        w->atk_wait--;
    }
    if (pPL->dmg_info.isDamage()) {
        w->atk_wait = 90;
    }
    Em3a_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    Em3aPropellerMove(this);
    partsWorldCalc();
    Em3aGunMove(this);
    if (hp > 0) {
        EmAtCheck(this);
        atari_info.move();
        switch (field_0x11d) {
        case 0:
        case 1:
        default:
            floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0) + 500.0f;
            if (pos.y < floor) {
                pos.y = floor;
            }
            SatMgr.checkAir(this, 0x383810);
            break;
        case 2:
            SatMgr.check(this, 0);
            break;
        }
    }
    Em3aSeMove(this);
}

static void Em3a_R0_Init(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    switch (em->field_0x11d) {
    case 0:
    case 1:
    default:
        if (em->modelInit(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 6)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 2:
        if (em->modelInit(DataAdr(em->field_0x480, 11), DataAdr(em->field_0x480, 12)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    if (em->field_0x11d == 2) {
        em->field_0x314 = (s32)Em3a_parts_tbl;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 400.0f, 350.0f, 350.0f, 300.0f, 1, 0x2000, 10);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~0x10;
    switch (em->field_0x11d) {
    case 0:
    case 1:
    default:
        YarareInit(em, 0.0f, 0.0f, -250.0f, 200.0f, 800.0f, 1, 5);
        YarareAddCube(em, &wk->yarare[0], 0.0f, -50.0f, 0.0f, 250.0f, 100.0f, 250.0f, 5, 1);
        YarareAddCube(em, &wk->yarare[1], 0.0f, -50.0f, 0.0f, 250.0f, 100.0f, 250.0f, 7, 1);
        YarareAddCube(em, &wk->yarare[2], 0.0f, -170.0f, 180.0f, 50.0f, 140.0f, 250.0f, 10, 1);
        YarareAddCube(em, &wk->yarare[3], 0.0f, -50.0f, 150.0f, 100.0f, 70.0f, 250.0f, 4, 1);
        break;
    case 2:
        YarareInit(em, 0.0f, 50.0f, 0.0f, 250.0f, 0.0f, 1, 1);
        YarareAddCube(em, &wk->yarare[0], 0.0f, -50.0f, 0.0f, 150.0f, 200.0f, 150.0f, 11, 1);
        break;
    }
    if (em->field_0x11d == 1) {
        Vec pos;
        Vec ang;

        pos.x = 0.0f;
        pos.y = -101.0f;
        pos.z = -143.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->missile = SetHeliMissile(DataAdr(em->field_0x480, 9), DataAdr(em->field_0x480, 10), &pos, &ang, 1);
        if (wk->missile) {
            wk->missile->setParent(em, 9, 0);
        }
        cParts* parts = em->getPartsPtr(10);
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    }
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->field_0x480, 4), 2, ESP_DATALOAD_FLG_0);
    wk->eff_id = EspPullCoreKind();
    wk->flag = 0;
    wk->hover_ang_x = fRand1_1() * PI;
    wk->hover_ang_y = fRand1_1() * PI;
    wk->hover_ang_z = fRand1_1() * PI;
    wk->hover_speed.x = fRand0_1() * RAD(4.0f) + RAD(5.0f);
    wk->hover_speed.y = fRand0_1() * RAD(1.5f) + RAD(4.0f);
    wk->hover_speed.z = fRand0_1() * RAD(1.5f) + RAD(7.0f);
    wk->speed.x = 0.0f;
    wk->speed.y = 0.0f;
    wk->speed.z = 0.0f;
    wk->se_timer = 29;
    wk->atk_wait = 0;
    Em3aPointInit(em);
    switch (em->field_0x11d) {
    case 0:
    case 1:
    default:
        em->getPartsPtr(4)->ang.z = RAD(35.0f);
        em->getPartsPtr(6)->ang.z = RAD(-35.0f);
        EstSet(em, -1, NULL, NULL, 2, 0, 1, wk->eff_id, em, NULL);
        break;
    case 2:
        EstSet(em, -1, NULL, NULL, 2, 10, 1, wk->eff_id, em, NULL);
        break;
    }
    em->setStatus(EM_STATUS_5);
    switch (em->field_0x11d) {
    case 0:
    case 1:
    default:
        switch (em->field_0x4bd) {
        case 0:
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 1:
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 2:
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        case 3:
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 2;
            break;
        case 4:
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 3;
            break;
        case 5:
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 4;
            break;
        }
        break;
    case 2:
        switch (em->field_0x4bd) {
        case 0:
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 0, 1, 0);
            break;
        case 6:
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 13), NULL, 0, 1, 0);
            break;
        case 7:
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 0, 1, 0);
            break;
        }
        MotionMove(em, NULL);
        break;
    }
    Em3a_R0_Move(em);
}

static void Em3a_R0_Move(cEm3a* em)
{
    Em3a_R1_tbl[em->r_no[1]](em);
}

/* It flies its round until it finds the player. */
static void Em3a_R1_00(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);

    switch (em->r_no[2]) {
    case 0:
        wk->timer = Rnd() % 90 + 90;
        em->r_no[2]++;
    case 1:
        EM3A_HEIGHT(em, wk, floor);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        em->ang.y += RAD(0.5f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer) {
            wk->timer--;
        } else if (wk->point) {
            em->r_no[2]++;
        }
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        if (wk->point) {
            Vec add;
            Vec pos;
            Vec to;

            pos = em->pos;
            pos.y = floor + 500.0f;
            to = wk->point->pos;
            to.y += 500.0f;
            RouteCkPosToPos(&pos, &to, &wk->route_pos);
            wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
            wk->route_ang_abs = ABSF(wk->route_ang);
            em->ang.y += Muku(&em->pos, &wk->route_pos, em->ang.y, RAD(1.0f));
            if (wk->route_ang_abs < RAD(5.0f)) {
                add.x = 0.0f;
                add.y = 0.0f;
                add.z = 10.0f;
                PSMTXMultVecSR(em->field_0x10, &add, &add);
                PSVECAdd(&wk->speed, &add, &wk->speed);
            }
        }
        EM3A_HEIGHT(em, wk, floor);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        if (Em3aPointMove(em)) {
            em->r_no[2] = 0;
        }
        break;
    }
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
    if (Em3aFindCk(em)) {
        wk->flag |= 1;
        EffectEspDelete(1, wk->eff_id, em, NULL);
        EffectEspgenDelete(1, wk->eff_id, em);
        EffectEfmDelete(1, wk->eff_id, em);
        EstSet(em, -1, NULL, NULL, 2, 9, 1, wk->eff_id, em, NULL);
        SndCall(8, 10, &em->getPartsPtr(0)->world, em->id, 0, em);
    }
    if (wk->flag & 1) {
        em->r_no[0] = 1;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Brings out its weapon, aims and shoots. */
static void Em3a_R1_01(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    float floor;
    float ang;

    if (em->r_no[2] == 0 && (wk->flag & 2)) {
        em->r_no[2] = 2;
    }
    floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 1:
        EM3A_HEIGHT(em, wk, floor);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        if (wk->flag & 1) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->flag |= 2;
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->timer = 46;
        if (pG->rank < 2) {
            wk->timer = 76;
        }
        if (pG->rank < 4) {
            wk->timer = 61;
        }
        if (pG->rank >= 7) {
            wk->timer = 31;
        }
        if (pG->rank >= 10) {
            wk->timer = 16;
        }
        em->r_no[2]++;
    case 3:
        EM3A_HEIGHT(em, wk, floor);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        ang = ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI));
        if (Em3aHitCk(em) == 0 || em->pl_dist > 100000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (ABSF(em->pos.y - pPL->pos.y) > 5000.0f) {
            break;
        }
        if (ang > RAD(30.0f)) {
            wk->timer = 76;
            break;
        }
        if (wk->atk_wait) {
            break;
        }
        if (pG->pl_life <= 0) {
            break;
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->timer % 15 == 0) {
                SndCall(8, 3, &em->pos, em->id, 0, em);
                EstSet(em, -1, NULL, NULL, 2, 17, 0, 0, em, NULL);
            }
        } else if (Em3aAimCk(em) == 0) {
            if (em->field_0x11d == 1) {
                em->r_no[2] = 6;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 4:
        wk->timer = 90;
        em->r_no[2]++;
    case 5:
        EM3A_HEIGHT(em, wk, floor);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(1.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (Em3aAimCk(em)) {
            wk->timer = 0;
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->timer % 3 == 0) {
                if (Em3aGunShoot(em) && wk->timer > 30) {
                    wk->timer = 30;
                }
            }
        } else {
            wk->atk_wait = 30;
            em->r_no[2] = 2;
        }
        break;
    case 6:
        wk->timer = 30;
        em->r_no[2]++;
    case 7:
        EM3A_HEIGHT(em, wk, floor);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(1.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer) {
            wk->timer--;
        } else {
            Em3aMissileShoot(em);
            em->r_no[2]++;
        }
        break;
    case 8:
        MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 0, 1, 0);
        wk->flag &= ~2;
        em->r_no[2]++;
    case 9:
        EM3A_HEIGHT(em, wk, floor);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        if (wk->flag & 1) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(1.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->atk_wait = 60;
            em->r_no[2] = 0;
        }
        break;
    }
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
}

/* Flies to the player. */
static void Em3a_R1_02(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);

    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
    case 1: {
        Vec pos;
        Vec to;

        pos = em->pos;
        pos.y = floor + 500.0f;
        to = pPL->pos;
        to.y += 500.0f;
        RouteCkPosToPos(&pos, &to, &wk->route_pos);
        wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
        wk->route_ang_abs = ABSF(wk->route_ang);
        em->ang.y += Muku(&em->pos, &wk->route_pos, em->ang.y, RAD(2.0f));
        if (wk->route_ang_abs < RAD(5.0f)) {
            Vec add;

            add.x = 0.0f;
            add.y = 0.0f;
            add.z = 10.0f;
            PSMTXMultVecSR(em->field_0x10, &add, &add);
            PSVECAdd(&wk->speed, &add, &wk->speed);
        }
        EM3A_HEIGHT(em, wk, floor);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        if (Em3aHitCk(em) && em->pl_dist < 100000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    }
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
}

/* Comes out of the hole it was in; r_no[3] says to which side. */
static void Em3a_R1_03(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    Vec move;

    SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        case 0:
        default:
            wk->speed.x = 0.0f;
            wk->speed.y = 250.0f;
            wk->speed.z = 0.0f;
            break;
        case 1:
            wk->speed.x = 0.0f;
            wk->speed.y = -250.0f;
            wk->speed.z = 0.0f;
            break;
        case 2:
            wk->speed.x = -250.0f;
            wk->speed.y = 0.0f;
            wk->speed.z = 0.0f;
            break;
        case 3:
            wk->speed.x = 250.0f;
            wk->speed.y = 0.0f;
            wk->speed.z = 0.0f;
            break;
        case 4:
            wk->speed.x = 0.0f;
            wk->speed.y = 0.0f;
            wk->speed.z = 350.0f;
            break;
        }
        wk->timer = 20;
        em->r_no[2]++;
    case 1:
        PSMTXMultVecSR(em->field_0x10, &wk->speed, &move);
        PSVECAdd(&em->pos, &move, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->flag |= 1;
            EffectEspDelete(1, wk->eff_id, em, NULL);
            EffectEspgenDelete(1, wk->eff_id, em);
            EffectEfmDelete(1, wk->eff_id, em);
            EstSet(em, -1, NULL, NULL, 2, 9, 1, wk->eff_id, em, NULL);
            SndCall(8, 10, &em->getPartsPtr(0)->world, em->id, 0, em);
            PSMTXMultVecSR(em->field_0x10, &wk->speed, &wk->speed);
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
}

/* The same in its place, for those that come out of a hole. */
static void Em3a_R1_04(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    float floor;
    float ang;

    if (em->r_no[2] == 0 && (wk->flag & 2)) {
        em->r_no[2] = 2;
    }
    floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 1:
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        if (wk->flag & 1) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->flag |= 2;
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->timer = 46;
        if (pG->rank < 2) {
            wk->timer = 76;
        }
        if (pG->rank < 4) {
            wk->timer = 61;
        }
        if (pG->rank >= 7) {
            wk->timer = 31;
        }
        if (pG->rank >= 10) {
            wk->timer = 16;
        }
        em->r_no[2]++;
    case 3:
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        ang = ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI));
        if (ABSF(em->pos.y - pPL->pos.y) > 5000.0f) {
            break;
        }
        if (wk->atk_wait) {
            break;
        }
        if (Em3aHitCk(em) == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist > 225000000.0f || ang > RAD(30.0f)) {
            wk->timer = 90;
            break;
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->timer % 15 == 0) {
                SndCall(8, 3, &em->pos, em->id, 0, em);
                EstSet(em, -1, NULL, NULL, 2, 17, 0, 0, em, NULL);
            }
        } else if (Em3aAimCk(em) == 0) {
            if (em->field_0x11d == 1) {
                em->r_no[2] = 6;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 4:
        wk->timer = 90;
        em->r_no[2]++;
    case 5:
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (Em3aAimCk(em)) {
            wk->timer = 0;
        }
        if (Em3aHitCk(em) == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->timer % 3 == 0) {
                if (Em3aGunShoot(em) && wk->timer > 30) {
                    wk->timer = 30;
                }
            }
        } else {
            wk->atk_wait = 60;
            em->r_no[2] = 2;
        }
        break;
    case 6:
        wk->timer = 30;
        em->r_no[2]++;
    case 7:
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->timer) {
            wk->timer--;
        } else {
            Em3aMissileShoot(em);
            wk->atk_wait = 60;
            em->r_no[2] = 2;
        }
        break;
    case 8:
        MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 0, 1, 0);
        wk->flag &= ~2;
        em->r_no[2]++;
    case 9:
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        PSVECScale(&wk->speed, &wk->speed, 0.9f);
        Em3aHoverMove(em);
        if (wk->flag & 1) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->atk_wait = 60;
            em->r_no[2] = 0;
        }
        break;
    }
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
}

/* It is shot down. */
static void Em3a_R1_05(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        EmSetDie(em);
        EmSetDieCnt(em);
        EffectEspDelete(1, wk->eff_id, em, NULL);
        EffectEspgenDelete(1, wk->eff_id, em);
        EffectEfmDelete(1, wk->eff_id, em);
        EstSet(em, -1, NULL, NULL, 2, 6, 0, 0, em, NULL);
        SndStop(wk->se, 0);
        SndCall(8, 2, &em->pos, em->id, 0, em);
        if (em->field_0x11d == 2) {
            PlWepHitCheck2(NULL, &em->pos, &em->pos, 0x13, 3, 4000.0f);
        }
        em->setStatus(EM_STATUS_5);
        em->be_flag &= ~2;
        em->atari_info.off();
        em->r_no[2]++;
    case 1:
        break;
    }
}

/* The one on the ground: it is folded up and turns now and then. */
static void Em3a_R1_06(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    wk->flag |= 8;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 3, 5, 0);
        wk->flag &= ~1;
        wk->timer = 30;
        wk->turn = 0;
        em->r_no[2]++;
    case 1:
        if (em->r_no[3]) {
            MotionMove(em, NULL);
            break;
        }
        if (wk->turn) {
            if (wk->turn & 1) {
                em->ang.y += RAD(1.5f);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y -= RAD(1.5f);
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
        }
        if (wk->timer) {
            wk->timer--;
        } else if (wk->turn) {
            wk->turn = 0;
            wk->timer = Rnd() % 60 + 60;
        } else {
            wk->turn = (Rnd() & 1) + 1;
            if (Rnd() % 10 < 5) {
                wk->timer = 60;
            } else {
                wk->timer = 30;
            }
        }
        MotionMove(em, NULL);
        break;
    }
    if (em->r_no[3]) {
        if (em->field_0x4ac & 1) {
            wk->flag |= 1;
        }
    } else if (Em3aFindCk(em) && ABSF(em->pos.y - pPL->pos.y) < 250.0f) {
        wk->flag |= 1;
    }
    if (wk->flag & 1) {
        EffectEspDelete(1, wk->eff_id, em, NULL);
        EffectEspgenDelete(1, wk->eff_id, em);
        EffectEfmDelete(1, wk->eff_id, em);
        EstSet(em, -1, NULL, NULL, 2, 11, 1, wk->eff_id, em, NULL);
        SndCall(8, 10, &em->getPartsPtr(10)->world, em->id, 0, em);
        em->r_no[0] = 1;
        em->r_no[1] = 8;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Folds itself up. */
static void Em3a_R1_07(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 3, 1, 0);
        SndCall(8, 5, &em->getPartsPtr(10)->world, em->id, 0, em);
        EffectEspDelete(1, wk->eff_id, em, NULL);
        EffectEspgenDelete(1, wk->eff_id, em);
        EffectEfmDelete(1, wk->eff_id, em);
        EstSet(em, -1, NULL, NULL, 2, 10, 1, wk->eff_id, em, NULL);
        EstSet(em, -1, NULL, NULL, 2, 12, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Opens and gets on its legs. */
static void Em3a_R1_08(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.on();
        MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 3, 1, 0);
        SndCall(8, 5, &em->getPartsPtr(10)->world, em->id, 0, em);
        EstSet(em, -1, NULL, NULL, 2, 13, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->far_time = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 10;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Stands on its legs and looks round. */
static void Em3a_R1_09(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.on();
        MotionSetCore(em, &em->motion, EmMotion(em, 13), NULL, 3, 5, 0);
        wk->flag &= ~1;
        wk->turn = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (Rnd() % 10 >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 3, 1, 0);
        }
        wk->timer = Rnd() % 3 + 2;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    }
    if (Em3aFindCk(em) && ABSF(em->pos.y - pPL->pos.y) < 250.0f) {
        wk->flag |= 1;
    }
    if (wk->flag & 1) {
        EffectEspDelete(1, wk->eff_id, em, NULL);
        EffectEspgenDelete(1, wk->eff_id, em);
        EffectEfmDelete(1, wk->eff_id, em);
        EstSet(em, -1, NULL, NULL, 2, 11, 1, wk->eff_id, em, NULL);
        SndCall(8, 10, &em->getPartsPtr(10)->world, em->id, 0, em);
        em->r_no[0] = 1;
        em->r_no[1] = 10;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Walks to the player and explodes when it has been near him for a while. */
static void Em3a_R1_0A(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    int time;

    RouteCkToPos(em, &pPL->pos, &wk->route_pos, 0, NULL);
    wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
    wk->route_ang_abs = ABSF(wk->route_ang);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), EmMotion(em, 15), 5, 5, 0);
        wk->timer = Rnd() % 3 + 2;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->route_pos, em->ang.y, RAD(3.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->timer == 0) {
                em->r_no[2] = 4;
                break;
            }
            wk->timer--;
        }
        if (wk->far_time >= 90) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->route_ang_abs > RAD(30.0f)) {
            em->r_no[2] = 2;
        }
        break;
    case 2:
        if (wk->route_ang < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 5, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 5, 1, 0);
        }
        wk->timer = Rnd() % 3 + 2;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->route_ang_abs < RAD(30.0f)) {
                em->r_no[2] = 0;
            } else {
                em->r_no[2] = 2;
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), NULL, 10, 5, 0);
        wk->timer = Rnd() % 60 + 60;
        em->r_no[2]++;
    case 5:
        MotionMove(em, NULL);
        if (wk->timer == 0) {
            em->r_no[2] = 0;
            break;
        }
        wk->timer--;
        if (wk->route_ang_abs > RAD(60.0f)) {
            em->r_no[2] = 2;
            break;
        }
        if (wk->far_time >= 90) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (SQ_DIST(&em->pos, &pPL->pos) < 9000000.0f && Em3aNearCk(em) == 0) {
        wk->near_time++;
        if (wk->near_time % 15 == 5) {
            SndCall(8, 3, &em->pos, em->id, 0, em);
            EstSet(em, -1, NULL, NULL, 2, 18, 0, 0, em, NULL);
        }
        time = 76;
        if (pG->rank < 4) {
            time = 91;
        }
        if (pG->rank < 2) {
            time = 121;
        }
        if (pG->rank >= 7) {
            time = 61;
        }
        if (pG->rank >= 10) {
            time = 46;
        }
        if (wk->near_time > time) {
            em->r_no[0] = 1;
            em->r_no[1] = 13;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    } else {
        wk->near_time = 0;
    }
    if (em->pl_dist > 25000000.0f) {
        wk->far_time++;
    } else {
        wk->far_time = 0;
    }
    if (ABSF(em->pos.y - pPL->pos.y) > 1000.0f) {
        wk->far_time = 90;
    }
}

/* It was hit where it is weak. */
static void Em3a_R1_0B(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 3, 1, 0);
        EstSet(em, -1, NULL, NULL, 2, 15, 0, 0, em, NULL);
        SndCall(8, 7, &em->getPartsPtr(10)->world, em->id, 0, em);
        em->hp = 0;
        wk->timer = 50;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 13;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It was hit while it was folded up. */
static void Em3a_R1_0C(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 3, 1, 0);
        EstSet(em, -1, NULL, NULL, 2, 14, 0, 0, em, NULL);
        parts = em->getPartsPtr(10);
        SndCall(8, 5, &parts->world, em->id, 0, em);
        SndCall(8, 7, &parts->world, em->id, 0, em);
        em->hp = 0;
        wk->timer = 50;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 13;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* The one on the ground explodes. */
static void Em3a_R1_0D(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    Vec pos;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        EmSetDie(em);
        EmSetDieCnt(em);
        EffectEspDelete(1, wk->eff_id, em, NULL);
        EffectEspgenDelete(1, wk->eff_id, em);
        EffectEfmDelete(1, wk->eff_id, em);
        EstSet(em, -1, NULL, NULL, 2, 16, 0, 0, em, NULL);
        SndStop(wk->se, 0);
        SndCall(8, 2, &em->pos, em->id, 0, em);
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        pos = em->pos;
        pos.y += 250.0f;
        PlWepHitCheck2(NULL, &pos, &pos, 0x13, 3, 3000.0f);
        em->be_flag &= ~2;
        em->atari_info.off();
        em->r_no[2]++;
        break;
    }
}

static void Em3aHoverMove(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    float add;

    wk->hover_ang_x += wk->hover_speed.x;
    add = SINF(wk->hover_ang_x) * 6.0f;
    em->pos.x += add;
    wk->hover_ang_y += wk->hover_speed.y;
    add = SINF(wk->hover_ang_y) * 3.0f;
    em->pos.y += add;
    wk->hover_ang_z += wk->hover_speed.z;
    add = SINF(wk->hover_ang_z) * 6.0f;
    em->pos.z += add;
}

/* Its gun follows the height of the player. */
static void Em3aGunMove(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    cParts* parts;
    float ang;
    Vec pos;
    Vec dir;

    if (em->field_0x11d == 2) {
        return;
    }
    if (!(wk->flag & 2)) {
        return;
    }
    pos = pPL->pos;
    pos.y += 1300.0f;
    em->getPartsPtr(0);
    parts = em->getPartsPtr(9);
    PSVECSubtract(&pos, &parts->world, &dir);
    ang = -Vu0Atan2f(dir.y, SQRTF(dir.x * dir.x + dir.z * dir.z));
    if (ang < RAD(-15.0f)) {
        ang = RAD(-15.0f);
    }
    if (ang > RAD(45.0f)) {
        ang = RAD(45.0f);
    }
    parts->ang.x += Muku2(parts->ang.x, ang + RAD(90.0f), PI / 128.0f);
    parts->ang.x = LIMIT_ANGLE(parts->ang.x);
}

static int Em3aGetDamage(cEm3a* em)
{
    u32 near = 0;
    int damage;

    if (em->dmg_info.yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    damage *= 5;
    return damage;
}

/* Looks for the first point of its round. */
static void Em3aPointInit(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    wk->point = NULL;
    if (pG->emi == NULL) {
        return;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 19) {
            continue;
        }
        if (p->field_0x16 == 0) {
            continue;
        }
        if (p->field_0x16 != em->field_0x4ca) {
            continue;
        }
        if (p->field_0x17 == 0) {
            wk->point = p;
            return;
        }
    }
}

/* When it is at its point it takes the next one, behind the last one the first. */
static bool Em3aPointMove(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->point == NULL) {
        return false;
    }
    if (SQ_DIST_XZ(&wk->point->pos, &em->pos) > 250000.0f) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 19) {
            continue;
        }
        if (p->field_0x16 == 0) {
            continue;
        }
        if (p->field_0x16 != em->field_0x4ca) {
            continue;
        }
        if (p->field_0x17 == wk->point->field_0x17 + 1) {
            wk->point = p;
            return true;
        }
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 19) {
            continue;
        }
        if (p->field_0x16 == 0) {
            continue;
        }
        if (p->field_0x16 != em->field_0x4ca) {
            continue;
        }
        if (p->field_0x17 == 0) {
            wk->point = p;
            return true;
        }
    }
    return false;
}

static void Em3aPropellerMove(cEm3a* em)
{
    cParts* parts;

    if (em->field_0x11d == 2) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    parts = em->getPartsPtr(5);
    parts->ang.y += RAD(30.0f);
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
    parts = em->getPartsPtr(7);
    parts->ang.y += RAD(30.0f);
    parts->ang.y = LIMIT_ANGLE(parts->ang.y);
}

/* Does it see or hear the player? */
static bool Em3aFindCk(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;
    float dist;

    if (wk->flag & 1) {
        return true;
    }
    if (em->pl_dist < 6250000.0f) {
        return true;
    }
    if (em->field_0x11d == 2) {
        dist = 5000.0f;
    } else {
        dist = 15000.0f;
    }
    if (ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI)) < RAD(30.0f) && em->pl_dist < dist * dist) {
        Vec pos;
        Vec to;

        cParts* parts;

        if (em->field_0x11d == 2) {
            parts = em->getPartsPtr(10);
        } else {
            parts = em->getPartsPtr(0);
        }
        pos = parts->world;
        to = pPL->pos;
        to.y += 1000.0f;
        if (EatMgr.hitCheck(pos, to, NULL, NULL, 0, 0) == 0) {
            return true;
        }
    }
    if (em->field_0x11d == 2) {
        return false;
    }
    if (em->dmg_info.isDamage()) {
        return true;
    }
    if (STA_CK(STATUS_FLAG_08) && em->pl_dist < 225000000.0f) {
        return true;
    }
    if (STA_CK(STATUS_FLAG_22) && pG->sound_kind == 2 && SQ_DIST(&em->pos, &pG->sound_pos) < 100000000.0f) {
        return true;
    }
    return false;
}

/* Is nothing between it and the player? */
static bool Em3aHitCk(cEm3a* em)
{
    Vec pos;
    Vec to;

    pos = em->pos;
    to = pPL->pos;
    pos.y += 200.0f;
    to.y += 1000.0f;
    if (EatMgr.hitCheck(pos, to, NULL, NULL, 0, 0)) {
        return false;
    }
    return true;
}

/* A shot of its gun; true when it has hit the player. */
static bool Em3aGunShoot(cEm3a* em)
{
    Vec pos;
    Vec to;
    ATK_INFO atk;
    Vec hit;
    Vec normal;
    Vec add;
    Vec ang;
    u32 attr;
    cParts* parts;
    YARARE_INFO* yarare;
    s16 hp;
    bool ret;

    EstSet(em, -1, NULL, NULL, 2, 3, 0, 0, em, NULL);
    SndCall(8, 1, &em->pos, em->id, 0, em);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    to.x = fRand1_1() * 5000.0f;
    to.y = fRand1_1() * 5000.0f;
    to.z = 50000.0f;
    parts = em->getPartsPtr(11);
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    PSMTXMultVec(parts->field_0x10, &to, &to);
    hp = em->hp;
    em->hp = 0;
    PlWepHitCheck2(NULL, &pos, &to, 0xC, 3, 6000.0f);
    yarare = EmAtkLineHitCk(&pos, &to, &hit, &normal, &attr);
    em->hp = hp;
    if (yarare == NULL) {
        ang.x = -Vu0Atan2f(normal.y, SQRTF(normal.x * normal.x + normal.z * normal.z));
        ang.y = Vu0Atan2f(normal.x, normal.z);
        ang.z = 0.0f;
        PSVECScale(&normal, &add, 30.0f);
        PSVECAdd(&hit, &add, &hit);
        EstSet(NULL, -1, &hit, &ang, 2, 4, 0, 0, NULL, NULL);
        Vec dir;
        PSVECSubtract(&hit, &pos, &dir);
        EspSetGatling(pos, dir);
        SndCall(6, 10, &hit, 0, 0, NULL);
        ret = false;
    } else {
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        SndCall(6, 21, &pPL->pos, 0, 0, pPL);
        QuakeExec(0, 0, 5, 22.0f, 2);
        EmPlBloodSet2(em, &em->pos, 1, 2, 7);
        atk = Em3a_atk;
        EmAtkSetDamagePL(yarare, &atk, &pos, &to);
        ret = true;
    }
    return ret;
}

static void Em3aMissileShoot(cEm3a* em)
{
    Vec pos;
    Vec ang;
    cObjMissile* missile;

    pos.x = 0.0f;
    pos.y = -101.0f;
    pos.z = -143.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    missile = SetHeliMissile(DataAdr(em->field_0x480, 9), DataAdr(em->field_0x480, 10), &pos, &ang, 1);
    if (missile) {
        missile->setParent(em, 9, 0);
        missile->setFire(NULL);
    }
}

/* Is Krauser in front of its gun? */
static bool Em3aAimCk(cEm3a* em)
{
    Mtx inv;
    Vec pos;

    PSMTXInverse(em->field_0x10, inv);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x39) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (!(e->be_flag & 2)) {
            continue;
        }
        PSMTXMultVec(inv, &e->pos, &pos);
        if (pos.x > -4000.0f && pos.x < 4000.0f && pos.z > 0.0f && pos.z < 30000.0f) {
            return true;
        }
        if (ABSF(Muku(&em->pos, &e->pos, em->ang.y, PI)) < RAD(45.0f) && pos.z > 0.0f && pos.z < 15000.0f) {
            return true;
        }
    }
    return false;
}

/* Is Krauser near it? */
static bool Em3aNearCk(cEm3a* em)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x39) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (SQ_DIST(&em->pos, &e->pos) < 16000000.0f) {
            return true;
        }
    }
    return false;
}

static void Em3aSeMove(cEm3a* em)
{
    EM3A_WORK* wk = &em->wk;

    if (em->field_0x11d == 2) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    if (wk->se_timer) {
        wk->se_timer--;
    } else {
        wk->se_timer = 29;
        wk->se = SndCall(8, 0, &em->pos, em->id, 0, em);
    }
}

void cEm3a::setAtkWait(int time)
{
    wk.atk_wait = time;
}
