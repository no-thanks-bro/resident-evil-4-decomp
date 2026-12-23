/* The wolf: jumps at the player, tentacles come out of its back. */
#include "global.h"
#include "vu0math.h"
#include "em22.h"
#include "atari.h"
#include "dmg.h"
#include "cam_ctrl.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_door.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "est.h"
#include "game.h"
#include "sub.h"
#include "math.h"
#include "item.h"
#include "light.h"
#include "motion.h"
#include "new.h"
#include "obj.h"
#include "pad.h"
#include "pl_wep.h"
#include "obj16.h"
#include "obj_wep.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "route.h"

/* The functions of this file in their order; Em22_R1_0B = the state r_no[1] 0x0B. */
void Em22Init(cEm* em);
static void Em22DamageCk(cEm22* em);
static void Em22_R0_Init(cEm22* em);
static void Em22_R0_Move(cEm22* em);
static void Em22_R1_ck_none(cEm22* em);
static void Em22_R1_00(cEm22* em);
static void Em22_R1_01(cEm22* em);
static void Em22_R1_02(cEm22* em);
static void Em22_R1_03(cEm22* em);
static void Em22_R1_04(cEm22* em);
static void Em22_R1_05(cEm22* em);
static void Em22_R1_06(cEm22* em);
static void Em22_R1_07(cEm22* em);
static void Em22_R1_08(cEm22* em);
static void Em22_R1_09(cEm22* em);
static void Em22_R1_0A(cEm22* em);
static void Em22_R1_0B(cEm22* em);
static void Em22_R1_0C(cEm22* em);
static void Em22_R1_ck_0D(cEm22* em);
static void Em22_R1_0D(cEm22* em);
static void Em22_R1_0E(cEm22* em);
static void Em22PlCatch_00(cPlayer* pl);
static void Em22_R1_ck_0F(cEm22* em);
static void Em22_R1_0F(cEm22* em);
static void Em22_R1_10(cEm22* em);
static void Em22PlCatch_01(cPlayer* pl);
static void Em22_R1_11(cEm22* em);
static void Em22_R1_12(cEm22* em);
static void Em22_R1_13(cEm22* em);
static void Em22_R0_Damage(cEm22* em);
static void Em22_R1_Dm_00(cEm22* em);
static void Em22_R1_Dm_01(cEm22* em);
static void Em22_R0_Die(cEm22* em);
static void Em22_R1_Die_00(cEm22* em);
static void Em22RouteCk(cEm22* em);
static void Em22LeanMove(cEm22* em, float ang);
static void Em22NeckMove(cEm22* em);
static void Em22YarareSet(cEm22* em);
static void Em22BloodSet(cEm22* em);
static int Em22GetDamage(cEm22* em);
static bool Em22PlCameraCk(cEm22* em);
static void Em22PlCamera(cEm22* em, int no);
static bool Em22TentacleWaitCk(cEm22* em);
static void Em22TentacleSet(cEm22* em);
static void Em22TentacleSet2(cEm22* em);
static void Em22TentacleMotSet(cEm22* em);
static void Em22TentacleMotSet2(cEm22* em);
static void Em22TentacleMotSet3(cEm22* em);
static void Em22TentacleClear(cEm22* em);
static void Em22BackMove(cEm22* em);
static bool Em22AimedCk(cEm22* em);
static void Em22DieScaleMove(cEm22* em);
static void Em22SeMove(cEm22* em);
static bool Em22WallCk(cEm22* em);
static bool Em22PlRunCk(cEm22* em);
static bool Em22PlRunCk2(cEm22* em);
static void Em22WaterEffSet(cEm22* em);
static void Em22PlPosCk(cEm22* em);
static void Em22BreathSet(cEm22* em, u32 type);
static bool Em22GotoCk(cEm22* em);
static bool Em22ScreenCk(cEm22* em);
static void Em22DoorCk(cEm22* em);

typedef void (*Em22Func)(cEm22* em);

/* By r_no[0]. */
static Em22Func Em22_R0_tbl[] = {
    Em22_R0_Init, Em22_R0_Move, Em22_R0_Damage, Em22_R0_Die, (Em22Func)Em_R0_Scenario,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em22Func Em22_R1_tbl[] = {
    Em22_R1_ck_none, Em22_R1_00,
    Em22_R1_ck_none, Em22_R1_01,
    Em22_R1_ck_none, Em22_R1_02,
    Em22_R1_ck_none, Em22_R1_03,
    Em22_R1_ck_none, Em22_R1_04,
    Em22_R1_ck_none, Em22_R1_05,
    Em22_R1_ck_none, Em22_R1_06,
    Em22_R1_ck_none, Em22_R1_07,
    Em22_R1_ck_none, Em22_R1_08,
    Em22_R1_ck_none, Em22_R1_09,
    Em22_R1_ck_none, Em22_R1_0A,
    Em22_R1_ck_none, Em22_R1_0B,
    Em22_R1_ck_none, Em22_R1_0C,
    Em22_R1_ck_0D, Em22_R1_0D,
    Em22_R1_ck_none, Em22_R1_0E,
    Em22_R1_ck_0F, Em22_R1_0F,
    Em22_R1_ck_none, Em22_R1_10,
    Em22_R1_ck_none, Em22_R1_11,
    Em22_R1_ck_none, Em22_R1_12,
    Em22_R1_ck_none, Em22_R1_13,
};

static Em22Func Em22_Dm_tbl[] = {
    Em22_R1_Dm_00, Em22_R1_Dm_01,
};

static Em22Func Em22_Die_tbl[] = {
    Em22_R1_Die_00,
};

/* Which part takes whose place when a motion is mirrored. */
static s16 Em22_parts_tbl[] = {
      0,   1,   2,   3,   4,   5,   6,   8,   7,  13,  14,  15,  16,   9,  10,  11,
     12,  17,  22,  23,  24,  25,  18,  19,  20,  21,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,
};

/* The same for the tentacles: none. */
static s16 Em22_tentacle_parts_tbl[] = {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,
     16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
};

extern "C" void _prolog()
{
    EmInitFunc = Em22Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em22Init(cEm* em)
{
    new (em) cEm22;
}

void Em22DamageCk(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    bool near;

    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            EmSetDie(em);
            EmReserveDropItem(em);
            em->hp = 0;
            wk->flag |= 0x400;
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN || em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 17;
    }
    near = false;
    if (em->dmg_info.yarare->dist2 < 3.6e7f) {
        near = true;
    }
    LifeDownSet2(em, Em22GetDamage(em), 0, 0);
    Em22BloodSet(em);
    SndCall(8, 0xF, &em->pos, em->id, 0, em);
    if (em->hp <= 0) {
        EmSetDie(em);
        EmReserveDropItem(em);
        em->r_no[0] = 2;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 8) {
        em->r_no[0] = 2;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        if (!(wk->flag & 0x22)) {
            Rnd();
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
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
    default:
        em->r_no[0] = 2;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            if (Rnd() & 3) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (!(wk->flag & 0x22)) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void cEm22::move()
{
    cEm22* em = this;
    EM22_WORK* wk = &em->wk;
    float dist;
    float dist2;
    u16 flag;

    Em22DamageCk(em);
    wk->flag &= ~0x2AE;
    if (wk->atk_wait) {
        wk->atk_wait--;
    }
    if (pPL->dmg_info.isDamage()) {
        wk->atk_wait = 30;
    }
    if (wk->slow_time) {
        wk->slow_time--;
    }
    if (wk->escape_time) {
        wk->escape_time--;
    }
    if (pG->pl_life <= 0) {
        wk->escape_time = 1;
    }
    em->motion.state &= ~0x40000000;
    Em22RouteCk(em);
    Em22_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    if (em->hp > 0) {
        Em22BackMove(em);
    }
    Em22NeckMove(em);
    em->partsWorldCalc();
    Em22DieScaleMove(em);
    dist = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    flag = em->atari_info.flag;
    if (wk->flag & 0x80) {
        em->atari_info.flag |= 8;
    } else {
        em->atari_info.flag &= ~8;
    }
    EmAtCheck(em);
    em->atari_info.move();
    if (wk->flag & 0x80) {
        SatMgr.checkAir(em, 0x180800);
    } else {
        SatMgr.check(em, 0);
    }
    em->atari_info.flag = flag;
    dist2 = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    if (dist2 < dist * 0.5f) {
        wk->stop_count++;
        wk->slow_time = 3;
    } else {
        wk->stop_count = 0;
    }
    Em22SeMove(em);
    if (em->hp > 0 && wk->tentacle[0]) {
        if (wk->se_wait) {
            wk->se_wait--;
        } else {
            wk->se_wait = 30;
            SndCall(8, 0x28, &em->pos, em->id, 0, em);
        }
    }
    if ((wk->flag & 0x10) && em->hp > 0) {
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 0x10, 1, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 0x10, 0, 0, em, NULL);
        }
    }
    Em22WaterEffSet(em);
    Em22TentacleClear(em);
}

void Em22_R0_Init(cEm22* em)
{
    em->route_ck = 1;
    EM22_WORK* wk = &em->wk;
    if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    EspDataLoad(DataAdr(em->motion_data, 6), 0x1A, ESP_DATALOAD_FLG_0);
    em->parts_tbl = (s32)Em22_parts_tbl;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 450.0f, 400.0f, 400.0f, 500.0f, 3, 0x2000, 10);
    Em22YarareSet(em);
    wk->ctrl11 = GetCtrlCtrl11();
    wk->ctrl12 = GetCtrlCtrl12();
    wk->lean = 0.0f;
    wk->slow_time = 0;
    wk->neck_ang_x = 0.0f;
    wk->neck_ang_y = 0.0f;
    wk->route_dist = 1e8f;
    wk->se_id = 0;
    wk->se_id2 = 0;
    wk->se_id3 = 0;
    wk->scale_y = 1.0f;
    wk->breath_wait = 0;
    wk->field_0x38c = 0;
    wk->tentacle_wait = Rnd() % 900 + 300;
    wk->se_wait = 0;
    for (u32 i = 0; i < 5; i++) {
        wk->tentacle[i] = NULL;
    }
    for (u32 i = 0; i < 3; i++) {
        wk->tentacle2[i] = NULL;
    }
    wk->eff_kind = 0x49;
    if (em->be_flag & BE_NO_SUSPEND) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 2, 1, wk->eff_kind, em, NULL);
    } else {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 2, 0, wk->eff_kind, em, NULL);
    }
    em->setStatus(EM_STATUS_5);
    switch (em->set_no) {
    case 0:
    default:
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 1:
        em->r_no[0] = 1;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 2:
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 3:
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 4:
        em->r_no[0] = 1;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 5:
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    if (em->em_flag & 0x40000000) {
        Em22TentacleSet(em);
    }
    MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 0, 5, 0);
    MotionMove(em, NULL);
    Em22_R0_Move(em);
}

