#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em24.h"
#include "at_check.h"
#include "atari.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "em_wep.h"
#include "espgen42.h"
#include "est.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sce_at.h"
#include "sub.h"

/* The functions of this file in their order; Em24_R1_01 = the state r_no[1] 1. */
void Em24Init(cEm* em);
static void Em24DamageCk(cEm24* em);
static void Em24_R0_Init(cEm24* em);
static void Em24_R0_Move(cEm24* em);
static void Em24_R1_00(cEm24* em);
static void Em24_R1_01(cEm24* em);
static void Em24_R1_02(cEm24* em);
static void Em24_R1_03(cEm24* em);
static void Em24_R0_Damage(cEm24* em);
static void Em24_R0_Die(cEm24* em);
static bool Em24AtkHitCk(cEm24* em, Vec* pos, Vec* old_pos, u32 type);
static void Em24SetSlope(cEm24* em);

typedef void (*Em24Func)(cEm24* em);

/* By r_no[0]. */
static Em24Func Em24_R0_tbl[] = { Em24_R0_Init, Em24_R0_Move, Em24_R0_Damage, Em24_R0_Die };

/* By r_no[1]. */
static Em24Func Em24_R1_tbl[] = { Em24_R1_00, Em24_R1_01, Em24_R1_02, Em24_R1_03 };

/* Its bite. */
static ATK_INFO Em24_atk[] = {
    { 500.0f, 8, 100, 4, 10 },
};

extern "C" void _prolog()
{
    EmInitFunc = Em24Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em24Init(cEm* em)
{
    em = EmMgr.cknew<cEm24>(em);
    em->motion.state |= 0x2200000;
}

static void Em24DamageCk(cEm24* em)
{
    EM24_WORK* wk = &em->wk;

    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case 1:
        case 4:
        case 5:
        case 7:
            em->hp = 0;
            em->dmg_info.time = 0x80;
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (em->dmg_info.kind == 0x14 || em->dmg_info.kind == 0x16 || em->dmg_info.kind == 0x17 || em->dmg_info.kind == 0x2A
            || em->dmg_info.kind == 0xE || em->dmg_info.kind == 0x19 || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
            return;
        }
        SndCall(8, 8, &em->pos, em->id, 0, em);
        if (wk->flag & 0x20) {
            EmDmBloodSet2(em, 0x1C, 2, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x1C, 0, 0, 0, 0);
        }
        em->hp = 0;
        em->dmg_info.time = 0x80;
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void cEm24::move()
{
    EM24_WORK* w = &wk;
    float dist;
    float water;

    if (r_no[0]) {
        Em24DamageCk(this);
    }
    w->flag &= ~4;
    Em24_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    Em24SetSlope(this);
    partsWorldCalc();
    w->flag &= ~0x20;
    if (w->flag & 0x10) {
        return;
    }
    dist = SQRTF(SQ_DIST_XZ(&old_pos, &pos));
    EmAtCheck(this);
    atari_info.move();
    if (hp > 0) {
        if (w->flag & 4) {
            SatMgr.checkAir(this, 0);
        } else {
            pos.y = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
            if (GetWaterHeight(pos, &water) && pos.y < water) {
                w->flag |= 0x20;
                pos.y = water;
                if (hp > 0) {
                    if (w->water_timer) {
                        w->water_timer--;
                    } else {
                        w->water_timer = 2;
                        EstSet(this, -1, NULL, NULL, 0x1C, 4, 0, 0, this, NULL);
                    }
                }
            }
            SatMgr.checkAir(this, 0);
        }
    }
    if (SQRTF(SQ_DIST_XZ(&pos, &old_pos)) < dist * 0.5f) {
        w->stop_time++;
    } else {
        w->stop_time = 0;
    }
}

static void Em24_R0_Init(cEm24* em)
{
    EM24_WORK* wk = &em->wk;
    float scale;

    if (em->modelInit(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 6)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    scale = Rnd() * 0.15f / 256.0f + 1.1f;
    em->sca.x = scale;
    em->sca.y = scale;
    em->sca.z = scale;
    EspDataLoad(DataAdr(em->field_0x480, 4), 0x1C, ESP_DATALOAD_FLG_0);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 1000.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, -50.0f, 0.0f, 350.0f, 150.0f, 150.0f, 100.0f, 1, 0x2000, 10);
    em->atari_info.offOba();
    em->setStatus(EM_STATUS_1);
    em->be_flag &= ~0x10;
    em->setStatus(EM_STATUS_B);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 50.0f, 50.0f, 1, 5);
    YarareAdd(em, &wk->field_0x40, 0.0f, 0.0f, 0.0f, 50.0f, 50.0f, 3, 5);
    YarareAdd(em, &wk->field_0x80, 0.0f, 0.0f, 0.0f, 50.0f, 50.0f, 6, 5);
    YarareAdd(em, &wk->field_0xc0, 0.0f, 0.0f, 0.0f, 50.0f, 50.0f, 8, 5);
    YarareAdd(em, &wk->field_0x100, 0.0f, 0.0f, 0.0f, 50.0f, 50.0f, 10, 5);
    YarareAdd(em, &wk->field_0x140, 0.0f, 0.0f, 0.0f, 50.0f, 50.0f, 12, 5);
    wk->flag = 0;
    wk->stop_time = 0;
    wk->water_timer = 2;
    wk->slope.x = 0.0f;
    wk->slope.y = 0.0f;
    wk->slope.z = 0.0f;
    if (em->field_0x4bd) {
        /* FAKE: the number of the state in a variable, only here */
        int no = 1;

        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        em->r_no[0] = no;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    Em24_R0_Move(em);
}

static void Em24_R0_Move(cEm24* em)
{
    Em24_R1_tbl[em->r_no[1]](em);
}

/* It waits where it cannot be seen, then jumps at the player. */
static void Em24_R1_00(cEm24* em)
{
    EM24_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 0, 5, 0);
        em->atari_info.off();
        wk->timer = 45;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI);
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            em->dmg_info.time = 2;
        } else if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 24), 3, 1, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = -100.0f;
        wk->speed.z = 200.0f;
        wk->field_0x20 = 0;
        wk->atk_hit = 0;
        SndCall(8, 4, &em->pos, em->id, 0, em);
        EstSet(em, -1, NULL, NULL, 0x1C, 5, 0, 0, em, NULL);
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 2;
        if (em->motion.field_0xcc & 1) {
            cParts* parts = em->getPartsPtr(5);

            Em24AtkHitCk(em, &parts->world, &parts->field_0xa0, 0);
        }
        if (!(em->motion.field_0xcc & 0x80)) {
            Vec speed;
            float floor;

            em->atari_info.onSca();
            PSMTXMultVecSR(em->field_0x10, &wk->speed, &speed);
            PSVECAdd(&em->pos, &speed, &em->pos);
            wk->speed.y -= 20.0f;
            floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
                wk->speed.y = 0.0f;
                if (MotionMove(em, NULL)) {
                    wk->field_0x20 = 1;
                }
                if (wk->field_0x20) {
                    em->atari_info.onSca();
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x20 = 1;
        }
        break;
    }
}

