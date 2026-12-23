/* The Regenerator: grows again, five parasites in its body that only the infrared scope shows. */
#include "new.h"
#include "light.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em36.h"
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
#include "sub.h"
#include "math.h"
#include "item.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_wep.h"
#include "obj00.h"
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

/* The functions of this file in their order; Em36_R1_1B = the state r_no[1] 0x1B. */
void Em36Init(cEm* em);
static void Em36DamageCk(cEm36* em);
static void Em36_R0_Init(cEm36* em);
static void Em36_R0_Move(cEm36* em);
static void Em36_R1_ck_none(cEm36* em);
static void Em36_R1_1A(cEm36* em);
static void Em36_R1_1B(cEm36* em);
static void Em36_R1_1C(cEm36* em);
static void Em36_R1_1D(cEm36* em);
static void Em36_R1_1E(cEm36* em);
static void Em36_R1_00(cEm36* em);
static void Em36_R1_01(cEm36* em);
static void Em36_R1_02(cEm36* em);
static void Em36_R1_03(cEm36* em);
static void Em36_R1_04(cEm36* em);
static void Em36_R1_05(cEm36* em);
static void Em36_R1_06(cEm36* em);
static void Em36_R1_07(cEm36* em);
static void Em36_R1_08(cEm36* em);
static void Em36_R1_09(cEm36* em);
static void Em36PlDamage_00(cPlayer* pl);
static void Em36SubDamage_00();
static void Em36_R1_ck_0A(cEm36* em);
static void Em36_R1_0A(cEm36* em);
static void Em36_R1_0B(cEm36* em);
static void Em36PlCatch_00(cPlayer* pl);
static void Em36_R1_ck_0C(cEm36* em);
static void Em36_R1_0C(cEm36* em);
static void Em36_R1_0D(cEm36* em);
static void Em36PlCatch_01(cPlayer* pl);
static void Em36_R1_0E(cEm36* em);
static void Em36PlCatch_02(cPlayer* pl);
static void Em36_R1_ck_0F(cEm36* em);
static void Em36_R1_0F(cEm36* em);
static void Em36_R1_17(cEm36* em);
static void Em36_R1_18(cEm36* em);
static void Em36_R1_19(cEm36* em);
static void Em36_R1_10(cEm36* em);
static void Em36_R1_11(cEm36* em);
static void Em36_R1_12(cEm36* em);
static void Em36_R1_13(cEm36* em);
static void Em36_R1_ck_14(cEm36* em);
static void Em36_R1_14(cEm36* em);
static void Em36_R1_15(cEm36* em);
static void Em36PlCatch_03(cPlayer* pl);
static void Em36_R1_16(cEm36* em);
static void Em36_R0_Damage(cEm36* em);
static void Em36_R1_Dm_00(cEm36* em);
static void Em36_R1_Dm_01(cEm36* em);
static void Em36_R1_Dm_02(cEm36* em);
static void Em36_R1_Dm_03(cEm36* em);
static void Em36_R1_Dm_04(cEm36* em);
static void Em36_R1_Dm_05(cEm36* em);
static void Em36_R0_Die(cEm36* em);
static void Em36_R1_Die_00(cEm36* em);
static void Em36_R1_Die_01(cEm36* em);
static void Em36RouteCk(cEm36* em);
static void Em36WaistMove(cEm36* em);
static bool Em36PartsHitCk(cEm36* em, u32 no, int parts);
static bool Em36AtkHitCk(cEm36* em, u32 no, Vec* pos, Vec* old);
static int Em36HitPartsNo(cEm36* em);
static int Em36PartsBreak(cEm36* em);
static bool Em36CrawlCk(cEm36* em);
static void Em36PartsRevive(cEm36* em);
static void Em36YarareSwitch(cEm36* em);
static bool Em36CatchCk(cEm36* em);
static bool Em36CatchCk2(cEm36* em);
static bool Em36CatchCk3(cEm36* em);
static bool Em36WallBetweenCk(cEm36* em);
static void Em36ParasiteSet(cEm36* em);
static void Em36ParasiteMove(cEm36* em);
static void Em36FloorMove(cEm36* em);
static int Em36GetDamage(cEm36* em);
static void Em36HitEffSet(cEm36* em, u32 no);
static void Em36DoorCk(cEm36* em);
static bool Em36NextAct(cEm36* em);
static void Em36SetPartsModel(cEm36* em, u32 no, u32 type);
static void Em36EffMove(cEm36* em);
static void Em36PartsLost(cEm36* em, u32 no);
static void Em36BloodSet(cEm36* em);
static bool Em36FindCk(cEm36* em);
static bool Em36WallCk(cEm36* em);
static bool Em36WallAngCk(cEm36* em);
static void Em36BreathSe(cEm36* em);
static void Em36MotionVoice(cEm36* em);
static void Em36SetVoice(cEm36* em, u32 no, u32 wait);
static void Em36NeedleMove(cEm36* em);
static bool Em36FlashCk(cEm36* em);
static void Em36ScaleMove(cEm36* em);

/* Whether the motion of a model is at this frame. */
#define FRAME(m, n) ((m)->motion.seq_frame > (n) - 0.3f && (m)->motion.seq_frame < (n) + 0.3f)

typedef void (*Em36Func)(cEm36* em);