void Em22_R0_Move(cEm22* em)
{
    Em22_R1_tbl[em->r_no[1] * 2](em);
    Em22_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em22_R1_ck_none(cEm22* em)
{
}

/* Goes to the point it was told. */
void Em22_R1_00(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        switch (em->list_no % 5) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 33), 10, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 34), 10, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 35), 10, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 36), 10, 5, 0);
            break;
        case 4:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 37), 10, 5, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        ang = wk->slow_time ? RAD(4.5f) * 0.75f : RAD(4.5f);
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, ang);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        ang = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        Em22LeanMove(em, ang);
        MotionMove(em, NULL);
        if (SQ_DIST(&em->pos, &wk->goto_pos) < 1000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->goto_flag = 0;
        }
        break;
    }
    if (Em22WallCk(em)) {
        return;
    }
    Em22DoorCk(em);
    Em22BreathSet(em, 1);
}

void Em22_R1_01(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 68), EmMotion(em, 70), 0, 5, 0);
        wk->timer = 58;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 39), 10, 5, 0);
        wk->timer = 252;
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em22BreathSet(em, 0);
}

void Em22_R1_02(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    Vec pos;
    float floor;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.flag &= ~0x300;
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 39), 10, 5, 0);
        wk->timer = 150;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 11), NULL, 10, 1, 0);
        em->r_no[2]++;
    case 3:
        Em22LeanMove(em, 0.0f);
        MotionMove(em, NULL);
        pos = em->pos;
        pos.y = em->old_pos.y;
        floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        if (floor < em->pos.y) {
            break;
        }
        em->pos.y = floor;
        em->r_no[2]++;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 3, 5, 0);
        em->atari_info.flag |= 0x300;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), EmMotion(em, 44), 3, 1, 0);
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 6, 1, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 6, 0, 0, em, NULL);
        }
        em->r_no[2]++;
    case 7:
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        } else if (em->motion.seq_flag & 1) {
            Em22TentacleSet(em);
        }
        break;
    case 8:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 39), 10, 5, 0);
        wk->timer = 28;
        em->r_no[2]++;
    case 9:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em22BreathSet(em, 0);
}

void Em22_R1_03(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.flag &= ~0x300;
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 39), 10, 0x45, 15);
        wk->timer = 310;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->hp = 0;
            em->clearStatus(EM_STATUS_5);
            em->alpha = 0.0f;
            em->setTrans(false);
            em->be_flag |= 0x4000;
            em->r_no[2]++;
            break;
        }
        Em22BreathSet(em, 0);
        break;
    }
}

void Em22_R1_04(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 39), 0, 4, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if ((em->em_flag & 1) && !Em22GotoCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em22BreathSet(em, 0);
}

void Em22_R1_05(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em22GotoCk(em)) {
            return;
        }
        if ((wk->flag & 1) && em->pl_dist < em->guard_r * em->guard_r) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->em_flag & 1) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 89), EmMotion(em, 90), 3, 1, 0);
        SndCall(8, 8, &em->pos, em->id, 0, em);
        wk->timer = 20;
        em->r_no[2]++;
    case 3:
        wk->flag |= 8;
        if (wk->timer) {
            wk->timer--;
            em->dmg_info.time = 2;
            em->atari_info.off();
        } else {
            em->atari_info.on();
        }
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            if (Em22GotoCk(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            Em22DoorCk(em);
        }
        break;
    }
    Em22BreathSet(em, 0);
}