/* It lies there until the player comes. */
static void Em24_R1_01(cEm24* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->pl_dist < 9000000.0f) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It creeps away from the player. */
static void Em24_R1_02(cEm24* em)
{
    EM24_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 3, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 3, 5, 0);
        }
        wk->field_0x20 = Rnd() % 3;
        wk->way_ang = GetXZAngle(&pPL->pos, &em->pos);
        wk->way_ang += fRand1_1() * RAD(90.0f);
        wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        wk->timer = Rnd() % 3 + 3;
        wk->turn_timer = Rnd() % 30 + 30;
        wk->stop_time = 0;
        em->r_no[2]++;
    case 1:
        if (wk->turn_timer) {
            wk->turn_timer--;
        } else {
            wk->turn_timer = Rnd() % 15 + 15;
            wk->way_ang += fRand1_1() * RAD(45.0f);
            wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        }
        em->ang.y += Muku2(em->ang.y, wk->way_ang, RAD(1.40625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL) && wk->stop_time >= 2) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 3, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 3, 1, 0);
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    }
}

/* It raises itself and looks at the player. */
static void Em24_R1_03(cEm24* em)
{
    EM24_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 3, 5, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 3, 5, 0);
        wk->timer = Rnd() % 90 + 90;
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.8125f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 18), NULL, 3, 5, 0);
        em->r_no[2]++;
    case 5:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.8125f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em24_R0_Damage(cEm24* em)
{
    em->r_no[0] = 1;
    em->r_no[1] = 2;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

/* It dies, fades away and leaves an egg. */
static void Em24_R0_Die(cEm24* em)
{
    EM24_WORK* wk = &em->wk;

    em->motion.state &= ~0x2000000;
    switch (em->r_no[1]) {
    case 0:
        em->atari_info.offSca();
        if (wk->flag & 0x20) {
            em->r_no[3] = 1;
        } else {
            em->r_no[3] = 0;
        }
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 3, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x1C, 7, 0, 0, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 19), NULL, 3, 1, 0);
        }
        EmSetDie(em);
        em->r_no[1]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[1]++;
        }
        break;
    case 2: {
        u32 model;
        u32 tex;
        u16 item;
        Vec pos;
        cEmWep* egg;

        wk->timer = 60;
        if (em->r_no[3]) {
            EstSet(em, -1, NULL, NULL, 0x1C, 3, 0, 0, em, NULL);
        } else {
            EstSet(em, -1, NULL, NULL, 0x1C, 1, 0, 0, em, NULL);
        }
        pos = em->pos;
        switch (Rnd() & 0xF) {
        default:
            model = DataAdr(em->field_0x480, 25);
            tex = DataAdr(em->field_0x480, 26);
            item = 8;
            break;
        case 12:
        case 13:
        case 14:
            model = DataAdr(em->field_0x480, 25);
            tex = DataAdr(em->field_0x480, 27);
            item = 9;
            break;
        case 15:
            model = DataAdr(em->field_0x480, 25);
            tex = DataAdr(em->field_0x480, 28);
            item = 10;
            break;
        }
        egg = SetWeapon(model, tex, &pos, &em->ang, 1);
        if (egg) {
            int at = SceAtCreateItemAt(pos, item, 0, -1, -1, NULL, -1);

            SceAtSetItemModel(at, (cObj*)egg);
            egg->setAtNo(at);
            egg->setYarare(100.0f, 10.0f, NULL);
            egg->setEffDamage(0x1C, 0x1F);
            egg->setSeDamage(8, 12, em->id);
        }
        SndCall(8, 15, &em->pos, em->id, 0, em);
        em->r_no[1]++;
    }
    case 3:
        em->pos.y -= 2.0f;
        if (wk->timer) {
            em->field_0x188 -= 0.05f;
            if (em->field_0x188 < 0.0f) {
                em->field_0x188 = 0.0f;
                em->be_flag &= ~2;
                em->be_flag |= 0x4000;
                em->r_no[1]++;
                wk->flag |= 0x10;
                break;
            }
        }
        MotionMove(em, NULL);
        break;
    case 4:
        break;
    }
}