/* By r_no[0]. */
static Em36Func Em36_R0_tbl[] = {
    Em36_R0_Init, Em36_R0_Move, Em36_R0_Damage, Em36_R0_Die,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em36Func Em36_R1_tbl[] = {
    Em36_R1_ck_none, Em36_R1_00,
    Em36_R1_ck_none, Em36_R1_01,
    Em36_R1_ck_none, Em36_R1_02,
    Em36_R1_ck_none, Em36_R1_03,
    Em36_R1_ck_none, Em36_R1_04,
    Em36_R1_ck_none, Em36_R1_05,
    Em36_R1_ck_none, Em36_R1_06,
    Em36_R1_ck_none, Em36_R1_07,
    Em36_R1_ck_none, Em36_R1_08,
    Em36_R1_ck_none, Em36_R1_09,
    Em36_R1_ck_0A, Em36_R1_0A,
    Em36_R1_ck_none, Em36_R1_0B,
    Em36_R1_ck_0C, Em36_R1_0C,
    Em36_R1_ck_none, Em36_R1_0D,
    Em36_R1_ck_none, Em36_R1_0E,
    Em36_R1_ck_0F, Em36_R1_0F,
    Em36_R1_ck_none, Em36_R1_10,
    Em36_R1_ck_none, Em36_R1_11,
    Em36_R1_ck_none, Em36_R1_12,
    Em36_R1_ck_none, Em36_R1_13,
    Em36_R1_ck_14, Em36_R1_14,
    Em36_R1_ck_none, Em36_R1_15,
    Em36_R1_ck_none, Em36_R1_16,
    Em36_R1_ck_none, Em36_R1_17,
    Em36_R1_ck_none, Em36_R1_18,
    Em36_R1_ck_none, Em36_R1_19,
    Em36_R1_ck_none, Em36_R1_1A,
    Em36_R1_ck_none, Em36_R1_1B,
    Em36_R1_ck_none, Em36_R1_1C,
    Em36_R1_ck_none, Em36_R1_1D,
    Em36_R1_ck_none, Em36_R1_1E,
};

static Em36Func Em36_Dm_tbl[] = {
    Em36_R1_Dm_00, Em36_R1_Dm_01, Em36_R1_Dm_02, Em36_R1_Dm_03, Em36_R1_Dm_04, Em36_R1_Dm_05,
};

static Em36Func Em36_Die_tbl[] = {
    Em36_R1_Die_00, Em36_R1_Die_01,
};

/* How hard it hits. */
static ATK_INFO Em36_atk[] = {
    { 400.0f, 8, 780, 0, 10 },
    { 1500.0f, 8, 780, 0, 10 },
};

/* Which part takes whose place when a motion is mirrored. */
static s16 Em36_parts_tbl[] = {
      0,   1,   2,   3,   4,  11,  12,  13,  14,  15,  16,   5,   6,   7,   8,   9,
     10,  17,  22,  23,  24,  25,  18,  19,  20,  21,  27,  26,  28,  29,  30,  31,
     35,  36,  37,  32,  33,  34,  38,  39,  40,  41,  42,  44,  43,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

/* The five parasites: the parts of the body, places and directions there. */
static u8 Em36_parasite_parts[] = { 3, 2, 45, 0, 2 };

static Vec Em36_parasite_pos[5] = {
    { -129.0f, -59.0f, 146.0f },
    { 121.0f, -30.0f, 234.0f },
    { -130.0f, 43.0f, 214.0f },
    { 138.0f, -65.0f, 190.0f },
    { 97.0f, -65.0f, -182.0f },
};

static Vec Em36_parasite_ang[5] = {
    { RAD(-27.0f), 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { RAD(10.0f), 0.0f, 0.0f },
    { RAD(10.0f), 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};

/* The tentacles that come out where a part is shot off, three for each part. */
static Vec Em36_tentacle_pos[7][3] = {
    { { 0.0f, 0.0f, 0.0f }, { -120.0f, 150.0f, 0.0f }, { 120.0f, 150.0f, 0.0f } },
    { { 0.0f, 0.0f, 50.0f }, { -50.0f, 0.0f, 0.0f }, { 50.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 20.0f }, { -20.0f, 0.0f, 0.0f }, { 20.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 20.0f }, { -20.0f, 0.0f, 0.0f }, { 20.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

static Vec Em36_tentacle_ang[7][3] = {
    { { RAD(30.0f), 0.0f, 0.0f }, { RAD(135.0f), RAD(30.0f), 0.0f }, { RAD(135.0f), RAD(-30.0f), 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, RAD(90.0f) }, { 0.0f, 0.0f, RAD(90.0f) }, { 0.0f, 0.0f, RAD(90.0f) } },
    { { 0.0f, 0.0f, RAD(-90.0f) }, { 0.0f, 0.0f, RAD(-90.0f) }, { 0.0f, 0.0f, RAD(-90.0f) } },
    { { 0.0f, 0.0f, RAD(180.0f) }, { 0.0f, 0.0f, RAD(180.0f) }, { 0.0f, 0.0f, RAD(180.0f) } },
    { { 0.0f, 0.0f, RAD(180.0f) }, { 0.0f, 0.0f, RAD(180.0f) }, { 0.0f, 0.0f, RAD(180.0f) } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

static u8 Em36_tentacle_parts[] = { 1, 4, 7, 13, 19, 23, 0 };

/* The needles of the kinds 2 and 3: their parts, and how long they are: drawn in, out, and at the two attacks. */
static u8 Em36_needle_parts[] = { 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59 };

static Vec Em36_needle_sca[14] = {
    { 3.0f, 3.0f, 3.0f },
    { 2.0f, 2.0f, 2.0f },
    { 1.5f, 1.5f, 1.5f },
    { 4.0f, 4.0f, 4.0f },
    { 4.0f, 4.0f, 4.0f },
    { 3.0f, 3.0f, 3.0f },
    { 4.0f, 4.0f, 4.0f },
    { 4.0f, 4.0f, 4.0f },
    { 3.0f, 3.0f, 3.0f },
    { 2.0f, 1.5f, 2.0f },
    { 2.0f, 1.5f, 2.0f },
    { 2.0f, 1.5f, 2.0f },
    { 2.0f, 1.5f, 2.0f },
    { 4.0f, 4.0f, 4.0f },
};

static Vec Em36_needle_sca2[14] = {
    { 6.0f, 6.0f, 6.0f },
    { 2.0f, 2.0f, 2.0f },
    { 1.5f, 1.5f, 1.5f },
    { 4.0f, 4.0f, 4.0f },
    { 4.0f, 4.0f, 4.0f },
    { 3.0f, 3.0f, 3.0f },
    { 4.0f, 4.0f, 4.0f },
    { 4.0f, 4.0f, 4.0f },
    { 3.0f, 3.0f, 3.0f },
    { 2.0f, 1.5f, 2.0f },
    { 2.0f, 1.5f, 2.0f },
    { 2.0f, 1.5f, 2.0f },
    { 2.0f, 1.5f, 2.0f },
    { 6.0f, 6.0f, 6.0f },
};

static Vec Em36_needle_sca3[14] = {
    { 8.0f, 8.0f, 8.0f },
    { 4.0f, 4.0f, 4.0f },
    { 3.0f, 3.0f, 3.0f },
    { 8.0f, 8.0f, 8.0f },
    { 8.0f, 8.0f, 8.0f },
    { 6.0f, 6.0f, 6.0f },
    { 8.0f, 8.0f, 8.0f },
    { 8.0f, 8.0f, 8.0f },
    { 6.0f, 6.0f, 6.0f },
    { 4.0f, 3.0f, 4.0f },
    { 4.0f, 3.0f, 4.0f },
    { 4.0f, 3.0f, 4.0f },
    { 4.0f, 3.0f, 4.0f },
    { 8.0f, 8.0f, 8.0f },
};

extern "C" void _prolog()
{
    EmInitFunc = Em36Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em36Init(cEm* em)
{
    cEm36* em36 = (cEm36*)em;

    em = new (em) cEm36;
    em36->motion.state |= 0x00800000;
}

static void Em36DamageCk(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    u32 near;
    u32 i;

    if (Em36FlashCk(em)) {
        return;
    }
    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            if (wk->area_dmg_wait == 0) {
                wk->area_dmg_wait = 120;
                wk->flag |= 0x200;
                LifeDownSet2(em, 1000, 0, 0);
                if (em->hp <= 0) {
                    EmSetDie(em);
                    EmReserveDropItem(em);
                    EmSetDieCnt(em);
                    if (wk->flag & 0x100) {
                        em->r_no[0] = 2;
                        em->r_no[1] = 5;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                    if (wk->flag & 0x20) {
                        em->r_no[0] = 3;
                        em->r_no[1] = 1;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                    em->r_no[0] = 3;
                    em->r_no[1] = 0;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->flag & 0x40) {
                    return;
                }
                if (wk->flag & 0x100) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 5;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->flag & 0x20) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 3;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                em->r_no[0] = 2;
                em->r_no[1] = 1;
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
    if (em->dmg_info.kind == WEP_EGG) {
        return;
    }
    if (em->dmg_info.kind == WEP_EGG_BROWN) {
        return;
    }
    if (em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 17;
    }
    wk->flag |= 0x200;
    yarare = em->dmg_info.yarare;
    near = 0;
    if (yarare->dist2 < 36000000.0f) {
        near = 1;
    }
    LifeDownSet2(em, Em36GetDamage(em), 0, 0);
    SndCall(8, 0x1C, &em->pos, em->id, 0, em);
    if (em->dmg_info.kind == WEP_LAUNCHER || em->dmg_info.kind == WEP_BLAST) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        EmReserveDropItem(em);
        EmSetDieCnt(em);
        if (wk->flag & 0x100) {
            em->r_no[0] = 2;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->flag & 0x20) {
            em->r_no[0] = 3;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x40) {
        Em36BloodSet(em);
        return;
    }
    if (wk->flag & 0x100) {
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_LAUNCHER:
        case WEP_KNIFE:
        case WEP_VP70:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_RUGER:
        case WEP_KLAUSER_BLADE:
            Em36BloodSet(em);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                if (!Em36PartsBreak(em)) {
                    Em36BloodSet(em);
                }
            }
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_MAGNUM:
        case WEP_ADA_HK_SNIPER:
        case WEP_WESKER_GOVERNMENT:
            if (!Em36PartsBreak(em)) {
                Em36BloodSet(em);
            }
            break;
        case WEP_MINE:
            Em36BloodSet(em);
            break;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x20) {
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
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_WESKER_RUGER:
            if ((u8)(Rnd() % 10) == 5) {
                if (!Em36PartsBreak(em)) {
                    Em36BloodSet(em);
                }
                break;
            }
            Em36BloodSet(em);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                if (!Em36PartsBreak(em)) {
                    Em36BloodSet(em);
                }
            }
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_MAGNUM:
        case WEP_WESKER_GOVERNMENT:
            if (!Em36PartsBreak(em)) {
                Em36BloodSet(em);
            }
            break;
        case WEP_LAUNCHER:
        case WEP_MINE:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_HUNK_HAND_GRE:
        case WEP_KLAUSER_BLADE:
            Em36BloodSet(em);
            break;
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_ADA_HK_SNIPER:
            if (STA_CK(STATUS_FLAG_25)) {
                for (i = 0; i < 5; i++) {
                    EM36_PARASITE* parasite = &wk->parasite[i];
                    if (parasite->obj && yarare == &wk->yarare[parasite->yarare]) {
                        em->r_no[0] = 2;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        return;
                    }
                }
            }
            if (!Em36PartsBreak(em)) {
                Em36BloodSet(em);
            }
            break;
        }
        em->r_no[0] = 2;
        em->r_no[1] = 3;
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
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        if ((u8)(Rnd() % 10) == 5 && Em36PartsBreak(em)) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        Em36BloodSet(em);
        return;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            if (!Em36PartsBreak(em)) {
                Em36BloodSet(em);
            }
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    case WEP_LAUNCHER:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_GRE_LIGHT:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_KLAUSER_BLADE:
        Em36BloodSet(em);
        em->r_no[0] = 2;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_MAGNUM:
    case WEP_KLAUSER_BOW:
    case WEP_WESKER_GOVERNMENT:
        if (!Em36PartsBreak(em)) {
            Em36BloodSet(em);
        }
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_ADA_HK_SNIPER:
        if (STA_CK(STATUS_FLAG_25)) {
            for (i = 0; i < 5; i++) {
                EM36_PARASITE* parasite = &wk->parasite[i];
                if (parasite->obj && yarare == &wk->yarare[parasite->yarare]) {
                    em->r_no[0] = 2;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
            }
        }
        if (!Em36PartsBreak(em)) {
            Em36BloodSet(em);
        }
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    case WEP_MINE:
        Em36BloodSet(em);
        return;
    }
}

void cEm36::move()
{
    cEm36* em = this;
    EM36_WORK* wk = &em->wk;
    float old_dist;
    float dist;
    u16 flag;
    u32 i;

    if (em->r_no[0] != 0) {
        Em36DamageCk(em);
    }
    wk->flag &= ~0x2BFDDF;
    if (wk->wait_time) {
        wk->wait_time--;
    }
    if (wk->area_dmg_wait) {
        wk->area_dmg_wait--;
    }
    for (i = 0; i < 7; i++) {
        if (wk->lost_time[i]) {
            wk->lost_time[i]--;
        }
    }
    wk->eff_count++;
    if (wk->catch_time) {
        wk->catch_time--;
        if (wk->catch_time == 0) {
            em->atari_info.flag &= ~0x4;
        }
    }
    em->clearStatus(EM_STATUS_3);
    Em36RouteCk(em);
    if (wk->flag & 1) {
        if (wk->reach_wait) {
            wk->reach_wait--;
        }
        if (wk->approach_wait) {
            wk->approach_wait--;
        }
    }
    Em36_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    if (em->motion.seq_flag & 0x80) {
        wk->flag |= 0xA0;
        em->setStatus(EM_STATUS_3);
    }
    Em36WaistMove(em);
    Em36FloorMove(em);
    em->partsWorldCalc();
    Em36ScaleMove(em);
    old_dist = SQRTF(SQ_DIST_XZ(&em->old_pos, &em->pos));
    if (em->motion.seq_flag & 0x20) {
        em->atari_info.flag |= 0x8;
    } else {
        em->atari_info.flag &= ~0x8;
    }
    flag = em->atari_info.flag;
    if (em->motion.seq_flag & 0x20) {
        em->atari_info.flag &= ~0x100;
    }
    EmAtCheck(em);
    em->atari_info.move();
    if (wk->flag & 0x400) {
        SatMgr.checkAir(em, 0x1C2810);
    } else {
        SatMgr.check(em, 0);
    }
    em->atari_info.flag = flag;
    dist = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    if (dist < old_dist * 0.5f) {
        wk->stop_count++;
    } else {
        wk->stop_count = 0;
    }
    Em36YarareSwitch(em);
    Em36ParasiteMove(em);
    Em36PartsRevive(em);
    Em36EffMove(em);
    Em36MotionVoice(em);
    Em36NeedleMove(em);
}

static void Em36_R0_Init(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    u32 i;

    switch (em->type) {
    case 0:
    default:
        if (!em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 19))) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 1:
        if (!em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 20))) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 2:
    case 3:
        if (!em->modelInit(DataAdr(em->motion_data, 21), DataAdr(em->motion_data, 36))) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }    Em36SetPartsModel(em, 0, 0);
    Em36SetPartsModel(em, 1, 0);
    Em36SetPartsModel(em, 2, 0);
    Em36SetPartsModel(em, 3, 0);
    Em36SetPartsModel(em, 4, 0);
    Em36SetPartsModel(em, 5, 0);
    Em36SetPartsModel(em, 6, 0);
    em->parts_tbl = (s32)Em36_parts_tbl;
    EspDataLoad(DataAdr(em->motion_data, 37), 0x2D, ESP_DATALOAD_FLG_0);
    em->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 400.0f, 300.0f, 300.0f, 1000.0f, 1, 0x2000, 10);
    em->state.setFlag(1);
    YarareInit(em, 0.0f, 30.0f, 40.0f, 190.0f, 50.0f, 2, 1);
    YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 100.0f, 0.0f, 1, 0);
    YarareAdd(em, &wk->yarare[1], 0.0f, 0.0f, 0.0f, 100.0f, 0.0f, 1, 0);
    YarareAdd(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 100.0f, 0.0f, 1, 0);
    YarareAdd(em, &wk->yarare[3], 0.0f, 0.0f, 0.0f, 100.0f, 0.0f, 1, 0);
    YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 100.0f, 0.0f, 1, 0);
    YarareAdd(em, &wk->yarare[5], 35.0f, -150.0f, 70.0f, 180.0f, 50.0f, 3, 1);
    YarareAdd(em, &wk->yarare[6], -35.0f, -150.0f, 70.0f, 180.0f, 50.0f, 3, 1);
    YarareAdd(em, &wk->yarare[7], 50.0f, 0.0f, 0.0f, 180.0f, 0.0f, 3, 1);
    YarareAdd(em, &wk->yarare[8], -50.0f, 0.0f, 0.0f, 180.0f, 0.0f, 3, 1);
    YarareAdd(em, &wk->yarare[9], 70.0f, 125.0f, -60.0f, 130.0f, 0.0f, 3, 1);
    YarareAdd(em, &wk->yarare[10], -70.0f, 125.0f, -60.0f, 130.0f, 0.0f, 3, 1);
    YarareAdd(em, &wk->yarare[11], 50.0f, -100.0f, 0.0f, 180.0f, 0.0f, 18, 1);
    YarareAdd(em, &wk->yarare[12], -50.0f, -100.0f, 0.0f, 180.0f, 0.0f, 18, 1);
    YarareAdd(em, &wk->yarare[13], 0.0f, 0.0f, 0.0f, 95.0f, 100.0f, 4, 1);
    YarareAdd(em, &wk->yarare[14], 0.0f, 10.0f, 30.0f, 110.0f, 80.0f, 5, 1);
    YarareAdd(em, &wk->yarare[15], 0.0f, 50.0f, -20.0f, 110.0f, 35.0f, 5, 1);
    YarareAdd(em, &wk->yarare[16], -10.0f, -300.0f, 20.0f, 130.0f, 200.0f, 19, 1);
    YarareAdd(em, &wk->yarare[17], 0.0f, -500.0f, 0.0f, 85.0f, 550.0f, 20, 1);
    YarareAdd(em, &wk->yarare[18], 10.0f, -300.0f, 20.0f, 130.0f, 200.0f, 23, 1);
    YarareAdd(em, &wk->yarare[19], 0.0f, -500.0f, 0.0f, 85.0f, 550.0f, 24, 1);
    YarareAdd(em, &wk->yarare[20], -80.0f, 0.0f, 0.0f, 95.0f, 80.0f, 7, 3);
    YarareAdd(em, &wk->yarare[21], -110.0f, 5.0f, 0.0f, 80.0f, 130.0f, 8, 3);
    YarareAdd(em, &wk->yarare[22], -230.0f, 5.0f, 5.0f, 78.0f, 200.0f, 9, 3);
    YarareAdd(em, &wk->yarare[23], -200.0f, 10.0f, 10.0f, 60.0f, 150.0f, 10, 3);
    YarareAdd(em, &wk->yarare[24], -50.0f, -10.0f, 15.0f, 80.0f, 0.0f, 11, 3);
    YarareAdd(em, &wk->yarare[25], 0.0f, 0.0f, 0.0f, 95.0f, 80.0f, 13, 3);
    YarareAdd(em, &wk->yarare[26], -20.0f, 5.0f, 0.0f, 80.0f, 130.0f, 14, 3);
    YarareAdd(em, &wk->yarare[27], 30.0f, 5.0f, 5.0f, 78.0f, 200.0f, 15, 3);
    YarareAdd(em, &wk->yarare[28], 50.0f, 10.0f, 10.0f, 60.0f, 150.0f, 16, 3);
    YarareAdd(em, &wk->yarare[29], 50.0f, -10.0f, 15.0f, 80.0f, 0.0f, 17, 3);
    Em36ParasiteSet(em);
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    wk->eff_kind_catch = 0x41;
    wk->eff_kind_head = 0x42;
    wk->eff_kind = 0x43;
    wk->eff_kind_hit = 0x44;
    wk->eff_kind_lost = 0x45;
    wk->flag = 0;
    wk->field_0x910 = 0;
    wk->wait_time = 0;
    wk->reach_wait = (u8)(Rnd() % 150) + 150;
    wk->approach_wait = Rnd() % 600 + 450;
    wk->sca_y = 1.0f;
    wk->catch_time = 0;
    for (i = 0; i < 14; i++) {
        wk->needle[i] = 0.0f;
    }
    for (i = 0; i < 7; i++) {
        wk->tentacle[i][0] = NULL;
        wk->tentacle[i][1] = NULL;
        wk->tentacle[i][2] = NULL;
    }
    switch (em->set_no) {
    case 0:
    default:
        switch (em->type) {
        case 0:
        case 1:
        default:
            EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->eff_kind_head, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        case 2:
        case 3:
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        }
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 38), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        break;
    case 1:
        em->r_no[0] = 1;
        em->r_no[1] = 0x1A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 38), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        break;
    case 2:
        switch (em->type) {
        case 0:
        case 1:
        default:
            EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->eff_kind_head, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        case 2:
        case 3:
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x1C;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        em->setStatus(EM_STATUS_5);
        MotionSetCore(em, &em->motion, EmMotion(em, 38), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        break;
    case 3:
        em->r_no[0] = 1;
        em->r_no[1] = 0x1D;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        em->clearStatus(EM_STATUS_5);
        MotionSetCore(em, &em->motion, EmMotion(em, 151), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        break;
    case 4:
        em->r_no[0] = 1;
        em->r_no[1] = 0x1E;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        em->clearStatus(EM_STATUS_5);
        MotionSetCore(em, &em->motion, EmMotion(em, 155), NULL, 0, 0x100, 0);
        MotionMove(em, NULL);
        break;
    }
    Em36_R0_Move(em);
}

static void Em36_R0_Move(cEm36* em)
{
    Em36_R1_tbl[em->r_no[1] * 2](em);
    Em36_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em36_R1_ck_none(cEm36* em)
{
}

static void Em36_R1_1A(cEm36* em)
{
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 136), NULL, 0, 5, 0);
        em->pos.x = -8906.54f;
        em->pos.y = 1005.07f;
        em->pos.z = -4882.06f;
        em->ang.y = 1.8358682f;
        em->atari_info.off();
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

static void Em36_R1_1B(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 38), NULL, 0, 5, 0);
        switch (em->type) {
        case 0:
        case 1:
        default:
            EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->eff_kind_head, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        case 2:
        case 3:
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        }
        em->pos.x = -6050.54f;
        em->pos.y = 0.0f;
        em->pos.z = -3660.0f;
        em->ang.y = 1.573289f;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->em_flag & 1) {
            em->em_flag &= ~1;
            wk->flag |= 0x200;
            em->setStatus(EM_STATUS_5);
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            em->atari_info.on();
        }
        break;
    }
}

static void Em36_R1_1C(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 38), NULL, 0, 5, 0);
        em->setStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->em_flag & 1) {
            em->em_flag &= ~1;
            wk->flag |= 0x200;
            wk->approach_wait = 300;
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em36_R1_1D(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->pos.x = -1767.99f;
        em->pos.y = 0.0f;
        em->pos.z = -4187.12f;
        em->ang.y = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 151), EmMotion(em, 152), 0, 5, 0);
        em->hp = 0;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->em_flag & 1) {
            em->em_flag &= ~1;
            em->hp = em->max_hp;
            em->setStatus(EM_STATUS_5);
            wk->flag |= 0x200;
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 153), EmMotion(em, 154), 0, 1, 0);
        switch (em->type) {
        case 0:
        case 1:
        default:
            EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->eff_kind_head, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        case 2:
        case 3:
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->lost & 0xC) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x16;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em36_R1_1E(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->pos.x = -7148.93f;
        em->pos.y = 899.44f;
        em->pos.z = -29680.91f;
        em->ang.y = PI;
        em->hp = 0;
        em->atari_info.off();
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 155), EmMotion(em, 156), 0, 0x100, 0);
        MotionMove(em, NULL);
        if (!(em->em_flag & 1)) {
            break;
        }
        em->em_flag &= ~1;
        em->atari_info.on();
        em->hp = em->max_hp;
        em->setStatus(EM_STATUS_5);
        wk->flag |= 0x200;
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 155), EmMotion(em, 156), 0, 1, 0);
        switch (em->type) {
        case 0:
        case 1:
        default:
            EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->eff_kind_head, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        case 2:
        case 3:
            EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
            break;
        }
        wk->timer = 98;
        em->r_no[2]++;
    case 3:
        em->dmg_info.time = 2;
        if (em->motion.seq_flag & 4) {
            wk->flag |= 0x40;
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->flag |= 0x2000;
        }
        if (MotionMove(em, NULL)) {
            if (wk->target_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            if (em->pl_dist > 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em36_R1_00(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 38), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (pG->pl_life > 0) {
            Em36FindCk(em);
            if ((wk->flag & 0x200) && wk->wait_time == 0) {
                if (wk->target_ang_abs > RAD(135.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 3;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                if (em->pl_dist > 9000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
        }
        break;
    }
    if (Em36CrawlCk(em)) {
        return;
    }
    Em36BreathSe(em);
}

static void Em36_R1_01(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (em->type) {
        case 0:
        case 1:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 39), EmMotion(em, 40), 10, 5, 0);
            break;
        case 2:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 45), EmMotion(em, 46), 10, 5, 0);
            break;
        }
        wk->timer = (u8)(Rnd() % 6) + 6;
        wk->timer2 = 0;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL) && (wk->flag & 1)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                wk->wait_time = 30;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (Em36NextAct(em)) {
            break;
        }
        if (wk->target_ang_abs > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        if (em->type < 2 && !(wk->flag & 4) && wk->approach_wait == 0 && (wk->flag & 1) && em->pl_dist > 25000000.0f
            && em->pl_dist < 100000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em36CrawlCk(em)) {
        return;
    }
    if (pG->pl_life <= 0) {
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em36DoorCk(em);
    if (Em36WallCk(em)) {
        return;
    }
    if (Em36WallAngCk(em)) {
        return;
    }
    Em36BreathSe(em);
    switch (em->type) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
        if (wk->timer2) {
            wk->timer2--;
        } else {
            wk->timer2 = 59;
            SndCall(8, 0x2E, &em->pos, em->id, 0, em);
        }
        break;
    }
}

static void Em36_R1_02(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (em->type) {
        case 0:
        case 1:
        default:
            wk->approach_wait = Rnd() % 450 + 450;
            MotionSetCore(em, &em->motion, EmMotion(em, 41), EmMotion(em, 42), 10, 5, 0);
            break;
        case 2:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 47), EmMotion(em, 48), 10, 5, 0);
            break;
        }
        wk->timer = (u8)(Rnd() % 3) + 4;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL) && (wk->flag & 1)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                wk->wait_time = 30;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (Em36NextAct(em)) {
            break;
        }
        if (wk->target_ang_abs > RAD(135.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em36CrawlCk(em)) {
        return;
    }
    if (pG->pl_life <= 0) {
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    Em36DoorCk(em);
    if (Em36WallCk(em)) {
        return;
    }
    if (Em36WallAngCk(em)) {
        return;
    }
    Em36BreathSe(em);
}

static void Em36_R1_03(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float ang;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 43), EmMotion(em, 44), 3, 1, 0);
        wk->turn_ang = em->ang.y + PI;
        wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->target_pos, wk->turn_ang, RAD(5.625f));
        wk->turn_ang += ang;
        wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (em->type < 2 && !(wk->flag & 4) && wk->approach_wait == 0 && (wk->flag & 1) && em->pl_dist > 25000000.0f
                && em->pl_dist < 100000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else {
            if (wk->lost & 0x10) {
                pos = pPL->pos;
            } else {
                GetPlPos(&pos, 18.0f, NULL);
            }
            Em36NextAct(em);
        }
        break;
    }
    Em36BreathSe(em);
}