void Em22_R1_06(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->pl_abs_ang > RAD(45.0f)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 68), EmMotion(em, 70), 10, 5, 0);
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(2.8125f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em22LeanMove(em, 0.0f);
        MotionMove(em, NULL);
        if (wk->pl_abs_ang < RAD(15.0f)) {
            em->r_no[2] = 0;
        }
        break;
    }
    if (Em22GotoCk(em)) {
        return;
    }
    if (em->em_flag & 1) {
        em->em_flag &= ~1;
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if ((wk->flag & 1) && em->pl_dist < em->guard_r * em->guard_r) {
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (STA_CK(STATUS_FLAG_08) && em->pl_dist < 6.25e8f) {
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em22BreathSet(em, 0);
}

void Em22_R1_07(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = 1;
        switch (em->list_no % 5) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 33), 10, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 34), 10, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 35), 10, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 36), 10, 5, 0);
            break;
        case 4:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 37), 10, 5, 0);
            break;
        }
        wk->timer = (u8)(Rnd() % 3) + 3;
        em->r_no[2]++;
    case 1:
        ang = wk->slow_time ? RAD(4.5f) * 0.75f : RAD(4.5f);
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, ang);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        ang = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        Em22LeanMove(em, ang);
        MotionMove(em, NULL);
        if ((wk->flag & 1) && em->pl_dist < 4.9e7f && wk->pl_abs_ang < RAD(30.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->stop_count > 5) {
            if (wk->pl_abs_ang < RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (Em22PlRunCk(em) && wk->route_dist > 5000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em22GotoCk(em)) {
        return;
    }
    if (em->pl_dist < 6250000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 0xA;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em22TentacleWaitCk(em)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x12;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em22WallCk(em)) {
        return;
    }
    if (wk->abs_ang > RAD(120.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em22DoorCk(em);
    Em22BreathSet(em, 1);
}

void Em22_R1_08(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    float ang;
    Vec pos0;
    Vec pos1;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        switch (em->list_no % 5) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 33), 10, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 34), 10, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 35), 10, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 36), 10, 5, 0);
            break;
        case 4:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 37), 10, 5, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        ang = wk->slow_time ? RAD(4.5f) * 0.75f : RAD(4.5f);
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, ang);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        ang = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        Em22LeanMove(em, ang);
        MotionMove(em, NULL);
        if (em->pl_dist < 2.025e7f && wk->pl_abs_ang < RAD(30.0f) && !Em22PlRunCk(em)) {
            if (wk->atk_wait == 0) {
                pos0 = em->pos;
                pos1 = pPL->pos;
                pos0.y += 500.0f;
                pos1.y += 500.0f;
                if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) == 0 && Em22ScreenCk(em) && Rnd() % 10 > 4) {
                    if (wk->flag & 1) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xD;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist < 4000000.0f && wk->pl_abs_ang < RAD(30.0f)) {
            if (wk->atk_wait == 0) {
                pos0 = em->pos;
                pos1 = pPL->pos;
                pos0.y += 500.0f;
                pos1.y += 500.0f;
                if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) == 0 && Em22ScreenCk(em) && Rnd() % 10 > 4) {
                    if (wk->flag & 1) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xD;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em22GotoCk(em)) {
        return;
    }
    if (Em22TentacleWaitCk(em)) {
        Em22TentacleSet(em);
    }
    if (Em22WallCk(em)) {
        return;
    }
    if (wk->abs_ang > RAD(120.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em22DoorCk(em);
    Em22BreathSet(em, 1);
}

void Em22_R1_09(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    float ang;
    float add;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        ang = GetXZAngle(&em->pos, &wk->goal) - em->ang.y;
        ang = LIMIT_ANGLE(ang);
        add = ABSF(ang);
        if (add < RAD(45.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 65), 3, 1, 0);
            wk->turn = 0.0f;
        } else if (ang < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 63), EmMotion(em, 66), 3, 0x41, 0);
            wk->turn = -RAD(90.0f);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 63), EmMotion(em, 66), 3, 1, 0);
            wk->turn = RAD(90.0f);
        }
        wk->turn = ang - wk->turn;
        em->r_no[2]++;
    case 1:
        add = wk->turn * 0.1f;
        em->ang.y += add;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->turn -= add;
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            if (Em22GotoCk(em)) {
                break;
            }
            if (em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xA;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (Em22PlRunCk(em)) {
                if (wk->route_dist > 5000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else if (wk->route_dist > 7000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em22BreathSet(em, 0);
}

void Em22_R1_0A(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    float ang;

    if (em->pl_dist < 2.5e7f) {
        wk->flag |= 4;
    }
    if (em->r_no[2] == 0) {
        RouteCkEscEm(em, pPL, &wk->goal);
        ang = ABSF(Muku(&em->pos, &wk->goal, em->ang.y, PI));
        if (ang > RAD(135.0f)) {
            em->r_no[2] = 2;
        }
        if (!STA_CK(STATUS_FLAG_22)) {
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = em->pos;
            pG->sound_kind = 0;
        }
    }
    wk->escape_time = 2;
    switch (em->r_no[2]) {
    case 0:
        switch (em->list_no % 5) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 33), 10, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 34), 10, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 35), 10, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 36), 10, 5, 0);
            break;
        case 4:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 37), 10, 5, 0);
            break;
        }
        wk->timer = (u8)(Rnd() % 30) + 30;
        em->r_no[2]++;
    case 1:
        ang = wk->slow_time ? RAD(4.5f) * 0.75f : RAD(4.5f);
        em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, ang);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        ang = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        Em22LeanMove(em, ang);
        MotionMove(em, NULL);
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 64), EmMotion(em, 67), 3, 1, 0);
        em->r_no[2]++;
    case 3:
        wk->timer = (u8)(Rnd() % 30) + 30;
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    }
    if (Em22GotoCk(em)) {
        return;
    }
    if (wk->timer) {
        wk->timer--;
    }
    if (em->pl_dist > 4.9e7f && wk->timer == 0) {
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return;
    }
    if (Em22WallCk(em)) {
        return;
    }
    if (wk->abs_ang > RAD(120.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 9;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em22DoorCk(em);
    Em22BreathSet(em, 1);
}

void Em22_R1_0B(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    float ang;
    Vec pos0;
    Vec pos1;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 39), 10, 5, 0);
        wk->timer = (u8)(Rnd() % 15) + 30;
        wk->aimed_count = 0;
        em->r_no[2]++;
    case 1:
        Em22LeanMove(em, 0.0f);
        MotionMove(em, NULL);
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
        if (ABSF(ang) < RAD(60.0f)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                if (wk->atk_wait == 0) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        }
        if (wk->pl_abs_ang > RAD(90.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (Em22PlRunCk(em)) {
            if (wk->route_dist > 5000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->pl_dist < 1.6e7f && wk->pl_abs_ang < RAD(30.0f) && wk->atk_wait == 0) {
            pos0 = em->pos;
            pos1 = pPL->pos;
            pos0.y += 500.0f;
            pos1.y += 500.0f;
            if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xF;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (Em22PlRunCk2(em) && em->pl_dist < 4.9e7f && wk->atk_wait == 0) {
            pos0 = em->pos;
            pos1 = pPL->pos;
            pos0.y += 500.0f;
            pos1.y += 500.0f;
            if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xF;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (Em22GotoCk(em)) {
        return;
    }
    if (Em22TentacleWaitCk(em)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x12;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em22AimedCk(em)) {
        wk->aimed_count++;
        if (wk->aimed_count > 15) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    } else {
        wk->aimed_count = 0;
    }
    Em22BreathSet(em, 0);
}

/* Jumps to the side. */
void Em22_R1_0C(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    int side;
    float ang;
    Vec pos0;
    Vec pos1;

    wk->flag |= 4;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        side = Rnd() & 1;
        if (side) {
            pos0.x = 0.0f;
            pos0.y = 500.0f;
            pos0.z = 0.0f;
            pos1.x = 1000.0f;
            pos1.y = 500.0f;
            pos1.z = 0.0f;
            PSMTXMultVec(em->mat, &pos0, &pos0);
            PSMTXMultVec(em->mat, &pos1, &pos1);
            if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
                side = 0;
            }
        } else {
            pos0.x = 0.0f;
            pos0.y = 500.0f;
            pos0.z = 0.0f;
            pos1.x = -1000.0f;
            pos1.y = 500.0f;
            pos1.z = 0.0f;
            PSMTXMultVec(em->mat, &pos0, &pos0);
            PSMTXMultVec(em->mat, &pos1, &pos1);
            if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
                side = 1;
            }
        }
        if (side) {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 45), 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 45), 3, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            if (Em22GotoCk(em)) {
                return;
            }
            ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
            if (ABSF(ang) < RAD(60.0f) && wk->atk_wait == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            }
        }
        break;
    }
    Em22BreathSet(em, 1);
}

