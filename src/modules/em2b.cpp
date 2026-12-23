/* The giant, "El Gigante" in the texts: throws rocks and trees, holds the player; a parasite on its back. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "new.h"
#include "TexRender.h"
#include "em2b.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "ctrl12.h"
#include "debug.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_rock.h"
#include "em_set.h"
#include "em_tree.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "est.h"
#include "foot_shadow.h"
#include "game.h"
#include "geometry.h"
#include "giant_room.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "obj.h"
#include "obj1d.h"
#include "obj16.h"
#include "obj20.h"
#include "obj_wep.h"
#include "obj_yagura.h"
#include "pad.h"
#include "pen_cloth.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "pl_npc.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"
#include "sub.h"

void Em2bInit(cEm* em);

/* The states: r_no[0] and r_no[1] of the enemy. */
static void Em2b_R0_Init(cEm2b* em);
static void Em2b_R0_Move(cEm2b* em);
static void Em2b_R0_Damage(cEm2b* em);
static void Em2b_R0_Die(cEm2b* em);
static void Em2b_R1_00(cEm2b* em);
static void Em2b_R1_01(cEm2b* em);
static void Em2b_R1_02(cEm2b* em);
static void Em2b_R1_03(cEm2b* em);
static void Em2b_R1_04(cEm2b* em);
static void Em2b_R1_05(cEm2b* em);
static void Em2b_R1_06(cEm2b* em);
static void Em2b_R1_07(cEm2b* em);
static void Em2b_R1_08(cEm2b* em);
static void Em2b_R1_09(cEm2b* em);
static void Em2b_R1_0A(cEm2b* em);
static void Em2b_R1_0B(cEm2b* em);
static void Em2b_R1_0C(cEm2b* em);
static void Em2b_R1_0D(cEm2b* em);
static void Em2b_R1_0E(cEm2b* em);
static void Em2b_R1_0F(cEm2b* em);
static void Em2b_R1_10(cEm2b* em);
static void Em2b_R1_11(cEm2b* em);
static void Em2b_R1_12(cEm2b* em);
static void Em2b_R1_13(cEm2b* em);
static void Em2b_R1_14(cEm2b* em);
static void Em2b_R1_15(cEm2b* em);
static void Em2b_R1_16(cEm2b* em);
static void Em2b_R1_17(cEm2b* em);
static void Em2b_R1_Dm_00(cEm2b* em);
static void Em2b_R1_Dm_01(cEm2b* em);
static void Em2b_R1_Dm_02(cEm2b* em);
static void Em2b_R1_Dm_03(cEm2b* em);
static void Em2b_R1_Dm_04(cEm2b* em);
static void Em2b_R1_Dm_05(cEm2b* em);
static void Em2b_R1_Dm_06(cEm2b* em);
static void Em2b_R1_Die_00(cEm2b* em);
static void Em2b_R1_Die_01(cEm2b* em);
static void Em2b_R1_Die_02(cEm2b* em);
static void Em2b_R1_Die_03(cEm2b* em);

/* The functions the states share. */
static void Em2bPlDamageCamera(cEm2b* em);
static void Em2bBreakCk(cEm2b* em, Vec* pos, float r);
static void Em2bClimbCamera(cEm2b* em);
static void Em2bActClimb(cEm* em);
static void Em2bDamageCk(cEm2b* em);
static void Em2bRouteCk(cEm2b* em);
static void Em2bNeckMove(cEm2b* em);
static void Em2bWalkMotionSet(cEm2b* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r, u32 flag);
static void Em2bClothSet(cEm2b* em);
static void Em2bClothMove(cEm2b* em);
static int Em2bAtkHitCk(cEm2b* em, Vec* pos0, Vec* pos1, u32 type);
static void Em2bPlDamage_00(cPlayer* pl);
static void Em2bSubDamage();
static void Em2bPlDamage_01(cPlayer* pl);
static void Em2bPlDamage_02(cPlayer* pl);
static void Em2bActEscape(cEm* em);
static void Em2bPlEscape(cPlayer* pl);
static void Em2bFootSe(cEm2b* em);
static void Em2bFootCk(cEm2b* em);
static void Em2bQuake(Vec* pos);
static void Em2bRopeSet(cEm2b* em);
static void Em2bChainSet(cEm2b* em);
static int Em2bHouseCk(cEm2b* em);
static int Em2bTreeCk(cEm2b* em);
static int Em2bTreeGetCk(cEm2b* em);
static int Em2bRockCk(cEm2b* em);
static int Em2bRockGetCk(cEm2b* em);
static void Em2bHouseBreak(cEm2b* em, Vec* pos, float r);
static void Em2bActEscape2(cEm* em);
static void Em2bPlEscape2(cPlayer* pl);
static void Em2bEscapeCamera(cEm2b* em);
static void Em2bCameraInit(cEm2b* em, float ang);
static void Em2bPlCatch(cPlayer* pl);
static void Em2bPlSqueeze(cPlayer* pl);
static void Em2bYaguraShake(cEm2b* em);
static void Em2bPlYaguraFall(cPlayer* pl);
static void Em2bPlClimb(cPlayer* pl);
static void Em2bPlBlown(cPlayer* pl);
static void Em2bPlHouseBreak(cPlayer* pl);
static void Em2bHouseRush(cEm2b* em);
static void Em2bSubCatch();
static void Em2bSubSqueeze();
static void Em2bSubDrop();
static void Em2bCatchPos(cEm2b* em);
static int Em2bTreeHitPl(cEm2b* em);
static int Em2bTreeHitHouse(cEm2b* em);
static void Em2bPlMotionSet(cPlayer* pl, void* mot, void* mot2, void* seq, void* seq2);
static int Em2bDummyCk(cEm2b* em, Vec* pos);
static int Em2bDogCk(cEm2b* em);
static int Em2bAttackCk(cEm2b* em);
static void Em2bNextAct(cEm2b* em);
static int Em2bScreenCk(cEm2b* em);
static int Em2bFootHitCk(cEm2b* em);
static int Em2bBehindCk(cEm2b* em);
static int Em2bDownHitCk(cEm2b* em);
static int Em2bDownHitCkSub(cEm2b* em);
static void Em2bBloodSet(cEm2b* em, u32 type);
static int Em2bGetDamage(cEm2b* em);
static int Em2bNearCk(cEm2b* em);
static void Em2bPushOther(cEm2b* em);
static void Em2bScaleMove(cEm2b* em);
static int Em2bOtherCk(cEm2b* em);
static void Em2bYaguraCk(cEm2b* em);
static void Em2bTexRenderSet(cEm2b* em);

typedef void (*Em2bFunc)(cEm2b*);

extern CLOTH_AT em2bClothAt[];
extern CLOTH_AT em2bRopeAt[];
extern CLOTH_AT em2bChainAt[];
extern CLOTH_AT em2bChainAt2[];

static Em2bFunc Em2b_R0_tbl[] = {
    Em2b_R0_Init, Em2b_R0_Move, Em2b_R0_Damage, Em2b_R0_Die,
};

static Em2bFunc Em2b_R1_tbl[] = {
    Em2b_R1_00, Em2b_R1_01, Em2b_R1_02, Em2b_R1_03,
    Em2b_R1_04, Em2b_R1_05, Em2b_R1_06, Em2b_R1_07,
    Em2b_R1_08, Em2b_R1_09, Em2b_R1_0A, Em2b_R1_0B,
    Em2b_R1_0C, Em2b_R1_0D, Em2b_R1_0E, Em2b_R1_0F,
    Em2b_R1_10, Em2b_R1_11, Em2b_R1_12, Em2b_R1_13,
    Em2b_R1_14, Em2b_R1_15, Em2b_R1_16, Em2b_R1_17,
};

static Em2bFunc Em2b_R1_Dm_tbl[] = {
    Em2b_R1_Dm_00, Em2b_R1_Dm_01, Em2b_R1_Dm_02, Em2b_R1_Dm_03,
    Em2b_R1_Dm_04, Em2b_R1_Dm_05, Em2b_R1_Dm_06,
};

static Em2bFunc Em2b_R1_Die_tbl[] = {
    Em2b_R1_Die_00, Em2b_R1_Die_01, Em2b_R1_Die_02, Em2b_R1_Die_03,
};

/* The parts, by the numbers that the motions use. */
static s16 Em2b_parts_tbl[] = {
    0, 1, 2, 3, 4, 11, 12, 13, 14, 15, 16, 5, 6, 7, 8, 9, 10, 17,
    22, 23, 24, 25, 18, 19, 20, 21, 26, 37, 38, 39, 40, 41, 42, 43, 44, 45,
    46, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 47, 48, 50, 49, 51, 52, 54,
    53, 56, 55, 58, 57, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89,
};

/* The blows, by their number (Em2bAtkHitCk). */
static ATK_INFO Em2b_atk[] = {
    /* 0 */ { 1000.0f, 8, 800, 0, 10 },
    /* 1 */ { 1100.0f, 8, 800, 0, 10 },
    /* 2 */ { 1500.0f, 8, 800, 0, 10 },
    /* 3 */ { 1500.0f, 8, 800, 0, 10 },
    /* 4 */ { 1000.0f, 8, 400, 0, 10 },
    /* 5 */ { 2000.0f, 8, 800, 0, 10 },
};

/* The rock that it throws. */
static ATK_INFO Em2b_rock_atk = { 1000.0f, 8, 800, 0, 10 };

/* The middle of room 0x224, where the pit is. */
Vec R224CenterPos = { -4390.0f, 0.0f, -480.0f };

/* The weapon the player holds while the giant has him. */
static cObjWep* Em2b_pl_wep = NULL;

/* Lets go of the parasite on its back, and of the effects on it. */
static inline void Em2bParasiteFree(EM2B_WORK* wk)
{
    if (wk->parasite) {
        EffectEspDelete(0, wk->eff_kind, wk->parasite, NULL);
        EffectEspgenDelete(0, wk->eff_kind, wk->parasite);
        EffectEfmDelete(0, wk->eff_kind, wk->parasite);
        wk->parasite->clearLostWait();
        wk->parasite = NULL;
    }
}

/* An attack is over: when the dog is there the giant looks at it, after a hit it waits. */
static inline void Em2bAttackEnd(cEm2b* em, EM2B_WORK* wk)
{
    if (wk->dog) {
        if (wk->atk_hit) {
            wk->flag |= 0x80;
            wk->dog_time = 900;
            wk->dog_wait = 0;
            Em2bNextAct(em);
            return;
        }
        if (!(wk->flag & 0x80) && wk->dog_wait == 0) {
            wk->flag |= 0x80;
            wk->dog_time = 900;
            wk->dog_wait = 0;
            Em2bNextAct(em);
            return;
        }
    }
    if (wk->atk_hit) {
        wk->wait_time = 150;
        em->r_no[0] = 1;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em2bNextAct(em);
}

extern "C" void _prolog()
{
    EmInitFunc = Em2bInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em2bInit(cEm* em)
{
    new (em) cEm2b;
}

cEm2b::~cEm2b()
{
    cEm2b* em = this;
    EM2B_WORK* wk = &em->wk;
    u32 i;

    if (wk->parasite && wk->parasite->isAlive()) {
        ObjMgr.destroy(wk->parasite);
    }
    for (i = 0; i < 10; i++) {
        if (wk->parasite_parts[i]) {
            ObjMgr.destroy(wk->parasite_parts[i]);
        }
    }
    if (wk->chain && wk->chain->isAlive()) {
        ObjMgr.destroy(wk->chain);
    }
    if (wk->chain2 && wk->chain2->isAlive()) {
        ObjMgr.destroy(wk->chain2);
    }
    if (wk->chain3 && wk->chain3->isAlive()) {
        ObjMgr.destroy(wk->chain3);
    }
}

void cEm2b::setNoSuspend(int flag)
{
    cEm2b* em = this;
    EM2B_WORK* wk = &em->wk;
    u32 i;

    cModel::setNoSuspend(flag);
    if (wk->parasite) {
        if (wk->parasite->isAlive()) {
            wk->parasite->setNoSuspend(flag);
        } else {
            wk->parasite = NULL;
        }
    }
    for (i = 0; i < 10; i++) {
        if (wk->parasite_parts[i]) {
            if (wk->parasite_parts[i]->isAlive()) {
                wk->parasite_parts[i]->setNoSuspend(flag);
            } else {
                wk->parasite_parts[i] = NULL;
            }
        }
    }
    if (wk->chain) {
        if (wk->chain->isAlive()) {
            wk->chain->setNoSuspend(flag);
        } else {
            wk->chain = NULL;
        }
    }
    if (wk->chain2) {
        if (wk->chain2->isAlive()) {
            wk->chain2->setNoSuspend(flag);
        } else {
            wk->chain2 = NULL;
        }
    }
    if (wk->chain3) {
        if (wk->chain3->isAlive()) {
            wk->chain3->setNoSuspend(flag);
        } else {
            wk->chain3 = NULL;
        }
    }
}

static void Em2bDamageCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    u32 near;
    int damage;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == WEP_KICK || em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN || em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    if (wk->dog_time > 30) {
        wk->dog_time -= 30;
    } else {
        wk->dog_time = 0;
        wk->flag &= ~0x80;
        if (wk->dog_wait == 0) {
            wk->dog_wait = 600;
        }
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 17;
    }
    yarare = em->dmg_info.yarare;
    near = 0;
    if (yarare->dist2 < 8000.0f * 8000.0f) {
        near = 1;
    }
    damage = Em2bGetDamage(em);
    wk->parasite_dmg += damage * 2;
    wk->release_dmg -= damage;
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MINE:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_ADA_RUGER:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
        if (yarare->parts_no == 0x3F) {
            EmDmBloodSet2(em, wk->eff_no, 0x25, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, wk->eff_no, 0, 0, 0, 0);
        }
        break;
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        if (yarare->parts_no == 0x3F) {
            EmDmBloodSet2(em, wk->eff_no, 0x25, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, wk->eff_no, 1, 0, 0, 0);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (yarare->parts_no == 0x3F) {
            if (near) {
                EmDmBloodSet2(em, wk->eff_no, 0x26, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, wk->eff_no, 0x25, 0, 0, 0);
            }
        } else {
            if (near) {
                EmDmBloodSet2(em, wk->eff_no, 2, 0, 0, 0);
                EmDmBloodSet2(em, wk->eff_no, 0, 1, 0, 0);
            } else {
                EmDmBloodSet2(em, wk->eff_no, 0, 0, 0, 0);
            }
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_ENEMY:
    case WEP_EGG:
    case WEP_KNIFE_26:
    case WEP_KLAUSER_BOW:
    case WEP_ADA_HAND_GRE:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_HAND:
    case WEP_HUNK_HAND:
    case WEP_ROUND_KICK:
    case WEP_WESKER_BLOW:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        if (yarare->parts_no == 0x3F) {
            EmDmBloodSet2(em, wk->eff_no, 0x26, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, wk->eff_no, 2, 0, 0, 0);
            EmDmBloodSet2(em, wk->eff_no, 0, 1, 0, 0);
        }
        break;
    case WEP_LAUNCHER:
        if (yarare->parts_no == 0x3F) {
            EmDmBloodSet2(em, wk->eff_no, 0x26, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, wk->eff_no, 2, 0, 0, 0);
            EmDmBloodSet2(em, wk->eff_no, 0, 1, 0, 0);
        }
        em->hp = 0;
        break;
    case WEP_GRE_LIGHT:
    case WEP_KLAUSER_GRE_LIGHT:
        break;
    }
    if (yarare->parts_no == 0x3F) {
        SndCall(8, 0x2F, &em->pos, em->id, 0, em);
        SndCall(8, 0x2D, &em->pos, em->id, 0, em);
    } else {
        SndCall(8, 8, &em->pos, em->id, 0, em);
    }
    if (yarare->parts_no == 0x3F) {
        switch (em->dmg_info.kind) {
        case WEP_GRE_LIGHT:
        case WEP_KLAUSER_GRE_LIGHT:
            break;
        case WEP_LASER:
            em->hp = 0;
            break;
        default:
            em->hp -= damage * 2;
            break;
        }
        if ((wk->flag & 0x2000) && em->hp > 0 && wk->parasite_dmg > 400) {
            em->r_no[0] = 2;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->hp > 0) {
            return;
        }
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        EmReserveDropItem(em);
        EmSetDieCnt(em);
        em->clearStatus(EM_STATUS_5);
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->em_flag & 8) {
        return;
    }
    if (wk->flag & 8) {
        return;
    }
    if (!(wk->flag & 0x400)) {
        switch (em->dmg_info.kind) {
        case WEP_GRE_LIGHT:
        case WEP_KLAUSER_GRE_LIGHT:
            em->r_no[0] = 2;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    wk->dmg_sum += damage;
    if (wk->dmg_sum < 1000) {
        switch (em->dmg_info.kind) {
        case WEP_LAUNCHER:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_KLAUSER_BLADE:
            em->r_no[0] = 2;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        return;
    }
    wk->dmg_sum = 0;
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
        if (wk->tree) {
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
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (wk->tree) {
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
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_ENEMY:
    case WEP_EGG:
    case WEP_KNIFE_26:
    case WEP_KLAUSER_BOW:
    case WEP_ADA_HAND_GRE:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_HAND:
    case WEP_HUNK_HAND:
    case WEP_ROUND_KICK:
    case WEP_WESKER_BLOW:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        if (wk->tree) {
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
        break;
    }
}

void cEm2b::move()
{
    cEm2b* em = this;
    EM2B_WORK* wk = &em->wk;
    float old_dist;
    float dist;

    if (em->r_no[0] != 0) {
        Em2bDamageCk(em);
    }
    em->em_flag &= ~0x10;
    wk->flag &= ~0x6D5B;
    if (wk->tree_wait) {
        wk->tree_wait--;
    }
    if (wk->rock_wait) {
        wk->rock_wait--;
    }
    if (wk->wait_time) {
        wk->wait_time--;
    }
    if (wk->rush_wait) {
        wk->rush_wait--;
    }
    if (wk->field_0x744) {
        wk->field_0x744--;
    }
    if (wk->dog_time) {
        wk->dog_time--;
        if (wk->dog_time == 0) {
            wk->flag &= ~0x80;
            if (wk->dog_wait == 0) {
                wk->dog_wait = 600;
            }
        }
    }
    if (wk->dog_wait) {
        wk->dog_wait--;
    }
    if (wk->sub_wait) {
        wk->sub_wait--;
    }
    em->em_flag &= ~4;
    em->em_flag &= ~8;
    if (wk->dog && !wk->dog->isAlive()) {
        wk->dog = NULL;
    }
    Em2bRouteCk(em);
    Em2b_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    Em2bNeckMove(em);
    em->partsWorldCalc();
    Em2bScaleMove(em);
    if (em->getPartsPtr(0)->world.y < em->pos.y + 2500.0f) {
        em->atari_info.ofs.y = em->pos.y;
    } else {
        em->atari_info.ofs.y = 2500.0f;
    }
    old_dist = SQRTF(SQ_DIST_XZ(&em->old_pos, &em->pos));
    Em2bPushOther(em);
    EmAtCheck(em);
    em->atari_info.move();
    SatMgr.check(em, 0);
    if (pG->room_no == 0x11E && (em->r_no[0] == 1 || em->r_no[0] == 2) && em->pos.y < -50.0f) {
        em->pos.y = -26.0f;
    }
    dist = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    if (dist < old_dist * 0.5f) {
        wk->stop_count++;
    } else {
        if (wk->stop_count > 45) {
            wk->stop_count = 45;
        }
        if (wk->stop_count) {
            wk->stop_count--;
        }
    }
    Em2bFootSe(em);
    Em2bFootCk(em);
    Em2bClothMove(em);
    Em2bDogCk(em);
    if (wk->tree) {
        wk->hold_time = 90;
    }
    if (wk->rock) {
        wk->hold_time = 90;
    }
    if (wk->hold_time) {
        wk->hold_time--;
        em->em_flag |= 0x10;
    }
    if (wk->parasite && em->hp > 0) {
        wk->yarare[9].flag |= 1;
    } else {
        wk->yarare[9].flag &= ~1;
    }
    if (wk->lost_tree) {
        if (wk->lost_tree_wait) {
            wk->lost_tree_wait--;
            return;
        }
        if (wk->flag & 0x200) {
            EstSet(wk->lost_tree, 0xFFFFFFFF, NULL, NULL, 1, 0xE, 0, 0, wk->lost_tree, NULL);
        } else {
            EstSet(wk->lost_tree, 0xFFFFFFFF, NULL, NULL, 1, 0xD, 0, 0, wk->lost_tree, NULL);
        }
        wk->lost_tree->setLost();
        wk->lost_tree = NULL;
    }
}

extern FOOT_SHADOW_TBL Em2b_fs_tbl;

static void Em2b_R0_Init(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 i;
    Vec ofs;

    switch (em->type) {
    case 0:
    default:
        if (!em->modelInit(DataAdr(em->motion_data, 5), DataAdr(em->motion_data, 7))) {
            em->r_no[0] = 0xFF;
            return;
        }
        wk->add_model = ModInfoMgr.create(DataAdr(em->motion_data, 6), DataAdr(em->motion_data, 7));
        if (wk->add_model) {
            em->addModel(wk->add_model);
        }
        break;
    case 1:
        if (!em->modelInit(DataAdr(em->motion_data, 8), DataAdr(em->motion_data, 10))) {
            em->r_no[0] = 0xFF;
            return;
        }
        wk->add_model = ModInfoMgr.create(DataAdr(em->motion_data, 9), DataAdr(em->motion_data, 10));
        if (wk->add_model) {
            em->addModel(wk->add_model);
        }
        break;
    case 2:
        if (!em->modelInit(DataAdr(em->motion_data, 11), DataAdr(em->motion_data, 13))) {
            em->r_no[0] = 0xFF;
            return;
        }
        wk->add_model = ModInfoMgr.create(DataAdr(em->motion_data, 12), DataAdr(em->motion_data, 13));
        if (wk->add_model) {
            em->addModel(wk->add_model);
        }
        break;
    case 3:
        if (!em->modelInit(DataAdr(em->motion_data, 14), DataAdr(em->motion_data, 16))) {
            em->r_no[0] = 0xFF;
            return;
        }
        wk->add_model = ModInfoMgr.create(DataAdr(em->motion_data, 15), DataAdr(em->motion_data, 16));
        if (wk->add_model) {
            em->addModel(wk->add_model);
        }
        break;
    }
    wk->ctrl12 = GetCtrlCtrl12();
    Em2bTexRenderSet(em);
    em->foot_shadow = &Em2b_fs_tbl;
    em->parts_tbl = (s32)Em2b_parts_tbl;
    Em2bClothSet(em);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 1700.0f, 1500.0f, 1500.0f, 3000.0f, 1, 0x2000, 10);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    YarareInit(em, 0.0f, -200.0f, 0.0f, 500.0f, 400.0f, 5, 1);
    YarareAdd(em, &wk->yarare[0], 0.0f, -100.0f, 0.0f, 900.0f, 1300.0f, 2, 1);
    YarareAdd(em, &wk->yarare[1], -80.0f, -1600.0f, 0.0f, 500.0f, 1600.0f, 20, 1);
    YarareAdd(em, &wk->yarare[2], 80.0f, -1600.0f, 0.0f, 500.0f, 1600.0f, 24, 1);
    YarareAdd(em, &wk->yarare[3], -1200.0f, 0.0f, 0.0f, 400.0f, 1600.0f, 9, 3);
    YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 400.0f, 1600.0f, 15, 3);
    YarareAdd(em, &wk->yarare[5], -80.0f, -1200.0f, 0.0f, 550.0f, 1200.0f, 19, 1);
    YarareAdd(em, &wk->yarare[6], 80.0f, -1200.0f, 0.0f, 550.0f, 1200.0f, 23, 1);
    YarareAdd(em, &wk->yarare[7], -1200.0f, 0.0f, 0.0f, 480.0f, 1200.0f, 8, 3);
    YarareAdd(em, &wk->yarare[8], 0.0f, 0.0f, 0.0f, 480.0f, 1200.0f, 14, 3);
    YarareAdd(em, &wk->yarare[9], 0.0f, 0.0f, 0.0f, 300.0f, 800.0f, 63, 0);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    EspDataLoad((u32)EmMotion(em, 4), 0x23, ESP_DATALOAD_FLG_0);
    wk->eff_kind = EspPullCoreKind();
    wk->catch_eff_kind = EspPullCoreKind();
    wk->flag = 0;
    wk->neck_ang = 0.0f;
    wk->foot = 0;
    wk->house_point = NULL;
    wk->tree = NULL;
    wk->lost_tree = NULL;
    wk->lost_tree_wait = 0;
    wk->near_tree = NULL;
    wk->rock = NULL;
    wk->rock_point = NULL;
    wk->dmg_sum = 0;
    wk->tree_wait = 0;
    wk->rock_wait = 0;
    wk->dog = NULL;
    wk->wait_time = 0;
    wk->rush_wait = 900;
    wk->field_0x744 = 900;
    wk->dog_time = 0;
    wk->dog_wait = 0;
    wk->hold_time = 0;
    wk->yagura = NULL;
    wk->sub_wait = 0;
    wk->sca_y = 1.0f;
    wk->parasite_dmg = 0;
    wk->eff_no = 0x23;
    if (pG->room_no == 0x224) {
        wk->eff_no = 1;
    }
    wk->parasite = NULL;
    for (i = 0; i < 10; i++) {
        wk->parasite_parts[i] = NULL;
    }
    wk->chain = NULL;
    wk->chain2 = NULL;
    wk->chain3 = NULL;
    if (em->type == 0) {
        Em2bRopeSet(em);
    }
    if (em->type == 3) {
        Em2bChainSet(em);
    }
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 0.0f;
    SetObaModel(em, 19, &ofs, 700.0f, 1000.0f, 0);
    SetObaModel(em, 20, &ofs, 600.0f, 1000.0f, 0);
    SetObaModel(em, 21, &ofs, 500.0f, 1000.0f, 0);
    SetObaModel(em, 23, &ofs, 700.0f, 1000.0f, 0);
    SetObaModel(em, 24, &ofs, 600.0f, 1000.0f, 0);
    SetObaModel(em, 25, &ofs, 500.0f, 1000.0f, 0);
    em->setStatus(EM_STATUS_9);
    em->setStatus(EM_STATUS_5);
    switch (em->set_no) {
    case 0:
    default:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), NULL, 0, 1, 0);
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), NULL, 0, 1, 0);
        em->r_no[0] = 1;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 89), NULL, 0, 1, 0);
        em->r_no[0] = 1;
        em->r_no[1] = 0x14;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 3:
        MotionSetCore(em, &em->motion, EmMotion(em, 89), NULL, 0, 1, 0);
        em->r_no[0] = 1;
        em->r_no[1] = 0x17;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    MotionMove(em, NULL);
    EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 3, 0, 0, em, NULL);
    Em2b_R0_Move(em);
}