static void Em36_R1_04(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float floor;
    int end;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 144), EmMotion(em, 145), 3, 1, 0);
        wk->field_0x14 = 0;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->wall_ang, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        wk->flag |= 0x440;
        em->setStatus(EM_STATUS_3);
        end = MotionMove(em, NULL);
        if (!(em->motion.seq_flag & 0x20)) {
            pos = em->pos;
            pos.y = em->old_pos.y;
            floor = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
                MotionSetCore(em, &em->motion, EmMotion(em, 146), NULL, 3, 1, 0);
                MotionMove(em, NULL);
                em->r_no[2] = 2;
                break;
            }
            if (end) {
                MotionSetCore(em, &em->motion, EmMotion(em, 146), NULL, 3, 1, 0);
                em->r_no[2] = 2;
            }
        }
        break;
    case 2:
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em36BreathSe(em);
}

static void Em36_R1_05(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Mtx mat;
    Vec add;

    wk->flag |= 0x40;
    em->setStatus(EM_STATUS_3);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 51), EmMotion(em, 52), 3, 1, 0);
        PSVECSubtract(&wk->work_vec, &em->pos, &wk->work_vec);
        wk->work_vec.y = 0.0f;
        em->r_no[2]++;
    case 1:
        PSMTXRotRad(mat, 'y', em->ang.y);
        PSMTXMultVecSR(mat, &wk->work_vec, &wk->work_vec);
        PSVECScale(&wk->work_vec, &add, 0.2f);
        PSVECAdd(&em->pos, &add, &em->pos);
        PSVECSubtract(&wk->work_vec, &add, &wk->work_vec);
        if (MotionMove(em, NULL)) {
            if (wk->lost & 0xC) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x16;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em36BreathSe(em);
}

static void Em36_R1_06(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 49), EmMotion(em, 50), 10, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (pG->pl_life <= 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.seq_flag & 1) {
            wk->flag |= 0x2000;
        }
        break;
    }
}

static void Em36_R1_07(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = Rnd() % 10 >= 5 ? 0x41 : 1;
        if (em->r_no[3] == 0) {
            MotionSetCore(em, &em->motion, EmMotion(em, 149), EmMotion(em, 150), 5, flag, 0);
            wk->timer = 20;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 89), EmMotion(em, 90), 5, flag, 0);
        }
        Em36SetVoice(em, 0x38, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em36_R1_08(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    Vec hit;
    cParts* parts;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = !(wk->lost & 1) ? 1 : 0x41;
        if ((wk->flag & 4) && pSUB) {
            if (wk->lost & 0x10) {
                pos = pSUB->pos;
            } else {
                GetPlPos(&pos, 18.0f, pSUB);
            }
        } else {
            if (wk->lost & 0x10) {
                pos = pPL->pos;
            } else {
                GetPlPos(&pos, 18.0f, NULL);
            }
        }
        if (ABSF(Muku(&em->pos, &pos, em->ang.y, PI)) < RAD(90.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 68), EmMotion(em, 69), 5, flag, 0);
            wk->timer = 20;
            if (pG->rank < 3) {
                wk->timer = 5;
            }
            if (pG->rank >= 8) {
                wk->timer = 30;
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 70), EmMotion(em, 71), 5, flag, 0);
            wk->timer = 0;
        }
        wk->timer2 = 23;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        pos = pPL->pos;
        if (wk->timer2) {
            wk->timer2--;
            if ((wk->flag & 4) && pSUB) {
                if (wk->lost & 0x10) {
                    pos = pSUB->pos;
                } else {
                    GetPlPos(&pos, 18.0f, pSUB);
                }
            } else {
                if (wk->lost & 0x10) {
                    pos = pPL->pos;
                } else {
                    GetPlPos(&pos, 18.0f, NULL);
                }
            }
        }
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pos, em->ang.y, PI / 23.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->atk_hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                wk->wait_time = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            if (!(em->motion.flag & 0x40)) {
                Em36PartsHitCk(em, 0, 7);
                Em36PartsHitCk(em, 0, 8);
                Em36PartsHitCk(em, 0, 9);
                Em36PartsHitCk(em, 0, 10);
                parts = em->getPartsPtr(8);
                hit = parts->world;
                hit.y = em->pos.y + 500.0f;
                Em36AtkHitCk(em, 0, &hit, &parts->old_world);
            } else {
                Em36PartsHitCk(em, 0, 13);
                Em36PartsHitCk(em, 0, 14);
                Em36PartsHitCk(em, 0, 15);
                Em36PartsHitCk(em, 0, 16);
                parts = em->getPartsPtr(14);
                hit = parts->world;
                hit.y = em->pos.y + 500.0f;
                Em36AtkHitCk(em, 0, &hit, &parts->old_world);
            }
        }
        if (!(em->motion.flag & 0x40)) {
            wk->flag |= 0x1A000;
        } else {
            wk->flag |= 0x2A000;
        }
        break;
    }
}

static void Em36_R1_09(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 163), EmMotion(em, 164), 5, 1, 0);
        wk->timer2 = 23;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->atk_hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                wk->wait_time = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            wk->flag |= 0xA000;
            Em36PartsHitCk(em, 1, 0);
        }
        break;
    }
}

static void Em36PlDamage_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->pl_life <= 0) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 128), NULL, 5, 1, 0);
            EstSet(pl, -1, NULL, NULL, 0x2D, 0x33, 0, 0, pl, NULL);
            PlSetDamageSe(13);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 127), NULL, 5, 1, 0);
            EstSet(pl, -1, NULL, NULL, 0x2D, 0x34, 0, 0, pl, NULL);
            PlSetDamageSe(0);
        }
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                EndPlDamage();
                pl->dmg_info.set(0, 30);
                break;
            }
        }
        if (FRAME(pl, 5)) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pG->pl_life > 0) {
            if (FRAME(pl, 88) || FRAME(pl, 117)) {
                SndCall(5, 0, &pl->pos, 0, 0, pl);
            }
            if (FRAME(pl, 107) || FRAME(pl, 131)) {
                SndCall(5, 1, &pl->pos, 0, 0, pl);
            }
            if (FRAME(pl, 60)) {
                SndCall(1, 4, &pl->pos, 0, 0, pl);
                SndCall(1, 0x29, &pl->getPartsPtr(0)->world, 0, 0, pPL);
            }
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em36SubDamage_00()
{
    cSubChar* sub = (cSubChar*)pSUB;

    sub->motion_data = sub->catch_em->motion_data;
    sub->dmg_info.time = 2;
    STA_ON(STATUS_FLAG_42);
    switch (sub->r_no[2]) {
    case 0:
        LifeDownSet(sub, 780, 0);
        sub->atari_info.on();
        if (pG->sub_life <= 0) {
            MotionSetCore(sub, &sub->motion, EmMotion(sub, 140), NULL, 5, 1, 0);
            Em36SetVoice((cEm36*)sub, 0xD, 2);
            EstSet(sub, -1, NULL, NULL, 0x2D, 0x42, 0, 0, sub, NULL);
        } else {
            MotionSetCore(sub, &sub->motion, EmMotion(sub, 139), NULL, 5, 1, 0);
            Em36SetVoice((cEm36*)sub, 9, 2);
            EstSet(sub, -1, NULL, NULL, 0x2D, 0x41, 0, 0, sub, NULL);
        }
        sub->r_no[2]++;
    case 1:
        if (MotionMove(sub, NULL) && pG->sub_life > 0) {
            EndSubDamage();
        }
        if (FRAME(sub, 5)) {
            SndCall(5, 5, &sub->pos, 0, 0, sub);
        }
        break;
    }
    sub->motion_data = sub->org_motion_data;
}

static void Em36_R1_ck_0A(cEm36* em)
{
    if (em->hp <= 0) {
        return;
    }
    if (!(em->motion.seq_flag & 2)) {
        return;
    }
    if (Em36CatchCk(em)) {
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        Em36SetState(em, 1, 0xB);
    }
}

static void Em36_R1_0A(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float ang;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (wk->lost & 0x10) {
            pos = pPL->pos;
        } else {
            GetPlPos(&pos, 18.0f, NULL);
        }
        if (ABSF(Muku(&em->pos, &pos, em->ang.y, PI)) < RAD(90.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 53), EmMotion(em, 54), 5, 1, 0);
            wk->turn_ang = em->ang.y;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 55), EmMotion(em, 56), 5, 1, 0);
            wk->turn_ang = em->ang.y + PI;
            wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
        }
        wk->timer = 20;
        if (pG->rank < 3) {
            wk->timer = 5;
        }
        if (pG->rank >= 8) {
            wk->timer = 30;
        }
        wk->timer2 = 18;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        pos = pPL->pos;
        if (wk->timer2) {
            wk->timer2--;
            if (wk->lost & 0x10) {
                pos = pPL->pos;
            } else {
                GetPlPos(&pos, wk->timer2, NULL);
            }
        }
        if (em->motion.seq_flag & 8) {
            ang = Muku(&em->pos, &pos, wk->turn_ang, PI / 25.0f);
            wk->turn_ang += ang;
            wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (wk->target_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em36_R1_0B(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    int end;

    wk->flag |= 0x10;
    wk->catch_time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 59), NULL, 5, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -328.61f, 0.0f, 648.33f, Em36PlCatch_00);
        PlGachaInit();
        EffectEspDelete(1, wk->eff_kind_head, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind_head, em);
        EffectEfmDelete(1, wk->eff_kind_head, em);
        EffectEspDelete(1, wk->eff_kind, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind, em);
        EffectEfmDelete(1, wk->eff_kind, em);
        if (!(wk->lost & 0x10)) {
            EstSet(em, -1, NULL, NULL, 0x2D, 0xB, 1, wk->eff_kind_head, em, NULL);
        } else {
            EstSet(em, -1, NULL, NULL, 0x2D, 0x2F, 0, 0, em, NULL);
        }
        SndCall(8, 0xE, &em->pos, em->id, 0, em);
        SndStop(wk->voice_id, 0);
        wk->voice_wait = 2;
        wk->field_0x14 = 0;
        wk->field_0x18 = 0;
        wk->timer = 25;
        wk->timer2 = 10;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            PlGachaMove();
            LifeDownSet2(pPL, 20, 0, 1);
        }
        if (wk->timer2) {
            wk->timer2--;
            end = EmCatchMotionMove(em, 0.3f, 0.2f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            if (pG->pl_life <= 1) {
                em->r_no[2] = 2;
            } else {
                em->r_no[2] = 4;
            }
        } else if (PlGachaGet() > 30 && pG->pl_life > 1) {
            em->r_no[2] = 4;
        } else if (em->motion.seq_frame > 22.7f && em->motion.seq_frame < 23.3f) {
            Em36SetVoice(em, 0xB, 2);
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 63), 5, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -285.13f, 0.0f, 307.3f, Em36PlCatch_00);
        pPL->r_no[2] = 2;
        EffectEspDelete(1, wk->eff_kind_head, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind_head, em);
        EffectEfmDelete(1, wk->eff_kind_head, em);
        if (!(wk->lost & 0x10)) {
            switch (em->type) {
            case 0:
            case 1:
            default:
                EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->eff_kind_head, em, NULL);
                break;
            case 2:
            case 3:
                break;
            }
        }
        EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x2D, 0, 0, em, NULL);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->atari_info.flag &= ~0x4;
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 60), EmMotion(em, 61), 5, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -285.13f, 0.0f, 307.3f, Em36PlCatch_00);
        pPL->r_no[2] = 4;
        EffectEspDelete(1, wk->eff_kind_head, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind_head, em);
        EffectEfmDelete(1, wk->eff_kind_head, em);
        if (!(wk->lost & 0x10)) {
            switch (em->type) {
            case 0:
            case 1:
            default:
                EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->eff_kind_head, em, NULL);
                break;
            case 2:
            case 3:
                break;
            }
        }
        EstSet(em, -1, NULL, NULL, 0x2D, 9, 1, wk->eff_kind, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x2D, 0xC, 0, 0, em, NULL);
        PlGachaInit();
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->atari_info.flag &= ~0x4;
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->motion.seq_flag & 1) {
            SndStop(wk->voice_id, 0);
        }
        break;
    }
}