void Em22_R1_ck_0D(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;
    Vec pos0;
    Vec pos1;
    Mtx mat2;
    float ang;

    if (!(em->motion.seq_flag & 1)) {
        return;
    }
    if (pPL->dmg_info.isDamage()) {
        return;
    }
    if (!(wk->flag & 1)) {
        return;
    }
    PSMTXInverse(em->mat, mat);
    PSMTXMultVec(mat, &pPL->pos, &pos);
    if (pos.x > 500.0f) {
        return;
    }
    if (pos.x < -500.0f) {
        return;
    }
    if (pos.z > 1200.0f) {
        return;
    }
    if (pos.z < 0.0f) {
        return;
    }
    if (pos.y > 500.0f) {
        return;
    }
    if (pos.y < -500.0f) {
        return;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 1500.0f;
    pos1.y += 1500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 500.0f;
    pos1.y += 500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return;
    }
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    PSMTXRotRad(mat2, 'y', ang);
    TransMatrix(mat2, em->pos);
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat2, &pos0, &pos0);
    PSMTXMultVec(mat2, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return;
    }
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat2, &pos0, &pos0);
    PSMTXMultVec(mat2, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0xE;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    pPL->dmg_info.time = 30;
    em->dmg_info.time = 30;
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
}

/* Jumps at the player. */
void Em22_R1_0D(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 22), EmMotion(em, 51), 3, 1, 0);
        SndCall(8, 8, &em->pos, em->id, 0, em);
        wk->timer = 10;
        em->r_no[2]++;
    case 1:
        wk->flag |= 8;
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (Em22GotoCk(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xA;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em22DoorCk(em);
    Em22BreathSet(em, 1);
}

/* Has the player on the ground. */
void Em22_R1_0E(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -41.59f, 0.0f, 638.16f, Em22PlCatch_00);
        PlSetDamageSe(0);
        wk->timer = 10;
        wk->lean = 0.0f;
        SndCall(8, 0x15, &em->pos, em->id, 0, em);
        PlGachaInit();
        wk->camera_no = Em22PlCameraCk(em);
        em->r_no[2]++;
    case 1:
        Em22PlCamera(em, wk->camera_no);
        if (EmCatchMotionMove(em, 1.0f, 1.0f)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), NULL, 3, 1, 0);
        wk->se_id = SndCall(8, 0x12, &em->pos, em->id, 0, em);
        wk->se_id3 = SndCall(8, 0x21, &pPL->pos, em->id, 0, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 0xD, 0, 0, em, NULL);
        wk->timer = 0;
        em->r_no[2]++;
    case 3:
        Em22PlCamera(em, wk->camera_no);
        PlGachaMove();
        LifeDownSet2(pPL, 10, 0, 1);
        if (MotionMove(em, NULL)) {
            if (PlGachaGet() < 15) {
                LifeDownSet2(pPL, 200, 0, 0);
            }
            if (pG->pl_life <= 1) {
                pG->pl_life = 0;
                em->r_no[2] = 6;
            } else {
                em->r_no[2] = 4;
            }
        } else {
            if (wk->timer) {
                wk->timer--;
            } else {
                wk->timer = 5;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 7, 0, 0, em, NULL);
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 52), 3, 1, 0);
        wk->timer = 45;
        em->r_no[2]++;
    case 5:
        if (wk->timer) {
            wk->timer--;
            Em22PlCamera(em, wk->camera_no);
        }
        if (em->motion.seq_flag & 1) {
            SndStop(wk->se_id, 0);
            SndStop(wk->se_id2, 0);
            SndCall(8, 0x11, &em->pos, em->id, 0, em);
            SndStop(wk->se_id3, 0);
            SndCall(8, 0x22, &pPL->pos, em->id, 0, em);
        }
        if ((em->motion.seq_flag & 2) && ChkWaterEffectEnable(em->pos)) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 0x1A, 4, 0, 0, NULL, NULL);
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            em->r_no[0] = 1;
            em->r_no[1] = 0x11;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            if (wk->timer) {
                wk->timer--;
            } else {
                wk->timer = 5;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 0xA, 0, 0, em, NULL);
            }
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 26), NULL, 3, 1, 0);
        SndStop(wk->se_id3, 0);
        SndCall(1, 0xD, &pPL->pos, 0, 0, pPL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 0xB, 0, 0, em, NULL);
        DiedemoExec(30, 0);
        em->r_no[2]++;
    case 7:
        Em22PlCamera(em, wk->camera_no);
        MotionMove(em, NULL);
        break;
    }
    em->catch_pos = em->pos;
}

void Em22PlCatch_00(cPlayer* pl)
{
    Vec pos;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pPL->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 53), NULL, 0, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->wep->setTrans(false, 0);
        VibSetData(DataAdr(pG->core_data, 7), 15, 1);
        pl->r_no[2]++;
    case 1:
        if (pl->motion.seq_frame > 6.7f && pl->motion.seq_frame < 7.3f) {
            SndCall(5, 0xC, &pl->pos, 0, 0, pl);
        }
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        pl->r_no[2] = pPL->catch_em->r_no[2];
        break;
    case 2:
        pos.x = -35.86f;
        pos.y = 0.0f;
        pos.z = 235.52f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y); /* the result is not used */
        PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 54), NULL, 3, 1, 0);
        pl->r_no[2]++;
    case 3:
        MotionMove(pl, NULL);
        pl->r_no[2] = pPL->catch_em->r_no[2];
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 55), NULL, 3, 1, 0);
        pl->work0 = 45;
        VibSetClearType(1);
        pl->r_no[2]++;
    case 5:
        if (pl->work0) {
            pl->work0--;
            if (pl->work0 == 0) {
                pl->wep->setTrans(true, 0);
            }
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 6:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 56), NULL, 3, 1, 0);
        pl->r_no[2]++;
    case 7:
        MotionMove(pl, NULL);
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

void Em22_R1_ck_0F(cEm22* em)
{
    Mtx mat;
    Vec pos;

    if (!(em->motion.seq_flag & 1)) {
        return;
    }
    if (pPL->dmg_info.isDamage()) {
        return;
    }
    PSMTXInverse(em->mat, mat);
    PSMTXMultVec(mat, &pPL->pos, &pos);
    if (pos.x > 500.0f) {
        return;
    }
    if (pos.x < -500.0f) {
        return;
    }
    if (pos.z > 4000.0f) {
        return;
    }
    if (pos.z < 0.0f) {
        return;
    }
    if (pos.y > 500.0f) {
        return;
    }
    if (pos.y < -500.0f) {
        return;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x10;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    pPL->dmg_info.time = 30;
    em->dmg_info.time = 30;
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
}

/* Strikes from afar with the tentacles. */
void Em22_R1_0F(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 0x204;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 80), EmMotion(em, 82), 3, 1, 0);
        SndCall(8, 0x2E, &em->pos, em->id, 0, em);
        SndCall(8, 0x2C, &em->pos, em->id, 0, em);
        wk->timer2 = 30;
        wk->timer = 15;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (wk->timer2) {
            wk->timer2--;
            if (wk->timer2 == 0) {
                SndCall(8, 0x2D, &em->pos, em->id, 0, em);
            }
        }
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            em->r_no[0] = 1;
            em->r_no[1] = 0xA;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.seq_flag & 0x80) {
            Em22TentacleSet2(em);
            Em22TentacleSet(em);
        }
        if (em->motion.seq_flag & 0x40) {
            Em22TentacleMotSet2(em);
        }
        break;
    }
}

