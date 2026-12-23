#include "include_asm.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em39.h"
#include "act_btn.h"
#include "atari.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "ctrl14.h"
#include "dmg.h"
#include "debug.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "EtcModel.h"
#include "em_atck.h"
#include "em_door.h"
#include "em_set.h"
#include "em_shield.h"
#include "em_switch.h"
#include "em_wep.h"
#include "em_window.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
#include "est.h"
#include "foot_shadow.h"
#include "game.h"
#include "geometry.h"
#include "new.h"
#include "sub.h"
#include "math.h"
#include "item.h"
#include "light.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_wep.h"
#include "obj10.h"
#include "obj12.h"
#include "obj13.h"
#include "obj15.h"
#include "obj16.h"
#include "obj1d.h"
#include "obj_wep.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "sce_at.h"
#include "sce_com.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"

/* The functions of this file in their order; Em39_R1_1B = the state r_no[1] 0x1B. */
static void Em39DamageCk(cEm39* em);
void Em39Init(cEm* em);
static void Em39_R0_Init(cEm39* em);
static void Em39SetHandModel(cEm39* em, u32 no);
static void Em39SetBodyModel(cEm39* em);
static void Em39_R0_Move(cEm39* em);
static void Em39_R1_ck_none(cEm39* em);
static void Em39_R1_00(cEm39* em);
static void Em39_R1_01(cEm39* em);
static void Em39_R1_02(cEm39* em);
static void Em39PlAct_00(cPlayer* pl);
static void Em39_R1_03(cEm39* em);
static void Em39PlAct_01(cPlayer* pl);
static void Em39_R1_04(cEm39* em);
static void Em39_R1_05(cEm39* em);
static void Em39_R1_06(cEm39* em);
static void Em39_R1_07(cEm39* em);
static void Em39_R1_08(cEm39* em);
static void Em39_R1_09(cEm39* em);
static void Em39_R1_0A(cEm39* em);
static void Em39_R1_0B(cEm39* em);
static void Em39_R1_0C(cEm39* em);
static void Em39_R1_0D(cEm39* em);
static void Em39_R1_0E(cEm39* em);
static void Em39_R1_0F(cEm39* em);
static void Em39_R1_10(cEm39* em);
static void Em39_R1_11(cEm39* em);
static void Em39_R1_12(cEm39* em);
static void Em39_R1_13(cEm39* em);
static void Em39_R1_14(cEm39* em);
static void Em39_R1_15(cEm39* em);
static void Em39_R1_16(cEm39* em);
static void Em39_R1_17(cEm39* em);
static void Em39_R1_18(cEm39* em);
static void Em39_R1_19(cEm39* em);
static void Em39_R1_ck_1A(cEm39* em);
static void Em39_R1_1A(cEm39* em);
static void Em39_R1_1B(cEm39* em);
static void Em39PlCatch_00(cPlayer* pl);
static void Em39_R1_1C(cEm39* em);
static void Em39PlCatch_01(cPlayer* pl);
static void Em39_R1_1D(cEm39* em);
static void Em39_R1_1E(cEm39* em);
static void Em39_R1_1F(cEm39* em);
static void Em39_R1_20(cEm39* em);
static void Em39_R1_21(cEm39* em);
static void Em39_R1_22(cEm39* em);
static void Em39_R1_23(cEm39* em);
static void Em39_R1_24(cEm39* em);
static void Em39_R1_25(cEm39* em);
static void Em39_R1_26(cEm39* em);
static void Em39_R1_ck_27(cEm39* em);
static void Em39_R1_27(cEm39* em);
static void Em39_R1_28(cEm39* em);
static void Em39_R1_ck_29(cEm39* em);
static void Em39_R1_29(cEm39* em);
static void Em39_R1_2A(cEm39* em);
static void Em39PlDamage_00(cPlayer* pl);
static void Em39ActAvoid(cEm* e);
static void Em39PlAvoid_00(cPlayer* pl);
static void Em39ActAvoid2(cEm* e);
static void Em39PlAvoid_01(cPlayer* pl);
static void Em39_R1_ck_2B(cEm39* em);
static void Em39_R1_2B(cEm39* em);
static void Em39_R1_ck_2C(cEm39* em);
static void Em39_R1_2C(cEm39* em);
static void Em39_R1_2D(cEm39* em);
static void Em39PlCatch_02(cPlayer* pl);
static void Em39_R1_2E(cEm39* em);
static void Em39PlAct_02(cPlayer* pl);
static void Em39_R1_2F(cEm39* em);
static void Em39_R1_30(cEm39* em);
static void Em39_R0_Damage(cEm39* em);
static void Em39_R1_Dm_00(cEm39* em);
static void Em39_R1_Dm_01(cEm39* em);
static void Em39_R1_Dm_02(cEm39* em);
static void Em39_R1_Dm_03(cEm39* em);
static void Em39_R1_Dm_04(cEm39* em);
static void Em39_R1_Dm_05(cEm39* em);
static void Em39_R0_Die(cEm39* em);
static void Em39_R1_Die_00(cEm39* em);
static void Em39_R1_Die_01(cEm39* em);
static void Em39RouteCk(cEm39* em);
static void Em39NeckMove(cEm39* em);
static void Em39WaistMove(cEm39* em);
static void Em39DispCk(cEm39* em);
static void Em39LaserSight(cEm39* em);
static bool Em39GunShoot(cEm39* em);
static void Em39ActCatch(cEm* e);
static void Em39PlDamage_01(cPlayer* pl);
static void Em39PlDamage_02(cPlayer* pl);
static void Em39CartridgeSet(cEm39* em);
static bool Em39AimedCk(cEm39* em);
static bool Em39AimedCk2(cEm39* em);
static bool Em39PartsHitCk(cEm39* em, u32 no, int parts);
static bool Em39AtkHitCk(cEm39* em, u32 no, Vec* pos, Vec* old);
static void Em39PlPosCk(cEm39* em);
static bool Em39JumpCk(cEm39* em, u32 flag);
static bool Em39LadderCk(cEm39* em);
static bool Em39DropCk(cEm39* em);
static bool Em39JumpPointCk(cEm39* em);
static void Em39BloodSet(cEm39* em);
static void Em39AimMotionSet(cEm39* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag);
static int Em39WarpCk(cEm39* em);
static bool Em39PointCk_00(cEm39* em);
static bool Em39PointCk_01(cEm39* em);
static bool Em39PointCk_02(cEm39* em);
static bool Em39PointCk_03(cEm39* em, u8 kind, u8 no0, u8 no1);
static void Em39DispWeapon(cEm39* em, u32 type);
static bool Em39CatchCk(cEm39* em);
static bool Em39CatchCk2(cEm39* em);
static void Em39ArrowSet(cEm39* em);
static void Em39ArrowShoot(cEm39* em, Vec* pos, u32 type);
static void Em39ArrowEffSet(cEm39* em, u32 type);
static bool Em39DoorCk(cEm39* em);
static void Em39ArmMove(cEm39* em);
static bool Em39WallAngCk(cEm39* em);
static bool Em39WallCk(cEm39* em);
static int Em39GetDamage(cEm39* em);
static bool Em39NextAct(cEm39* em);
static bool Em39GotoCk(cEm39* em);
static void Em39MotionVoice(cEm39* em);
static void Em39SetVoice(cEm39* em, u8 no);
static void Em39SetVoiceWait(cEm39* em, u16 wait, u8 no);
static void Em39VoiceMove(cEm39* em);
static bool Em39AttackCk(cEm39* em);
static bool Em39GunAtkCk(cEm39* em);
static bool Em39HeadHitCk(cEm39* em);
static void Em39FootSe(cEm39* em);
static void Em39StepSe(cEm39* em);
static void Em39KnifeHitCk(cEm39* em, u8 no);
static bool Em39NearPointCk(cEm39* em);

typedef void (*Em39Func)(cEm39* em);

extern FOOT_SHADOW_TBL Em39_fs_tbl;


/* By r_no[0]. */
static Em39Func Em39_R0_tbl[] = {
    Em39_R0_Init, Em39_R0_Move, Em39_R0_Damage, Em39_R0_Die,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em39Func Em39_R1_tbl[] = {
    Em39_R1_ck_none, Em39_R1_00,
    Em39_R1_ck_none, Em39_R1_01,
    Em39_R1_ck_none, Em39_R1_02,
    Em39_R1_ck_none, Em39_R1_03,
    Em39_R1_ck_none, Em39_R1_04,
    Em39_R1_ck_none, Em39_R1_05,
    Em39_R1_ck_none, Em39_R1_06,
    Em39_R1_ck_none, Em39_R1_07,
    Em39_R1_ck_none, Em39_R1_08,
    Em39_R1_ck_none, Em39_R1_09,
    Em39_R1_ck_none, Em39_R1_0A,
    Em39_R1_ck_none, Em39_R1_0B,
    Em39_R1_ck_none, Em39_R1_0C,
    Em39_R1_ck_none, Em39_R1_0D,
    Em39_R1_ck_none, Em39_R1_0E,
    Em39_R1_ck_none, Em39_R1_0F,
    Em39_R1_ck_none, Em39_R1_10,
    Em39_R1_ck_none, Em39_R1_11,
    Em39_R1_ck_none, Em39_R1_12,
    Em39_R1_ck_none, Em39_R1_13,
    Em39_R1_ck_none, Em39_R1_14,
    Em39_R1_ck_none, Em39_R1_15,
    Em39_R1_ck_none, Em39_R1_16,
    Em39_R1_ck_none, Em39_R1_17,
    Em39_R1_ck_none, Em39_R1_18,
    Em39_R1_ck_none, Em39_R1_19,
    Em39_R1_ck_1A, Em39_R1_1A,
    Em39_R1_ck_none, Em39_R1_1B,
    Em39_R1_ck_none, Em39_R1_1C,
    Em39_R1_ck_none, Em39_R1_1D,
    Em39_R1_ck_none, Em39_R1_1E,
    Em39_R1_ck_none, Em39_R1_1F,
    Em39_R1_ck_none, Em39_R1_20,
    Em39_R1_ck_none, Em39_R1_21,
    Em39_R1_ck_none, Em39_R1_22,
    Em39_R1_ck_none, Em39_R1_23,
    Em39_R1_ck_none, Em39_R1_24,
    Em39_R1_ck_none, Em39_R1_25,
    Em39_R1_ck_none, Em39_R1_26,
    Em39_R1_ck_27, Em39_R1_27,
    Em39_R1_ck_none, Em39_R1_28,
    Em39_R1_ck_29, Em39_R1_29,
    Em39_R1_ck_none, Em39_R1_2A,
    Em39_R1_ck_2B, Em39_R1_2B,
    Em39_R1_ck_2C, Em39_R1_2C,
    Em39_R1_ck_none, Em39_R1_2D,
    Em39_R1_ck_none, Em39_R1_2E,
    Em39_R1_ck_none, Em39_R1_2F,
    Em39_R1_ck_none, Em39_R1_30,
};

static Em39Func Em39_Dm_tbl[] = {
    Em39_R1_Dm_00, Em39_R1_Dm_01, Em39_R1_Dm_02, Em39_R1_Dm_03, Em39_R1_Dm_04, Em39_R1_Dm_05,
};

static Em39Func Em39_Die_tbl[] = {
    Em39_R1_Die_00, Em39_R1_Die_01,
};

/* Which part takes whose place when a motion is mirrored. */
static s16 Em39_parts_tbl[] = {
      0,   1,   2,   3,   4,  11,  12,  13,  14,  15,  16,   5,   6,   7,   8,   9,
     10,  17,  22,  23,  24,  25,  18,  19,  20,  21,  26,  27,  28,  29,  30,  31,
     33,  32,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,
     63,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

/* How hard his weapons and his arm hit. */
static ATK_INFO Em39_atk[] = {
    { 300.0f, 8, 800, 0, 10 },
    { 300.0f, 8, 1500, 0, 10 },
    { 200.0f, 8, 800, 0, 10 },
    { 6000.0f, 8, 1000, 0, 10 },
    { 200.0f, 8, 1000, 0, 10 },
    { 200.0f, 8, 1000, 0, 10 },
    { 200.0f, 8, 1500, 0, 10 },
    { 200.0f, 8, 1500, 0, 10 },
    { 200.0f, 8, 500, 0, 10 },
    { 200.0f, 8, 500, 0, 10 },
    { 200.0f, 8, 500, 0, 10 },
};

/* The knife in the player's hand while the two fight. */
static cObjWep* Em39_pl_wep = NULL;

extern "C" void _prolog()
{
    EmInitFunc = Em39Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em39Init(cEm* em)
{
    new (em) cEm39;
}

cEm39::~cEm39()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    if (wk->wep && wk->wep->isAlive()) {
        EmMgr.destroy(wk->wep);
    }
    if (wk->wep2 && wk->wep2->isAlive()) {
        EmMgr.destroy(wk->wep2);
    }
    if (wk->wep3 && wk->wep3->isAlive()) {
        EmMgr.destroy(wk->wep3);
    }
    if (wk->wep4 && wk->wep4->isAlive()) {
        EmMgr.destroy(wk->wep4);
    }
    if (wk->field_0x7d4 && wk->field_0x7d4->isAlive()) {
        ObjMgr.destroy(wk->field_0x7d4);
    }
}

void cEm39::setNoSuspend(int flag)
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    cModel::setNoSuspend(flag);
    if (wk->wep) {
        wk->wep->setNoSuspend(flag);
    }
    if (wk->wep2) {
        wk->wep2->setNoSuspend(flag);
    }
    if (wk->wep3) {
        wk->wep3->setNoSuspend(flag);
    }
    if (wk->wep4) {
        wk->wep4->setNoSuspend(flag);
    }
    if (wk->field_0x7d4) {
        wk->field_0x7d4->setNoSuspend(flag);
    }
}

static void Em39DamageCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case 1:
        case 4:
        case 5:
        case 7:
            if (wk->field_0xa6c == 0) {
                if (wk->flag & 0x100) {
                    return;
                }
                wk->field_0xa6c = 120;
                if (!(em->field_0x11d == 2 || em->field_0x11d == 3)) {
                    LifeDownSet2(em, 200, 0, 1);
                    wk->field_0x7de += 200;
                    wk->field_0x7f8 += 200;
                    wk->field_0x7fc += 200;
                } else {
                    LifeDownSet2(em, 100, 0, 0);
                    wk->field_0x7de += 100;
                    wk->field_0x7f8 += 100;
                    wk->field_0x7fc += 100;
                }
                if (em->hp <= 0) {
                    EmSetDie(em);
                    EmSetDieCnt(em);
                    if (pG->room_no != 0x31C) {
                        em->r_no[0] = 3;
                        em->r_no[1] = 1;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                if (wk->flag & 8) {
                    return;
                }
                if (em->field_0x11d == 2 || em->field_0x11d == 3) {
                    if (wk->flag & 0x1000) {
                        wk->field_0x7f8 = 0;
                        em->r_no[0] = 2;
                        em->r_no[1] = 1;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                    wk->field_0x7f8 = 0;
                    em->r_no[0] = 2;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            break;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == 0x10) {
        em->dmg_info.time = 17;
    }
    YARARE_INFO* yarare = em->dmg_info.yarare;
    if (Em39HeadHitCk(em)) {
        if (em->dmg_info.kind != 0x19 && em->dmg_info.kind != 0x1F && em->dmg_info.kind != 0x20) {
            EmDmBloodSet2(em, 0x2F, 0x2D, 0, 0, 0);
            SndCall(8, 0x4C, &em->pos, em->id, 0, em);
        }
        return;
    }
    int damage = Em39GetDamage(em);
    if (!(em->field_0x11d == 2 || em->field_0x11d == 3)) {
        LifeDownSet2(em, damage, 0, 1);
    } else {
        LifeDownSet2(em, damage, 0, 0);
    }
    wk->field_0x7de += damage;
    Em39BloodSet(em);
    switch (em->dmg_info.kind) {
    default:
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
        break;
    case 0x19:
    case 0x1F:
    case 0x20:
        break;
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        EmSetDieCnt(em);
        if (pG->room_no != 0x31C) {
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x100) {
        return;
    }
    wk->field_0x7f8 += damage;
    wk->field_0x7fc += damage;
    if (em->field_0x11d == 2 || em->field_0x11d == 3) {
        if (yarare->field_0x2e == 5) {
            wk->field_0x7f8 = 0;
            if (wk->flag & 0x10000) {
                em->r_no[0] = 2;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return;
        }
        if (wk->flag & 0x1000) {
            return;
        }
        if (wk->field_0x7f8 > 200) {
            wk->field_0x7f8 = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (em->dmg_info.kind == 0x19 || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
        return;
    }
    if (wk->flag & 8) {
        return;
    }
    switch (em->dmg_info.kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
    case 17:
    case 20:
    case 21:
    case 27:
    case 29:
    case 38:
    case 39:
    case 43:
        if (yarare->field_0x2e == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x7f8 > 200) {
            wk->field_0x7f8 = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 9:
    case 10:
    case 40:
        if (yarare->field_0x2e == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 16:
    case 26:
        if (yarare->field_0x2e == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 7:
    case 8:
    case 33:
        if (yarare->field_0x2e == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x7f8 > 200) {
            wk->field_0x7f8 = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 5:
    case 6:
    case 15:
    case 19:
    case 41:
    case 44:
    case 45:
        if (yarare->field_0x2e == 5) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    default:
        em->r_no[0] = 2;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 23:
    case 42:
        em->r_no[0] = 2;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 14:
        break;
    }
}

void cEm39::move()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;
    float old_dist;
    float dist;

    if (em->r_no[0] != 0) {
        Em39DamageCk(em);
    }
    Em39PlPosCk(em);
    wk->flag &= 0xFE6AEA20;
    if (wk->field_0x7e0) {
        wk->field_0x7e0--;
    }
    if (wk->field_0x7e4) {
        wk->field_0x7e4--;
    }
    if (wk->field_0x7e8) {
        wk->field_0x7e8--;
    }
    if (wk->field_0x7f4) {
        wk->field_0x7f4--;
    }
    if (wk->field_0xa64) {
        wk->field_0xa64--;
    }
    if (wk->field_0xa6c) {
        wk->field_0xa6c--;
    }
    if (wk->field_0x800) {
        wk->field_0x800--;
    }
    if (wk->flag & 0x800) {
        if (wk->field_0xa68) {
            wk->field_0xa68--;
        }
    }
    if (wk->field_0x804) {
        wk->field_0x804--;
        if (wk->field_0x804 == 0) {
            em->atari_info.flag &= ~0x4;
            em->atari_info.set(500.0f, 400.0f, 10);
        }
    }
    em->be_flag &= ~0x10000000;
    em->clearStatus(EM_STATUS_3);
    Em39RouteCk(em);
    Em39_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    if (em->r_no[0] != 0) {
        Em39ArmMove(em);
    }
    Em39NeckMove(em);
    Em39WaistMove(em);
    em->partsWorldCalc();
    old_dist = SQRTF(SQ_DIST_XZ(&em->old_pos, &em->pos));
    if (em->motion.field_0xcc & 0x40) {
        em->atari_info.flag |= 0x8;
    } else {
        em->atari_info.flag &= ~0x8;
    }
    EmAtCheck(em);
    em->atari_info.move();
    if (!(em->motion.field_0xcc & 0x40)) {
        SatMgr.check(em, 0);
    }
    dist = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    if (dist < old_dist * 0.5f) {
        wk->field_0xa60++;
    } else {
        wk->field_0xa60 = 0;
    }
    if (wk->flag & 0x400) {
        em->field_0x188 = 0.0f;
    } else {
        em->field_0x188 += 0.1f;
        if (em->field_0x188 > 1.0f) {
            em->field_0x188 = 1.0f;
        }
    }
    if (em->motion.field_0xcc & 0x40) {
        if (em->field_0x15c_b[0] < 0xF7) {
            em->field_0x15c_b[0] += 8;
        } else {
            em->field_0x15c_b[0] = 0xFF;
        }
    } else {
        if (em->field_0x15c_b[0] > 8) {
            em->field_0x15c_b[0] -= 8;
        } else {
            em->field_0x15c_b[0] = 0;
        }
    }
    Em39LaserSight(em);
    Em39MotionVoice(em);
    Em39VoiceMove(em);
    if (em->be_flag & 2) {
        if (STA_CK(STATUS_FLAG_08)) {
            wk->field_0xa70 = 0;
        } else {
            wk->field_0xa70++;
        }
    } else {
        wk->field_0xa70 = 0;
    }
    Em39FootSe(em);
    Em39StepSe(em);
    if (pG->room_no != 0x31C) {
        EM_LIST* list = &pG->em_list[em->list_no];
        list->hp = em->hp;
    }
    CAMERA* cam = &pG->camera;
    int fade = 0;
    if (em->field_0x150) {
        if (em->field_0x150->y < 0.8f) {
            fade = 1;
        }
    } else {
        fade = 1;
    }
    if (cam->pos.y < em->pos.y) {
        fade = 1;
    }
    if ((wk->flag & 0x1000000) || fade) {
        if (em->field_0x15c_b[0] < 0xF7) {
            em->field_0x15c_b[0] += 8;
        } else {
            em->field_0x15c_b[0] = 0xFF;
        }
    } else {
        if (em->field_0x15c_b[0] > 8) {
            em->field_0x15c_b[0] -= 8;
        } else {
            em->field_0x15c_b[0] = 0;
        }
    }
    if (wk->field_0x7d4) {
        if (STA_CK(STATUS_FLAG_25)) {
            wk->field_0x7d4->field_0x156 = 0;
        } else {
            wk->field_0x7d4->field_0x156 = 1;
        }
    }
}

static void Em39_R0_Init(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    cModelInfo* info;
    Vec pos;
    Vec ang;

    switch (em->field_0x11d) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->field_0x480, 21), DataAdr(em->field_0x480, 23)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 16));
        if (info) {
            em->addModel(info);
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 6), DataAdr(em->field_0x480, 24));
        if (info) {
            em->addModel(info);
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 7), DataAdr(em->field_0x480, 18));
        if (info) {
            em->addModel(info);
        }
        {
            Vec pos;
            Vec ang;

            pos.x = 0.0f;
            pos.y = 146.0f;
            pos.z = 22.6f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->field_0x7d4 = SetObj12(DataAdr(em->field_0x480, 22), DataAdr(em->field_0x480, 25), &pos, &ang);
            if (wk->field_0x7d4) {
                wk->field_0x7d4->setParent(em, 4, 1);
            }
        }
        wk->field_0x7cc = ModInfoMgr.create(DataAdr(em->field_0x480, 9), DataAdr(em->field_0x480, 16));
        if (wk->field_0x7cc) {
            em->addModel(wk->field_0x7cc);
        }
        wk->field_0x7d0 = 0xFF;
        Em39SetHandModel(em, 1);
        break;
    case 2:
        if (em->modelInit(DataAdr(em->field_0x480, 26), DataAdr(em->field_0x480, 29)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 16));
        if (info) {
            em->addModel(info);
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 6), DataAdr(em->field_0x480, 30));
        if (info) {
            em->addModel(info);
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 27), DataAdr(em->field_0x480, 31));
        if (info) {
            em->addModel(info);
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 28), DataAdr(em->field_0x480, 32));
        if (info) {
            em->addModel(info);
        }
        wk->field_0x7cc = ModInfoMgr.create(DataAdr(em->field_0x480, 9), DataAdr(em->field_0x480, 16));
        if (wk->field_0x7cc) {
            em->addModel(wk->field_0x7cc);
        }
        wk->field_0x7d0 = 0xFF;
        Em39SetHandModel(em, 1);
        break;
    case 3:
        if (em->modelInit(DataAdr(em->field_0x480, 306), DataAdr(em->field_0x480, 309)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 307), DataAdr(em->field_0x480, 309));
        if (info) {
            em->addModel(info);
        }
        info = ModInfoMgr.create(DataAdr(em->field_0x480, 308), DataAdr(em->field_0x480, 309));
        if (info) {
            em->addModel(info);
        }
        wk->field_0x7d0 = 0xFF;
        Em39SetHandModel(em, 1);
        break;
    }
    em->be_flag |= 0x1000000;
    wk->wep = NULL;
    if (em->field_0x11d != 2 && em->field_0x11d != 3) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->wep = SetWeapon(DataAdr(em->field_0x480, 38), DataAdr(em->field_0x480, 37), &pos, &ang, 0);
        if (wk->wep) {
            wk->wep->setParent(em, 10, 0);
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
    }
    wk->wep2 = NULL;
    if (em->field_0x11d != 2 && em->field_0x11d != 3) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->wep2 = SetWeapon(DataAdr(em->field_0x480, 44), DataAdr(em->field_0x480, 43), &pos, &ang, 0);
        if (wk->wep2) {
            wk->wep2->setParent(em, 10, 0);
            wk->wep2->setTransMode(0);
        }
    }
    wk->wep3 = NULL;
    if (em->field_0x11d != 2 && em->field_0x11d != 3) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->wep3 = SetWeapon(DataAdr(em->field_0x480, 50), DataAdr(em->field_0x480, 49), &pos, &ang, 0);
        if (wk->wep3) {
            wk->wep3->setParent(em, 16, 0);
            wk->wep3->setTransMode(0);
        }
    }
    wk->wep4 = NULL;
    em->field_0x398 = &Em39_fs_tbl;
    em->field_0x314 = (s32)Em39_parts_tbl;
    em->motion.field_0xe4 = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 500.0f, 400.0f, 400.0f, 900.0f, 1, 0x2000, 10);
    em->state.setFlag(1);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 130.0f, 100.0f, 5, 1);
    YarareAdd(em, &wk->field_0x40, 0.0f, -30.0f, 0.0f, 200.0f, 300.0f, 2, 1);
    YarareAdd(em, &wk->field_0x80, -20.0f, -400.0f, 0.0f, 150.0f, 400.0f, 20, 1);
    YarareAdd(em, &wk->field_0xc0, 20.0f, -400.0f, 0.0f, 150.0f, 400.0f, 24, 1);
    YarareAdd(em, &wk->field_0x100, -300.0f, 0.0f, 0.0f, 100.0f, 400.0f, 9, 3);
    YarareAdd(em, &wk->field_0x140, 0.0f, 0.0f, 0.0f, 100.0f, 400.0f, 15, 3);
    YarareAdd(em, &wk->field_0x180, -20.0f, -300.0f, 0.0f, 170.0f, 300.0f, 19, 1);
    YarareAdd(em, &wk->field_0x1c0, 20.0f, -300.0f, 0.0f, 170.0f, 300.0f, 23, 1);
    YarareAdd(em, &wk->field_0x200, -300.0f, 0.0f, 0.0f, 120.0f, 300.0f, 8, 3);
    YarareAdd(em, &wk->field_0x240, 0.0f, 0.0f, 0.0f, 120.0f, 300.0f, 14, 3);
    if (em->field_0x11d == 2 || em->field_0x11d == 3) {
        YarareAdd(em, &wk->field_0x280, 0.0f, 0.0f, 0.0f, 50.0f, 60.0f, 98, 3);
        YarareAdd(em, &wk->field_0x2c0, 0.0f, 0.0f, 0.0f, 50.0f, 60.0f, 99, 3);
        YarareAddCube(em, &wk->field_0x300, 200.0f, -50.0f, 0.0f, 450.0f, 70.0f, 100.0f, 100, 3);
        YarareAdd(em, &wk->field_0x340, 0.0f, 0.0f, 0.0f, 50.0f, 60.0f, 101, 3);
        YarareAddCube(em, &wk->field_0x380, -120.0f, -30.0f, -50.0f, 250.0f, 60.0f, 100.0f, 102, 3);
        YarareAddCube(em, &wk->field_0x3c0, -120.0f, -30.0f, 0.0f, 250.0f, 60.0f, 50.0f, 123, 3);
        YarareAddCube(em, &wk->field_0x400, -120.0f, -30.0f, 0.0f, 300.0f, 60.0f, 50.0f, 124, 3);
        YarareAddCube(em, &wk->field_0x440, -120.0f, -30.0f, 0.0f, 300.0f, 60.0f, 50.0f, 125, 3);
        YarareAddCube(em, &wk->field_0x480, -120.0f, -30.0f, 0.0f, 400.0f, 60.0f, 50.0f, 126, 3);
        YarareAddCube(em, &wk->field_0x4c0, -120.0f, -30.0f, 0.0f, 250.0f, 60.0f, 50.0f, 127, 3);
    }
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->field_0x480, 4), 0x2F, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->neck_ang_x = 0.0f;
    wk->neck_ang_y = 0.0f;
    wk->field_0x7e0 = 0;
    wk->field_0x7e4 = 300;
    wk->field_0xa81 = 0;
    wk->field_0x7d8 = 10;
    wk->field_0xa8c = 0xFFFFFFFF;
    wk->point = NULL;
    wk->field_0xa87 = 0;
    wk->field_0xa64 = 0;
    wk->field_0xa68 = 450;
    wk->field_0x7de = 0;
    wk->field_0xa6c = 0;
    wk->field_0x7fc = 0;
    wk->field_0xa90 = 0;
    wk->field_0xa74 = 0x1D;
    wk->field_0x7e8 = 450;
    wk->field_0x848 = NULL;
    wk->field_0x804 = 0;
    wk->field_0xa92 = EspPullCoreKind();
    wk->field_0xa93 = EspPullCoreKind();
    switch (em->field_0x11d) {
    default:
        em->setStatus(EM_STATUS_5);
        switch (em->field_0x4bd) {
        case 0:
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 0x26;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 1:
        case 4:
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 115), EmMotion(em, 116), 0, 1, 0);
        break;
    case 2:
    case 3:
        em->setStatus(EM_STATUS_5);
        switch (em->field_0x4bd) {
        case 0:
        default:
            if (pG->room_no == 0x51C && em->field_0x11d == 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x30;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case 1:
            em->r_no[0] = 1;
            em->r_no[1] = 4;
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
        case 5:
        case 6:
            em->r_no[0] = 1;
            em->r_no[1] = 0x2F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 246), NULL, 0, 1, 0);
        break;
    }
    MotionMove(em, NULL);
    Em39_R0_Move(em);
}

