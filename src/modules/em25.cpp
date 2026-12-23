/* The parasite that sits on the neck of an enemy or walks on its own. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em25.h"
#include "atari.h"
#include "at_check.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "esp_call.h"
#include "est.h"
#include "game.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "obj01.h"
#include "obj08.h"
#include "obj16.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"

/* The functions of this file in their order; Em25_R1_02 = the state r_no[1] 2, Em25_R1_ck_02 what is checked before it. */
void Em25Init(cEm* em);
static void Em25DamageCk(cEm25* em);
static void Em25_R0_Init(cEm25* em);
static void Em25_R0_Move(cEm25* em);
static void Em25_R1_ck_none(cEm25* em);
static void Em25_R1_00(cEm25* em);
static void Em25_R1_01(cEm25* em);
static void Em25_R1_02(cEm25* em);
static void Em25_R1_03(cEm25* em);
static void Em25_R1_04(cEm25* em);
static void Em25_R1_05(cEm25* em);
static void Em25_R1_ck_06(cEm25* em);
static void Em25_R1_06(cEm25* em);
static void Em25_R1_07(cEm25* em);
static void Em25PlCatch_00(cPlayer* pl);
static void Em25_R1_08(cEm25* em);
static void Em25_R1_09(cEm25* em);
static void Em25_R1_0A(cEm25* em);
static void Em25_R1_0B(cEm25* em);
static void Em25_R0_Damage(cEm25* em);
static void Em25_R1_Dm_00(cEm25* em);
static void Em25_R1_Dm_01(cEm25* em);
static void Em25_R1_Dm_02(cEm25* em);
static void Em25_R1_Dm_03(cEm25* em);
static void Em25_R1_Dm_04(cEm25* em);
static void Em25_R0_Die(cEm25* em);
static void Em25_R1_Die_00(cEm25* em);
static void Em25_R1_Die_01(cEm25* em);
static void Em25_R1_Die_02(cEm25* em);
static void Em25ParentMove(cEm25* em);
static bool Em25AtkHitCk(cEm25* em, u32 atk_no, u32 parts_no);
static bool Em25CatchCk(cEm25* em);
static void Em25ScaleMove(cEm25* em);
static void Em25RouteCk(cEm25* em);
static int Em25GetDamage(cEm25* em);
static void Em25TentacleSet(cEm25* em);
static void Em25TentacleClear(cEm25* em);
static void Em25BloodSet(cEm25* em);
static void Em25PlHeadBreak();
static void Em25PoisonSet(cEm25* em);

typedef void (*Em25Func)(cEm25* em);

/* By r_no[0]. */
static Em25Func Em25_R0_tbl[] = {
    Em25_R0_Init, Em25_R0_Move, Em25_R0_Damage, Em25_R0_Die, (Em25Func)Em_R0_Scenario,
};

/* By r_no[1]: the check, then the state. */
static Em25Func Em25_R1_tbl[] = {
    Em25_R1_ck_none, Em25_R1_00,
    Em25_R1_ck_none, Em25_R1_01,
    Em25_R1_ck_none, Em25_R1_02,
    Em25_R1_ck_none, Em25_R1_03,
    Em25_R1_ck_none, Em25_R1_04,
    Em25_R1_ck_none, Em25_R1_05,
    Em25_R1_ck_06, Em25_R1_06,
    Em25_R1_ck_none, Em25_R1_07,
    Em25_R1_ck_none, Em25_R1_08,
    Em25_R1_ck_none, Em25_R1_09,
    Em25_R1_ck_none, Em25_R1_0A,
    Em25_R1_ck_none, Em25_R1_0B,
};

/* The same after a hit. */
static Em25Func Em25_R1_Dm_tbl[] = {
    Em25_R1_Dm_00, Em25_R1_Dm_01, Em25_R1_Dm_02, Em25_R1_Dm_03, Em25_R1_Dm_04,
};

/* The same for its death. */
static Em25Func Em25_R1_Die_tbl[] = { Em25_R1_Die_00, Em25_R1_Die_01, Em25_R1_Die_02 };

static s16 Em25_parts_tbl[] = {
    0, 1, 2, 3, 6, 7, 4, 5, 10, 11, 8, 9, 13, 12, 16, 17,
    14, 15, 19, 18, 22, 23, 20, 21, 25, 24, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
};

static ATK_INFO Em25_atk_tbl[] = {
    { 300.0f, 8, 500, 4, 10 },
    { 500.0f, 8, 800, 0, 10 },
};

/* Its poison. */
static ATK_INFO Em25_atk_poison = { 500.0f, 8, 800, 0, 10 };