/* Has hit the player with the tentacles. */
void Em22_R1_10(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 0x204;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        Em22PlPosCk(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 79), NULL, 3, 1, 0);
        PlSetFace(1);
        SetPlDamage(em, Em22PlCatch_01);
        Em22TentacleMotSet3(em);
        SndCall(8, 0x2F, &em->pos, em->id, 0, em);
        PlSetDamageSe(0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            wk->atk_wait = 30;
            Em22TentacleMotSet(em);
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em22PlCatch_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pPL->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        pl->ang.y += Muku(&pl->pos, &pl->catch_em->pos, pl->ang.y, PI);
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 77), NULL, 3, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x1A, 0xC, 0, 0, pl, NULL);
        VibSetData(DataAdr(pG->core_data, 7), 14, 1);
        pl->work0 = 45;
        pl->r_no[2]++;
    case 1:
        if (pl->work0) {
            pl->work0--;
            LifeDownSet2(pPL, 10, 0, 0);
            if (pl->work0 == 0 && pG->pl_life <= 0) {
                PlSetDamageSe(13);
                PlSetDamage(6, 0, 0);
                break;
            }
        }
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* Stands up. */
void Em22_R1_11(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    int flag;

    switch (em->r_no[2]) {
    case 0:
        flag = 1;
        if (em->motion.flag & 0x40) {
            flag = 0x41;
        }
        if (wk->abs_ang < RAD(90.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 20), EmMotion(em, 49), 3, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 50), 3, flag, 0);
        }
        wk->timer = 15;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            wk->flag |= 2;
        }
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL) && !Em22GotoCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* The tentacles come out of its back. */
void Em22_R1_12(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    wk->flag |= 0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), EmMotion(em, 44), 3, 1, 0);
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 6, 1, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 6, 0, 0, em, NULL);
        }
        em->r_no[2]++;
    case 1:
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            if (Em22GotoCk(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->motion.seq_flag & 1) {
            Em22TentacleSet(em);
        }
        break;
    }
}

/* Jumps over something. */
void Em22_R1_13(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;
    float floor;
    float add;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 60), EmMotion(em, 61), 3, 1, 0);
        PSMTXRotRad(mat, 'y', em->ang.y);
        TransMatrix(mat, em->pos);
        pos.x = 0.0f;
        pos.y = 500.0f;
        pos.z = 4356.0f;
        PSMTXMultVec(mat, &pos, &pos);
        floor = SatMgr.getFloor(&pos, NULL, 1000.0f, 100000.0f, 0);
        if (floor == -100000.0f) {
            floor = em->pos.y;
        }
        wk->turn = floor - em->pos.y;
        em->r_no[2]++;
    case 1:
        add = wk->turn * 0.1f;
        em->pos.y += add;
        wk->turn -= add;
        wk->flag |= 0x88;
        Em22LeanMove(em, 0.0f);
        if (MotionMove(em, NULL) && !Em22GotoCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em22BreathSet(em, 1);
}

void Em22_R0_Damage(cEm22* em)
{
    Em22_Dm_tbl[em->r_no[1]](em);
}

void Em22_R1_Dm_00(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    void* mot;
    int flag;

    switch (em->r_no[2]) {
    case 0:
        switch (Rnd() & 3) {
        case 0:
        default:
            mot = EmMotion(em, 16);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 16);
            flag = 0x41;
            break;
        case 2:
            mot = EmMotion(em, 69);
            flag = 1;
            break;
        case 3:
            mot = EmMotion(em, 69);
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, mot, NULL, 3, flag, 0);
        SndCall(8, 0xC, &em->pos, em->id, 0, em);
        wk->aimed_count = 0;
        wk->timer = 8;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em22AimedCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() & 1) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xA;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->atk_wait == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0 && !(Rnd() & 3)) {
                em->dmg_info.time = 5;
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

/* Is thrown to the ground. */
void Em22_R1_Dm_01(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    cModelInfo* info;
    void* mot;
    void* seq;
    int flag;
    float ang;
    float abs_ang;
    float floor;

    wk->flag |= 2;
    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        abs_ang = ABSF(ang);
        if (ang < 0.0f) {
            em->r_no[3] = 3;
        } else {
            em->r_no[3] = 2;
        }
        if (abs_ang < RAD(45.0f)) {
            em->r_no[3] = 0;
        }
        if (abs_ang > RAD(135.0f)) {
            em->r_no[3] = 1;
        }
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 18);
            seq = EmMotion(em, 47);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 17);
            seq = EmMotion(em, 46);
            flag = 1;
            break;
        case 2:
            mot = EmMotion(em, 19);
            seq = EmMotion(em, 48);
            flag = 1;
            break;
        case 3:
            mot = EmMotion(em, 19);
            seq = EmMotion(em, 48);
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, mot, seq, 3, flag, 0);
        switch (em->r_no[3]) {
        case 0:
        default:
            wk->speed.x = 0.0f;
            wk->speed.y = -100.0f;
            wk->speed.z = -200.0f;
            break;
        case 1:
            wk->speed.x = 0.0f;
            wk->speed.y = -100.0f;
            wk->speed.z = 200.0f;
            break;
        case 2:
            wk->speed.x = -200.0f;
            wk->speed.y = -100.0f;
            wk->speed.z = 0.0f;
            break;
        case 3:
            wk->speed.x = 200.0f;
            wk->speed.y = -100.0f;
            wk->speed.z = 0.0f;
            break;
        }
        PSMTXMultVecSR(em->mat, &wk->speed, &wk->speed);
        if (em->hp <= 0) {
            SndStop(wk->voice_id, 0);
            SndCall(8, 0x1E, &em->pos, em->id, 0, em);
        } else {
            SndCall(8, 0xC, &em->pos, em->id, 0, em);
        }
        wk->timer = 1;
        wk->camera_no = 0;
        wk->timer2 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->atari_info.flag &= ~0x300;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 2) {
            if (ChkWaterEffectEnable(em->pos)) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 0x1A, 4, 0, 0, NULL, NULL);
            }
            floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
                wk->timer = 0;
            } else {
                em->r_no[2] = 2;
            }
        }
        if (wk->timer) {
            wk->flag |= 0x88;
        } else {
            wk->flag &= ~0x88;
        }
        break;
    case 2:
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 83);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 85);
            flag = 1;
            break;
        case 2:
            mot = EmMotion(em, 87);
            flag = 1;
            break;
        case 3:
            mot = EmMotion(em, 87);
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, mot, NULL, 3, flag, 0);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x88;
        wk->timer2++;
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        wk->speed.y -= 20.0f;
        MotionMove(em, NULL);
        floor = SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->speed.x = 0.0f;
            wk->speed.y = 0.0f;
            wk->speed.z = 0.0f;
            wk->timer = 0;
            LifeDownSet(em, wk->timer2 * 50, 0);
            em->r_no[2]++;
        }
        break;
    case 4:
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 84);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 86);
            flag = 1;
            break;
        case 2:
            mot = EmMotion(em, 88);
            flag = 1;
            break;
        case 3:
            mot = EmMotion(em, 88);
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, mot, NULL, 3, flag, 0);
        SndCall(8, 0x10, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->atari_info.flag &= ~0x300;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (wk->flag & 0x400) {
        info = em->model_info;
        while (info) {
            if (info->color.r > 0x20) {
                info->color.r -= 0x20;
            }
            info->color.g = info->color.r;
            info->color.b = info->color.r;
            info = info->next_info;
        }
    }
}