static void Em2b_R0_Move(cEm2b* em)
{
    Em2b_R1_tbl[em->r_no[1]](em);
}

static void Em2b_R1_00(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (wk->tree) {
            switch (wk->foot) {
            case 0:
            default:
                mot = EmMotion(em, 49);
                seq = EmMotion(em, 120);
                break;
            case 1:
                mot = EmMotion(em, 39);
                seq = EmMotion(em, 110);
                break;
            }
            MotionSetCore(em, &em->motion, mot, seq, 30, 5, 0);
        } else {
            switch (wk->foot) {
            case 0:
            default:
                flag = 5;
                break;
            case 1:
                flag = 0x45;
                break;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 98), 30, flag, 0);
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->dmg_info.isDamage() && Em2bNearCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
            break;
        }
        if (STA_CK(STATUS_FLAG_30) || pPL->dmg_info.isDamage() || pG->pl_life <= 0) {
            wk->wait_time = 30;
        }
        if (em->pl_dist > 5000.0f * 5000.0f) {
            wk->wait_time = 0;
        }
        if (wk->wait_time == 0 && Em2bNearCk(em)) {
            Em2bNextAct(em);
            break;
        }
        if (wk->goal_ang > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2b_R1_01(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), NULL, 0, 1, 0);
        SndCall(8, 0x2B, NULL, em->id, 0, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.seq_flag & 4) {
            Em2bAttackCk(em);
        }
        break;
    }
}

static void Em2b_R1_14(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 89), NULL, 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1C, 1, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

static void Em2b_R1_17(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 98), 30, flag, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->em_flag & 1) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_02(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 speed;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        wk->work1 = 0;
        speed = 0;
        if (em->pl_dist > 8000.0f * 8000.0f) {
            speed = 1;
        }
        if (em->pl_dist > 15000.0f * 15000.0f) {
            speed = 2;
        }
        if (pG->rank < 2) {
            speed = 0;
        }
        if (wk->tree) {
            speed = 3;
        }
        switch (speed) {
        case 0:
            switch (wk->foot) {
            case 0:
            default:
                wk->walk_mot = EmMotion(em, 61);
                wk->walk_mot_l = EmMotion(em, 63);
                wk->walk_mot_r = EmMotion(em, 64);
                wk->walk_seq = EmMotion(em, 127);
                wk->walk_seq_l = EmMotion(em, 133);
                wk->walk_seq_r = EmMotion(em, 136);
                wk->walk_flag = 1;
                wk->work1 = 0;
                break;
            case 1:
                wk->walk_mot = EmMotion(em, 62);
                wk->walk_mot_l = EmMotion(em, 65);
                wk->walk_mot_r = EmMotion(em, 66);
                wk->walk_seq = EmMotion(em, 130);
                wk->walk_seq_l = EmMotion(em, 139);
                wk->walk_seq_r = EmMotion(em, 142);
                wk->walk_flag = 1;
                wk->work1 = 1;
                break;
            }
            break;
        case 1:
            switch (wk->foot) {
            case 0:
            default:
                wk->walk_mot = EmMotion(em, 61);
                wk->walk_mot_l = EmMotion(em, 63);
                wk->walk_mot_r = EmMotion(em, 64);
                wk->walk_seq = EmMotion(em, 129);
                wk->walk_seq_l = EmMotion(em, 135);
                wk->walk_seq_r = EmMotion(em, 138);
                wk->walk_flag = 1;
                wk->work1 = 0;
                break;
            case 1:
                wk->walk_mot = EmMotion(em, 62);
                wk->walk_mot_l = EmMotion(em, 65);
                wk->walk_mot_r = EmMotion(em, 66);
                wk->walk_seq = EmMotion(em, 132);
                wk->walk_seq_l = EmMotion(em, 141);
                wk->walk_seq_r = EmMotion(em, 144);
                wk->walk_flag = 1;
                wk->work1 = 1;
                break;
            }
            break;
        case 2:
            switch (wk->foot) {
            case 0:
            default:
                wk->walk_mot = EmMotion(em, 61);
                wk->walk_mot_l = EmMotion(em, 63);
                wk->walk_mot_r = EmMotion(em, 64);
                wk->walk_seq = EmMotion(em, 128);
                wk->walk_seq_l = EmMotion(em, 134);
                wk->walk_seq_r = EmMotion(em, 137);
                wk->walk_flag = 1;
                wk->work1 = 0;
                break;
            case 1:
                wk->walk_mot = EmMotion(em, 62);
                wk->walk_mot_l = EmMotion(em, 65);
                wk->walk_mot_r = EmMotion(em, 66);
                wk->walk_seq = EmMotion(em, 131);
                wk->walk_seq_l = EmMotion(em, 140);
                wk->walk_seq_r = EmMotion(em, 143);
                wk->walk_flag = 1;
                wk->work1 = 1;
                break;
            }
            break;
        case 3:
            switch (wk->foot) {
            case 0:
            default:
                wk->walk_mot = EmMotion(em, 50);
                wk->walk_mot_l = EmMotion(em, 52);
                wk->walk_mot_r = EmMotion(em, 53);
                wk->walk_seq = EmMotion(em, 121);
                wk->walk_seq_l = NULL;
                wk->walk_seq_r = NULL;
                wk->walk_flag = 1;
                wk->work1 = 0;
                break;
            case 1:
                wk->walk_mot = EmMotion(em, 51);
                wk->walk_mot_l = EmMotion(em, 54);
                wk->walk_mot_r = EmMotion(em, 55);
                wk->walk_seq = EmMotion(em, 122);
                wk->walk_seq_l = NULL;
                wk->walk_seq_r = NULL;
                wk->walk_flag = 1;
                wk->work1 = 1;
                break;
            }
            break;
        }
        Em2bParasiteFree(wk);
        Em2bBloodSet(em, 0);
        wk->aim_hokan = em->r_no[3];
        wk->aim_frame = 0;
        wk->aim_rate = Muku(&em->pos, &wk->goal, em->ang.y, PI) * (-255.0f / RAD(90.0f));
        if (wk->aim_rate > 255.0f) {
            wk->aim_rate = 255.0f;
        }
        if (wk->aim_rate < -255.0f) {
            wk->aim_rate = -255.0f;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        Em2bWalkMotionSet(em, wk->walk_mot, wk->walk_mot_l, wk->walk_mot_r, wk->walk_seq, wk->walk_seq_l, wk->walk_seq_r,
                          wk->walk_flag);
        if (MotionMove(em, NULL)) {
            Em2bRockCk(em);
            if (Em2bRockGetCk(em)) {
                break;
            }
            Em2bTreeCk(em);
            if (Em2bTreeGetCk(em)) {
                break;
            }
            if (Em2bAttackCk(em)) {
                break;
            }
            if (wk->goal_ang > RAD(135.0f)) {
                if (wk->goal_dist < 3000.0f * 3000.0f && !Em2bOtherCk(em)) {
                    if (((Rnd() & 1) || pSUB) && !wk->rock) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x11;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 8;
                    }
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 3;
                }
            } else if (!Em2bNearCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
            }
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.seq_flag & 4) {
            Em2bAttackCk(em);
        }
        break;
    }
    Em2bHouseRush(em);
}

static void Em2b_R1_03(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        if (wk->tree) {
            switch (wk->foot) {
            case 0:
            default:
                MotionSetCore(em, &em->motion, EmMotion(em, 81), EmMotion(em, 159), 10, 1, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 82), EmMotion(em, 160), 10, 1, 0);
                break;
            }
        } else {
            switch (wk->foot) {
            case 0:
            default:
                flag = 1;
                break;
            case 1:
                flag = 0x41;
                break;
            }
            MotionSetCore(em, &em->motion, EmMotion(em, 76), EmMotion(em, 154), 10, flag, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.seq_flag & 4) {
            Em2bAttackCk(em);
        }
        break;
    }
}

static void Em2b_R1_04(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 1;
            break;
        case 1:
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 85), EmMotion(em, 162), 10, flag, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.seq_flag & 4) {
            Em2bAttackCk(em);
        }
        break;
    }
}

static void Em2b_R1_05(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec* pos;
    float ang;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        wk->walk_mot = EmMotion(em, 32);
        wk->walk_mot_l = EmMotion(em, 33);
        wk->walk_mot_r = EmMotion(em, 34);
        wk->walk_seq = EmMotion(em, 105);
        wk->walk_seq_l = NULL;
        wk->walk_seq_r = NULL;
        switch (wk->foot) {
        case 0:
        default:
            wk->walk_flag = 0x41;
            break;
        case 1:
            wk->walk_flag = 1;
            break;
        }
        wk->aim_hokan = 10;
        wk->aim_frame = 0;
        ang = Muku(&em->pos, &wk->goal, em->ang.y, RAD(90.0f));
        wk->aim_rate = ang * (-255.0f / RAD(90.0f));
        if (wk->aim_rate > 255.0f) {
            wk->aim_rate = 255.0f;
        }
        if (wk->aim_rate < -255.0f) {
            wk->aim_rate = -255.0f;
        }
        wk->timer = 60;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            ang = Muku(&em->pos, &wk->goal, em->ang.y, RAD(90.0f)) * (-255.0f / RAD(90.0f));
            wk->aim_rate = wk->aim_rate * 0.9f + ang * 0.1f;
            if (wk->aim_rate > 255.0f) {
                wk->aim_rate = 255.0f;
            }
            if (wk->aim_rate < -255.0f) {
                wk->aim_rate = -255.0f;
            }
        }
        Em2bWalkMotionSet(em, wk->walk_mot, wk->walk_mot_l, wk->walk_mot_r, wk->walk_seq, wk->walk_seq_l, wk->walk_seq_r, wk->walk_flag);
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x14);
                Em2bAtkHitCk(em, &parts->world, &parts->older_world, 0);
                parts = em->getPartsPtr(0x15);
                Em2bAtkHitCk(em, &parts->world, &parts->older_world, 0);
                Em2bHouseBreak(em, &parts->world, 3000.0f);
            } else {
                parts = em->getPartsPtr(0x18);
                Em2bAtkHitCk(em, &parts->world, &parts->older_world, 0);
                parts = em->getPartsPtr(0x19);
                Em2bAtkHitCk(em, &parts->world, &parts->older_world, 0);
                Em2bHouseBreak(em, &parts->world, 3000.0f);
            }
        }
        if (em->motion.seq_flag & 2) {
            if (em->motion.flag & 0x40) {
                pos = &em->getPartsPtr(0x15)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 5, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                pos = &em->getPartsPtr(0x19)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 5, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if ((em->motion.seq_flag & 0x20) && wk->atk_hit) {
            em->r_no[2]++;
            break;
        }
        if ((em->motion.seq_flag & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 1;
            break;
        case 1:
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 44), EmMotion(em, 115), 30, flag, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
        }
        break;
    }
}

static void Em2b_R1_06(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec* pos;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 35), EmMotion(em, 106), 10, flag, 0);
        wk->atk_hit = 0;
        wk->field_0x744 = 1800;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
            } else {
                parts = em->getPartsPtr(0xA);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 1);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (em->motion.seq_flag & 2) {
            if (em->motion.flag & 0x40) {
                pos = &em->getPartsPtr(0x10)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                pos = &em->getPartsPtr(0xA)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
            break;
        }
        if ((em->motion.seq_flag & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_07(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = 1;
        if (wk->pl_ang_dir < 0.0f) {
            flag = 0x41;
        }
        switch (wk->foot) {
        case 0:
        default:
            mot = EmMotion(em, 69);
            seq = EmMotion(em, 147);
            break;
        case 1:
            mot = EmMotion(em, 70);
            seq = EmMotion(em, 148);
            break;
        }
        MotionSetCore(em, &em->motion, mot, seq, 10, flag, 0);
        switch (wk->foot) {
        case 0:
        default:
            if (em->motion.flag & 0x40) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x19, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x15, 0, 0, em, NULL);
            }
            break;
        case 1:
            if (em->motion.flag & 0x40) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1A, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x16, 0, 0, em, NULL);
            }
            break;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
            } else {
                parts = em->getPartsPtr(0xA);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 2);
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0xF);
            } else {
                parts = em->getPartsPtr(9);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 2);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
            break;
        }
        if ((em->motion.seq_flag & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_08(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = 1;
        if (wk->pl_ang_dir < 0.0f) {
            flag = 0x41;
        }
        switch (wk->foot) {
        case 0:
        default:
            mot = EmMotion(em, 67);
            seq = EmMotion(em, 145);
            break;
        case 1:
            mot = EmMotion(em, 68);
            seq = EmMotion(em, 146);
            break;
        }
        MotionSetCore(em, &em->motion, mot, seq, 10, flag, 0);
        switch (wk->foot) {
        case 0:
        default:
            if (em->motion.flag & 0x40) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x17, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x13, 0, 0, em, NULL);
            }
            break;
        case 1:
            if (em->motion.flag & 0x40) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x18, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x14, 0, 0, em, NULL);
            }
            break;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
            } else {
                parts = em->getPartsPtr(0xA);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 2);
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0xF);
            } else {
                parts = em->getPartsPtr(9);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 2);
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0xE);
            } else {
                parts = em->getPartsPtr(8);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 2);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
            break;
        }
        if ((em->motion.seq_flag & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_09(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec* pos;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (wk->goal_ang_dir < 0.0f) {
            switch (wk->foot) {
            case 0:
            default:
                em->r_no[3] = 0;
                MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 113), 10, 1, 0);
                break;
            case 1:
                em->r_no[3] = 1;
                MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 155), 10, 0x41, 0);
                break;
            }
        } else {
            switch (wk->foot) {
            case 0:
            default:
                MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 113), 10, 0x41, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 155), 10, 1, 0);
                break;
            }
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x18);
            } else {
                parts = em->getPartsPtr(0x14);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 4);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (MotionMove(em, NULL)) {
            if (wk->atk_hit) {
                wk->wait_time = 150;
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em2bNextAct(em);
            break;
        }
        if ((em->motion.seq_flag & 0x20) && wk->atk_hit && em->pl_dist > 4000.0f * 4000.0f && (Rnd() & 1)) {
            em->r_no[2]++;
            break;
        }
        if ((em->motion.seq_flag & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 43), EmMotion(em, 114), 10, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 88), EmMotion(em, 165), 10, flag, 0);
        }
        wk->atk_hit = 0;
        wk->timer = 15;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(1.40625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0xA);
            } else {
                parts = em->getPartsPtr(0x10);
            }
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 1);
            Em2bHouseBreak(em, &parts->world, 3000.0f);
        }
        if (em->motion.seq_flag & 2) {
            if (em->motion.flag & 0x40) {
                pos = &em->getPartsPtr(0xA)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                pos = &em->getPartsPtr(0x10)->world;
                EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 5, 0, 0, NULL, NULL);
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
        }
        break;
    }
}