static void Em39SetHandModel(cEm39* em, u32 no)
{
    EM39_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 adr;

    if (wk->field_0x7d0 == no) {
        return;
    }
    wk->field_0x7d0 = no;
    switch (no) {
    default:
    case 0:
        adr = DataAdr(em->field_0x480, 10);
        break;
    case 1:
        adr = DataAdr(em->field_0x480, 11);
        break;
    case 2:
        adr = DataAdr(em->field_0x480, 12);
        break;
    case 3:
        adr = DataAdr(em->field_0x480, 13);
        break;
    }
    info = ModInfoMgr.create(adr, DataAdr(em->field_0x480, 20));
    if (info) {
        if (wk->field_0x7c4) {
            em->swapModelInfo(wk->field_0x7c4->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->field_0x7c4 = info;
        info->be_flag |= 8;
    }
    if (em->field_0x11d == 2 || em->field_0x11d == 3) {
        return;
    }
    switch (no) {
    case 0:
        adr = DataAdr(em->field_0x480, 14);
        break;
    case 2:
        adr = DataAdr(em->field_0x480, 15);
        break;
    case 1:
    default:
        adr = DataAdr(em->field_0x480, 14);
        break;
    }
    info = ModInfoMgr.create(adr, DataAdr(em->field_0x480, 20));
    if (info) {
        if (wk->field_0x7c8) {
            em->swapModelInfo(wk->field_0x7c8->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->field_0x7c8 = info;
        info->be_flag |= 8;
    }
}

static void Em39SetBodyModel(cEm39* em)
{
    cModelInfo* info = ModInfoMgr.create(DataAdr(em->field_0x480, 33), DataAdr(em->field_0x480, 34));

    if (info) {
        em->swapModelInfo(em->model_info->model_data, info);
    }
}

static void Em39_R0_Move(cEm39* em)
{
    Em39_R1_tbl[em->r_no[1] * 2](em);
    Em39_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em39_R1_ck_none(cEm39* em)
{
}

static void Em39_R1_00(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->pos.x = 29231.0f;
        em->pos.y = 8658.0f;
        em->pos.z = -10844.0f;
        em->ang.y = 1.8654078f;
        MotionSetCore(em, &em->motion, EmMotion(em, 171), NULL, 0, 5, 0);
        em->be_flag |= 2;
        em->atari_info.off();
        Em39DispWeapon(em, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

static void Em39_R1_01(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->pos.x = -719.0f;
        em->pos.y = 2000.0f;
        em->pos.z = -4022.0f;
        em->ang.y = -1.9547688f;
        MotionSetCore(em, &em->motion, EmMotion(em, 171), NULL, 0, 5, 0);
        em->be_flag |= 2;
        em->atari_info.off();
        Em39DispWeapon(em, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

static void Em39_R1_02(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        em->pos.x = 220.09f;
        em->pos.y = 12000.0f;
        em->pos.z = -9402.42f;
        em->ang.y = -0.9032079f;
        MotionSetCore(em, &em->motion, EmMotion(em, 242), EmMotion(em, 243), 0, 1, 0);
        SetPlDamage(em, Em39PlAct_00);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x43, 0, wk->field_0xa92, em, NULL);
        wk->field_0xa87 = 6;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->flag |= 0x800000;
            em->atari_info.on();
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->motion.field_0xcc & 1) {
            em->atari_info.on();
            wk->field_0xa87 = 0;
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39PlAct_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        pl->pos.x = -1751.14f;
        pl->pos.y = 12000.0f;
        pl->pos.z = -7649.44f;
        pl->ang.y = 3.1415927f;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 293), NULL, 0, 1, 0);
        pl->field_0x958->setTrans(0, 0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            pl->field_0x958->setTrans(1, 0);
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em39_R1_03(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        em->pos.x = 94.95f;
        em->pos.y = 12000.0f;
        em->pos.z = -9417.92f;
        em->ang.y = -0.8901179f;
        MotionSetCore(em, &em->motion, EmMotion(em, 244), EmMotion(em, 245), 0, 1, 0);
        PlSetFace(1);
        LifeDownSet2(pPL, 1000, 0, 1);
        SetPlDamage(em, Em39PlAct_01);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x44, 0, wk->field_0xa92, em, NULL);
        wk->field_0xa87 = 6;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em39NearPointCk(em)) {
                Em39SetState(em, 1, 0x2E);
            } else {
                em->atari_info.on();
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39PlAct_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        pl->pos.x = -1736.93f;
        pl->pos.y = 12000.0f;
        pl->pos.z = -7639.26f;
        pl->ang.y = 2.8536134f;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 294), NULL, 0, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x45, 0, 0, pl, NULL);
        pl->field_0x958->setTrans(0, 0);
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em39_R1_04(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    if (em->field_0x11d != 2 && em->field_0x11d != 3 && em->r_no[2] == 0) {
        em->r_no[2] = 2;
    }
    switch (em->r_no[2]) {
    case 0:
        em->be_flag |= 2;
        em->atari_info.on();
        MotionSetCore(em, &em->motion, EmMotion(em, 246), EmMotion(em, 247), 3, 1, 10);
        wk->field_0xa87 = 8;
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        switch (em->field_0x11d) {
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 115), EmMotion(em, 116), 30, 5, 0);
            break;
        case 2:
        case 3:
            wk->field_0xa87 = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 214), NULL, 30, 5, 0);
            break;
        }
        em->be_flag |= 2;
        em->atari_info.on();
        wk->field_0xa87 = 8;
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (pG->pl_life <= 0 || em->hp <= 0) {
            break;
        }
        if (pG->room_no == 0x51C && em->field_0x11d == 3 && (em->field_0x4bd == 5 || em->field_0x4bd == 6) && em->field_0x4ac == 0) {
            return;
        }
        if (em->dmg_info.isDamage()) {
            if (Em39JumpPointCk(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist > 25000000.0f) {
            wk->field_0x7e0 = 0;
        }
        if (wk->field_0x7e0) {
            break;
        }
        if (Em39JumpPointCk(em)) {
            return;
        }
        if (wk->pl_ang > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (pG->rank < 10) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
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
    if (Em39AimedCk(em)) {
        wk->field_0x7f0++;
        if (wk->field_0x7f0 > 10) {
            if (em->field_0x11d == 2 || em->field_0x11d == 3) {
                if (Em39GunAtkCk(em)) {
                    return;
                }
                wk->field_0x7f0 = 0;
            } else if (wk->field_0x7f4 == 0 || Em39AimedCk2(em)) {
                if (Em39AttackCk(em)) {
                    return;
                }
                if (em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                return;
            }
        }
    } else {
        wk->field_0x7f0 = 0;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em39GotoCk(em);
}

static void Em39_R1_05(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    int far;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        wk->field_0x10 = 0;
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 59), NULL, 0, 5, 0);
        } else {
            Em39PointCk_02(em);
            far = 0;
            if (wk->point && SQ_DIST_XZ(&em->pos, &wk->point->pos) > 90000.0f) {
                far = 1;
            }
            if (far) {
                MotionSetCore(em, &em->motion, EmMotion(em, 98), EmMotion(em, 99), 3, 5, 0);
                wk->field_0x10 = 1;
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 59), NULL, 30, 5, 0);
            }
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        em->atari_info.off();
        if (wk->point) {
            if (SQ_DIST_XZ(&em->pos, &wk->point->pos) < 22500.0f) {
                if (wk->field_0x10) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 59), NULL, 30, 5, 0);
                    wk->field_0x10 = 0;
                }
                em->pos = wk->point->pos;
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &wk->point->pos, em->ang.y, RAD(45.0f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
        }
        if (pG->pl_life <= 0) {
            break;
        }
        if (Em39PointCk_00(em) || wk->flag & 0x2000) {
            if (!Em39PointCk_01(em)) {
                wk->field_0xa64 = 200;
                em->r_no[0] = 1;
                em->r_no[1] = 0x26;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->pl_dist < 25000000.0f) {
            if (!Em39PointCk_01(em)) {
                wk->field_0xa64 = 200;
                em->r_no[0] = 1;
                em->r_no[1] = 0x26;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (pPL->dmg_info.isDamage()) {
            wk->field_0x7e0 = 30;
        }
        if (wk->field_0x7e0) {
            break;
        }
        em->atari_info.on();
        switch ((u8)(Rnd() % 3)) {
        case 0:
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 0x24;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 1:
            em->r_no[0] = 1;
            em->r_no[1] = 0x1F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 2:
            em->r_no[0] = 1;
            em->r_no[1] = 0x21;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        break;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em39_R1_06(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (wk->wep_type != 3) {
            MotionSetCore(em, &em->motion, EmMotion(em, 209), EmMotion(em, 210), 3, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 142), EmMotion(em, 143), 3, 1, 0);
        }
        em->atari_info.off();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x7de > 400) {
                if (Em39PointCk_01(em)) {
                    break;
                }
                wk->field_0xa64 = 200;
                em->r_no[0] = 1;
                em->r_no[1] = 0x26;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                wk->field_0x7e0 = (u8)(Rnd() % 45) + 90;
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em39_R1_07(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;
    float height;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 150), NULL, 0, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 150), NULL, 10, 5, 0);
        }
        em->be_flag |= 2;
        em->atari_info.on();
        wk->field_0x4 = 60;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (pG->pl_life <= 0) {
            break;
        }
        if (wk->point) {
            PosToPos(&em->pos, &wk->point->pos, &em->pos, 0.1f);
            em->ang.y += Muku2(em->ang.y, LIMIT_ANGLE(wk->point->ang + PI), RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        height = em->pos.y - pPL->pos.y;
        height = ABSF(height);
        ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < RAD(135.0f) || em->pl_dist < 25000000.0f) {
            wk->field_0x7e4 = 300;
            wk->field_0x7e0 = 0;
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->field_0x7e0) {
            break;
        }
        if (Rnd() % 10 >= 5 || height > 2000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x20;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x22;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em39_R1_08(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 2 || em->field_0x11d == 3) {
            wk->field_0xa87 = 8;
            MotionSetCore(em, &em->motion, EmMotion(em, 212), EmMotion(em, 213), 10, 5, 0);
        } else if (wk->wep_type == 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 159), EmMotion(em, 160), 10, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 60), EmMotion(em, 61), 10, 5, 0);
        }
        if (Muku(&pPL->pos, &em->pos, pPL->ang.y, PI) > 0.0f) {
            wk->field_0xa81 = 0;
        } else {
            wk->field_0xa81 = 1;
        }
        wk->field_0x4 = 0;
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        if (wk->wep4) {
            wk->wep4->setFall(0, NULL, 20.0f);
            wk->wep4 = NULL;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
        if (ABSF(ang) > RAD(15.0f)) {
            if (ang > 0.0f) {
                wk->field_0xa81 = 0;
            } else {
                wk->field_0xa81 = 1;
            }
        }
        if (pG->pl_life <= 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->hp <= 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (Em39NextAct(em)) {
            break;
        }
        if (wk->pl_ang > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist > 20250000.0f && wk->field_0x800 == 0) {
            if (Em39AttackCk(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em39AimedCk(em)) {
        wk->field_0x7f0++;
        if (wk->field_0x7f0 > 10) {
            if (em->field_0x11d == 2 || em->field_0x11d == 3) {
                if (Em39GunAtkCk(em)) {
                    return;
                }
                wk->field_0x7f0 = 0;
            } else if (wk->field_0x7f4 == 0 || Em39AimedCk2(em)) {
                if (Em39AttackCk(em)) {
                    return;
                }
                if (em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                return;
            }
        }
    } else {
        wk->field_0x7f0 = 0;
    }
    if (Em39JumpCk(em, 0)) {
        return;
    }
    if (Em39LadderCk(em)) {
        return;
    }
    if (Em39WallCk(em)) {
        return;
    }
    if (Em39DoorCk(em)) {
        return;
    }
    if (Em39GotoCk(em)) {
        return;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em39_R1_09(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        em->be_flag |= 2;
        em->atari_info.on();
        if (em->field_0x11d == 2 || em->field_0x11d == 3) {
            wk->field_0xa87 = 8;
            MotionSetCore(em, &em->motion, EmMotion(em, 215), EmMotion(em, 216), 5, 5, 0);
        } else if (Rnd() % 10 >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 63), 5, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 64), EmMotion(em, 65), 5, 5, 0);
        }
        if (Muku(&pPL->pos, &em->pos, pPL->ang.y, PI) > 0.0f) {
            wk->field_0xa81 = 0;
        } else {
            wk->field_0xa81 = 1;
        }
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        if (wk->wep4) {
            wk->wep4->setFall(0, NULL, 20.0f);
            wk->wep4 = NULL;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(15.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
        if (ABSF(ang) > RAD(15.0f)) {
            if (ang > 0.0f) {
                wk->field_0xa81 = 0;
            } else {
                wk->field_0xa81 = 1;
            }
        }
        if (pG->pl_life <= 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->hp <= 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (Em39NextAct(em)) {
            break;
        }
        if (wk->pl_ang > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist < 9000000.0f && (em->field_0x11d == 2 || em->field_0x11d == 3) && pG->rank < 2) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist < 6250000.0f && (em->field_0x11d == 2 || em->field_0x11d == 3) && pG->rank < 4) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em39AimedCk(em)) {
        if (em->field_0x11d == 2 || em->field_0x11d == 3) {
            wk->field_0x7f0 = 0;
        } else {
            wk->field_0x7f0++;
            if (wk->field_0x7f0 > 15 && (wk->field_0x7f4 == 0 || Em39AimedCk2(em))) {
                if (Em39JumpPointCk(em)) {
                    return;
                }
                if (Em39AttackCk(em)) {
                    return;
                }
                if (em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                return;
            }
        }
    } else {
        wk->field_0x7f0 = 0;
    }
    if (Em39JumpCk(em, 0)) {
        return;
    }
    if (Em39LadderCk(em)) {
        return;
    }
    if (Em39WallCk(em)) {
        return;
    }
    if (Em39DoorCk(em)) {
        return;
    }
    if (Em39GotoCk(em)) {
        return;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em39_R1_0A(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        em->be_flag |= 2;
        em->atari_info.on();
        wk->field_0xa87 = 8;
        MotionSetCore(em, &em->motion, EmMotion(em, 64), EmMotion(em, 65), 10, 5, 0);
        if (Muku(&pPL->pos, &em->pos, pPL->ang.y, PI) > 0.0f) {
            wk->field_0xa81 = 0;
        } else {
            wk->field_0xa81 = 1;
        }
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        if (wk->wep4) {
            wk->wep4->setFall(0, NULL, 20.0f);
            wk->wep4 = NULL;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
        if (ABSF(ang) > RAD(15.0f)) {
            if (ang > 0.0f) {
                wk->field_0xa81 = 0;
            } else {
                wk->field_0xa81 = 1;
            }
        }
        if (pG->pl_life <= 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->pl_ang > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (SQ_DIST(&em->pos, &wk->field_0x830) < 1000000.0f) {
            wk->field_0x840 = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em39JumpCk(em, 0)) {
        return;
    }
    if (Em39LadderCk(em)) {
        return;
    }
    if (Em39WallCk(em)) {
        return;
    }
    if (Em39DoorCk(em)) {
        return;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em39_R1_0B(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 73), 5, 1, 0);
        wk->field_0x18 = em->ang.y + PI;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            ang = Muku(&em->pos, &wk->field_0x580, wk->field_0x18, RAD(5.625f));
            wk->field_0x18 += ang;
            wk->field_0x18 = LIMIT_ANGLE(wk->field_0x18);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->field_0x7e0 == 0 && em->motion.field_0xcc & 4) {
            if (Em39NextAct(em)) {
                break;
            }
            if (Em39AttackCk(em)) {
                return;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (Em39JumpCk(em, 0)) {
        return;
    }
    if (Em39LadderCk(em)) {
        return;
    }
    if (Em39WallCk(em)) {
        return;
    }
    Em39GotoCk(em);
}

static void Em39_R1_0C(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 108), NULL, 5, 1, 0);
        wk->field_0xa87 = 0;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (em->r_no[3] && Rnd() % 10 >= 4) {
                if (Rnd() % 10 >= 5 && em->pl_dist > 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x23;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (Em39AimedCk(em)) {
            if (em->field_0x11d == 2 || em->field_0x11d == 3) {
                break;
            }
            if (em->r_no[3] >= 4) {
                break;
            }
            if (Rnd() % 10 >= 7 && Em39JumpPointCk(em)) {
                break;
            }
            if (em->pl_dist < 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xF;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em39GotoCk(em);
}

static void Em39_R1_0D(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    u32 hit;
    u32 no;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        hit = 0;
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = 2000.0f;
        pos1.y = 1500.0f;
        pos1.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            hit |= 1;
        }
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = -2000.0f;
        pos1.y = 1500.0f;
        pos1.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            hit |= 2;
        }
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = 0.0f;
        pos1.y = 1500.0f;
        pos1.z = -2000.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            hit |= 4;
        }
        no = Rnd() & 3;
        switch (hit) {
        case 1:
            no = 0;
            break;
        case 2:
            no = 1;
            break;
        case 3:
            no = 2;
            break;
        case 0:
            break;
        default:
            no = 3;
            break;
        }
        if (no == 3 && em->pl_dist < 16000000.0f) {
            no = (u8)(Rnd() % 3);
        }
        switch (no) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 68), EmMotion(em, 69), 3, 1, 5);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xD, 0, 0, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 70), EmMotion(em, 71), 3, 1, 5);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xE, 0, 0, em, NULL);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 66), EmMotion(em, 67), 3, 1, 3);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x14, 0, 0, em, NULL);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 76), EmMotion(em, 77), 3, 1, 8);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xF, 0, 0, em, NULL);
            break;
        }
        em->dmg_info.time = 30;
        wk->field_0x4 = 30;
        em->r_no[3]++;
        wk->field_0x7f4 = (u8)(Rnd() % 150) + 150;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (Em39AimedCk(em) && !(em->field_0x11d == 2 || em->field_0x11d == 3) && em->r_no[3] < 4) {
                if (Rnd() % 10 >= 7 && Em39JumpPointCk(em)) {
                    break;
                }
                em->r_no[2] = 0;
                break;
            }
        } else {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1 && Rnd() % 10 >= 5) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x7e0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Rnd() % 10 >= 5 && Em39NextAct(em)) {
                break;
            }
            if (Em39AttackCk(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em39_R1_0E(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float height;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3] == 3 || em->r_no[3] == 4) {
            MotionSetCore(em, &em->motion, EmMotion(em, 117), EmMotion(em, 118), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x29, 0, 0, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 66), EmMotion(em, 67), 3, 1, 3);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x14, 0, 0, em, NULL);
        }
        wk->field_0xa87 = 0;
        em->dmg_info.time = 30;
        wk->field_0x4 = 10;
        if (em->field_0x11d == 2 || em->field_0x11d == 3) {
            wk->field_0x800 = 60;
            if (pG->rank < 2) {
                wk->field_0x800 = 150;
            }
            if (pG->rank < 4) {
                wk->field_0x800 = 120;
            }
            if (pG->rank >= 7) {
                wk->field_0x800 = 30;
            }
            if (pG->rank >= 10) {
                wk->field_0x800 = 0;
            }
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (em->r_no[3] == 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1E;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (Em39JumpPointCk(em)) {
                return;
            }
            if (em->r_no[3] == 1) {
                if (em->field_0x11d == 2 || em->field_0x11d == 3) {
                    if (Em39NextAct(em)) {
                        return;
                    }
                    if (em->pl_dist > 36000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                }
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 4;
                return;
            }
            if (em->r_no[3] == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 3;
                return;
            }
            if (Em39AimedCk(em) && !(em->field_0x11d == 2 || em->field_0x11d == 3) && em->r_no[3] == 0) {
                u32 rnd = Rnd() % 10;

                if (em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                return;
            }
        } else {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1 && em->r_no[3] == 4 && (em->field_0x11d == 2 || em->field_0x11d == 3)) {
            if (Em39NextAct(em)) {
                return;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->motion.field_0xcc & 1 && Rnd() % 10 >= 5 && em->r_no[3] == 0) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (wk->field_0x7e0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (Rnd() % 10 >= 5 && wk->flag & 1) {
                height = em->pos.y - pPL->pos.y;
                height = ABSF(height);
                if (em->pl_dist < 100000000.0f && em->pl_dist > 36000000.0f && wk->field_0x544 < RAD(30.0f) && height < 2000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
            }
            if (Em39AttackCk(em)) {
                return;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em39_R1_0F(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    u32 no;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        no = Rnd() & 1;
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = 2000.0f;
        pos1.y = 1500.0f;
        pos1.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            no = 0;
        }
        pos0.x = 0.0f;
        pos0.y = 1500.0f;
        pos0.z = 0.0f;
        pos1.x = -2000.0f;
        pos1.y = 1500.0f;
        pos1.z = 0.0f;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            no = 1;
        }
        if (em->pl_dist > 6250000.0f && em->pl_dist < 12250000.0f) {
            no = 2;
        }
        if (em->r_no[3]) {
            no = 2;
        }
        switch (no) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 111), EmMotion(em, 112), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xB, 0, 0, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 109), EmMotion(em, 110), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xA, 0, 0, em, NULL);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 113), EmMotion(em, 114), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xC, 0, 0, em, NULL);
            break;
        }
        em->dmg_info.time = 20;
        wk->field_0x4 = 20;
        em->r_no[3]++;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39AttackCk(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (!(em->motion.field_0xcc & 4)) {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1) {
            if (Em39NextAct(em)) {
                break;
            }
            if (Rnd() % 10 < 5) {
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            if (Em39DoorCk(em)) {
                break;
            }
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39AttackCk(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em39_R1_10(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 100), EmMotion(em, 101), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xB, 0, 0, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 102), EmMotion(em, 103), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xA, 0, 0, em, NULL);
        }
        em->dmg_info.time = 5;
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        wk->field_0x7e4 = 30;
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 4 && wk->pl_ang < RAD(45.0f)) {
            if (Em39DoorCk(em)) {
                break;
            }
            if (Em39AttackCk(em)) {
                break;
            }
            if (Em39NextAct(em)) {
                break;
            }
            if (em->pl_dist < 16000000.0f && em->pl_dist > 12250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xF;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1 && Rnd() % 10 >= 5) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em39NextAct(em);
        }
        break;
    }
}