void Em22_R0_Die(cEm22* em)
{
    em->route_ck = 0;
    Em22_Die_tbl[em->r_no[1]](em);
}

/* Melts away. */
void Em22_R1_Die_00(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.flag &= ~0x300;
        em->atari_info.flag |= 8;
        EmSetDie(em);
        EmReserveDropItem(em);
        EmSetDieCnt(em);
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 5, 0, 0, em, NULL);
        for (u32 i = 0; i < 5; i++) {
            if (wk->tentacle[i]) {
                wk->tentacle[i]->clearLostWait();
                wk->tentacle[i] = NULL;
            }
        }
        wk->timer = 30;
        wk->timer2 = 150;
        wk->scale_y = 1.0f;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                SndCall(8, 0x26, &em->pos, em->id, 0, em);
            }
        } else {
            wk->scale_y -= 0.01f;
            if (wk->scale_y < 0.1f) {
                wk->scale_y = 0.1f;
            }
            em->pos.y -= 3.0f;
        }
        TransMatrix(em->mat, em->pos);
        if (wk->timer2) {
            wk->timer2--;
        } else {
            em->alpha -= 0.1f;
            if (em->alpha <= 0.0f) {
                em->alpha = 0.0f;
                em->setTrans(false);
                em->be_flag |= 0x4000;
                em->r_no[2]++;
            }
        }
        break;
    }
}

void Em22RouteCk(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;

    if (em->hp <= 0) {
        return;
    }
    if (RouteCkTiming(em)) {
        return;
    }
    wk->flag &= ~1;
    RouteCkToPos(em, &pPL->pos, &wk->pl_pos, 0, NULL);
    wk->pl_ang = Muku(&em->pos, &wk->pl_pos, em->ang.y, PI);
    wk->pl_abs_ang = ABSF(wk->pl_ang);
    pos0.x = em->pos.x;
    pos0.y = em->pos.y + 500.0f;
    pos0.z = em->pos.z;
    pos1.x = pPL->pos.x;
    pos1.y = pPL->pos.y + 500.0f;
    pos1.z = pPL->pos.z;
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) == 0) {
        wk->flag |= 1;
    }
    wk->goal = wk->pl_pos;
    wk->ang = wk->pl_ang;
    wk->abs_ang = wk->pl_abs_ang;
    wk->dist = em->pl_dist;
    wk->target_em = pPL;
    wk->route_dist = RouteCkPosToPosDis(&em->pos, &pPL->pos);
    if (wk->goto_flag) {
        RouteCkToPos(em, &wk->goto_pos, &wk->goal, 0, NULL);
        wk->ang = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        wk->abs_ang = ABSF(wk->ang);
        wk->dist = SQ_DIST_XZ(&em->pos, &wk->goto_pos);
        return;
    }
    if (wk->escape_time) {
        RouteCkEscEm(em, pPL, &wk->goal);
        wk->ang = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        wk->abs_ang = ABSF(wk->ang);
    }
}

/* Leans to the side to which it turns. */
void Em22LeanMove(cEm22* em, float ang)
{
    EM22_WORK* wk = &em->wk;
    Mtx mat;
    Vec axis;
    float lean;

    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->motion.state |= 0x40000000;
    lean = 0.0f;
    if (ang > 0.0f) {
        lean = -RAD(30.0f);
    }
    if (ang < 0.0f) {
        lean = RAD(30.0f);
    }
    ang = ABSF(ang);
    if (ang < RAD(2.8125f)) {
        lean = 0.0f;
    }
    wk->lean = wk->lean * 0.8f + lean * 0.2f;
    lean = ABSF(wk->lean);
    if (lean > 0.001f) {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        PSMTXMultVecSR(em->mat, &axis, &axis);
        PSMTXRotAxisRad(mat, &axis, wk->lean);
        PSMTXConcat(mat, em->mat, em->mat);
    }
    TransMatrix(em->mat, em->pos);
}

/* Looks at the player. */
void Em22NeckMove(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    cParts* pl_parts = pPL->getPartsPtr(4);
    cParts* parts = em->getPartsPtr(4);
    Mtx mat;
    Vec d;
    float ang;

    if (wk->flag & 4) {
        ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f));
        wk->neck_ang_y += Muku2(wk->neck_ang_y, ang, RAD(5.625f));
        PSVECSubtract(&pl_parts->world, &parts->world, &d);
        ang = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
        if (ang > RAD(70.0f)) {
            ang = RAD(70.0f);
        }
        if (ang < -RAD(70.0f)) {
            ang = -RAD(70.0f);
        }
        wk->neck_ang_x += Muku2(wk->neck_ang_x, ang, RAD(5.625f));
    } else {
        wk->neck_ang_x *= 0.9f;
        wk->neck_ang_y *= 0.9f;
    }
    ang = wk->neck_ang_y * (1.0f / 3.0f);
    parts = em->getPartsPtr(3);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = ang;
    parts->add_ang.z = 0.0f;
    parts = em->getPartsPtr(4);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = ang;
    parts->add_ang.z = 0.0f;
    parts = em->getPartsPtr(5);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = ang;
    parts->add_ang.z = 0.0f;
    ang = ABSF(wk->neck_ang_x);
    if (ang < 0.01f) {
        return;
    }
    ang = wk->neck_ang_x * (1.0f / 3.0f);
    parts = em->getPartsPtr(3);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->local_mat, mat, parts->local_mat);
    parts = em->getPartsPtr(4);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->local_mat, mat, parts->local_mat);
    parts = em->getPartsPtr(5);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->local_mat, mat, parts->local_mat);
}

void Em22YarareSet(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    YarareInit(em, 0.0f, -100.0f, -150.0f, 250.0f, 650.0f, 2, 5);
    YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 150.0f, 100.0f, 6, 5);
    YarareAdd(em, &wk->yarare[1], 0.0f, -400.0f, 0.0f, 100.0f, 400.0f, 11, 1);
    YarareAdd(em, &wk->yarare[2], 0.0f, -400.0f, 0.0f, 100.0f, 400.0f, 15, 1);
    YarareAdd(em, &wk->yarare[3], 0.0f, -400.0f, 0.0f, 150.0f, 200.0f, 20, 1);
    YarareAdd(em, &wk->yarare[4], 0.0f, -400.0f, 0.0f, 150.0f, 200.0f, 24, 1);
}

void Em22BloodSet(cEm22* em)
{
    bool near = false;

    if (em->dmg_info.yarare->dist2 < 3.6e7f) {
        near = true;
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            EmDmBloodSet2(em, 0x1A, 1, 0, 0, 0);
            break;
        }
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        EmDmBloodSet2(em, 0x1A, 0, 0, 0, 0);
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
        EmDmBloodSet2(em, 0x1A, 1, 0, 0, 0);
        break;
    }
}

