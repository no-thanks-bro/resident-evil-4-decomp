/* The hen: picks at the ground, runs away, lays eggs. */
#include "flag.h"
#include "global.h"
#include "item_id.h"
#include "vu0math.h"
#include "em28.h"
#include "at_check.h"
#include "atari.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_set.h"
#include "em_wep.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sce_at.h"
#include "sub.h"

/* The functions of this file in their order; Em28_R1_01 = the state r_no[1] 1. */
void Em28Init(cEm* em);
static void Em28DamageCk(cEm28* em);
static void Em28_R0_Init(cEm28* em);
static void Em28_R0_Move(cEm28* em);
static void Em28_R1_00(cEm28* em);
static void Em28_R1_01(cEm28* em);
static void Em28_R1_02(cEm28* em);
static void Em28_R1_03(cEm28* em);
static void Em28_R0_Damage(cEm28* em);
static void Em28_R1_Dm_00(cEm28* em);
static void Em28_R0_Die(cEm28* em);
static void Em28_R1_Die_00(cEm28* em);
static void Em28_R1_Die_01(cEm28* em);
static bool Em28EscapeCk(cEm28* em);

typedef void (*Em28Func)(cEm28* em);

/* By r_no[0]. */
static Em28Func Em28_R0_tbl[] = { Em28_R0_Init, Em28_R0_Move, Em28_R0_Damage, Em28_R0_Die };

/* By r_no[1]. */
static Em28Func Em28_R1_tbl[] = { Em28_R1_00, Em28_R1_01, Em28_R1_02, Em28_R1_03 };

/* The same after a hit. */
static Em28Func Em28_R1_Dm_tbl[] = { Em28_R1_Dm_00 };

/* The same for its death. */
static Em28Func Em28_R1_Die_tbl[] = { Em28_R1_Die_00, Em28_R1_Die_01 };

static s16 Em28_parts_tbl[] = {
      0,   1,   2,   3,   4,   8,   9,  10,   5,   6,   7,  11,  15,  16,  17,  12,
     13,  14,  18,  19,  20,  21,  22,  15,  16,  17,  18,  23,  24,  25,  26,  27,
     28,  29,  30,
};