static void Em39_R1_11(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if (Rnd() % 10 >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 252), EmMotion(em, 253), 3, 1, 0);
            if (pG->field_0x7eea == 2) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x49, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x40, 0, 0, em, NULL);
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 254), EmMotion(em, 255), 3, 1, 0);
            if (pG->field_0x7eea == 2) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x4A, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x41, 0, 0, em, NULL);
            }
        }
        em->dmg_info.time = 5;
        wk->field_0x4 = 10;
        wk->field_0xa87 = 8;
        em->r_no[2]++;
    case 1:
        wk->field_0x7e4 = 30;
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (pG->rank < 4) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->pl_dist > 12250000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->pl_dist > 12250000.0f && Rnd() % 10 >= 5 && wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em39_R1_12(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec ofs;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 217), EmMotion(em, 218), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0xC, 0, 0, em, NULL);
        wk->field_0x10 = 0;
        wk->field_0x18 = (GetDistance3(&em->pos, &pPL->pos) - 6000.0f) * 0.25f;
        wk->field_0x7e8 = 600;
        if (pG->rank < 4) {
            wk->field_0x7e8 = 900;
        }
        if (pG->rank >= 7) {
            wk->field_0x7e8 = 450;
        }
        if (pG->rank >= 10) {
            wk->field_0x7e8 = 360;
        }
        wk->field_0xa87 = 8;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 1) {
            if (wk->field_0x10 == 0) {
                wk->field_0x10 = 1;
                wk->field_0x18 = (GetDistance3(&em->pos, &pPL->pos) - 6000.0f) * 0.25f;
            }
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = wk->field_0x18;
            PSMTXMultVecSR(em->field_0x10, &ofs, &ofs);
            PSVECAdd(&em->pos, &ofs, &em->pos);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 2;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (Em39NextAct(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 2;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em39_R1_13(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    int end;

    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3] == 0) {
            MotionSetCore(em, &em->motion, EmMotion(em, 80), EmMotion(em, 81), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x11, 0, 0, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 82), EmMotion(em, 83), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x12, 0, 0, em, NULL);
        }
        em->be_flag |= 2;
        em->atari_info.off();
        wk->flag &= ~0x8000;
        if (wk->wep4) {
            wk->wep4->setFall(0, NULL, 20.0f);
            wk->wep4 = NULL;
        }
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x1000000;
        em->ang.y += Muku2(em->ang.y, wk->field_0x820, RAD(22.5f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        em->dmg_info.time = 2;
        end = MotionMove(em, NULL);
        if (em->motion.field_0xcc & 0x10) {
            Vec pos = em->pos;
            pos.y = em->old_pos.y;
            float floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
                em->atari_info.on();
                if (wk->wep_type == 3 || wk->wep_type == 4) {
                    Em39DispWeapon(em, 0);
                }
                SndCall(8, 0xE, &em->pos, em->id, 0, em);
                MotionSetCore(em, &em->motion, EmMotion(em, 84), EmMotion(em, 85), 3, 1, 0);
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x13, 0, 0, em, NULL);
                MotionMove(em, NULL);
                em->r_no[2] = 2;
                break;
            }
        }
        if (end) {
            em->r_no[2]++;
        }
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (em->pos.y < -4000.0f) {
                wk->field_0xa64 = 200;
                em->r_no[0] = 1;
                em->r_no[1] = 0x26;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            if (Em39GotoCk(em)) {
                return;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
        em->r_no[0] = 1;
        em->r_no[1] = 0x26;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em39_R1_14(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Mtx mtx;
    Vec ofs;

    wk->flag |= 0x100;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        PSMTXRotRad(mtx, 'y', wk->field_0x820);
        TransMatrix(mtx, em->pos);
        ofs.x = 0.0f;
        ofs.y = 3200.0f;
        ofs.z = 2530.0f;
        PSMTXMultVec(mtx, &ofs, &ofs);
        PSVECSubtract(&wk->field_0x810, &ofs, &wk->field_0x20);
        MotionSetCore(em, &em->motion, EmMotion(em, 78), EmMotion(em, 79), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x10, 0, 0, em, NULL);
        em->atari_info.off();
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->field_0x820, RAD(22.5f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->motion.field_0xcc & 1) {
            PSVECScale(&wk->field_0x20, &ofs, 0.1f);
            PSVECAdd(&em->pos, &ofs, &em->pos);
            PSVECSubtract(&wk->field_0x20, &ofs, &wk->field_0x20);
            wk->flag |= 0x1000000;
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            if (Em39GotoCk(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em39_R1_15(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Mtx mtx;
    Vec ofs;

    wk->flag |= 0x100;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 106), EmMotion(em, 107), 10, 1, 0);
        wk->field_0x18 = (wk->field_0x810.y - em->pos.y + 1000.0f) * (1.0f / 190.0f);
        wk->field_0x30.x = 0.0f;
        wk->field_0x30.y = wk->field_0x18 * 19.0f;
        wk->field_0x30.z = 0.0f;
        PSMTXRotRad(mtx, 'y', GetXZAngle(&em->pos, &wk->field_0x810));
        TransMatrix(mtx, em->pos);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 1500.0f;
        PSMTXMultVec(mtx, &ofs, &ofs);
        PSVECSubtract(&wk->field_0x810, &ofs, &wk->field_0x20);
        wk->field_0x20.y = 0.0f;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->field_0x820, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->motion.field_0xcc & 0x40) {
            if (em->motion.field_0xcc & 0x10) {
                PSVECAdd(&em->pos, &wk->field_0x30, &em->pos);
                wk->field_0x30.y -= 1000.0f / 28.0f;
            } else {
                PSVECAdd(&em->pos, &wk->field_0x30, &em->pos);
                wk->field_0x30.y -= wk->field_0x18;
            }
            PSVECScale(&wk->field_0x20, &ofs, 0.1f);
            PSVECAdd(&em->pos, &ofs, &em->pos);
            PSVECSubtract(&wk->field_0x20, &ofs, &wk->field_0x20);
            wk->flag |= 0x1000000;
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            if (Em39GotoCk(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em39_R1_16(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Mtx mtx;
    Vec ofs;
    float ang;

    wk->flag |= 0x100;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&em->pos, &wk->field_0x810, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < PI / 2.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 106), EmMotion(em, 107), 10, 1, 0);
            wk->field_0x18 = (wk->field_0x810.y - em->pos.y + 1000.0f) * (1.0f / 190.0f);
            wk->field_0x30.x = 0.0f;
            wk->field_0x30.y = wk->field_0x18 * 19.0f;
            wk->field_0x30.z = 0.0f;
            em->r_no[3] = 0;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 104), EmMotion(em, 105), 10, 1, 0);
            wk->field_0x18 = (wk->field_0x810.y - em->pos.y + 1000.0f) * (1.0f / 171.0f);
            wk->field_0x30.x = 0.0f;
            wk->field_0x30.y = wk->field_0x18 * 18.0f;
            wk->field_0x30.z = 0.0f;
            em->r_no[3] = 1;
        }
        PSMTXRotRad(mtx, 'y', GetXZAngle(&em->pos, &wk->field_0x810));
        TransMatrix(mtx, em->pos);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 1500.0f;
        PSMTXMultVec(mtx, &ofs, &ofs);
        PSVECSubtract(&wk->field_0x810, &ofs, &wk->field_0x20);
        wk->field_0x20.y = 0.0f;
        em->r_no[2]++;
    case 1:
        if (em->r_no[3]) {
            em->ang.y += Muku2(em->ang.y, GetXZAngle(&wk->field_0x810, &em->pos), RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        } else {
            em->ang.y += Muku(&em->pos, &wk->field_0x810, em->ang.y, RAD(22.5f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 0x40) {
            if (em->motion.field_0xcc & 0x10) {
                PSVECAdd(&em->pos, &wk->field_0x30, &em->pos);
                wk->field_0x30.y -= 1000.0f / 28.0f;
            } else {
                PSVECAdd(&em->pos, &wk->field_0x30, &em->pos);
                wk->field_0x30.y -= wk->field_0x18;
            }
            PSVECScale(&wk->field_0x20, &ofs, 0.1f);
            PSVECAdd(&em->pos, &ofs, &em->pos);
            PSVECSubtract(&wk->field_0x20, &ofs, &wk->field_0x20);
            wk->flag |= 0x1000000;
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            wk->flag |= 0x8000;
            if (wk->flag & 0x400000) {
                wk->flag |= 0x40000;
                if (!(wk->flag & 0x80000)) {
                    em->dmg_info.time = 30;
                }
            }
            wk->flag |= 0x400000;
            if (Em39GotoCk(em)) {
                break;
            }
            if (Rnd() % 10 >= 5 && em->pl_dist > 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x23;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            }
        }
        break;
    }
}

static void Em39_R1_17(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 74), EmMotion(em, 75), 3, 1, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->field_0x820, RAD(22.5f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (Em39GotoCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em39_R1_18(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    if (em->r_no[2] == 0 && wk->wep_type != 1) {
        em->r_no[2] = 2;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 161), EmMotion(em, 162), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x17, 0, wk->field_0xa92, em, NULL);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        wk->field_0x4 = 0;
        wk->field_0x8 = 22;
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(15.0f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 1) {
            Em39PartsHitCk(em, 2, 10);
            Em39PartsHitCk(em, 2, 9);
            Em39PartsHitCk(em, 2, 8);
            Em39PartsHitCk(em, 2, 7);
            Em39PartsHitCk(em, 2, 3);
        }
        if (em->motion.field_0xcc & 2) {
            Em39SetVoice(em, 0x19);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            wk->field_0x7e0 = 30;
            if (em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 163), EmMotion(em, 164), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x18, 0, wk->field_0xa92, em, NULL);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        Em39SetVoice(em, 0x19);
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        wk->field_0x4 = 10;
        wk->field_0x8 = 22;
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (em->motion.field_0xcc & 0x10) {
            Em39DispWeapon(em, 1);
            if (wk->wep) {
                MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            wk->field_0x7e0 = 30;
            if (em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em39PartsHitCk(em, 2, 10);
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39_R1_19(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    if (em->r_no[2] == 0 && wk->wep_type != 1) {
        em->r_no[2] = 2;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 161), EmMotion(em, 162), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x17, 0, wk->field_0xa92, em, NULL);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        wk->field_0x4 = 0;
        wk->field_0x8 = 22;
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            if (wk->field_0x848) {
                if (wk->field_0x848->isAlive()) {
                    if (wk->field_0x848->field_0x11d == 0) {
                        wk->field_0x848->setBreak(&em->pos);
                    } else {
                        wk->field_0x848->setOpen(&em->pos, 0, 0, 0);
                    }
                }
                wk->field_0x848 = NULL;
            }
        }
        if (em->motion.field_0xcc & 2) {
            Em39SetVoice(em, 0x19);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 163), EmMotion(em, 164), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x18, 0, wk->field_0xa92, em, NULL);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        Em39SetVoice(em, 0x19);
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        wk->field_0x4 = 10;
        wk->field_0x8 = 22;
        em->r_no[2]++;
    case 3:
        if (em->motion.field_0xcc & 0x10) {
            Em39DispWeapon(em, 1);
            if (wk->wep) {
                MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
            }
        }
        if (em->motion.field_0xcc & 1) {
            if (wk->field_0x848) {
                if (wk->field_0x848->isAlive()) {
                    if (wk->field_0x848->field_0x11d == 0) {
                        wk->field_0x848->setBreak(&em->pos);
                    } else {
                        wk->field_0x848->setOpen(&em->pos, 0, 0, 0);
                    }
                }
                wk->field_0x848 = NULL;
            }
        }
        if (em->motion.field_0xcc & 2) {
            Em39SetVoice(em, 0x19);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39_R1_ck_1A(cEm39* em)
{
    if (em->hp > 0 && em->r_no[2] && em->motion.field_0xcc & 2 && Em39CatchCk(em)) {
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        Em39SetState(em, 1, 0x1B);
    }
}

static void Em39_R1_1A(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang = 0.0f;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    switch (em->r_no[2]) {
    case 0: {
        float dir = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < RAD(45.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 169), EmMotion(em, 170), 3, 1, 0);
            wk->field_0x18 = em->ang.y;
        } else if (dir < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 165), EmMotion(em, 166), 3, 1, 0);
            wk->field_0x18 = em->ang.y + RAD(-90.0f);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 167), EmMotion(em, 168), 3, 1, 0);
            wk->field_0x18 = em->ang.y + RAD(90.0f);
        }
        wk->field_0x18 = LIMIT_ANGLE(wk->field_0x18);
        wk->field_0x4 = 10;
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        Em39DispWeapon(em, 1);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 41), NULL, 0, 5, 0);
        }
        em->atari_info.on();
        em->be_flag |= 2;
        Em39SetVoice(em, 0x19);
        em->r_no[2]++;
    }
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            ang = Muku(&em->pos, &pPL->pos, wk->field_0x18, RAD(5.625f));
            wk->field_0x18 += ang;
            wk->field_0x18 = LIMIT_ANGLE(wk->field_0x18);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x7e0 = 30;
            if (Em39JumpPointCk(em)) {
                break;
            }
            if (em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39_R1_1B(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    int end;

    wk->field_0x804 = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 172), EmMotion(em, 173), 3, 1, 0);
        if (wk->wep) {
            EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x19, 0, 0, wk->wep, NULL);
        }
        PlSetFace(1);
        EmCatchPLSet(em, PI, 2, -25.34f, 0.0f, -239.75f, Em39PlCatch_00);
        em->atari_info.set(500.0f, 10.0f, 10);
        PlGachaInit();
        wk->field_0xa83 = 0;
        wk->field_0x10 = Rnd() & 1;
        if (Rnd() % 10 >= 5) {
            Em39SetVoice(em, 0x23);
        } else {
            Em39SetVoice(em, 0x24);
        }
        wk->field_0x4 = 10;
        if (pG->rank < 2) {
            wk->field_0x4 = 5;
        }
        if (pG->rank < 4) {
            wk->field_0x4 = 7;
        }
        if (pG->rank >= 7) {
            wk->field_0x4 = 13;
        }
        if (pG->rank >= 10) {
            wk->field_0x4 = 15;
        }
        em->r_no[2]++;
    case 1:
        if (PlGachaGet() < wk->field_0x4 || !(em->motion.field_0xcc & 1)) {
            PlGachaMove();
        } else if (wk->field_0xa83 == 0) {
            if (wk->field_0x10) {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            }
        }
        if (EmCatchMotionMove(em, 0.3f, 0.2f)) {
            em->r_no[2]++;
        } else if (wk->field_0xa83) {
            em->r_no[2] = 4;
        }
        break;
    case 2:
        LifeDownSet(pPL, 1150, 0);
        if (pG->pl_life <= 0) {
            pG->pl_life = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 174), EmMotion(em, 175), 3, 1, 0);
            if (wk->wep) {
                EstSet(wk->wep, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x1A, 0, 0, wk->wep, NULL);
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 194), EmMotion(em, 195), 3, 1, 0);
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->wep) {
                MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
            }
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (pG->pl_life <= 0) {
            if (em->motion.field_0xd4 > 22.7f && em->motion.field_0xd4 < 23.3f) {
                PlSetDamageSe(0xD);
            }
        } else {
            if (em->motion.field_0xd4 > 10.7f && em->motion.field_0xd4 < 11.3f) {
                PlSetDamageSe(0);
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 176), EmMotion(em, 177), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x1C, 0, 0, em, NULL);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 2, -82.6f, 0.0f, -230.94f, Em39PlCatch_00);
        pPL->r_no[2] = 4;
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 5:
        if (wk->field_0x4) {
            wk->field_0x4--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            if (Em39JumpPointCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39PlCatch_00(cPlayer* pl)
{
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 276), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 10.0f, 10);
        pl->field_0x958->setTrans(0, 0);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (*(u16*)pPL->field_0x490->r_no != 0x1B01) {
            pl->field_0x958->setTrans(1, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        } else {
            pl->r_no[2] = pl->field_0x490->r_no[2];
        }
        break;
    case 2:
        if (pG->pl_life <= 0) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 277), NULL, 5, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x1B, 0, 0, pl, NULL);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 283), NULL, 5, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x2A, 0, 0, pl, NULL);
        }
        VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL) && pG->pl_life > 0) {
            pl->field_0x958->setTrans(1, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 278), NULL, 5, 1, 0);
        pl->field_0x4d0 = 10;
        pl->r_no[2]++;
    case 5:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            end = EmCatchMotionMove(pl, 0.3f, 0.2f);
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end) {
            pl->field_0x958->setTrans(1, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em39_R1_1C(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    int end;

    wk->field_0x804 = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 186), EmMotion(em, 187), 5, 1, 0);
        EmCatchPLSet(em, 0.0f, 2, -288.71f, 0.0f, 1982.72f, Em39PlCatch_01);
        em->atari_info.set(500.0f, 10.0f, 0xA);
        wk->field_0xa83 = 0;
        wk->field_0x10 = Rnd() & 1;
        Em39DispWeapon(em, 1);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        wk->field_0x4 = 12;
        if (pG->rank < 2) {
            wk->field_0x4 = 5;
        }
        if (pG->rank < 4) {
            wk->field_0x4 = 8;
        }
        if (pG->rank > 6) {
            wk->field_0x4 = 13;
        }
        if (pG->rank > 9) {
            wk->field_0x4 = 15;
        }
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x1D, 0, wk->field_0xa92, em, NULL);
        em->r_no[2]++;
    case 1:
        if (EmCatchMotionMove(em, 0.3f, 0.2f)) {
            em->r_no[2] = 8;
            break;
        }
        if (wk->field_0x4 == 0) {
            switch (wk->field_0x10) {
            case 0:
            default:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)3,
                           (ACTION_FUNC_TYPE)0, NULL);
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)4,
                           (ACTION_FUNC_TYPE)0, NULL);
                break;
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (wk->field_0xa83) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 188), EmMotion(em, 189), 0, 1, 0);
        EmCatchPLSet(em, 0.0f, 2, -42.88f, 0.0f, 1328.94f, Em39PlCatch_01);
        pPL->r_no[2] = 2;
        wk->field_0xa83 = 0;
        wk->field_0x10 = Rnd() & 1;
        Em39DispWeapon(em, 1);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        wk->field_0x4 = 8;
        if (pG->rank < 2) {
            wk->field_0x4 = 3;
        }
        if (pG->rank < 4) {
            wk->field_0x4 = 6;
        }
        if (pG->rank > 6) {
            wk->field_0x4 = 9;
        }
        if (pG->rank > 9) {
            wk->field_0x4 = 11;
        }
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x1E, 0, wk->field_0xa92, em, NULL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x1F, 0, 0, em, NULL);
        Em39SetVoice(em, 0x19);
        em->r_no[2]++;
    case 3:
        if (EmCatchMotionMove(em, 0.3f, 0.2f)) {
            em->r_no[2] = 8;
            break;
        }
        if (wk->field_0x4 == 0) {
            switch (wk->field_0x10) {
            case 0:
            default:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)3,
                           (ACTION_FUNC_TYPE)0, NULL);
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)4,
                           (ACTION_FUNC_TYPE)0, NULL);
                break;
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (wk->field_0xa83) {
            if (Rnd() % 10 >= 5) {
                em->r_no[2] = 10;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 190), EmMotion(em, 191), 0, 1, 0);
        EmCatchPLSet(em, 0.0f, 2, 132.05f, 0.0f, 1047.06f, Em39PlCatch_01);
        pPL->r_no[2] = 4;
        wk->field_0xa83 = 0;
        wk->field_0x10 = Rnd() & 1;
        Em39DispWeapon(em, 1);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 40), NULL, 0, 1, 0);
        }
        wk->field_0x4 = 10;
        if (pG->rank < 2) {
            wk->field_0x4 = 5;
        }
        if (pG->rank < 4) {
            wk->field_0x4 = 8;
        }
        if (pG->rank > 6) {
            wk->field_0x4 = 11;
        }
        if (pG->rank > 9) {
            wk->field_0x4 = 13;
        }
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x20, 0, wk->field_0xa92, em, NULL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x21, 0, 0, em, NULL);
        Em39SetVoice(em, 0x19);
        em->r_no[2]++;
    case 5:
        if (EmCatchMotionMove(em, 0.3f, 0.2f)) {
            em->r_no[2] = 8;
            break;
        }
        if (wk->field_0x4 == 0) {
            switch (wk->field_0x10) {
            case 0:
            default:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)3,
                           (ACTION_FUNC_TYPE)0, NULL);
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)4,
                           (ACTION_FUNC_TYPE)0, NULL);
                break;
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (wk->field_0xa83) {
            if (Rnd() % 10 >= 5 || pG->rank < 2) {
                em->r_no[2] = 10;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 192), EmMotion(em, 193), 0, 1, 0);
        EmCatchPLSet(em, 0.0f, 2, -3.97f, 0.0f, 1927.6f, Em39PlCatch_01);
        pPL->r_no[2] = 6;
        wk->field_0xa83 = 0;
        wk->field_0x10 = Rnd() & 1;
        Em39DispWeapon(em, 1);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 42), NULL, 0, 1, 0);
        }
        wk->field_0x4 = 11;
        if (pG->rank < 2) {
            wk->field_0x4 = 6;
        }
        if (pG->rank < 4) {
            wk->field_0x4 = 9;
        }
        if (pG->rank > 6) {
            wk->field_0x4 = 12;
        }
        if (pG->rank > 9) {
            wk->field_0x4 = 14;
        }
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x22, 0, wk->field_0xa92, em, NULL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x23, 0, 0, em, NULL);
        Em39SetVoice(em, 0x19);
        em->r_no[2]++;
    case 7:
        if (EmCatchMotionMove(em, 0.3f, 0.2f)) {
            em->r_no[2] = 8;
            break;
        }
        if (wk->field_0x4 == 0) {
            switch (wk->field_0x10) {
            case 0:
            default:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)3,
                           (ACTION_FUNC_TYPE)0, NULL);
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 2, (ActionButton::DISP_FLAG)4,
                           (ACTION_FUNC_TYPE)0, NULL);
                break;
            }
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (wk->field_0xa83) {
            em->r_no[2] = 10;
        }
        break;
    case 8:
        LifeDownSet(pPL, 0x47E, 0);
        if (pG->pl_life <= 0) {
            EmCatchPLSet(em, 0.0f, 2, 220.72f, 0.0f, 1134.69f, Em39PlCatch_01);
            pPL->r_no[2] = 8;
            MotionSetCore(em, &em->motion, EmMotion(em, 180), EmMotion(em, 181), 0, 1, 0);
        } else {
            EmCatchPLSet(em, 0.0f, 2, -451.47f, 0.0f, 1038.97f, Em39PlCatch_01);
            pPL->r_no[2] = 8;
            MotionSetCore(em, &em->motion, EmMotion(em, 184), EmMotion(em, 185), 0, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x27, 0, 0, em, NULL);
        }
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 9:
        if (wk->field_0x4) {
            wk->field_0x4--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            if (pG->pl_life > 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (pG->pl_life <= 0) {
            if (em->motion.field_0xd4 > 12.0f - 0.3f && em->motion.field_0xd4 < 12.0f + 0.3f) {
                PlSetDamageSe(0xD);
            }
        } else {
            if (em->motion.field_0xd4 > 3.0f - 0.3f && em->motion.field_0xd4 < 3.0f + 0.3f) {
                PlSetDamageSe(0);
            }
        }
        break;
    case 10:
        MotionSetCore(em, &em->motion, EmMotion(em, 182), EmMotion(em, 183), 3, 1, 0);
        EmCatchPLSet(em, 0.0f, 2, -3.97f, 0.0f, 1927.6f, Em39PlCatch_01);
        pPL->r_no[2] = 10;
        if (wk->wep) {
            MotionSetCore(wk->wep, &wk->wep->motion, EmMotion(em, 39), NULL, 0, 5, 0);
        }
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x26, 0, 0, em, NULL);
        LifeDownSet2(em, 100, 0, 1);
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 11:
        if (wk->field_0x4) {
            wk->field_0x4--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            em->r_no[2]++;
        }
        break;
    case 12:
        MotionSetCore(em, &em->motion, EmMotion(em, 119), EmMotion(em, 120), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x2B, 0, 0, em, NULL);
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 13:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (Em39JumpPointCk(em)) {
                break;
            }
            if (Em39NextAct(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39PlCatch_01(cPlayer* pl)
{
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 284), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 10.0f, 10);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (*(u16*)pPL->field_0x490->r_no != 0x1C01) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 285), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 3:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (*(u16*)pPL->field_0x490->r_no != 0x1C01) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 286), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 5:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (*(u16*)pPL->field_0x490->r_no != 0x1C01) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 6:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 287), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 7:
        EmCatchMotionMove(pl, 0.3f, 0.2f);
        if (*(u16*)pPL->field_0x490->r_no != 0x1C01) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 8:
        if (pG->pl_life <= 0) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 280), NULL, 0, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x24, 0, 0, pl, NULL);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 282), NULL, 0, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x28, 0, 0, pl, NULL);
        }
        VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        pl->field_0x4d0 = 10;
        pl->r_no[2]++;
    case 9:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            end = EmCatchMotionMove(pl, 0.3f, 0.2f);
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end && pG->pl_life > 0) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 10:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 281), NULL, 0, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x25, 0, 0, pl, NULL);
        pl->field_0x4d0 = 10;
        pl->r_no[2]++;
    case 11:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            end = EmCatchMotionMove(pl, 0.3f, 0.2f);
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em39_R1_1D(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec target;
    Vec start;
    Vec dir;
    Mtx mat;
    float dir_y;
    float ang;
    float len;
    float rate;

    wk->flag |= 0xC0;
    wk->flag &= ~0x20;
    dir_y = GetXZAngle(&em->pos, &pPL->pos) + RAD(5.0f);
    dir_y = LIMIT_ANGLE(dir_y);
    PSMTXRotRad(mat, 'y', dir_y);
    TransMatrix(mat, pPL->pos);
    dir.x = 0.0f;
    dir.y = 1500.0f;
    dir.z = 0.0f;
    PSMTXMultVec(mat, &dir, &target);
    start = em->pos;
    start.y += 1600.0f;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 146), EmMotion(em, 147), 5, 1, 0);
        wk->field_0x4 = (*(u16*)EmMotion(em, 146) & 0x3FFF) - 20;
        Em39DispWeapon(em, 3);
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        wk->field_0x7e4 = 300;
        em->r_no[2]++;
    case 1:
        dir_y = GetXZAngle(&em->pos, &target) + RAD(-15.0f);
        dir_y = LIMIT_ANGLE(dir_y);
        em->ang.y += Muku2(em->ang.y, dir_y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = rate;
        wk->field_0x850 = 10;
        wk->field_0x854 = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 124), NULL, 10, 5, 0);
        wk->field_0x10 = 50;
        wk->field_0xc = 5;
        em->r_no[2]++;
    case 3:
        dir_y = GetXZAngle(&em->pos, &target) + RAD(-15.0f);
        dir_y = LIMIT_ANGLE(dir_y);
        em->ang.y += Muku2(em->ang.y, dir_y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = wk->field_0x84c * 0.9f + rate * 0.1f;
        Em39AimMotionSet(em, EmMotion(em, 124), EmMotion(em, 125), EmMotion(em, 126), NULL, NULL, NULL, 5);
        MotionMove(em, NULL);
        if (wk->field_0xc) {
            wk->field_0xc--;
        } else {
            if (Rnd() % 10 >= 5) {
                Em39SetVoice(em, 0x32);
            } else {
                Em39SetVoice(em, 0x33);
            }
            em->r_no[2]++;
        }
        break;
    case 4:
        wk->field_0x8 = 3;
        wk->field_0x850 = 0;
        wk->field_0x854 = 0;
        if (wk->wep2) {
            MotionSetCore(wk->wep2, &wk->wep2->motion, EmMotion(em, 47), NULL, 0, 1, 0);
        }
        em->r_no[2]++;
    case 5:
        em->ang.y += Muku(&em->pos, &target, em->ang.y, PI / 256.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = wk->field_0x84c * 0.9f + rate * 0.1f;
        Em39AimMotionSet(em, EmMotion(em, 127), EmMotion(em, 128), EmMotion(em, 129), NULL, NULL, NULL, 5);
        if (MotionMove(em, NULL)) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->r_no[3]) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1E;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 2;
        } else {
            if (wk->field_0x10) {
                if (wk->field_0x8 == 3) {
                    Em39WaistMove(em);
                    em->partsWorldCalc();
                    Em39GunShoot(em);
                    Em39CartridgeSet(em);
                }
                if (wk->field_0x8) {
                    wk->field_0x8--;
                    if (wk->field_0x8 == 0) {
                        wk->field_0x10--;
                        em->r_no[2] = 4;
                        break;
                    }
                }
            }
            if (pPL->dmg_info.isDamage() && wk->field_0x10 > 5) {
                wk->field_0x10 = 5;
            }
            if (ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI)) > RAD(90.0f)) {
                wk->field_0x10 = 0;
            }
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 142), EmMotion(em, 143), 10, 1, 0);
        em->r_no[2]++;
    case 7:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            if (em->r_no[3]) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1E;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 2;
        }
        break;
    }
    Em39SetHandModel(em, 2);
}