static void Em2b_R1_0A(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    u32 flag;
    int end;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 71), EmMotion(em, 149), 10, flag, 0);
        wk->atk_hit = 0;
        wk->rush_wait = 1800;
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x100;
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        end = MotionMove(em, NULL);
        if (em->motion.seq_flag & 1) {
            pos0 = em->pos;
            pos1 = em->old_pos;
            pos0.y += 500.0f;
            pos1.y += 500.0f;
            Em2bAtkHitCk(em, &pos0, &pos1, 5);
            Em2bBreakCk(em, &em->pos, 3500.0f);
        }
        if (end) {
            em->r_no[2]++;
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x45;
            break;
        case 1:
            flag = 5;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 72), EmMotion(em, 150), 10, flag, 0);
        wk->stop_count = 0;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x100;
        MotionMove(em, NULL);
        if (em->motion.seq_flag & 1) {
            pos0 = em->pos;
            pos1 = em->old_pos;
            pos0.y += 500.0f;
            pos1.y += 500.0f;
            Em2bAtkHitCk(em, &pos0, &pos1, 5);
            Em2bBreakCk(em, &em->pos, 3500.0f);
        }
        if (wk->stop_count >= 3) {
            em->r_no[2]++;
            break;
        }
        pos0.x = 0.0f;
        pos0.y = 500.0f;
        pos0.z = 0.0f;
        pos1.x = 0.0f;
        pos1.y = 500.0f;
        pos1.z = 3000.0f;
        PSMTXMultVec(em->mat, &pos0, &pos0);
        PSMTXMultVec(em->mat, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            em->r_no[2]++;
            break;
        }
        pos0.x = 1000.0f;
        pos0.y = 500.0f;
        pos0.z = 0.0f;
        pos1.x = 1000.0f;
        pos1.y = 500.0f;
        pos1.z = 3000.0f;
        PSMTXMultVec(em->mat, &pos0, &pos0);
        PSMTXMultVec(em->mat, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            em->r_no[2]++;
            break;
        }
        pos0.x = -1000.0f;
        pos0.y = 500.0f;
        pos0.z = 0.0f;
        pos1.x = -1000.0f;
        pos1.y = 500.0f;
        pos1.z = 3000.0f;
        PSMTXMultVec(em->mat, &pos0, &pos0);
        PSMTXMultVec(em->mat, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            em->r_no[2]++;
            break;
        }
        break;
    case 4:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 73), EmMotion(em, 151), 10, flag, 0);
        wk->atk_hit = 0;
        wk->stop_count = 0;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0xE, 0, 0, em, NULL);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            Em2bAttackEnd(em, wk);
        }
        break;
    }
    if (Em2bFootHitCk(em)) {
        ActBtn.set((ACTION_TYPE)0x25, SCE_PRIORITY_11, (void*)Em2bActEscape, em, 1, (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_CALL, NULL);
    }
}

static void Em2b_R1_0B(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec* pos;
    u32 flag;

    if (em->r_no[2] == 0 && !(wk->flag & 0x20)) {
        wk->flag |= 0x20;
        em->r_no[2] = 2;
    }
    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 37), EmMotion(em, 108), 10, flag, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            if (wk->house_point) {
                em->ang.y += Muku(&em->pos, &wk->house_point->pos, em->ang.y, RAD(5.625f));
            }
        }
        if (em->motion.seq_flag & 1) {
            parts = em->getPartsPtr(0x10);
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 1);
            parts = em->getPartsPtr(0xA);
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 1);
        }
        if (em->motion.seq_flag & 2) {
            if (wk->house_point) {
                if (pG->room_no == 0x119) {
                    if (wk->house_point->param0 == 0) {
                        switch (wk->house_point->kind) {
                        case 0:
                            RMF_ON(RMF_BREAK_HUT_0);
                            RMF_ON(RMF_CRACK_HUT_0);
                            break;
                        case 1:
                            RMF_ON(RMF_BREAK_HUT_1);
                            RMF_ON(RMF_CRACK_HUT_1);
                            break;
                        case 2:
                            RMF_ON(RMF_BREAK_HUT_2);
                            RMF_ON(RMF_CRACK_HUT_2);
                            break;
                        }
                    } else {
                        switch (wk->house_point->kind) {
                        case 0:
                            RMF_ON(RMF_BREAK_HUT_0);
                            break;
                        case 1:
                            RMF_ON(RMF_BREAK_HUT_1);
                            break;
                        case 2:
                            RMF_ON(RMF_BREAK_HUT_2);
                            break;
                        }
                    }
                }
                wk->house_point->param0 = 3;
                wk->house_point = NULL;
            }
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
                pos = &parts->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                parts = em->getPartsPtr(0xA);
                pos = &parts->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
            if (pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
                if (SQ_DIST(&pPL->pos, &parts->world) < 6000.0f * 6000.0f) {
                    PlSetDamage(9, 0, 0);
                }
            }
        }
        if (em->motion.seq_frame > 72.7f && em->motion.seq_frame < 73.3f) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1B, 0, 0, em, NULL);
        }
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 91), EmMotion(em, 168), 10, flag, 0);
        wk->atk_hit = 0;
        wk->timer = 10;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            if (wk->house_point) {
                em->ang.y += Muku(&em->pos, &wk->house_point->pos, em->ang.y, RAD(5.625f));
            }
        }
        if (em->motion.seq_flag & 1) {
            parts = em->getPartsPtr(0x10);
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 1);
            parts = em->getPartsPtr(0xA);
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 1);
        }
        if (em->motion.seq_flag & 2) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1B, 0, 0, em, NULL);
            if (wk->house_point) {
                if (pG->room_no == 0x119) {
                    if (wk->house_point->param0 == 0) {
                        switch (wk->house_point->kind) {
                        case 0:
                            RMF_ON(RMF_BREAK_HUT_0);
                            RMF_ON(RMF_CRACK_HUT_0);
                            break;
                        case 1:
                            RMF_ON(RMF_BREAK_HUT_1);
                            RMF_ON(RMF_CRACK_HUT_1);
                            break;
                        case 2:
                            RMF_ON(RMF_BREAK_HUT_2);
                            RMF_ON(RMF_CRACK_HUT_2);
                            break;
                        }
                    } else {
                        switch (wk->house_point->kind) {
                        case 0:
                            RMF_ON(RMF_BREAK_HUT_0);
                            break;
                        case 1:
                            RMF_ON(RMF_BREAK_HUT_1);
                            break;
                        case 2:
                            RMF_ON(RMF_BREAK_HUT_2);
                            break;
                        }
                    }
                }
                wk->house_point->param0 = 3;
                wk->house_point = NULL;
            }
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
                pos = &parts->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                parts = em->getPartsPtr(0xA);
                pos = &parts->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
            if (pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
                if (SQ_DIST(&pPL->pos, &parts->world) < 6000.0f * 6000.0f) {
                    PlSetDamage(9, 0, 0);
                }
            }
        }
        if (em->motion.seq_flag & 0x10) {
            if (wk->house_point) {
                switch (wk->house_point->kind) {
                case 0:
                    RMF_ON(RMF_CRACK_HUT_0);
                    break;
                case 1:
                    RMF_ON(RMF_CRACK_HUT_1);
                    break;
                case 2:
                    RMF_ON(RMF_CRACK_HUT_2);
                    break;
                }
                wk->house_point->param0 = 1;
            }
            if (em->motion.flag & 0x40) {
                pos = &em->getPartsPtr(0x10)->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                pos = &em->getPartsPtr(0xA)->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->house_point) {
                if (SQ_DIST_XZ(&pPL->pos, &wk->house_point->pos) < 1500.0f * 1500.0f) {
                    em->r_no[2] = 0;
                    break;
                }
                wk->house_point = NULL;
            }
            Em2bNextAct(em);
            break;
        }
        if ((em->motion.seq_flag & 4) && wk->house_point) {
            if (SQ_DIST_XZ(&pPL->pos, &wk->house_point->pos) < 1500.0f * 1500.0f) {
                em->r_no[2] = 0;
            }
        }
        break;
    }
}

static void Em2b_R1_0C(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 37), EmMotion(em, 108), 10, flag, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            if (wk->house_point) {
                em->ang.y += Muku(&em->pos, &wk->house_point->pos, em->ang.y, RAD(5.625f));
            }
        }
        if (em->motion.seq_flag & 1) {
            parts = em->getPartsPtr(0x10);
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 1);
            parts = em->getPartsPtr(0xA);
            Em2bAtkHitCk(em, &parts->world, &parts->older_world, 1);
        }
        if (em->motion.seq_flag & 2) {
            Em2bBreakCk(em, &em->getPartsPtr(0xA)->world, 1000.0f);
            Em2bBreakCk(em, &em->getPartsPtr(0x10)->world, 1000.0f);
            if (em->motion.flag & 0x40) {
                Vec* pos = &em->getPartsPtr(0x10)->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            } else {
                Vec* pos = &em->getPartsPtr(0xA)->world;
                Em2bQuake(pos);
                SndCall(8, 7, pos, em->id, 0, em);
                Em2bDummyCk(em, pos);
            }
        }
        if (em->motion.seq_frame > 72.7f && em->motion.seq_frame < 73.3f) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1B, 0, 0, em, NULL);
        }
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_0D(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cEmTree* tree = wk->tree;
    cParts* parts;
    Vec move;
    Mtx m;
    Vec pos;
    float ang;

    switch (em->r_no[2]) {
    case 0:
        wk->tree = wk->near_tree;
        wk->near_tree = NULL;
        tree = wk->tree;
        em->ang.y = GetXZAngle(&em->pos, &tree->pos);
        parts = tree->getPartsPtr(1);
        ang = Muku2(tree->ang.y, em->ang.y, PI);
        tree->ang.y += ang;
        parts->ang.y -= ang;
        PSMTXRotRad(m, 'y', tree->ang.y);
        TransMatrix(m, tree->pos);
        pos.x = 534.86f;
        pos.y = 0.0f;
        pos.z = -2875.88f;
        PSMTXMultVec(m, &pos, &pos);
        PSVECSubtract(&pos, &em->pos, &wk->move_rest);
        tree->atari_info.flag &= ~0x200;
        MotionSetCore(tree, &tree->motion, EmMotion(em, 174), NULL, 0, 1, 0);
        tree->setCatch();
        MotionSetCore(em, &em->motion, EmMotion(em, 38), EmMotion(em, 109), 10, 1, 0);
        wk->foot = 0;
        EstSet(tree, 0xFFFFFFFF, NULL, NULL, 1, 6, 0, 0, tree, NULL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 9, 0, 0, em, NULL);
        wk->flag &= ~0x200;
        wk->work_vec0 = em->pos;
        em->r_no[2]++;
    case 1:
        if (tree) {
            PSVECSubtract(&em->pos, &wk->work_vec0, &move);
            move.y = 0.0f;
            PSVECAdd(&tree->pos, &move, &tree->pos);
        }
        PSVECScale(&wk->move_rest, &pos, 0.1f);
        PSVECAdd(&em->pos, &pos, &em->pos);
        PSVECSubtract(&wk->move_rest, &pos, &wk->move_rest);
        if (MotionMove(em, NULL)) {
            MotionSetCore(tree, &tree->motion, EmMotion(em, 175), NULL, 0, 1, 0);
            tree->pos.x = 0.0f;
            tree->pos.y = 0.0f;
            tree->pos.z = 0.0f;
            tree->ang.x = 0.0f;
            tree->ang.y = 0.0f;
            tree->ang.z = 0.0f;
            tree->setParent(em, 0x10, 0);
            Em2bNextAct(em);
            break;
        }
        wk->work_vec0 = em->pos;
        break;
    }
}

static void Em2b_R1_0E(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cEmTree* tree = wk->tree;
    cParts* parts;
    Vec pos;
    int hit;
    int hit_house;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (wk->goal_ang > RAD(90.0f)) {
            MotionSetCore(tree, &tree->motion, EmMotion(em, 178), NULL, 0, 0, 0);
            MotionSetCore(em, &em->motion, EmMotion(em, 87), EmMotion(em, 164), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0xD, 0, 0, em, NULL);
        } else {
            MotionSetCore(tree, &tree->motion, EmMotion(em, 177), NULL, 0, 0, 0);
            MotionSetCore(em, &em->motion, EmMotion(em, 86), EmMotion(em, 163), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 7, 0, 0, em, NULL);
        }
        wk->atk_hit = 0;
        wk->timer = 126;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.seq_flag & 1) {
            hit = Em2bTreeHitPl(em);
            hit_house = Em2bTreeHitHouse(em);
            if ((hit || hit_house) && tree->hp > 1) {
                tree->hp = 1;
                parts = wk->tree->getPartsPtr(2);
                parts->sca.x = 0.0f;
                parts->sca.y = 0.0f;
                parts->sca.z = 0.0f;
                EstSet(tree, 0xFFFFFFFF, NULL, NULL, 1, 0xA, 0, 0, tree, NULL);
                wk->flag |= 0x200;
            }
            em->em_flag |= 4;
        }
        if (em->motion.seq_flag & 4) {
            ActBtn.set((ACTION_TYPE)0x13, SCE_PRIORITY_11, (void*)Em2bActEscape2, em, 1, (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_CALL, NULL);
        }
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                if (wk->flag & 0x200) {
                    EstSet(tree, 0xFFFFFFFF, NULL, NULL, 1, 0xE, 0, 0, tree, NULL);
                } else {
                    EstSet(tree, 0xFFFFFFFF, NULL, NULL, 1, 0xD, 0, 0, tree, NULL);
                }
                SndCall(8, 0x31, &tree->pos, em->id, 0, tree);
                tree->setLost();
                wk->tree = NULL;
            }
        }
        if ((em->motion.seq_flag & 2) && tree) {
            pos = tree->getPartsPtr(0)->world;
            pos.y = em->pos.y;
            tree->clearParent();
            tree->pos = pos;
            tree->ang.y = em->ang.y;
            MotionSetCore(tree, &tree->motion, EmMotion(em, 179), NULL, 0, 1, 0);
        }
        break;
    }
}

static void Em2b_R1_0F(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 40), EmMotion(em, 111), 10, 1, 0);
        wk->rock_point = NULL;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 8, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.seq_flag & 1) {
            pos.x = -317.33f;
            pos.y = -10.73f;
            pos.z = 627.24f;
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            wk->rock = SetRock(DataAdr(em->motion_data, 21), DataAdr(em->motion_data, 22), &pos, &ang, 0);
            if (wk->rock) {
                wk->rock->setParent(em, 0xA, 0);
            }
        }
        break;
    }
}

static void Em2b_R1_10(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    ATK_INFO* atk;
    Mtx m;
    Vec speed;
    float ang;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 84), EmMotion(em, 161), 10, 1, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        if (em->motion.seq_flag & 1) {
            em->em_flag |= 4;
            if (wk->rock) {
                parts = em->getPartsPtr(0xA);
                if ((wk->flag & 4) && wk->dog) {
                    ang = GetXZAngle(&parts->world, &wk->dog->pos);
                } else {
                    ang = GetXZAngle(&parts->world, &pPL->pos);
                }
                ang = Muku2(em->ang.y, ang, RAD(45.0f)) + em->ang.y;
                ang = LIMIT_ANGLE(ang);
                PSMTXRotRad(m, 'y', ang);
                speed.x = 0.0f;
                speed.y = 100.0f;
                speed.z = 400.0f;
                PSMTXMultVecSR(m, &speed, &speed);
                atk = &Em2b_rock_atk;
                if (pG->pl_life > 1) {
                    atk->flag |= 4;
                } else {
                    atk->flag &= ~4;
                }
                wk->rock->setThrow(&speed, atk);
                wk->rock->setSeFall(8, 0xA, em->id);
                wk->rock->setEffFall(1, 7);
                wk->rock = NULL;
            }
        }
        break;
    }
}

static void Em2b_R1_11(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    u32 flag;
    float dist;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        wk->foot = 1;
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        if (Em2bBehindCk(em) && wk->goal_dist < 4000.0f * 4000.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 80), EmMotion(em, 158), 10, flag, 0);
        } else if (wk->goal_ang < RAD(90.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 123), 10, flag, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 80), EmMotion(em, 158), 10, flag, 0);
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
            break;
        }
        em->partsWorldCalc();
        if (em->motion.seq_flag & 1) {
            em->em_flag |= 4;
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(0x10);
            } else {
                parts = em->getPartsPtr(0xA);
            }
            Em2bHouseBreak(em, &parts->world, 3000.0f);
            if (wk->atk_hit == 0) {
                pos = pPL->pos;
                pos.y += 1000.0f;
                dist = SQ_DIST(&parts->world, &pos);
                if (dist < 2000.0f * 2000.0f && !pPL->dmg_info.isDamage()) {
                    PlSetFace(1);
                    pPL->dmg_info.time = 2;
                    SetPlDamage(em, Em2bPlCatch);
                    SndCall(8, 0x24, &parts->world, em->id, 0, em);
                    VibSetData(DataAdr(pG->core_data, 7), 11, 1);
                    wk->atk_hit = 1;
                }
                if (wk->atk_hit == 0 && pSUB && pG->sub_life > 0) {
                    pos = pSUB->pos;
                    pos.y += 1000.0f;
                    dist = SQ_DIST(&parts->world, &pos);
                    if (dist < 2000.0f * 2000.0f) {
                        SubCharSetFace(1);
                        SetSubDamage(em, Em2bSubCatch);
                        LifeDownSet2(pSUB, 300, 0, 1);
                        SndCall(8, 0x24, &parts->world, em->id, 0, em);
                        wk->atk_hit = 2;
                    }
                }
            }
        }
        if (em->motion.seq_flag & 0x20) {
            if (wk->atk_hit == 1) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->atk_hit == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x13;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if ((em->motion.seq_flag & 4) && wk->atk_hit == 0) {
            Em2bNextAct(em);
            break;
        }
        break;
    }
    if (wk->atk_hit) {
        em->em_flag |= 8;
    }
}

static void Em2b_R1_12(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        Em2bCatchPos(em);
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 57), EmMotion(em, 124), 0, flag, 0);
        PlSetFace(1);
        SetPlDamage(em, Em2bPlSqueeze);
        PlGachaInit();
        wk->timer = 70;
        wk->work0 = 0;
        STA_ON(STATUS_FLAG_23);
        pPL->setNoSuspend(1);
        em->setNoSuspend(1);
        STA_ON(STATUS_FLAG_46);
        GameAddPoint(LVADD_2);
        em->r_no[2]++;
    case 1:
        em->em_flag |= 8;
        if (wk->timer) {
            wk->timer--;
        } else {
            if (wk->work0) {
                wk->work0--;
            } else {
                wk->work0 = 4;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x12, 1, wk->catch_eff_kind, em, NULL);
            }
            LifeDownSet2(pPL, 15, 0, 1);
            if (pG->pl_life > 1) {
                PlGachaMove();
            }
            if (pG->pl_life <= 1) {
                pG->pl_life = 0;
                em->r_no[2] = 4;
                MotionMove(em, NULL);
                break;
            }
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            if (pG->pl_life <= 1) {
                pG->pl_life = 0;
                em->r_no[2] = 4;
            } else {
                em->r_no[2] = 2;
            }
            break;
        }
        if (PlGachaGet() > 30) {
            em->r_no[2] = 2;
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 58), EmMotion(em, 125), 10, flag, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x10, 1, wk->catch_eff_kind, em, NULL);
        wk->dmg_sum += 200;
        STA_OFF(STATUS_FLAG_23);
        pPL->setNoSuspend(0);
        em->setNoSuspend(0);
        STA_OFF(STATUS_FLAG_46);
        em->atari_info.on();
        wk->timer = 60;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            em->em_flag |= 8;
        }
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    case 4:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 59), EmMotion(em, 126), 10, flag, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x23, 0, 0, em, NULL);
        em->atari_info.on();
        STA_OFF(STATUS_FLAG_23);
        pPL->setNoSuspend(0);
        em->setNoSuspend(0);
        STA_OFF(STATUS_FLAG_46);
        em->r_no[2]++;
    case 5:
        em->em_flag |= 8;
        MotionMove(em, NULL);
        break;
    }
}