extern "C" void _prolog()
{
    EmInitFunc = Em25Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em25Init(cEm* em)
{
    em = EmMgr.cknew<cEm25>(em);
}

static void Em25DamageCk(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    if ((em->be_flag & BE_TRANS) && !em->dmg_info.isDamage() && wk->parent == NULL && em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            if (wk->fire_time == 0) {
                wk->fire_time = 120;
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            break;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN || em->dmg_info.kind == WEP_EGG_GOLD) {
            return;
        }
        em->dmg_info.time = 1;
        if (em->dmg_info.kind == WEP_KNIFE) {
            em->dmg_info.time = 0x11;
        }
        Em25BloodSet(em);
        wk->hit_num++;
        if (wk->hit_num >= 4) {
            wk->hit_num = 0;
        }
        LifeDownSet(em, Em25GetDamage(em), 0);
        SndCall(8, 11, &em->pos, em->id, 0, em);
        if (em->hp <= 0) {
            switch (wk->mode) {
            case 0:
            default:
                em->be_flag &= ~BE_NO_ITEM;
                EmSetDieCnt(em);
                em->r_no[0] = 3;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 1:
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                em->hp = 1;
                wk->die = 1;
                break;
            }
        } else if (!(wk->flag & 8)) {
            switch (wk->mode) {
            case 0:
            default:
                if (!(Rnd() & 1)) {
                    if (Rnd() & 3) {
                        em->r_no[0] = 2;
                        em->r_no[1] = 2;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 2;
                        em->r_no[1] = 3;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                }
                break;
            case 1:
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
    }
}

void cEm25::move()
{
    cEm25* em = this;
    EM25_WORK* wk = &em->wk;

    if (em->r_no[0] && wk->parent && !wk->parent->isAlive()) {
        wk->parent = NULL;
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    em->be_flag &= ~0x4000;
    em->motion.state &= ~0x40000000;
    Em25DamageCk(em);
    wk->flag &= ~0x2F;
    if (!DBG_CK(DEBUG_FLAG_4E)) {
        if (wk->life_time) {
            wk->life_time--;
        }
    }
    if (wk->atk_wait) {
        wk->atk_wait--;
    }
    if (pPL->dmg_info.isDamage()) {
        wk->atk_wait = 120;
    }
    if (wk->fire_time) {
        wk->fire_time--;
    }
    if (wk->oba_time) {
        wk->oba_time--;
        if (wk->oba_time == 0) {
            em->atari_info.flag &= ~4;
        }
    }
    Em25RouteCk(em);
    Em25_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    em->partsWorldCalc();
    Em25ScaleMove(em);
    if (wk->mode == 0 && em->hp > 0) {
        EmAtCheck(em);
        em->atari_info.move();
        SatMgr.check(em, 0);
    }
    if (em->hp > 0 || wk->parent) {
        if (wk->se_timer) {
            wk->se_timer--;
        } else {
            wk->se_timer = 30;
            if (wk->parent) {
                SndCall(8, 26, &wk->parent->pos, em->id, 0, em);
            } else {
                SndCall(8, 8, &em->pos, em->id, 0, em);
            }
        }
        if (wk->parent) {
            if (wk->eff_timer) {
                wk->eff_timer--;
            } else {
                wk->eff_timer = 2;
                EstSet(em, -1, NULL, NULL, 0x1D, 11, 0, 0, em, NULL);
            }
        }
    }
    if (STA_CK(STATUS_FLAG_25)) {
        light_info.flag = 0x80;
    } else {
        light_info.flag = 2;
    }
}

static void Em25_R0_Init(cEm25* em)
{
    em->route_ck = 1;
    EM25_WORK* wk = &em->wk;

    if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    em->setStatus(EM_STATUS_B);
    em->parts_tbl = (s32)Em25_parts_tbl;
    EspDataLoad(DataAdr(em->motion_data, 7), 0x1D, ESP_DATALOAD_FLG_0);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, 500.0f, 0.0f, 350.0f, 350.0f, 350.0f, 1000.0f, 1, 0x2000, 10);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 300.0f, 200.0f, 2, 1);
    YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 100.0f, 100.0f, 29, 1);
    YarareAdd(em, &wk->yarare[1], 0.0f, 0.0f, 0.0f, 100.0f, 100.0f, 30, 1);
    YarareAdd(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 100.0f, 100.0f, 31, 1);
    wk->flag = 0;
    wk->parent = NULL;
    wk->parent_parts = 0;
    wk->hit_num = 0;
    wk->scale_y = 1.0f;
    wk->die = 0;
    wk->field_0x47c = 0;
    wk->eff_timer = 0;
    wk->atk_wait = 0;
    wk->atk_enable = 0;
    wk->oba_time = 0;
    for (u32 i = 0; i < 3; i++) {
        wk->tentacle[i] = NULL;
    }
    wk->eff_id = 0x47;
    switch (em->set_no) {
    case 0:
    default:
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->mode = 0;
        break;
    case 1:
        em->setStatus(EM_STATUS_5);
        wk->life_time = 900;
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        EstSet(em, -1, NULL, NULL, 0x1D, 2, 0, wk->eff_id, em, NULL);
        Em25TentacleSet(em);
        break;
    }
    Em25_R0_Move(em);
}

static void Em25_R0_Move(cEm25* em)
{
    Em25_R1_tbl[em->r_no[1] * 2](em);
    Em25_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em25_R1_ck_none(cEm25* em)
{
}

/* Not to be seen, waits for its use. */
static void Em25_R1_00(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0: {
        cModelInfo* info;
        cParts* parts;

        MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        em->be_flag &= ~BE_TRANS;
        em->be_flag &= ~BE_NO_ITEM;
        em->hp = 0;
        wk->parent = NULL;
        wk->die = 0;
        em->atari_info.off();
        em->setStatus(EM_STATUS_1);
        em->be_flag &= ~BE_FOOT_SHADOW;
        wk->scale_y = 1.0f;
        for (info = em->model_info; info; info = info->next_info) {
            info->color.r = 0xFF;
            info->color.g = 0xFF;
            info->color.b = 0xFF;
        }
        for (parts = em->parts; parts; parts = parts->next_parts) {
            parts->sca.x = 1.0f;
            parts->sca.y = 1.0f;
            parts->sca.z = 1.0f;
        }
        wk->scale_y = 1.0f;
        em->r_no[2]++;
        break;
    }
    case 1:
        em->be_flag |= 0x4000;
        break;
    }
}

/* Comes out on its own. */
static void Em25_R1_01(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0: {
        cParts* parts;

        em->sca.x = 1.0f;
        em->sca.y = 1.0f;
        em->sca.z = 1.0f;
        em->alpha = 1.0f;
        em->hp = em->max_hp;
        em->be_flag |= BE_TRANS;
        RotMatrix(em->mat, em->ang);
        TransMatrix(em->mat, em->pos);
        TransMatrix(em->mat, em->sca);
        MotionSetCore(em, &em->motion, EmMotion(em, 38), EmMotion(em, 46), 0, 1, 0);
        for (parts = em->parts; parts; parts = parts->next_parts) {
            parts->sca.x = 1.0f;
            parts->sca.y = 1.0f;
            parts->sca.z = 1.0f;
        }
        em->setStatus(EM_STATUS_5);
        em->atari_info.on();
        em->clearStatus(EM_STATUS_1);
        wk->scale_y = 1.0f;
        wk->life_time = 900;
        EstSet(em, -1, NULL, NULL, 0x1D, 2, 0, wk->eff_id, em, NULL);
        Em25TentacleSet(em);
        em->r_no[2]++;
    }
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Stands. */
static void Em25_R1_02(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), NULL, 5, 5, 0);
        if (wk->atk_wait < 30) {
            wk->atk_wait = Rnd() % 30 + 30;
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (pG->pl_life <= 0) {
            break;
        }
        if (wk->target_ang_abs > RAD(70.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->atk_wait) {
            break;
        }
        if (em->pl_dist < 4000000.0f && wk->target_ang_abs < RAD(30.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist > 25000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (wk->life_time == 0) {
        em->hp = 0;
        em->be_flag |= BE_NO_ITEM;
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Goes to the player. */
static void Em25_R1_03(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 27), 5, 5, 0);
        wk->timer = Rnd() % 5 + 5;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, PI / 32.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (em->pl_dist < 4000000.0f && wk->target_ang_abs < RAD(30.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->target_ang_abs > RAD(70.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (wk->life_time == 0) {
        em->hp = 0;
        em->be_flag |= BE_NO_ITEM;
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* The same, faster. */
static void Em25_R1_04(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 28), EmMotion(em, 29), 5, 5, 0);
        wk->timer = Rnd() % 3 + 2;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, PI / 32.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (em->pl_dist < 4000000.0f && wk->target_ang_abs < RAD(30.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->target_ang_abs > RAD(70.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (wk->life_time == 0) {
        em->hp = 0;
        em->be_flag |= BE_NO_ITEM;
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Turns to the player. */
static void Em25_R1_05(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (Muku(&em->pos, &pPL->pos, em->ang.y, PI) < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 30), EmMotion(em, 31), 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 30), EmMotion(em, 31), 5, 0x41, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI)) > RAD(70.0f)) {
                em->r_no[2] = 0;
            } else if (em->pl_dist > 9000000.0f) {
                if (em->pl_dist > 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 3;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (wk->life_time == 0) {
        em->hp = 0;
        em->be_flag |= BE_NO_ITEM;
        em->r_no[0] = 3;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em25_R1_ck_06(cEm25* em)
{
    if ((em->motion.seq_flag & 1) && Em25CatchCk(em)) {
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Jumps at the player. */
static void Em25_R1_06(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 38), EmMotion(em, 46), 5, 1, 0);
        wk->timer = 10;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 32.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It has the player: he shakes it off, or it kills him. */
static void Em25_R1_07(cEm25* em)
{
    EM25_WORK* wk = &em->wk;
    int end;

    wk->oba_time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 39), NULL, 0, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x1D, 3, 0, 0, em, NULL);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -150.0f, 0.0f, 628.0f, Em25PlCatch_00);
        PlGachaInit();
        SndCall(8, 18, &em->pos, em->id, 0, em);
        wk->timer = 50;
        wk->hokan = 10;
        em->r_no[3] = Rnd() & 3;
        wk->se = 0;
        em->r_no[2]++;
    case 1:
        em->dmg_info.set(0, 10);
        PlGachaMove();
        if (wk->hokan) {
            wk->hokan--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            em->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            em->atari_info.on();
            wk->atk_wait = 60;
            em->dmg_info.time = 10;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.seq_frame > 20.0f - 0.3f && em->motion.seq_frame < 20.0f + 0.3f) {
            if (pG->pl_type == 2) {
                wk->se = SndCall(1, 0x39, &em->pos, em->id, 0, em);
            } else {
                wk->se = SndCall(8, 0x13, &em->pos, em->id, 0, em);
            }
        }
        if (wk->timer) {
            wk->timer--;
            LifeDownSet2(pPL, 5, 0, 1);
            if (wk->timer == 0) {
                if (PlGachaGet() < 15) {
                    LifeDownSet2(pPL, 500, 0, 1);
                }
                if (pG->pl_life <= 1) {
                    pG->pl_life = 0;
                    em->r_no[2]++;
                } else {
                    SndStop(wk->se, 0);
                    if (pG->pl_type == 2) {
                        SndCall(1, 0x35, &em->pos, em->id, 0, em);
                    } else {
                        SndCall(8, 0x14, &em->pos, em->id, 0, em);
                    }
                }
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 43), NULL, 0, 1, 0);
        SndStop(wk->se, 0);
        PlSetDamageSe(13);
        EmCatchPLSet(em, 0.0f, 2, 24.36f, 0.0f, 307.75f, Em25PlCatch_00);
        pPL->r_no[2] = 2;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            em->atari_info.on();
            wk->atk_wait = 60;
            em->dmg_info.time = 10;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    em->catch_pos = em->pos;
}

/* The player while it sits on his face. */
static void Em25PlCatch_00(cPlayer* pl)
{
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pPL->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->pl_type == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 52), NULL, 0, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 47), NULL, 0, 1, 0);
        }
        PlSetFace(1);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->work0 = 10;
        pl->r_no[2]++;
    case 1:
        if (pl->work0) {
            pl->work0--;
            end = EmCatchMotionMove(pl, 0.3f, 0.2f);
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 2:
        if (pG->pl_type == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 53), NULL, 0, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 48), NULL, 0, 1, 0);
        }
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->r_no[2]++;
    case 3:
        MotionMove(pl, NULL);
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

/* Grows out of the neck of an enemy. */
static void Em25_R1_08(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->sca.x = 0.0f;
        em->sca.y = 0.0f;
        em->sca.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 12), EmMotion(em, 13), 0, 1, 0);
        wk->se_timer = 0;
        em->setStatus(EM_STATUS_5);
        EstSet(em, -1, NULL, NULL, 0x1D, 2, 0, wk->eff_id, em, NULL);
        wk->atk_enable = 0;
        wk->scale_y = 1.0f;
        em->be_flag |= BE_TRANS;
        em->alpha = 0.0f;
        em->r_no[2]++;
    case 1:
        em->sca.x = em->sca.x * 0.9f + 0.1f;
        em->sca.y = em->sca.y * 0.9f + 0.1f;
        em->sca.z = em->sca.z * 0.9f + 0.1f;
        em->alpha += 0.1f;
        if (em->alpha > 1.0f) {
            em->alpha = 1.0f;
        }
        Em25ParentMove(em);
        if (MotionMove(em, NULL)) {
            em->sca.x = 1.0f;
            em->sca.y = 1.0f;
            em->sca.z = 1.0f;
            em->alpha = 1.0f;
            em->hp = 0;
            wk->atk_enable = 1;
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Sits on the neck of an enemy. */
static void Em25_R1_09(cEm25* em)
{
    EM25_WORK* wk = &em->wk;
    cEm* parent = wk->parent;
    float ang;
    float dist;
    cParts* parts;

    wk->atk_enable = 1;
    ang = 0.0f;
    if (parent) {
        Vec dir;
        cParts* p = parent->getPartsPtr(wk->parent_parts);

        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        PSMTXMultVecSR(p->mat, &dir, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.z = 1.0f;
        }
        NORMALIZE(dir);
        ang = asinf(dir.y);
    }
    if (ang > RAD(30.0f) || ang < RAD(-30.0f)) {
        wk->flag |= 0x20;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 8), NULL, 30, 5, 0);
        wk->timer = 10;
        em->r_no[2]++;
    case 1:
        Em25ParentMove(em);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
            break;
        }
        if (em->r_no[2] != 2 && em->r_no[2] != 3 && ang > RAD(60.0f)) {
            em->r_no[2] = 2;
            break;
        }
        if (em->r_no[2] != 4 && em->r_no[2] != 5 && ang < RAD(-60.0f)) {
            em->r_no[2] = 4;
            break;
        }
        parts = em->getPartsPtr(0);
        dist = SQ_DIST(&pPL->pos, &parts->world);
        if (dist < 25000000.0f && ang > RAD(-45.0f)) {
            em->r_no[2] = 2;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 3:
        Em25ParentMove(em);
        MotionMove(em, NULL);
        parts = em->getPartsPtr(0);
        dist = SQ_DIST(&pPL->pos, &parts->world);
        if ((dist > 64000000.0f && ang < RAD(45.0f)) || ang < RAD(-40.0f)) {
            em->r_no[2] = 0;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 5:
        Em25ParentMove(em);
        MotionMove(em, NULL);
        if (ang > RAD(-45.0f)) {
            em->r_no[2] = 0;
        }
        break;
    }
}

/* Strikes from there with its blade. */
static void Em25_R1_0A(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 5, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x1D, 12, 0, 0, em, NULL);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        Em25ParentMove(em);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->motion.seq_flag & 1) {
            Em25AtkHitCk(em, 1, 2);
        }
        break;
    }
}

/* Spits poison. */
static void Em25_R1_0B(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 5, 1, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        Em25ParentMove(em);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->motion.seq_frame > 18.0f - 0.3f && em->motion.seq_frame < 18.0f + 0.3f) {
            Em25PoisonSet(em);
        }
        break;
    }
}