int Em22GetDamage(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    u32 near = 0;
    int damage;

    if (em->dmg_info.yarare->dist2 < 3.6e7f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind <= WEP_ADA_BOW) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if ((wk->flag & 0x10) && (em->dmg_info.kind == WEP_GRE_LIGHT || em->dmg_info.kind == WEP_KLAUSER_GRE_LIGHT)) {
        em->hp = 0;
    }
    if ((wk->flag & 0x10) && em->dmg_info.kind == WEP_LASER) {
        damage = 9999;
    }
    return damage;
}

/* Something is behind the player, where the camera would be. */
bool Em22PlCameraCk(cEm22* em)
{
    Vec pos;
    Vec target;

    pos.x = -15.0f;
    pos.y = 225.0f;
    pos.z = -1604.0f;
    target.x = 115.0f;
    target.y = 349.0f;
    target.z = 136.0f;
    PSMTXMultVec(pPL->mat, &pos, &pos);
    PSMTXMultVec(pPL->mat, &target, &target);
    if (EatMgr.hitCheck(target, pos, NULL, NULL, 0, 0)) {
        return true;
    }
    return false;
}

void Em22PlCamera(cEm22* em, int no)
{
    EM22_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    Vec hit;
    Vec d;

    switch (no) {
    case 0:
    default:
        pos.x = -373.0f;
        pos.y = 101.0f;
        pos.z = -1260.0f;
        target.x = 196.0f;
        target.y = 358.0f;
        target.z = -45.0f;
        break;
    case 1:
        pos.x = 1221.0f;
        pos.y = 1748.0f;
        pos.z = 1085.0f;
        target.x = -137.0f;
        target.y = 211.0f;
        target.z = -208.0f;
        break;
    }
    PSMTXMultVec(pPL->mat, &pos, &pos);
    PSMTXMultVec(pPL->mat, &target, &target);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 0.2f);
    PosToPos(&cam->target, &target, &wk->camera.target, 0.2f);
    if (SQ_DIST(&wk->camera.pos, &wk->camera.target) > 100.0f) {
        PSVECSubtract(&wk->camera.pos, &wk->camera.target, &d);
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, 250.0f);
        PSVECAdd(&wk->camera.pos, &d, &wk->camera.pos);
        if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
            wk->camera.pos = hit;
        }
        PSVECSubtract(&wk->camera.pos, &d, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    wk->camera.fovy = 50.0f;
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

bool Em22TentacleWaitCk(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    if (wk->flag & 0x10) {
        return false;
    }
    if (wk->tentacle_wait) {
        wk->tentacle_wait--;
        return false;
    }
    return true;
}

void Em22TentacleSet(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    Vec sca;
    u16 frame;

    if (wk->flag & 0x10) {
        return;
    }
    frame = (*(u16*)EmMotion(em, 59) & 0x3FFF) / 5u;
    for (u32 i = 0; i < 5; i++) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = fRand1_1() * PI;
        ang.z = 0.0f;
        wk->tentacle[i] = (cObj16*)SetObj16((u32)EmMotion(em, 57), (u32)EmMotion(em, 58), em, em, i + 0x23, 5, &pos, &ang);
        if (wk->tentacle[i] == NULL) {
            continue;
        }
        MotSetObj16(wk->tentacle[i], (u32)EmMotion(em, 59), 4, frame * i);
        switch (i) {
        case 0:
        case 4:
            sca.x = 1.3f;
            sca.y = 1.3f;
            sca.z = 1.3f;
            break;
        default:
            sca.x = 1.5f;
            sca.y = 1.5f;
            sca.z = 1.5f;
            break;
        }
        wk->tentacle[i]->setScale(&sca);
    }
    wk->flag |= 0x10;
}

void Em22TentacleSet2(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    Vec sca;
    u16 frame;

    frame = (*(u16*)EmMotion(em, 73) & 0x3FFF) / 3u;
    for (u32 i = 0; i < 3; i++) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->tentacle2[i] = (cObj16*)SetObj16((u32)EmMotion(em, 71), (u32)EmMotion(em, 72), em, em, i + 0x23, 6, &pos, &ang);
        if (wk->tentacle2[i] == NULL) {
            continue;
        }
        MotSetObj16(wk->tentacle2[i], (u32)EmMotion(em, 73), 4, frame * i);
        sca.x = 1.0f;
        sca.y = 1.0f;
        sca.z = 1.0f;
        wk->tentacle2[i]->setScale(&sca);
        wk->tentacle2[i]->parts_tbl = (s32)Em22_tentacle_parts_tbl;
    }
}

void Em22TentacleMotSet(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    for (u32 i = 0; i < 3; i++) {
        if (wk->tentacle2[i] == NULL) {
            continue;
        }
        switch (i) {
        case 0:
        case 2:
        default:
            MotSetObj16(wk->tentacle2[i], (u32)EmMotion(em, 73), 5, 0);
            break;
        case 1:
            MotSetObj16(wk->tentacle2[i], (u32)EmMotion(em, 73), 0x45, 0);
            break;
        }
    }
}

void Em22TentacleMotSet2(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    for (u32 i = 0; i < 3; i++) {
        if (wk->tentacle2[i] == NULL) {
            continue;
        }
        switch (i) {
        case 0:
        case 2:
        default:
            MotSetObj16(wk->tentacle2[i], (u32)EmMotion(em, 76), 1, 0);
            break;
        case 1:
            MotSetObj16(wk->tentacle2[i], (u32)EmMotion(em, 76), 0x41, 0);
            break;
        }
    }
}

void Em22TentacleMotSet3(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    for (u32 i = 0; i < 3; i++) {
        if (wk->tentacle2[i] == NULL) {
            continue;
        }
        switch (i) {
        default:
            MotSetObj16(wk->tentacle2[i], (u32)EmMotion(em, 74), 1, 0);
            break;
        case 1:
            MotSetObj16(wk->tentacle2[i], (u32)EmMotion(em, 75), 0x41, 0);
            break;
        case 2:
            MotSetObj16(wk->tentacle2[i], (u32)EmMotion(em, 75), 1, 5);
            break;
        }
    }
}

void Em22TentacleClear(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    if (wk->flag & 0x200) {
        return;
    }
    for (u32 i = 0; i < 3; i++) {
        if (wk->tentacle2[i]) {
            wk->tentacle2[i]->clearLostWait();
            wk->tentacle2[i] = NULL;
        }
    }
}

/* Its back opens, where the tentacles come out. */
void Em22BackMove(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    cParts* parts;

    if (!(wk->flag & 0x10)) {
        return;
    }
    parts = em->getPartsPtr(31);
    parts->ang.z = parts->ang.z * 0.9f + RAD(50.0f) * 0.1f;
    parts = em->getPartsPtr(32);
    parts->ang.z = parts->ang.z * 0.9f + -RAD(50.0f) * 0.1f;
    parts = em->getPartsPtr(33);
    parts->ang.z = parts->ang.z * 0.9f + RAD(50.0f) * 0.1f;
    parts = em->getPartsPtr(34);
    parts->ang.z = parts->ang.z * 0.9f + -RAD(50.0f) * 0.1f;
}