static void Em39_R1_1E(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 144), EmMotion(em, 145), 5, 1, 0);
        Em39DispWeapon(em, 3);
        if (wk->wep2) {
            MotionSetCore(wk->wep2, &wk->wep2->motion, EmMotion(em, 48), NULL, 0, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->r_no[3] && Rnd() % 10 >= 4) {
                if (Rnd() % 10 >= 5 && em->pl_dist > 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x23;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                }
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em39SetHandModel(em, 2);
}

static void Em39_R1_1F(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec target;
    Vec start;
    Vec dir;
    Mtx mat;
    float dir_y;
    float ang;
    float len;
    float rate;

    wk->flag |= 0xC0;
    wk->flag &= ~0x20;
    GetPlPos(&target, 10.0f, NULL);
    target.y += 1300.0f;
    PSVECSubtract(&target, &em->pos, &dir);
    PSMTXRotRad(mat, 'y', RAD(1.05f));
    TransMatrix(mat, em->pos);
    PSMTXMultVec(mat, &dir, &target);
    start = em->pos;
    start.y += 1400.0f;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 140), EmMotion(em, 141), 0, 1, 0);
        em->atari_info.on();
        em->be_flag |= 2;
        wk->field_0x4 = 10;
        Em39DispWeapon(em, 3);
        wk->field_0xa83 = 0;
        wk->field_0x7f8 = 200;
        em->r_no[2]++;
    case 1:
        dir_y = GetXZAngle(&em->pos, &target) + RAD(-15.0f);
        dir_y = LIMIT_ANGLE(dir_y);
        em->ang.y += Muku2(em->ang.y, dir_y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = rate;
        wk->field_0x850 = 10;
        wk->field_0x854 = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 124), NULL, 10, 5, 0);
        wk->field_0x10 = 50;
        wk->field_0xc = 30;
        em->r_no[2]++;
    case 3:
        dir_y = GetXZAngle(&em->pos, &target) + RAD(-15.0f);
        dir_y = LIMIT_ANGLE(dir_y);
        em->ang.y += Muku2(em->ang.y, dir_y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = wk->field_0x84c * 0.9f + rate * 0.1f;
        Em39AimMotionSet(em, EmMotion(em, 124), EmMotion(em, 125), EmMotion(em, 126), NULL, NULL, NULL, 5);
        MotionMove(em, NULL);
        if (wk->field_0xc) {
            wk->field_0xc--;
        } else {
            if (Rnd() % 10 >= 5) {
                Em39SetVoice(em, 0x32);
            } else {
                Em39SetVoice(em, 0x33);
            }
            em->r_no[2]++;
        }
        break;
    case 4:
        wk->field_0x8 = 3;
        wk->field_0x850 = 0;
        wk->field_0x854 = 0;
        if (wk->wep2) {
            MotionSetCore(wk->wep2, &wk->wep2->motion, EmMotion(em, 47), NULL, 0, 1, 0);
        }
        em->r_no[2]++;
    case 5:
        em->ang.y += Muku(&em->pos, &target, em->ang.y, PI / 512.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = wk->field_0x84c * 0.9f + rate * 0.1f;
        Em39AimMotionSet(em, EmMotion(em, 127), EmMotion(em, 128), EmMotion(em, 129), NULL, NULL, NULL, 5);
        if (MotionMove(em, NULL)) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            em->r_no[2]++;
        } else {
            if (wk->field_0x10) {
                if (wk->field_0x8 == 3) {
                    wk->field_0x10--;
                    Em39WaistMove(em);
                    em->partsWorldCalc();
                    Em39GunShoot(em);
                    Em39CartridgeSet(em);
                }
                if (wk->field_0x8) {
                    wk->field_0x8--;
                    if (wk->field_0x8 == 0) {
                        em->r_no[2] = 4;
                        break;
                    }
                }
            }
            if (pPL->dmg_info.isDamage() && wk->field_0x10 > 5) {
                wk->field_0x10 = 5;
            }
            if (Em39PointCk_00(em) && wk->field_0x10 > 5) {
                wk->field_0x10 = 5;
            }
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 142), EmMotion(em, 143), 10, 1, 0);
        if (wk->field_0xa82) {
            Em39SetVoiceWait(em, 90, 0x20);
        }
        em->r_no[2]++;
    case 7:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            wk->field_0x7e0 = (u8)(Rnd() % 45) + 90;
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em39SetHandModel(em, 2);
}

static void Em39_R1_20(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec target;
    Vec start;
    Vec dir;
    Mtx mat;
    float ang;
    float len;
    float rate;

    wk->flag |= 0xC0;
    wk->flag &= ~0x20;
    GetPlPos(&target, 10.0f, NULL);
    target.y += 1500.0f;
    PSVECSubtract(&target, &em->pos, &dir);
    PSMTXRotRad(mat, 'y', RAD(1.05f));
    TransMatrix(mat, em->pos);
    PSMTXMultVec(mat, &dir, &target);
    start = em->pos;
    start.y += 1600.0f;
    switch (em->r_no[2]) {
    case 0:
        if (Muku(&em->pos, &pPL->pos, em->ang.y, PI) < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 131), EmMotion(em, 132), 3, 1, 0);
            wk->field_0x4 = (*(u16*)EmMotion(em, 131) & 0x3FFF) - 20;
            em->r_no[3] = 1;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 136), EmMotion(em, 137), 3, 1, 0);
            wk->field_0x4 = (*(u16*)EmMotion(em, 136) & 0x3FFF) - 20;
            em->r_no[3] = 0;
        }
        em->atari_info.on();
        em->be_flag |= 2;
        wk->field_0x4 = 10;
        Em39DispWeapon(em, 3);
        wk->field_0xa83 = 0;
        wk->field_0x7f8 = 200;
        wk->field_0x18 = em->ang.y + PI;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &target, wk->field_0x18, RAD(5.625f));
        wk->field_0x18 += ang;
        wk->field_0x18 = LIMIT_ANGLE(wk->field_0x18);
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = rate;
        wk->field_0x850 = 10;
        wk->field_0x854 = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 124), NULL, 10, 5, 0);
        wk->field_0x10 = 50;
        wk->field_0xc = 5;
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &target, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = wk->field_0x84c * 0.9f + rate * 0.1f;
        Em39AimMotionSet(em, EmMotion(em, 124), EmMotion(em, 125), EmMotion(em, 126), NULL, NULL, NULL, 5);
        MotionMove(em, NULL);
        if (wk->field_0xc) {
            wk->field_0xc--;
        } else {
            if (Rnd() % 10 >= 5) {
                Em39SetVoice(em, 0x32);
            } else {
                Em39SetVoice(em, 0x33);
            }
            em->r_no[2]++;
        }
        break;
    case 4:
        wk->field_0x8 = 3;
        wk->field_0x850 = 0;
        wk->field_0x854 = 0;
        if (wk->wep2) {
            MotionSetCore(wk->wep2, &wk->wep2->motion, EmMotion(em, 47), NULL, 0, 1, 0);
        }
        em->r_no[2]++;
    case 5:
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = wk->field_0x84c * 0.9f + rate * 0.1f;
        Em39AimMotionSet(em, EmMotion(em, 127), EmMotion(em, 128), EmMotion(em, 129), NULL, NULL, NULL, 5);
        if (MotionMove(em, NULL)) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (em->pl_dist < 9000000.0f || Rnd() % 10 >= 7) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[2]++;
        } else {
            if (wk->field_0x10) {
                if (wk->field_0x8 == 3) {
                    wk->field_0x10--;
                    Em39WaistMove(em);
                    em->partsWorldCalc();
                    Em39GunShoot(em);
                    Em39CartridgeSet(em);
                }
                if (wk->field_0x8) {
                    wk->field_0x8--;
                    if (wk->field_0x8 == 0) {
                        em->r_no[2] = 4;
                        break;
                    }
                }
            }
            if (pPL->dmg_info.isDamage() && wk->field_0x10 > 5) {
                wk->field_0x10 = 5;
            }
        }
        break;
    case 6:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 133), EmMotion(em, 134), 3, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 138), EmMotion(em, 139), 3, 1, 0);
        }
        em->r_no[2]++;
    case 7:
        wk->flag &= ~0x40;
        if (MotionMove(em, NULL)) {
            wk->field_0x7e0 = (u8)(Rnd() % 30) + 60;
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em39SetHandModel(em, 2);
}

static void Em39_R1_21(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec target;
    Vec start;
    Vec dir;

    wk->flag |= 0x50;
    wk->flag &= ~0x20;
    if (wk->field_0xa83) {
        target = pPL->pos;
        target.y += 1300.0f;
    } else {
        Mtx mat;

        GetPlPos(&target, 10.0f, NULL);
        target.y += 1300.0f;
        PSVECSubtract(&target, &em->pos, &dir);
        PSMTXRotRad(mat, 'y', RAD(0.5f));
        TransMatrix(mat, em->pos);
        PSMTXMultVec(mat, &dir, &target);
    }
    start = em->pos;
    start.y += 1600.0f;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 148), EmMotion(em, 149), 3, 1, 0);
        em->atari_info.on();
        em->be_flag |= 2;
        wk->field_0xa83 = 0;
        wk->field_0x7f8 = 200;
        if (wk->field_0xa70 > 450) {
            switch ((u8)(Rnd() % 3)) {
            case 0:
            default:
                Em39SetVoice(em, 0x26);
                break;
            case 1:
                Em39SetVoice(em, 0x27);
                break;
            case 2:
                Em39SetVoice(em, 0x28);
                break;
            }
            wk->field_0xa70 = 0;
        }
        wk->field_0x4 = 30;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &target, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 2) {
            if (wk->field_0x6f0 == NULL) {
                Vec pos;
                Vec ang;

                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                ang.x = 0.0f;
                ang.y = 0.0f;
                ang.z = 0.0f;
                wk->field_0x6f0 = SetWeapon(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 107), &pos, &ang, 0);
            }
            if (wk->field_0x6f0) {
                wk->field_0x6f0->setParent(em, 10, 0);
            }
            Em39DispWeapon(em, 2);
        }
        if (em->motion.field_0xcc & 1 && wk->field_0x6f0) {
            Vec speed;
            float len = SQRTF(SQ_DIST_XZ(&em->pos, &pPL->pos));

            len -= 2000.0f;
            if (len < 5000.0f) {
                len = 5000.0f;
            }
            len *= 1.0f / 45.0f;
            speed.x = 0.0f;
            speed.y = 250.0f;
            speed.z = len;
            PSMTXMultVecSR(em->field_0x10, &speed, &speed);
            wk->field_0x6f0->setGrenadeThrow(&speed, 60, DataAdr(em->field_0x480, 268), DataAdr(em->field_0x480, 269),
                                             DataAdr(em->field_0x480, 270), DataAdr(em->field_0x480, 274));
            wk->field_0x6f0 = NULL;
            Em39DispWeapon(em, 0);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x7e0 = (u8)(Rnd() % 45) + 90;
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em39SetHandModel(em, 0);
}

static void Em39_R1_22(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pl_pos;
    Vec pos;
    Vec ang;
    Mtx mat;
    Vec speed;
    float len;
    float dir_y;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    pl_pos = pPL->getPartsPtr(4)->world;
    switch (em->r_no[2]) {
    case 0:
        if (Muku(&em->pos, &pPL->pos, em->ang.y, PI) < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 151), EmMotion(em, 152), 3, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 153), EmMotion(em, 154), 3, 1, 0);
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->field_0x6f0 = SetWeapon(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 107), &pos, &ang, 0);
        if (wk->field_0x6f0) {
            wk->field_0x6f0->setParent(em, 10, 0);
        }
        Em39DispWeapon(em, 2);
        em->atari_info.on();
        em->be_flag |= 2;
        wk->field_0xa83 = 0;
        wk->field_0x7f8 = 200;
        wk->field_0x18 = em->ang.y + PI;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1 && wk->field_0x6f0) {
            len = SQRTF(SQ_DIST_XZ(&em->pos, &pPL->pos));

            len = (len - 1000.0f) * 0.025f;
            if (len < 200.0f) {
                len = 200.0f;
            }
            speed.x = 0.0f;
            speed.y = 180.0f;
            speed.z = len;
            dir_y = GetXZAngle(&em->pos, &pPL->pos);
            PSMTXRotRad(mat, 'y', dir_y);
            PSMTXMultVecSR(mat, &speed, &speed);
            wk->field_0x6f0->setGrenadeThrow(&speed, 60, DataAdr(em->field_0x480, 268), DataAdr(em->field_0x480, 269),
                                             DataAdr(em->field_0x480, 270), DataAdr(em->field_0x480, 274));
            wk->field_0x6f0 = NULL;
            Em39DispWeapon(em, 0);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0x7e0 = (u8)(Rnd() % 30) + 60;
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em39SetHandModel(em, 0);
}

static void Em39_R1_23(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pl_pos;
    Vec window0 = { 28961.0f, 5250.0f, -2620.0f };
    Vec window1 = { 31552.0f, 5250.0f, -6063.0f };
    Vec window2 = { 31546.0f, 5250.0f, -11491.0f };

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    pl_pos = pPL->getPartsPtr(4)->world;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 155), EmMotion(em, 156), 3, 1, 0);
        wk->field_0xa83 = 0;
        wk->field_0xa82 = 0;
        wk->field_0x7e4 = 600;
        wk->field_0x4 = 15;
        wk->field_0x10 = 0;
        if (pPL->pos.x < 30580.0f && em->r_no[3]) {
            wk->field_0x10 = 2;
            if (em->pos.z > -5360.0f) {
                wk->field_0x10 = 1;
            }
            if (em->pos.z < -8792.0f) {
                wk->field_0x10 = 3;
            }
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            switch (wk->field_0x10) {
            case 0:
            default:
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            case 1:
                em->ang.y += Muku(&em->pos, &window0, em->ang.y, RAD(11.25f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
                break;
            case 2:
                em->ang.y += Muku(&em->pos, &window1, em->ang.y, RAD(11.25f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
                break;
            case 3:
                em->ang.y += Muku(&em->pos, &window2, em->ang.y, RAD(11.25f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
                break;
            }
        }
        if (em->motion.field_0xcc & 2) {
            if (wk->field_0x6f0 == NULL) {
                Vec pos;
                Vec ang;

                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                ang.x = 0.0f;
                ang.y = 0.0f;
                ang.z = 0.0f;
                wk->field_0x6f0 = SetWeapon(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 107), &pos, &ang, 0);
            }
            if (wk->field_0x6f0) {
                wk->field_0x6f0->setParent(em, 10, 0);
            }
            Em39DispWeapon(em, 2);
        }
        if (em->motion.field_0xcc & 1 && wk->field_0x6f0) {
            Vec speed;
            Vec to;
            Mtx mat;
            float len;
            float ang;

            switch (wk->field_0x10) {
            case 0:
            default:
                to = pPL->pos;
                break;
            case 1:
                to = window0;
                break;
            case 2:
                to = window1;
                break;
            case 3:
                to = window2;
                break;
            }
            len = SQRTF(SQ_DIST_XZ(&em->pos, &to));
            len = (len - 1000.0f) * 0.025f;
            if (len < 200.0f) {
                len = 200.0f;
            }
            speed.x = 0.0f;
            speed.y = 120.0f;
            speed.z = len;
            if (to.y + 2000.0f < em->pos.y) {
                speed.x = 0.0f;
                speed.y = 0.0f;
                speed.z = len;
            }
            ang = GetXZAngle(&em->pos, &to);
            PSMTXRotRad(mat, 'y', ang);
            PSMTXMultVecSR(mat, &speed, &speed);
            wk->field_0x6f0->setGrenadeThrow(&speed, 45, DataAdr(em->field_0x480, 268), DataAdr(em->field_0x480, 269),
                                             DataAdr(em->field_0x480, 270), DataAdr(em->field_0x480, 274));
            wk->field_0x6f0 = NULL;
            Em39DispWeapon(em, 0);
        }
        if (MotionMove(em, NULL) || em->motion.field_0xcc & 4) {
            if (em->r_no[3]) {
                em->r_no[3]--;
                if (em->r_no[3] == 0) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x23;
                    em->r_no[2] = 0;
                }
                break;
            }
            if (Em39JumpPointCk(em)) {
                break;
            }
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    Em39SetHandModel(em, 0);
}

static void Em39_R1_24(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec target;
    Vec start;
    Vec dir;
    float ang;
    float len;
    float rate;

    wk->flag |= 0x50;
    wk->flag &= ~0x20;
    if (wk->field_0xa83) {
        target = pPL->pos;
        target.y += 1300.0f;
    } else {
        Mtx mat;

        GetPlPos(&target, 10.0f, NULL);
        target.y += 1300.0f;
        PSVECSubtract(&target, &em->pos, &dir);
        PSMTXRotRad(mat, 'y', RAD(0.5f));
        TransMatrix(mat, em->pos);
        PSMTXMultVec(mat, &dir, &target);
    }
    start = em->pos;
    start.y += 1600.0f;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 196), EmMotion(em, 197), 10, 1, 0);
        wk->field_0x4 = (*(u16*)EmMotion(em, 196) & 0x3FFF) - 15;
        Em39DispWeapon(em, 4);
        Em39ArrowEffSet(em, 0);
        if (wk->wep3) {
            MotionSetCore(wk->wep3, &wk->wep3->motion, EmMotion(em, 51), NULL, 0, 0, 0);
        }
        Em39ArrowSet(em);
        wk->field_0x10 = (u8)(Rnd() % 3) + 3;
        wk->field_0xc = 30;
        wk->field_0xa83 = 0;
        Em39SetHandModel(em, 3);
        em->be_flag |= 2;
        wk->field_0x7f8 = 200;
        if (wk->field_0xa70 > 450) {
            switch ((u8)(Rnd() % 3)) {
            case 0:
            default:
                Em39SetVoice(em, 0x26);
                break;
            case 1:
                Em39SetVoice(em, 0x27);
                break;
            case 2:
                Em39SetVoice(em, 0x28);
                break;
            }
            wk->field_0xa70 = 0;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &target, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        } else if (em->motion.field_0xcc & 0x10) {
            Em39ArrowEffSet(em, 1);
        }
        break;
    case 2:
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 325.9493f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = rate;
        wk->field_0x850 = 10;
        wk->field_0x854 = 0;
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &target, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 257.32843f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = wk->field_0x84c * 0.8f + rate * 0.2f;
        Em39AimMotionSet(em, EmMotion(em, 198), EmMotion(em, 199), EmMotion(em, 200), NULL, NULL, NULL, 5);
        MotionMove(em, NULL);
        if (Em39PointCk_00(em)) {
            em->r_no[2] = 6;
        }
        if (wk->field_0xc) {
            wk->field_0xc--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        wk->field_0x850 = 0;
        wk->field_0x854 = 0;
        if (wk->field_0x10 > 1) {
            wk->field_0x950 = EmMotion(em, 201);
            wk->field_0x95c = EmMotion(em, 202);
            wk->field_0x954 = EmMotion(em, 203);
            wk->field_0x958 = EmMotion(em, 204);
            if (wk->wep3) {
                MotionSetCore(wk->wep3, &wk->wep3->motion, EmMotion(em, 52), NULL, 0, 0, 0);
            }
        } else {
            wk->field_0x950 = EmMotion(em, 206);
            wk->field_0x95c = NULL;
            wk->field_0x954 = EmMotion(em, 207);
            wk->field_0x958 = EmMotion(em, 208);
            if (wk->wep3) {
                MotionSetCore(wk->wep3, &wk->wep3->motion, EmMotion(em, 53), NULL, 0, 0, 0);
            }
        }
        SndCall(8, 0x12, &em->pos, em->id, 0, em);
        Em39ArrowShoot(em, &target, (u8)(Rnd() % 3));
        Em39SetHandModel(em, 0);
        wk->field_0x4 = 5;
        em->r_no[2]++;
    case 5:
        PSVECSubtract(&target, &start, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        rate = ang * 261.92355f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->field_0x84c = wk->field_0x84c * 0.8f + rate * 0.2f;
        Em39AimMotionSet(em, wk->field_0x950, wk->field_0x954, wk->field_0x958, wk->field_0x95c, NULL, NULL, 1);
        if (pG->pl_life <= 0) {
            wk->field_0x10 = 0;
        }
        if (pPL->r_no[0] == 1) {
            wk->field_0x10 = 0;
        }
        if (Em39PointCk_00(em)) {
            wk->field_0x10 = 0;
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0x10) {
                wk->field_0x10--;
                if (wk->field_0x10) {
                    wk->field_0xc = 50;
                    em->r_no[2] = 2;
                    break;
                }
            }
            em->r_no[2]++;
            break;
        }
        if (em->motion.field_0xcc & 0x10) {
            Em39ArrowEffSet(em, 1);
        }
        if (em->motion.field_0xcc & 2) {
            Em39ArrowSet(em);
            Em39SetHandModel(em, 3);
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 209), EmMotion(em, 210), 10, 1, 0);
        wk->field_0x4 = 30;
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            wk->field_0x7e0 = (u8)(Rnd() % 45) + 90;
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em39_R1_25(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    Vec speed;

    wk->flag |= 0x130;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 155), EmMotion(em, 156), 6, 1, 0);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->bomb = SetWeapon(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 111), &pos, &ang, 0);
        if (wk->bomb) {
            wk->bomb->setParent(em, 10, 0);
        }
        Em39DispWeapon(em, 2);
        wk->field_0x4 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0xa64 = 200;
            em->r_no[0] = 1;
            em->r_no[1] = 0x26;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1 && wk->bomb) {
            speed.x = 0.0f;
            speed.y = 100.0f;
            speed.z = 150.0f;
            PSMTXMultVecSR(em->field_0x10, &speed, &speed);
            wk->field_0x4 = 28;
            wk->bomb->setFlashThrow(&speed, wk->field_0x4);
            wk->bomb = NULL;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            if (wk->field_0x4 == 0) {
                wk->field_0xa64 = 200;
                em->r_no[0] = 1;
                em->r_no[1] = 0x26;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em39SetHandModel(em, 0);
}

static void Em39_R1_26(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    int wait;

    wk->flag |= 0x430;
    em->dmg_info.time = 2;
    if (wk->flag & 0x20000) {
        wk->field_0xa90 = 5;
    }
    em->be_flag |= 0x10000000;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        Em39DispWeapon(em, 0);
        if (wk->wep4) {
            wk->wep4->setLost();
            wk->wep4 = NULL;
        }
        em->setStatus(EM_STATUS_1);
        wk->field_0xa68 = 450;
        wk->field_0x7fc = 0;
        wk->field_0x840 = 0;
        if (wk->field_0xa90 == 1) {
            wk->field_0x7fc = 0;
            wk->field_0xa90 = 2;
        }
        if (wk->field_0xa90 == 4) {
            wk->field_0x7fc = 0;
            wk->field_0xa90 = 5;
        }
        wk->point = NULL;
        em->be_flag &= ~2;
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 115), NULL, 0, 0, 0);
        MotionMove(em, NULL);
        if (wk->field_0xa90 == 5) {
            wk->flag |= 0x100000;
        }
        switch (wk->field_0xa90) {
        case 0:
        case 3:
        default:
            wait = 1000;
            break;
        case 1:
        case 2:
        case 4:
            wait = 500;
            break;
        case 5:
            wait = 0;
            break;
        }
        if (wk->field_0x7fc >= wait) {
            break;
        }
        if (wk->field_0xa64) {
            break;
        }
        if (Em39WarpCk(em)) {
            em->clearStatus(EM_STATUS_1);
        }
        break;
    }
}