extern "C" void _prolog()
{
    EmInitFunc = Em28Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em28Init(cEm* em)
{
    em = EmMgr.cknew<cEm28>(em);
    em->motion.state |= 0x2200000;
    em->no_sca_fix = 1;
}

static void Em28DamageCk(cEm28* em)
{
    EM28_WORK* wk = &em->wk;

    if (em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            em->hp = 0;
            EmSetDie(em);
            wk->flag |= 0x40;
            if (wk->flag & 0x10) {
                em->r_no[0] = 3;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        switch (em->dmg_info.kind) {
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_KLAUSER_GRE_LIGHT:
            if (wk->flag & 0x10) {
                return;
            }
            if (Rnd() & 1) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return;
        }
        em->hp = 0;
        SndCall(8, 0, &em->pos, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        case WEP_KLAUSER_BLADE:
        default:
            EmDmBloodSet2(em, 0x20, 0, 0, 0, 0);
            EmDmBloodSet2(em, 0x20, 2, 0, 0, 0);
            break;
        case WEP_MINE:
            EmDmBloodSet2(em, 0x20, 0, 0, 0, 0);
            EmDmBloodSet2(em, 0x20, 2, 0, 0, 0);
            em->hp = 1;
            if (wk->flag & 0x10) {
                return;
            }
            if (Rnd() & 1) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return;
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            EmDmBloodSet2(em, 0x20, 0, 0, 0, 0);
            break;
        }
        if (em->hp <= 0) {
            EmSetDie(em);
            if (wk->flag & 0x10) {
                em->r_no[0] = 3;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (!(wk->flag & 0x10)) {
            if (Rnd() & 1) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
    }
}

void cEm28::move()
{
    EM28_WORK* w = &wk;
    float dist;

    if (r_no[0]) {
        Em28DamageCk(this);
    }
    w->flag &= ~0x1F;
    if (w->run_timer) {
        w->run_timer--;
    }
    Em28_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    partsWorldCalc();
    dist = SQRTF(SQ_DIST_XZ(&old_pos, &pos));
    EmAtCheck(this);
    atari_info.move();
    if (w->flag & 0x10) {
        SatMgr.checkAir(this, 0);
    } else {
        SatMgr.check(this, 0);
    }
    if (SQRTF(SQ_DIST_XZ(&pos, &old_pos)) < dist * 0.5f) {
        w->stop_time++;
    } else {
        w->stop_time = 0;
    }
}

static void Em28_R0_Init(cEm28* em)
{
    EM28_WORK* wk = &em->wk;

    switch (em->type) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 6)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    em->be_flag &= ~BE_FOOT_SHADOW;
    em->setStatus(EM_STATUS_3);
    em->setStatus(EM_STATUS_1);
    em->parts_tbl = (s32)Em28_parts_tbl;
    em->light_info.init2(0, 3, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 500.0f, 0.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 300.0f, 200.0f, 200.0f, 500.0f, 3, 0x2000, 10);
    em->setStatus(EM_STATUS_B);
    YarareInit(em, 0.0f, 0.0f, -130.0f, 200.0f, 100.0f, 3, 5);
    EspDataLoad(DataAdr(em->motion_data, 11), 0x20, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->run_timer = 0;
    wk->ctrl11 = GetCtrlCtrl11();
    wk->ctrl12 = GetCtrlCtrl12();
    wk->field_0x1d8 = 0;
    em->setStatus(EM_STATUS_5);
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    if (em->em_flag & 0x40000000) {
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    if (em->em_flag & 0x20000000) {
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 0, 5, 0);
    MotionMove(em, NULL);
    Em28_R0_Move(em);
}

static void Em28_R0_Move(cEm28* em)
{
    Em28_R1_tbl[em->r_no[1]](em);
}

/* It stands about, picks at the ground and sometimes lays an egg. */
static void Em28_R1_00(cEm28* em)
{
    EM28_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL) && (Rnd() & 1)) {
            if (Rnd() & 3) {
                em->r_no[2]++;
            } else if (!(em->em_flag & 0x80000000) && !(Rnd() & 3) && !(wk->flag & 0x20)) {
                em->r_no[2] = 6;
            } else {
                em->r_no[2] = 4;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), NULL, 10, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (Rnd() & 1) {
                em->r_no[2] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), NULL, 10, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (Rnd() & 1) {
                em->r_no[2] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), NULL, 10, 1, 0);
        wk->timer = 15;
        em->r_no[2]++;
    case 7:
        if (wk->timer && --wk->timer == 0) {
            Vec pos;
            cEmWep* egg;

            pos = em->pos;
            if (Rnd() & 7) {
                if (Rnd() % 3) {
                    egg = SetWeapon(DataAdr(em->motion_data, 7), DataAdr(em->motion_data, 8), &pos, &em->ang, 1);
                    if (egg) {
                        int at = SceAtCreateItemAt(pos, ITEM_CHICKEN_EGG, 0, -1, -1, NULL, -1);

                        SceAtSetItemModel(at, (cObj*)egg);
                        egg->setAtNo(at);
                    }
                } else {
                    egg = SetWeapon(DataAdr(em->motion_data, 7), DataAdr(em->motion_data, 9), &pos, &em->ang, 1);
                    if (egg) {
                        int at = SceAtCreateItemAt(pos, ITEM_BROWN_CHICKEN_EGG, 0, -1, -1, NULL, -1);

                        SceAtSetItemModel(at, (cObj*)egg);
                        egg->setAtNo(at);
                    }
                }
            } else {
                egg = SetWeapon(DataAdr(em->motion_data, 7), DataAdr(em->motion_data, 10), &pos, &em->ang, 1);
                if (egg) {
                    int at = SceAtCreateItemAt(pos, ITEM_GOLD_CHICKEN_EGG, 0, -1, -1, NULL, -1);

                    SceAtSetItemModel(at, (cObj*)egg);
                    egg->setAtNo(at);
                }
            }
            wk->flag |= 0x20;
            if (egg) {
                egg->setYarare(100.0f, 10.0f, NULL);
                egg->setEffDamage(0x20, 1);
                egg->setSeDamage(1, 6, em->id);
            }
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if ((pG->frame_cnt[0] & 3) == (em->list_no & 3)) {
        float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);

        if (floor < em->pos.y - 250.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
    Em28EscapeCk(em);
}

/* It walks. */
static void Em28_R1_01(cEm28* em)
{
    EM28_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 10, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 10, 5, 0);
        }
        wk->way_ang = fRand1_1() * PI;
        wk->timer = Rnd() % 5 + 3;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->way_ang, RAD(1.40625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->stop_time > 30) {
            wk->timer = 0;
        }
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if ((pG->frame_cnt[0] & 3) == (em->list_no & 3)) {
        float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);

        if (floor < em->pos.y - 250.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
    Em28EscapeCk(em);
}

/* It runs away from the player. */
static void Em28_R1_02(cEm28* em)
{
    EM28_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 16), EmMotion(em, 27), 3, 5, 0);
        wk->way_ang = GetXZAngle(&pPL->pos, &em->pos);
        wk->way_ang += fRand1_1() * RAD(90.0f);
        wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        wk->timer = Rnd() % 3 + 3;
        wk->turn_timer = Rnd() % 30 + 30;
        EstSet(NULL, -1, &em->getPartsPtr(0)->world, NULL, 0x20, 0, 0, 0, NULL, NULL);
        SndCall(8, 2, &em->pos, em->id, 0, em);
        if (!STA_CK(STATUS_FLAG_22)) {
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = em->pos;
            pG->sound_kind = 0;
        }
        em->r_no[3] = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (wk->turn_timer) {
            wk->turn_timer--;
        } else {
            wk->turn_timer = Rnd() % 15 + 15;
            wk->way_ang += fRand1_1() * RAD(45.0f);
            wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        }
        em->ang.y += Muku2(em->ang.y, wk->way_ang, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (wk->stop_time >= 4) {
            if (em->r_no[3]) {
                wk->way_ang += RAD(36.0f);
            } else {
                wk->way_ang -= RAD(36.0f);
            }
            wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        }
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if ((pG->frame_cnt[0] & 3) == (em->list_no & 3)) {
        float floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);

        if (floor < em->pos.y - 250.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
    Em28EscapeCk(em);
}

/* It jumps up and flies a little way. */
static void Em28_R1_03(cEm28* em)
{
    EM28_WORK* wk = &em->wk;
    Vec v;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 18), EmMotion(em, 28), 3, 1, 0);
        wk->way_ang = GetXZAngle(&pPL->pos, &em->pos);
        wk->way_ang += fRand1_1() * RAD(90.0f);
        wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        wk->timer = (Rnd() & 3) + 4;
        em->r_no[3] = Rnd() & 1;
        SndCall(8, 2, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if ((em->em_flag & 0x40000000) || (em->em_flag & 0x20000000)) {
            if (MotionMove(em, NULL)) {
                em->atari_info.off();
                if (em->em_flag & 0x40000000) {
                    SndCall(6, 0xB, &em->pos, em->id, 0, em);
                }
                if (em->em_flag & 0x20000000) {
                    SndCall(6, 0, &em->pos, em->id, 0, em);
                }
                em->r_no[2]++;
            }
        } else {
            em->ang.y += Muku2(em->ang.y, wk->way_ang, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            if (wk->stop_time >= 4) {
                if (em->r_no[3]) {
                    wk->way_ang += RAD(11.25f);
                } else {
                    wk->way_ang -= RAD(11.25f);
                }
                wk->way_ang = LIMIT_ANGLE(wk->way_ang);
            }
            if (MotionMove(em, NULL)) {
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 29), 3, 4, 0);
        if ((em->em_flag & 0x40000000) || (em->em_flag & 0x20000000)) {
            wk->speed.x = 0.0f;
            wk->speed.y = 100.0f;
            wk->speed.z = 150.0f;
        } else {
            wk->speed.x = 0.0f;
            wk->speed.y = fRand0_1() * 100.0f + 150.0f;
            wk->speed.z = fRand0_1() * 50.0f + 150.0f;
        }
        EstSet(NULL, -1, &em->getPartsPtr(0)->world, NULL, 0x20, 0, 0, 0, NULL, NULL);
        if (!STA_CK(STATUS_FLAG_22)) {
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = em->pos;
            pG->sound_kind = 0;
        }
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x10;
        if (!(em->em_flag & 0x40000000) && !(em->em_flag & 0x20000000)) {
            em->ang.y += Muku2(em->ang.y, wk->way_ang, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (wk->stop_time >= 4) {
            wk->way_ang += RAD(5.625f);
            wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        }
        wk->speed.y -= 15.0f;
        PSMTXMultVecSR(em->mat, &wk->speed, &v);
        PSVECAdd(&em->pos, &v, &em->pos);
        if (wk->speed.y < 0.0f) {
            float floor;

            v = em->pos;
            v.y = em->old_pos.y;
            floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
                wk->speed.y = 0.0f;
                em->r_no[2]++;
            }
        }
        MotionMove(em, NULL);
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 20), EmMotion(em, 30), 3, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if ((em->em_flag & 0x40000000) || (em->em_flag & 0x20000000)) {
                em->atari_info.on();
            }
            em->em_flag &= ~0x40000000;
            em->em_flag &= ~0x20000000;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em28EscapeCk(em);
}

static void Em28_R0_Damage(cEm28* em)
{
    EM28_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em28_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em28_R1_Dm_00(cEm28* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em28_R0_Die(cEm28* em)
{
    EM28_WORK* wk = &em->wk;

    em->motion.state &= ~0x2000000;
    wk->flag |= 8;
    Em28_R1_Die_tbl[em->r_no[1]](em);
}

/* On the ground. */
static void Em28_R1_Die_00(cEm28* em)
{
    EM28_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->clearStatus(EM_STATUS_5);
        switch (Rnd() % 3) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 3, 1, 0);
            break;
        case 1:
            em->ang.y += Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
            MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 3, 1, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 26), NULL, 3, 1, 0);
            break;
        }
        wk->timer = 14;
        em->atari_info.flag &= ~0x200;
        em->r_no[2]++;
    case 1:
        if (wk->flag & 0x40) {
            for (cModelInfo* info = em->model_info; info; info = info->next_info) {
                if (info->color.r > 0x20) {
                    info->color.r -= 0x20;
                }
                info->color.g = info->color.r;
                info->color.b = info->color.r;
            }
        }
        if (wk->timer && --wk->timer == 0) {
            SndCall(8, 1, &em->getPartsPtr(0)->world, em->id, 0, em);
        }
        if (MotionMove(em, NULL)) {
            em->setStatus(EM_STATUS_8);
            EmSetDropItem(em);
            em->r_no[2]++;
        }
        break;
    }
}

/* In the air. */
static void Em28_R1_Die_01(cEm28* em)
{
    EM28_WORK* wk = &em->wk;
    Vec v;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (wk->flag & 0x40) {
            for (cModelInfo* info = em->model_info; info; info = info->next_info) {
                if (info->color.r > 0x20) {
                    info->color.r -= 0x20;
                }
                info->color.g = info->color.r;
                info->color.b = info->color.r;
            }
        }
        wk->flag |= 0x10;
        wk->speed.y -= 15.0f;
        PSMTXMultVecSR(em->mat, &wk->speed, &v);
        PSVECAdd(&em->pos, &v, &em->pos);
        if (wk->speed.y < 0.0f) {
            float floor;

            v = em->pos;
            v.y = em->old_pos.y;
            floor = SatMgr.getFloor(&v, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
                wk->speed.y = 0.0f;
                em->r_no[2]++;
            }
        }
        MotionMove(em, NULL);
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 22), NULL, 3, 1, 0);
        em->clearStatus(EM_STATUS_5);
        em->atari_info.flag &= ~0x200;
        SndCall(8, 1, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 3:
        if (wk->flag & 0x40) {
            for (cModelInfo* info = em->model_info; info; info = info->next_info) {
                if (info->color.r > 0x20) {
                    info->color.r -= 0x20;
                }
                info->color.g = info->color.r;
                info->color.b = info->color.r;
            }
        }
        if (MotionMove(em, NULL)) {
            em->setStatus(EM_STATUS_8);
            EmSetDropItem(em);
            em->r_no[2]++;
        }
        break;
    }
}

/* Does something frighten it: a noise, a shot or the player close to it? */
static bool Em28EscapeCk(cEm28* em)
{
    EM28_WORK* wk = &em->wk;
    bool escape;

    if (wk->flag & 0x10) {
        return false;
    }
    if (wk->run_timer) {
        return false;
    }
    if (em->em_flag & 0x40000000) {
        return false;
    }
    if (em->em_flag & 0x20000000) {
        return false;
    }
    escape = false;
    if (STA_CK(STATUS_FLAG_22)) {
        float dis;
        float r;

        switch (pG->sound_kind) {
        case 0:
        default:
            r = 10000.0f;
        case 1:
            r = 15000.0f;
        }
        dis = SQ_DIST(&em->pos, &pG->sound_pos);
        if (dis < r * r) {
            escape = true;
        }
    }
    if (STA_CK(STATUS_FLAG_08) && em->pl_dist < 100000000.0f) {
        escape = true;
    }
    if (em->pl_dist < 4000000.0f) {
        escape = true;
    }
    if (!escape) {
        return false;
    }
    if (Rnd() & 3) {
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    wk->run_timer = Rnd() % 15 + 15;
    return true;
}