static void Em25_R0_Damage(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em25_R1_Dm_tbl[em->r_no[1]](em);
}

/* Hit while it sits on an enemy. */
static void Em25_R1_Dm_00(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 14), NULL, 5, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 5, 5, 0);
        }
        SndCall(8, 5, &wk->parent->pos, em->id, 0, NULL);
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        Em25ParentMove(em);
        if (wk->timer) {
            wk->timer--;
            wk->atk_enable = 0;
        } else {
            wk->atk_enable = 1;
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Leaves the enemy it sat on. */
static void Em25_R1_Dm_01(cEm25* em)
{
    EM25_WORK* wk = &em->wk;
    Vec from;
    Vec to;
    Vec hit;

    switch (em->r_no[2]) {
    case 0:
        em->setStatus(EM_STATUS_5);
        if (wk->parent) {
            em->ang.y = wk->parent->ang.y;
        }
        em->pos.x = em->mat[3][0];
        em->pos.y = wk->parent->pos.y;
        em->pos.z = em->mat[3][2];
        if (wk->parent) {
            from = wk->parent->pos;
            to = em->pos;
            from.y += 100.0f;
            to.y += 100.0f;
            if (SatMgr.hitCheck(from, to, &hit, NULL, 0, 0)) {
                em->pos = wk->parent->pos;
            } else if (ObjHitCheck(&hit, NULL, &from, &to, 1)) {
                em->pos = wk->parent->pos;
            }
        }
        em->old_pos = em->pos;
        wk->mode = 0;
        wk->parent = NULL;
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 36), EmMotion(em, 37), 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 38), EmMotion(em, 46), 5, 1, 0);
        }
        wk->life_time = 900;
        Em25TentacleSet(em);
        em->hp = em->max_hp;
        SndCall(8, 5, &em->pos, em->id, 0, em);
        wk->scale_y = 1.0f;
        em->dmg_info.time = 2;
        MotionMove(em, NULL);
        em->partsWorldCalc();
        em->r_no[2]++;
        break;
    case 1:
        em->atari_info.on();
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Flinches. */
static void Em25_R1_Dm_02(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 33), NULL, 5, 1, 0);
        SndCall(8, 5, &em->pos, em->id, 0, em);
        SndCall(8, 0, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Falls on its back and gets up again. */
static void Em25_R1_Dm_03(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), EmMotion(em, 42), 5, 1, 0);
        SndCall(8, 5, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 36), EmMotion(em, 37), 5, 1, 0);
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