static void Em36PlCatch_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 120), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->work0 = 10;
        pl->work1 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->work0) {
            pl->work0--;
            EmCatchMotionMove(pl, 0.3f, 0.2f);
        } else {
            MotionMove(pl, NULL);
        }
        if (pl->motion.seq_frame > 14.7f && pl->motion.seq_frame < 15.3f) {
            VibSetData(DataAdr(pG->core_data, 7), 15, 1);
        }
        if (pPL->catch_em->r_no[0] != 1 && pPL->catch_em->r_no[1] != 0xB) {
            SndStop(pl->work1, 0);
            VibSetClearType(1);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        } else {
            if (pl->motion.seq_frame > 24.7f && pl->motion.seq_frame < 25.3f) {
                pl->work1 = SndCall(8, 0x37, &pPL->getPartsPtr(4)->world, pl->catch_em->id, 0, pl);
            }
            pl->r_no[2] = pPL->catch_em->r_no[2];
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 122), NULL, 5, 1, 0);
        pG->pl_life = 0;
        PlSetDamageSe(13);
        EstSet(pl, -1, NULL, NULL, 0x2D, 0x31, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 3:
        MotionMove(pl, NULL);
        if (pl->motion.seq_frame > 91.7f && pl->motion.seq_frame < 92.3f) {
            SndCall(5, 4, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.seq_frame > 125.7f && pl->motion.seq_frame < 126.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 121), NULL, 5, 1, 0);
        VibSetClearType(1);
        EstSet(pl, -1, NULL, NULL, 0x2D, 0x30, 0, 0, pl, NULL);
        SndStop(pl->work1, 0);
        SndCall(8, 0x3B, &pPL->getPartsPtr(4)->world, pl->catch_em->id, 0, pl);
        pl->r_no[2]++;
    case 5:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em36_R1_ck_0C(cEm36* em)
{
    if (em->hp > 0 && (em->motion.seq_flag & 2) && Em36CatchCk3(em)) {
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        Em36SetState(em, 1, 0xD);
    }
}

static void Em36_R1_0C(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float ang;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 57), EmMotion(em, 58), 5, 1, 0);
        wk->turn_ang = em->ang.y;
        EstSet(em, -1, NULL, NULL, 0x2D, 7, 0, 0, em, NULL);
        wk->timer = 20;
        if (pG->rank < 3) {
            wk->timer = 5;
        }
        if (pG->rank >= 8) {
            wk->timer = 30;
        }
        wk->timer2 = 18;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        pos = pPL->pos;
        if (wk->timer2) {
            wk->timer2--;
            if (wk->lost & 0x10) {
                pos = pPL->pos;
            } else {
                GetPlPos(&pos, wk->timer2, NULL);
            }
        }
        if (em->motion.seq_flag & 8) {
            ang = Muku(&em->pos, &pos, wk->turn_ang, PI / 25.0f);
            wk->turn_ang += ang;
            wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            wk->reach_wait = (u8)(Rnd() % 150) + 150;
            if (pG->rank < 4) {
                wk->reach_wait = (u8)(Rnd() % 150) + 300;
            }
            if (pG->rank >= 7) {
                wk->reach_wait = (u8)(Rnd() % 150) + 90;
            }
            if (wk->target_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em36_R1_0D(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    em->dmg_info.time = 2;
    wk->catch_time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 66), EmMotion(em, 67), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, 186.17f, 0.0f, 3266.86f, Em36PlCatch_01);
        SndCall(8, 0x24, &pPL->getPartsPtr(3)->world, em->id, 0, pPL);
        PlGachaInit();
        EstSet(em, -1, NULL, NULL, 0x2D, 0x24, 0, 0, em, NULL);
        wk->timer = 25;
        em->r_no[2]++;
    case 1:
        if (EmCatchMotionMove(em, 1.0f, 1.0f)) {
            wk->reach_wait = (u8)(Rnd() % 150) + 150;
            if (pG->rank < 4) {
                wk->reach_wait = (u8)(Rnd() % 150) + 300;
            }
            if (pG->rank >= 7) {
                wk->reach_wait = (u8)(Rnd() % 150) + 90;
            }
            switch (em->type) {
            case 0:
            case 1:
            default:
                Em36SetState(em, 1, 0xB);
                break;
            case 2:
            case 3:
                Em36SetState(em, 1, 0xE);
                break;
            }
            pPL->r_no[3] = 1;
        }
        if (em->motion.seq_flag & 1) {
            SndCall(8, 0x23, &pPL->getPartsPtr(3)->world, em->id, 0, pPL);
        }
        if (Em36WallBetweenCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em36PlCatch_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 126), NULL, 0, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pPL->r_no[3]) {
            pPL->r_no[3] = 0;
        } else if (*(u16*)pPL->catch_em->r_no != 0xD01) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        } else {
            pl->r_no[2] = pPL->catch_em->r_no[2];
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 122), NULL, 5, 1, 0);
        pl->r_no[2]++;
    case 3:
        MotionMove(pl, NULL);
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 121), NULL, 5, 1, 0);
        pl->r_no[2]++;
    case 5:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em36_R1_0E(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    int end;

    wk->flag |= 0x10;
    wk->catch_time = 2;
    switch (em->r_no[2]) {
    case 0:
        LifeDownSet2(pPL, 1100, 0, 0);
        if (pG->pl_life <= 0) {
            MotionSetCore(em, &em->motion, EmMotion(em, 158), NULL, 0, 1, 0);
            em->dmg_info.time = 90;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 157), NULL, 0, 1, 0);
            em->dmg_info.time = 90;
        }
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -50.16f, 0.0f, 887.11f, Em36PlCatch_02);
        SndCall(8, 0x35, &em->pos, em->id, 0, em);
        VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        wk->timer = 10;
        wk->timer2 = 45;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            end = EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (wk->timer2) {
            wk->timer2--;
            wk->flag |= 0x6000;
        }
        if (pG->pl_life <= 0) {
            wk->flag |= 0x6000;
        }
        if (end && pG->pl_life > 0) {
            em->atari_info.flag &= ~0x4;
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em36PlCatch_02(cPlayer* pl)
{
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->pl_life <= 0) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 160), NULL, 0, 1, 0);
            EstSet(pl, -1, NULL, NULL, 0x2D, 0x45, 0, 0, pl, NULL);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 159), NULL, 0, 1, 0);
            EstSet(pl, -1, NULL, NULL, 0x2D, 0x44, 0, 0, pl, NULL);
        }
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->work0 = 10;
        pl->r_no[2]++;
    case 1:
        if (pl->work0) {
            pl->work0--;
            end = EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end && pG->pl_life > 0) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        } else {
            if (pl->motion.seq_frame > 6.7f && pl->motion.seq_frame < 7.3f) {
                if (pG->pl_life <= 0) {
                    PlSetDamageSe(13);
                } else {
                    PlSetDamageSe(0);
                }
            }
            if (pG->pl_life > 0 && pl->motion.seq_frame > 61.7f && pl->motion.seq_frame < 62.3f) {
                SndCall(8, 0x3E, &pl->getPartsPtr(4)->world, 0x36, 0, pl);
            }
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em36_R1_ck_0F(cEm36* em)
{
    if (em->hp > 0 && (em->motion.seq_flag & 2) && Em36CatchCk2(em)) {
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        Em36SetState(em, 1, 0x15);
    }
}

static void Em36_R1_0F(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float ang;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 64), EmMotion(em, 65), 5, 1, 0);
        wk->turn_ang = em->ang.y;
        wk->timer = 20;
        if (pG->rank < 3) {
            wk->timer = 5;
        }
        if (pG->rank >= 8) {
            wk->timer = 30;
        }
        wk->timer2 = 18;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        pos = pPL->pos;
        if (wk->timer2) {
            wk->timer2--;
            if (wk->lost & 0x10) {
                pos = pPL->pos;
            } else {
                GetPlPos(&pos, wk->timer2, NULL);
            }
        }
        if (em->motion.seq_flag & 8) {
            ang = Muku(&em->pos, &pos, wk->turn_ang, PI / 25.0f);
            wk->turn_ang += ang;
            wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->target_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em36_R1_17(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x50;
    switch (em->r_no[2]) {
    case 0:
        if ((wk->lost & 1) && (wk->lost & 2)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 84), EmMotion(em, 85), 5, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x11, 0, wk->eff_kind_lost, em, NULL);
        } else if (wk->lost & 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 82), EmMotion(em, 83), 5, 0x41, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0xE, 0, wk->eff_kind_lost, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 82), EmMotion(em, 83), 5, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0xD, 0, wk->eff_kind_lost, em, NULL);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->type < 2 && !(wk->flag & 4) && wk->approach_wait == 0 && (wk->flag & 1) && em->pl_dist > 25000000.0f
                && em->pl_dist < 100000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                wk->lost &= ~2;
                Em36SetPartsModel(em, 3, 0);
                Em36PartsLost(em, 3);
            } else {
                wk->lost &= ~1;
                Em36SetPartsModel(em, 2, 0);
                Em36PartsLost(em, 2);
            }
        }
        if (em->motion.seq_flag & 2) {
            if (em->motion.flag & 0x40) {
                wk->lost &= ~1;
                Em36SetPartsModel(em, 2, 0);
                Em36PartsLost(em, 2);
            } else {
                wk->lost &= ~2;
                Em36SetPartsModel(em, 3, 0);
                Em36PartsLost(em, 3);
            }
        }
        break;
    }
}

static void Em36_R1_18(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0xD0;
    switch (em->r_no[2]) {
    case 0:
        if ((wk->lost & 1) && (wk->lost & 2)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 110), EmMotion(em, 111), 5, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x3F, 0, wk->eff_kind_lost, em, NULL);
        } else if (wk->lost & 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 108), EmMotion(em, 109), 5, 0x41, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x3D, 0, wk->eff_kind_lost, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 108), EmMotion(em, 109), 5, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x3E, 0, wk->eff_kind_lost, em, NULL);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->lost & 0xC) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x19;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x16;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                wk->lost &= ~2;
                Em36SetPartsModel(em, 3, 0);
                Em36PartsLost(em, 3);
            } else {
                wk->lost &= ~1;
                Em36SetPartsModel(em, 2, 0);
                Em36PartsLost(em, 2);
            }
        }
        if (em->motion.seq_flag & 2) {
            if (em->motion.flag & 0x40) {
                wk->lost &= ~1;
                Em36SetPartsModel(em, 2, 0);
                Em36PartsLost(em, 2);
            } else {
                wk->lost &= ~2;
                Em36SetPartsModel(em, 3, 0);
                Em36PartsLost(em, 3);
            }
        }
        break;
    }
}

static void Em36_R1_19(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0xD0;
    switch (em->r_no[2]) {
    case 0:
        if ((wk->lost & 4) && (wk->lost & 8)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 114), EmMotion(em, 115), 5, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x40, 0, wk->eff_kind_lost, em, NULL);
        } else if (wk->lost & 8) {
            MotionSetCore(em, &em->motion, EmMotion(em, 112), EmMotion(em, 113), 5, 0x41, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x10, 0, wk->eff_kind_lost, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 112), EmMotion(em, 113), 5, 1, 0);
            EstSet(em, -1, NULL, NULL, 0x2D, 0xF, 0, wk->eff_kind_lost, em, NULL);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if ((wk->lost & 3) && wk->lost_time[2] == 0 && wk->lost_time[3] == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x18;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x16;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                wk->lost &= ~8;
                Em36SetPartsModel(em, 5, 0);
                Em36PartsLost(em, 5);
            } else {
                wk->lost &= ~4;
                Em36SetPartsModel(em, 4, 0);
                Em36PartsLost(em, 4);
            }
        }
        if (em->motion.seq_flag & 2) {
            if (em->motion.flag & 0x40) {
                wk->lost &= ~4;
                Em36SetPartsModel(em, 4, 0);
                Em36PartsLost(em, 4);
            } else {
                wk->lost &= ~8;
                Em36SetPartsModel(em, 5, 0);
                Em36PartsLost(em, 5);
            }
        }
        break;
    }
}

static void Em36_R1_10(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float dist;

    wk->flag |= 0xB0;
    switch (em->r_no[2]) {
    case 0:
        if (em->type == 2 || em->type == 3 || (u8)(Rnd() % 10) >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 118), EmMotion(em, 119), 10, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 98), NULL, 10, 5, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->type == 2 || em->type == 3) {
                if (em->pl_dist > 2250000.0f && pG->pl_life > 0) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x11;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[2] = 0;
                }
            } else {
                em->r_no[2] = 0;
            }
            break;
        }
        if (wk->lost_time[4] == 0 && wk->lost_time[5] == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (!(wk->lost & 0xC)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x16;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pG->pl_life <= 0) {
            break;
        }
        if (wk->wait_time == 0) {
            if (wk->lost & 0x10) {
                pos = pPL->pos;
            } else {
                GetPlPos(&pos, 10.0f, NULL);
            }
            dist = SQ_DIST_XZ(&em->pos, &pos);
            switch (em->type) {
            case 0:
            case 1:
            default:
                if ((wk->flag & 1) && dist < 36000000.0f && wk->pl_ang_abs < RAD(30.0f)) {
                    wk->wait_time = 90;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x14;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                break;
            case 2:
            case 3:
                if ((wk->flag & 1) && dist < 2250000.0f) {
                    wk->wait_time = 90;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x13;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                break;
            }
        } else if (wk->pl_ang_abs > RAD(30.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em36BreathSe(em);
}

static void Em36_R1_11(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float dist;

    wk->flag |= 0xB0;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 161), EmMotion(em, 162), 10, 5, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, RAD(5.625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->pl_ang_abs > RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (pG->pl_life <= 0 || em->pl_dist < 1000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->lost_time[4] == 0 && wk->lost_time[5] == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x19;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (!(wk->lost & 0xC)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x16;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->wait_time) {
            break;
        }
        if ((wk->lost & 0x10) || pG->rank < 3) {
            pos = pPL->pos;
        } else {
            GetPlPos(&pos, 10.0f, NULL);
        }
        dist = SQ_DIST_XZ(&em->pos, &pos);
        switch (em->type) {
        case 0:
        case 1:
        default:
            if ((wk->flag & 1) && dist < 36000000.0f && wk->pl_ang_abs < RAD(30.0f)) {
                wk->wait_time = 90;
                em->r_no[0] = 1;
                em->r_no[1] = 0x14;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            break;
        case 2:
        case 3:
            if ((wk->flag & 1) && dist < 2250000.0f) {
                wk->wait_time = 90;
                em->r_no[0] = 1;
                em->r_no[1] = 0x13;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            break;
        }
        break;
    }
    Em36BreathSe(em);
}

static void Em36_R1_12(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float ang;
    float dist;

    wk->flag |= 0xB0;
    switch (em->r_no[2]) {
    case 0:
        if (wk->pl_ang < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 116), EmMotion(em, 117), 10, 1, 0);
            wk->turn_ang = em->ang.y + RAD(-90.0f);
            wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 116), EmMotion(em, 117), 10, 0x41, 0);
            wk->turn_ang = em->ang.y + RAD(90.0f);
            wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 8) {
            ang = Muku(&em->pos, &wk->target_pos, wk->turn_ang, RAD(5.625f));
            wk->turn_ang += ang;
            wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->lost_time[4] == 0 && wk->lost_time[5] == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x19;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->pl_ang_abs > RAD(30.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->wait_time) {
            break;
        }
        if ((wk->lost & 0x10) || pG->rank < 3) {
            pos = pPL->pos;
        } else {
            GetPlPos(&pos, 10.0f, NULL);
        }
        dist = SQ_DIST_XZ(&em->pos, &pos);
        if ((wk->flag & 1) && dist < 16000000.0f && wk->pl_ang_abs < RAD(30.0f)) {
            switch (em->type) {
            case 0:
            case 1:
            default:
                em->r_no[0] = 1;
                em->r_no[1] = 0x14;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 2:
            case 3:
                em->r_no[0] = 1;
                em->r_no[1] = 0x13;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            return;
        }
        break;
    }
    Em36BreathSe(em);
}

static void Em36_R1_13(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0xB0;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 165), EmMotion(em, 166), 5, 1, 0);
        wk->timer2 = 23;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->wait_time = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0x10;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->motion.seq_flag & 1) {
            wk->flag |= 0xA000;
            Em36PartsHitCk(em, 1, 0);
        }
        break;
    }
}