/* The player in the hand of the giant. */
static void Em2bPlCatch(cPlayer* pl)
{
    cParts* parts;
    Vec pos;
    Vec ang;

    pl->motion_data = pl->catch_em->motion_data;
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 190), NULL, 0, 0, 0);
        pl->be_flag &= ~BE_FOOT_SHADOW;
        PlSetDamageSe(9);
        pl->work_vec = pl->pos;
        pl->work_f = pl->ang.y;
        pl->r_no[2]++;
    case 1:
        parts = pl->catch_em->getPartsPtr(0xA);
        ang.x = -0.05022185f;
        ang.y = 1.9358388f;
        ang.z = -0.4252966f;
        pos.x = -356.28f;
        pos.y = 162.87f;
        pos.z = 543.85f;
        RotMatrix(pl->mat, ang);
        TransMatrix(pl->mat, pos);
        ScaleMatrix(pl->mat, pl->sca);
        PSMTXConcat(parts->mat, pl->mat, pl->mat);
        pl->pos.x = pl->mat[3][0];
        pl->pos.y = pl->mat[3][1];
        pl->pos.z = pl->mat[3][2];
        pl->motion.state |= 0x40000000;
        PSMTXMultVec(parts->mat, &pos, &pl->pos);
        PSVECSubtract(&pl->pos, &pl->catch_em->pos, &pos);
        pl->ang.x = 0.0f;
        pl->ang.y = Vu0Atan2f(pos.x, pos.z);
        pl->ang.z = 0.0f;
        if (pSUB && pSUB->pos.y > pl->catch_em->pos.y) {
            pSUB->pos.y = pl->catch_em->pos.y;
        }
        MotionMove(pl, NULL);
        break;
    }
    pl->partsWorldCalc();
    Em2bCameraInit((cEm2b*)pl->catch_em, 1.0f);
    if (pl->catch_em->hp <= 0 && pPL->r_no[3] == 0) {
        pl->be_flag |= BE_FOOT_SHADOW;
        pl->pos = pl->work_vec;
        pl->ang.y = pl->work_f;
        pl->motion.state &= ~0x40000000;
        RotMatrix(pl->mat, pl->ang);
        TransMatrix(pl->mat, pl->pos);
        ScaleMatrix(pl->mat, pl->sca);
        EndPlDamage();
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em2bPlSqueeze(cPlayer* pl)
{
    Vec pos;

    STA_ON(STATUS_FLAG_30);
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        pl->motion.state &= ~0x40000000;
        pos.x = 1436.08f;
        pos.y = 0.0f;
        pos.z = 89.52f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
        pl->wep->setTrans(0, 0);
        Em2b_pl_wep = (cObjWep*)ObjMgr.cManager<cObj>::create(cObjMgr::ID_WEP);
        if (Em2b_pl_wep) {
            Em2b_pl_wep->modelInit(DataAdr(pl->motion_data, 24), DataAdr(pl->motion_data, 23));
            Em2b_pl_wep->atari_info.flag &= ~0x300;
            Em2b_pl_wep->parts->parent = pPL->getPartsPtr(10);
            Em2b_pl_wep->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
            Em2b_pl_wep->parent_model = pPL;
            Em2b_pl_wep->setNoSuspend(1);
            Em2b_pl_wep->getPartsPtr(1)->ang.y = PI;
        }
        pl->atari_info.off();
        pl->mot_hokan = 0;
        pl->mot_frame = 0;
        pl->mot_blend = 0.0f;
        pl->r_no[2]++;
    case 1:
        pl->mot_blend = PlGachaGet() * (1.0f / 30.0f) * 255.0f;
        if (pl->mot_blend > 255.0f) {
            pl->mot_blend = 255.0f;
        }
        Em2bPlMotionSet(pl, EmMotion(pl, 186), EmMotion(pl, 189), NULL, NULL);
        MotionMove(pl, NULL);
        pl->r_no[2] = pPL->catch_em->r_no[2];
        if (pl->motion.seq_frame > 77.7f && pl->motion.seq_frame < 78.3f) {
            pl->work0 = SndCall(8, 0x28, &pl->getPartsPtr(0)->world, pl->catch_em->id, 0, pl);
            VibSetData(DataAdr(pG->core_data, 7), 12, 1);
        }
        break;
    case 2:
        pos.x = -297.16f;
        pos.y = 0.0f;
        pos.z = 1962.04f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 187), NULL, 0, 1, 0);
        VibSetClearType(1);
        SndStop(pl->work0, 0);
        PlSetDamageSe(16);
        pl->r_no[2]++;
    case 3:
        if (pl->motion.seq_frame > 60.7f && pl->motion.seq_frame < 61.3f) {
            SndCall(5, 5, &pl->parts->world, pl->id, 0, pl);
        }
        if (MotionMove(pl, NULL)) {
            if (Em2b_pl_wep) {
                ObjMgr.destroy(Em2b_pl_wep);
                Em2b_pl_wep = NULL;
            }
            pl->wep->setTrans(1, 0);
            pl->be_flag |= BE_FOOT_SHADOW;
            EndPlDamage();
            break;
        }
        if (pSUB && pSUB->pos.y > pl->pos.y) {
            pSUB->pos.y = pl->pos.y;
        }
        break;
    case 4:
        pos.x = -205.49f;
        pos.y = 0.0f;
        pos.z = 2179.72f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 188), NULL, 0, 1, 0);
        pG->pl_life = 0;
        PlSetDamageSe(10);
        VibSetClearType(1);
        pl->r_no[2]++;
    case 5:
        MotionMove(pl, NULL);
        if (pl->motion.seq_frame > 63.7f && pl->motion.seq_frame < 64.3f) {
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        if (pSUB && pSUB->pos.y > pl->pos.y) {
            pSUB->pos.y = pl->pos.y;
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em2b_R1_13(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 74), EmMotion(em, 152), 0, flag, 0);
        SubCharSetFace(1);
        SetSubDamage(em, Em2bSubSqueeze);
        if (pG->sub_costume != 2) {
            GameAddPoint(LVADD_2);
        }
        wk->release_dmg = 100;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 4;
            break;
        }
        if (pG->sub_life <= 1) {
            em->em_flag |= 8;
        }
        if (em->motion.seq_flag & 1) {
            LifeDownSet2(pSUB, 15, 0, 1);
            if (pG->sub_life <= 1) {
                em->em_flag |= 8;
                em->r_no[2]++;
                break;
            }
        }
        if (!(em->em_flag & 8) && pG->sub_life > 1 && wk->release_dmg <= 0) {
            em->r_no[2] = 4;
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 92), EmMotion(em, 169), 0, flag, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x24, 0, 0, em, NULL);
        em->r_no[2]++;
    case 3:
        em->em_flag |= 8;
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 4:
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 75), EmMotion(em, 153), 10, flag, 0);
        SubCharSetFace(1);
        SetSubDamage(em, Em2bSubDrop);
        wk->sub_wait = 450;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* The partner in the hand of the giant. */
static void Em2bSubCatch()
{
    cSubChar* sub = (cSubChar*)pSUB;
    cParts* parts;
    Vec pos;
    Vec ang;

    sub->motion_data = sub->catch_em->motion_data;
    sub->dmg_info.time = 2;
    STA_ON(STATUS_FLAG_42);
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.flag &= ~0x300;
        sub->atari_info.off();
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 209), NULL, 0, 0, 0);
        sub->be_flag &= ~BE_FOOT_SHADOW;
        sub->snd_id = SndCall(8, 3, &sub->parts->world, sub->id, 0, sub);
        sub->r_no[2]++;
    case 1:
        parts = sub->catch_em->getPartsPtr(0xA);
        ang.x = -0.05022185f;
        ang.y = 1.9358388f;
        ang.z = -0.4252966f;
        pos.x = -356.28f;
        pos.y = 162.87f;
        pos.z = 543.85f;
        RotMatrix(sub->mat, ang);
        TransMatrix(sub->mat, pos);
        ScaleMatrix(sub->mat, sub->sca);
        PSMTXConcat(parts->mat, sub->mat, sub->mat);
        sub->motion.state |= 0x40000000;
        PSMTXMultVec(parts->mat, &pos, &sub->pos);
        PSVECSubtract(&sub->pos, &sub->catch_em->pos, &pos);
        sub->ang.x = 0.0f;
        sub->ang.y = Vu0Atan2f(pos.x, pos.z);
        sub->ang.z = 0.0f;
        MotionMove(sub, NULL);
        if (sub->catch_em->hp <= 0) {
            SetSubDamage(sub->catch_em, Em2bSubDrop);
        }
        break;
    }
    sub->motion_data = sub->org_motion_data;
}

/* The giant presses the partner. */
static void Em2bSubSqueeze()
{
    cSubChar* sub = (cSubChar*)pSUB;
    Vec pos;

    STA_ON(STATUS_FLAG_42);
    sub->motion_data = sub->catch_em->motion_data;
    sub->dmg_info.time = 2;
    switch (sub->r_no[2]) {
    case 0:
        sub->motion.state &= ~0x40000000;
        sub->atari_info.off();
        pos.x = 1271.0f;
        pos.y = 0.0f;
        pos.z = 478.77f;
        sub->ang.x = 0.0f;
        sub->ang.y = sub->catch_em->ang.y + PI;
        sub->ang.z = 0.0f;
        LIMIT_ANGLE(sub->ang.y);
        PSMTXMultVec(sub->catch_em->mat, &pos, &sub->pos);
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 210), NULL, 0, 1, 0);
        sub->work0 = 0;
        sub->r_no[2]++;
    case 1:
        MotionMove(sub, NULL);
        sub->r_no[2] = sub->catch_em->r_no[2];
        sub->work0++;
        if (sub->work0 >= 60) {
            sub->work0 = 0;
            sub->snd_id = SndCall(8, 0xE, &sub->parts->world, sub->id, 0, sub);
        }
        if (sub->catch_em->r_no[0] != 1 && sub->catch_em->r_no[1] != 0x13) {
            SetSubDamage(sub->catch_em, Em2bSubDrop);
        }
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 212), NULL, 0, 1, 0);
        sub->work0 = 67;
        sub->r_no[2]++;
    case 3:
        MotionMove(sub, NULL);
        if (sub->work0) {
            sub->work0--;
            if (sub->work0 == 0) {
                pG->sub_life = 0;
            }
        }
        if (pG->sub_life > 0) {
            if (sub->catch_em->r_no[0] != 1 && sub->catch_em->r_no[1] != 0x13) {
                SetSubDamage(sub->catch_em, Em2bSubDrop);
            }
        }
        break;
    case 4:
        MotionMove(sub, NULL);
        if (pG->sub_life > 0) {
            if (sub->catch_em->r_no[0] != 1 && sub->catch_em->r_no[1] != 0x13) {
                SetSubDamage(sub->catch_em, Em2bSubDrop);
            }
        }
        break;
    }
    sub->motion_data = sub->org_motion_data;
}

/* The partner falls out of the hand. */
static void Em2bSubDrop()
{
    cSubChar* sub = (cSubChar*)pSUB;
    Vec pos;

    sub->motion_data = sub->catch_em->motion_data;
    STA_ON(STATUS_FLAG_42);
    switch (sub->r_no[2]) {
    case 0:
        sub->motion.state &= ~0x40000000;
        pos.x = -284.0f;
        pos.y = 0.0f;
        pos.z = 2067.51f;
        sub->ang.x = 0.0f;
        sub->ang.y = sub->catch_em->ang.y + PI;
        sub->ang.z = 0.0f;
        LIMIT_ANGLE(sub->ang.y);
        PSMTXMultVec(sub->catch_em->mat, &pos, &sub->pos);
        sub->dmg_info.time = 30;
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 211), NULL, 0, 1, 0);
        sub->r_no[2]++;
    case 1:
        if (sub->motion.seq_frame > 17.7f && sub->motion.seq_frame < 18.3f) {
            sub->snd_id = SndCall(8, 4, &sub->parts->world, sub->id, 0, sub);
            sub->snd_id = SndCall(5, 5, &sub->parts->world, sub->id, 0, sub);
            if (pG->sub_costume == 2) {
                SndCall(5, 0xB, &sub->parts->world, sub->id, 0, sub);
                SndCall(8, 0x45, &sub->parts->world, sub->id, 0, sub);
            }
        }
        if (MotionMove(sub, NULL)) {
            sub->be_flag |= BE_FOOT_SHADOW;
            EndSubDamage();
        }
        break;
    }
    sub->motion_data = sub->org_motion_data;
}

static void Em2b_R1_15(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        Em2bYaguraCk(em);
        switch (wk->foot) {
        case 0:
        default:
            flag = 0x41;
            break;
        case 1:
            flag = 1;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 229), NULL, 10, flag, 0);
        wk->atk_hit = 0;
        wk->timer = 15;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.seq_frame > 44.7f && em->motion.seq_frame < 45.3f) {
            Em2bYaguraShake(em);
            if (wk->yagura) {
                wk->yagura->setVib();
            }
            SndCall(6, 0xC, &em->getPartsPtr(0)->world, 0, 0, em);
        }
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_16(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);
    float dist;

    switch (em->r_no[2]) {
    case 0:
        em->pos = R224CenterPos;
        if (pG->room_no == 0x224) {
            TEXBLEND_TBL* tbl = &wk->tex_blend;

            if (wk->tex_render) {
                em->model_info->setTexBlendTbl(tbl);
                em->model_info->setBlendRatio(0xFF);
                em->model_info->setBlendType((TEXANM_BLND_TYPE)2);
                if (wk->add_model) {
                    wk->add_model->setTexBlendTbl(tbl);
                    wk->add_model->setBlendRatio(0xFF);
                    wk->add_model->setBlendType((TEXANM_BLND_TYPE)2);
                }
            }
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionSetCore(em, &em->motion, EmMotion(em, 230), EmMotion(em, 231), 0, 1, 0);
        MotionMove(em, NULL);
        if (!(pG->room_flag[0] & 0x80000000)) { /* RMF_LID_OPEN */
            em->r_no[2] = 4;
            break;
        }
        if (pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
            dist = SQ_DIST_XZ(&pPL->pos, &R224CenterPos);
            if (dist < 8000.0f * 8000.0f) {
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 230), EmMotion(em, 231), 0, 1, 0);
        wk->atk_hit = 0;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x1D, 0, 0, em, NULL);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        if (em->motion.seq_flag & 4) {
            SndCall(6, 0xD, &parts->world, 0, 0, em);
        }
        if (em->motion.seq_flag & 2) {
            SndCall(6, 0xE, &parts->world, 0, 0, em);
        }
        if (pG->pl_life > 0 && !pPL->dmg_info.isDamage() && (em->motion.seq_flag & 1) && !wk->atk_hit) {
            cParts* hand = em->getPartsPtr(10);
            Vec pos = pPL->pos;

            dist = SQ_DIST_XZ(&hand->world, &pos);
            if (dist < 1500.0f * 1500.0f && !pPL->dmg_info.isDamage()) {
                pPL->dmg_info.time = 0x80;
                pG->pl_life = 0;
                PlSetFace(1);
                SetPlDamage(em, Em2bPlCatch);
                pPL->r_no[3] = 1;
                SndCall(8, 0x24, &hand->world, em->id, 0, em);
                VibSetData(DataAdr(pG->core_data, 7), 11, 1);
                wk->atk_hit = 1;
            }
        }
        break;
    case 4:
        break;
    }
}

/* The blow against the tower: who stands on it is thrown down. */
static void Em2bYaguraShake(cEm2b* em)
{
    if (pPL->dmg_info.isDamage()) {
        return;
    }
    if (pG->pl_life <= 0) {
        return;
    }
    if (pPL->pos.y < em->pos.y + 2000.0f) {
        return;
    }
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
    SetPlDamage(em, Em2bPlYaguraFall);
}

static void Em2bPlYaguraFall(cPlayer* pl)
{
    float floor;

    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 234), NULL, 3, 0x201, 0);
        pl->atari_info.off();
        if (pG->pl_life > 0) {
            PlSetDamageSe(0);
        } else {
            PlSetDamageSe(13);
        }
        pl->work0 = 62;
        pl->work1 = 40;
        pl->r_no[2]++;
    case 1:
        pl->ang.y += Muku2(pl->ang.y, -2.18f, RAD(11.25f));
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        if (pl->work1) {
            pl->work1--;
            Flg_on(pG->room_flag, RMF_AT_WIRE);
        }
        if (pl->work0) {
            pl->work0--;
        } else {
            floor = SatMgr.getFloor(&pl->pos, NULL, pl->old_pos.y - pl->pos.y + 2000.0f, 100000.0f, 0);
            if (pl->pos.y < floor) {
                pl->pos.y = floor;
                if (pl->motion.seq_frame > 63.7f && pl->motion.seq_frame < 64.3f) {
                    VibSetData(DataAdr(pG->core_data, 7), 11, 1);
                }
                MotionSetCore(pl, &pl->motion, EmMotion(pl, 233), NULL, 3, 1, 0);
                MotionMove(pl, NULL);
                pl->r_no[2]++;
                break;
            }
        }
        MotionMove(pl, NULL);
        break;
    case 2:
        LifeDownSet(pPL, 500, 0);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 233), NULL, 3, 1, 0);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                pl->atari_info.on();
                pPL->setRno(1, 0, 10, 0);
            }
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em2b_R0_Damage(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2b_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em2b_R1_Dm_00(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    ATK_INFO* atk;
    u32 flag;

    wk->flag |= 0x4000;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        if (!(wk->flag & 0x1000) && pG->room_no == 0x119) {
            MotionSetCore(em, &em->motion, EmMotion(em, 45), EmMotion(em, 116), 30, flag, 100);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 45), EmMotion(em, 116), 30, flag, 0);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0xA, 0, 0, em, NULL);
        if (wk->rock) {
            atk = &Em2b_rock_atk;
            if (pG->pl_life > 1) {
                atk->flag |= 4;
            } else {
                atk->flag &= ~4;
            }
            wk->rock->setFall(atk);
            wk->rock->setSeFall(8, 0xA, em->id);
            wk->rock->setEffFall(1, 7);
            wk->rock = NULL;
        }
        Em2bParasiteFree(wk);
        Em2bBloodSet(em, 0);
        EffectEspDelete(1, wk->catch_eff_kind, em, NULL);
        EffectEspgenDelete(1, wk->catch_eff_kind, em);
        EffectEfmDelete(1, wk->catch_eff_kind, em);
        wk->parasite = (cObj16*)SetObj16((u32)EmMotion(em, 214), (u32)EmMotion(em, 215), em, em, 0x3E, 8, NULL, NULL);
        if (wk->parasite) {
            if (!(wk->flag & 0x1000) && pG->room_no == 0x119) {
                MotSetObj16(wk->parasite, (u32)EmMotion(em, 218), 0, 100);
            } else {
                MotSetObj16(wk->parasite, (u32)EmMotion(em, 218), 0, 0);
            }
            EstSet(wk->parasite, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1E, 0, wk->eff_kind, wk->parasite, NULL);
        }
        Em2bBloodSet(em, 1);
        wk->flag |= 0x1000;
        em->r_no[2]++;
    case 1:
        em->em_flag |= 8;
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 117), 30, flag, 0);
        if (wk->parasite) {
            MotSetObj16(wk->parasite, (u32)EmMotion(em, 216), 4, 0);
        }
        wk->parasite_dmg = 0;
        wk->timer = 161;
        if (pG->rank < 4) {
            wk->timer = 191;
        }
        if (pG->rank < 2) {
            wk->timer = 251;
        }
        em->r_no[2]++;
    case 3:
        em->em_flag |= 8;
        wk->flag |= 0x2000;
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        if (em->pl_dist < 5000.0f * 5000.0f) {
            ActBtn.set((ACTION_TYPE)0x19, SCE_PRIORITY_11, (void*)Em2bActClimb, em, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    case 4:
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 47), EmMotion(em, 118), 30, flag, 0);
        if (wk->parasite) {
            MotSetObj16(wk->parasite, (u32)EmMotion(em, 219), 0, 0);
        }
        wk->dmg_sum = 0;
        wk->timer = 15;
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x10;
        wk->flag &= ~8;
        if (MotionMove(em, NULL)) {
            Em2bParasiteFree(wk);
            Em2bBloodSet(em, 0);
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_Dm_01(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cEmTree* tree = wk->tree;
    Vec pos;

    wk->flag |= 0x4000;
    switch (em->r_no[2]) {
    case 0:
        tree->clearParent();
        pos.x = 2494.25f;
        pos.y = 0.0f;
        pos.z = 1835.71f;
        PSMTXMultVec(em->mat, &pos, &tree->pos);
        tree->ang.y = em->ang.y;
        MotionSetCore(tree, &tree->motion, EmMotion(em, 176), NULL, 0, 1, 0);
        wk->lost_tree = tree;
        wk->lost_tree_wait = 15;
        wk->tree = NULL;
        MotionSetCore(em, &em->motion, EmMotion(em, 78), EmMotion(em, 156), 10, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0xA, 0, 0, em, NULL);
        Em2bParasiteFree(wk);
        Em2bBloodSet(em, 0);
        EffectEspDelete(1, wk->catch_eff_kind, em, NULL);
        EffectEspgenDelete(1, wk->catch_eff_kind, em);
        EffectEfmDelete(1, wk->catch_eff_kind, em);
        wk->parasite = (cObj16*)SetObj16((u32)EmMotion(em, 214), (u32)EmMotion(em, 215), em, em, 0x3E, 8, NULL, NULL);
        if (wk->parasite) {
            MotSetObj16(wk->parasite, (u32)EmMotion(em, 218), 0, 0);
            EstSet(wk->parasite, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1E, 0, wk->eff_kind, wk->parasite, NULL);
        }
        Em2bBloodSet(em, 1);
        wk->flag |= 0x1000;
        em->r_no[2]++;
    case 1:
        em->em_flag |= 8;
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 2;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2bActClimb(cEm* em)
{
    em->r_no[0] = 2;
    em->r_no[1] = 2;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    em->dmg_info.set(0, 30);
    pPL->dmg_info.set(0, 30);
}

static void Em2b_R1_Dm_02(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 front;

    switch (em->r_no[2]) {
    case 0:
        front = 0;
        if (wk->pl_ang < RAD(90.0f)) {
            front = 1;
        }
        em->atari_info.off();
        Em2bCatchPos(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 48), EmMotion(em, 119), 0, 1, 0);
        SetPlDamage(em, Em2bPlClimb);
        pPL->r_no[3] = front;
        if (wk->parasite) {
            MotSetObj16(wk->parasite, (u32)EmMotion(em, 217), 0, 0);
        }
        wk->work1 = 0;
        wk->timer = 45;
        if (pG->rank < 2) {
            wk->timer = 30;
        }
        if (pG->rank < 4) {
            wk->timer = 40;
        }
        if (pG->rank > 6) {
            wk->timer = 50;
        }
        if (pG->rank > 9) {
            wk->timer = 55;
        }
        wk->climb_btn = Rnd() & 1;
        if (pG->rank < 2) {
            wk->climb_btn = 0;
        }
        STA_ON(STATUS_FLAG_23);
        pPL->setNoSuspend(1);
        em->setNoSuspend(1);
        STA_ON(STATUS_FLAG_46);
        wk->parasite_dmg = 0;
        em->r_no[2]++;
    case 1:
        em->em_flag |= 8;
        if (wk->timer) {
            wk->timer--;
        } else if (wk->climb_btn) {
            if (Key.trg & (1UL << 42)) {
                wk->work1++;
            }
            ActBtn.set((ACTION_TYPE)0x29, SCE_PRIORITY_11, NULL, NULL, 2, (ActionButton::DISP_FLAG)13, ACTION_FUNC_TYPE_CALL, NULL);
        } else {
            if (Key.trg & (1UL << 40)) {
                wk->work1++;
            }
            ActBtn.set((ACTION_TYPE)0x29, SCE_PRIORITY_11, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL, NULL);
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            if (wk->work1) {
                em->r_no[2]++;
            } else {
                em->r_no[2] = 8;
            }
        }
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        em->r_no[2]++;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 46), NULL, 0, 1, 0);
        if (wk->parasite) {
            MotSetObj16(wk->parasite, (u32)EmMotion(em, 216), 0, 0);
        }
        wk->timer = 114;
        em->r_no[2]++;
    case 5:
        em->em_flag |= 8;
        if (wk->climb_btn) {
            ActBtn.set((ACTION_TYPE)0x29, SCE_PRIORITY_11, NULL, NULL, 2, (ActionButton::DISP_FLAG)13, ACTION_FUNC_TYPE_CALL, NULL);
        } else {
            ActBtn.set((ACTION_TYPE)0x29, SCE_PRIORITY_11, NULL, NULL, 2, (ActionButton::DISP_FLAG)2, ACTION_FUNC_TYPE_CALL, NULL);
        }
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 94), EmMotion(em, 170), 0, 1, 0);
        if (wk->parasite) {
            MotSetObj16(wk->parasite, (u32)EmMotion(em, 221), 0, 0);
        }
        wk->timer = 15;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0xB, 0, wk->eff_kind, em, NULL);
        wk->work1 = 0;
        STA_OFF(STATUS_FLAG_23);
        pPL->setNoSuspend(0);
        em->setNoSuspend(0);
        STA_OFF(STATUS_FLAG_46);
        em->r_no[2]++;
    case 7:
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                Em2bBloodSet(em, 0);
            }
        }
        if (MotionMove(em, NULL)) {
            Em2bParasiteFree(wk);
            Em2bBloodSet(em, 0);
            if (em->hp <= 0) {
                em->hp = 0;
                EmSetDie(em);
                EmReserveDropItem(em);
                EmSetDieCnt(em);
                em->clearStatus(EM_STATUS_5);
                em->atari_info.flag &= ~0x100;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                if (pG->room_no == 0x119) {
                    EffectEspDelete(0, wk->eff_kind, em, NULL);
                    EffectEspgenDelete(0, wk->eff_kind, em);
                    EffectEfmDelete(0, wk->eff_kind, em);
                }
                break;
            }
            Em2bNextAct(em);
            break;
        }
        if (em->motion.seq_frame > 74.7f && em->motion.seq_frame < 75.3f) {
            Em2bParasiteFree(wk);
            Em2bBloodSet(em, 0);
            if (em->hp <= 0) {
                em->hp = 0;
                EmSetDie(em);
                EmReserveDropItem(em);
                EmSetDieCnt(em);
                em->clearStatus(EM_STATUS_5);
                em->atari_info.flag &= ~0x100;
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                if (Em2b_pl_wep) {
                    ObjMgr.destroy(Em2b_pl_wep);
                    Em2b_pl_wep = NULL;
                }
                if (pG->room_no == 0x119) {
                    EffectEspDelete(0, wk->eff_kind, em, NULL);
                    EffectEspgenDelete(0, wk->eff_kind, em);
                    EffectEfmDelete(0, wk->eff_kind, em);
                }
                pPL->wep->setTrans(1, 0);
                break;
            }
            wk->work1 = 1;
        }
        if (wk->work1) {
            wk->flag &= ~8;
        }
        break;
    case 8:
        MotionSetCore(em, &em->motion, EmMotion(em, 95), EmMotion(em, 171), 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x22, 0, 0, em, NULL);
        if (wk->parasite) {
            MotSetObj16(wk->parasite, (u32)EmMotion(em, 222), 0, 0);
        }
        wk->dmg_sum = 0;
        STA_OFF(STATUS_FLAG_23);
        pPL->setNoSuspend(0);
        em->setNoSuspend(0);
        STA_OFF(STATUS_FLAG_46);
        em->dmg_info.time = 90;
        em->r_no[2]++;
    case 9:
        if (MotionMove(em, NULL)) {
            Em2bParasiteFree(wk);
            Em2bBloodSet(em, 0);
            wk->wait_time = 150;
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2b_R1_Dm_03(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->flag |= 0x4800;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 94), EmMotion(em, 170), 120, 1, 0);
        if (wk->parasite) {
            MotSetObj16(wk->parasite, DataAdr(em->motion_data, 221), 0, 0);
        }
        wk->parasite_dmg = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bParasiteFree(wk);
            Em2bBloodSet(em, 0);
            if (em->hp > 0) {
                Em2bNextAct(em);
                break;
            }
        } else if (!(em->motion.seq_flag & 4) || em->hp > 0) {
            break;
        }
        em->hp = 0;
        EmSetDie(em);
        EmReserveDropItem(em);
        EmSetDieCnt(em);
        em->clearStatus(EM_STATUS_5);
        em->atari_info.flag &= ~0x100;
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
}