/* The player aims at it. */
bool Em22AimedCk(cEm22* em)
{
    Mtx mat;
    Vec pos;
    float ang;

    if (pPL->r_no[0] != 0) {
        return false;
    }
    if (pPL->r_no[1] != 6) {
        return false;
    }
    if (em->pl_dist > 6.4e7f) {
        return false;
    }
    if (pG->wep_no == WEP_KNIFE) {
        return false;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    if (ABSF(ang) > RAD(60.0f)) {
        return false;
    }
    if (pPL->wep->obj->target_em && pPL->wep->obj->target_em == em) {
        return true;
    }
    PSMTXInverse(pPL->getPartsPtr(10)->mat, mat);
    PSMTXMultVec(mat, &em->getPartsPtr(0)->world, &pos);
    if (pos.x > 0.0f) {
        return false;
    }
    if (pos.z > 500.0f) {
        return false;
    }
    if (pos.z < -500.0f) {
        return false;
    }
    if (pos.y > 500.0f) {
        return false;
    }
    if (pos.y < -500.0f) {
        return false;
    }
    return true;
}

void Em22DieScaleMove(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;
    Vec sca;

    if (em->r_no[0] != 3) {
        return;
    }
    if (em->r_no[1] != 0) {
        return;
    }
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

void Em22SeMove(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    u8 no = em->motion.se_no;

    if (no == 0) {
        return;
    }
    no--;
    switch (no) {
    case 0:
    case 1:
        Ctrl11SetSe(wk->ctrl11, em, 3, no, 12);
        break;
    case 2:
        Ctrl11SetSe(wk->ctrl11, em, 3, no, 13);
        break;
    case 4:
    case 5:
    case 8:
    case 9:
        wk->voice_id = Ctrl11SetSe(wk->ctrl11, em, 10, no, 14);
        break;
    default:
        return;
    }
    em->motion.se_no = 0;
}

/* It is stopped by something over which it can jump. */
bool Em22WallCk(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    cParts* parts;
    Vec norm;
    Mtx mat;
    Vec pos0;
    Vec pos1;

    if (wk->stop_count < 2) {
        return false;
    }
    if (wk->abs_ang > RAD(30.0f)) {
        return false;
    }
    parts = em->getPartsPtr(2);
    PSMTXCopy(em->mat, mat);
    TransMatrix(mat, parts->world);
    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 500.0f;
    pos1.z = 600.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, &norm, 0, 0) & 0x80020) {
        em->ang.y = Vu0Atan2f(-norm.x, -norm.z);
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

bool Em22PlRunCk(cEm22* em)
{
    if (pPL->r_no[0] != 0) {
        return false;
    }
    return pPL->r_no[1] == 3;
}

/* The player runs at it. */
bool Em22PlRunCk2(cEm22* em)
{
    Mtx mat;
    Vec pos;
    float ang;

    if (pPL->r_no[0] != 0) {
        return false;
    }
    if (pPL->r_no[1] != 3) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    if (ABSF(ang) > RAD(45.0f)) {
        return false;
    }
    PSMTXInverse(pPL->mat, mat);
    PSMTXMultVec(mat, &em->pos, &pos);
    if (pos.x > 1500.0f) {
        return false;
    }
    if (pos.x < -1500.0f) {
        return false;
    }
    return true;
}

void Em22WaterEffSet(cEm22* em)
{
    cParts* parts;

    if (!(em->motion.seq_flag & 0x3C)) {
        return;
    }
    if (!ChkWaterEffectEnable(em->pos)) {
        return;
    }
    if (em->motion.seq_flag & 4) {
        parts = em->getPartsPtr(12);
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x1A, 3, 1, 0, em, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x1A, 3, 0, 0, NULL, NULL);
        }
    }
    if (em->motion.seq_flag & 8) {
        parts = em->getPartsPtr(16);
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x1A, 3, 1, 0, em, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x1A, 3, 0, 0, NULL, NULL);
        }
    }
    if (em->motion.seq_flag & 0x10) {
        parts = em->getPartsPtr(21);
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x1A, 3, 1, 0, em, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x1A, 3, 0, 0, NULL, NULL);
        }
    }
    if (em->motion.seq_flag & 0x20) {
        parts = em->getPartsPtr(25);
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x1A, 3, 1, 0, em, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x1A, 3, 0, 0, NULL, NULL);
        }
    }
}

/* Goes back from the player, when he is too near for the tentacles. */
void Em22PlPosCk(cEm22* em)
{
    Vec d;
    Vec pos0;
    Vec pos1;

    if (em->pl_dist > 6250000.0f) {
        return;
    }
    PSVECSubtract(&em->pos, &pPL->pos, &d);
    d.y = 0.0f;
    VECNormalize(&d, &d);
    PSVECScale(&d, &d, 2500.0f);
    pos0 = pPL->pos;
    pos0.y = em->pos.y + 500.0f;
    pos1 = pos0;
    PSVECAdd(&pos1, &d, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) == 0) {
        pos1.y = SatMgr.getFloor(&pos1, NULL, 600.0f, 100000.0f, 0);
        em->pos = pos1;
    }
}

/* Its breath: type 1 while it runs. */
void Em22BreathSet(cEm22* em, u32 type)
{
    EM22_WORK* wk = &em->wk;

    if (wk->breath_wait) {
        wk->breath_wait--;
        return;
    }
    switch (type) {
    case 0:
    default:
        wk->breath_wait = 8;
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 8, 1, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 8, 0, 0, em, NULL);
        }
        break;
    case 1:
        wk->breath_wait = 14;
        if (em->be_flag & BE_NO_SUSPEND) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 9, 1, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x1A, 9, 0, 0, em, NULL);
        }
        break;
    }
}

bool Em22GotoCk(cEm22* em)
{
    EM22_WORK* wk = &em->wk;

    if (wk->goto_flag == 0) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

void cEm22::setGoto(tagVec* pos, u32 flag)
{
    cEm22* em = this;
    EM22_WORK* wk = &em->wk;
    float floor;

    wk->goto_flag = flag;
    wk->goto_pos = *pos;
    floor = SatMgr.getFloor(&wk->goto_pos, NULL, 600.0f, 100000.0f, 0);
    if (floor != -100000.0f) {
        wk->goto_pos.y = floor + 50.0f;
    }
}

bool Em22ScreenCk(cEm22* em)
{
    Vec scr;
    Vec pos;

    pos = em->pos;
    if (GetScreenPos(pos, &scr)) {
        if (scr.x > 0.0f && scr.x < 512.0f && scr.y > 0.0f && scr.y < 448.0f) {
            return true;
        }
    }
    pos = em->getPartsPtr(4)->world;
    if (GetScreenPos(pos, &scr)) {
        if (scr.x > 0.0f && scr.x < 512.0f && scr.y > 0.0f && scr.y < 448.0f) {
            return true;
        }
    }
    return false;
}

/* Opens a door that stops it. */
void Em22DoorCk(cEm22* em)
{
    EM22_WORK* wk = &em->wk;
    EM_DOOR_WORK* dw;
    Vec pos;
    float ang;

    if (wk->stop_count % 10 != 5) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmDoor* door = (cEmDoor*)EmMgr.fastAt(i);
        if (!door->isAlive()) {
            continue;
        }
        if (door->id != EM_ID_DOOR) {
            continue;
        }
        if (door->hp <= 0) {
            continue;
        }
        if (SQ_DIST(&em->pos, &door->pos) > 6250000.0f) {
            continue;
        }
        dw = &door->wk;
        ang = Muku2(dw->base_ang, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(dw->inv_mat, &em->pos, &pos);
        if (ang < RAD(90.0f)) {
            if (pos.z > 0.0f) {
                continue;
            }
            if (pos.z < -800.0f) {
                continue;
            }
        } else {
            if (pos.z < 0.0f) {
                continue;
            }
            if (pos.z > 800.0f) {
                continue;
            }
        }
        if (pos.x > dw->width) {
            continue;
        }
        if (pos.x < -dw->width) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        switch (door->ckOpen()) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            continue;
        }
        door->setOpen(&em->pos, 0, 0, 0);
    }
}

/* inline functions */