static void Em36_R1_ck_14(cEm36* em)
{
    if (em->hp > 0 && (em->motion.seq_flag & 2) && Em36CatchCk2(em)) {
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        Em36SetState(em, 1, 0x15);
    }
}

static void Em36_R1_14(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 100), EmMotion(em, 101), 5, 1, 0);
        wk->timer = 20;
        if (pG->rank < 3) {
            wk->timer = 5;
        }
        if (pG->rank >= 8) {
            wk->timer = 30;
        }
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            wk->wait_time = 30;
            em->r_no[0] = 1;
            em->r_no[1] = 0x10;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (em->motion.seq_flag & 0x40) {
        wk->flag |= 0x100;
    }
}

static void Em36_R1_15(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    int end;

    wk->flag |= 0x10;
    wk->catch_time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 102), NULL, 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -101.71f, 0.0f, 555.67f, Em36PlCatch_03);
        Em36SetVoice(em, 0xB, 2);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x2B, 1, wk->eff_kind_catch, em, NULL);
        PlGachaInit();
        em->r_no[2]++;
    case 1:
        PlGachaMove();
        LifeDownSet2(pPL, 20, 0, 1);
        if (EmCatchMotionMove(em, 1.0f, 1.0f)) {
            if (pG->pl_life <= 1) {
                em->r_no[2] = 2;
            } else {
                em->r_no[2] = 4;
            }
        } else if (PlGachaGet() > 30 && pG->pl_life > 1) {
            em->r_no[2] = 4;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 105), NULL, 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, -19.96f, 0.0f, 405.95f, Em36PlCatch_03);
        pPL->r_no[2] = 2;
        pG->pl_life = 0;
        PlSetDamageSe(13);
        EffectEspDelete(1, wk->eff_kind_catch, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind_catch, em);
        EffectEfmDelete(1, wk->eff_kind_catch, em);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x2E, 0, 0, em, NULL);
        wk->timer = 10;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            MotionMove(em, NULL);
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 103), EmMotion(em, 104), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 2, 89.73f, 0.0f, 328.37f, Em36PlCatch_03);
        pPL->r_no[2] = 4;
        PlGachaInit();
        SndStop(wk->voice_id, 0);
        EffectEspDelete(1, wk->eff_kind_catch, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind_catch, em);
        EffectEfmDelete(1, wk->eff_kind_catch, em);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x2C, 0, 0, em, NULL);
        wk->timer = 10;
        em->r_no[2]++;
    case 5:
        if (wk->timer) {
            wk->timer--;
            end = EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            em->atari_info.flag &= ~0x4;
            wk->wait_time = 90;
            em->r_no[0] = 1;
            em->r_no[1] = 0x10;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em36PlCatch_03(cPlayer* pl)
{
    int end;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 123), NULL, 0, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        VibSetData(DataAdr(pG->core_data, 7), 15, 1);
        pl->work1 = SndCall(8, 0x37, &pPL->getPartsPtr(4)->world, pl->catch_em->id, 0, pl);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (*(u16*)pPL->catch_em->r_no != 0x1501) {
            SndStop(pl->work1, 0);
            VibSetClearType(1);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        } else {
            pl->r_no[2] = pPL->catch_em->r_no[2];
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 125), NULL, 0, 1, 0);
        pl->work0 = 10;
        EstSet(pl, -1, NULL, NULL, 0x2D, 0x43, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 3:
        if (pl->work0) {
            pl->work0--;
            EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else {
            MotionMove(pl, NULL);
        }
        if (pl->motion.seq_frame > 15.7f && pl->motion.seq_frame < 16.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 124), NULL, 0, 1, 0);
        EstSet(pl, -1, NULL, NULL, 0x2D, 0x32, 0, 0, pl, NULL);
        VibSetClearType(1);
        SndStop(pl->work1, 0);
        SndCall(8, 0x3B, &pPL->getPartsPtr(4)->world, pl->catch_em->id, 0, pl);
        pl->work0 = 10;
        pl->r_no[2]++;
    case 5:
        if (pl->work0) {
            pl->work0--;
            end = EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else {
            end = MotionMove(pl, NULL);
        }
        if (end) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em36_R1_16(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x40;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 106), EmMotion(em, 107), 5, 1, 0);
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 0x80) {
            wk->flag |= 0x20;
        } else {
            wk->flag &= ~0x20;
        }
        if (MotionMove(em, NULL)) {
            wk->flag &= ~0x20;
            if (em->type < 2 && !(wk->flag & 4) && wk->approach_wait == 0 && (wk->flag & 1) && em->pl_dist > 25000000.0f
                && em->pl_dist < 100000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em36_R0_Damage(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em36_Dm_tbl[em->r_no[1]](em);
}

static void Em36_R1_Dm_00(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    float ang;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = Em36HitPartsNo(em);
        ang = ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI));
        seq = NULL;
        if (ang < RAD(90.0f)) {
            switch (em->r_no[3]) {
            case 0:
            default:
                mot = EmMotion(em, 91);
                flag = 1;
                break;
            case 1:
                mot = EmMotion(em, 88);
                flag = 1;
                break;
            case 2:
                mot = EmMotion(em, 74);
                flag = 1;
                break;
            case 3:
                mot = EmMotion(em, 74);
                flag = 0x41;
                break;
            case 4:
                mot = EmMotion(em, 76);
                seq = EmMotion(em, 77);
                flag = 1;
                break;
            case 5:
                mot = EmMotion(em, 76);
                seq = EmMotion(em, 77);
                flag = 0x41;
                break;
            }
        } else {
            switch (em->r_no[3]) {
            case 0:
            default:
                mot = EmMotion(em, 92);
                seq = EmMotion(em, 93);
                flag = 1;
                break;
            case 1:
                mot = EmMotion(em, 89);
                seq = EmMotion(em, 90);
                flag = 1;
                break;
            case 2:
                mot = EmMotion(em, 75);
                flag = 1;
                break;
            case 3:
                mot = EmMotion(em, 75);
                flag = 0x41;
                break;
            case 4:
                mot = EmMotion(em, 78);
                seq = EmMotion(em, 79);
                flag = 1;
                break;
            case 5:
                mot = EmMotion(em, 78);
                seq = EmMotion(em, 79);
                flag = 0x41;
                break;
            }
        }
        MotionSetCore(em, &em->motion, mot, seq, 3, flag, 0);
        em->r_no[2]++;
    case 1:
        switch (em->r_no[3]) {
        case 4:
        case 5:
            wk->flag |= 0x40;
            break;
        }
        if (MotionMove(em, NULL)) {
            switch (em->r_no[3]) {
            default:
                if (em->type < 2 && !(wk->flag & 4) && wk->approach_wait == 0 && (wk->flag & 1) && em->pl_dist > 25000000.0f
                    && em->pl_dist < 100000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 1;
                    em->r_no[2] = 0;
                    em->r_no[3] = 10;
                }
                break;
            case 4:
            case 5:
                wk->flag |= 0x20;
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 10;
                break;
            }
        }
        break;
    }
}

static void Em36_R1_Dm_01(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x200010;
    switch (em->r_no[2]) {
    case 0:
        if ((u8)(Rnd() % 10) >= 5) {
            if ((u8)(Rnd() % 10) >= 5) {
                MotionSetCore(em, &em->motion, EmMotion(em, 72), NULL, 3, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 72), NULL, 3, 1, 0);
            }
        } else {
            if ((u8)(Rnd() % 10) >= 5) {
                MotionSetCore(em, &em->motion, EmMotion(em, 73), NULL, 3, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 73), NULL, 3, 1, 0);
            }
        }
        Em36SetVoice(em, 0x38, 2);
        SndCall(8, 0x2A, &em->pos, em->id, 0, em);
        switch (em->type) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            SndCall(8, 0x36, &em->pos, em->id, 0, em);
            break;
        }
        wk->timer = 60;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x80000;
        if (wk->timer) {
            wk->timer--;
            switch ((u8)(Rnd() % 6)) {
            default:
                wk->flag &= ~0x2000;
                break;
            case 0:
                wk->flag |= 0x2000;
                break;
            case 1:
                wk->flag |= 0x6000;
                break;
            case 2:
                wk->flag |= 0xA000;
                break;
            case 3:
                wk->flag |= 0x22000;
                break;
            case 4:
                wk->flag |= 0x12000;
                break;
            }
        }
        if (MotionMove(em, NULL)) {
            if (em->type < 2 && !(wk->flag & 4) && wk->approach_wait == 0 && (wk->flag & 1) && em->pl_dist > 25000000.0f
                && em->pl_dist < 100000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 10;
            }
        }
        break;
    }
}

static void Em36_R1_Dm_02(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if ((u8)(Rnd() % 10) >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 147), EmMotion(em, 148), 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 147), EmMotion(em, 148), 3, 1, 0);
        }
        Em36SetVoice(em, 0x38, 2);
        switch (em->type) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            SndCall(8, 0x36, &em->pos, em->id, 0, em);
            break;
        }
        wk->timer = 60;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->type < 2 && !(wk->flag & 4) && wk->approach_wait == 0 && (wk->flag & 1) && em->pl_dist > 25000000.0f
                && em->pl_dist < 100000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        wk->flag |= 0x80000;
        if (wk->timer) {
            wk->timer--;
            switch ((u8)(Rnd() % 6)) {
            default:
                wk->flag &= ~0x2000;
                break;
            case 0:
                wk->flag |= 0x2000;
                break;
            case 1:
                wk->flag |= 0x6000;
                break;
            case 2:
                wk->flag |= 0xA000;
                break;
            case 3:
                wk->flag |= 0x22000;
                break;
            case 4:
                wk->flag |= 0x12000;
                break;
            }
        }
        break;
    }
}

static void Em36_R1_Dm_03(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if ((u8)(Rnd() % 10) >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 94), NULL, 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 94), NULL, 3, 1, 0);
        }
        SndStop(wk->voice_id, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (!(wk->lost & 0xC)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x16;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em36_R1_Dm_04(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        if ((u8)(Rnd() % 10) >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 97), 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 97), 3, 1, 0);
        }
        Em36SetVoice(em, 0x38, 2);
        switch (em->type) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            SndCall(8, 0x36, &em->pos, em->id, 0, em);
            break;
        }
        wk->timer = 60;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (!(wk->lost & 0xC)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x16;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        wk->flag |= 0x80000;
        if (wk->timer) {
            wk->timer--;
            switch ((u8)(Rnd() % 6)) {
            default:
                wk->flag &= ~0x2000;
                break;
            case 0:
                wk->flag |= 0x2000;
                break;
            case 1:
                wk->flag |= 0x6000;
                break;
            case 2:
                wk->flag |= 0xA000;
                break;
            case 3:
                wk->flag |= 0x22000;
                break;
            case 4:
                wk->flag |= 0x12000;
                break;
            }
        }
        break;
    }
}

static void Em36_R1_Dm_05(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 80), EmMotion(em, 81), 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((u8)(Rnd() % 10) >= 3) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                switch (em->type) {
                case 0:
                case 1:
                default:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x14;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 2:
                case 3:
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x13;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
        }
        break;
    }
}

static void Em36_R0_Die(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em36_Die_tbl[em->r_no[1]](em);
}

static void Em36_R1_Die_00(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 86), EmMotion(em, 87), 30, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x3C, 0, 0, em, NULL);
        Em36SetVoice(em, 0x38, 2);
        switch (em->type) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            SndCall(8, 0x36, &em->pos, em->id, 0, em);
            break;
        }
        wk->timer = 1;
        wk->timer2 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->setStatus(EM_STATUS_8);
            EmSetDropItem(em);
            em->atari_info.flag &= ~0x300;
            em->r_no[2]++;
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em36SetPartsModel(em, 6, 1);
            if (wk->parts_info[0]) {
                wk->parts_info[0]->be_flag &= ~INFO_BE_TRANS;
            }
            if (wk->parts_info[1]) {
                wk->parts_info[1]->be_flag &= ~INFO_BE_TRANS;
            }
            if (wk->parts_info[2]) {
                wk->parts_info[2]->be_flag &= ~INFO_BE_TRANS;
            }
            if (wk->parts_info[3]) {
                wk->parts_info[3]->be_flag &= ~INFO_BE_TRANS;
            }
            EffectEspDelete(1, wk->eff_kind_head, em, NULL);
            EffectEspgenDelete(1, wk->eff_kind_head, em);
            EffectEfmDelete(1, wk->eff_kind_head, em);
            EffectEspDelete(1, wk->eff_kind, em, NULL);
            EffectEspgenDelete(1, wk->eff_kind, em);
            EffectEfmDelete(1, wk->eff_kind, em);
            EffectEspDelete(1, wk->eff_kind_hit, em, NULL);
            EffectEspgenDelete(1, wk->eff_kind_hit, em);
            EffectEfmDelete(1, wk->eff_kind_hit, em);
            EffectEspDelete(0, wk->eff_kind_lost, em, NULL);
            EffectEspgenDelete(0, wk->eff_kind_lost, em);
            EffectEfmDelete(0, wk->eff_kind_lost, em);
            SndCall(8, 0x25, &em->pos, em->id, 0, em);
            Em36PartsLost(em, 1);
            Em36PartsLost(em, 0);
            Em36PartsLost(em, 2);
            Em36PartsLost(em, 3);
            Em36PartsLost(em, 4);
            Em36PartsLost(em, 5);
            wk->timer3 = 151;
            wk->timer = 0;
        }
        wk->flag |= 0x80000;
        if (wk->timer) {
            switch ((u8)(Rnd() % 6)) {
            default:
                wk->flag &= ~0x2000;
                break;
            case 0:
                wk->flag |= 0x2000;
                break;
            case 1:
                wk->flag |= 0x6000;
                break;
            case 2:
                wk->flag |= 0xA000;
                break;
            case 3:
                wk->flag |= 0x22000;
                break;
            case 4:
                wk->flag |= 0x12000;
                break;
            }
        }
        break;
    case 2:
        wk->timer = 0;
        wk->timer2 = 150;
        EstSet(em, -1, NULL, NULL, 0x2D, 0x47, 0, 0, em, NULL);
        SndCall(8, 0x3F, &em->pos, em->id, 0, em);
        wk->flag |= 0x100000;
        wk->sca_y = 1.0f;
        em->r_no[2]++;
    case 3:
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
        if (wk->timer2) {
            wk->timer2--;
        } else {
            em->alpha -= 0.1f;
            if (em->alpha <= 0.0f) {
                em->alpha = 0.0f;
                em->be_flag &= ~BE_TRANS;
                em->be_flag |= 0x4000;
                em->r_no[2]++;
            }
        }
        break;
    }
    if (wk->timer3) {
        wk->timer3--;
        if (wk->timer3 % 30 == 0) {
            SndCall(8, 0x27, &em->pos, em->id, 0, em);
        }
    }
}