static void Em39_R1_ck_27(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    if (em->motion.field_0xcc & 1) {
        if (wk->field_0xa82) {
            return;
        }
        Em39KnifeHitCk(em, 4);
        if (wk->field_0xa82 == 0) {
            return;
        }
        SndCall(8, 0x3D, &pPL->pos, em->id, 0, pPL);
        if (Em39NearPointCk(em)) {
            if (pG->pl_life <= 0) {
                pG->pl_life = 1;
            }
            Em39SetState(em, 1, 0x2E);
        } else {
            EmPlBloodSet2(em, &em->pos, 1, 0x2F, 0x2C);
            pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
            PlSetDamage(8, 0, 0);
        }
    }
}

static void Em39_R1_27(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 219), EmMotion(em, 220), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x30, 0, wk->field_0xa92, em, NULL);
        wk->field_0xa87 = 4;
        wk->field_0x8 = 6;
        if (pG->rank < 2) {
            wk->field_0x8 = 0;
        }
        if (pG->rank < 4) {
            wk->field_0x8 = 3;
        }
        if (pG->rank >= 7) {
            wk->field_0x8 = 7;
        }
        if (pG->rank >= 10) {
            wk->field_0x8 = 9;
        }
        wk->field_0x10 = Rnd() & 1;
        if (pG->rank < 4) {
            wk->field_0x10 = 0;
        }
        wk->field_0xa83 = 0;
        wk->field_0xa82 = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0xa87 = 0;
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    if (em->motion.field_0xcc & 2) {
        wk->field_0xa83 = 1;
    }
    if (wk->field_0x8) {
        wk->field_0x8--;
        return;
    }
    if (wk->field_0xa82 == 0 && wk->field_0xa83 == 0 && (pG->room_no != 0x51C || !pPL->dmg_info.isDamage())) {
        switch (wk->field_0x10) {
        case 0:
        default:
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActAvoid2, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            break;
        case 1:
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActAvoid2, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            break;
        }
    }
}

static void Em39_R1_28(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 221), EmMotion(em, 222), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x31, 0, wk->field_0xa92, em, NULL);
        wk->field_0xa87 = 4;
        wk->field_0x8 = 6;
        if (pG->rank < 2) {
            wk->field_0x8 = 0;
        }
        if (pG->rank < 4) {
            wk->field_0x8 = 3;
        }
        if (pG->rank >= 7) {
            wk->field_0x8 = 7;
        }
        if (pG->rank >= 10) {
            wk->field_0x8 = 9;
        }
        wk->field_0x10 = Rnd() & 1;
        if (pG->rank < 4) {
            wk->field_0x10 = 0;
        }
        wk->field_0xa83 = 0;
        wk->field_0xa82 = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 1) {
            Em39KnifeHitCk(em, 5);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0xa87 = 0;
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    if (em->motion.field_0xcc & 2) {
        wk->field_0xa83 = 1;
    }
    if (wk->field_0x8) {
        wk->field_0x8--;
        return;
    }
    if (wk->field_0xa82 == 0 && wk->field_0xa83 == 0 && (pG->room_no != 0x51C || !pPL->dmg_info.isDamage())) {
        switch (wk->field_0x10) {
        case 0:
        default:
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActAvoid, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            break;
        case 1:
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActAvoid, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            break;
        }
    }
}

static void Em39_R1_ck_29(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    if (em->motion.field_0xcc & 1) {
        if (wk->field_0xa82) {
            return;
        }
        Em39KnifeHitCk(em, 6);
        if (wk->field_0xa82 == 0) {
            return;
        }
        SndCall(8, 0x3D, &pPL->pos, em->id, 0, pPL);
        if (Em39NearPointCk(em)) {
            if (pG->pl_life <= 0) {
                pG->pl_life = 1;
            }
            Em39SetState(em, 1, 0x2E);
        } else {
            EmPlBloodSet2(em, &em->pos, 1, 0x2F, 0x2C);
            pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
            PlSetDamage(8, 0, 0);
        }
    }
}

static void Em39_R1_29(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 223), EmMotion(em, 224), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x32, 0, wk->field_0xa92, em, NULL);
        wk->field_0xa87 = 4;
        wk->field_0x4 = 30;
        wk->field_0x7e4 = 450;
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        wk->field_0x8 = 15;
        if (pG->rank < 2) {
            wk->field_0x8 = 5;
        }
        if (pG->rank < 4) {
            wk->field_0x8 = 10;
        }
        if (pG->rank >= 7) {
            wk->field_0x8 = 16;
        }
        if (pG->rank >= 10) {
            wk->field_0x8 = 18;
        }
        wk->field_0x10 = Rnd() & 1;
        if (pG->rank < 4) {
            wk->field_0x10 = 0;
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 8) {
            em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->field_0xa87 = 0;
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 2) {
            wk->field_0xa83 = 1;
        }
        break;
    }
    if (wk->field_0x8) {
        wk->field_0x8--;
        return;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (wk->field_0xa82 == 0 && wk->field_0xa83 == 0 && ang < RAD(90.0f) && (pG->room_no != 0x51C || !pPL->dmg_info.isDamage())) {
        switch (wk->field_0x10) {
        case 0:
        default:
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActAvoid, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            break;
        case 1:
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActAvoid, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            break;
        }
    }
}

static void Em39_R1_2A(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 229), EmMotion(em, 230), 3, 1, 0);
        if (pG->field_0x7eea == 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x4B, 0, wk->field_0xa92, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x3B, 0, wk->field_0xa92, em, NULL);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x3C, 0, wk->field_0xa92, em, NULL);
        wk->field_0x7e4 = 450;
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        wk->field_0x4 = 15;
        if (pG->rank < 2) {
            wk->field_0x4 = 5;
        }
        if (pG->rank < 4) {
            wk->field_0x4 = 10;
        }
        if (pG->rank >= 7) {
            wk->field_0x4 = 16;
        }
        if (pG->rank >= 10) {
            wk->field_0x4 = 18;
        }
        wk->field_0x10 = Rnd() & 1;
        if (pG->rank < 4) {
            wk->field_0x10 = 0;
        }
        wk->field_0xc = 1;
        wk->field_0xa87 = 4;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 1) {
            Em39KnifeHitCk(em, 7);
        }
        if (em->motion.field_0xcc & 2) {
            wk->field_0xc = 0;
        }
        if (wk->field_0xc) {
            wk->flag |= 0x100;
        }
        if (MotionMove(em, NULL)) {
            wk->field_0xa87 = 0;
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0xa82 == 0) {
                if (Em39NextAct(em)) {
                    break;
                }
                if (Rnd() % 10 >= 5 && em->pl_dist < 9000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    if (em->motion.field_0xcc & 2) {
        wk->field_0xa83 = 1;
    }
    if (wk->field_0x8) {
        wk->field_0x8--;
        return;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (wk->field_0xa82 == 0 && wk->field_0xa83 == 0 && ang < RAD(90.0f) && (pG->room_no != 0x51C || !pPL->dmg_info.isDamage())) {
        switch (wk->field_0x10) {
        case 0:
        default:
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActAvoid2, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            break;
        case 1:
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActAvoid2, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            break;
        }
    }
}

static void Em39PlDamage_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->pl_life <= 0) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 296), NULL, 5, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x3E, 0, 0, pl, NULL);
            PlSetDamageSe(0xD);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 295), NULL, 5, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x3D, 0, 0, pl, NULL);
            PlSetDamageSe(0);
        }
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL) && pG->pl_life > 0) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.field_0xd4 > 4.7f && pl->motion.field_0xd4 < 5.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pG->pl_life > 0) {
            if ((pl->motion.field_0xd4 > 87.7f && pl->motion.field_0xd4 < 88.3f) || (pl->motion.field_0xd4 > 116.7f && pl->motion.field_0xd4 < 117.3f)) {
                SndCall(5, 0, &pl->pos, 0, 0, pl);
            }
            if ((pl->motion.field_0xd4 > 106.7f && pl->motion.field_0xd4 < 107.3f) || (pl->motion.field_0xd4 > 130.7f && pl->motion.field_0xd4 < 131.3f)) {
                SndCall(5, 1, &pl->pos, 0, 0, pl);
            }
            if (pl->motion.field_0xd4 > 59.7f && pl->motion.field_0xd4 < 60.3f) {
                SndCall(1, 4, &pl->pos, 0, 0, pl);
                SndCall(1, 0x29, &pl->getPartsPtr(0)->world, 0, 0, pPL);
            }
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em39ActAvoid(cEm* e)
{
    cEm39* em = (cEm39*)e;
    EM39_WORK* wk = &em->wk;

    SetPlDamage(em, Em39PlAvoid_00);
    wk->field_0xa83 = 1;
    GameAddPoint(LVADD_9);
}

static void Em39PlAvoid_00(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        if (pG->field_0x7eea == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 299), NULL, 5, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 273), NULL, 5, 1, 0);
            SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        }
        GameAddPoint(LVADD_11);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            break;
        }
        {
            MOTION_INFO* mot = &pPL->motion;

            if (mot->frame == 3.0f) {
                PlSeCall(0x43, &pPL->pos, 0, 0, NULL);
            } else if (mot->frame == 4.0f) {
                PlSeCall(0x44, &pPL->pos, 0, 0, NULL);
            }
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em39ActAvoid2(cEm* e)
{
    cEm39* em = (cEm39*)e;
    EM39_WORK* wk = &em->wk;
    float ang = fabsf(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));

    SetPlDamage(em, Em39PlAvoid_01);
    if (ang > PI / 2.0f) {
        pPL->r_no[2] = 2;
    }
    wk->field_0xa83 = 1;
    GameAddPoint(LVADD_9);
}

static void Em39PlAvoid_01(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->field_0x7eea == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 300), NULL, 3, 1, 5);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 270), NULL, 3, 1, 5);
        }
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->field_0x4d0 = 35;
        pl->field_0x4d4 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else if (Key.on & 0x1F) {
            pl->field_0x4d4 = 1;
        }
        if (pl->motion.field_0xd4 > 10.7f && pl->motion.field_0xd4 < 11.3f) {
            SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 21.7f && pl->motion.field_0xd4 < 22.3f) {
            SndCall(5, 0x14, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 36.7f && pl->motion.field_0xd4 < 37.3f) || (pl->motion.field_0xd4 > 49.7f && pl->motion.field_0xd4 < 50.3f)) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 37.7f && pl->motion.field_0xd4 < 38.3f) || (pl->motion.field_0xd4 > 50.7f && pl->motion.field_0xd4 < 51.3f)) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL) || pl->field_0x4d4) {
            EndPlDamage();
        }
        break;
    case 2:
        if (pG->field_0x7eea == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 301), NULL, 3, 1, 5);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 274), NULL, 3, 1, 5);
        }
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->field_0x4d0 = 35;
        pl->field_0x4d4 = 0;
        pl->r_no[2]++;
    case 3:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else if (Key.on & 0x1F) {
            pl->field_0x4d4 = 1;
        }
        if (pl->motion.field_0xd4 > 11.7f && pl->motion.field_0xd4 < 12.3f) {
            EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 21.7f && pl->motion.field_0xd4 < 22.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 34.7f && pl->motion.field_0xd4 < 35.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL) || pl->field_0x4d4) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em39_R1_ck_2B(cEm39* em)
{
    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    if (!(em->motion.field_0xcc & 2)) {
        return;
    }
    if (Em39CatchCk2(em)) {
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        SndCall(8, 0x38, &pPL->pos, em->id, 0, pPL);
        if (Em39NearPointCk(em)) {
            LifeDownSet2(pPL, 500, 0, 1);
            Em39SetState(em, 1, 0x2E);
        } else {
            LifeDownSet(pPL, 500, 0);
            pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
            PlSetDamage(8, 0, 0);
        }
    }
}

static void Em39_R1_2B(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 225), EmMotion(em, 226), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x2F, 0, wk->field_0xa92, em, NULL);
        wk->field_0xa87 = 0;
        wk->field_0x4 = 10;
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.field_0xcc & 1) {
            Vec old = em->pos;
            cParts* parts = em->getPartsPtr(19);

            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            pos.y += 200.0f;
            old.y = pos.y;
            Em39AtkHitCk(em, 8, &pos, &old);
            pos.x = 0.0f;
            pos.y = -200.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            pos.y += 200.0f;
            old.y = pos.y;
            Em39AtkHitCk(em, 8, &pos, &old);
            pos.x = 0.0f;
            pos.y = -400.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            pos.y += 200.0f;
            old.y = pos.y;
            Em39AtkHitCk(em, 8, &pos, &old);
            pos.x = 0.0f;
            pos.y = -600.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->field_0x10, &pos, &pos);
            pos.y += 200.0f;
            old.y = pos.y;
            Em39AtkHitCk(em, 8, &pos, &old);
        }
        if (em->motion.field_0xcc & 0x10) {
            wk->field_0xa82 = 0;
        }
        if (MotionMove(em, NULL)) {
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (em->r_no[3] == 0 && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5 && wk->field_0x544 < RAD(60.0f)) {
                if (wk->field_0xa82 == 0) {
                    if (em->pl_dist > 4000000.0f) {
                        if (Rnd() % 10 >= 5) {
                            em->r_no[0] = 1;
                            em->r_no[1] = 0x2B;
                            em->r_no[2] = 0;
                            em->r_no[3] = 1;
                        } else {
                            em->r_no[0] = 1;
                            em->r_no[1] = 0x2C;
                            em->r_no[2] = 0;
                            em->r_no[3] = 1;
                        }
                        break;
                    }
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xE;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                }
            }
            if (wk->field_0xa82 == 0) {
                if (Em39NextAct(em)) {
                    break;
                }
                if (Rnd() % 10 >= 5 && em->pl_dist < 9000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
}

static void Em39_R1_ck_2C(cEm39* em)
{
    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    if (!(em->motion.field_0xcc & 2)) {
        return;
    }
    if (Em39CatchCk2(em)) {
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        LifeDownSet2(pPL, 500, 0, 1);
        SndCall(8, 0x38, &pPL->pos, em->id, 0, pPL);
        Em39SetState(em, 1, 0x2D);
    }
}

static void Em39_R1_2C(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    wk->flag &= ~0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 227), EmMotion(em, 228), 3, 1, 0);
        if (pG->field_0x7eea == 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x48, 0, wk->field_0xa92, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x35, 0, wk->field_0xa92, em, NULL);
        }
        wk->field_0xa87 = 0;
        wk->field_0xa82 = 0;
        wk->field_0xa83 = 0;
        wk->field_0x7ec = 25;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            em->ang.y += Muku(&em->pos, &wk->field_0x580, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->field_0xa82 == 0) {
                GameAddPoint(LVADD_11);
            }
            if (em->r_no[3] == 0 && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5 && wk->field_0x544 < RAD(60.0f)) {
                if (em->pl_dist > 4000000.0f) {
                    if (Rnd() % 10 >= 5) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x2B;
                        em->r_no[2] = 0;
                        em->r_no[3] = 1;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x2C;
                        em->r_no[2] = 0;
                        em->r_no[3] = 1;
                    }
                    break;
                }
            }
            if (wk->field_0xa82 == 0) {
                if (Em39NextAct(em)) {
                    break;
                }
                if (Rnd() % 10 >= 5 && em->pl_dist < 9000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
}

static void Em39_R1_2D(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    int end;

    wk->field_0x804 = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 234), EmMotion(em, 235), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -129.7f, 0.0f, 1405.22f, Em39PlCatch_02);
        wk->field_0xa83 = 0;
        if (Rnd() % 10 >= 5) {
            Em39SetVoice(em, 0x23);
        } else {
            Em39SetVoice(em, 0x24);
        }
        wk->field_0xa87 = 12;
        wk->field_0x4 = 10;
        if (pG->rank < 2) {
            wk->field_0x4 = 5;
        }
        if (pG->rank < 4) {
            wk->field_0x4 = 7;
        }
        if (pG->rank >= 7) {
            wk->field_0x4 = 12;
        }
        if (pG->rank >= 10) {
            wk->field_0x4 = 15;
        }
        if (pG->pl_life < 2) {
            wk->field_0x4 = 18;
        }
        wk->field_0x14 = 0;
        wk->field_0x10 = Rnd() & 1;
        if (pG->rank < 10) {
            wk->field_0x10 = 0;
        }
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x36, 0, wk->field_0xa92, em, NULL);
        if (pG->field_0x7eea == 2) {
            EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x47, 0, wk->field_0xa92, em, NULL);
        } else {
            EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x33, 0, wk->field_0xa92, em, NULL);
        }
        em->r_no[2]++;
    case 1:
        em->dmg_info.time = 2;
        EmCatchMotionMove(em, 1.0f, 1.0f);
        if (em->motion.field_0xcc & 4) {
            wk->field_0x14 = 1;
        }
        if (em->motion.field_0xcc & 1) {
            pG->pl_life = 0;
        }
        if (wk->field_0xa83) {
            em->r_no[2] = 2;
            break;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        if (wk->field_0xa83 == 0 && wk->field_0x14 == 0) {
            if (wk->field_0x10) {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em39ActCatch, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 236), EmMotion(em, 237), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -84.43f, 0.0f, 1068.35f, Em39PlCatch_02);
        pPL->r_no[2] = 2;
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        wk->field_0xa87 = 14;
        if (pG->field_0x7eea == 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x4C, 0, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x37, 0, 0, em, NULL);
        }
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x34, 0, 0, pPL, NULL);
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 3:
        if (wk->field_0x4) {
            wk->field_0x4--;
            end = EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end || em->motion.field_0xcc & 4) {
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39PlCatch_02(cPlayer* pl)
{
    cParts* parts = pl->getPartsPtr(4);
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->field_0x7eea == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 304), NULL, 0, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 288), NULL, 0, 1, 0);
        }
        PlSetDamageSe(0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->field_0x958->setTrans(0, 0);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pPL->field_0x490->r_no[0] != 1 && pPL->field_0x490->r_no[1] != 0x1B) {
            pl->field_0x958->setTrans(1, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.field_0xd4 > 18.7f && pl->motion.field_0xd4 < 19.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 43.7f && pl->motion.field_0xd4 < 44.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 13, 1);
        }
        if (pl->motion.field_0xd4 > 78.7f && pl->motion.field_0xd4 < 79.3f) {
            if (pG->field_0x7eea == 2) {
                SndCall(8, 0x56, &parts->world, pl->field_0x490->id, 0, pPL);
            } else {
                SndCall(8, 0x54, &parts->world, pl->field_0x490->id, 0, pPL);
            }
        }
        if (pl->motion.field_0xd4 > 130.7f && pl->motion.field_0xd4 < 131.3f) {
            PlSetDamageSe(0xD);
        }
        if (pl->motion.field_0xd4 > 151.7f && pl->motion.field_0xd4 < 152.3f) {
            SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
        }
        pl->r_no[2] = pl->field_0x490->r_no[2];
        break;
    case 2:
        if (pG->field_0x7eea == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 305), NULL, 0, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 289), NULL, 0, 1, 0);
        }
        pl->field_0x4d0 = 10;
        SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
        pl->r_no[2]++;
    case 3:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            end = EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end) {
            pl->field_0x958->setTrans(1, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if ((pl->motion.field_0xd4 > 12.7f && pl->motion.field_0xd4 < 13.3f) || (pl->motion.field_0xd4 > 40.7f && pl->motion.field_0xd4 < 41.3f)) {
            SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 37.7f && pl->motion.field_0xd4 < 38.3f) {
            SndCall(1, 0x43, &parts->world, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 45.7f && pl->motion.field_0xd4 < 46.3f) {
            SndCall(5, 0xD, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 47.7f && pl->motion.field_0xd4 < 48.3f) {
            SndCall(5, 0xE, &pl->pos, 0, 0, pl);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em39_R1_2E(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Mtx mat;
    Vec ofs;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        PSMTXRotRad(mat, 'y', wk->field_0x820);
        TransMatrix(mat, wk->field_0x810);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = -1145.15f;
        PSMTXMultVec(mat, &ofs, &em->pos);
        em->ang.y = wk->field_0x820;
        MotionSetCore(em, &em->motion, EmMotion(em, 238), EmMotion(em, 239), 0, 1, 0);
        PlSetFace(1);
        SetPlDamage(em, Em39PlAct_02);
        wk->field_0xa87 = 0;
        wk->field_0x10 = 10;
        if (pG->rank < 2) {
            wk->field_0x10 = 5;
        }
        if (pG->rank < 4) {
            wk->field_0x10 = 8;
        }
        if (pG->rank >= 7) {
            wk->field_0x10 = 12;
        }
        if (pG->rank >= 10) {
            wk->field_0x10 = 15;
        }
        if (pG->pl_life < 2) {
            wk->field_0x10 = 22;
        }
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        wk->field_0x4 = 0;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            wk->field_0x4 = 4;
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x38, 0, 0, NULL, NULL);
        }
        if (em->motion.field_0xcc & 1) {
            pG->pl_life = 0;
        }
        if (em->motion.field_0xcc & 4) {
            ActBtn.set((ACTION_TYPE)0x19, (SCE_PRIORITY)5, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, (ACTION_FUNC_TYPE)0, NULL);
            if (Key.trg & (1UL << 40)) {
                if (wk->field_0x10 == 0) {
                    em->r_no[2]++;
                    break;
                }
                wk->field_0x10--;
            }
        }
        if (em->motion.field_0xcc & 0x10) {
            Em39SetVoice(em, 0x52);
        }
        if (em->motion.field_0xd4 > 48.7f && em->motion.field_0xd4 < 49.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        }
        if (em->motion.field_0xd4 > 139.7f && em->motion.field_0xd4 < 140.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        break;
    case 2:
        PSMTXRotRad(mat, 'y', wk->field_0x820);
        TransMatrix(mat, wk->field_0x810);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = -382.78f;
        PSMTXMultVec(mat, &ofs, &em->pos);
        em->ang.y = wk->field_0x820;
        MotionSetCore(em, &em->motion, EmMotion(em, 240), EmMotion(em, 241), 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x39, 0, 0, em, NULL);
        PlSetFace(1);
        SetPlDamage(em, Em39PlAct_02);
        pPL->r_no[2] = 2;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL) || em->motion.field_0xcc & 1) {
            wk->flag |= 0x800000;
            em->atari_info.on();
            wk->field_0x7e0 = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if (em->motion.field_0xcc & 4) {
            em->atari_info.on();
        }
        break;
    }
    Em39SetHandModel(em, 1);
}

static void Em39PlAct_02(cPlayer* pl)
{
    cParts* parts = pl->getPartsPtr(4);

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        pl->pos.x = -15.66f;
        pl->pos.y = 0.0f;
        pl->pos.z = 934.56f;
        PSMTXMultVec(pl->field_0x490->field_0x10, &pl->pos, &pl->pos);
        pl->ang.y = pl->field_0x490->ang.y + PI;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 290), NULL, 0, 1, 0);
        pl->field_0x958->setTrans(0, 0);
        pl->r_no[2]++;
    case 1:
        if (pl->motion.field_0xd4 > 7.7f && pl->motion.field_0xd4 < 8.3f) {
            SndCall(1, 0x34, &parts->world, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 14.7f && pl->motion.field_0xd4 < 15.3f) {
            SndCall(1, 0x34, &parts->world, 0, 0, pl);
            SndCall(1, 7, &parts->world, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 142.7f && pl->motion.field_0xd4 < 143.3f) {
            SndCall(1, 0x4A, &parts->world, 0, 0, pl);
        }
        MotionMove(pl, NULL);
        break;
    case 2:
        pl->pos.x = 54.86f;
        pl->pos.y = 0.0f;
        pl->pos.z = 704.51f;
        PSMTXMultVec(pl->field_0x490->field_0x10, &pl->pos, &pl->pos);
        pl->ang.y = pl->field_0x490->ang.y + PI;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 291), NULL, 0, 1, 0);
        Em39_pl_wep = (cObjWep*)ObjMgr.cManager<cObj>::create(cObjMgr::ID_WEP);
        if (Em39_pl_wep) {
            Em39_pl_wep->modelInit(DataAdr(pl->field_0x480, 298), DataAdr(pl->field_0x480, 297));
            Em39_pl_wep->atari_info.flag &= ~0x300;
            Em39_pl_wep->parts->parent = pPL->getPartsPtr(10);
            Em39_pl_wep->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
            Em39_pl_wep->field_0x410 = pPL;
            Em39_pl_wep->setNoSuspend(1);
        }
        pl->field_0x958->setTrans(0, 0);
        pl->r_no[2]++;
    case 3:
        if (pl->motion.field_0xd4 > 18.7f && pl->motion.field_0xd4 < 19.3f) {
            SndCall(1, 0x10, &parts->world, 0, 0, pl);
        }
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 292), NULL, 0, 1, 0);
        pl->field_0x958->setTrans(1, 0);
        if (Em39_pl_wep) {
            ObjMgr.destroy(Em39_pl_wep);
            Em39_pl_wep = NULL;
        }
        SndCall(1, 7, &parts->world, 0, 0, pl);
        pl->r_no[2]++;
    case 5:
        if (pl->motion.field_0xd4 > 8.7f && pl->motion.field_0xd4 < 9.3f) {
            SndCall(1, 0x4F, &parts->world, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 24.7f && pl->motion.field_0xd4 < 25.3f) {
            SndCall(5, 0xD, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 30.7f && pl->motion.field_0xd4 < 31.3f) {
            SndCall(5, 0xE, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL)) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

static void Em39_R1_2F(cEm39* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 310), NULL, 0, 1, 0);
        em->r_no[2]++;
        em->r_no[3] = 0;
        break;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->r_no[3] < 2) {
                em->r_no[3]++;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em39_R1_30(cEm39* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 311), NULL, 0, 1, 0);
        em->r_no[2]++;
        break;
    case 1:
        MotionMove(em, NULL);
        if (em->field_0x4ac & 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            em->r_no[2]++;
        }
        break;
    }
}