static bool Em24AtkHitCk(cEm24* em, Vec* pos, Vec* old_pos, u32 type)
{
    EM24_WORK* wk = &em->wk;
    int hit;

    if (wk->atk_hit) {
        return false;
    }
    hit = EmAtkHitCk(&Em24_atk[type], pos, old_pos, 1);
    if (hit) {
        wk->atk_hit = 1;
        if (hit & 1) {
            EmPlBloodSet2(em, pos, 1, 0x1C, 6);
            QuakeExec(0, 0, 5, 22.0f, 2);
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            return true;
        }
    }
    return false;
}

/* It lies as the ground does between its head and its tail. */
static void Em24SetSlope(cEm24* em)
{
    EM24_WORK* wk = &em->wk;

    if (em->hp > 0) {
        Vec front;
        Vec back;
        Mtx mat;
        float water;
        float front_y;
        float back_y;
        float ang;

        front.x = 0.0f;
        front.y = 1000.0f;
        front.z = 200.0f;
        back.x = 0.0f;
        back.y = 1000.0f;
        back.z = -200.0f;
        PSMTXMultVec(em->field_0x10, &front, &front);
        PSMTXMultVec(em->field_0x10, &back, &back);
        front_y = SatMgr.getFloor(&front, NULL, 600.0f, 100000.0f, 0);
        if (GetWaterHeight(front, &water) && front_y < water) {
            front_y = water;
        }
        back_y = SatMgr.getFloor(&back, NULL, 600.0f, 100000.0f, 0);
        if (GetWaterHeight(back, &water) && back_y < water) {
            back_y = water;
        }
        if (front_y == -100000.0f) {
            front_y = em->pos.y;
        }
        if (back_y == -100000.0f) {
            back_y = em->pos.y;
        }
        front_y -= back_y;
        if (front_y > 400.0f) {
            front_y = 400.0f;
        }
        if (front_y < -400.0f) {
            front_y = -400.0f;
        }
        ang = -Vu0Atan2f(front_y, SQRTF(SQ_DIST_XZ(&front, &back)));
        wk->slope.x = wk->slope.x * 0.95f + ang * 0.05f;
        RotMatrix(mat, wk->slope);
        PSMTXConcat(em->field_0x10, mat, em->field_0x10);
        TransMatrix(em->field_0x10, em->pos);
    }
}