/* The player on its back: he cuts the parasite. */
static void Em2bPlClimb(cPlayer* pl)
{
    EM2B_WORK* wk = &((cEm2b*)pPL->catch_em)->wk;
    Vec pos;
    int no;
    float rate;
    void* seq;
    u32 num;
    u32 frame;

    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        if (pl->r_no[3]) {
            pos.x = 1634.15f;
            pos.y = 0.0f;
            pos.z = 6410.41f;
            pl->ang.y = pl->catch_em->ang.y + PI;
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 198), NULL, 0, 1, 0);
        } else {
            pos.x = -93.66f;
            pos.y = 0.0f;
            pos.z = -4031.66f;
            pl->ang.y = pl->catch_em->ang.y;
            PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 185), NULL, 0, 1, 0);
        }
        pl->wep->setTrans(0, 0);
        Em2b_pl_wep = (cObjWep*)ObjMgr.cManager<cObj>::create(cObjMgr::ID_WEP);
        if (Em2b_pl_wep) {
            Em2b_pl_wep->modelInit(DataAdr(pl->motion_data, 24), DataAdr(pl->motion_data, 23));
            Em2b_pl_wep->atari_info.flag &= ~0x300;
            Em2b_pl_wep->parts->parent = pPL->getPartsPtr(10);
            Em2b_pl_wep->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
            Em2b_pl_wep->parent_model = pPL;
            Em2b_pl_wep->setNoSuspend(1);
            if (pG->pl_type == 2) {
                Em2b_pl_wep->parts->pos.x = -94.51f;
                Em2b_pl_wep->parts->pos.y = -2.81f;
                Em2b_pl_wep->parts->pos.z = -30.03f;
                Em2b_pl_wep->parts->ang.x = 0.0f;
                Em2b_pl_wep->parts->ang.y = PI;
                Em2b_pl_wep->parts->ang.z = 0.0f;
            }
        }
        pl->atari_info.flag &= ~0x300;
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        pl->r_no[2] = pl->catch_em->r_no[2];
        if (pl->motion.seq_frame > 14.7f && pl->motion.seq_frame < 15.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.seq_frame > 23.7f && pl->motion.seq_frame < 24.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.seq_frame > 31.7f && pl->motion.seq_frame < 32.3f) || (pl->motion.seq_frame > 41.7f && pl->motion.seq_frame < 42.3f) ||
            (pl->motion.seq_frame > 55.7f && pl->motion.seq_frame < 56.3f) || (pl->motion.seq_frame > 73.7f && pl->motion.seq_frame < 74.3f)) {
            SndCall(8, 0x2C, &pl->pos, pl->catch_em->id, 0, pl);
        }
        break;
    case 2:
        pos.x = -214.7f;
        pos.y = 0.0f;
        pos.z = 807.64f;
        pl->ang.y = pl->catch_em->ang.y;
        PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 199), NULL, 0, 1, 0);
        pl->work0 = 0;
        pl->r_no[2]++;
    case 3:
        Em2bClimbCamera((cEm2b*)pl->catch_em);
        if ((wk->climb_btn == 0 && (Key.trg & (1UL << 40))) || (wk->climb_btn == 1 && (Key.trg & (1UL << 42)))) {
            pl->work0++;
        }
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
        }
        break;
    case 4:
        pl->work0 = (pl->work0 - 3) * 100 + 300;
        pl->work1 = 0;
        pl->work2 = 0;
        pl->work6 = 0;
        pl->work7 = 0;
        SndCall(1, 0x10, &pl->pos, 0, 0, pl);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 200), EmMotion(pl, 201), 3, 5, 0);
        pl->r_no[2]++;
    case 5:
        Em2bClimbCamera((cEm2b*)pl->catch_em);
        if ((wk->climb_btn == 0 && (Key.trg & (1UL << 40))) || (wk->climb_btn == 1 && (Key.trg & (1UL << 42)))) {
            no = 8;
            if (pG->rank < 2) {
                no = 12;
            }
            if (pG->rank < 4) {
                no = 10;
            }
            if (pG->rank > 6) {
                no = 6;
            }
            if (pG->rank > 9) {
                no = 4;
            }
            pl->work0 += no;
        }
        no = (pl->work0 + 90) / 100;
        if (no > 7) {
            no = 7;
        }
        if (no < 0) {
            no = 0;
        }
        if (no != pl->work1) {
            pl->work1 = no;
            switch (no) {
            case 0:
            default:
                seq = EmMotion(pl, 201);
                break;
            case 1:
                seq = EmMotion(pl, 202);
                break;
            case 2:
                seq = EmMotion(pl, 203);
                break;
            case 3:
                seq = EmMotion(pl, 204);
                break;
            case 4:
                seq = EmMotion(pl, 205);
                break;
            case 5:
                seq = EmMotion(pl, 206);
                break;
            case 6:
                seq = EmMotion(pl, 207);
                break;
            case 7:
                seq = EmMotion(pl, 208);
                break;
            }
            rate = pl->motion.seq_frame / pl->motion.seq_max_frame;
            num = *(u16*)seq;
            frame = (u32)(num * rate) + 1;
            if (frame >= num) {
                frame = 0;
            }
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 200), seq, pl->motion.hokan_count, 5, frame);
        }
        MotionMove(pl, NULL);
        if ((pl->motion.frame >= 10.0f && pl->motion.frame <= 15.0f) || (pl->motion.frame >= 44.0f && pl->motion.frame <= 49.0f)) {
            if (!pl->work6) {
                SndCall(8, 0x30, &pl->pos, pl->catch_em->id, 0, pl);
            }
            pl->work6 = 1;
        } else {
            pl->work6 = 0;
        }
        if ((pl->motion.frame >= 50.0f && pl->motion.frame <= 55.0f) || (pl->motion.frame >= 13.0f && pl->motion.frame <= 18.0f)) {
            if (!pl->work7) {
                SndCall(8, 0x2F, &pl->pos, pl->catch_em->id, 0, pl);
                SndCall(8, 0x2D, &pl->pos, pl->catch_em->id, 0, pl);
                if (wk->parasite) {
                    MotSetObj16(wk->parasite, (u32)EmMotion(pl, 216), 0, 3);
                    EstSet(wk->parasite, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x1F, 0, wk->eff_kind, pl->catch_em, NULL);
                }
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x20, 0, wk->eff_kind, pl->catch_em, NULL);
                pl->catch_em->hp -= 70;
            }
            pl->work7 = 1;
        } else {
            pl->work7 = 0;
        }
        pl->r_no[2] = pl->catch_em->r_no[2];
        break;
    case 6:
        pos.x = -107.86f;
        pos.y = 0.0f;
        pos.z = 898.02f;
        pl->ang.y = pl->catch_em->ang.y;
        PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 196), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 7:
        if (MotionMove(pl, NULL)) {
            if (Em2b_pl_wep) {
                ObjMgr.destroy(Em2b_pl_wep);
                Em2b_pl_wep = NULL;
            }
            pl->wep->setTrans(1, 0);
            EndPlDamage();
            break;
        }
        if (pl->motion.seq_frame > 31.7f && pl->motion.seq_frame < 32.3f) {
            if (pG->pl_type == 2) {
                SndCall(1, 0x44, &pl->pos, 0, 0, pl);
            } else {
                SndCall(1, 0x4E, &pl->pos, 0, 0, pl);
            }
        }
        if (pl->motion.seq_frame > 37.7f && pl->motion.seq_frame < 38.3f) {
            SndCall(5, 0x14, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.seq_frame > 52.7f && pl->motion.seq_frame < 53.3f) || (pl->motion.seq_frame > 65.7f && pl->motion.seq_frame < 66.3f)) {
            SndCall(5, 0, &pl->pos, 0, 0, pl);
            SndCall(5, 1, &pl->pos, 0, 0, pl);
        }
        if (pSUB && pSUB->pos.y > pl->pos.y) {
            pSUB->pos.y = pl->pos.y;
        }
        break;
    case 8:
        pos.x = -60.83f;
        pos.y = 0.0f;
        pos.z = 1075.99f;
        pl->ang.y = pl->catch_em->ang.y;
        PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 197), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 9:
        if (pl->motion.seq_frame > 86.7f && pl->motion.seq_frame < 87.3f) {
            LifeDownSet(pPL, 800, 0);
            if (pG->pl_life <= 0) {
                PlSetDamageSe(13);
            } else {
                PlSetDamageSe(10);
            }
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                if (Em2b_pl_wep) {
                    ObjMgr.destroy(Em2b_pl_wep);
                    Em2b_pl_wep = NULL;
                }
                pl->wep->setTrans(1, 0);
                pl->atari_info.on();
                pPL->setRno(1, 0, 10, 0);
            }
            break;
        }
        if (pSUB && pSUB->pos.y > pl->pos.y) {
            pSUB->pos.y = pl->pos.y;
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em2bClimbCamera(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    CAMERA* cam;
    cParts* parts;
    Vec pos;
    Vec target;

    wk->camera.fovy = 50.0f;
    parts = pPL->getPartsPtr(0);
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 1000.0f;
    pos.x = -3000.0f;
    pos.y = 0.0f;
    pos.z = 1000.0f;
    PSMTXMultVec(pPL->mat, &pos, &pos);
    PSMTXMultVec(pPL->mat, &target, &target);
    pos.y += parts->world.y - pPL->pos.y;
    target.y += parts->world.y - pPL->pos.y;
    wk->camera.pos = pos;
    wk->camera.target = target;
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    cam = &wk->camera;
    CameraSetOrientationUp(cam);
    CamCtrl.SetExtraCamera(cam);
}

static void Em2b_R1_Dm_04(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 90), EmMotion(em, 167), 30, flag, 0);
        Em2bParasiteFree(wk);
        Em2bBloodSet(em, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_Dm_05(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    wk->flag |= 0x400;
    wk->flag &= ~8;
    switch (em->r_no[2]) {
    case 0:
        if (wk->tree) {
            cEmTree* tree = wk->tree;
            Vec pos;

            tree->clearParent();
            pos.x = 2494.25f;
            pos.y = 0.0f;
            pos.z = 1835.71f;
            PSMTXMultVec(em->mat, &pos, &tree->pos);
            tree->ang.y = em->ang.y;
            MotionSetCore(tree, &tree->motion, EmMotion(em, 176), NULL, 0, 1, 0);
            wk->lost_tree = tree;
            wk->lost_tree_wait = 15;
            wk->tree = NULL;
        }
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 172), 15, flag, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R1_Dm_06(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    u32 flag;

    wk->flag |= 0x400;
    wk->flag &= ~8;
    switch (em->r_no[2]) {
    case 0:
        if (wk->tree) {
            cEmTree* tree = wk->tree;
            Vec pos;

            tree->clearParent();
            pos.x = 2494.25f;
            pos.y = 0.0f;
            pos.z = 1835.71f;
            PSMTXMultVec(em->mat, &pos, &tree->pos);
            tree->ang.y = em->ang.y;
            MotionSetCore(tree, &tree->motion, EmMotion(em, 176), NULL, 0, 1, 0);
            wk->lost_tree = tree;
            wk->lost_tree_wait = 15;
            wk->tree = NULL;
        }
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 97), EmMotion(em, 173), 15, flag, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em2bNextAct(em);
        }
        break;
    }
}

static void Em2b_R0_Die(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2b_R1_Die_tbl[em->r_no[1]](em);
}