static void Em36_R1_Die_01(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 137), EmMotion(em, 138), 30, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x3C, 0, 0, em, NULL);
        Em36SetVoice(em, 0x38, 2);
        switch (em->type) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            SndCall(8, 0x36, &em->pos, em->id, 0, em);
            break;
        }
        wk->timer = 1;
        wk->timer2 = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->setStatus(EM_STATUS_8);
            EmSetDropItem(em);
            em->atari_info.flag &= ~0x300;
            em->r_no[2]++;
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em36SetPartsModel(em, 6, 1);
            if (wk->parts_info[0]) {
                wk->parts_info[0]->be_flag &= ~INFO_BE_TRANS;
            }
            if (wk->parts_info[1]) {
                wk->parts_info[1]->be_flag &= ~INFO_BE_TRANS;
            }
            if (wk->parts_info[2]) {
                wk->parts_info[2]->be_flag &= ~INFO_BE_TRANS;
            }
            if (wk->parts_info[3]) {
                wk->parts_info[3]->be_flag &= ~INFO_BE_TRANS;
            }
            EffectEspDelete(1, wk->eff_kind_head, em, NULL);
            EffectEspgenDelete(1, wk->eff_kind_head, em);
            EffectEfmDelete(1, wk->eff_kind_head, em);
            EffectEspDelete(1, wk->eff_kind, em, NULL);
            EffectEspgenDelete(1, wk->eff_kind, em);
            EffectEfmDelete(1, wk->eff_kind, em);
            EffectEspDelete(1, wk->eff_kind_hit, em, NULL);
            EffectEspgenDelete(1, wk->eff_kind_hit, em);
            EffectEfmDelete(1, wk->eff_kind_hit, em);
            EffectEspDelete(0, wk->eff_kind_lost, em, NULL);
            EffectEspgenDelete(0, wk->eff_kind_lost, em);
            EffectEfmDelete(0, wk->eff_kind_lost, em);
            SndCall(8, 0x25, &em->pos, em->id, 0, em);
            Em36PartsLost(em, 1);
            Em36PartsLost(em, 0);
            Em36PartsLost(em, 2);
            Em36PartsLost(em, 3);
            Em36PartsLost(em, 4);
            Em36PartsLost(em, 5);
            wk->timer3 = 151;
            wk->timer = 0;
        }
        wk->flag |= 0x80000;
        if (wk->timer) {
            switch ((u8)(Rnd() % 6)) {
            default:
                wk->flag &= ~0x2000;
                break;
            case 0:
                wk->flag |= 0x2000;
                break;
            case 1:
                wk->flag |= 0x6000;
                break;
            case 2:
                wk->flag |= 0xA000;
                break;
            case 3:
                wk->flag |= 0x22000;
                break;
            case 4:
                wk->flag |= 0x12000;
                break;
            }
        }
        break;
    case 2:
        wk->timer = 0;
        wk->timer2 = 150;
        EstSet(em, -1, NULL, NULL, 0x2D, 0x47, 0, 0, em, NULL);
        SndCall(8, 0x3F, &em->pos, em->id, 0, em);
        wk->flag |= 0x100000;
        wk->sca_y = 1.0f;
        em->r_no[2]++;
    case 3:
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
        if (wk->timer2) {
            wk->timer2--;
        } else {
            em->alpha -= 0.1f;
            if (em->alpha <= 0.0f) {
                em->alpha = 0.0f;
                em->be_flag &= ~BE_TRANS;
                em->be_flag |= 0x4000;
                em->r_no[2]++;
            }
        }
        break;
    }
    if (wk->timer3) {
        wk->timer3--;
        if (wk->timer3 % 30 == 0) {
            SndCall(8, 0x27, &em->pos, em->id, 0, em);
        }
    }
}

static void Em36RouteCk(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;

    if (em->hp <= 0) {
        return;
    }
    RouteCkToPos(em, &pPL->pos, &wk->pl_pos, 0, NULL);
    wk->pl_ang = Muku(&em->pos, &wk->pl_pos, em->ang.y, PI);
    wk->pl_ang_abs = ABSF(wk->pl_ang);
    if (em->r_no[0] == 0) {
        wk->pl_ang = 0.0f;
        wk->pl_ang_abs = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    pos0.x = em->pos.x;
    pos0.y = em->pos.y + 1300.0f;
    pos0.z = em->pos.z;
    pos1.x = pPL->pos.x;
    pos1.y = pPL->pos.y + 1300.0f;
    pos1.z = pPL->pos.z;
    if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        wk->flag |= 1;
    }
    pos0.x = em->pos.x;
    pos0.y = em->pos.y + 1300.0f;
    pos0.z = em->pos.z;
    pos1.x = pPL->pos.x;
    pos1.y = pPL->pos.y + 1300.0f;
    pos1.z = pPL->pos.z;
    if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x4000)) {
        wk->flag |= 0x1000;
    }
    pos0.x = em->pos.x;
    pos0.y = em->pos.y + 500.0f;
    pos0.z = em->pos.z;
    pos1.x = pPL->pos.x;
    pos1.y = pPL->pos.y + 500.0f;
    pos1.z = pPL->pos.z;
    if (!SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        wk->flag |= 0x800;
    }
    wk->pl_route = RouteCkPosToPosDis(&em->pos, &pPL->pos);
    if (pSUB) {
        RouteCkToEm(em, pSUB, &wk->sub_pos, 0);
        wk->sub_route = RouteCkPosToPosDis(&em->pos, &pSUB->pos);
        wk->sub_dist = SQ_DIST_XZ(&em->pos, &pSUB->pos);
        wk->sub_ang = Muku(&em->pos, &wk->sub_pos, em->ang.y, PI);
        wk->sub_ang_abs = ABSF(wk->sub_ang);
        if (em->r_no[0] == 0) {
            wk->sub_ang = 0.0f;
            wk->sub_ang_abs = 0.0f;
            wk->sub_dist = 100000000.0f;
        }
        pos0.x = em->pos.x;
        pos0.y = em->pos.y + 1500.0f;
        pos0.z = em->pos.z;
        pos1.x = pSUB->pos.x;
        pos1.y = pSUB->pos.y + 1500.0f;
        pos1.z = pSUB->pos.z;
        if (!EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            wk->flag |= 2;
        }
    } else {
        wk->flag &= ~4;
        wk->sub_pos = wk->pl_pos;
        wk->sub_route = 100000000.0f;
        wk->sub_dist = 10000000000000000.0f;
        wk->sub_ang = 0.0f;
        wk->sub_ang_abs = 0.0f;
    }
    wk->target_pos = wk->pl_pos;
    wk->target_ang = wk->pl_ang;
    wk->target_ang_abs = wk->pl_ang_abs;
    wk->target_dist = em->pl_dist;
    wk->target = pPL;
    wk->flag &= ~4;
    if (pSUB && !STA_CK(STATUS_FLAG_14) && wk->sub_route + 1000.0f < wk->pl_route) {
        wk->target_pos = wk->sub_pos;
        wk->target_ang = wk->sub_ang;
        wk->target_ang_abs = wk->sub_ang_abs;
        wk->target_dist = wk->sub_dist;
        wk->flag |= 4;
    }
}

static void Em36WaistMove(cEm36* em)
{
    Vec ang;
}

static bool Em36PartsHitCk(cEm36* em, u32 no, int parts)
{
    cParts* p = em->getPartsPtr(parts);

    return Em36AtkHitCk(em, no, &p->world, &p->old_world);
}