static void Em39_R0_Damage(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em39_Dm_tbl[em->r_no[1]](em);
}

static void Em39_R1_Dm_00(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;
    int limit;

    wk->flag |= 0x10;
    wk->field_0x7f8 = 0;
    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < RAD(90.0f)) {
            if (Rnd() % 10 >= 6) {
                MotionSetCore(em, &em->motion, EmMotion(em, 86), EmMotion(em, 87), 3, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 88), EmMotion(em, 89), 3, 1, 0);
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 92), EmMotion(em, 93), 3, 1, 0);
        }
        if (wk->field_0x7d8) {
            wk->field_0x7d8--;
        }
        if (wk->field_0x7d4 && wk->field_0x7d8 == 0) {
            Mtx mat;
            Vec speed;

            PSMTXRotRad(mat, 'y', GetXZAngle(&pPL->pos, &em->pos));
            speed.x = 0.0f;
            speed.y = 40.0f;
            speed.z = -50.0f;
            PSMTXMultVecSR(mat, &speed, &speed);
            wk->field_0x7d4->setFall(&speed, 2);
            wk->field_0x7d4 = NULL;
        }
        if (wk->field_0x6f0) {
            Vec speed;

            speed.x = 0.0f;
            speed.y = 10.0f;
            speed.z = 50.0f;
            PSMTXMultVecSR(em->field_0x10, &speed, &speed);
            wk->field_0x6f0->setGrenadeThrow(&speed, 60, DataAdr(em->field_0x480, 268), DataAdr(em->field_0x480, 269),
                                             DataAdr(em->field_0x480, 270), DataAdr(em->field_0x480, 274));
            wk->field_0x6f0 = NULL;
            Em39DispWeapon(em, 0);
        }
        EffectEspDelete(0, wk->field_0xa93, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa93, em);
        EffectEfmDelete(0, wk->field_0xa93, em);
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        Em39SetVoice(em, 6);
        switch ((u8)(Rnd() % 3)) {
        case 0:
        default:
            Em39SetVoiceWait(em, 30, 0x2E);
            break;
        case 1:
            Em39SetVoiceWait(em, 30, 0x2F);
            break;
        case 2:
            Em39SetVoiceWait(em, 30, 0x30);
            break;
        }
        wk->field_0xa70 = 0;
        em->atari_info.on();
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->point && wk->point->kind == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39GotoCk(em)) {
                break;
            }
            switch (wk->field_0xa90) {
            case 0:
            case 3:
            default:
                limit = 1000;
                break;
            case 1:
            case 2:
            case 4:
                limit = 500;
                break;
            case 5:
                limit = 0;
                break;
            }
            if (wk->field_0x7fc >= limit) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x25;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39AimedCk(em) || em->pl_dist < 4000000.0f) {
                if (Rnd() % 10 >= 7 && Em39JumpPointCk(em)) {
                    break;
                }
                if (em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        } else {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1 && Rnd() % 10 >= 5) {
            if (wk->point && wk->point->kind == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39GotoCk(em)) {
                break;
            }
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em39_R1_Dm_01(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    int limit;

    wk->flag |= 0x10;
    wk->field_0x7f8 = 0;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 97), 3, 1, 0);
        if (wk->field_0x7d8) {
            wk->field_0x7d8--;
        }
        if (wk->field_0x7d4 && wk->field_0x7d8 == 0) {
            Mtx mat;
            Vec speed;

            PSMTXRotRad(mat, 'y', GetXZAngle(&pPL->pos, &em->pos));
            speed.x = 0.0f;
            speed.y = 40.0f;
            speed.z = -50.0f;
            PSMTXMultVecSR(mat, &speed, &speed);
            wk->field_0x7d4->setFall(&speed, 2);
            wk->field_0x7d4 = NULL;
        }
        if (wk->field_0x6f0) {
            Vec speed;

            speed.x = 0.0f;
            speed.y = 10.0f;
            speed.z = 50.0f;
            PSMTXMultVecSR(em->field_0x10, &speed, &speed);
            wk->field_0x6f0->setGrenadeThrow(&speed, 60, DataAdr(em->field_0x480, 268), DataAdr(em->field_0x480, 269),
                                             DataAdr(em->field_0x480, 270), DataAdr(em->field_0x480, 274));
            wk->field_0x6f0 = NULL;
            Em39DispWeapon(em, 0);
        }
        EffectEspDelete(0, wk->field_0xa93, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa93, em);
        EffectEfmDelete(0, wk->field_0xa93, em);
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        Em39SetVoice(em, 9);
        switch ((u8)(Rnd() % 3)) {
        case 0:
        default:
            Em39SetVoiceWait(em, 60, 0x2E);
            break;
        case 1:
            Em39SetVoiceWait(em, 60, 0x2F);
            break;
        case 2:
            Em39SetVoiceWait(em, 60, 0x30);
            break;
        }
        wk->field_0xa70 = 0;
        em->atari_info.on();
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->point && wk->point->kind == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39GotoCk(em)) {
                break;
            }
            switch (wk->field_0xa90) {
            case 0:
            case 3:
            default:
                limit = 1000;
                break;
            case 1:
            case 2:
            case 4:
                limit = 500;
                break;
            case 5:
                limit = 0;
                break;
            }
            if (wk->field_0x7fc >= limit) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x25;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39AimedCk(em) || em->pl_dist < 4000000.0f) {
                if (Rnd() % 10 >= 7 && Em39JumpPointCk(em)) {
                    break;
                }
                if (em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        } else {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1 && Rnd() % 10 >= 5) {
            if (wk->point && wk->point->kind == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39GotoCk(em)) {
                break;
            }
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em39_R1_Dm_02(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;
    int limit;

    wk->flag |= 0x10;
    wk->field_0x7f8 = 0;
    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang < RAD(90.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 90), EmMotion(em, 91), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x15, 0, 0, em, NULL);
            wk->flag |= 0x200;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 94), EmMotion(em, 95), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x16, 0, 0, em, NULL);
            wk->flag &= ~0x200;
        }
        if (wk->field_0x7d8) {
            wk->field_0x7d8 = 0;
        }
        if (wk->field_0x7d4 && wk->field_0x7d8 == 0) {
            Mtx mat;
            Vec speed;

            PSMTXRotRad(mat, 'y', GetXZAngle(&pPL->pos, &em->pos));
            speed.x = 0.0f;
            speed.y = 40.0f;
            speed.z = -50.0f;
            PSMTXMultVecSR(mat, &speed, &speed);
            wk->field_0x7d4->setFall(&speed, 2);
            wk->field_0x7d4 = NULL;
        }
        if (wk->field_0x6f0) {
            Vec speed;

            speed.x = 0.0f;
            speed.y = 10.0f;
            speed.z = 50.0f;
            PSMTXMultVecSR(em->field_0x10, &speed, &speed);
            wk->field_0x6f0->setGrenadeThrow(&speed, 60, DataAdr(em->field_0x480, 268), DataAdr(em->field_0x480, 269),
                                             DataAdr(em->field_0x480, 270), DataAdr(em->field_0x480, 274));
            wk->field_0x6f0 = NULL;
            Em39DispWeapon(em, 0);
        }
        EffectEspDelete(0, wk->field_0xa93, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa93, em);
        EffectEfmDelete(0, wk->field_0xa93, em);
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        Em39SetVoice(em, 9);
        switch ((u8)(Rnd() % 3)) {
        case 0:
        default:
            Em39SetVoiceWait(em, 90, 0x2E);
            break;
        case 1:
            Em39SetVoiceWait(em, 90, 0x2F);
            break;
        case 2:
            Em39SetVoiceWait(em, 90, 0x30);
            break;
        }
        wk->field_0xa70 = 0;
        em->atari_info.on();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL) || (em->hp > 0 && em->motion.field_0xcc & 4)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (wk->flag & 0x200) {
            MotionSetCore(em, &em->motion, EmMotion(em, 119), EmMotion(em, 120), 3, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x2B, 0, 0, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 121), EmMotion(em, 122), 3, 1, 0);
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->point && wk->point->kind == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39GotoCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        if (em->motion.field_0xcc & 4) {
            if (wk->point && wk->point->kind == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39GotoCk(em)) {
                break;
            }
            switch (wk->field_0xa90) {
            case 0:
            case 3:
            default:
                limit = 1000;
                break;
            case 1:
            case 2:
            case 4:
                limit = 500;
                break;
            case 5:
                limit = 0;
                break;
            }
            if (wk->field_0x7fc >= limit) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x25;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em39AimedCk(em) || em->pl_dist < 4000000.0f) {
                if (Rnd() % 10 >= 7 && Em39JumpPointCk(em)) {
                    break;
                }
                if (em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        } else {
            wk->flag |= 0x100;
        }
        if (em->motion.field_0xcc & 1 && Rnd() % 10 >= 5) {
            if (wk->pl_ang > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em39_R1_Dm_03(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x110;
    wk->field_0x7f8 = 0;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 97), 3, 1, 0);
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        Em39SetVoice(em, 9);
        wk->field_0xa70 = 0;
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em39NextAct(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (pG->rank < 4) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (Em39AimedCk(em)) {
                if (pG->rank < 10) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xE;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
            if (Em39NextAct(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            wk->field_0xa87 = 8;
        }
        break;
    }
}

static void Em39_R1_Dm_04(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    wk->field_0x7f8 = 0;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 248), EmMotion(em, 249), 3, 1, 0);
        wk->field_0xa87 = 0;
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        Em39SetVoice(em, 6);
        wk->field_0xa70 = 0;
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em39NextAct(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        wk->flag |= 0x1000;
        if (!(em->motion.field_0xcc & 0x10)) {
            wk->flag |= 0x10000;
        }
        if (em->motion.field_0xcc & 4) {
            if (pG->rank < 4) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (Em39AimedCk(em)) {
                if (pG->rank < 10) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xE;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
            if (Em39NextAct(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            wk->field_0xa87 = 8;
        }
        break;
    }
}

static void Em39_R1_Dm_05(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 0x110;
    wk->field_0x7f8 = 0;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 250), EmMotion(em, 251), 3, 1, 0);
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x42, 0, 0, em, NULL);
        Em39SetVoice(em, 9);
        wk->field_0xa87 = 0;
        wk->field_0xa70 = 0;
        wk->field_0x4 = 10;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 4) {
            if (pG->rank < 4) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xE;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (Em39AimedCk(em)) {
                if (pG->rank < 10) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xE;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xF;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
            if (Em39NextAct(em)) {
                break;
            }
            if (wk->field_0x800 == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
            wk->field_0xa87 = 8;
        }
        break;
    }
}

static void Em39_R0_Die(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em39_Die_tbl[em->r_no[1]](em);
}

static void Em39_R1_Die_00(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        if (em->field_0x4bd == 6) {
            em->pos.x = -26250.0f;
            em->pos.y = 15937.0f;
            em->pos.z = 33785.0f;
            em->ang.y = -2.98f;
            MotionSetCore(em, &em->motion, EmMotion(em, 233), NULL, 0, 0x201, 0);
        } else {
            em->pos.x = 6640.0f;
            em->pos.y = 12050.0f;
            em->pos.z = -14796.0f;
            em->ang.y = 1.57f;
            MotionSetCore(em, &em->motion, EmMotion(em, 231), NULL, 0, 0x201, 0);
        }
        EffectEspDelete(0, wk->field_0xa92, em, NULL);
        EffectEspgenDelete(0, wk->field_0xa92, em);
        EffectEfmDelete(0, wk->field_0xa92, em);
        if (em->field_0x4bd == 6) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x3F, 1, wk->field_0xa92, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x3F, 0, wk->field_0xa92, em, NULL);
        }
        wk->field_0xa87 = 0x10;
        if (em->field_0x4bd != 6) {
            Em39SetBodyModel(em);
        }
        wk->field_0xa7c = SndStrReq(1, 0xE7, 0x80000003, 0, 0, 0.0f);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 231), NULL, 0, 0x100, (*(u16*)EmMotion(em, 231) & 0x3FFF) - 1);
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        if (em->field_0x4bd == 6) {
            EffectEspDelete(1, wk->field_0xa92, em, NULL);
            EffectEspgenDelete(1, wk->field_0xa92, em);
            EffectEfmDelete(1, wk->field_0xa92, em);
        } else {
            EffectEspDelete(0, wk->field_0xa92, em, NULL);
            EffectEspgenDelete(0, wk->field_0xa92, em);
            EffectEfmDelete(0, wk->field_0xa92, em);
        }
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2F, 0x46, 0, 0, NULL, NULL);
        wk->field_0xa87 = 0x12;
        SndStrReq(wk->field_0xa7c, 8, 0, 0);
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        break;
    }
}

static void Em39_R1_Die_01(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    Vec speed;

    wk->flag |= 0x130;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 155), EmMotion(em, 156), 6, 1, 0);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->bomb = SetWeapon(DataAdr(pG->field_0x58, 106), DataAdr(pG->field_0x58, 111), &pos, &ang, 0);
        if (wk->bomb) {
            wk->bomb->setParent(em, 10, 0);
        }
        Em39DispWeapon(em, 2);
        EmReserveDropItem(em);
        wk->field_0x4 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->atari_info.off();
            em->setStatus(EM_STATUS_1);
            em->be_flag &= ~2;
            em->r_no[2]++;
            break;
        }
        if (em->motion.field_0xcc & 1 && wk->bomb) {
            speed.x = 0.0f;
            speed.y = 100.0f;
            speed.z = 150.0f;
            PSMTXMultVecSR(em->field_0x10, &speed, &speed);
            wk->field_0x4 = 28;
            wk->bomb->setFlashThrow(&speed, wk->field_0x4);
            wk->bomb = NULL;
        }
        if (wk->field_0x4) {
            wk->field_0x4--;
            if (wk->field_0x4 == 0) {
                em->clearStatus(EM_STATUS_5);
                em->setStatus(EM_STATUS_8);
                EmSetDropItem(em);
                em->atari_info.off();
                em->setStatus(EM_STATUS_1);
                em->be_flag &= ~2;
                em->r_no[2]++;
            }
        }
        break;
    }
    Em39SetHandModel(em, 0);
}

static void Em39RouteCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec target;
    u32 mode;

    if (em->hp <= 0) {
        return;
    }
    if (em->field_0x11d == 2 || em->field_0x11d == 3) {
        target = pPL->pos;
    } else {
        float dist = SQRTF(em->pl_dist);
        Vec pos = pPL->pos;

        target = pos;
    }
    mode = 0;
    if (pPL->pos.y > em->pos.y + 1000.0f) {
        mode = 1;
    }
    RouteCkToPos(em, &target, &wk->field_0x560, mode, NULL);
    wk->field_0x540 = Muku(&em->pos, &wk->field_0x560, em->ang.y, PI);
    wk->field_0x544 = ABSF(wk->field_0x540);
    if (em->r_no[0] == 0) {
        wk->field_0x540 = 0.0f;
        wk->field_0x544 = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    Vec pos0;
    Vec pos1;
    pos0.x = em->pos.x;
    pos0.y = em->pos.y + 1300.0f;
    pos0.z = em->pos.z;
    pos1.x = pPL->pos.x;
    pos1.y = pPL->pos.y + 1300.0f;
    pos1.z = pPL->pos.z;
    if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        wk->flag |= 1;
    }
    wk->field_0x580 = wk->field_0x560;
    wk->field_0x550 = wk->field_0x540;
    wk->pl_ang = wk->field_0x544;
    wk->field_0x558 = em->pl_dist;
    wk->field_0x590 = pPL;
    wk->flag &= ~4;
    if (wk->field_0x840) {
        mode = 0;
        if (wk->field_0x830.y > em->pos.y + 1000.0f) {
            mode = 1;
        }
        RouteCkToPos(em, &wk->field_0x830, &wk->field_0x580, mode, NULL);
        wk->field_0x550 = Muku(&em->pos, &wk->field_0x580, em->ang.y, PI);
        wk->pl_ang = ABSF(wk->field_0x550);
        wk->field_0x558 = SQ_DIST_XZ(&em->pos, &wk->field_0x830);
    }
}

static void Em39NeckMove(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    cParts* parts;
    cParts* target;
    Vec pos;
    Vec dir;
    float ang;
    float len;

    parts = em->getPartsPtr(4);
    target = pPL->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 50.0f;
    pos.z = 0.0f;
    PSMTXMultVec(target->field_0x10, &pos, &pos);
    if (wk->flag & 0x10) {
        ang = Muku(&em->pos, &pos, em->ang.y, RAD(60.0f));
        wk->neck_ang_y = wk->neck_ang_y * 0.9f + ang * 0.1f;
        PSVECSubtract(&pos, &parts->world, &dir);
        len = SQRTF(dir.x * dir.x + dir.z * dir.z);
        ang = -Vu0Atan2f(dir.y, len);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        wk->neck_ang_x = wk->neck_ang_x * 0.9f + ang * 0.1f;
    } else {
        wk->neck_ang_x *= 0.9f;
        wk->neck_ang_y *= 0.9f;
    }
    parts = em->getPartsPtr(3);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = wk->neck_ang_x;
    parts->field_0x1b0.y = wk->neck_ang_y;
    parts->field_0x1b0.z = 0.0f;
}

static void Em39WaistMove(cEm39* em)
{
    Vec ang;
}

static void Em39DispCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    cModelInfo* info;
    int col;

    if (wk->flag & 0x20) {
        if (em->field_0x160 > 0x10) {
            em->field_0x160 -= 0x10;
        } else {
            em->field_0x160 = 0;
        }
    } else {
        if (em->field_0x160 < 0xEF) {
            em->field_0x160 += 0x10;
        } else {
            em->field_0x160 = 0xFF;
        }
    }
    if (em->field_0x160 == 0) {
        em->field_0x188 = em->field_0x188 * 0.9f + 0.2f * 0.1f;
    } else {
        em->field_0x188 = 1.0f;
    }
    em->field_0x15c_b[3] = 0xF;
    info = em->model_info;
    if (info) {
        col = em->field_0x160 * 2;
        if (col >= 0x100) {
            col = 0xFF;
        }
        info->color.r = col;
        info->color.g = col;
        info->color.b = col;
    }
    if (em->field_0x160 == 0xFF) {
        em->field_0x15c_b[2] = 0;
    } else {
        em->field_0x15c_b[2] = 1;
    }
    if (wk->wep2) {
        wk->wep2->field_0x15c_b[2] = em->field_0x15c_b[2];
        wk->wep2->field_0x15c_b[3] = em->field_0x15c_b[3];
        wk->wep2->field_0x160 = em->field_0x160;
    }
    if (wk->wep3) {
        wk->wep3->field_0x15c_b[2] = em->field_0x15c_b[2];
        wk->wep3->field_0x15c_b[3] = em->field_0x15c_b[3];
        wk->wep3->field_0x160 = em->field_0x160;
    }
}

static void Em39LaserSight(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    Vec target;

    if (!(wk->flag & 0x40)) {
        return;
    }
    switch (wk->wep_type) {
    case 3:
        parts = em->getPartsPtr(10);
        pos.x = 228.0f;
        pos.y = -24.0f;
        pos.z = 29.0f;
        target.x = -50000.0f;
        target.y = 0.0f;
        target.z = 0.0f;
        break;
    case 4:
        if (wk->wep3 == NULL) {
            return;
        }
        parts = wk->wep3->getPartsPtr(0);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        target.x = 50000.0f;
        target.y = 0.0f;
        target.z = 0.0f;
        break;
    case 0:
    default:
        return;
    }
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    PSMTXMultVecSR(parts->field_0x10, &target, &target);
    PSVECAdd(&pos, &target, &target);
    GetWepTargetPos(&pos, &target, 1, 0, NULL, NULL);
    EstSet(NULL, 0xFFFFFFFF, &target, NULL, (u32)0, 0x50, 0, 0, NULL, NULL);
    static u32 color = 0x20400000;
    static u32 color2 = 0x20800000;
    if (pG->field_0x04 == 1) {
        Draw_line3d_222(target, pos, color, 1);
    } else {
        Draw_line3d_222(target, pos, color2, 1);
    }
}