static void Em2b_R1_Die_00(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    Mtx m;
    Vec pos;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.on();
        MotionSetCore(em, &em->motion, EmMotion(em, 79), EmMotion(em, 157), 3, 1, 0);
        if (Em2b_pl_wep) {
            ObjMgr.destroy(Em2b_pl_wep);
            Em2b_pl_wep = NULL;
        }
        if (pG->room_no == 0x119) {
            EffectEspDelete(0, wk->eff_kind, em, NULL);
            EffectEspgenDelete(0, wk->eff_kind, em);
            EffectEfmDelete(0, wk->eff_kind, em);
        }
        Em2bParasiteFree(wk);
        Em2bBloodSet(em, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0x11, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->setStatus(EM_STATUS_8);
            EmSetDropItem(em);
            wk->sca_y = 1.0f;
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em2bDownHitCk(em);
            Em2bDownHitCkSub(em);
        }
        if (em->motion.seq_flag & 4) {
            PSMTXInverse(em->mat, m);
            PSMTXMultVec(m, &pPL->pos, &pos);
            if (pos.x > -3000.0f && pos.x < 3000.0f && pos.y > -2000.0f && pos.y < 2000.0f && pos.z > 0.0f && pos.z < 12000.0f) {
                ActBtn.set((ACTION_TYPE)0x25, SCE_PRIORITY_11, (void*)Em2bActEscape, em, 1, (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        break;
    }
}

static void Em2b_R1_Die_01(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        wk->timer = 30;
        wk->work0 = 150;
        SndCall(8, 0x34, &em->pos, em->id, 0, em);
        wk->sca_y = 1.0f;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->sca_y -= 0.003f;
            if (wk->sca_y < 0.1f) {
                wk->sca_y = 0.1f;
            }
            em->pos.y -= 6.0f;
        }
        TransMatrix(em->mat, em->pos);
        if (wk->work0) {
            wk->work0--;
            break;
        }
        em->alpha -= 0.1f;
        if (wk->chain) {
            wk->chain->alpha = em->alpha;
        }
        if (wk->chain2) {
            wk->chain2->alpha = em->alpha;
        }
        if (wk->chain2) {
            wk->chain3->alpha = em->alpha;
        }
        if (em->alpha <= 0.0f) {
            em->alpha = 0.0f;
            em->setTrans(false);
            em->be_flag |= 0x4000;
            if (wk->chain) {
                wk->chain->setTrans(false);
            }
            if (wk->chain2) {
                wk->chain2->setTrans(false);
            }
            if (wk->chain3) {
                wk->chain3->setTrans(false);
            }
            em->r_no[2]++;
        }
        break;
    }
}

static void Em2b_R1_Die_02(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cAtariInfo* atari;
    Vec ofs;

    switch (em->r_no[2]) {
    case 0:
        em->pos.x = 114638.0f;
        em->pos.y = 2100.0f;
        em->pos.z = 5681.25f;
        em->ang.y = GetXZAngle(&em->pos, &pPL->pos);
        MotionSetCore(em, &em->motion, EmMotion(em, 60), NULL, 0, 1, 0);
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        atari = &em->atari_info;
        atari->flag &= ~0x100;
        atari->flag |= 0x200;
        atari->setPriority(cAtariInfo::PRIORITY_1);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        SetObaModel(em, 3, &ofs, 1200.0f, 1000.0f, 0);
        SetObaModel(em, 7, &ofs, 1200.0f, 1000.0f, 0);
        SetObaModel(em, 13, &ofs, 1200.0f, 1000.0f, 0);
        atari->set(1700.0f, 1800.0001f, 10);
        if (wk->tree) {
            wk->tree->setLost();
            wk->tree->setTrans(false);
            wk->tree = NULL;
        }
        if (wk->lost_tree) {
            wk->lost_tree->setLost();
            wk->lost_tree->setTrans(false);
            wk->lost_tree = NULL;
        }
        if (Em2b_pl_wep) {
            ObjMgr.destroy(Em2b_pl_wep);
            Em2b_pl_wep = NULL;
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

static void Em2b_R1_Die_03(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0);

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 227), EmMotion(em, 228), 3, 1, 0);
        Em2bParasiteFree(wk);
        Em2bBloodSet(em, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 0x1C, 1, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 2) {
            SndCall(6, 0xD, &parts->world, 0, 0, em);
        }
        if (em->motion.seq_flag & 1) {
            SndCall(6, 0xE, &parts->world, 0, 0, em);
        }
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->setStatus(EM_STATUS_8);
            em->r_no[0] = 1;
            em->r_no[1] = 0x16;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2bRouteCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    Vec pos;
    Vec hit;
    Vec from;
    Vec v;
    float dist;

    if (em->hp <= 0) {
        return;
    }
    if (pG->room_no == 0x119) {
        wk->pl_route = pPL->pos;
    } else {
        if ((em->em_flag & 0x80000000) && !((dist = SQRTF(em->pl_dist)) < 8000.0f)) {
            if (dist > 25000.0f) {
                dist = 25000.0f;
            }
            dist *= 1.0f / 25000.0f;
            pos.x = dist * -15000.0f;
            pos.y = 500.0f;
            pos.z = 0.0f;
            PSMTXMultVec(pPL->mat, &pos, &pos);
            from = pPL->pos;
            from.y += 500.0f;
            if (SatMgr.hitCheck(from, pos, &hit, NULL, 0, 0)) {
                PSVECSubtract(&from, &hit, &v);
                VECNormalize(&v, &v);
                PSVECScale(&v, &v, 350.0f);
                PSVECAdd(&hit, &v, &pos);
            }
            from = pos;
        } else {
            from = pPL->pos;
        }
        if (pPL->pos.y > em->pos.y + 2000.0f && em->pl_dist < 6000.0f * 6000.0f) {
            wk->pl_route = from;
            wk->flag |= 1;
        } else if (RouteCkToPos(em, &from, &wk->pl_route, 0, NULL)) {
            wk->flag |= 1;
        }
    }
    wk->pl_ang_dir = Muku(&em->pos, &wk->pl_route, em->ang.y, PI);
    wk->pl_ang = ABSF(wk->pl_ang_dir);
    if (em->r_no[0] == 0) {
        wk->pl_ang_dir = 0.0f;
        wk->pl_ang = 0.0f;
        em->pl_dist = 10000.0f * 10000.0f;
    }
    wk->goal = wk->pl_route;
    wk->goal_ang_dir = wk->pl_ang_dir;
    wk->goal_ang = wk->pl_ang;
    wk->goal_dist = em->pl_dist;
    wk->goal_em = pPL;
    if (wk->near_tree) {
        RouteCkToPos(em, &wk->near_tree->pos, &wk->goal, 0, NULL);
        wk->goal_ang_dir = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        wk->goal_ang = ABSF(wk->goal_ang_dir);
        wk->goal_dist = SQ_DIST_XZ(&em->pos, &wk->near_tree->pos);
        wk->goal_em = wk->near_tree;
        return;
    }
    if (wk->rock_point) {
        wk->goal = *wk->rock_point;
        wk->goal_ang_dir = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        wk->goal_ang = ABSF(wk->goal_ang_dir);
        wk->goal_dist = SQ_DIST_XZ(&em->pos, wk->rock_point);
        wk->goal_em = wk->near_tree;
        return;
    }
    if ((wk->flag & 0x80) && wk->dog) {
        wk->goal = wk->dog->pos;
        wk->goal_ang_dir = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        wk->goal_ang = ABSF(wk->goal_ang_dir);
        wk->goal_dist = SQ_DIST_XZ(&em->pos, &wk->dog->pos);
        wk->goal_em = wk->dog;
        return;
    }
    if (pSUB && !wk->sub_wait && pG->sub_life > 0) {
        dist = sqrtf(SQ_DIST_XZ(&em->pos, &pSUB->pos));
        if ((dist + 3000.0f) * (dist + 3000.0f) < em->pl_dist) {
            RouteCkToPos(em, &pSUB->pos, &wk->goal, 0, NULL);
            wk->goal_ang_dir = Muku(&em->pos, &wk->goal, em->ang.y, PI);
            wk->goal_ang = ABSF(wk->goal_ang_dir);
            wk->goal_dist = SQ_DIST_XZ(&em->pos, &pSUB->pos);
            wk->goal_em = pSUB;
        }
    }
}

static void Em2bNeckMove(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* target;
    cParts* parts;
    Vec pos;
    float ang;

    if ((wk->flag & 0x80) && wk->dog) {
        target = wk->dog->getPartsPtr(0);
    } else if ((wk->flag & 4) && pSUB) {
        target = pSUB->getPartsPtr(4);
    } else {
        target = pPL->getPartsPtr(4);
    }
    parts = em->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 0.0f;
    PSMTXMultVec(target->mat, &pos, &pos);
    if (wk->flag & 0x10) {
        ang = Muku(&em->pos, &target->world, em->ang.y, RAD(60.0f));
        wk->neck_ang = wk->neck_ang * 0.9f + ang * 0.1f;
    } else {
        wk->neck_ang *= 0.9f;
    }
    parts = em->getPartsPtr(3);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = wk->neck_ang;
    parts->add_ang.z = 0.0f;
}

static void Em2bWalkMotionSet(cEm2b* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r, u32 flag)
{
    EM2B_WORK* wk = &em->wk;
    void* side_mot;
    void* side_seq;
    MOTION_INFO* motion2;
    float ang = ABSF(wk->aim_rate);

    MotionSetCore(em, &em->motion, mot, seq, wk->aim_hokan, flag, wk->aim_frame);
    if (wk->aim_rate < 0.0f) {
        side_mot = mot_l;
        side_seq = seq_l;
    } else {
        side_mot = mot_r;
        side_seq = seq_r;
    }
    motion2 = &wk->motion2;
    MotionSetCore(em, motion2, side_mot, side_seq, wk->aim_hokan, flag, wk->aim_frame);
    em->blend_motion = motion2;
    motion2->blend_ratio = ang * (1.0f / 256.0f);
    if (wk->aim_hokan) {
        wk->aim_hokan--;
    }
    wk->aim_frame++;
    if (wk->aim_frame >= em->motion.seq_max_frame) {
        wk->aim_frame = 0;
    }
}

static void Em2bClothSet(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    static u8 parts_no[] = { 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49 };
    static u8 prev[] = { 0xFF, 0x40, 0xFF, 0x42, 0xFF, 0x44, 0xFF, 0x46, 0xFF, 0x48 };
    static u8 next[] = { 0x41, 0xFF, 0x43, 0xFF, 0x45, 0xFF, 0x47, 0xFF, 0x49, 0xFF };
    static u8 left[] = { 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0xFF, 0xFF };
    static float weight[] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f };
    static float resist[] = { 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.8f };

    if (em->type == 1) {
        wk->cloth.num = 10;
        wk->cloth.parts_no = parts_no;
        wk->cloth.left = left;
        wk->cloth.right = NULL;
        wk->cloth.left2 = NULL;
        wk->cloth.right2 = NULL;
        wk->cloth.parent_no = prev;
        wk->cloth.child_no = next;
        wk->cloth.limit_ang = weight;
        wk->cloth.wind_phase = NULL;
        wk->cloth.wind_rate = NULL;
        wk->cloth.at = em2bClothAt;
        wk->cloth.gravity_tbl = NULL;
        wk->cloth.resist_tbl = resist;
        wk->cloth.at_num = 2;
        wk->cloth.at_em = em;
        wk->cloth.gravity = 20.0f;
        wk->cloth.resist = 0.8f;
        wk->cloth.repeat = 0;
        wk->cloth.wind_ang = 0.0f;
        wk->cloth.spring = 0.05f;
        wk->cloth.move_rate = 0.0f;
        wk->cloth.flag = 0x100;
        wk->cloth.parts = NULL;
        PenClothSet(em, &wk->cloth, 100.0f);
    }
}

/* What the rags do not go through: the two balls at its middle. */
CLOTH_AT em2bClothAt[] = {
    { 0, 4, 4, 1.0f, 300.0f, { 0.0f, -200.0f, 210.0f } },
    { 0, 4, 4, 1.0f, 300.0f, { 0.0f, -300.0f, 250.0f } },
};

static void Em2bClothMove(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    if (em->type == 1) {
        PenClothMove3(em, &wk->cloth, false);
    }
}

static int Em2bAtkHitCk(cEm2b* em, Vec* pos0, Vec* pos1, u32 type)
{
    EM2B_WORK* wk = &em->wk;
    ATK_INFO* atk;
    int hit;

    em->em_flag |= 4;
    if (wk->atk_hit) {
        return 0;
    }
    atk = &Em2b_atk[type];
    if (pG->pl_life > 1) {
        atk->flag |= 4;
    } else {
        atk->flag &= ~4;
    }
    hit = EmAtkHitCk(atk, pos0, pos1, 0);
    if (hit) {
        if (hit & 1) {
            wk->atk_hit = 1;
            switch (type) {
            case 0:
            case 1:
                pPL->pos.x = pos0->x;
                pPL->pos.z = pos0->z;
                PlSetFace(1);
                SetPlDamage(em, Em2bPlDamage_00);
                break;
            case 2:
            case 3:
                pPL->ang.y = GetXZAngle(pos0, pos1);
                PlSetFace(1);
                SetPlDamage(em, Em2bPlBlown);
                break;
            case 5:
                pPL->ang.y = GetXZAngle(&pPL->pos, pos1);
                PlSetFace(1);
                SetPlDamage(em, Em2bPlBlown);
                break;
            case 4:
                pPL->ang.y = em->ang.y + PI;
                pPL->ang.y = LIMIT_ANGLE(pPL->ang.y);
                PlSetFace(1);
                SetPlDamage(em, Em2bPlDamage_02);
                break;
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
            SndCall(8, 0x32, &em->pos, em->id, 0, em);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
            return 1;
        }
        if (hit & 2) {
            wk->atk_hit = 1;
            QuakeExec(0, 0, 5, 22.0f, 2);
            SndCall(8, 0x32, &em->pos, em->id, 0, em);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
            return 1;
        }
    }
    return 0;
}

static void Em2bPlDamage_00(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 184), NULL, 3, 1, 0);
        pl->atari_info.flag &= ~0x200;
        PlSetDamageSe(0);
        pl->r_no[2]++;
    case 1:
        Em2bPlDamageCamera((cEm2b*)pl->catch_em);
        if (MotionMove(pl, NULL) || (pl->motion.seq_frame > 49.7f && pl->motion.seq_frame < 50.3f)) {
            if (pG->pl_life > 0) {
                pl->atari_info.on();
                pPL->setRno(1, 0, 10, 0);
            }
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em2bSubDamage()
{
    cPlayer* sub = pSUB;

    sub->motion_data = sub->catch_em->motion_data;
    STA_ON(STATUS_FLAG_42);
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 213), NULL, 0, 1, 0);
        sub->r_no[2]++;
    case 1:
        MotionMove(sub, NULL);
        break;
    }
    sub->motion_data = sub->org_motion_data;
}

static void Em2bPlDamage_01(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 192), NULL, 3, 1, 0);
        PlSetDamageSe(0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em2bPlDamage_02(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)PlData(81), NULL, 3, 1, 0);
        PlSetDamageSe(0);
        pl->dmg_info.time = 10;
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, ChkWaterEffectEnable(pl->pos) ? 6 : 5, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        if (pl->motion.seq_frame > 16.7f && pl->motion.seq_frame < 17.3f) {
            SndCall(5, 5, &pPL->pos, pPL->id, 0, pPL);
        }
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                pl->atari_info.on();
                pPL->setRno(1, 0, 10, 0);
            }
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em2bActEscape(cEm* em)
{
    SetPlDamage(em, Em2bPlEscape);
    GameAddPoint(LVADD_9);
}

static void Em2bPlEscape(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 2;
    if (pSUB) {
        pSUB->dmg_info.time = 2;
    }
    switch (pl->r_no[2]) {
    case 0:
        if (Muku(&pl->pos, &pl->catch_em->pos, pl->ang.y, PI) < 0.0f) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 193), EmMotion(pl, 194), 3, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 193), EmMotion(pl, 194), 3, 0x41, 0);
        }
        pl->atari_info.offOba();
        if (pSUB) {
            pSUB->atari_info.offOba();
        }
        GameAddPoint(LVADD_11);
        if (pSUB) {
            pSUB->be_flag &= ~BE_TRANS;
        }
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->work0 = 50;
        pl->work1 = 15;
        pl->r_no[2]++;
    case 1:
        Em2bEscapeCamera((cEm2b*)pl->catch_em);
        if (pl->work1) {
            pl->ang.y += Muku(&pl->pos, &pl->catch_em->pos, pl->ang.y, RAD(11.25f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        MotionMove(pl, NULL);
        if (pl->motion.seq_frame > 11.7f && pl->motion.seq_frame < 12.3f) {
            EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pl->work0) {
            pl->work0--;
            break;
        }
        pl->atari_info.onOba();
        if (pSUB) {
            pSUB->atari_info.onOba();
        }
        EndPlDamage();
        if (pSUB) {
            pSUB->be_flag |= BE_TRANS;
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* The camera while the player jumps out of the way. */
static void Em2bEscapeCamera(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    Vec hit;
    Vec v;
    float dist;

    wk->camera.fovy = cam->fovy;
    pos.x = -376.0f;
    pos.y = 575.0f;
    pos.z = -1831.0f;
    target.x = -244.0f;
    target.y = 809.0f;
    target.z = 52.6f;
    PSMTXMultVec(pPL->mat, &pos, &pos);
    PSMTXMultVec(pPL->mat, &target, &target);
    PosToPos(&cam->target, &target, &wk->camera.target, 1.0f);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 1.0f);
    if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
        PSVECSubtract(&hit, &wk->camera.target, &v);
        dist = SQRTF(v.x * v.x + v.y * v.y + v.z * v.z) - 250.0f;
        VECNormalize(&v, &v);
        PSVECScale(&v, &v, dist);
        PSVECAdd(&wk->camera.target, &v, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    cam = &wk->camera;
    CameraSetOrientationUp(cam);
    CamCtrl.SetExtraCamera(cam);
}

static void Em2bFootSe(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts = NULL;
    Vec* pos;
    u32 no;

    if (em->motion.se_no == 0) {
        return;
    }
    no = em->motion.se_no - 1;
    if (no >= 2) {
        return;
    }
    em->motion.se_no = 0;
    if (em->motion.flag & 0x40) {
        switch (no) {
        case 0:
            no = 1;
            break;
        case 1:
            no = 0;
            break;
        }
    }
    switch (no) {
    case 0:
        parts = em->getPartsPtr(0x15);
        break;
    case 1:
        parts = em->getPartsPtr(0x19);
        break;
    }
    pos = &parts->world;
    Em2bQuake(pos);
    SndCall(8, no, pos, em->id, 0, em);
    EstSet(NULL, 0xFFFFFFFF, pos, NULL, wk->eff_no, 4, 0, 0, NULL, NULL);
    if (wk->flag & 0x100) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 0xF, 0, 0, em, NULL);
    }
    if (em->type == 3 && wk->chain) {
        SndCall(6, 0x11, &em->getPartsPtr(0)->world, em->id, 0, em);
    }
}

static void Em2bFootCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    if (em->motion.seq_flag & 0x80) {
        switch (wk->foot) {
        case 0:
            wk->foot = 1;
            break;
        case 1:
            wk->foot = 0;
            break;
        }
    }
}

static void Em2bQuake(Vec* pos)
{
    CAMERA* cam = &pG->camera;
    float dist = SQ_DIST(pos, &cam->pos);
    float power;

    if (dist < 20000.0f * 20000.0f) {
        power = 10.0f;
        if (dist > 5000.0f * 5000.0f) {
            power = 8.0f;
        }
        if (dist > 10000.0f * 10000.0f) {
            power = 6.0f;
        }
        if (dist > 15000.0f * 15000.0f) {
            power = 4.0f;
        }
        QuakeExec(0, 0, 5, power, 2);
    }
}

static void Em2bRopeSet(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    static u8 parts_no[] = { 1, 2, 3, 4, 5 };
    static u8 prev[] = { 0xFF, 1, 2, 3, 4 };
    static u8 next[] = { 2, 3, 4, 5, 0xFF };
    Vec pos;
    Vec pos2;
    Vec ang;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->chain = SetChain((u32)EmMotion(em, 17), (u32)EmMotion(em, 18), &pos, &ang);
    wk->chain_cloth2.num = 5;
    wk->chain_cloth2.parts_no = parts_no;
    wk->chain_cloth2.left = NULL;
    wk->chain_cloth2.right = NULL;
    wk->chain_cloth2.left2 = NULL;
    wk->chain_cloth2.right2 = NULL;
    wk->chain_cloth2.parent_no = prev;
    wk->chain_cloth2.child_no = next;
    wk->chain_cloth2.limit_ang = NULL;
    wk->chain_cloth2.wind_phase = NULL;
    wk->chain_cloth2.wind_rate = NULL;
    wk->chain_cloth2.at = em2bRopeAt;
    wk->chain_cloth2.gravity_tbl = NULL;
    wk->chain_cloth2.resist_tbl = NULL;
    wk->chain_cloth2.at_num = 5;
    wk->chain_cloth2.at_em = em;
    wk->chain_cloth2.gravity = 20.0f;
    wk->chain_cloth2.resist = 0.8f;
    wk->chain_cloth2.repeat = 0;
    wk->chain_cloth2.wind_ang = 0.0f;
    wk->chain_cloth2.move_rate = 0.0f;
    wk->chain_cloth2.spring = 0.1f;
    wk->chain_cloth2.flag = 0;
    wk->chain_cloth2.parts = NULL;
    wk->chain->setChain(&wk->chain_cloth2);
    pos.x = -290.0f;
    pos.y = -162.95f;
    pos.z = 655.0f;
    pos2.x = -290.0f;
    pos2.y = -412.32f;
    pos2.z = 39.15f;
    wk->chain->setParent2(em, 3, &pos, 4, &pos2, 0);
}

CLOTH_AT em2bRopeAt[] = {
    { 0, 3, 3, 1.0f, 650.0f, { -70.0f, 0.0f, 0.0f }, { -70.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.5f, 750.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 900.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 5, 5, 1.0f, 700.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 11, 11, 1.0f, 700.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
};

static void Em2bChainSet(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    static u8 parts_no[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    static u8 prev[] = { 0xFF, 1, 2, 3, 4, 5, 6, 7 };
    static u8 next[] = { 2, 3, 4, 5, 6, 7, 8, 0xFF };
    Vec pos;
    Vec ang;

    wk->chain_cloth.num = 8;
    wk->chain_cloth.parts_no = parts_no;
    wk->chain_cloth.left = NULL;
    wk->chain_cloth.right = NULL;
    wk->chain_cloth.left2 = NULL;
    wk->chain_cloth.right2 = NULL;
    wk->chain_cloth.parent_no = prev;
    wk->chain_cloth.child_no = next;
    wk->chain_cloth.limit_ang = NULL;
    wk->chain_cloth.wind_phase = NULL;
    wk->chain_cloth.wind_rate = NULL;
    wk->chain_cloth.at = em2bChainAt;
    wk->chain_cloth.gravity_tbl = NULL;
    wk->chain_cloth.resist_tbl = NULL;
    wk->chain_cloth.at_num = 5;
    wk->chain_cloth.at_em = em;
    wk->chain_cloth.gravity = 30.0f;
    wk->chain_cloth.resist = 0.8f;
    wk->chain_cloth.repeat = 0;
    wk->chain_cloth.wind_ang = 0.0f;
    wk->chain_cloth.move_rate = 0.0f;
    wk->chain_cloth.spring = 1.0f;
    wk->chain_cloth.flag = 0;
    wk->chain_cloth.parts = NULL;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->chain = SetChain((u32)EmMotion(em, 19), (u32)EmMotion(em, 20), &pos, &ang);
    wk->chain->setChain(&wk->chain_cloth);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    wk->chain->setParent(em, 0x3B, &pos, 0);

    wk->chain_cloth2.num = 8;
    wk->chain_cloth2.parts_no = parts_no;
    wk->chain_cloth2.left = NULL;
    wk->chain_cloth2.right = NULL;
    wk->chain_cloth2.left2 = NULL;
    wk->chain_cloth2.right2 = NULL;
    wk->chain_cloth2.parent_no = prev;
    wk->chain_cloth2.child_no = next;
    wk->chain_cloth2.limit_ang = NULL;
    wk->chain_cloth2.wind_phase = NULL;
    wk->chain_cloth2.wind_rate = NULL;
    wk->chain_cloth2.at = NULL;
    wk->chain_cloth2.gravity_tbl = NULL;
    wk->chain_cloth2.resist_tbl = NULL;
    wk->chain_cloth2.at_num = 0;
    wk->chain_cloth2.at_em = em;
    wk->chain_cloth2.gravity = 30.0f;
    wk->chain_cloth2.resist = 0.8f;
    wk->chain_cloth2.repeat = 0;
    wk->chain_cloth2.wind_ang = 0.0f;
    wk->chain_cloth2.move_rate = 0.0f;
    wk->chain_cloth2.spring = 1.0f;
    wk->chain_cloth2.flag = 0;
    wk->chain_cloth2.parts = NULL;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->chain2 = SetChain((u32)EmMotion(em, 19), (u32)EmMotion(em, 20), &pos, &ang);
    wk->chain2->setChain(&wk->chain_cloth2);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    wk->chain2->setParent(em, 0x40, &pos, 0);

    wk->chain_cloth2.num = 8;
    wk->chain_cloth2.parts_no = parts_no;
    wk->chain_cloth2.left = NULL;
    wk->chain_cloth2.right = NULL;
    wk->chain_cloth2.left2 = NULL;
    wk->chain_cloth2.right2 = NULL;
    wk->chain_cloth2.parent_no = prev;
    wk->chain_cloth2.child_no = next;
    wk->chain_cloth2.limit_ang = NULL;
    wk->chain_cloth2.wind_phase = NULL;
    wk->chain_cloth2.wind_rate = NULL;
    wk->chain_cloth2.at = em2bChainAt2;
    wk->chain_cloth2.gravity_tbl = NULL;
    wk->chain_cloth2.resist_tbl = NULL;
    wk->chain_cloth2.at_num = 5;
    wk->chain_cloth2.at_em = em;
    wk->chain_cloth2.gravity = 30.0f;
    wk->chain_cloth2.resist = 0.8f;
    wk->chain_cloth2.repeat = 0;
    wk->chain_cloth2.wind_ang = 0.0f;
    wk->chain_cloth2.move_rate = 0.0f;
    wk->chain_cloth2.spring = 1.0f;
    wk->chain_cloth2.flag = 0;
    wk->chain_cloth2.parts = NULL;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->chain3 = SetChain((u32)EmMotion(em, 19), (u32)EmMotion(em, 20), &pos, &ang);
    wk->chain3->setChain(&wk->chain_cloth2);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    wk->chain3->setParent(em, 0x41, &pos, 0);
}

CLOTH_AT em2bChainAt[] = {
    { 0, 3, 3, 1.0f, 650.0f, { -70.0f, 0.0f, 0.0f }, { -70.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.5f, 750.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 900.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 5, 5, 1.0f, 700.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 0, 11, 11, 1.0f, 700.0f, { 70.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
};

CLOTH_AT em2bChainAt2[] = {
    { 0, 2, 3, 0.5f, 900.0f, { 0.0f, 0.0f, 150.0f }, { 0.0f, 0.0f, 150.0f } },
    { 0, 2, 2, 1.0f, 900.0f, { 0.0f, 0.0f, 150.0f }, { 0.0f, 0.0f, 150.0f } },
    { 0, 1, 1, 1.0f, 850.0f, { 0.0f, 0.0f, 150.0f }, { 0.0f, 0.0f, 150.0f } },
    { 0, 18, 18, 1.0f, 650.0f, { 0.0f, 0.0f, 150.0f }, { 0.0f, 0.0f, 150.0f } },
    { 0, 22, 22, 1.0f, 650.0f, { 0.0f, 0.0f, 150.0f }, { 0.0f, 0.0f, 150.0f } },
};

static int Em2bHouseCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    EMI_POINT* emi;
    int i;

    if (pG->room_no != 0x119) {
        return 0;
    }
    if (pG->emi == NULL) {
        return 0;
    }
    if (wk->flag & 0x80) {
        return 0;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 3) {
            continue;
        }
        if (emi->param0 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&pPL->pos, &emi->pos) > 1500.0f * 1500.0f) {
            continue;
        }
        wk->house_point = emi;
        return 1;
    }
    return 0;
}

static int Em2bTreeCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    float ang;
    cEmTree* tree;

    if (wk->tree) {
        return 0;
    }
    if (wk->near_tree) {
        return 0;
    }
    if (wk->rock) {
        return 0;
    }
    if (wk->rock_point) {
        return 0;
    }
    if (wk->house_point) {
        return 0;
    }
    if (wk->tree_wait) {
        return 0;
    }
    if (wk->flag & 0x80) {
        return 0;
    }
    if (wk->flag & 4) {
        return 0;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        tree = (cEmTree*)EmMgr.fastAt(i);
        if (!tree->isAlive()) {
            continue;
        }
        if (tree->id != EM_ID_TREE) {
            continue;
        }
        if (tree->hp <= 0) {
            continue;
        }
        if (!tree->ckCatch()) {
            continue;
        }
        if (SQ_DIST(&em->pos, &tree->pos) > 6000.0f * 6000.0f) {
            continue;
        }
        ang = Muku(&em->pos, &tree->pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f)) {
            continue;
        }
        wk->near_tree = tree;
        RouteCkToPos(em, &tree->pos, &wk->goal, 0, NULL);
        wk->goal_ang_dir = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        wk->goal_ang = ABSF(wk->goal_ang_dir);
        wk->goal_dist = SQ_DIST_XZ(&em->pos, &wk->near_tree->pos);
        return 1;
    }
    return 0;
}

static int Em2bTreeGetCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cEmTree* tree = wk->near_tree;

    if (!tree) {
        return 0;
    }
    if (SQ_DIST(&em->pos, &tree->pos) > 3500.0f * 3500.0f) {
        return 0;
    }
    if (ABSF(Muku(&em->pos, &tree->pos, em->ang.y, PI)) > RAD(45.0f)) {
        return 0;
    }
    wk->rock_wait = Rnd() % 1800 + 1800;
    em->r_no[0] = 1;
    em->r_no[1] = 0xD;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return 1;
}

static int Em2bRockCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    EMI_POINT* emi;
    int i;

    if (pG->emi == NULL) {
        return 0;
    }
    if (wk->tree) {
        return 0;
    }
    if (wk->near_tree) {
        return 0;
    }
    if (wk->rock) {
        return 0;
    }
    if (wk->rock_point) {
        return 0;
    }
    if (wk->house_point) {
        return 0;
    }
    if (wk->rock_wait) {
        return 0;
    }
    if (wk->flag & 0x80) {
        return 0;
    }
    if (wk->flag & 4) {
        return 0;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 4) {
            continue;
        }
        if (SQ_DIST(&em->pos, &emi->pos) > 12000.0f * 12000.0f) {
            continue;
        }
        if (ABSF(Muku(&em->pos, &emi->pos, em->ang.y, PI)) > RAD(45.0f)) {
            continue;
        }
        wk->rock_point = &emi->pos;
        wk->goal = emi->pos;
        wk->goal_ang_dir = Muku(&em->pos, &wk->goal, em->ang.y, PI);
        wk->goal_ang = ABSF(wk->goal_ang_dir);
        wk->goal_dist = SQ_DIST_XZ(&em->pos, wk->rock_point);
        return 1;
    }
    return 0;
}