/* It burns. */
static void Em25_R1_Dm_04(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), NULL, 5, 1, 0);
        LifeDownSet(em, 1000, 0);
        SndCall(8, 5, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                EmSetDieCnt(em);
                em->be_flag &= ~BE_NO_ITEM;
                em->r_no[0] = 3;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2]++;
            }
        } else if (em->hp <= 0) {
            cModelInfo* info;

            for (info = em->model_info; info; info = info->next_info) {
                if (info->color.r > 32) {
                    info->color.r -= 32;
                }
                info->color.g = info->color.r;
                info->color.b = info->color.r;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 36), EmMotion(em, 37), 5, 1, 0);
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

static void Em25_R0_Die(cEm25* em)
{
    Em25_R1_Die_tbl[em->r_no[1]](em);
}

/* Dies with the enemy it sits on. */
static void Em25_R1_Die_00(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 5, 1, 0);
        wk->die = 1;
        wk->timer = 15;
        em->hp = 0;
        em->clearStatus(EM_STATUS_5);
        EffectEspDelete(0, wk->eff_id, em, NULL);
        EffectEspgenDelete(0, wk->eff_id, em);
        EffectEfmDelete(0, wk->eff_id, em);
        em->r_no[2]++;
    case 1:
        Em25ParentMove(em);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->sca.x *= 0.9f;
            em->sca.y *= 0.9f;
            em->sca.z *= 0.9f;
        }
        if (em->sca.x < 0.01f) {
            em->sca.x = 0.0f;
            em->sca.y = 0.0f;
            em->sca.z = 0.0f;
            em->be_flag &= ~BE_TRANS;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Dies on its back and sinks into the ground. */
static void Em25_R1_Die_01(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 32), NULL, 5, 1, 0);
        Em25TentacleClear(em);
        EstSet(em, -1, NULL, NULL, 0x1D, 4, 0, 0, em, NULL);
        EffectEspDelete(0, wk->eff_id, em, NULL);
        EffectEspgenDelete(0, wk->eff_id, em);
        EffectEfmDelete(0, wk->eff_id, em);
        em->clearStatus(EM_STATUS_5);
        SndCall(8, 14, &em->pos, em->id, 0, em);
        em->hp = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->atari_info.off();
            em->r_no[2]++;
            em->setStatus(EM_STATUS_8);
            EmSetDropItem(em);
            SndCall(8, 13, &em->pos, em->id, 0, em);
        }
        break;
    case 2:
        em->pos.y -= 3.0f;
        MotionMove(em, NULL);
        wk->scale_y -= 0.01f;
        if (wk->scale_y < 0.1f) {
            wk->scale_y = 0.1f;
            em->be_flag &= ~BE_TRANS;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* The same from its feet. */
static void Em25_R1_Die_02(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 34), EmMotion(em, 35), 5, 1, 0);
        em->clearStatus(EM_STATUS_5);
        Em25TentacleClear(em);
        EstSet(em, -1, NULL, NULL, 0x1D, 4, 0, 0, em, NULL);
        SndCall(8, 13, &em->pos, em->id, 0, em);
        EffectEspDelete(0, wk->eff_id, em, NULL);
        EffectEspgenDelete(0, wk->eff_id, em);
        EffectEfmDelete(0, wk->eff_id, em);
        em->hp = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->atari_info.off();
            em->r_no[2]++;
            em->setStatus(EM_STATUS_8);
            EmSetDropItem(em);
        }
        break;
    case 2:
        em->pos.y -= 3.0f;
        MotionMove(em, NULL);
        wk->scale_y -= 0.01f;
        if (wk->scale_y < 0.1f) {
            wk->scale_y = 0.1f;
            em->be_flag &= ~BE_TRANS;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It stays on its enemy and looks at the player or at who goes with him, whoever is nearer. */
static void Em25ParentMove(cEm25* em)
{
    EM25_WORK* wk = &em->wk;
    cEm* parent = wk->parent;
    cParts* parts;

    if (parent == NULL) {
        return;
    }
    parts = parent->getPartsPtr(wk->parent_parts);
    if (wk->flag & 0x20) {
        em->ang.y *= 0.9f;
    } else {
        Vec target;
        float ang;

        target = pPL->getPartsPtr(3)->world;
        if (pSUB) {
            float dist = SQRTF(SQ_DIST(&parent->pos, &pPL->pos));

            if (SQRTF(SQ_DIST(&parent->pos, &pSUB->pos)) + 3000.0f < dist) {
                target = pSUB->getPartsPtr(3)->world;
            }
        }
        ang = Muku(&parent->pos, &target, parent->ang.y, RAD(90.0f));
        em->ang.y += Muku2(em->ang.y, ang, PI / 32.0f);
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    PSMTXConcat(parts->mat, em->mat, em->mat);
    em->motion.state |= 0x40000000;
}

int cEm25::ckParent()
{
    return wk.parent == NULL;
}

void cEm25::setParent(cEm* em, u32 parts_no, tagVec* p, tagVec* a)
{
    EM25_WORK* w = &wk;

    w->parent = em;
    w->parent_parts = parts_no;
    if (p) {
        pos = *(Vec*)p;
    } else {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
    }
    if (a) {
        ang = *(Vec*)a;
    } else {
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
    }
    atari_info.off();
    w->die = 0;
    w->mode = 1;
    r_no[0] = 1;
    r_no[1] = 8;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEm25::setGoOut(u32 type)
{
    if (type) {
        r_no[0] = 2;
        r_no[1] = 1;
        r_no[2] = 0;
        r_no[3] = 1;
    } else {
        r_no[0] = 2;
        r_no[1] = 1;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm25::setWait()
{
    r_no[0] = 1;
    r_no[1] = 9;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEm25::setAtk()
{
    wk.atk_hit = 0;
    r_no[0] = 1;
    r_no[1] = 10;
    r_no[2] = 0;
    r_no[3] = 0;
}

int cEm25::ckAtkHit()
{
    return wk.atk_hit != 0;
}

void cEm25::setPoison()
{
    r_no[0] = 1;
    r_no[1] = 11;
    r_no[2] = 0;
    r_no[3] = 0;
}

int cEm25::ckAtkEnd()
{
    return motion.end_state;
}

void cEm25::setDie()
{
    r_no[0] = 3;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

int cEm25::ckDie()
{
    return wk.die != 0;
}

void cEm25::setHide()
{
    EM25_WORK* w = &wk;

    hp = 0;
    be_flag &= ~BE_TRANS;
    w->parent = NULL;
    w->die = 0;
    r_no[0] = 1;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

int cEm25::ckHide()
{
    if (r_no[0] == 1 && r_no[1] == 0) {
        return 1;
    }
    return 0;
}

void cEm25::setBirth(tagVec* p, float ang_y)
{
    setPos(*p);
    old_pos = *(Vec*)p;
    ang.y = ang_y;
    r_no[0] = 1;
    r_no[1] = 1;
    r_no[2] = 0;
    r_no[3] = 0;
}

static bool Em25AtkHitCk(cEm25* em, u32 atk_no, u32 parts_no)
{
    EM25_WORK* wk = &em->wk;
    ATK_INFO* atk;
    cParts* parts;
    int hit;

    if (wk->atk_hit) {
        return false;
    }
    atk = &Em25_atk_tbl[atk_no];
    parts = em->getPartsPtr(parts_no);
    hit = EmAtkHitCk(atk, &parts->world, &parts->old_world, 0);
    if (hit) {
        if (hit & 1) {
            wk->atk_hit = 1;
            if (atk_no == 1) {
                EmPlBloodSet2(em, &parts->world, 1, 0x1D, 0x10);
                if (pG->pl_life <= 0) {
                    Em25PlHeadBreak();
                }
                SndCall(8, 0x21, &em->pos, em->id, 0, em);
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
            VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        }
        if ((hit & 2) && pSUB) {
            wk->atk_hit = 1;
            if (atk_no == 1) {
                EmSubBloodSet(em, &parts->world, 1, 0x1D, 0x10);
                SndCall(8, 0x21, &em->pos, em->id, 0, em);
            }
        }
        return true;
    }
    return false;
}

/* Is the player near enough in front of it, with nothing between? */
static bool Em25CatchCk(cEm25* em)
{
    EM25_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;
    Vec from;
    Vec to;
    Mtx mat2;
    float ang;

    if (pPL->dmg_info.isDamage()) {
        return false;
    }
    if (pG->pl_life <= 0) {
        return false;
    }
    if (em->hp <= 0) {
        return false;
    }
    if (!(em->motion.seq_flag & 1)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    PSMTXInverse(em->mat, mat);
    PSMTXMultVec(mat, &pPL->pos, &pos);
    if (pos.x < -300.0f) {
        return false;
    }
    if (pos.x > 300.0f) {
        return false;
    }
    if (pos.y < -250.0f) {
        return false;
    }
    if (pos.y > 250.0f) {
        return false;
    }
    if (pos.z < 0.0f) {
        return false;
    }
    if (pos.z > 1000.0f) {
        return false;
    }
    from = em->pos;
    to = pPL->pos;
    from.y += 500.0f;
    to.y += 500.0f;
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return false;
    }
    from = em->pos;
    to = pPL->pos;
    from.y += 500.0f;
    to.y += 500.0f;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    PSMTXRotRad(mat2, 'y', ang);
    TransMatrix(mat2, em->pos);
    from.x = 300.0f;
    from.y = 500.0f;
    from.z = 0.0f;
    to.x = 300.0f;
    to.y = 500.0f;
    to.z = 500.0f;
    PSMTXMultVec(mat2, &from, &from);
    PSMTXMultVec(mat2, &to, &to);
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return false;
    }
    from.x = 300.0f;
    from.y = 500.0f;
    from.z = 0.0f;
    to.x = 300.0f;
    to.y = 500.0f;
    to.z = 500.0f;
    PSMTXMultVec(mat2, &from, &from);
    PSMTXMultVec(mat2, &to, &to);
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return false;
    }
    pPL->dmg_info.set(0, 2);
    em->dmg_info.set(0, 2);
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    return true;
}

static void Em25ScaleMove(cEm25* em)
{
    EM25_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;
    Vec sca;

    PSMTXIdentity(mat);
    sca.x = 1.0f;
    sca.y = wk->scale_y;
    sca.z = 1.0f;
    ScaleMatrix(mat, sca);
    for (parts = em->parts; parts; parts = parts->next_parts) {
        PSMTXConcat(mat, parts->mat, parts->mat);
        parts->mat[3][0] = parts->world.x;
        parts->mat[3][1] = parts->world.y;
        parts->mat[3][2] = parts->world.z;
    }
}

static void Em25RouteCk(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (wk->mode) {
        return;
    }
    if (em->r_no[0] && RouteCkTiming(em)) {
        return;
    }
    if (RouteCkToPos(em, &pPL->pos, &wk->route_pos, 0, NULL)) {
        wk->flag |= 1;
    }
    wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
    wk->route_ang_abs = ABSF(wk->route_ang);
    if (em->r_no[0] == 0) {
        wk->route_ang = 0.0f;
        wk->route_ang_abs = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    wk->target_pos = wk->route_pos;
    wk->target_ang = wk->route_ang;
    wk->target_ang_abs = wk->route_ang_abs;
    wk->target_dist = em->pl_dist;
    wk->target = pPL;
    wk->flag &= ~4;
}

static int Em25GetDamage(cEm25* em)
{
    u32 near = 0;
    int damage;

    if (em->dmg_info.yarare->dist2 < 36000000.0f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < WEP_NUM) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    damage *= 2;
    if (em->dmg_info.kind == WEP_LASER) {
        damage = 9999;
    }
    if (em->dmg_info.kind == WEP_GRE_LIGHT || em->dmg_info.kind == WEP_KLAUSER_GRE_LIGHT) {
        damage = 9999;
    }
    return damage;
}

/* Its three long legs are objects of their own. */
static void Em25TentacleSet(cEm25* em)
{
    EM25_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    u32 frame;

    if (wk->tentacle[0] || wk->tentacle[1] || wk->tentacle[2]) {
        return;
    }
    if (wk->flag & 0x10) {
        return;
    }
    frame = (*(u16*)EmMotion(em, 51) & 0x3FFF) / 3;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = RAD(-10.6f);
    ang.y = RAD(-3.8f);
    ang.z = RAD(160.7f);
    wk->tentacle[0] = (cObj16*)SetObj16(DataAdr(em->motion_data, 49), DataAdr(em->motion_data, 50), em, em, 33, 7, &pos, &ang);
    if (wk->tentacle[0]) {
        MotSetObj16(wk->tentacle[0], DataAdr(em->motion_data, 51), 4, 0);
    }
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = RAD(192.9f);
    wk->tentacle[1] = (cObj16*)SetObj16(DataAdr(em->motion_data, 49), DataAdr(em->motion_data, 50), em, em, 34, 7, &pos, &ang);
    if (wk->tentacle[1]) {
        MotSetObj16(wk->tentacle[1], DataAdr(em->motion_data, 51), 4, frame);
    }
    ang.x = RAD(38.3f);
    ang.y = 0.0f;
    ang.z = PI;
    wk->tentacle[2] = (cObj16*)SetObj16(DataAdr(em->motion_data, 49), DataAdr(em->motion_data, 50), em, em, 35, 7, &pos, &ang);
    if (wk->tentacle[2]) {
        MotSetObj16(wk->tentacle[2], DataAdr(em->motion_data, 51), 4, frame * 2);
    }
    wk->flag |= 0x10;
}

static void Em25TentacleClear(cEm25* em)
{
    EM25_WORK* wk = &em->wk;

    if (!(wk->flag & 0x10)) {
        return;
    }
    for (u32 i = 0; i < 3; i++) {
        if (wk->tentacle[i]) {
            wk->tentacle[i]->clearLostWait();
            wk->tentacle[i] = NULL;
        }
    }
    wk->flag &= ~0x10;
}

static void Em25BloodSet(cEm25* em)
{
    u32 near = 0;

    if (em->dmg_info.yarare->dist2 < 36000000.0f) {
        near = 1;
    }
    switch (em->dmg_info.kind) {
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_VP70:
    case WEP_ADA_RUGER:
    case WEP_WESKER_RUGER:
        EmDmBloodSet2(em, 0x1D, 0, 0, 0, 0);
        break;
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        EmDmBloodSet2(em, 0x1D, 13, 0, 0, 0);
        if (!(Rnd() & 3)) {
            Vec pos;
            Vec ang;

            if (EmGetDmPos(em, &pos, &ang)) {
                EstSet(NULL, -1, &pos, NULL, 0x1D, 14, 0, 0, NULL, NULL);
            }
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near == 0) {
            EmDmBloodSet2(em, 0x1D, 0, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x1D, 1, 0, 0, 0);
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_SPEAR:
    case WEP_ADA_HK_SNIPER:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
        EmDmBloodSet2(em, 0x1D, 1, 0, 0, 0);
        break;
    case WEP_KNIFE:
    case WEP_KNIFE_26:
        EmDmBloodSet2(em, 0x1D, 15, 0, 0, 0);
        break;
    case WEP_NONE:
    case WEP_KICK:
        break;
    }
}

/* The player loses his head: it flies away as an object of its own. */
static void Em25PlHeadBreak()
{
    Vec pos;
    Vec speed;
    cParts* parts;
    cObj* obj;
    u32 model;

    if (isEffJpn()) {
        PlSetDamageSe(13);
        EstSet(pPL, -1, NULL, NULL, 0x1D, 10, 0, 0, pPL, NULL);
        return;
    }
    SndCall(1, 0x3E, &pPL->pos, 0, 0, pPL);
    EstSet(pPL, -1, NULL, NULL, 0x10, 0x45, 0, 0, pPL, NULL);
    pPL->setHead(0);
    parts = pPL->getPartsPtr(3);
    pos.x = 0.0f;
    pos.y = 68.0f;
    pos.z = 28.0f;
    speed.x = 0.0f;
    speed.y = 50.0f;
    speed.z = -25.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    PSMTXMultVecSR(pPL->mat, &speed, &speed);
    if (pG->pl_type == 2) {
        model = DataAdr(pG->pl_data, 13);
    } else if (pG->sub_costume == 2 && pG->pl_type == 0) {
        model = DataAdr(pG->pl_data, 137);
    } else {
        model = DataAdr(pG->pl_data, 7);
    }
    obj = SetObj01(DataAdr(pG->pl_data, 12), model, &pos, &pPL->ang, &speed, 10.0f, 150.0f, 1000, 0x11);
    if (obj) {
        obj->light_info.flag = 1;
        Obj01SetEst(obj, 0xFFFFFFFF, 0xFFFFFFFF, 4, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    }
    EstSet(obj, -1, NULL, NULL, 0x10, 0x46, 0, 0, obj, NULL);
}

/* Spits at the player or at who goes with him, whoever is nearer. */
static void Em25PoisonSet(cEm25* em)
{
    EM25_WORK* wk = &em->wk;
    cEm* parent = wk->parent;
    cParts* parts;
    ATK_INFO* atk;
    cObj* obj;
    float ang_y;
    Vec speed;
    Mtx mat;
    Vec target;
    Vec ang;

    em->partsWorldCalc();
    target = pPL->getPartsPtr(3)->world;
    if (pSUB) {
        float dist = SQRTF(SQ_DIST(&parent->pos, &pPL->pos));

        if (SQRTF(SQ_DIST(&parent->pos, &pSUB->pos)) + 3000.0f < dist) {
            target = pSUB->getPartsPtr(3)->world;
        }
    }
    SndCall(8, 0x1E, &em->getPartsPtr(0)->world, em->id, 0, em);
    atk = &Em25_atk_poison;
    parts = em->getPartsPtr(0);
    obj = SetObj08(em, 0, 0, &parts->world, &em->ang, 0x40000000, atk);
    if (parent) {
        ang_y = parent->ang.y + em->ang.y;
        ang_y = LIMIT_ANGLE(ang_y);
    } else {
        ang_y = GetXZAngle(&parts->world, &target);
    }
    PSMTXRotRad(mat, 'y', ang_y);
    speed.x = 0.0f;
    speed.y = 40.0f;
    speed.z = 130.0f;
    PSMTXMultVecSR(mat, &speed, &speed);
    SetObj08Spd(obj, &speed, 10.0f, 100.0f, 30);
    SetObj08Est(obj, 0, 0, 0x1D, 8, 0x1D, 7, 0x1D, 9, 1);
    SetObj08Se(obj, 8, 0x1F);
    ang.x = 0.0f;
    ang.y = ang_y;
    ang.z = 0.0f;
    EstSet(NULL, -1, &parts->world, &ang, 0x1D, 6, 0, 0, NULL, NULL);
}

int cEm25::ckAtkEnable()
{
    return wk.atk_enable != 0;
}

void cEm25::setDamage()
{
    r_no[0] = 2;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
}

/* Is the one who goes with the player nearer than he? */
int cEm25::ckLock()
{
    cEm* parent = wk.parent;

    if (parent == NULL) {
        return 0;
    }
    if (pSUB) {
        float dist = SQRTF(SQ_DIST(&parent->pos, &pPL->pos));

        if (SQRTF(SQ_DIST(&parent->pos, &pSUB->pos)) + 3000.0f < dist) {
            return 1;
        }
    }
    return 0;
}