static bool Em39GunShoot(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos0;
    Vec pos1;
    ATK_INFO atk;
    YARARE_INFO* yarare;
    Vec hit;
    Vec normal;
    s16 hp;

    if (wk->wep2) {
        EstSet(wk->wep2, 0xFFFFFFFF, NULL, NULL, 0x2F, 3, 0, 0, wk->wep2, NULL);
    }
    pos0.x = 228.0f;
    pos0.y = -24.0f;
    pos0.z = 29.0f;
    pos1.x = -50000.0f;
    pos1.y = fRand1_1() * 1000.0f;
    pos1.z = fRand1_1() * 1000.0f;
    atk = Em39_atk[0];
    parts = em->getPartsPtr(10);
    PSMTXMultVec(parts->field_0x10, &pos0, &pos0);
    PSMTXMultVecSR(parts->field_0x10, &pos1, &pos1);
    PSVECAdd(&pos0, &pos1, &pos1);
    hp = em->hp;
    em->hp = 0;
    PlWepHitCheck2(NULL, &pos0, &pos1, 0x1B, 3, 6000.0f);
    em->hp = hp;
    SndCall(8, 0xC, &em->pos, em->id, 0, em);
    yarare = EmAtkLineHitCk(&pos0, &pos1, &hit, &normal, NULL);
    if (yarare == NULL) {
        Vec ofs;
        Vec ang;
        float len;
        Vec dir;

        len = SQRTF(normal.x * normal.x + normal.z * normal.z);
        ang.x = -Vu0Atan2f(normal.y, len);
        ang.y = Vu0Atan2f(normal.x, normal.z);
        ang.z = 0.0f;
        PSVECScale(&normal, &ofs, 30.0f);
        PSVECAdd(&hit, &ofs, &hit);
        EstSet(NULL, 0xFFFFFFFF, &hit, &ang, 0x2F, 4, 0, 0, NULL, NULL);
        PSVECSubtract(&hit, &pos0, &dir);
        EspSetGatling(pos0, dir);
        SndCall(6, 10, &hit, 0, 0, NULL);
    }
    if (yarare) {
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        SndCall(6, 0x15, &pPL->pos, 0, 0, pPL);
        QuakeExec(0, 0, 5, 22.0f, 2);
        EmPlBloodSet2(em, &pos0, 1, 0x2F, 0x2C);
        EmAtkSetDamagePL(yarare, &atk, &pos0, &pos1);
        wk->field_0xa82 = 1;
        return true;
    }
    return false;
}

static void Em39ActCatch(cEm* e)
{
    cEm39* em = (cEm39*)e;
    EM39_WORK* wk = &em->wk;

    wk->field_0xa83 = 1;
    GameAddPoint(LVADD_9);
}

static void Em39PlDamage_01(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0: {
        void* mot;
        void* mot2;
        u32 flag = pl->r_no[3] ? 0x41 : 1;
        switch ((u8)(Rnd() % 5)) {
        case 0:
        default:
            mot = (void*)DataAdr(pG->field_0x58, 72);
            mot2 = NULL;
            break;
        case 1:
            mot = (void*)DataAdr(pG->field_0x58, 73);
            mot2 = NULL;
            break;
        case 2:
            mot = (void*)DataAdr(pG->field_0x58, 74);
            mot2 = (void*)DataAdr(pG->field_0x58, 100);
            break;
        case 3:
            mot = (void*)DataAdr(pG->field_0x58, 75);
            mot2 = (void*)DataAdr(pG->field_0x58, 101);
            break;
        case 4:
            mot = EmMotion(pl, 271);
            mot2 = EmMotion(pl, 272);
            break;
        }
        MotionSetCore(pl, &pl->motion, mot, mot2, 3, flag, 0);
        pl->dmg_info.time = 0;
        PlSetDamageSe(0);
        pl->r_no[2]++;
    }
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em39PlDamage_02(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0: {
        u32 flag = pl->r_no[3] ? 0x41 : 1;
        if (pG->field_0x7eea == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 302), EmMotion(pl, 303), 3, flag, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 271), EmMotion(pl, 272), 3, flag, 0);
        }
        pl->dmg_info.time = 10;
        PlSetDamageSe(0);
        pl->r_no[2]++;
    }
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em39CartridgeSet(cEm39* em)
{
    cParts* parts = em->getPartsPtr(10);
    Vec pos;
    Vec ang;
    Vec speed;
    cObj* obj;

    pos.x = -90.74f;
    pos.y = -17.97f;
    pos.z = 100.98f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    speed.x = 3.0f;
    speed.y = 60.0f;
    speed.z = 60.0f;
    speed.x += fRand1_1() * 15.0f;
    speed.y += fRand1_1() * 15.0f;
    speed.z += fRand1_1() * 15.0f;
    PSMTXMultVecSR(parts->field_0x10, &speed, &speed);
    obj = SetObj10(DataAdr(em->field_0x480, 45), DataAdr(em->field_0x480, 46), &pos, &ang, &speed, 10.0f, 50.0f, 30, 2);
    if (obj) {
        Obj10SetEst(obj, 0, 0, 0, 0, 0, 0, 0x13, 0, 0);
        obj->field_0x11d = 0x63;
    }
}

static bool Em39AimedCk(cEm39* em)
{
    cEm* target;
    float ang;
    Mtx mat;
    Vec pos;

    if (pG->rank < 2) {
        return false;
    }
    if (pPL->r_no[0] != 0) {
        return false;
    }
    if (pPL->r_no[1] != 6) {
        return false;
    }
    if (pG->field_0x7ee2 == 0x10) {
        return false;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return false;
    }
    target = pPL->field_0x958->field_0x34->field_0x430;
    if (target && target == em) {
        return true;
    }
    if (em->pl_dist > 144000000.0f) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return false;
    }
    PSMTXInverse(pPL->getPartsPtr(10)->field_0x10, mat);
    PSMTXMultVec(mat, &em->getPartsPtr(0)->world, &pos);
    if (pos.x > 0.0f) {
        return false;
    }
    if (pos.z > 800.0f) {
        return false;
    }
    if (pos.z < -800.0f) {
        return false;
    }
    if (pos.y > 800.0f) {
        return false;
    }
    if (pos.y < -800.0f) {
        return false;
    }
    return true;
}

static bool Em39AimedCk2(cEm39* em)
{
    cParts* parts;
    Mtx mat;
    Vec pos;

    if (pG->rank < 2) {
        return false;
    }
    if (pG->field_0x7ee2 == 0x10) {
        return false;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return false;
    }
    PSMTXInverse(pPL->getPartsPtr(10)->field_0x10, mat);
    parts = em->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 150.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    PSMTXMultVec(mat, &pos, &pos);
    if (pos.x > 0.0f) {
        return false;
    }
    if (pos.z > 150.0f) {
        return false;
    }
    if (pos.z < -150.0f) {
        return false;
    }
    if (pos.y > 150.0f) {
        return false;
    }
    if (pos.y < -150.0f) {
        return false;
    }
    return true;
}

static bool Em39PartsHitCk(cEm39* em, u32 no, int parts)
{
    cParts* p = em->getPartsPtr(parts);

    return Em39AtkHitCk(em, no, &p->world, &p->field_0xa0);
}

static bool Em39AtkHitCk(cEm39* em, u32 no, Vec* pos, Vec* old)
{
    EM39_WORK* wk = &em->wk;
    int hit;
    float ang;

    if (wk->field_0xa82) {
        return false;
    }
    hit = EmAtkHitCk(&Em39_atk[no], pos, old, 0);
    if (hit) {
        if (hit & 1) {
            switch (no) {
            case 2:
                EmPlBloodSet2(em, pos, 1, 0x2F, 0x2C);
                SndCall(8, 0x3D, &pPL->pos, em->id, 0, pPL);
                break;
            case 5:
                EmPlBloodSet2(em, pos, 1, 0x2F, 0x3A);
                SndCall(8, 0x3D, &pPL->pos, em->id, 0, pPL);
                if (pG->pl_life <= 0) {
                    pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                    PlSetDamage(8, 0, 0);
                    break;
                }
                PlSetFace(1);
                SetPlDamage(em, Em39PlDamage_02);
                ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                ang = ABSF(ang);
                if (ang < RAD(90.0f)) {
                    pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 0;
                } else {
                    pPL->ang.y += Muku(&em->pos, &pPL->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 1;
                }
                break;
            case 7:
                EmPlBloodSet2(em, pos, 1, 0x2F, 0x3A);
                SndCall(8, 0x3D, &pPL->pos, em->id, 0, pPL);
                if (pG->field_0x7eea == 2) {
                    pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                    PlSetDamage(8, 0, 0);
                    break;
                }
                PlSetFace(1);
                SetPlDamage(em, Em39PlDamage_00);
                break;
            case 8:
                EmPlBloodSet2(em, pos, 1, 0x2F, 0x3A);
                SndCall(8, 0x38, &pPL->pos, em->id, 0, pPL);
                if (pG->pl_life <= 0) {
                    pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                    PlSetDamage(8, 0, 0);
                    break;
                }
                PlSetFace(1);
                SetPlDamage(em, Em39PlDamage_02);
                ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                ang = ABSF(ang);
                if (ang < RAD(90.0f)) {
                    pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 0;
                } else {
                    pPL->ang.y += Muku(&em->pos, &pPL->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 1;
                }
                break;
            case 9:
                EmPlBloodSet2(em, pos, 1, 0x2F, 0x3A);
                SndCall(8, 0x38, &pPL->pos, em->id, 0, pPL);
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                PlSetDamage(8, 0, 0);
                break;
            case 10:
                EmPlBloodSet2(em, pos, 1, 0x2F, 0x3A);
                SndCall(8, 0x38, &pPL->pos, em->id, 0, pPL);
                break;
            }
            wk->field_0xa82 = 1;
        }
        if (hit & 2) {
            EmSubBloodSet(em, pos, 1, 0xFF, 0xFF);
            wk->field_0xa82 = 1;
        }
        QuakeExec(0, 0, 5, 22.0f, 2);
        if (!(em->field_0x11d == 2 || em->field_0x11d == 3)) {
            ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
            ang = ABSF(ang);
            if (!(ang < RAD(135.0f))) {
                if (Rnd() % 10 >= 5) {
                    Em39SetVoiceWait(em, 60, 0x21);
                } else {
                    Em39SetVoiceWait(em, 60, 0x22);
                }
            }
        }
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        return true;
    }
    return false;
}

static void Em39PlPosCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos0 = { -8462.0f, -3150.0f, -7937.0f };
    Vec pos1 = { 7111.0f, -3150.0f, -8987.0f };
    float dis;

    dis = SQ_DIST(&pPL->pos, &pos0);
    if (dis < 4000000.0f) {
        wk->flag |= 0x20000;
    }
    dis = SQ_DIST(&pPL->pos, &pos1);
    if (dis < 4000000.0f) {
        wk->flag |= 0x20000;
    }
}

static bool Em39JumpCk(cEm39* em, u32 flag)
{
    EM39_WORK* wk = &em->wk;
    Vec corner = { 8941.0f, 2050.0f, -9080.0f };

    if (em->field_0x11d == 2 || em->field_0x11d == 3) {
        return false;
    }
    if ((pG->field_0x8240[0] & 3) == (em->list_no & 3)) {
        if (SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) < em->pos.y - 350.0f) {
            Vec pos = em->pos;
            pos.z += 100.0f;
            pos.x += 100.0f;
            if (SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0) < em->pos.y - 350.0f) {
                wk->field_0x820 = em->ang.y;
                em->r_no[0] = 1;
                em->r_no[1] = 0x13;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
    }
    if (SQ_DIST_XZ(&em->pos, &corner) < 4000000.0f) {
        return false;
    }
    Vec pos0;
    Vec pos1;
    Vec nrm;
    if (flag == 0) {
        if (wk->field_0xa60 % 10 != 5) {
            return false;
        }
        float ang = Muku2(em->ang.y, GetXZAngle(&em->pos, &wk->field_0x580), PI);
        ang = ABSF(ang);
        if (ang > RAD(15.0f)) {
            return false;
        }
    }
    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 500.0f;
    pos1.z = 1000.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, &nrm, 0, 0) & 0x142810) {
        wk->field_0x820 = Vu0Atan2f(-nrm.x, -nrm.z);
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 500.0f;
    pos1.z = -1000.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, &nrm, 0, 0) & 0x142810) {
        wk->field_0x820 = Vu0Atan2f(nrm.x, nrm.z);
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    }
    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 1000.0f;
    pos1.y = 500.0f;
    pos1.z = 0.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, &nrm, 0, 0) & 0x142810) {
        wk->field_0x820 = Vu0Atan2f(-nrm.x, -nrm.z);
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = -1000.0f;
    pos1.y = 500.0f;
    pos1.z = 0.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, &nrm, 0, 0) & 0x142810) {
        wk->field_0x820 = Vu0Atan2f(-nrm.x, -nrm.z);
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static bool Em39LadderCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Mtx mat;
    Vec top;
    Vec pos;
    s8 num;
    float ang;
    float dir;

    if (Em39DropCk(em)) {
        return true;
    }
    if (wk->field_0x580.y - em->pos.y < 1000.0f) {
        return false;
    }
    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObj* obj = ObjMgr.fastAt(i);
        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != cObjMgr::ID_LADDER) {
            continue;
        }
        if (SQ_DIST(&em->old_pos, &obj->pos) > 4000000.0f) {
            continue;
        }
        PSMTXRotRad(mat, 'y', obj->ang.y);
        TransMatrix(mat, obj->pos);
        top.x = 0.0f;
        top.y = 3200.0f;
        top.z = -2000.0f;
        PSMTXMultVec(mat, &top, &top);
        dir = Muku(&em->pos, &top, em->ang.y, PI);
        dir = ABSF(dir);
        if (dir > RAD(60.0f)) {
            continue;
        }
        wk->field_0x820 = GetXZAngle(&em->pos, &top);
        wk->field_0x810 = top;
        em->r_no[0] = 1;
        em->r_no[1] = 0x14;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    if (!SceAtSearchLadder(em, pos, ang, num)) {
        return false;
    }
    if (SQ_DIST(&em->pos, &pos) > 1000000.0f) {
        return false;
    }
    dir = Muku2(em->ang.y, ang, PI);
    dir = ABSF(dir);
    if (dir > RAD(90.0f)) {
        return false;
    }
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, pos);
    top.x = 0.0f;
    top.y = num * 1000.0f;
    top.z = 2000.0f;
    PSMTXMultVec(mat, &top, &top);
    wk->field_0x820 = GetXZAngle(&em->pos, &top);
    wk->field_0x810 = top;
    em->r_no[0] = 1;
    em->r_no[1] = 0x15;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em39DropCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;
    float dir;

    if (pG->emi == NULL) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        if (p->field_0x16 != 0) {
            continue;
        }
        if (SQ_DIST(&em->pos, &p->pos) > 1000000.0f) {
            continue;
        }
        for (u32 j = 0; j < pG->emi->num; j++) {
            EMI_POINT* q = &pG->emi->point[j];
            if (q->type != 17) {
                continue;
            }
            if (q->kind != 0) {
                continue;
            }
            if (q->field_0x16 != 1) {
                continue;
            }
            if (p->field_0x17 != q->field_0x17) {
                continue;
            }
            dir = Muku(&em->pos, &q->pos, em->ang.y, PI);
            dir = ABSF(dir);
            if (dir > RAD(15.0f)) {
                continue;
            }
            ang = GetXZAngle(&em->pos, &wk->field_0x580);
            dir = Muku2(ang, GetXZAngle(&em->pos, &q->pos), PI);
            dir = ABSF(dir);
            if (dir > RAD(15.0f)) {
                continue;
            }
            wk->field_0x820 = GetXZAngle(&em->pos, &q->pos);
            wk->field_0x810 = q->pos;
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

static bool Em39JumpPointCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 1) {
            continue;
        }
        if (p->field_0x16 != 0) {
            continue;
        }
        if (SQ_DIST(&em->pos, &p->pos) > 1000000.0f) {
            continue;
        }
        for (u32 j = 0; j < pG->emi->num; j++) {
            EMI_POINT* q = &pG->emi->point[j];
            if (q->type != 17) {
                continue;
            }
            if (q->kind != 1) {
                continue;
            }
            if (q->field_0x16 != 1) {
                continue;
            }
            if (p->field_0x17 != q->field_0x17) {
                continue;
            }
            wk->field_0x820 = GetXZAngle(&em->pos, &q->pos);
            wk->field_0x810 = q->pos;
            em->r_no[0] = 1;
            em->r_no[1] = 0x16;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

static void Em39BloodSet(cEm39* em)
{
    int near;

    if (em->dmg_info.kind == 25) {
        return;
    }
    if (em->dmg_info.kind == 31) {
        return;
    }
    if (em->dmg_info.kind == 32) {
        return;
    }
    near = 0;
    if (em->dmg_info.yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    switch (em->dmg_info.kind) {
    case 0:
        break;
    case 11:
    case 12:
    case 27:
    case 29:
    case 39:
        EmDmBloodSet2(em, 0x2F, 1, 0, 0, 0);
        break;
    case 7:
    case 8:
    case 33:
        if (near) {
            EmDmBloodSet2(em, 0x2F, 2, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x2F, 0, 0, 0, 0);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 14:
    case 16:
    case 17:
    case 38:
    case 43:
        EmDmBloodSet2(em, 0x2F, 0, 0, 0, 0);
        break;
    case 5:
    case 6:
    case 9:
    case 10:
    case 13:
    case 15:
    case 18:
    case 19:
    case 21:
    case 40:
    case 41:
    case 44:
    case 45:
        EmDmBloodSet2(em, 0x2F, 2, 0, 0, 0);
        break;
    }
}

static void Em39AimMotionSet(cEm39* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM39_WORK* wk = &em->wk;
    float rate = fabsf(wk->field_0x84c);
    void* mot;
    void* seq;
    MOTION_INFO* info;

    MotionSetCore(em, &em->motion, mot0, mot3, wk->field_0x850, flag, wk->field_0x854);
    if (wk->field_0x84c < 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->field_0x850, flag, wk->field_0x854);
    em->field_0x310 = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->field_0x850) {
        wk->field_0x850--;
    }
    wk->field_0x854++;
    if (wk->field_0x854 >= em->motion.field_0xdc) {
        wk->field_0x854 = 0;
    }
}

static int Em39WarpCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pl_pos;
    Vec target;

    if (pG->emi == NULL) {
        return 0;
    }
    if (pPL->pos.y < -1000.0f) {
        return 0;
    }
    if (pPL->pos.x > 20000.0f) {
        return 0;
    }
    pl_pos = pPL->pos;
    pl_pos.y += 1500.0f;
    GetPlPos(&target, 20.0f, NULL);
    int first = 1;
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 14) {
            continue;
        }
        if (wk->field_0xa8c == i) {
            continue;
        }
        if (wk->field_0xa8c != 0xFFFFFFFF && first) {
            EMI_POINT* old = &pG->emi->point[wk->field_0xa8c];
            if (old->kind == p->kind && old->field_0x17 == p->field_0x17) {
                continue;
            }
        }
        switch (p->kind) {
        case 0:
            if (p->field_0x16 != 0) {
                break;
            }
            if (!Em39PointCk_03(em, p->kind, 1, p->field_0x17)) {
                break;
            }
            wk->field_0x7f8 = 0;
            wk->point = p;
            em->dmg_info.time = 2;
            em->atari_info.off();
            em->setPos(p->pos);
            em->pos = p->pos;
            em->old_pos = em->pos;
            em->ang.y = GetXZAngle(&em->pos, &pPL->pos);
            wk->field_0x7e0 = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            wk->field_0xa8c = i;
            wk->field_0x7de = 0;
            wk->flag |= 0x800;
            wk->flag &= ~0x2000;
            return 1;
        case 1: {
            if (p->field_0x16 != 0) {
                break;
            }
            if (!Em39PointCk_03(em, p->kind, 1, p->field_0x17)) {
                break;
            }
            if (ABSF(Muku(&pPL->pos, &p->pos, pPL->ang.y, PI)) > RAD(45.0f)) {
                break;
            }
            int found = 0;
            for (u32 j = i + 1; j < pG->emi->num; j++) {
                EMI_POINT* q = &pG->emi->point[j];
                if (q->type != 14) {
                    continue;
                }
                if (q->kind != p->kind) {
                    continue;
                }
                if (q->field_0x16 != p->field_0x16) {
                    continue;
                }
                if (q->field_0x17 != p->field_0x17) {
                    continue;
                }
                found = 1;
                break;
            }
            if (found && Rnd() % 10 >= 4) {
                first = 0;
                wk->field_0xa8c = i;
                break;
            }
            wk->field_0x7f8 = 0;
            wk->point = p;
            em->dmg_info.time = 2;
            em->atari_info.off();
            em->setPos(p->pos);
            em->pos = p->pos;
            em->old_pos = em->pos;
            em->ang.y = p->ang + PI;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            wk->field_0x7e0 = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            wk->field_0xa8c = i;
            wk->flag |= 0x800;
            wk->flag &= ~0x2000;
            wk->field_0x7de = 0;
            return 1;
        }
        case 2:
            if (p->field_0x16 != 0) {
                break;
            }
            if (!Em39PointCk_03(em, p->kind, 1, p->field_0x17)) {
                break;
            }
            wk->field_0x7f8 = 0;
            wk->point = NULL;
            em->dmg_info.time = 2;
            em->atari_info.off();
            em->setPos(p->pos);
            em->pos = p->pos;
            em->old_pos = em->pos;
            em->ang.y = p->ang;
            wk->field_0x7e0 = 0;
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->field_0xa8c = i;
            wk->flag |= 0x800;
            wk->flag &= ~0x2000;
            wk->field_0x7de = 0;
            return 1;
        }
    }
    return 0;
}

static bool Em39PointCk_00(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->point == NULL) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 14) {
            continue;
        }
        if (p->kind != wk->point->kind) {
            continue;
        }
        if (p->field_0x16 != 2) {
            continue;
        }
        if (p->field_0x17 != wk->point->field_0x17) {
            continue;
        }
        if (SQ_DIST_XZ(&pPL->pos, &p->pos) > 4000000.0f) {
            continue;
        }
        wk->flag |= 0x2000;
        return true;
    }
    return false;
}

static bool Em39PointCk_01(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    EMI_POINT* p;
    u32 i;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->point == NULL) {
        return false;
    }
    for (i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 14) {
            continue;
        }
        if (p->kind != wk->point->kind) {
            continue;
        }
        if (p->field_0x16 != 3) {
            continue;
        }
        if (p->field_0x17 != wk->point->field_0x17) {
            continue;
        }
        wk->field_0x840 = 1;
        wk->field_0x830 = p->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0xA;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        for (i = 0; i < pG->emi->num; i++) {
            p = &pG->emi->point[i];
            if (p->type != 14) {
                continue;
            }
            if (p->kind != wk->point->kind) {
                continue;
            }
            if (p->field_0x17 != wk->point->field_0x17) {
                continue;
            }
            p->type = 0;
        }
        wk->point = NULL;
        return true;
    }
    return false;
}

static bool Em39PointCk_02(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 14) {
            continue;
        }
        if (p == wk->point) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        if (p->field_0x16 != 0) {
            continue;
        }
        if (wk->point->kind != 0) {
            continue;
        }
        if (p->field_0x17 != wk->point->field_0x17) {
            continue;
        }
        if (Rnd() % 10 < 5) {
            continue;
        }
        wk->point = p;
        return true;
    }
    return false;
}

static bool Em39PointCk_03(cEm39* em, u8 kind, u8 no0, u8 no1)
{
    if (pG->emi == NULL) {
        return false;
    }
    for (u32 i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 14) {
            continue;
        }
        if (p->kind != kind) {
            continue;
        }
        if (p->field_0x16 != no0) {
            continue;
        }
        if (p->field_0x17 != no1) {
            continue;
        }
        if (SQ_DIST(&pPL->pos, &p->pos) > 4000000.0f) {
            continue;
        }
        return true;
    }
    return false;
}

static void Em39DispWeapon(cEm39* em, u32 type)
{
    EM39_WORK* wk = &em->wk;

    wk->wep_type = type;
    if (wk->wep2) {
        wk->wep2->setTransMode(0);
    }
    if (wk->wep) {
        wk->wep->setTransMode(0);
    }
    if (wk->wep3) {
        wk->wep3->setTransMode(0);
    }
    if (wk->field_0x7cc) {
        wk->field_0x7cc->be_flag |= 8;
    }
    switch (type) {
    case 0:
        break;
    case 1:
        if (wk->wep) {
            wk->wep->setTransMode(1);
        }
        if (wk->field_0x7cc) {
            wk->field_0x7cc->be_flag &= ~8;
        }
        break;
    case 2:
        break;
    case 3:
        if (wk->wep2) {
            wk->wep2->setTransMode(1);
        }
        break;
    case 4:
        if (wk->wep3) {
            wk->wep3->setTransMode(1);
        }
        break;
    }
}