static int Em2bRockGetCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    Vec* pos = wk->rock_point;

    if (!pos) {
        return 0;
    }
    if (SQ_DIST(&em->pos, pos) > 4500.0f * 4500.0f) {
        return 0;
    }
    if (ABSF(Muku(&em->pos, pos, em->ang.y, PI)) > RAD(45.0f)) {
        return 0;
    }
    wk->rock_wait = Rnd() % 1800 + 1800;
    em->r_no[0] = 1;
    em->r_no[1] = 0xF;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return 1;
}

/* The tree in the hand hits the player. */
static int Em2bTreeHitPl(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cEmTree* tree = wk->tree;
    cParts* parts;
    Vec pos0;
    Vec pos1;
    float ang;
    float ang_abs;

    if (tree == NULL) {
        return 0;
    }
    if (wk->atk_hit) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    if (pG->pl_life <= 0) {
        return 0;
    }
    parts = tree->getPartsPtr(0);
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 15000.0f;
    pos1.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos0, &pos0);
    PSMTXMultVec(parts->mat, &pos1, &pos1);
    ang = GetXZAngle(&pos0, &pos1);
    ang = Muku(&pos0, &pPL->pos, ang, PI);
    ang_abs = ABSF(ang);
    if (SQ_DIST(&pos0, &pPL->pos) > 15000.0f * 15000.0f) {
        return 0;
    }
    if (ang > RAD(15.0f)) {
        return 0;
    }
    if (ang_abs > RAD(30.0f)) {
        return 0;
    }
    wk->atk_hit = 1;
    if (pG->pl_life > 1) {
        LifeDownSet2(pPL, 800, 0, 1);
    } else {
        LifeDownSet(pPL, 800, 0);
    }
    em->ang.y = ang + RAD(90.0f);
    em->ang.y = LIMIT_ANGLE(em->ang.y);
    SndCall(8, 0xF, &pPL->pos, em->id, 0, pPL);
    SndCall(8, 0x32, &pPL->pos, em->id, 0, pPL);
    VibSetData(DataAdr(pG->core_data, 7), 11, 1);
    PlSetFace(1);
    SetPlDamage(em, Em2bPlBlown);
    return 1;
}

static int Em2bTreeHitHouse(cEm2b* em)
{
    cEmTree* tree = em->wk.tree;
    EMI_POINT* emi;
    Vec pos0;
    Vec pos1;
    float dist;
    float ang;
    int hit;
    int i;

    if (tree == NULL) {
        return 0;
    }
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 8000.0f;
    pos1.z = 0.0f;
    PSMTXMultVec(tree->mat, &pos0, &pos0);
    PSMTXMultVec(tree->mat, &pos1, &pos1);
    dist = SQ_DIST(&pos0, &pos1);
    if (dist < 100.0f * 100.0f) {
        return 0;
    }
    ang = GetXZAngle(&pos0, &pos1);
    hit = 0;
    if (pG->emi == NULL) {
        return 0;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 3) {
            continue;
        }
        if (emi->param0 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&emi->pos, &pos0) > dist) {
            continue;
        }
        if (ABSF(Muku(&pos0, &emi->pos, ang, PI)) > RAD(22.5f)) {
            continue;
        }
        if (pG->room_no == 0x119) {
            if (emi->param0 == 0) {
                switch (emi->kind) {
                case 0:
                    RMF_ON(RMF_BREAK_HUT_0);
                    RMF_ON(RMF_CRACK_HUT_0);
                    break;
                case 1:
                    RMF_ON(RMF_BREAK_HUT_1);
                    RMF_ON(RMF_CRACK_HUT_1);
                    break;
                case 2:
                    RMF_ON(RMF_BREAK_HUT_2);
                    RMF_ON(RMF_CRACK_HUT_2);
                    break;
                }
            } else {
                switch (emi->kind) {
                case 0:
                    RMF_ON(RMF_BREAK_HUT_0);
                    break;
                case 1:
                    RMF_ON(RMF_BREAK_HUT_1);
                    break;
                case 2:
                    RMF_ON(RMF_BREAK_HUT_2);
                    break;
                }
            }
        }
        emi->param0 = 3;
        hit = 1;
    }
    return hit;
}

static void Em2bBreakCk(cEm2b* em, Vec* pos, float r)
{
    EMI_POINT* emi;
    cEmRock* rock;
    EM_ROCK_WORK* rock_wk;
    cParts* parts;
    int i;

    if (pG->emi == NULL) {
        return;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 3) {
            continue;
        }
        if (emi->param0 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&emi->pos, pos) > (r + 3000.0f) * (r + 3000.0f)) {
            continue;
        }
        if (pG->room_no == 0x119) {
            if (emi->param0 == 0) {
                switch (emi->kind) {
                case 0:
                    RMF_ON(RMF_BREAK_HUT_0);
                    RMF_ON(RMF_CRACK_HUT_0);
                    break;
                case 1:
                    RMF_ON(RMF_BREAK_HUT_1);
                    RMF_ON(RMF_CRACK_HUT_1);
                    break;
                case 2:
                    RMF_ON(RMF_BREAK_HUT_2);
                    RMF_ON(RMF_CRACK_HUT_2);
                    break;
                }
            } else {
                switch (emi->kind) {
                case 0:
                    RMF_ON(RMF_BREAK_HUT_0);
                    break;
                case 1:
                    RMF_ON(RMF_BREAK_HUT_1);
                    break;
                case 2:
                    RMF_ON(RMF_BREAK_HUT_2);
                    break;
                }
            }
            emi->param0 = 3;
        }
        if ((pG->room_no == 0x11E || pG->room_no == 0x50A) && emi->param0 == 0) {
            switch (emi->kind) {
            case 0:
                RMF_ON(RMF_BREAK_DOOR_0);
                emi->param0 = 3;
                break;
            case 1:
                RMF_ON(RMF_BREAK_DOOR_1);
                emi->param0 = 3;
                break;
            case 2:
                RMF_ON(RMF_BREAK_WALL_0);
                emi->param0 = 3;
                break;
            case 3:
                RMF_ON(RMF_BREAK_WALL_1);
                emi->param0 = 3;
                break;
            }
        }
    }
    for (i = 0; i < (int)EmMgr.getArrayNum(); i++) {
        rock = (cEmRock*)EmMgr.fastAt(i);
        if (!rock->isAlive()) {
            continue;
        }
        if (rock->id != EM_ID_ROCK) {
            continue;
        }
        if (rock->hp <= 0) {
            continue;
        }
        if (rock == (cEmRock*)em) {
            continue;
        }
        if (rock->type != 3) {
            continue;
        }
        rock_wk = &rock->wk;
        parts = rock->getPartsPtr(0);
        if (SQ_DIST(&parts->world, pos) < (r + rock_wk->radius) * (r + rock_wk->radius)) {
            rock->setBreakR11E();
        }
    }
}

static void Em2bHouseRush(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    EMI_POINT* emi;
    float ang;
    int i;

    if (pG->emi == NULL) {
        return;
    }
    if (pG->room_no != 0x11E && pG->room_no != 0x50A) {
        return;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 3) {
            continue;
        }
        if (emi->param0 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&emi->pos, &em->pos) > 5500.0f * 5500.0f) {
            continue;
        }
        ang = GetXZAngle(&em->pos, &emi->pos);
        if (ABSF(Muku2(ang, GetXZAngle(&em->pos, &wk->goal), PI)) > RAD(45.0f)) {
            continue;
        }
        if (wk->goal_dist < 8000.0f * 8000.0f) {
            continue;
        }
        if (emi->param0) {
            continue;
        }
        switch (emi->kind) {
        case 0:
            if (wk->stop_count >= 3) {
                RMF_ON(RMF_BREAK_DOOR_0);
                emi->param0 = 3;
            }
            break;
        case 1:
            if (wk->stop_count >= 3) {
                RMF_ON(RMF_BREAK_DOOR_1);
                emi->param0 = 3;
            }
            break;
        case 2:
            RMF_ON(RMF_BREAK_WALL_0);
            emi->param0 = 3;
            break;
        case 3:
            RMF_ON(RMF_BREAK_WALL_1);
            emi->param0 = 3;
            break;
        }
    }
}

static void Em2bHouseBreak(cEm2b* em, Vec* pos, float r)
{
    EMI_POINT* emi;
    int i;

    if (pG->emi == NULL) {
        return;
    }
    if (pG->room_no != 0x11E && pG->room_no != 0x50A) {
        return;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 3) {
            continue;
        }
        if (emi->param0 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&emi->pos, pos) > r * r) {
            continue;
        }
        if (emi->param0) {
            continue;
        }
        switch (emi->kind) {
        case 0:
        case 1:
            break;
        case 2:
            RMF_ON(RMF_BREAK_WALL_0);
            emi->param0 = 3;
            break;
        case 3:
            RMF_ON(RMF_BREAK_WALL_1);
            emi->param0 = 3;
            break;
        }
    }
}

static void Em2bPlHouseBreak(cPlayer* pl)
{
    EMI_POINT* emi;
    int i;

    if (pG->emi == NULL) {
        return;
    }
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 3) {
            continue;
        }
        if (emi->param0 == 3) {
            continue;
        }
        if (SQ_DIST_XZ(&emi->pos, &pl->pos) > 3000.0f * 3000.0f) {
            continue;
        }
        if (pG->room_no == 0x119) {
            if (emi->param0 == 0) {
                switch (emi->kind) {
                case 0:
                    RMF_ON(RMF_BREAK_HUT_0);
                    RMF_ON(RMF_CRACK_HUT_0);
                    break;
                case 1:
                    RMF_ON(RMF_BREAK_HUT_1);
                    RMF_ON(RMF_CRACK_HUT_1);
                    break;
                case 2:
                    RMF_ON(RMF_BREAK_HUT_2);
                    RMF_ON(RMF_CRACK_HUT_2);
                    break;
                }
            } else {
                switch (emi->kind) {
                case 0:
                    RMF_ON(RMF_BREAK_HUT_0);
                    break;
                case 1:
                    RMF_ON(RMF_BREAK_HUT_1);
                    break;
                case 2:
                    RMF_ON(RMF_BREAK_HUT_2);
                    break;
                }
            }
            emi->param0 = 3;
        }
        if ((pG->room_no == 0x11E || pG->room_no == 0x50A) && emi->param0 == 0) {
            switch (emi->kind) {
            case 0:
                RMF_ON(RMF_BREAK_DOOR_0);
                emi->param0 = 3;
                break;
            case 1:
                RMF_ON(RMF_BREAK_DOOR_1);
                emi->param0 = 3;
                break;
            case 2:
                RMF_ON(RMF_BREAK_WALL_0);
                emi->param0 = 3;
                break;
            case 3:
                RMF_ON(RMF_BREAK_WALL_1);
                emi->param0 = 3;
                break;
            }
        }
    }
}

static void Em2bActEscape2(cEm* em)
{
    SetPlDamage(em, Em2bPlEscape2);
    GameAddPoint(LVADD_9);
}

static void Em2bPlEscape2(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)pl->mot_tbl[0], (void*)pl->mot_tbl[1], 5, 5, 0);
        pl->work0 = 15;
        pl->r_no[2]++;
        break;
    case 1:
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
            break;
        }
        if (pl->catch_em->em_flag & 4) {
            pl->r_no[2]++;
            break;
        }
        if (pl->work0) {
            pl->work0--;
            break;
        }
        pl->r_no[2]++;
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 191), NULL, 3, 1, 0);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* The player is blown away. */
static void Em2bPlBlown(cPlayer* pl)
{
    cEm2b* em = (cEm2b*)pl->catch_em;
    EM2B_WORK* wk = &em->wk;

    pl->motion_data = em->motion_data;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 180), NULL, 5, 1, 0);
        pl->work0 = 1;
        pl->r_no[2]++;
    case 1:
        Em2bCameraInit((cEm2b*)pl->catch_em, 0.3f);
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
            break;
        }
        Em2bPlHouseBreak(pl);
        if (pl->work0) {
            pl->work0--;
            break;
        }
        if (pl->wall_normal.x != 0.0f || pl->wall_normal.y != 0.0f || pl->wall_normal.z != 0.0f) {
            pl->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 181), NULL, 5, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, wk->eff_no, 6, 0, 0, pl, NULL);
        SndCall(8, 0x1A, &pl->pos, pl->catch_em->id, 0, pl);
        SndCall(1, 9, &pl->pos, 0, 0, pl);
        VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        pl->r_no[2]++;
    case 3:
        Em2bCameraInit((cEm2b*)pl->catch_em, 0.3f);
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                pl->r_no[2]++;
            }
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 182), EmMotion(pl, 183), 5, 1, 0);
        SndCall(1, 0x29, &pl->getPartsPtr(0)->world, 0, 0, pPL);
        SndCall(1, 4, &pl->getPartsPtr(0)->world, 0, 0, pPL);
        pl->r_no[2]++;
    case 5:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em2bCameraInit(cEm2b* em, float ang)
{
    EM2B_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    cParts* parts;

    wk->camera.fovy = cam->fovy;
    wk->camera.pos = cam->pos;
    parts = pPL->getPartsPtr(0);
    PosToPos(&cam->target, &parts->world, &wk->camera.target, ang);
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    cam = &wk->camera;
    CameraSetOrientationUp(cam);
    CamCtrl.SetExtraCamera(cam);
}

static void Em2bPlDamageCamera(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    cParts* parts;
    Vec pos;
    Vec hit;
    Vec v;

    wk->camera.fovy = cam->fovy;
    pos.x = 0.0f;
    pos.y = 3000.0f;
    pos.z = -3000.0f;
    PSMTXMultVec(pPL->mat, &pos, &pos);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 0.1f);
    parts = pPL->getPartsPtr(0);
    PosToPos(&cam->target, &parts->world, &wk->camera.target, 0.3f);
    if (SQ_DIST(&wk->camera.pos, &wk->camera.target) > 10.0f * 10.0f) {
        PSVECSubtract(&wk->camera.pos, &wk->camera.target, &v);
        VECNormalize(&v, &v);
        PSVECScale(&v, &v, 250.0f);
        PSVECAdd(&wk->camera.pos, &v, &wk->camera.pos);
        if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
            wk->camera.pos = hit;
        }
        PSVECSubtract(&wk->camera.pos, &v, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    cam = &wk->camera;
    CameraSetOrientationUp(cam);
    CamCtrl.SetExtraCamera(cam);
}

void cEm2b::setPos(tagVec* p, float ang_y)
{
    EM2B_WORK* wk = &this->wk;
    void* mot;
    void* seq;
    u32 flag;

    if (p == NULL) {
        return;
    }
    pos = *p;
    old_pos = pos;
    ang.y = ang_y;
    if (wk->tree) {
        switch (wk->foot) {
        case 0:
        default:
            mot = EmMotion(this, 49);
            seq = EmMotion(this, 120);
            break;
        case 1:
            mot = EmMotion(this, 39);
            seq = EmMotion(this, 110);
            break;
        }
        MotionSetCore(this, &motion, mot, seq, 0, 5, 0);
    } else {
        switch (wk->foot) {
        case 0:
        default:
            flag = 5;
            break;
        case 1:
            flag = 0x45;
            break;
        }
        MotionSetCore(this, &motion, EmMotion(this, 25), EmMotion(this, 98), 0, flag, 0);
    }
    MotionMove(this, NULL);
    partsWorldCalc();
    r_no[0] = 1;
    r_no[1] = 2;
    r_no[2] = 0;
    r_no[3] = 10;
}

static void Em2bPlMotionSet(cPlayer* pl, void* mot, void* mot2, void* seq, void* seq2)
{
    MOTION_INFO* motion;
    float rate = ABSF(pl->mot_blend);

    MotionSetCore(pl, &pl->motion, mot, seq, pl->mot_hokan, 1, pl->mot_frame);
    motion = &pl->motion2;
    MotionSetCore(pl, motion, mot2, seq2, pl->mot_hokan, 1, pl->mot_frame);
    pl->blend_motion = motion;
    motion->blend_ratio = rate / 256.0f;
    if (pl->mot_hokan) {
        pl->mot_hokan--;
    }
    pl->mot_frame++;
    if (pl->mot_frame >= pl->motion.seq_max_frame) {
        pl->mot_frame = 0;
    }
}