static bool Em36AtkHitCk(cEm36* em, u32 no, Vec* pos, Vec* old)
{
    EM36_WORK* wk = &em->wk;
    int hit;

    if (wk->atk_hit) {
        return false;
    }
    hit = EmAtkHitCk(&Em36_atk[no], pos, old, 0);
    if (hit) {
        if (hit & 1) {
            wk->atk_hit = 1;
            switch (no) {
            case 0:
                SndCall(8, 0x1B, &pPL->pos, em->id, 0, pPL);
                PlSetFace(1);
                SetPlDamage(em, Em36PlDamage_00);
                VibSetData(DataAdr(pG->core_data, 7), 11, 1);
                break;
            case 1:
                SndCall(8, 0x35, &pPL->pos, em->id, 0, pPL);
                EmPlBloodSet2(em, pos, 1, 0x2D, 0x46);
                VibSetData(DataAdr(pG->core_data, 7), 7, 1);
                break;
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
        }
        if (hit & 2) {
            switch (no) {
            case 0:
                SndCall(8, 0x1B, &em->pos, em->id, 0, em);
                SetSubDamage(em, Em36SubDamage_00);
                SubCharSetFace(1);
                break;
            case 1:
                SndCall(8, 0x35, &pSUB->pos, em->id, 0, pSUB);
                EmSubBloodSet(em, pos, 1, 0x2D, 0x46);
                break;
            }
            wk->atk_hit = 1;
        }
        return true;
    }
    return false;
}

static int Em36HitPartsNo(cEm36* em)
{
    if (em->dmg_info.yarare == NULL) {
        return 0;
    }
    switch (em->dmg_info.yarare->parts_no) {
    case 2:
    case 3:
    default:
        return 0;
    case 4:
    case 5:
        return 1;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        return 2;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        return 3;
    case 19:
    case 20:
        return 4;
    case 23:
        return 5;
    case 24:
        return 5;
    }
}

static int Em36PartsBreak(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    cParts* parts;

    switch (Em36HitPartsNo(em)) {
    case 0:
    default:
        if (!(wk->lost & 0x20)) {
            wk->lost |= 0x20;
            Em36SetPartsModel(em, 0, 1);
            EstSet(em, -1, NULL, NULL, 0x2D, 1, 0, wk->eff_kind_lost, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x3B, 0, wk->eff_kind_lost, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->lost_se_time = 91;
            wk->lost_time[0] = 450;
            parts = em->getPartsPtr(0x2D);
            parts->sca.x = 1.0f;
            parts->sca.y = 1.0f;
            parts->sca.z = 1.0f;
            break;
        }
        return 0;
    case 1:
        if (!(wk->lost & 0x10)) {
            wk->lost |= 0x10;
            Em36SetPartsModel(em, 1, 1);
            EffectEspDelete(1, wk->eff_kind_head, em, NULL);
            EffectEspgenDelete(1, wk->eff_kind_head, em);
            EffectEfmDelete(1, wk->eff_kind_head, em);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x12, 0, wk->eff_kind_lost, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->lost_se_time = 91;
            wk->lost_time[1] = 450;
            break;
        }
        return 0;
    case 2:
        if (!(wk->lost & 1)) {
            wk->lost |= 1;
            Em36SetPartsModel(em, 2, 1);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x1B, 0, wk->eff_kind_lost, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x35, 0, wk->eff_kind_lost, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->lost_se_time = 91;
            wk->lost_time[2] = 450;
            break;
        }
        return 0;
    case 3:
        if (!(wk->lost & 2)) {
            wk->lost |= 2;
            Em36SetPartsModel(em, 3, 1);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x1C, 0, wk->eff_kind_lost, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x36, 0, wk->eff_kind_lost, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->lost_se_time = 91;
            wk->lost_time[3] = 450;
            break;
        }
        return 0;
    case 4:
        if (!(wk->lost & 4)) {
            wk->lost |= 4;
            Em36SetPartsModel(em, 4, 1);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x1D, 0, wk->eff_kind_lost, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x37, 0, wk->eff_kind_lost, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->lost_se_time = 91;
            wk->lost_time[4] = 450;
            break;
        }
        return 0;
    case 5:
        if (wk->lost & 8) {
            return 0;
        }
        wk->lost |= 8;
        Em36SetPartsModel(em, 5, 1);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x1E, 0, wk->eff_kind_lost, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x38, 0, wk->eff_kind_lost, em, NULL);
        SndCall(8, 0x18, &em->pos, em->id, 0, em);
        wk->lost_se_time = 91;
        wk->lost_time[5] = 450;
        break;
    }
    return 1;
}

static bool Em36CrawlCk(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    if (wk->lost_time[2]) {
        return false;
    }
    if (wk->lost_time[3]) {
        return false;
    }
    if (wk->lost & 3) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x17;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static void Em36PartsRevive(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    cParts* parts;

    if (em->hp <= 0) {
        return;
    }
    if (wk->lost & 0x10) {
        if (wk->lost_time[1] == 9) {
            EstSet(em, -1, NULL, NULL, 0x2D, 0x39, 0, wk->eff_kind_lost, em, NULL);
        }
        if (wk->lost_time[1] == 0) {
            wk->lost &= ~0x10;
            Em36SetPartsModel(em, 1, 0);
            Em36PartsLost(em, 1);
            SndCall(8, 0x17, &em->pos, em->id, 0, em);
            switch (em->type) {
            case 0:
            case 1:
            default:
                EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->eff_kind_head, em, NULL);
                break;
            case 2:
            case 3:
                break;
            }
        }
    }
    if (wk->lost & 0x20) {
        if (wk->lost_time[0] <= 45) {
            parts = em->getPartsPtr(0x2D);
            parts->sca.x = parts->sca.x * 0.92f + 0.05f * 0.08f;
            parts->sca.y = parts->sca.y * 0.92f + 0.05f * 0.08f;
        }
        if (wk->lost_time[0] == 9) {
            EstSet(em, -1, NULL, NULL, 0x2D, 0x3A, 0, wk->eff_kind_lost, em, NULL);
        }
        if (wk->lost_time[0] == 0) {
            wk->lost &= ~0x20;
            Em36SetPartsModel(em, 0, 0);
            Em36PartsLost(em, 0);
            SndCall(8, 0x17, &em->pos, em->id, 0, em);
        }
    }
    if (wk->lost_se_time) {
        if (wk->lost_se_time % 30 == 1) {
            SndCall(8, 0x27, &em->pos, em->id, 0, em);
        }
        wk->lost_se_time--;
    }
}

static void Em36YarareSwitch(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    if (wk->lost & 0x10) {
        wk->yarare[13].flag &= ~1;
        wk->yarare[14].flag &= ~1;
        wk->yarare[15].flag &= ~1;
    } else {
        wk->yarare[13].flag |= 1;
        wk->yarare[14].flag |= 1;
        wk->yarare[15].flag |= 1;
    }
    if (wk->lost & 0x20) {
        em->yarare.flag &= ~1;
        wk->yarare[5].flag &= ~1;
        wk->yarare[6].flag &= ~1;
    } else {
        em->yarare.flag |= 1;
        wk->yarare[5].flag |= 1;
        wk->yarare[6].flag |= 1;
    }
    if (wk->lost & 1) {
        wk->yarare[21].flag &= ~1;
        wk->yarare[22].flag &= ~1;
        wk->yarare[23].flag &= ~1;
        wk->yarare[24].flag &= ~1;
    } else {
        wk->yarare[21].flag |= 1;
        wk->yarare[22].flag |= 1;
        wk->yarare[23].flag |= 1;
        wk->yarare[24].flag |= 1;
    }
    if (wk->lost & 2) {
        wk->yarare[26].flag &= ~1;
        wk->yarare[27].flag &= ~1;
        wk->yarare[28].flag &= ~1;
        wk->yarare[29].flag &= ~1;
    } else {
        wk->yarare[26].flag |= 1;
        wk->yarare[27].flag |= 1;
        wk->yarare[28].flag |= 1;
        wk->yarare[29].flag |= 1;
    }
    if (wk->lost & 4) {
        wk->yarare[17].flag &= ~1;
    } else {
        wk->yarare[17].flag |= 1;
    }
    if (wk->lost & 8) {
        wk->yarare[19].flag &= ~1;
    } else {
        wk->yarare[19].flag |= 1;
    }
}

static bool Em36CatchCk(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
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
    if (!(em->motion.seq_flag & 2)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    if (!(wk->flag & 0x800)) {
        return false;
    }
    PSMTXInverse(em->mat, inv);
    PSMTXMultVec(inv, &pPL->pos, &pos);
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
    if (!(pos.x > -400.0f)) {
        return false;
    }
    if (!(pos.x < 400.0f)) {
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
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    return true;
}

static bool Em36CatchCk2(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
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
    if (!(em->motion.seq_flag & 2)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    if (!(wk->flag & 0x800)) {
        return false;
    }
    PSMTXInverse(em->mat, inv);
    PSMTXMultVec(inv, &pPL->pos, &pos);
    if (pos.y < -500.0f) {
        return false;
    }
    if (pos.y > 500.0f) {
        return false;
    }
    if (pos.z < 0.0f) {
        return false;
    }
    if (pos.z > 1000.0f) {
        return false;
    }
    if (!(pos.x > -400.0f)) {
        return false;
    }
    if (!(pos.x < 400.0f)) {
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
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    return true;
}

static bool Em36CatchCk3(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    Mtx mat;
    cParts* parts;
    float ang;
    float dis;

    if (pPL->dmg_info.isDamage()) {
        return false;
    }
    if (pG->pl_life <= 0) {
        return false;
    }
    if (em->hp <= 0) {
        return false;
    }
    if (!(em->motion.seq_flag & 2)) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    if (!(wk->flag & 0x800)) {
        return false;
    }
    parts = em->getPartsPtr(10);
    if (SQ_DIST_XZ(&parts->world, &pPL->pos) > 250000.0f) {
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
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    dis = SQRTF(SQ_DIST_XZ(&em->pos, &pPL->pos));
    ang = GetXZAngle(&em->pos, &pPL->pos);
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    pos0.x = 300.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 500.0f;
    pos1.z = dis;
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
    pos1.z = dis;
    PSMTXMultVec(mat, &pos0, &pos0);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    pPL->dmg_info.set(0, 2);
    em->dmg_info.set(0, 2);
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    return true;
}

static bool Em36WallBetweenCk(cEm36* em)
{
    Vec pos0 = em->pos;
    Vec pos1 = pPL->pos;

    pos0.y += 500.0f;
    pos1.y += 500.0f;
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return true;
    }
    return EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0) != 0;
}

static void Em36ParasiteSet(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    int hp = 0;
    u8 no0;
    u8 no1;
    u32 i;

    no0 = Rnd() & 3;
    no1 = Rnd() & 3;
    if (Rnd() % 10 >= 5 || pG->rank >= 8) {
        no1 = no0;
    }
    if (pG->rank < 3) {
        u32 r = Rnd() % 10;
        switch (r) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            no0 = 2;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            no0 = 3;
            break;
        }
    }
    if (em->em_flag & 0x04000000) {
        if (!(em->em_flag & 0xF8000000)) {
            em->em_flag |= 0x08000000;
        }
    }
    for (i = 0; i < 5; i++) {
        EM36_PARASITE* parasite = &wk->parasite[i];
        u32 bit = 0x80000000 >> i;
        if (em->em_flag & 0x04000000) {
            if (!(em->em_flag & bit)) {
                continue;
            }
        } else {
            em->em_flag &= ~bit;
            switch (em->type) {
            case 0:
            case 1:
                if (i != no0 && i != no1 && (pG->rank >= 10 || i != 4)) {
                    break;
                }
                continue;
            }
        }
        parasite->obj = SetObj00(DataAdr(em->motion_data, 129), DataAdr(em->motion_data, 130), &Em36_parasite_pos[i], &Em36_parasite_ang[i]);
        if (parasite->obj) {
            parasite->obj->light_info.flag = 0x80;
            OyaSetObj00(parasite->obj, em, Em36_parasite_parts[i]);
            MotSetObj00(parasite->obj, DataAdr(em->motion_data, 131), 4, 0);
            parasite->obj->atari_info.off();
        }
        parasite->hp = 1000;
        switch (i) {
        case 0:
        default:
            parasite->yarare = 0;
            break;
        case 1:
            parasite->yarare = 1;
            break;
        case 2:
            parasite->yarare = 2;
            break;
        case 3:
            parasite->yarare = 3;
            break;
        case 4:
            parasite->yarare = 4;
            break;
        }
        wk->yarare[parasite->yarare].flag |= 1;
        hp += 1000;
        em->em_flag |= bit;
    }
    em->em_flag |= 0x04000000;
    list->em_flag = em->em_flag;
    em->hp = hp;
    em->max_hp = hp;
}

static void Em36ParasiteMove(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    u32 i;

    for (i = 0; i < 5; i++) {
        EM36_PARASITE* parasite = &wk->parasite[i];
        if (parasite->obj) {
            Mtx inv;
            Vec pos;

            PSMTXInverse(em->getPartsPtr(0)->mat, inv);
            PSMTXMultVec(inv, &parasite->obj->getPartsPtr(0)->world, &pos);
            wk->yarare[parasite->yarare].pos = pos;
            if (STA_CK(STATUS_FLAG_25) && parasite->hp > 0 && em->hp > 0) {
                parasite->obj->be_flag |= BE_TRANS;
                wk->yarare[parasite->yarare].flag |= 1;
                parasite->obj->model_type = 0;
            } else {
                parasite->obj->be_flag &= ~BE_TRANS;
                wk->yarare[parasite->yarare].flag &= ~1;
                parasite->obj->model_type = 1;
            }
        }
    }
}

static void Em36FloorMove(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    Vec add;
    Mtx mat;
    float y0;
    float y1;
    float ang;

    if (wk->flag & 0x80) {
        ang = em->atari_info.r * em->sca.z - 100.0f;
        pos0.x = 0.0f;
        pos0.y = 1000.0f;
        pos0.z = ang;
        pos1.x = 0.0f;
        pos1.y = 1000.0f;
        pos1.z = -ang;
        PSMTXMultVec(em->mat, &pos0, &pos0);
        PSMTXMultVec(em->mat, &pos1, &pos1);
        y0 = SatMgr.getFloor(&pos0, NULL, 600.0f, 100000.0f, 0);
        y1 = SatMgr.getFloor(&pos1, NULL, 600.0f, 100000.0f, 0);
        if (y0 == -100000.0f) {
            y0 = em->pos.y;
        }
        if (y1 == -100000.0f) {
            y1 = em->pos.y;
        }
        y0 -= y1;
        if (y0 > 1500.0f) {
            y0 = 1500.0f;
        }
        if (y0 < -1500.0f) {
            y0 = -1500.0f;
        }
        ang = -Vu0Atan2f(y0, SQRTF(SQ_DIST_XZ(&pos0, &pos1)));
        if (wk->slope_wait) {
            wk->slope_wait--;
        }
    } else {
        ang = 0.0f;
        wk->slope_wait = 30;
    }
    wk->slope_ang.x = wk->slope_ang.x * 0.95f + ang * 0.05f;
    RotMatrix(mat, wk->slope_ang);
    ang = wk->slope_ang.x;
    if (ang > 0.0f) {
        ang -= 0.1f;
        if (ang < 0.0f) {
            ang = 0.0f;
        }
    } else {
        ang += 0.1f;
        if (ang > 0.0f) {
            ang = 0.0f;
        }
    }
    if (wk->slope_wait == 0 || wk->slope_wait == 30) {
        ang = 0.0f;
    }
    ang *= 150.0f;
    wk->slope_move = wk->slope_move * 0.9f + ang * 0.1f;
    add.x = 0.0f;
    add.y = 0.0f;
    add.z = wk->slope_move;
    PSMTXMultVecSR(em->mat, &add, &add);
    PSVECAdd(&em->pos, &add, &em->pos);
    PSMTXConcat(em->mat, mat, em->mat);
    TransMatrix(em->mat, em->pos);
}

static int Em36GetDamage(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near = 0;
    int damage;

    if (yarare->dist2 < 16000000.0f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < WEP_NUM) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    switch (em->dmg_info.kind) {
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_ADA_HK_SNIPER:
        if (STA_CK(STATUS_FLAG_25)) {
            int hp = 0;
            u32 i;
            for (i = 0; i < 5; i++) {
                EM36_PARASITE* parasite = &wk->parasite[i];
                if (parasite->obj) {
                    u32 bit = 0x80000000 >> i;
                    if (yarare == &wk->yarare[parasite->yarare]) {
                        parasite->hp = 0;
                        em->em_flag &= ~bit;
                        list->em_flag = em->em_flag;
                        em->hp -= 1000;
                        damage = 0;
                    }
                    hp += parasite->hp;
                }
            }
            if (hp <= 0) {
                em->hp = 0;
                damage = 0;
            }
        }
        break;
    }
    return damage;
}

void cEm36::setR307Appear()
{
    cEm36* em = this;

    em->r_no[0] = 1;
    em->r_no[1] = 0x1B;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

static void Em36HitEffSet(cEm36* em, u32 no)
{
    EM36_WORK* wk = &em->wk;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    Vec pos;
    Vec ang;
    Mtx inv;
    Vec pos0;
    Vec pos1;
    Vec dir;
    cParts* parts;
    cEspSeqHead* head;
    u32 eff;
    u32 i;

    parts = em->getPartsPtr(yarare->parts_no - 1);
    PSMTXInverse(parts->mat, inv);
    PSMTXMultVec(inv, &yarare->hit_pos, &pos);
    PSMTXMultVec(parts->mat, &yarare->pos, &pos0);
    PSMTXCopy(parts->mat, inv);
    PSMTXInverse(parts->mat, inv);
    PSMTXMultVec(inv, &yarare->hit_pos, &pos1);
    if (yarare->flag & 2) {
        pos0 = pos1;
        pos0.y = 0.0f;
        pos0.z = 0.0f;
        PSVECSubtract(&pos1, &pos0, &dir);
        ang.x = -Vu0Atan2f(dir.y, SQRTF(dir.x * dir.x + dir.z * dir.z)) * (180.0f / PI);
        ang.y = 0.0f;
    } else {
        pos0 = pos1;
        pos0.x = 0.0f;
        pos0.z = 0.0f;
        PSVECSubtract(&pos1, &pos0, &dir);
        ang.x = 0.0f;
        ang.y = Vu0Atan2f(dir.x, dir.z) * (180.0f / PI);
    }
    ang.z = 0.0f;
    eff = 4;
    if (no) {
        eff = 3;
    }
    head = EspGetEstAddr(0x2D, eff, 1);
    if (head) {
        for (i = 0; i < head->num; i++) {
            cEspSeqTbl* tbl = &head->tbl[i];
            tbl->pos.x = pos.x;
            tbl->pos.y = pos.y;
            tbl->pos.z = pos.z;
            tbl->parts_no = yarare->parts_no - 1;
            if (tbl->id != 0x16) {
                tbl->ang.x = ang.x;
                tbl->ang.y = ang.y;
                tbl->ang.z = ang.z;
            }
        }
    }
    EstSet(em, -1, NULL, NULL, 0x2D, eff, 1, wk->eff_kind_hit, em, NULL);
}

static void Em36DoorCk(cEm36* em)
{
    EM_DOOR_WORK* dw;
    Vec pos;
    float ang;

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

static bool Em36NextAct(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;
    float dis;
    float dis_y;

    if ((wk->flag & 4) && pSUB) {
        if ((wk->lost & 0x10) || pG->rank < 3) {
            pos = pSUB->pos;
        } else {
            GetPlPos(&pos, 18.0f, pSUB);
        }
        dis = SQ_DIST_XZ(&em->pos, &pos);
        dis_y = em->pos.y - pSUB->pos.y;
        dis_y = ABSF(dis_y);
        if (wk->flag & 2) {
            if (dis < 2250000.0f && dis_y < 500.0f) {
                if (!((wk->lost & 1) && (wk->lost & 2))) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return true;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 0x17;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
        return false;
    }
    if ((wk->lost & 0x10) || pG->rank < 3) {
        pos = pPL->pos;
    } else {
        GetPlPos(&pos, 18.0f, NULL);
    }
    dis = SQ_DIST_XZ(&em->pos, &pos);
    dis_y = em->pos.y - pPL->pos.y;
    dis_y = ABSF(dis_y);
    if (wk->reach_wait == 0 && (wk->flag & 1) && !(wk->lost & 3) && dis > 2250000.0f && dis < 12250000.0f && dis_y < 250.0f
        && (wk->flag & 0x800) && wk->pl_ang_abs < RAD(45.0f)) {
        switch (em->type) {
        case 0:
        case 1:
        default:
            if (pG->rank >= 10) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            if (Rnd() % 10 >= 8 && pG->rank >= 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            break;
        case 2:
        case 3:
            if (pG->rank >= 10) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            if (Rnd() % 10 >= 4 && pG->rank >= 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            break;
        }
        wk->reach_wait = (u8)(Rnd() % 150) + 150;
        if (pG->rank < 4) {
            wk->reach_wait = (u8)(Rnd() % 150) + 300;
        }
        if (pG->rank >= 7) {
            wk->reach_wait = (u8)(Rnd() % 150) + 90;
        }
    }
    if (dis < 2250000.0f && dis_y < 500.0f) {
        if ((wk->flag & 1) && !(wk->lost & 3) && Rnd() % 10 >= 5 && (wk->flag & 0x800) && !(wk->flag & 4)) {
            switch (em->type) {
            case 0:
            case 1:
            default:
                em->r_no[0] = 1;
                em->r_no[1] = 0xA;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            case 2:
            case 3:
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
        }
        if ((wk->flag & 0x1000) && !((wk->lost & 1) && (wk->lost & 2))) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
        switch (em->type) {
        case 0:
        case 1:
        default:
            if ((wk->flag & 1) && (wk->lost & 3)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xF;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return true;
            }
            break;
        case 2:
        case 3:
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

static void Em36SetPartsModel(cEm36* em, u32 no, u32 type)
{
    EM36_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 adr;

    switch (em->type) {
    case 0:
    case 1:
    default:
        switch (no) {
        case 0:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 5);
            } else {
                adr = DataAdr(em->motion_data, 6);
            }
            break;
        case 1:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 7);
            } else {
                adr = DataAdr(em->motion_data, 8);
            }
            break;
        case 2:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 9);
            } else {
                adr = DataAdr(em->motion_data, 10);
            }
            break;
        case 3:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 11);
            } else {
                adr = DataAdr(em->motion_data, 12);
            }
            break;
        case 4:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 13);
            } else {
                adr = DataAdr(em->motion_data, 14);
            }
            break;
        case 5:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 15);
            } else {
                adr = DataAdr(em->motion_data, 16);
            }
            break;
        case 6:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 17);
            } else {
                adr = DataAdr(em->motion_data, 18);
            }
            break;
        default:
            return;
        }
        break;
    case 2:
    case 3:
        switch (no) {
        case 0:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 22);
            } else {
                adr = DataAdr(em->motion_data, 23);
            }
            break;
        case 1:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 24);
            } else {
                adr = DataAdr(em->motion_data, 25);
            }
            break;
        case 2:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 26);
            } else {
                adr = DataAdr(em->motion_data, 27);
            }
            break;
        case 3:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 28);
            } else {
                adr = DataAdr(em->motion_data, 29);
            }
            break;
        case 4:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 30);
            } else {
                adr = DataAdr(em->motion_data, 31);
            }
            break;
        case 5:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 32);
            } else {
                adr = DataAdr(em->motion_data, 33);
            }
            break;
        case 6:
            if (type == 0) {
                adr = DataAdr(em->motion_data, 34);
            } else {
                adr = DataAdr(em->motion_data, 35);
            }
            break;
        default:
            return;
        }
        break;
    }
    switch (em->type) {
    case 0:
    default:
        info = ModInfoMgr.create(adr, DataAdr(em->motion_data, 19));
        break;
    case 1:
        info = ModInfoMgr.create(adr, DataAdr(em->motion_data, 20));
        break;
    case 2:
    case 3:
        info = ModInfoMgr.create(adr, DataAdr(em->motion_data, 36));
        break;
    }
    if (info) {
        if (wk->parts_info[no]) {
            em->swapModelInfo(wk->parts_info[no]->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->parts_info[no] = info;
        info->be_flag |= INFO_BE_TRANS;
    }
}

static void Em36EffMove(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    u32 no;
    u32 step;
    u32 on;
    u32 i;

    if (em->hp <= 0) {
        return;
    }
    step = (*(u16*)EmMotion(em, 143) & 0x3FFF) >> 2;
    on = 0;
    for (no = 0; no < 7; no++) {
        switch (no) {
        case 0:
            if (!(wk->lost & 0x20)) {
                continue;
            }
            if (wk->lost_time[0] <= 300) {
                on = 1;
                EstSet(em, -1, NULL, NULL, 0x2D, 0x21, 0, wk->eff_kind_lost, em, NULL);
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x23, 0, wk->eff_kind_lost, em, NULL);
                }
            } else {
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x2A, 0, wk->eff_kind_lost, em, NULL);
                }
            }
            if (wk->lost_time[0] == 300) {
                SndCall(8, 0x13, &em->pos, em->id, 0, em);
                wk->grow_se_wait = 29;
                EstSet(em, -1, NULL, NULL, 0x2D, 0x22, 0, wk->eff_kind_lost, em, NULL);
            }
            continue;
        case 1:
            if (!(wk->lost & 0x10)) {
                continue;
            }
            if (wk->lost_time[1] <= 300) {
                on = 1;
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x20, 0, wk->eff_kind_lost, em, NULL);
                }
            } else {
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x29, 0, wk->eff_kind_lost, em, NULL);
                }
            }
            if (wk->lost_time[1] != 300) {
                continue;
            }
            SndCall(8, 0x13, &em->pos, em->id, 0, em);
            wk->grow_se_wait = 29;
            EstSet(em, -1, NULL, NULL, 0x2D, 0x1F, 0, wk->eff_kind_lost, em, NULL);
            break;
        case 2:
            if (!(wk->lost & 1)) {
                continue;
            }
            if (wk->lost_time[2] <= 300) {
                on = 1;
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x14, 0, wk->eff_kind_lost, em, NULL);
                }
            } else {
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x25, 0, wk->eff_kind_lost, em, NULL);
                }
            }
            if (wk->lost_time[2] != 300) {
                continue;
            }
            SndCall(8, 0x13, &em->pos, em->id, 0, em);
            wk->grow_se_wait = 29;
            EstSet(em, -1, NULL, NULL, 0x2D, 0x13, 0, wk->eff_kind_lost, em, NULL);
            break;
        case 3:
            if (!(wk->lost & 2)) {
                continue;
            }
            if (wk->lost_time[3] <= 300) {
                on = 1;
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x16, 0, wk->eff_kind_lost, em, NULL);
                }
            } else {
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x26, 0, wk->eff_kind_lost, em, NULL);
                }
            }
            if (wk->lost_time[3] != 300) {
                continue;
            }
            SndCall(8, 0x13, &em->pos, em->id, 0, em);
            wk->grow_se_wait = 29;
            EstSet(em, -1, NULL, NULL, 0x2D, 0x15, 0, wk->eff_kind_lost, em, NULL);
            break;
        case 4:
            if (!(wk->lost & 4)) {
                continue;
            }
            if (wk->lost_time[4] <= 300) {
                on = 1;
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x18, 0, wk->eff_kind_lost, em, NULL);
                }
            } else {
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x27, 0, wk->eff_kind_lost, em, NULL);
                }
            }
            if (wk->lost_time[4] != 300) {
                continue;
            }
            SndCall(8, 0x13, &em->pos, em->id, 0, em);
            wk->grow_se_wait = 29;
            EstSet(em, -1, NULL, NULL, 0x2D, 0x17, 0, wk->eff_kind_lost, em, NULL);
            break;
        case 5:
            if (!(wk->lost & 8)) {
                continue;
            }
            if (wk->lost_time[5] <= 300) {
                on = 1;
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x1A, 0, wk->eff_kind_lost, em, NULL);
                }
            } else {
                if (wk->eff_count % 3 == 0) {
                    EstSet(em, -1, NULL, NULL, 0x2D, 0x28, 0, wk->eff_kind_lost, em, NULL);
                }
            }
            if (wk->lost_time[5] != 300) {
                continue;
            }
            SndCall(8, 0x13, &em->pos, em->id, 0, em);
            wk->grow_se_wait = 29;
            EstSet(em, -1, NULL, NULL, 0x2D, 0x19, 0, wk->eff_kind_lost, em, NULL);
            break;
        default:
            continue;
        }
        for (i = 0; i < 3; i++) {
            if (wk->tentacle[no][i] == NULL) {
                Vec pos = Em36_tentacle_pos[no][i];
                Vec ang = Em36_tentacle_ang[no][i];
                cObj* obj = SetObj16(DataAdr(em->motion_data, 141), DataAdr(em->motion_data, 142), em, em, Em36_tentacle_parts[no], 0x11, &pos, &ang);
                if (obj) {
                    MotSetObj16(obj, DataAdr(em->motion_data, 143), 4, step * i);
                    wk->tentacle[no][i] = (cObj16*)obj;
                }
            }
        }
    }
    if (on) {
        if (wk->grow_se_wait) {
            wk->grow_se_wait--;
        } else {
            wk->grow_se_wait = 29;
            SndCall(8, 0x14, &em->pos, em->id, 0, em);
        }
    }
}