static bool Em39CatchCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Mtx inv;
    Vec pos;
    Vec pos0;
    Vec pos1;
    Mtx mat;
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
    if (!(em->motion.field_0xcc & 2)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    PSMTXInverse(em->field_0x10, inv);
    PSMTXMultVec(inv, &pPL->pos, &pos);
    if (pos.x < -800.0f) {
        return false;
    }
    if (pos.x > 800.0f) {
        return false;
    }
    if (pos.y < -500.0f) {
        return false;
    }
    if (pos.y > 500.0f) {
        return false;
    }
    if (pos.z < 0.0f) {
        return false;
    }
    if (pos.z > 1700.0f) {
        return false;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 500.0f;
    pos1.y += 500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    pPL->dmg_info.set(0, 2);
    em->dmg_info.set(0, 2);
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
    return true;
}

static bool Em39CatchCk2(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Mtx inv;
    Vec pos;
    Vec pos0;
    Vec pos1;
    Mtx mat;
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
    if (!(em->motion.field_0xcc & 2)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    PSMTXInverse(em->field_0x10, inv);
    PSMTXMultVec(inv, &pPL->pos, &pos);
    if (pos.x < -800.0f) {
        return false;
    }
    if (pos.x > 800.0f) {
        return false;
    }
    if (pos.y < -500.0f) {
        return false;
    }
    if (pos.y > 500.0f) {
        return false;
    }
    if (pos.z < 0.0f) {
        return false;
    }
    if (pos.z > 1700.0f) {
        return false;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 500.0f;
    pos1.y += 500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    pPL->dmg_info.set(0, 2);
    em->dmg_info.set(0, 2);
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
    return true;
}

static void Em39ArrowSet(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    if (wk->wep3 && wk->wep4 == NULL) {
        wk->wep3->getPartsPtr(4);
        pos.x = -850.0f;
        pos.y = 5.0f;
        pos.z = 24.0f;
        ang.x = 0.0f;
        ang.y = -PI / 2.0f;
        ang.z = 0.0f;
        wk->wep4 = SetWeapon(DataAdr(em->field_0x480, 55), DataAdr(em->field_0x480, 56), &pos, &ang, 0);
        if (wk->wep4) {
            wk->wep4->setParent(em, 10, 0);
            Em39ArrowEffSet(em, 0);
            SndCall(8, 0x10, &em->pos, em->id, 0, em);
        }
    }
}

static void Em39ArrowShoot(cEm39* em, Vec* pos, u32 type)
{
    EM39_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;
    Vec start;
    Vec end;
    Vec dir;

    if (wk->wep3 == NULL) {
        return;
    }
    if (wk->wep4 == NULL) {
        return;
    }
    Em39ArrowEffSet(em, 0);
    wk->wep4->setTransMode(1);
    parts = wk->wep3->getPartsPtr(4);
    start.x = 500.0f;
    start.y = 0.0f;
    start.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &start, &start);
    TransMatrix(wk->wep4->field_0x10, start);
    switch (type) {
    case 0:
    default:
        end = *pos;
        PSVECSubtract(&start, &end, &dir);
        dir.y = 0.0f;
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.z = 1.0f;
        }
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            PSVECNormalize(&dir, &dir);
        }
        PSVECScale(&dir, &dir, 1500.0f);
        break;
    case 1:
        end = *pos;
        PSVECSubtract(&start, &end, &dir);
        dir.y = 0.0f;
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.z = 1.0f;
        }
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            PSVECNormalize(&dir, &dir);
        }
        PSMTXRotRad(mat, 'y', RAD(90.0f));
        PSMTXMultVecSR(mat, &dir, &dir);
        PSVECScale(&dir, &dir, 1000.0f);
        break;
    case 2:
        end = *pos;
        PSVECSubtract(&start, &end, &dir);
        dir.y = 0.0f;
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.z = 1.0f;
        }
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            PSVECNormalize(&dir, &dir);
        }
        PSMTXRotRad(mat, 'y', RAD(-90.0f));
        PSMTXMultVecSR(mat, &dir, &dir);
        PSVECScale(&dir, &dir, 1000.0f);
        break;
    }
    PSVECAdd(&end, &dir, &end);
    PSVECSubtract(&end, &start, &dir);
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
        dir.z = 1.0f;
    }
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
        dir.x = dir.y = dir.z = 0.0f;
    } else {
        PSVECNormalize(&dir, &dir);
    }
    PSVECScale(&dir, &dir, 1500.0f);
    dir.x += fRand1_1() * 10.0f;
    dir.y += fRand1_1() * 10.0f;
    dir.z += fRand1_1() * 10.0f;
    wk->wep4->be_flag |= 0x4000;
    wk->wep4->setShotArrow(&dir, &Em39_atk[1]);
    wk->wep4->setSeHitWall(8, 0x13, em->id);
    wk->wep4 = NULL;
}

static void Em39ArrowEffSet(cEm39* em, u32 type)
{
    EM39_WORK* wk = &em->wk;
    cParts* parts;

    if (wk->wep3) {
        parts = wk->wep3->getPartsPtr(4);
        if (type) {
            parts->sca.x = 1.0f;
            parts->sca.y = 1.0f;
            parts->sca.z = 1.0f;
            if (wk->wep4) {
                wk->wep4->setTransMode(0);
            }
            EstSet(wk->wep3, 0xFFFFFFFF, NULL, NULL, 0x2F, 9, 0, wk->field_0xa93, em, NULL);
        } else {
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
            if (wk->wep4) {
                wk->wep4->setTransMode(1);
            }
            EffectEspDelete(0, wk->field_0xa93, em, NULL);
            EffectEspgenDelete(0, wk->field_0xa93, em);
            EffectEfmDelete(0, wk->field_0xa93, em);
        }
    }
}

static bool Em39DoorCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    EM_DOOR_WORK* dw;
    Vec pos;
    float ang;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmDoor* door = (cEmDoor*)EmMgr.fastAt(i);
        if (!door->isAlive()) {
            continue;
        }
        if (door->id != 0x51) {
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
        if (!(em->field_0x11d == 2 || em->field_0x11d == 3) && door->field_0x11d == 0) {
            wk->field_0x848 = door;
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
        door->setOpen(&em->pos, 0, 0, 0);
        return false;
    }
    return false;
}

static void Em39ArmMove(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    void* mot;
    int frame;
    bool se = false;

    if (!(em->field_0x11d == 2 || em->field_0x11d == 3)) {
        return;
    }
    wk->field_0x970.field_0xd8 = 1.0f;
    wk->field_0x970.state |= 0x10000000;
    switch (wk->field_0xa87) {
    case 0:
        switch (wk->field_0xa88) {
        case 0:
        default:
            mot = EmMotion(em, 256);
            break;
        case 1:
            mot = EmMotion(em, 260);
            se = true;
            break;
        case 2:
            mot = EmMotion(em, 262);
            se = true;
            break;
        }
        MotionSetCore(em, &wk->field_0x970, mot, NULL, 0, 4, 0);
        wk->field_0xa88 = 0;
        wk->field_0xa87++;
    case 1:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        if (MotionSequenceCtrl(&wk->field_0x970)) {
            wk->field_0xa87++;
        }
        break;
    case 2:
        MotionSetCore(em, &wk->field_0x970, EmMotion(em, 256), NULL, 0, 4, 0);
        wk->field_0xa87++;
    case 3:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        MotionSequenceCtrl(&wk->field_0x970);
        break;
    case 4:
        switch (wk->field_0xa88) {
        case 0:
        default:
            mot = EmMotion(em, 259);
            se = true;
            break;
        case 1:
            mot = EmMotion(em, 257);
            break;
        case 2:
            mot = EmMotion(em, 264);
            se = true;
            break;
        }
        MotionSetCore(em, &wk->field_0x970, mot, NULL, 0, 4, 0);
        wk->field_0xa88 = 1;
        wk->field_0xa87++;
    case 5:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        if (MotionSequenceCtrl(&wk->field_0x970)) {
            wk->field_0xa87++;
        }
        break;
    case 6:
        MotionSetCore(em, &wk->field_0x970, EmMotion(em, 257), NULL, 0, 4, 0);
        wk->field_0xa87++;
    case 7:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        MotionSequenceCtrl(&wk->field_0x970);
        break;
    case 8:
        switch (wk->field_0xa88) {
        case 0:
        default:
            mot = EmMotion(em, 261);
            se = true;
            break;
        case 1:
            mot = EmMotion(em, 263);
            se = true;
            break;
        case 2:
            mot = EmMotion(em, 258);
            break;
        }
        MotionSetCore(em, &wk->field_0x970, mot, NULL, 0, 4, 0);
        wk->field_0xa88 = 2;
        wk->field_0xa87++;
    case 9:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        if (MotionSequenceCtrl(&wk->field_0x970)) {
            wk->field_0xa87++;
        }
        break;
    case 10:
        MotionSetCore(em, &wk->field_0x970, EmMotion(em, 258), NULL, 0, 4, 0);
        wk->field_0xa87++;
    case 11:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        MotionSequenceCtrl(&wk->field_0x970);
        break;
    case 12:
        wk->field_0x970.field_0xd8 = 1.0f;
        wk->field_0x970.state |= 0x10000000;
        MotionSetCore(em, &wk->field_0x970, EmMotion(em, 265), NULL, 0, 1, 0);
        wk->field_0xa88 = 1;
        se = true;
        wk->field_0xa87++;
    case 13:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        MotionSequenceCtrl(&wk->field_0x970);
        break;
    case 14:
        wk->field_0x970.field_0xd8 = 1.0f;
        wk->field_0x970.state |= 0x10000000;
        MotionSetCore(em, &wk->field_0x970, EmMotion(em, 266), NULL, 0, 1, 0);
        wk->field_0xa88 = 1;
        se = true;
        wk->field_0xa87++;
    case 15:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        MotionSequenceCtrl(&wk->field_0x970);
        break;
    case 16:
        wk->field_0x970.field_0xd8 = 1.0f;
        wk->field_0x970.state |= 0x10000000;
        MotionSetCore(em, &wk->field_0x970, EmMotion(em, 267), NULL, 0, 1, 0);
        wk->field_0xa88 = 0;
        wk->field_0xa87++;
    case 17:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        MotionSequenceCtrl(&wk->field_0x970);
        break;
    case 18:
        frame = (*(u16*)EmMotion(em, 267) & 0x3FFF) - 1;
        wk->field_0x970.field_0xd8 = 1.0f;
        wk->field_0x970.state |= 0x10000000;
        MotionSetCore(em, &wk->field_0x970, EmMotion(em, 267), NULL, 0, 0, frame);
        wk->field_0xa88 = 0;
        wk->field_0xa87++;
    case 19:
        MotionMoveCore(em, &wk->field_0x970, NULL);
        MotionSequenceCtrl(&wk->field_0x970);
        break;
    }
    if (se) {
        SndCall(8, 0x53, &em->getPartsPtr(14)->world, em->id, 0, em);
    }
}

static bool Em39WallAngCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    Vec hit;
    Vec nrm;
    Mtx mtx;
    Vec ofs;
    Vec p0;
    Vec p1;
    float ang;
    u32 flag;

    if (wk->field_0xa60 % 10 != 6) {
        return false;
    }
    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 500.0f;
    pos1.z = 800.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (!(SatMgr.hitCheck(pos0, pos1, &hit, &nrm, 0, 0) & 0x20)) {
        return false;
    }
    ang = Vu0Atan2f(-nrm.x, -nrm.z);
    wk->field_0x820 = ang;
    wk->field_0x810 = em->pos;
    PSMTXRotRad(mtx, 'y', ang);
    TransMatrix(mtx, em->pos);
    flag = 0;
    p0.x = 300.0f;
    p0.y = 1200.0f;
    p0.z = 0.0f;
    p1.x = 300.0f;
    p1.y = 1200.0f;
    p1.z = 800.0f;
    PSMTXMultVec(mtx, &p0, &p0);
    PSMTXMultVec(mtx, &p1, &p1);
    if (SatMgr.hitCheck(p0, p1, NULL, NULL, 0, 0x20)) {
        flag |= 1;
    }
    p0.x = -300.0f;
    p0.y = 1200.0f;
    p0.z = 0.0f;
    p1.x = -300.0f;
    p1.y = 1200.0f;
    p1.z = 800.0f;
    PSMTXMultVec(mtx, &p0, &p0);
    PSMTXMultVec(mtx, &p1, &p1);
    if (SatMgr.hitCheck(p0, p1, NULL, NULL, 0, 0x20)) {
        flag |= 2;
    }
    if (flag == 3) {
        return false;
    }
    if (flag & 1) {
        ofs.x = -300.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        PSMTXMultVec(mtx, &ofs, &wk->field_0x810);
    }
    if (flag & 2) {
        ofs.x = 300.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        PSMTXMultVec(mtx, &ofs, &wk->field_0x810);
    }
    return true;
}

static bool Em39WallCk(cEm39* em)
{
    if (Em39WallAngCk(em)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x17;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static int Em39GetDamage(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near = 0;
    int damage;

    if (yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (yarare->field_0x2e == 5) {
        damage *= 2;
        wk->field_0x7f8 += 200;
    }
    if (em->dmg_info.kind == 0x2E && (em->field_0x11d == 2 || em->field_0x11d == 3)) {
        damage = 9999;
    }
    return damage;
}

static bool Em39NextAct(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    float height;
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
    if (!(wk->flag & 1)) {
        return false;
    }
    if (wk->field_0x7e0) {
        return false;
    }
    height = em->pos.y - pPL->pos.y;
    height = ABSF(height);
    ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    ang = ABSF(ang);
    if (em->field_0x11d == 2 || em->field_0x11d == 3) {
        if (pG->rank >= 2 && wk->field_0x7e8 == 0 && wk->flag & 1 && em->pl_dist > 36000000.0f && em->pl_dist < 100000000.0f &&
            wk->field_0x544 < RAD(30.0f) && ang < RAD(30.0f)) {
            pos0 = pPL->pos;
            pos1 = em->pos;
            pos0.y += 500.0f;
            pos1.y += 500.0f;
            if (!SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
        if (wk->field_0x7e4 == 0 && em->pl_dist < 20250000.0f && em->pl_dist > 12250000.0f && wk->field_0x544 < RAD(90.0f)) {
            if (Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x29;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x2A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return true;
        }
        if (em->pl_dist < 4840000.0f && wk->field_0x544 < RAD(90.0f) && height < 1500.0f) {
            u32 rnd = (u8)(Rnd() % 100);
            if (em->pl_dist > 4000000.0f && rnd > 30) {
                if (Rnd() % 10 >= 5) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x2B;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x2C;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                if (Rnd() % 10 >= 5) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x28;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x27;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
            return true;
        }
        return false;
    }
    if (em->pl_dist < 2890000.0f && wk->field_0x544 < RAD(90.0f) && wk->flag & 1) {
        pos0 = em->pos;
        pos1 = pPL->pos;
        pos0.y += 500.0f;
        pos1.y += 500.0f;
        if (!SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            if (height < 250.0f) {
                if (ang < RAD(90.0f)) {
                    if (Rnd() % 10 >= 7) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x1C;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return true;
                    }
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1A;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return true;
                }
            }
            if (height < 1700.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
    }
    if (wk->field_0x7e4 == 0 && wk->flag & 1 && em->pl_dist > 36000000.0f && em->pl_dist < 100000000.0f && wk->field_0x544 < RAD(30.0f) &&
        height < 2000.0f) {
        if (Rnd() % 10 >= 3 || height > 1000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 0x23;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return true;
    }
    return false;
}

static bool Em39GotoCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    if (wk->field_0x840 == 0) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0xA;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

void cEm39::set2ndBattle()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;
    Vec pos = { 31259.0f, 5250.0f, -14068.0f };
    float ang = 1.4660766f;

    em->atari_info.off();
    em->ang.y = ang;
    em->setPos(pos);
    wk->point = NULL;
    wk->field_0x7de = 0;
    wk->field_0x7f8 = 0;
    wk->field_0x7e0 = 30;
    wk->field_0x7fc = 0;
    wk->field_0xa90 = 3;
    if (wk->wep2) {
        MotionSetCore(wk->wep2, &wk->wep2->motion, EmMotion(em, 47), NULL, 0, 1, (*(u16*)EmMotion(em, 47) & 0x3FFF) - 1);
    }
    em->r_no[0] = 1;
    em->r_no[1] = 4;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

void cEm39::set1stDoorClear()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    wk->field_0x7fc = 0;
    wk->field_0xa90 = 1;
}

void cEm39::set2ndDoorClear()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    wk->field_0x7fc = 0;
    wk->field_0xa90 = 4;
}

static void Em39MotionVoice(cEm39* em)
{
    if (em->motion.se_no) {
        u32 no = em->motion.se_no - 1;
        switch (no) {
        case 0x06:
        case 0x09:
        case 0x19:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x3E:
        case 0x3F:
            em->motion.se_no = 0;
            Em39SetVoice(em, no);
            break;
        }
    }
}

static void Em39SetVoice(cEm39* em, u8 no)
{
    EM39_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(4);

    SndStop(wk->voice_id, 0);
    wk->voice_id = SndCall(8, no, &parts->world, em->id, 0, em);
    wk->voice_wait = 0;
}

static void Em39SetVoiceWait(cEm39* em, u16 wait, u8 no)
{
    EM39_WORK* wk = &em->wk;

    wk->voice_wait = wait;
    wk->voice_no = no;
}

static void Em39VoiceMove(cEm39* em)
{
    EM39_WORK* wk = &em->wk;

    if (wk->voice_wait) {
        if (--wk->voice_wait == 0) {
            Em39SetVoice(em, wk->voice_no);
        }
    }
}

static bool Em39AttackCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;
    Vec pos0;
    Vec pos1;

    if (em->field_0x11d == 2 || em->field_0x11d == 3) {
        return false;
    }
    if (em->pl_dist > 144000000.0f) {
        return false;
    }
    if (em->pl_dist < 12250000.0f) {
        return false;
    }
    if (wk->pl_ang > RAD(30.0f)) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(30.0f)) {
        return false;
    }
    if (ABSF(em->pos.y - pPL->pos.y) > 500.0f) {
        return false;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    pos0.y += 500.0f;
    pos1.y += 500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    wk->field_0xa91 ^= 1;
    em->r_no[0] = 1;
    em->r_no[1] = 0x10;
    em->r_no[2] = 0;
    em->r_no[3] = wk->field_0xa91;
    return true;
}

static bool Em39GunAtkCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    float ang;

    if (em->field_0x11d != 2 && em->field_0x11d != 3) {
        return false;
    }
    if (em->pl_dist < 6250000.0f) {
        return false;
    }
    if (wk->pl_ang > RAD(30.0f)) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(30.0f)) {
        return false;
    }
    if (pG->rank < 2) {
        return false;
    }
    if (pG->rank < 4 && Rnd() % 10 >= 5) {
        return false;
    }
    if (pG->rank < 10 && em->hp > em->max_hp / 2 && Rnd() % 10 >= 7) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0x11;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static bool Em39HeadHitCk(cEm39* em)
{
    YARARE_INFO* yarare;

    if (em->field_0x11d != 2 && em->field_0x11d != 3) {
        return false;
    }
    yarare = em->dmg_info.yarare;
    if (yarare->field_0x2e == 14) {
        return true;
    }
    if (yarare->field_0x2e == 15) {
        return true;
    }
    if (yarare->field_0x2e == 98) {
        return true;
    }
    if (yarare->field_0x2e == 99) {
        return true;
    }
    if (yarare->field_0x2e == 100) {
        return true;
    }
    if (yarare->field_0x2e == 101) {
        return true;
    }
    if (yarare->field_0x2e == 102) {
        return true;
    }
    if (yarare->field_0x2e == 123) {
        return true;
    }
    if (yarare->field_0x2e == 124) {
        return true;
    }
    if (yarare->field_0x2e == 125) {
        return true;
    }
    if (yarare->field_0x2e == 126) {
        return true;
    }
    if (yarare->field_0x2e == 127) {
        return true;
    }
    return false;
}

static void Em39FootSe(cEm39* em)
{
    if (em->motion.se_no) {
        u8 no = em->motion.se_no - 1;
        switch (no) {
        case 0x02:
            if (em->r_no[0] == 1 && em->r_no[1] == 9) {
                EstSet(NULL, 0xFFFFFFFF, &em->getPartsPtr(21)->world, &em->ang, 0x2F, 0x2E, 0, 0, NULL, NULL);
            }
            if (pG->room_no != 0x31C) {
                no = 0x61;
            }
            break;
        case 0x03:
            if (em->r_no[0] == 1 && em->r_no[1] == 9) {
                EstSet(NULL, 0xFFFFFFFF, &em->getPartsPtr(25)->world, &em->ang, 0x2F, 0x2E, 0, 0, NULL, NULL);
            }
            if (pG->room_no != 0x31C) {
                no = 0x62;
            }
            break;
        case 0x00:
            if (pG->room_no != 0x31C) {
                no = 0x5F;
            }
            break;
        case 0x01:
            if (pG->room_no != 0x31C) {
                no = 0x60;
            }
            break;
        case 0x0E:
            if (pG->room_no != 0x31C) {
                no = 0x63;
            }
            break;
        case 0x39:
            if (pG->room_no != 0x31C) {
                no = 0x64;
            }
            break;
        default:
            return;
        }
        em->motion.se_no = 0;
        SndCall(8, no, &em->getPartsPtr(0)->world, em->id, 0, pPL);
    }
}

static void Em39StepSe(cEm39* em)
{
    if (em->motion.se_no) {
        u8 no = em->motion.se_no - 1;
        switch (no) {
        case 0x43:
            if (pG->field_0x7eea == 2) {
                no = 0x55;
            }
            break;
        case 0x44:
            if (pG->field_0x7eea == 2) {
                no = 0x57;
            }
            break;
        case 0x54:
            if (pG->field_0x7eea == 2) {
                no = 0x56;
            }
            break;
        default:
            return;
        }
        em->motion.se_no = 0;
        SndCall(8, no, &pPL->getPartsPtr(4)->world, em->id, 0, pPL);
    }
}

int cEm39::ckHide()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    if (wk->flag & 0x400) {
        return true;
    }
    return false;
}

static void Em39KnifeHitCk(cEm39* em, u8 no)
{
    cParts* parts;
    Vec pos;
    Vec old = em->pos;

    parts = em->getPartsPtr(16);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    parts = em->getPartsPtr(95);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    parts = em->getPartsPtr(96);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    parts = em->getPartsPtr(97);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    parts = em->getPartsPtr(98);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    parts = em->getPartsPtr(99);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    pos.x = 100.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    pos.x = 200.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    pos.x = 300.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    pos.x = 400.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    pos.x = 500.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    pos.x = 600.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    pos.x = 700.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
    pos.x = 800.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    Em39AtkHitCk(em, no, &pos, &old);
}

static bool Em39NearPointCk(cEm39* em)
{
    EM39_WORK* wk = &em->wk;
    EMI_POINT* near;
    float min;
    u32 i;

    if (pG->emi == NULL) {
        return false;
    }
    min = 4000000.0f;
    for (i = 0, near = NULL; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 13) {
            continue;
        }
        float dis = SQ_DIST_XZ(&pPL->pos, &p->pos);
        if (min < dis) {
            continue;
        }
        min = dis;
        near = p;
    }
    if (near == NULL) {
        return false;
    }
    wk->field_0x810 = near->pos;
    wk->field_0x820 = near->ang;
    return true;
}

void cEm39::setDie()
{
    cEm39* em = this;

    em->r_no[0] = 3;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

void cEm39::setDieCancel()
{
    cEm39* em = this;

    em->atari_info.off();
    em->pos.x = 9210.38f;
    em->pos.y = 12050.0f;
    em->pos.z = -14974.03f;
    em->ang.y = 1.57f;
    em->r_no[0] = 3;
    em->r_no[1] = 0;
    em->r_no[2] = 2;
    em->r_no[3] = 0;
}

int cEm39::ckTalk1st()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    if (wk->flag & 0x80000) {
        return false;
    }
    if (wk->flag & 0x40000) {
        return true;
    }
    return false;
}

void cEm39::setTalk1st()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    SndStop(wk->voice_id, 0);
    wk->voice_wait = 0;
    em->dmg_info.time = 30;
    wk->flag |= 0x80000;
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

void cEm39::setTalk1stCancel()
{
    cEm39* em = this;

    em->atari_info.on();
    if (Rnd() % 10 >= 5 && em->pl_dist > 25000000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x1D;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 0x23;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
    }
}

int cEm39::ckTalk2nd()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    if (wk->flag & 0x200000) {
        return false;
    }
    if (wk->flag & 0x100000) {
        return true;
    }
    return false;
}

void cEm39::setTalk2nd()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    SndStop(wk->voice_id, 0);
    wk->voice_wait = 0;
    em->dmg_info.time = 30;
    wk->flag |= 0x200000;
    em->r_no[0] = 1;
    em->r_no[1] = 1;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

void cEm39::setTalk2ndCancel()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    wk->field_0xa90 = 5;
    em->r_no[0] = 1;
    em->r_no[1] = 0x26;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

int cEm39::ckBombCutEnable()
{
    cEm39* em = this;
    EM39_WORK* wk = &em->wk;

    if (wk->flag & 0x800000) {
        return true;
    }
    return false;
}