void cEm2b::setEventDie()
{
    EM2B_WORK* wk = &this->wk;

    if (wk->tree) {
        wk->tree->setLost();
        wk->tree->be_flag &= ~BE_TRANS;
        wk->tree = NULL;
    }
    if (wk->lost_tree) {
        wk->lost_tree->setLost();
        wk->lost_tree->be_flag &= ~BE_TRANS;
        wk->lost_tree = NULL;
    }
    r_no[0] = 3;
    r_no[1] = 2;
    r_no[2] = 0;
    r_no[3] = 0;
}

static int Em2bDummyCk(cEm2b* em, Vec* pos)
{
    return 0;
}

static int Em2bDogCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    if (wk->dog) {
        return 0;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* dog = EmMgr.fastAt(i);
        if (!dog->isAlive()) {
            continue;
        }
        if (dog->id != 0x21) {
            continue;
        }
        if (dog->hp <= 0) {
            continue;
        }
        wk->dog = dog;
        wk->dog_time = 900;
        wk->dog_wait = 0;
        wk->flag |= 0x80;
        return 1;
    }
    return 0;
}

/* Chooses the attack; 1 = there is one. */
static int Em2bAttackCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    int rush;

    if ((STA_CK(STATUS_FLAG_30) || pPL->dmg_info.isDamage() || pG->pl_life <= 0) && em->pl_dist < 7000.0f * 7000.0f) {
        wk->wait_time = 30;
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return 1;
    }
    if (wk->tree) {
        if (wk->goal_dist < 7000.0f * 7000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        return 0;
    }
    if (wk->wait_time) {
        return 0;
    }
    if (wk->near_tree) {
        return 0;
    }
    if (wk->rock_point) {
        return 0;
    }
    if (pPL->pos.y > em->pos.y + 2000.0f) {
        if (wk->pl_ang < RAD(45.0f) && em->pl_dist < 4000.0f * 4000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        return 0;
    }
    if (Em2bHouseCk(em)) {
        if (wk->goal_ang < RAD(45.0f) && wk->goal_dist < 5000.0f * 5000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xB;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        return 0;
    }
    if (wk->rock && wk->goal_ang < RAD(45.0f) && wk->goal_dist > 6000.0f * 6000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x10;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return 1;
    }
    if (wk->goal_ang < RAD(10.0f) && wk->goal_dist > 6000.0f * 6000.0f) {
        rush = 0;
        if (wk->rush_wait == 0) {
            rush = 1;
        }
        if (wk->flag & 0x80) {
            rush = 0;
        }
        if (wk->rock) {
            rush = 0;
        }
        if (Em2bOtherCk(em)) {
            rush = 0;
        }
        if (pSUB) {
            rush = 0;
        }
        if (pG->room_no == 0x224 && !Flg_ck(pG->room_flag, RMF_ONE_GIANT_LEFT)) {
            rush = 0;
        }
        if (pG->room_no == 0x50A) {
            rush = 0;
        }
        if (rush && Em2bScreenCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xA;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
    }
    if (wk->stop_count > 3 && wk->goal_ang < RAD(30.0f)) {
        wk->stop_count = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 0xC;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return 1;
    }
    if (!pSUB && wk->field_0x744 && wk->goal_ang < RAD(22.5f) && wk->goal_dist > 5500.0f * 5500.0f &&
        wk->goal_dist < 6500.0f * 6500.0f) {
        if (pG->rank < 4 && !(em->r_no[0] == 1 && em->r_no[1] == 0)) {
            wk->wait_time = 30;
            if (pG->rank < 2) {
                wk->wait_time = 60;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        if (Em2bBehindCk(em)) {
            if ((Rnd() & 1) && !wk->rock) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return 1;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return 1;
    }
    if (!pSUB && wk->goal_ang > RAD(70.0f) && wk->goal_dist < 4000.0f * 4000.0f && pG->rank > 1) {
        em->r_no[0] = 1;
        em->r_no[1] = 8;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return 1;
    }
    if (wk->goal_ang < RAD(22.5f) && wk->goal_dist > 2500.0f * 2500.0f && wk->goal_dist < 3500.0f * 3500.0f) {
        if (pG->rank < 4 && !(em->r_no[0] == 1 && em->r_no[1] == 0)) {
            wk->wait_time = 30;
            if (pG->rank < 2) {
                wk->wait_time = 60;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        if (Em2bBehindCk(em) && !wk->rock) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x11;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        if ((Rnd() & 1) && !pSUB) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        if (Em2bOtherCk(em)) {
            return 1;
        }
        if ((!(Rnd() & 7) && !pSUB) || wk->rock) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return 1;
    }
    if (wk->goal_ang < RAD(40.0f) && wk->goal_dist < 3000.0f * 3000.0f) {
        if (pG->rank < 4 && !(em->r_no[0] == 1 && em->r_no[1] == 0)) {
            wk->wait_time = 30;
            if (pG->rank < 2) {
                wk->wait_time = 60;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        if ((Rnd() & 3) && !pSUB) {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        if (Em2bOtherCk(em)) {
            return 1;
        }
        if ((!(Rnd() & 7) && !pSUB) || wk->rock) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return 1;
    }
    if (wk->goal_ang > RAD(120.0f) && wk->goal_dist < 3000.0f * 3000.0f && pG->rank > 1 && !Em2bOtherCk(em)) {
        if ((!(Rnd() & 7) && !pSUB) || wk->rock) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return 1;
    }
    if (Em2bBehindCk(em) && !pSUB && !(wk->flag & 0x80) && pG->rank > 1) {
        if (wk->goal_ang < RAD(36.0f) && wk->goal_dist < 5000.0f * 5000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
        if (wk->goal_dist < 5000.0f * 5000.0f && !wk->rock) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x11;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return 1;
        }
    }
    return 0;
}

static void Em2bNextAct(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    Em2bRockCk(em);
    if (Em2bRockGetCk(em)) {
        return;
    }
    Em2bTreeCk(em);
    if (Em2bTreeGetCk(em)) {
        return;
    }
    if (Em2bAttackCk(em)) {
        return;
    }
    if (wk->goal_ang > RAD(135.0f)) {
        if (wk->goal_dist < 3000.0f * 3000.0f && !Em2bOtherCk(em)) {
            if (((Rnd() & 1) || pSUB) && wk->rock == NULL) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 2;
    em->r_no[2] = 0;
    em->r_no[3] = 10;
}

static int Em2bScreenCk(cEm2b* em)
{
    Vec screen;

    GetScreenPos(em->getPartsPtr(0)->world, &screen);
    if (screen.z > 1.0f) {
        return 0;
    }
    if (screen.x < -300.0f) {
        return 0;
    }
    if (screen.x > 812.0f) {
        return 0;
    }
    if (screen.y < -300.0f) {
        return 0;
    }
    if (screen.y > 748.0f) {
        return 0;
    }
    return 1;
}

static int Em2bFootHitCk(cEm2b* em)
{
    Mtx m;
    Vec pos;

    if (!(em->motion.seq_flag & 4)) {
        return 0;
    }
    if (em->pl_dist < 3000.0f * 3000.0f) {
        return 1;
    }
    PSMTXInverse(em->mat, m);
    PSMTXMultVec(m, &pPL->pos, &pos);
    if (pos.x > 2500.0f) {
        return 0;
    }
    if (pos.x < -2500.0f) {
        return 0;
    }
    if (pos.z > 7000.0f) {
        return 0;
    }
    if (pos.z < -2500.0f) {
        return 0;
    }
    return 1;
}

static int Em2bBehindCk(cEm2b* em)
{
    Mtx m;
    Vec pos;

    if (pPL->r_no[0] != 0) {
        return 0;
    }
    if (pPL->r_no[1] != 3) {
        return 0;
    }
    if (pG->rank < 4) {
        return 0;
    }
    if (Em2bOtherCk(em)) {
        return 0;
    }
    if (ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI)) > RAD(90.0f)) {
        return 0;
    }
    PSMTXInverse(pPL->mat, m);
    PSMTXMultVec(m, &em->pos, &pos);
    if (pos.x > 3500.0f) {
        return 0;
    }
    if (pos.x < -3500.0f) {
        return 0;
    }
    return 1;
}

static int Em2bDownHitCk(cEm2b* em)
{
    Mtx m;
    Vec pos;

    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    PSMTXInverse(em->mat, m);
    PSMTXMultVec(m, &pPL->pos, &pos);
    if (pos.x > -1500.0f && pos.x < 1500.0f && pos.y > -500.0f && pos.y < 500.0f && pos.z > 0.0f && pos.z < 5000.0f) {
        LifeDownSet(pPL, 9999, 0);
        PlSetFace(1);
        SetPlDamage(em, Em2bPlDamage_00);
        return 1;
    }
    return 0;
}

static int Em2bDownHitCkSub(cEm2b* em)
{
    Mtx m;
    Vec pos;

    if (pSUB == NULL) {
        return 0;
    }
    if (pSUB->dmg_info.isDamage()) {
        return 0;
    }
    if (pG->sub_costume == 2) {
        return 0;
    }
    PSMTXInverse(em->mat, m);
    PSMTXMultVec(m, &pSUB->pos, &pos);
    if (pos.x > -1500.0f && pos.x < 1500.0f && pos.y > -500.0f && pos.y < 500.0f && pos.z > 0.0f && pos.z < 5000.0f) {
        pG->sub_life = 0;
        SetSubDamage(em, Em2bSubDamage);
        return 1;
    }
    return 0;
}

/* Where the giant stands while it holds the player. */
static void Em2bCatchPos(cEm2b* em)
{
    EMI_POINT* emi;
    Vec pos;
    float min;
    float dist;
    float ang;
    int i;

    if (pG->room_no == 0x119) {
        em->pos.x = 114800.0f;
        em->pos.y = 2230.0f;
        em->pos.z = 8000.0f;
        return;
    }
    if (pG->emi == NULL) {
        return;
    }
    min = 1.0e16f;
    ang = em->ang.y;
    pos = em->pos;
    for (i = 0; i < pG->emi->num; i++) {
        emi = &pG->emi->point[i];
        if (emi->type != 0xD) {
            continue;
        }
        dist = SQ_DIST_XZ(&pPL->pos, &emi->pos);
        if (dist > min) {
            continue;
        }
        min = dist;
        ang = emi->ang;
        if (emi->kind == 1) {
            pos = emi->pos;
        }
    }
    if (ABSF(Muku2(em->ang.y, ang, PI)) < RAD(90.0f)) {
        em->ang.y = ang;
    } else {
        em->ang.y = ang + PI;
    }
    em->ang.y = LIMIT_ANGLE(em->ang.y);
    em->pos = pos;
}

/* The parasites on its back: type 0 = they go away, 1 = they come out. */
static void Em2bBloodSet(cEm2b* em, u32 type)
{
    EM2B_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    Vec sca;
    u32 i;
    u16 step = (*(u16*)EmMotion(em, 226) & 0x3FFF) / 10;

    for (i = 0; i < 10; i++) {
        if (wk->parasite_parts[i]) {
            ((cObj16*)wk->parasite_parts[i])->clearLostWait();
            wk->parasite_parts[i] = NULL;
        }
    }
    if (type == 0) {
        return;
    }
    for (i = 0; i < 10; i++) {
        if (i == 1) {
            continue;
        }
        if (i == 3) {
            continue;
        }
        if (i == 4) {
            continue;
        }
        if (i == 7) {
            continue;
        }
        switch (i) {
        case 0:
        default:
            pos.x = -474.64f;
            pos.y = 1089.79f;
            pos.z = -718.95f;
            break;
        case 1:
            pos.x = 690.68f;
            pos.y = 909.27f;
            pos.z = -592.16f;
            break;
        case 2:
            pos.x = -193.15f;
            pos.y = 750.07f;
            pos.z = -833.08f;
            break;
        case 3:
            pos.x = 60.29f;
            pos.y = 695.31f;
            pos.z = -703.91f;
            break;
        case 4:
            pos.x = 684.77f;
            pos.y = 1087.43f;
            pos.z = -437.2f;
            break;
        case 5:
            pos.x = -190.33f;
            pos.y = 1285.31f;
            pos.z = -590.69f;
            break;
        case 6:
            pos.x = 578.94f;
            pos.y = 1367.31f;
            pos.z = -413.35f;
            break;
        case 7:
            pos.x = 46.9f;
            pos.y = 1166.25f;
            pos.z = -573.56f;
            break;
        case 8:
            pos.x = -88.42f;
            pos.y = 1504.13f;
            pos.z = -523.64f;
            break;
        case 9:
            pos.x = 176.79f;
            pos.y = 1178.84f;
            pos.z = -605.74f;
            break;
        }
        switch (i) {
        case 0:
        default:
            ang.x = RAD(-70.0f);
            ang.y = 0.0f;
            ang.z = 0.0f;
            break;
        case 1:
            ang.x = RAD(-90.0f);
            ang.y = RAD(15.0f);
            ang.z = 0.0f;
            break;
        case 2:
            ang.x = RAD(-84.938f);
            ang.y = 0.0f;
            ang.z = 0.0f;
            break;
        case 3:
            ang.x = -1.9198623f;
            ang.y = RAD(-30.0f);
            ang.z = 0.0f;
            break;
        case 4:
            ang.x = RAD(-90.0f);
            ang.y = 0.0f;
            ang.z = 0.0f;
            break;
        case 5:
            ang.x = RAD(-100.0f);
            ang.y = RAD(80.0f);
            ang.z = RAD(20.0f);
            break;
        case 6:
            ang.x = RAD(-75.0f);
            ang.y = 0.0f;
            ang.z = 0.0f;
            break;
        case 7:
            ang.x = RAD(-120.0f);
            ang.y = 0.0f;
            ang.z = RAD(20.0f);
            break;
        case 8:
            ang.x = RAD(-70.0f);
            ang.y = 0.0f;
            ang.z = RAD(30.0f);
            break;
        case 9:
            ang.x = -0.69813174f;
            ang.y = 0.0f;
            ang.z = 0.0f;
            break;
        }
        switch (i) {
        case 1:
            sca.x = 1.5f;
            sca.y = 1.2f;
            sca.z = 1.5f;
            break;
        case 2:
            sca.x = 1.5f;
            sca.y = 0.8f;
            sca.z = 1.5f;
            break;
        case 3:
            sca.x = 1.5f;
            sca.y = 1.3f;
            sca.z = 1.5f;
            break;
        case 4:
            sca.x = 1.5f;
            sca.y = 2.0f;
            sca.z = 1.5f;
            break;
        case 5:
            sca.x = 1.5f;
            sca.y = 1.3f;
            sca.z = 1.5f;
            break;
        case 6:
            sca.x = 1.5f;
            sca.y = 0.9f;
            sca.z = 1.5f;
            break;
        case 0:
        case 7:
        default:
            sca.x = 1.5f;
            sca.y = 1.5f;
            sca.z = 1.5f;
            break;
        case 8:
        case 9:
            sca.x = 1.5f;
            sca.y = 1.0f;
            sca.z = 1.5f;
            break;
        }
        wk->parasite_parts[i] = SetObj16((u32)EmMotion(em, 224), (u32)EmMotion(em, 225), em, em, 2, 9, &pos, &ang);
        if (wk->parasite_parts[i]) {
            MotSetObj16(wk->parasite_parts[i], (u32)EmMotion(em, 226), 4, step * i);
            ((cObj16*)wk->parasite_parts[i])->setScale(&sca);
        }
    }
}

static int Em2bGetDamage(cEm2b* em)
{
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near = 0;
    int damage;

    if (yarare->dist2 < 8000.0f * 8000.0f) {
        near = 1;
    }
    damage = 10;
    if (em->dmg_info.kind < WEP_NUM) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (yarare->parts_no == 5) {
        damage += damage / 2;
    }
    switch (em->type) {
    case 0:
    default:
        break;
    case 1:
    case 3:
        damage = damage / 4 + 1;
        break;
    case 2:
        break;
    }
    return damage;
}

/* 1 = it may go to the player: no other giant is nearer. */
static int Em2bNearCk(cEm2b* em)
{
    int num = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);

        if (!other->isAlive()) {
            continue;
        }
        if (other->id != 0x2B) {
            continue;
        }
        if (other->hp <= 0) {
            continue;
        }
        if (other == em) {
            continue;
        }
        if (!other->checkStatus(EM_STATUS_5)) {
            continue;
        }
        if (other->pl_dist < em->pl_dist) {
            num++;
        }
    }
    if (num == 0) {
        return 1;
    }
    if (em->pl_dist > 12000.0f * 12000.0f) {
        return 1;
    }
    if (pG->room_no == 0x224 && SQ_DIST_XZ(&R224CenterPos, &em->pos) < 4000.0f * 4000.0f) {
        return 1;
    }
    return 0;
}

static void Em2bPushOther(cEm2b* em)
{
    Vec v;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);

        if (!other->isAlive()) {
            continue;
        }
        if (other->id != 0x2B) {
            continue;
        }
        if (other->hp <= 0) {
            continue;
        }
        if (other == em) {
            continue;
        }
        if (!other->checkStatus(EM_STATUS_5)) {
            continue;
        }
        PSVECSubtract(&em->pos, &other->pos, &v);
        v.y = 0.0f;
        if (v.x * v.x + v.z * v.z > 3000.0f * 3000.0f) {
            continue;
        }
        VECNormalize(&v, &v);
        PSVECScale(&v, &v, 3000.0f);
        PSVECAdd(&other->pos, &v, &em->pos);
        PartsWorldPosCalc(em);
    }
}

int cEm2b::ckParasite()
{
    return wk.parasite != NULL;
}

static void Em2bScaleMove(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    cParts* parts;
    Mtx m;
    Vec sca;

    if (em->r_no[0] != 3) {
        return;
    }
    if (em->r_no[1] == 1) {
        PSMTXIdentity(m);
        sca.x = 1.0f;
        sca.y = wk->sca_y;
        sca.z = 1.0f;
        ScaleMatrix(m, sca);
        for (parts = em->parts; parts; parts = parts->next_parts) {
            PSMTXConcat(m, parts->mat, parts->mat);
            parts->mat[3][0] = parts->world.x;
            parts->mat[3][1] = parts->world.y;
            parts->mat[3][2] = parts->world.z;
        }
    }
}

/* 1 = there is another giant. */
static int Em2bOtherCk(cEm2b* em)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);

        if (!other->isAlive()) {
            continue;
        }
        if (other->id != 0x2B) {
            continue;
        }
        if (other->hp <= 0) {
            continue;
        }
        if (other == em) {
            continue;
        }
        if (!other->checkStatus(EM_STATUS_5)) {
            continue;
        }
        return 1;
    }
    return 0;
}

/* 1 = it falls into the pit in the middle of the room and dies; near the pit it is kept at the edge. */
int cEm2b::ckR224Drop()
{
    float dist;
    Vec v;

    if (hp <= 0) {
        return 0;
    }
    if (pG->room_no != 0x224) {
        return 0;
    }
    dist = SQ_DIST_XZ(&pos, &R224CenterPos);
    if (dist > 8000.0f * 8000.0f) {
        return 0;
    }
    if ((int)pG->room_flag[0] >= 0) { /* not RMF_LID_OPEN */
        return 0;
    }
    if (dist > 5000.0f * 5000.0f) {
        PSVECSubtract(&pos, &R224CenterPos, &v);
        VECNormalize(&v, &v);
        v.y = 0.0f;
        PSVECScale(&v, &v, 8000.0f);
        PSVECAdd(&R224CenterPos, &v, &v);
        v.y = 0.0f;
        cModel::setPos(v);
        return 0;
    }
    hp = 0;
    EmSetDie(this);
    EmSetDieCnt(this);
    atari_info.off();
    r_no[0] = 3;
    r_no[1] = 3;
    r_no[2] = 0;
    r_no[3] = 0;
    return 1;
}

static void Em2bYaguraCk(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;

    wk->yagura = NULL;
    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObj* obj = ObjMgr.fastAt(i);

        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != 0x39) {
            continue;
        }
        if (SQ_DIST(&em->pos, &obj->pos) > 8000.0f * 8000.0f) {
            continue;
        }
        wk->yagura = (cObjYagura*)obj;
        return;
    }
}

static void Em2bTexRenderSet(cEm2b* em)
{
    EM2B_WORK* wk = &em->wk;
    TEXBLEND_TBL* tbl = &wk->tex_blend;
    TexRenderMng* tex;

    if (pG->room_no == 0x224) {
        wk->tex_render = Ctrl12GetTexRenderEm2b(wk->ctrl12);
        if (wk->tex_render) {
            tbl->num = 1;
            tbl->field_0x01 = 0;
            tbl->tex[0].no = 0xF7;
            tbl->tex[0].render_no = wk->tex_render->no;
            wk->tex_render->type = (RTX_REPTYPE)1;
            tex = wk->tex_render;
            tex->width = 64;
            tex->height = 64;
        }
    }
}

int cEm2b::ckSit()
{
    if (wk.flag & 0x4000) {
        return 1;
    }
    return 0;
}