static void Em36PartsLost(cEm36* em, u32 no)
{
    EM36_WORK* wk = &em->wk;
    u32 i;

    for (i = 0; i < 3; i++) {
        if (wk->tentacle[no][i]) {
            wk->tentacle[no][i]->clearLostWait();
            wk->tentacle[no][i] = NULL;
        }
    }
}

static void Em36BloodSet(cEm36* em)
{
    Vec pos;
    Vec nrm;
    u32 near = 0;

    if (em->dmg_info.yarare->dist2 < 36000000.0f) {
        near = 1;
    }
    switch (em->dmg_info.kind) {
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        EmDmBloodSet2(em, 0x2D, 2, 0, 0, 0);
        Em36HitEffSet(em, 0);
        if ((Rnd() & 3) == 0) {
            if (EmGetDmPos(em, &pos, &nrm)) {
                EstSet(NULL, -1, &pos, NULL, 0x2D, 6, 0, 0, NULL, NULL);
            }
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            EmDmBloodSet2(em, 0x2D, 10, 0, 0, 0);
            Em36HitEffSet(em, 1);
        } else {
            EmDmBloodSet2(em, 0x2D, 0, 0, 0, 0);
            Em36HitEffSet(em, 0);
        }
        break;
    case WEP_NONE:
    default:
        EmDmBloodSet2(em, 0x2D, 0, 0, 0, 0);
        Em36HitEffSet(em, 0);
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_LAUNCHER:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_SPEAR:
    case WEP_ENEMY:
    case WEP_KLAUSER_BOW:
    case WEP_ADA_HK_SNIPER:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
        EmDmBloodSet2(em, 0x2D, 10, 0, 0, 0);
        Em36HitEffSet(em, 1);
        break;
    case WEP_KNIFE:
    case WEP_KNIFE_26:
        EmDmBloodSet2(em, 0x2D, 2, 0, 0, 0);
        break;
    case WEP_KICK:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_KLAUSER_GRE_LIGHT:
        break;
    }
}

static bool Em36FindCk(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    u32 find = 0;

    if (wk->flag & 0x200) {
        return false;
    }
    if (wk->flag & 1) {
        float range = 225000000.0f;
        if (em->pl_dist < range && wk->pl_ang_abs < RAD(60.0f)) {
            find = 1;
        }
        if (STA_CK(STATUS_FLAG_20) && em->pl_dist < 25000000.0f) {
            find = 1;
        }
        if (em->pl_dist < 12250000.0f) {
            find = 1;
        }
    }
    if (STA_CK(STATUS_FLAG_22)) {
        float r;
        float dis;
        switch (pG->sound_kind) {
        case 0:
        default:
            r = 10000.0f;
        case 1:
            r = 25000.0f;
        }
        dis = SQ_DIST(&em->pos, &pG->sound_pos);
        if (dis < r * r && (wk->flag & 1) && wk->pl_route < 25000.0f) {
            find = 1;
        }
    }
    if (STA_CK(STATUS_FLAG_08) && wk->pl_route < 25000.0f) {
        find = 1;
    }
    if (em->dmg_info.isDamage()) {
        find = 1;
    }
    if (find) {
        wk->flag |= 0x200;
        return true;
    }
    return false;
}

int cEm36::ckFindPL()
{
    EM36_WORK* wk = &this->wk;

    if (hp <= 0) {
        return false;
    }
    if (!checkStatus(EM_STATUS_5)) {
        return false;
    }
    if (wk->flag & 0x200) {
        return true;
    }
    return false;
}

void cEm36::setFindPL()
{
    cEm36* em = this;
    EM36_WORK* wk = &em->wk;

    wk->flag |= 0x200;
}

static bool Em36WallCk(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec nrm;
    Vec pos0;
    Vec pos1;
    float ang;

    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 500.0f;
    pos1.z = 500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, &nrm, 0, 0) & 0x102010) {
        ang = Vu0Atan2f(-nrm.x, -nrm.z);
        if (!(ABSF(Muku2(em->ang.y, ang, PI)) > RAD(30.0f))) {
            wk->wall_ang = ang;
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

static bool Em36WallAngCk(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;
    Vec hit;
    Vec nrm;
    Mtx mat;
    Vec add;
    Vec pos2;
    Vec pos3;
    u32 side;

    if (STA_CK(STATUS_FLAG_44)) {
        return false;
    }
    if (wk->stop_count % 10 != 5) {
        return false;
    }
    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 500.0f;
    pos1.z = 800.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (!(SatMgr.hitCheck(pos0, pos1, &hit, &nrm, 0, 0) & 0x20)) {
        return false;
    }
    em->ang.y = Vu0Atan2f(-nrm.x, -nrm.z);
    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, em->pos);
    pos2.x = 300.0f;
    pos2.y = 1200.0f;
    pos2.z = 0.0f;
    pos3.x = 300.0f;
    pos3.y = 1200.0f;
    pos3.z = 800.0f;
    PSMTXMultVec(mat, &pos2, &pos2);
    PSMTXMultVec(mat, &pos3, &pos3);
    side = 0;
    if (SatMgr.hitCheck(pos2, pos3, NULL, NULL, 0, 0x20)) {
        side = 1;
    }
    pos2.x = -300.0f;
    pos2.y = 1200.0f;
    pos2.z = 0.0f;
    pos3.x = -300.0f;
    pos3.y = 1200.0f;
    pos3.z = 800.0f;
    PSMTXMultVec(mat, &pos2, &pos2);
    PSMTXMultVec(mat, &pos3, &pos3);
    if (SatMgr.hitCheck(pos2, pos3, NULL, NULL, 0, 0x20)) {
        side |= 2;
    }
    if (side == 3) {
        return false;
    }
    wk->work_vec = em->pos;
    if (side & 1) {
        add.x = -300.0f;
        add.y = 0.0f;
        add.z = 0.0f;
        PSMTXMultVec(mat, &add, &wk->work_vec);
    }
    if (side & 2) {
        add.x = 300.0f;
        add.y = 0.0f;
        add.z = 0.0f;
        PSMTXMultVec(mat, &add, &wk->work_vec);
    }
    em->r_no[0] = 1;
    em->r_no[1] = 5;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static void Em36BreathSe(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    if (wk->voice_wait) {
        wk->voice_wait--;
    } else {
        wk->voice_wait = (u8)(Rnd() % 30) + 59;
        wk->voice_id = SndCall(8, 0x1F, &em->pos, em->id, 0, em);
    }
}

static void Em36MotionVoice(cEm36* em)
{
    if (em->motion.se_no) {
        u32 no = em->motion.se_no - 1;
        switch (no) {
        case 0x06:
        case 0x07:
        case 0x08:
        case 0x09:
        case 0x0A:
        case 0x0B:
        case 0x0C:
        case 0x0D:
        case 0x0E:
        case 0x38:
            Em36SetVoice(em, no, 2);
            em->motion.se_no = 0;
            break;
        }
    }
}

static void Em36SetVoice(cEm36* em, u32 no, u32 wait)
{
    EM36_WORK* wk = &em->wk;
    cParts* parts;

    SndStop(wk->voice_id, 0);
    parts = em->getPartsPtr(3);
    wk->voice_id = SndCall(8, no, &parts->world, em->id, 0, em);
    wk->voice_wait = wait;
}

static void Em36NeedleMove(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec one;
    cParts* parts;
    u32 move;
    u32 on;
    u32 i;

    switch (em->type) {
    case 0:
    case 1:
    default:
        return;
    case 2:
    case 3:
        break;
    }
    on = 0;
    one.x = 1.0f;
    one.y = 1.0f;
    one.z = 1.0f;
    for (i = 0; i < 14; i++) {
        parts = em->getPartsPtr(Em36_needle_parts[i]);
        move = 0;
        if (wk->flag & 0x2000) {
            move = 1;
        }
        if (wk->flag & 0x10000) {
            if (Em36_needle_parts[i] < 49 || Em36_needle_parts[i] > 51) {
                move = 0;
            }
        }
        if (wk->flag & 0x20000) {
            if (Em36_needle_parts[i] < 52 || Em36_needle_parts[i] > 54) {
                move = 0;
            }
        }
        if (move) {
            wk->needle[i] = wk->needle[i] * 0.8f + 0.2f;
            on = 1;
        } else {
            wk->needle[i] = wk->needle[i] * 0.8f;
        }
        if (wk->flag & 0x4000) {
            PosToPos(&one, &Em36_needle_sca2[i], &parts->sca, wk->needle[i]);
        } else if (wk->flag & 0x8000) {
            PosToPos(&one, &Em36_needle_sca3[i], &parts->sca, wk->needle[i]);
        } else {
            PosToPos(&one, &Em36_needle_sca[i], &parts->sca, wk->needle[i]);
        }
    }
    if (wk->flag & 0x80000) {
        wk->flag &= ~0x40000;
        return;
    }
    if (on) {
        if (!(wk->flag & 0x40000)) {
            wk->flag |= 0x40000;
            SndCall(8, 0x32, &em->pos, em->id, 0, em);
        }
    } else {
        if (wk->flag & 0x40000) {
            wk->flag &= ~0x40000;
            SndCall(8, 0x33, &em->pos, em->id, 0, em);
        }
    }
}

static bool Em36FlashCk(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    Vec pos;

    if (em->dmg_info.flag) {
        return false;
    }
    if (em->hp <= 0) {
        return false;
    }
    if (wk->flag & 0x20) {
        return false;
    }
    if (DmgMgr.hitCheck(&em->pos, &pos) != 3) {
        return false;
    }
    if (wk->flag & 0x100) {
        em->r_no[0] = 2;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        if (ABSF(Muku(&em->pos, &pos, em->ang.y, PI)) < RAD(90.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        wk->work_vec = pos;
    }
    return true;
}

static void Em36ScaleMove(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;
    Vec sca;

    if (!(wk->flag & 0x100000)) {
        return;
    }
    PSMTXIdentity(mat);
    sca.x = 1.0f;
    sca.y = wk->sca_y;
    sca.z = 1.0f;
    ScaleMatrix(mat, sca);
    for (parts = em->parts; parts; parts = parts->next_parts) {
        PSMTXConcat(mat, parts->mat, parts->mat);
        parts->mat[3][0] = parts->world.x;
        parts->mat[3][1] = parts->world.y;
        parts->mat[3][2] = parts->world.z;
    }
}

/* inline functions */
