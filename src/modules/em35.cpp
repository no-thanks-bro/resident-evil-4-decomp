/* Mendez, the chief of the village: first the whole man, then his upper half on the beams of the barn. */
#include "global.h"
#include "vu0math.h"
#include "em35.h"
#include "act_btn.h"
#include "atari.h"
#include "ctrl14.h"
#include "dmg.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_door.h"
#include "em_set.h"
#include "em_shield.h"
#include "em_window.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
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
#include "pen_cloth.h"
#include "pl_wep.h"
#include "obj00.h"
#include "obj_wep.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "sce_at.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"

/* The beams of the barn on which he walks: from the one end to the other, and which beam comes next. */
struct EM35_WAY {
    u16 type;       /* 0x00: 0 = along x, 1 = along z */
    u8 up;          /* 0x02: the beam above, 0xFF = none */
    u8 down;        /* 0x03: the beam below */
    u8 left[2];     /* 0x04 */
    u8 next[2];     /* 0x06: behind pos[0] and pos[1] */
    u8 field_0x8[4]; /* 0x08 */
    Vec pos[2];     /* 0x10 */
};

/* The functions of this file in their order; Em35_R1_1B = the state r_no[1] 0x1B. */
void Em35Init(cEm* em);
static void Em35DamageCk(cEm35* em);
static void Em35DamageCk2(cEm35* em);
static void Em35_R0_Init(cEm35* em);
static void Em35_R0_Move(cEm35* em);
static void Em35_R1_ck_none(cEm35* em);
static void Em35_R1_0E(cEm35* em);
static void Em35_R1_1F(cEm35* em);
static void Em35_R1_00(cEm35* em);
static void Em35_R1_01(cEm35* em);
static void Em35_R1_02(cEm35* em);
static void Em35_R1_03(cEm35* em);
static void Em35_R1_04(cEm35* em);
static void Em35_R1_ck_06(cEm35* em);
static void Em35_R1_06(cEm35* em);
static void Em35_R1_07(cEm35* em);
static void Em35PlCatch_00(cPlayer* pl);
static void Em35ActAvoid(cEm* e);
static void Em35PlAvoid_00(cPlayer* pl);
static void Em35_R1_0B(cEm35* em);
static void Em35PlDamage_00(cPlayer* pl);
static void Em35_R1_05(cEm35* em);
static void Em35_R1_08(cEm35* em);
static void Em35PlDamage_01(cPlayer* pl);
static void Em35_R1_ck_09(cEm35* em);
static void Em35_R1_09(cEm35* em);
static void Em35_R1_0A(cEm35* em);
static void Em35PlCatch_01(cPlayer* pl);
static void Em35ActAvoid2(cEm* e);
static void Em35PlAvoid_01(cPlayer* pl);
static void Em35PlAvoidCamera(cEm35* em);
static void Em35PlDamage_02(cPlayer* pl);
static void Em35PlDamageCamera(cEm35* em);
static void Em35_R1_ck_0C(cEm35* em);
static void Em35_R1_0C(cEm35* em);
static void Em35_R1_0D(cEm35* em);
static void Em35PlCatch_02(cPlayer* pl);
static void Em35_R1_0F(cEm35* em);
static void Em35_R1_10(cEm35* em);
static void Em35_R1_11(cEm35* em);
static void Em35_R1_12(cEm35* em);
static void Em35_R1_13(cEm35* em);
static void Em35_R1_14(cEm35* em);
static void Em35_R1_15(cEm35* em);
static void Em35_R1_16(cEm35* em);
static void Em35_R1_17(cEm35* em);
static void Em35_R1_18(cEm35* em);
static void Em35_R1_19(cEm35* em);
static void Em35_R1_1A(cEm35* em);
static void Em35_R1_1B(cEm35* em);
static void Em35_R1_1C(cEm35* em);
static void Em35_R1_1D(cEm35* em);
static void Em35_R1_1E(cEm35* em);
static void Em35_R1_20(cEm35* em);
static void Em35_R1_21(cEm35* em);
static void Em35_R1_22(cEm35* em);
static void Em35_R0_Damage(cEm35* em);
static void Em35_R1_Dm_00(cEm35* em);
static void Em35_R1_Dm_01(cEm35* em);
static void Em35_R1_Dm_02(cEm35* em);
static void Em35_R1_Dm_03(cEm35* em);
static void Em35_R1_Dm_04(cEm35* em);
static void Em35_R1_Dm_05(cEm35* em);
static void Em35_R0_Die(cEm35* em);
static void Em35_R1_Die_00(cEm35* em);
static void Em35_R1_Die_01(cEm35* em);
static void Em35RouteCk(cEm35* em);
static void Em35NeckMove(cEm35* em);
static bool Em35AtkHitCk(cEm35* em, u32 no, int parts);
static bool Em35PlWindowCk(cEm35* em);
static bool Em35HeadHitCk(cEm35* em);
static bool Em35CatchCk(cEm35* em);
static void Em35StartPosSet(cEm35* em);
static bool Em35PlBackCk(cEm35* em);
static void Em35ClothSet(cEm35* em);
static void Em35ClothMove(cEm35* em);
static void Em35ClothSet2(cEm35* em);
static void Em35ClothMove2(cEm35* em);
static void Em35ClothSet3(cEm35* em);
static void Em35ClothMove3(cEm35* em);
static void Em35WayAct(cEm35* em);
static void Em35WayAct2(cEm35* em);
static bool Em35AimedCk(cEm35* em);
static u8 Em35WayNo(Vec* pos, u8 type);
static float Em35WayDist(Vec* pos, float ang, u8 no, u8 back);
static bool Em35WayFrontCk(cEm35* em, u8 no);
static bool Em35WayBackCk(cEm35* em, u8 no);
static bool Em35WayFront2Ck(cEm35* em, u8 no);
static bool Em35WayUpCk(cEm35* em, u8 no);
static bool Em35WayDownCk(cEm35* em, u8 no);
static bool Em35WayJumpUpCk(cEm35* em, u8 no);
static bool Em35WayJumpDownCk(cEm35* em, u8 no);
static bool Em35WayMoveCk(cEm35* em, u8 no);
static bool Em35WayNextCk(float ang, u8 no, u8 back);
static u32 Em35WayDir(float ang, u8 no);
static int Em35GetDamage(cEm35* em);
static void Em35AimMotionSet(cEm35* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag);
static void Em35HeartMove(cEm35* em);
static bool Em35DropAtkCk(cEm35* em);
static void Em35ObjSet(cEm35* em);
static void Em35ObjMove(cEm35* em);

typedef void (*Em35Func)(cEm35* em);

/* By r_no[0]. */
static Em35Func Em35_R0_tbl[] = {
    Em35_R0_Init, Em35_R0_Move, Em35_R0_Damage, Em35_R0_Die,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em35Func Em35_R1_tbl[] = {
    Em35_R1_ck_none, Em35_R1_00,
    Em35_R1_ck_none, Em35_R1_01,
    Em35_R1_ck_none, Em35_R1_02,
    Em35_R1_ck_none, Em35_R1_03,
    Em35_R1_ck_none, Em35_R1_04,
    Em35_R1_ck_none, Em35_R1_05,
    Em35_R1_ck_06, Em35_R1_06,
    Em35_R1_ck_none, Em35_R1_07,
    Em35_R1_ck_none, Em35_R1_08,
    Em35_R1_ck_09, Em35_R1_09,
    Em35_R1_ck_none, Em35_R1_0A,
    Em35_R1_ck_none, Em35_R1_0B,
    Em35_R1_ck_0C, Em35_R1_0C,
    Em35_R1_ck_none, Em35_R1_0D,
    Em35_R1_ck_none, Em35_R1_0E,
    Em35_R1_ck_none, Em35_R1_0F,
    Em35_R1_ck_none, Em35_R1_10,
    Em35_R1_ck_none, Em35_R1_11,
    Em35_R1_ck_none, Em35_R1_12,
    Em35_R1_ck_none, Em35_R1_13,
    Em35_R1_ck_none, Em35_R1_14,
    Em35_R1_ck_none, Em35_R1_15,
    Em35_R1_ck_none, Em35_R1_16,
    Em35_R1_ck_none, Em35_R1_17,
    Em35_R1_ck_none, Em35_R1_18,
    Em35_R1_ck_none, Em35_R1_19,
    Em35_R1_ck_none, Em35_R1_1A,
    Em35_R1_ck_none, Em35_R1_1B,
    Em35_R1_ck_none, Em35_R1_1C,
    Em35_R1_ck_none, Em35_R1_1D,
    Em35_R1_ck_none, Em35_R1_1E,
    Em35_R1_ck_none, Em35_R1_1F,
    Em35_R1_ck_none, Em35_R1_20,
    Em35_R1_ck_none, Em35_R1_21,
    Em35_R1_ck_none, Em35_R1_22,
};

static Em35Func Em35_Dm_tbl[] = {
    Em35_R1_Dm_00, Em35_R1_Dm_01, Em35_R1_Dm_02, Em35_R1_Dm_03, Em35_R1_Dm_04, Em35_R1_Dm_05,
};

static Em35Func Em35_Die_tbl[] = {
    Em35_R1_Die_00, Em35_R1_Die_01,
};

static EM35_WAY Em35_way[] = {
    { 0, 0xFF, 0x0D, { 0xFF, 0xFF }, { 0xFF, 1 }, { 0xFF, 0xFF, 0xFF, 9 }, { { 39071.0f, -4000.0f, -53163.0f }, { 32050.0f, -4000.0f, -53163.0f } } },
    { 0, 0xFF, 0x0E, { 0xFF, 4 }, { 0, 2 }, { 0xFF, 0x0B, 9, 0xFF }, { { 39071.0f, -4000.0f, -58159.0f }, { 32050.0f, -4000.0f, -58159.0f } } },
    { 0, 0xFF, 0x0F, { 7, 5 }, { 1, 3 }, { 0x0B, 0x0C, 0xFF, 0x0A }, { { 39071.0f, -4000.0f, -63158.0f }, { 32050.0f, -4000.0f, -63158.0f } } },
    { 0, 0xFF, 0xFF, { 8, 6 }, { 2, 0xFF }, { 0x0C, 0xFF, 0x0A, 0xFF }, { { 39071.0f, -4000.0f, -68158.0f }, { 32050.0f, -4000.0f, -68158.0f } } },
    { 0, 0xFF, 0xFF, { 1, 0xFF }, { 0xFF, 5 }, { 9, 0xFF, 0xFF, 0xFF }, { { 32050.0f, -4000.0f, -58159.0f }, { 29528.0f, -4000.0f, -58159.0f } } },
    { 0, 0xFF, 0xFF, { 0xFF, 2 }, { 4, 6 }, { 0xFF, 0x0A, 0xFF, 0xFF }, { { 32050.0f, -4000.0f, -63158.0f }, { 29528.0f, -4000.0f, -63158.0f } } },
    { 0, 0xFF, 0xFF, { 3, 0xFF }, { 5, 0xFF }, { 0x0A, 0xFF, 0xFF, 0xFF }, { { 32050.0f, -4000.0f, -68158.0f }, { 29528.0f, -4000.0f, -68158.0f } } },
    { 0, 0xFF, 0xFF, { 0xFF, 2 }, { 0xFF, 8 }, { 0xFF, 0xFF, 0x0B, 0x0C }, { { 41589.0f, -4000.0f, -63158.0f }, { 39071.0f, -4000.0f, -63158.0f } } },
    { 0, 0xFF, 0xFF, { 0xFF, 3 }, { 7, 0xFF }, { 0xFF, 0xFF, 0x0C, 0xFF }, { { 41489.0f, -4000.0f, -68158.0f }, { 39071.0f, -4000.0f, -68158.0f } } },
    { 1, 0xFF, 0x10, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0, 1, 0xFF, 0xFF }, { { 32050.0f, -4000.0f, -53163.0f }, { 32050.0f, -4000.0f, -58159.0f } } },
    { 1, 0xFF, 0xFF, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 2, 3, 5, 6 }, { { 32050.0f, -4000.0f, -63158.0f }, { 32050.0f, -4000.0f, -68158.0f } } },
    { 1, 0xFF, 0xFF, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF, 1, 2 }, { { 39071.0f, -4000.0f, -58159.0f }, { 39071.0f, -4000.0f, -63158.0f } } },
    { 1, 0xFF, 0xFF, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF, 2, 3 }, { { 39071.0f, -4000.0f, -63158.0f }, { 39071.0f, -4000.0f, -68158.0f } } },
    { 0, 0, 0xFF, { 0xFF, 0xFF }, { 0xFF, 0x0E }, { 0xFF, 0xFF, 0xFF, 0x10 }, { { 39071.0f, -8000.0f, -53163.0f }, { 32050.0f, -8000.0f, -53163.0f } } },
    { 0, 1, 0xFF, { 0xFF, 0xFF }, { 0x0D, 0x0F }, { 0xFF, 0xFF, 0x10, 0xFF }, { { 39071.0f, -8000.0f, -58159.0f }, { 32050.0f, -8000.0f, -58159.0f } } },
    { 0, 2, 0xFF, { 0xFF, 0xFF }, { 0x0E, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, { { 39071.0f, -8000.0f, -63158.0f }, { 32050.0f, -8000.0f, -63158.0f } } },
    { 1, 9, 0xFF, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0x0D, 0x0E, 0xFF, 0xFF }, { { 32050.0f, -8000.0f, -53163.0f }, { 32050.0f, -8000.0f, -58159.0f } } },
};

/* Where he can come up from below. */
static Vec Em35_way_pos[] = {
    { 35560.0f, -8000.0f, -53163.0f },
    { 36720.0f, -8000.0f, -58159.0f },
    { 36720.0f, -8000.0f, -63158.0f },
    { 30790.0f, -4000.0f, -68158.0f },
    { 40330.0f, -4000.0f, -68158.0f },
};

/* Which part takes whose place when a motion is mirrored: as a whole and as the upper half. */
static s16 Em35_parts_tbl[] = {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  21,
     22,  23,  24,  25,  26,  15,  16,  17,  18,  19,  20,  27,  32,  33,  34,  35,
     28,  29,  30,  31,  42,  43,  44,  45,  46,  47,  36,  37,  38,  39,  40,  41,
     50,  51,  48,  49,  52,  55,  56,  53,  54,  59,  60,  57,  58,  63,  64,  61,
     62,  67,  68,  65,  66,  71,  72,  69,  70,  76,  77,  78,  73,  74,  75,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

static s16 Em35_parts_tbl2[] = {
      0,   1,   2,   3,   4,  11,  12,  13,  14,  15,  16,   5,   6,   7,   8,   9,
     10,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  33,  34,
     35,  30,  21,  32,  42,  43,  44,  45,  46,  47,  36,  37,  38,  39,  40,  41,
     50,  51,  48,  49,  52,  55,  56,  53,  54,  64,  65,  61,  62,  63,  57,  58,
     59,  60,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

/* How hard his arms hit. */
static ATK_INFO Em35_atk[] = {
    { 400.0f, 8, 800, 0, 10 },
    { 400.0f, 8, 800, 0, 10 },
    { 400.0f, 8, 800, 0, 10 },
    { 400.0f, 8, 0, 0, 10 },
    { 500.0f, 8, 0, 0, 10 },
    { 300.0f, 8, 800, 0, 10 },
    { 300.0f, 8, 800, 0, 10 },
    { 500.0f, 8, 9999, 0, 10 },
    { 500.0f, 8, 800, 0, 10 },
    { 500.0f, 8, 800, 0, 10 },
    { 500.0f, 8, 800, 0, 10 },
    { 500.0f, 8, 800, 0, 10 },
    { 750.0f, 8, 800, 0, 10 },
};

static u8 em35ClothParts[] = { 0x12, 0x13, 0x14, 0x15, 0x16, 0x17 };
static u8 em35ClothParent[] = { 0xFF, 0x12, 0x13, 0x14, 0x15, 0x16 };
static u8 em35ClothChild[] = { 0x13, 0x14, 0x15, 0x16, 0x17, 0xFF };
static float em35ClothLimitAng[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 em35ClothParts2[] = { 0x19, 0x1A };
static u8 em35ClothParent2[] = { 0xFF, 0x19 };
static u8 em35ClothChild2[] = { 0x1A, 0xFF };
static float em35ClothLimitAng2[] = { 0.3f, 0.4f };
static float em35ClothResist2[] = { 0.8f, 0.8f };

CLOTH_AT em35ClothAt2[] = {
    { 0, 4, 4, 1.0f, 120.0f, { 0.0f, -100.0f, -30.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.3f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 5, 5, 1.0f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 11, 11, 1.0f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.7f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

static u8 em35ClothParts3[] = { 0x0B, 0x0C };
static u8 em35ClothParent3[] = { 0xFF, 0x0B };
static u8 em35ClothChild3[] = { 0x0C, 0xFF };
static float em35ClothLimitAng3[] = { 0.3f, 0.4f };
static float em35ClothResist3[] = { 0.8f, 0.8f };

CLOTH_AT em35ClothAt3[] = {
    { 0, 9, 9, 1.0f, 120.0f, { 0.0f, -100.0f, -30.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 8, 0.3f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 15, 15, 1.0f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 21, 21, 1.0f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 7, 8, 0.7f, 130.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

extern "C" void _prolog()
{
    EmInitFunc = Em35Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em35Init(cEm* em)
{
    new (em) cEm35;
}

void Em35DamageCk(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    cParts* parts;
    u32 near;
    int damage;
    float dist;
    Vec pos;
    Vec ang;

    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            if (wk->area_dmg_wait == 0) {
                wk->area_dmg_wait = 120;
                if (wk->flag & 8) {
                    return;
                }
                em->r_no[0] = 2;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                wk->head_dmg = 0;
                wk->dmg_sum = 0;
                return;
            }
            break;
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
    near = 0;
    if (em->dmg_info.yarare->dist2 < 36000000.0f) {
        near = 1;
    }
    damage = Em35GetDamage(em);
    LifeDownSet2(em, damage, 0, 0);
    parts = em->getPartsPtr(0);
    dist = SQ_DIST(&cam->pos, &parts->world);
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MINE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_ADA_RUGER:
    case WEP_WESKER_RUGER:
        EmDmBloodSet2(em, 0x2C, 0, 0, 0, 0);
        SndCall(8, 4, &em->pos, em->id, 0, em);
        break;
    case WEP_KNIFE:
        EmDmBloodSet2(em, 0x2C, 0x17, 0, 0, 0);
        SndCall(8, 4, &em->pos, em->id, 0, em);
        break;
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        EmDmBloodSet2(em, 0x2C, 0xA, 0, 0, 0);
        SndCall(8, 4, &em->pos, em->id, 0, em);
        if ((Rnd() & 3) == 0 && EmGetDmPos(em, &pos, &ang)) {
            EstSet(NULL, 0xFFFFFFFF, &pos, NULL, 0x2C, 0xB, 0, 0, NULL, NULL);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            if (dist < 16000000.0f) {
                EmDmBloodSet2(em, 0x2C, 2, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x2C, 1, 0, 0, 0);
            }
            SndCall(8, 6, &em->pos, em->id, 0, em);
        } else {
            EmDmBloodSet2(em, 0x2C, 0, 0, 0, 0);
            SndCall(8, 4, &em->pos, em->id, 0, em);
        }
        break;
    case WEP_KLAUSER_BLADE:
    default:
        if (dist < 16000000.0f) {
            EmDmBloodSet2(em, 0x2C, 2, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x2C, 1, 0, 0, 0);
        }
        SndCall(8, 6, &em->pos, em->id, 0, em);
        break;
    case WEP_GRE_LIGHT:
    case WEP_KLAUSER_GRE_LIGHT:
        if (!(wk->flag & 8)) {
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            wk->head_dmg = 0;
            wk->dmg_sum = 0;
        }
        return;
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    wk->dmg_sum += damage;
    if (Em35HeadHitCk(em)) {
        wk->head_dmg += damage;
        if (wk->head_dmg > 400) {
            wk->head_dmg = 0;
            wk->dmg_sum = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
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
    case WEP_MINE:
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
        if (!(wk->flag & 8) && wk->dmg_sum > 400 && !(wk->flag & 0x80)) {
            wk->dmg_sum = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (wk->flag & 8) {
            break;
        }
        if (near && Rnd() % 3 == 0 && !(wk->flag & 0x80)) {
            if (Rnd() & 7) {
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 2;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            wk->dmg_sum = 0;
        } else if (wk->dmg_sum > 400) {
            wk->dmg_sum = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_MAGNUM:
    case WEP_WESKER_GOVERNMENT:
        if (Rnd() & 3) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        wk->head_dmg = 0;
        wk->dmg_sum = 0;
        break;
    case WEP_KLAUSER_BLADE:
    default:
        em->r_no[0] = 2;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->head_dmg = 0;
        wk->dmg_sum = 0;
        break;
    }
}

/* The same for the upper half of him. */
void Em35DamageCk2(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    cParts* parts;
    u32 near;
    int damage;
    float dist;

    if (em->hp > 0 && !em->dmg_info.isDamage() && !(wk->flag & 0x20)) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            if (wk->area_dmg_wait == 0) {
                wk->area_dmg_wait = 120;
                LifeDownSet2(em, 300, 0, 0);
                if (em->hp <= 0) {
                    EmSetDie(em);
                    EmSetDieCnt(em);
                    em->r_no[0] = 2;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                em->r_no[0] = 2;
                em->r_no[1] = 5;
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
    if (em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN || em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 17;
    }
    near = 0;
    if (em->dmg_info.yarare->dist2 < 16000000.0f) {
        near = 1;
    }
    damage = Em35GetDamage(em);
    LifeDownSet2(em, damage, 0, 0);
    wk->dmg_sum += damage;
    parts = em->getPartsPtr(0);
    dist = SQ_DIST(&cam->pos, &parts->world);
    switch (em->dmg_info.kind) {
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            if (dist < 16000000.0f) {
                EmDmBloodSet2(em, 0x2C, 2, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x2C, 1, 0, 0, 0);
            }
            SndCall(8, 4, &em->pos, em->id, 0, em);
        } else {
            EmDmBloodSet2(em, 0x2C, 0, 0, 0, 0);
            SndCall(8, 4, &em->pos, em->id, 0, em);
        }
        break;
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_MINE:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        EmDmBloodSet2(em, 0x2C, 0, 0, 0, 0);
        SndCall(8, 4, &em->pos, em->id, 0, em);
        break;
    case WEP_KLAUSER_BLADE:
    default:
        if (dist < 16000000.0f) {
            EmDmBloodSet2(em, 0x2C, 2, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x2C, 1, 0, 0, 0);
        }
        SndCall(8, 4, &em->pos, em->id, 0, em);
        break;
    case WEP_GRE_LIGHT:
    case WEP_KLAUSER_GRE_LIGHT:
        break;
    }
    if (em->hp <= 0) {
        EmSetDie(em);
        EmSetDieCnt(em);
        em->r_no[0] = 2;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x20) {
        switch (em->dmg_info.kind) {
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near && Rnd() % 3 == 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_ADA_HK_SNIPER:
            if (Rnd() % 3 == 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case WEP_KLAUSER_BLADE:
        default:
            em->r_no[0] = 2;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_MINE:
        case WEP_MAGNUM:
        case WEP_KNIFE:
        case WEP_VP70:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_WESKER_RUGER:
        case WEP_WESKER_GOVERNMENT:
            break;
        }
    } else {
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_MINE:
        case WEP_KNIFE:
        case WEP_VP70:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_WESKER_RUGER:
            if (wk->dmg_sum > 400) {
                wk->dmg_sum = 0;
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (wk->dmg_sum > 400) {
                wk->dmg_sum = 0;
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (near && (Rnd() & 3) == 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_ADA_HK_SNIPER:
            if (wk->dmg_sum > 400) {
                wk->dmg_sum = 0;
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if ((Rnd() & 3) == 0) {
                em->r_no[0] = 2;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case WEP_KLAUSER_BLADE:
        default:
            em->r_no[0] = 2;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
    }
}

void cEm35::move()
{
    cEm35* em = this;
    EM35_WORK* wk = &em->wk;

    if (em->r_no[0] != 0) {
        switch (em->type) {
        case 0:
        default:
            Em35DamageCk(em);
            break;
        case 1:
            Em35DamageCk2(em);
            break;
        }
    }
    wk->flag &= ~0xFF;
    if (wk->wait_time) {
        wk->wait_time--;
    }
    if (wk->atk_wait) {
        wk->atk_wait--;
    }
    if (wk->area_dmg_wait) {
        wk->area_dmg_wait--;
    }
    Em35RouteCk(em);
    if (em->type == 1) {
        u8 no = Em35WayNo(&em->pos, 0);
        wk->way_no = no;
        if (no != 0xFF) {
            EM35_WAY* way = &Em35_way[no];
            wk->way_type = way->type;
        }
    }
    Em35_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    Em35NeckMove(em);
    Em35HeartMove(em);
    em->partsWorldCalc();
    Em35ClothMove(em);
    Em35ClothMove2(em);
    Em35ClothMove3(em);
    em->be_flag &= ~BE_CLOTH_RESET;
    EmAtCheck(em);
    em->atari_info.move();
    SatMgr.check(em, 0);
    if (em->hp > 0 && em->type == 0) {
        if (wk->se_wait) {
            wk->se_wait--;
        } else {
            SndCall(8, 8, &em->pos, em->id, 0, em);
            wk->se_wait = 60;
        }
    }
    if (em->hp > 0 && em->type == 1) {
        if (wk->eff_wait) {
            wk->eff_wait--;
        } else {
            cParts* parts = em->getPartsPtr(0x15);
            wk->eff_wait = 14;
            EstSet(NULL, 0xFFFFFFFF, &parts->world, NULL, 0x2C, 5, 0, 0, NULL, NULL);
        }
    }
    Em35ObjMove(em);
}

void Em35_R0_Init(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->type) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        wk->add_model = ModInfoMgr.create(DataAdr(em->motion_data, 6), DataAdr(em->motion_data, 5));
        if (wk->add_model) {
            em->addModel(wk->add_model);
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->motion_data, 7), DataAdr(em->motion_data, 5)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 2:
        if (em->modelInit(DataAdr(em->motion_data, 8), DataAdr(em->motion_data, 5)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    Em35ClothSet(em);
    Em35ClothSet2(em);
    Em35ClothSet3(em);
    if (em->type == 1) {
        em->parts_tbl = (s32)Em35_parts_tbl2;
    } else {
        em->parts_tbl = (s32)Em35_parts_tbl;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 5000.0f, 5000.0f, 5000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 3000.0f, 1, 0x2000, 10);
    em->state.setFlag(1);
    switch (em->type) {
    case 0:
    default:
        YarareInit(em, 0.0f, 0.0f, 0.0f, 300.0f, 150.0f, 1, 1);
        YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 10, 1);
        YarareAdd(em, &wk->yarare[1], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 3, 1);
        YarareAdd(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 4, 1);
        YarareAdd(em, &wk->yarare[3], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 5, 1);
        YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 6, 1);
        YarareAdd(em, &wk->yarare[5], 0.0f, 0.0f, 0.0f, 300.0f, 300.0f, 7, 1);
        YarareAdd(em, &wk->yarare[6], -300.0f, 0.0f, 0.0f, 150.0f, 400.0f, 0x12, 3);
        YarareAdd(em, &wk->yarare[7], -300.0f, 0.0f, 0.0f, 170.0f, 300.0f, 0x13, 3);
        YarareAdd(em, &wk->yarare[8], 20.0f, -400.0f, 0.0f, 200.0f, 400.0f, 0x18, 1);
        YarareAdd(em, &wk->yarare[9], 0.0f, 0.0f, 0.0f, 170.0f, 300.0f, 0x19, 3);
        YarareAdd(em, &wk->yarare[10], -20.0f, -300.0f, 0.0f, 220.0f, 300.0f, 0x1D, 1);
        YarareAdd(em, &wk->yarare[11], -20.0f, -400.0f, 0.0f, 200.0f, 400.0f, 0x1E, 1);
        YarareAdd(em, &wk->yarare[12], 20.0f, -300.0f, 0.0f, 220.0f, 300.0f, 0x21, 1);
        YarareAdd(em, &wk->yarare[13], 20.0f, -400.0f, 0.0f, 200.0f, 400.0f, 0x22, 1);
        YarareAdd(em, &wk->yarare[14], 20.0f, 0.0f, 0.0f, 200.0f, 50.0f, 0x4B, 1);
        YarareAdd(em, &wk->yarare[15], 20.0f, 0.0f, 0.0f, 200.0f, 50.0f, 0x4E, 1);
        YarareAdd(em, &wk->yarare[16], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x2B, 1);
        YarareAdd(em, &wk->yarare[17], 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x2C, 1);
        YarareAdd(em, &wk->yarare[18], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x2D, 1);
        YarareAdd(em, &wk->yarare[19], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x2E, 1);
        YarareAdd(em, &wk->yarare[20], 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x2F, 1);
        YarareAdd(em, &wk->yarare[21], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x25, 1);
        YarareAdd(em, &wk->yarare[22], 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x26, 1);
        YarareAdd(em, &wk->yarare[23], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x27, 1);
        YarareAdd(em, &wk->yarare[24], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x28, 1);
        YarareAdd(em, &wk->yarare[25], 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x29, 1);
        break;
    case 1:
        YarareInit(em, 0.0f, 0.0f, 0.0f, 300.0f, 150.0f, 1, 1);
        YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 5, 1);
        YarareAdd(em, &wk->yarare[1], 0.0f, 0.0f, 0.0f, 200.0f, 150.0f, 0x12, 1);
        YarareAdd(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 200.0f, 150.0f, 0x13, 1);
        YarareAdd(em, &wk->yarare[3], 0.0f, 0.0f, 0.0f, 200.0f, 150.0f, 0x14, 1);
        YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 200.0f, 150.0f, 0x15, 1);
        YarareAdd(em, &wk->yarare[5], 0.0f, 0.0f, 0.0f, 300.0f, 300.0f, 2, 1);
        YarareAdd(em, &wk->yarare[6], -300.0f, 0.0f, 0.0f, 150.0f, 400.0f, 8, 3);
        YarareAdd(em, &wk->yarare[7], -300.0f, 0.0f, 0.0f, 170.0f, 300.0f, 9, 3);
        YarareAdd(em, &wk->yarare[8], 20.0f, -400.0f, 0.0f, 200.0f, 400.0f, 0xE, 1);
        YarareAdd(em, &wk->yarare[9], 0.0f, 0.0f, 0.0f, 170.0f, 300.0f, 0xF, 3);
        YarareAdd(em, &wk->yarare[10], 20.0f, 0.0f, 0.0f, 200.0f, 50.0f, 0x20, 1);
        YarareAdd(em, &wk->yarare[11], 20.0f, 0.0f, 0.0f, 200.0f, 50.0f, 0x23, 1);
        YarareAdd(em, &wk->yarare[12], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x2B, 1);
        YarareAdd(em, &wk->yarare[13], 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x2C, 1);
        YarareAdd(em, &wk->yarare[14], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x2D, 1);
        YarareAdd(em, &wk->yarare[15], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x2E, 1);
        YarareAdd(em, &wk->yarare[16], 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x2F, 1);
        YarareAdd(em, &wk->yarare[17], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x25, 1);
        YarareAdd(em, &wk->yarare[18], 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x26, 1);
        YarareAdd(em, &wk->yarare[19], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x27, 1);
        YarareAdd(em, &wk->yarare[20], 0.0f, 0.0f, 0.0f, 200.0f, 200.0f, 0x28, 1);
        YarareAdd(em, &wk->yarare[21], 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x29, 1);
        break;
    }
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->motion_data, 9), 0x2C, ESP_DATALOAD_FLG_0);
    wk->eff_kind = EspPullCoreKind();
    wk->flag = 0;
    wk->neck_ang = 0.0f;
    wk->wait_time = 0;
    wk->atk_wait = 300;
    wk->head_dmg = 0;
    wk->dmg_sum = 0;
    wk->se_wait = 60;
    wk->heart_ang = 0.0f;
    wk->voice_id = 0;
    Em35ObjSet(em);
    em->setStatus(EM_STATUS_5);
    em->setStatus(EM_STATUS_9);
    switch (em->set_no) {
    case 0:
    default:
        switch (em->type) {
        case 0:
        default:
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 3, 1, wk->eff_kind, em, NULL);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 8, 1, wk->eff_kind, em, NULL);
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 1, 0);
            MotionMove(em, NULL);
            break;
        case 1:
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 4, 1, wk->eff_kind, em, NULL);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 9, 1, wk->eff_kind, em, NULL);
            em->atari_info.off();
            em->r_no[0] = 1;
            em->r_no[1] = 0xF;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 72), NULL, 0, 1, 0);
            MotionMove(em, NULL);
            break;
        }
        break;
    case 1:
        switch (em->type) {
        case 0:
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            em->clearStatus(EM_STATUS_9);
            MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 0, 1, 0);
            MotionMove(em, NULL);
            break;
        case 1:
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 4, 1, wk->eff_kind, em, NULL);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 9, 1, wk->eff_kind, em, NULL);
            em->atari_info.off();
            em->r_no[0] = 1;
            em->r_no[1] = 0x1F;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 136), NULL, 0, 1, 0);
            MotionMove(em, NULL);
            break;
        }
        break;
    }
    Em35_R0_Move(em);
}

void Em35_R0_Move(cEm35* em)
{
    Em35_R1_tbl[em->r_no[1] * 2](em);
    Em35_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em35_R1_ck_none(cEm35* em)
{
}

/* The end of the first half: he falls and does not get up. */
void Em35_R1_0E(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (pG->room_no == 0x11F) {
            Vec ofs;

            em->ang.y = PI;
            em->pos.x = 36500.0f;
            em->pos.y = -8000.0f;
            em->pos.z = -57970.0f;
            RotMatrix(em->mat, em->ang);
            TransMatrix(em->mat, em->pos);
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = -243.39f;
            PSMTXMultVec(em->mat, &ofs, &em->pos);
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 70), EmMotion(em, 71), 0, 1, 0);
        em->hp = 0;
        em->clearStatus(EM_STATUS_5);
        em->atari_info.off();
        wk->timer = 0;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x18, 1, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            if (wk->timer) {
                wk->timer--;
            } else {
                wk->timer = 3;
                SndCall(8, 0xC, &em->pos, em->id, 0, em);
            }
        }
        if (MotionMove(em, NULL)) {
            EffectEspDelete(1, wk->eff_kind, em, NULL);
            EffectEspgenDelete(1, wk->eff_kind, em);
            EffectEfmDelete(1, wk->eff_kind, em);
            em->r_no[2]++;
        }
        break;
    }
}

/* The begin of the second half: the upper body tears itself off. */
void Em35_R1_1F(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (pG->room_no == 0x11F) {
            Vec ofs;

            em->ang.y = PI;
            em->pos.x = 36500.0f;
            em->pos.y = -8000.0f;
            em->pos.z = -57970.0f;
            RotMatrix(em->mat, em->ang);
            TransMatrix(em->mat, em->pos);
            ofs.x = 267.97f;
            ofs.y = 0.0f;
            ofs.z = -96.05f;
            PSMTXMultVec(em->mat, &ofs, &em->pos);
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 136), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x40;
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->timer = 90;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x40;
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 137), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x40;
        if (MotionMove(em, NULL)) {
            wk->flag &= ~0x40;
            em->be_flag |= BE_CLOTH_RESET;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 4, 1, wk->eff_kind, em, NULL);
            Em35WayAct(em);
        }
        break;
    }
}

/* Stands. */
void Em35_R1_00(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = (em->motion.flag & 0x40) ? 0x45 : 5;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, flag, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->dmg_info.isDamage()) {
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em35DropAtkCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist > 25000000.0f) {
            wk->wait_time = 0;
        }
        if (wk->wait_time) {
            break;
        }
        if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->target_ang > RAD(60.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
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
}

/* Walks to the player. */
void Em35_R1_01(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    u32 flag;
    u8 rnd;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = (em->motion.flag & 0x40) ? 0x45 : 5;
        if (em->pl_dist > 49000000.0f) {
            switch (em->r_no[3]) {
            case 0:
            default:
                MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 14), 10, flag, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 14), 10, flag, 0);
                break;
            case 2:
                MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 14), 10, flag, 76);
                break;
            case 3:
                MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 14), 10, flag, 0);
                break;
            }
        } else {
            switch (em->r_no[3]) {
            case 0:
            default:
                MotionSetCore(em, &em->motion, EmMotion(em, 11), EmMotion(em, 12), 10, flag, 0);
                break;
            case 1:
                MotionSetCore(em, &em->motion, EmMotion(em, 11), EmMotion(em, 12), 10, flag, 0);
                break;
            case 2:
                MotionSetCore(em, &em->motion, EmMotion(em, 11), EmMotion(em, 12), 10, flag, 93);
                break;
            case 3:
                MotionSetCore(em, &em->motion, EmMotion(em, 11), EmMotion(em, 12), 10, flag, 0);
                break;
            }
        }
        wk->work1 = (u8)(Rnd() % 3);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(2.8125f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (em->pos.y + 2000.0f < pPL->pos.y) {
            if (em->pl_dist < 16000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        } else {
            if (wk->pl_ang < RAD(30.0f) && em->pl_dist > 4000000.0f && em->pl_dist < 12250000.0f && wk->atk_wait == 0) {
                if (pG->pl_life <= 900 && (Rnd() & 1)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                rnd = Rnd() % 3;
                switch (rnd) {
                case 0:
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 1:
                    em->r_no[0] = 1;
                    em->r_no[1] = 5;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 2:
                    em->r_no[0] = 1;
                    em->r_no[1] = 6;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                break;
            }
            if (wk->work1) {
                if (em->pl_dist < 2250000.0f && wk->pl_ang < RAD(45.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                }
                if (Em35PlBackCk(em) && em->pl_dist < 12250000.0f && wk->pl_ang < RAD(45.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            } else {
                if (wk->pl_ang < RAD(60.0f)) {
                    if (em->pl_dist < 6250000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                    if (Em35PlBackCk(em) && em->pl_dist < 12250000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
            }
            if (wk->pl_ang > RAD(120.0f) && em->pl_dist < 6250000.0f && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        Em35DropAtkCk(em);
        break;
    }
}

/* Comes with long steps. */
void Em35_R1_02(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    u32 flag;
    u8 rnd;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = (em->motion.flag & 0x40) ? 0x45 : 5;
        if (wk->target_dist > 81000000.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 66), EmMotion(em, 67), 10, flag, 0);
            em->r_no[3] = 1;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 68), EmMotion(em, 69), 10, flag, 0);
            em->r_no[3] = 0;
        }
        wk->work1 = (u8)(Rnd() % 3);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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
        if (em->motion.seq_flag & 4) {
            if (wk->pl_ang < RAD(30.0f) && em->pl_dist > 4000000.0f && em->pl_dist < 12250000.0f && wk->atk_wait == 0) {
                if (pG->pl_life <= 900 && (Rnd() & 1)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                rnd = Rnd() % 3;
                switch (rnd) {
                case 0:
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 1:
                    em->r_no[0] = 1;
                    em->r_no[1] = 5;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                case 2:
                    em->r_no[0] = 1;
                    em->r_no[1] = 6;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                break;
            }
            if (wk->work1) {
                if (em->pl_dist < 2250000.0f && wk->pl_ang < RAD(45.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    break;
                }
                if (Em35PlBackCk(em) && em->pl_dist < 12250000.0f && wk->pl_ang < RAD(45.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            } else {
                if (wk->pl_ang < RAD(60.0f)) {
                    if (em->pl_dist < 6250000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                    if (Em35PlBackCk(em) && em->pl_dist < 12250000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 4;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
            }
            if (wk->pl_ang > RAD(120.0f) && em->pl_dist < 6250000.0f && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (em->motion.seq_flag & 1) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x1C, 0, 0, em, NULL);
        }
        if (em->motion.seq_flag & 2) {
            if (em->r_no[3]) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x1D, 0, 0, em, NULL);
            } else {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x1E, 0, 0, em, NULL);
            }
        }
        break;
    }
}

/* Turns round. */
void Em35_R1_03(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    u32 flag;

    switch (em->r_no[2]) {
    case 0:
        flag = (em->motion.flag & 0x40) ? 0x41 : 1;
        if (wk->target_ang > RAD(130.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 16), 10, flag, 0);
            em->r_no[3] = 1;
        } else if (wk->target_ang_dir < 0.0f) {
            if (flag & 0x40) {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 10, flag, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, flag, 0);
            }
            em->r_no[3] = 2;
        } else {
            if (flag & 0x40) {
                MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, flag, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 10, flag, 0);
            }
            em->r_no[3] = 3;
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 8) {
            wk->flag |= 0x10;
        }
        if (MotionMove(em, NULL)) {
            if (em->pl_dist < 2250000.0f && wk->pl_ang < RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                break;
            }
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em35DropAtkCk(em)) {
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Strikes with one arm. */
void Em35_R1_04(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->pl_ang_dir < 0.0f) {
            em->r_no[3] = 0;
            if (wk->pl_ang < RAD(90.0f)) {
                MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 26), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 27), EmMotion(em, 28), 10, 1, 0);
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x13, 0, 0, em, NULL);
            }
        } else {
            em->r_no[3] = 1;
            if (wk->pl_ang < RAD(90.0f)) {
                MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 26), 10, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 27), EmMotion(em, 28), 10, 0x41, 0);
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x13, 0, 0, em, NULL);
            }
        }
        wk->timer = 30;
        wk->work0 = 8;
        wk->timer2 = 60;
        wk->atk_hit = 0;
        wk->avoid = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer2) {
            wk->timer2--;
            wk->flag |= 0x80;
        }
        if (MotionMove(em, NULL)) {
            if (!wk->atk_hit) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                wk->wait_time = 90;
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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
        if ((em->motion.seq_flag & 4) && wk->pl_ang < RAD(90.0f) && em->pl_dist < 25000000.0f) {
            ActBtn.set(ACTION_TYPE_CROUCH, SCE_PRIORITY_11, (void*)Em35ActAvoid, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
        if (em->motion.seq_flag & 1) {
            if (em->r_no[3] == 0) {
                Em35AtkHitCk(em, 0, 0x11);
                Em35AtkHitCk(em, 0, 0x12);
                Em35AtkHitCk(em, 0, 0x13);
                Em35AtkHitCk(em, 0, 0x14);
                Em35AtkHitCk(em, 0, 0x2C);
                Em35AtkHitCk(em, 0, 0x2D);
                Em35AtkHitCk(em, 0, 0x2E);
                Em35AtkHitCk(em, 0, 0x2F);
            } else {
                Em35AtkHitCk(em, 1, 0x17);
                Em35AtkHitCk(em, 1, 0x18);
                Em35AtkHitCk(em, 1, 0x19);
                Em35AtkHitCk(em, 1, 0x1A);
                Em35AtkHitCk(em, 1, 0x26);
                Em35AtkHitCk(em, 1, 0x27);
                Em35AtkHitCk(em, 1, 0x28);
                Em35AtkHitCk(em, 1, 0x29);
            }
        }
        break;
    }
}

/* Reaches for the player with both arms. */
void Em35_R1_ck_06(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->motion.seq_flag & 1) {
        Em35AtkHitCk(em, 3, 0x11);
        Em35AtkHitCk(em, 3, 0x12);
        Em35AtkHitCk(em, 3, 0x13);
        Em35AtkHitCk(em, 3, 0x14);
        Em35AtkHitCk(em, 3, 0x2C);
        Em35AtkHitCk(em, 3, 0x2D);
        Em35AtkHitCk(em, 3, 0x2E);
        Em35AtkHitCk(em, 3, 0x2F);
        if (wk->atk_hit) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->motion.seq_flag & 2) {
        Em35AtkHitCk(em, 3, 0x17);
        Em35AtkHitCk(em, 3, 0x18);
        Em35AtkHitCk(em, 3, 0x19);
        Em35AtkHitCk(em, 3, 0x1A);
        Em35AtkHitCk(em, 3, 0x26);
        Em35AtkHitCk(em, 3, 0x27);
        Em35AtkHitCk(em, 3, 0x28);
        Em35AtkHitCk(em, 3, 0x29);
        if (wk->atk_hit) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

void Em35_R1_06(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 24), 10, 1, 0);
        wk->atk_wait = 450;
        wk->atk_hit = 0;
        wk->avoid = 0;
        wk->work1 = 0;
        wk->timer2 = 60;
        em->r_no[2]++;
    case 1:
        if (wk->timer2) {
            wk->timer2--;
            wk->flag |= 0x80;
        }
        if (MotionMove(em, NULL)) {
            if (!wk->atk_hit) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                wk->wait_time = 90;
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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
        if (wk->avoid) {
            wk->work1 = 1;
        }
        if ((em->motion.seq_flag & 4) && wk->pl_ang < RAD(90.0f) && em->pl_dist < 25000000.0f) {
            ActBtn.set(ACTION_TYPE_CROUCH, SCE_PRIORITY_11, (void*)Em35ActAvoid, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
        if ((em->motion.seq_flag & 0x10) && !wk->atk_hit && wk->pl_ang < RAD(90.0f) && em->pl_dist < 25000000.0f) {
            if (wk->work1) {
                ActBtn.set(ACTION_TYPE_CROUCH, SCE_PRIORITY_11, (void*)Em35ActAvoid, em, 2, ActionButton::BTN_A_B, ACTION_FUNC_TYPE_CALL, NULL);
            } else {
                ActBtn.set(ACTION_TYPE_CROUCH, SCE_PRIORITY_11, (void*)Em35ActAvoid, em, 1, ActionButton::BTN_A_B, ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        break;
    }
}

/* Has the player and squeezes him. */
void Em35_R1_07(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em35StartPosSet(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 55), 5, 1, 0);
        PlSetFace(1);
        SetPlDamage(em, Em35PlCatch_00);
        PlSetDamageSe(0);
        PlGachaInit();
        em->dmg_info.set(0, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x1F, 0, 0, em, NULL);
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x22, 0, 0, pPL, NULL);
        wk->timer = 145;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->motion.seq_flag & 2) {
            PlGachaMove();
            LifeDownSet2(pPL, 10, 0, 1);
            if ((em->motion.seq_flag & 4) && PlGachaGet() > 50) {
                em->r_no[2] = 2;
                break;
            }
            if (em->motion.seq_flag & 1) {
                pG->pl_life = 0;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x20, 0, 0, em, NULL);
                EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x23, 0, 0, pPL, NULL);
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 0, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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
    em->catch_pos = em->pos;
}

void Em35PlCatch_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0: {
        Vec ofs;

        pl->atari_info.flag &= ~0x300;
        ofs.x = -101.81f;
        ofs.y = 0.0f;
        ofs.z = 3473.71f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 147), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->dmg_info.set(0, 0);
        pl->r_no[2]++;
    }
    case 1:
        MotionMove(pl, NULL);
        pl->r_no[2] = pl->catch_em->r_no[2];
        if (*(u16*)pPL->catch_em->r_no != 0x701) {
            SndStop(pl->work0, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.seq_frame > 72.7f && pl->motion.seq_frame < 73.3f) {
            pl->work0 = SndCall(8, 0x4B, &pl->pos, pl->catch_em->id, 0, pl);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        if (pl->motion.seq_frame > 157.7f && pl->motion.seq_frame < 158.3f) {
            pl->work0 = SndCall(8, 0x4D, &pl->pos, pl->catch_em->id, 0, pl);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        break;
    case 2: {
        Vec ofs;

        ofs.x = 30.01f;
        ofs.y = 0.0f;
        ofs.z = 244.65f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 148), NULL, 0, 1, 0);
        SndStop(pl->work0, 0);
        SndCall(1, 0x3D, &pPL->pos, pPL->id, 0, pPL);
        pl->r_no[2]++;
    }
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (*(u16*)pPL->catch_em->r_no != 0x701) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

/* The button to get out of the way was pressed. */
void Em35ActAvoid(cEm* e)
{
    cEm35* em = (cEm35*)e;
    EM35_WORK* wk = &em->wk;

    wk->avoid = 1;
    SetPlDamage(em, Em35PlAvoid_00);
    GameAddPoint(LVADD_9);
}

void Em35PlAvoid_00(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 154), NULL, 3, 1, 0);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        pl->dmg_info.set(0, 30);
        GameAddPoint(LVADD_11);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* The player stands above him: reaches up. */
void Em35_R1_0B(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    float ang;
    float abs_ang;

    switch (em->r_no[2]) {
    case 0:
        wk->atk_hit = 0;
        ang = GetXZAngle(&em->pos, &pPL->pos);
        abs_ang = ABSF(ang);
        if (ang < 0.0f) {
            wk->dest_ang = RAD(-90.0f);
        } else {
            wk->dest_ang = RAD(90.0f);
        }
        if (abs_ang < RAD(45.0f)) {
            wk->dest_ang = 0.0f;
        }
        if (abs_ang > RAD(135.0f)) {
            wk->dest_ang = PI;
        }
        if (Muku2(wk->dest_ang, ang, PI) < 0.0f) {
            em->r_no[3] = 1;
            MotionSetCore(em, &em->motion, EmMotion(em, 38), EmMotion(em, 39), 10, 0x41, 0);
        } else {
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 38), EmMotion(em, 39), 10, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku2(em->ang.y, wk->dest_ang, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (wk->pl_ang < RAD(45.0f) && (Rnd() & 1)) {
            if (em->r_no[3]) {
                MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 1, 0);
            }
        } else {
            if (em->r_no[3]) {
                MotionSetCore(em, &em->motion, EmMotion(em, 40), EmMotion(em, 41), 10, 0x41, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 40), EmMotion(em, 41), 10, 1, 0);
            }
        }
        SndCall(8, 0x66, &em->pos, em->id, 0, em);
        wk->timer = 10;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (!wk->atk_hit) {
                GameAddPoint(LVADD_11);
            }
            em->r_no[2]++;
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em35AtkHitCk(em, 5, 0x2C);
            Em35AtkHitCk(em, 5, 0x2D);
            Em35AtkHitCk(em, 5, 0x2E);
            Em35AtkHitCk(em, 5, 0x2F);
            Em35AtkHitCk(em, 6, 0x26);
            Em35AtkHitCk(em, 6, 0x27);
            Em35AtkHitCk(em, 6, 0x28);
            Em35AtkHitCk(em, 6, 0x29);
        }
        break;
    case 4:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 43), 10, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 42), EmMotion(em, 43), 10, 1, 0);
        }
        wk->timer = 10;
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (wk->atk_hit) {
                wk->wait_time = 150;
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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

void Em35PlDamage_00(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 146), NULL, 3, 1, 0);
        pl->atari_info.off();
        if (pG->pl_life > 0) {
            PlSetDamageSe(0);
        } else {
            PlSetDamageSe(13);
        }
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x16, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL) && pG->pl_life > 0) {
            pl->atari_info.on();
            pPL->setRno(1, 0, 10, 0);
            break;
        }
        if (pl->motion.seq_frame > 39.7f && pl->motion.seq_frame < 40.3f) {
            SndCall(5, 5, &pPL->pos, pPL->id, 0, pPL);
            SndCall(1, 0x12, &pPL->pos, pPL->id, 0, pPL);
            SndCall(1, 7, &pPL->pos, pPL->id, 0, pPL);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* Runs into the player with both arms. */
void Em35_R1_05(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 29), EmMotion(em, 30), 10, 1, 0);
        wk->timer = 15;
        wk->atk_hit = 0;
        wk->atk_wait = 450;
        wk->timer2 = 60;
        em->r_no[2]++;
    case 1:
        if (wk->timer2) {
            wk->timer2--;
            wk->flag |= 0x80;
        }
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if ((em->motion.seq_flag & 4) && wk->pl_ang < RAD(90.0f) && em->pl_dist < 64000000.0f) {
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em35ActAvoid2, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
        if (em->motion.seq_flag & 0x20) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x12, 0, 0, em, NULL);
        }
        if (MotionMove(em, NULL)) {
            if (!wk->atk_hit) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                wk->wait_time = 90;
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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
            Em35AtkHitCk(em, 2, 0x11);
            Em35AtkHitCk(em, 2, 0x12);
            Em35AtkHitCk(em, 2, 0x13);
            Em35AtkHitCk(em, 2, 0x14);
            Em35AtkHitCk(em, 2, 0x2C);
            Em35AtkHitCk(em, 2, 0x2D);
            Em35AtkHitCk(em, 2, 0x2E);
            Em35AtkHitCk(em, 2, 0x2F);
            Em35AtkHitCk(em, 2, 0x17);
            Em35AtkHitCk(em, 2, 0x18);
            Em35AtkHitCk(em, 2, 0x19);
            Em35AtkHitCk(em, 2, 0x1A);
            Em35AtkHitCk(em, 2, 0x26);
            Em35AtkHitCk(em, 2, 0x27);
            Em35AtkHitCk(em, 2, 0x28);
            Em35AtkHitCk(em, 2, 0x29);
        }
        break;
    }
}

/* Pushes the player away. */
void Em35_R1_08(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 44), EmMotion(em, 45), 10, 1, 0);
        wk->timer = 15;
        wk->work0 = 30;
        wk->atk_hit = 0;
        wk->atk_wait = 450;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->target_route, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->atk_hit) {
                if (em->pl_dist < 2250000.0f && wk->pl_ang < RAD(45.0f) && (Rnd() & 1)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (em->pl_dist < 12250000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (wk->target_ang > RAD(60.0f)) {
                if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 4;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->target_ang > RAD(60.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 3;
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
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em35AtkHitCk(em, 4, 0x11);
            Em35AtkHitCk(em, 4, 0x12);
            Em35AtkHitCk(em, 4, 0x13);
            Em35AtkHitCk(em, 4, 0x14);
            Em35AtkHitCk(em, 4, 0x2C);
            Em35AtkHitCk(em, 4, 0x2D);
            Em35AtkHitCk(em, 4, 0x2E);
            Em35AtkHitCk(em, 4, 0x2F);
            Em35AtkHitCk(em, 4, 0x17);
            Em35AtkHitCk(em, 4, 0x18);
            Em35AtkHitCk(em, 4, 0x19);
            Em35AtkHitCk(em, 4, 0x1A);
            Em35AtkHitCk(em, 4, 0x26);
            Em35AtkHitCk(em, 4, 0x27);
            Em35AtkHitCk(em, 4, 0x28);
            Em35AtkHitCk(em, 4, 0x29);
        }
        break;
    }
}

void Em35PlDamage_01(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 145), NULL, 3, 1, 0);
        pl->dmg_info.time = 30;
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

/* Runs his arm through the player. */
void Em35_R1_ck_09(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (em->motion.seq_flag & 1) {
        Em35AtkHitCk(em, 7, 0x2C);
        Em35AtkHitCk(em, 7, 0x2D);
        Em35AtkHitCk(em, 7, 0x2E);
        Em35AtkHitCk(em, 7, 0x2F);
        if (wk->atk_hit) {
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
            em->dmg_info.set(0, 2);
            em->r_no[0] = 1;
            em->r_no[1] = 0xA;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

void Em35_R1_09(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    float ang;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 34), EmMotion(em, 35), 10, 1, 0);
        wk->timer = 40;
        wk->atk_hit = 0;
        wk->atk_wait = 450;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x80;
        if (wk->timer) {
            wk->timer--;
            ang = em->ang.y + Muku(&em->pos, &pPL->pos, em->ang.y, PI) + RAD(3.0f);
            ang = LIMIT_ANGLE(ang);
            em->ang.y += Muku2(em->ang.y, ang, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 36), EmMotion(em, 37), 10, 1, 0);
        wk->timer = 10;
        wk->atk_hit = 0;
        wk->atk_wait = 450;
        wk->timer2 = 60;
        em->r_no[2]++;
    case 3:
        if (wk->timer2) {
            wk->timer2--;
            wk->flag |= 0x80;
        }
        if (wk->timer) {
            wk->timer--;
            ang = em->ang.y + Muku(&em->pos, &pPL->pos, em->ang.y, PI) + RAD(3.0f);
            ang = LIMIT_ANGLE(ang);
            em->ang.y += Muku2(em->ang.y, ang, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (em->motion.seq_flag & 4) {
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em35ActAvoid2, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (wk->atk_hit) {
                wk->wait_time = 90;
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Has the player on his arm. */
void Em35_R1_0A(cEm35* em)
{
    em->dmg_info.set(0, 10);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 64), EmMotion(em, 65), 0, 1, 0);
        PlSetFace(1);
        SetPlDamage(em, Em35PlCatch_01);
        PlSetDamageSe(13);
        em->r_no[2]++;
    case 1:
        em->dmg_info.set(0, 2);
        MotionMove(em, NULL);
        break;
    }
    em->catch_pos = em->pos;
}

void Em35PlCatch_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0: {
        Vec ofs;

        pl->atari_info.flag &= ~0x300;
        ofs.x = 755.75f;
        ofs.y = 0.0f;
        ofs.z = 2621.64f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 144), NULL, 0, 1, 0);
        pl->work0 = 100;
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x10, 0, 0, pl, NULL);
        pl->r_no[2]++;
    }
    case 1:
        if (pl->work0) {
            pl->work0--;
            if (pl->work0 == 0) {
                pG->pl_life = 0;
            }
        }
        MotionMove(pl, NULL);
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

void Em35ActAvoid2(cEm* e)
{
    SetPlDamage(e, Em35PlAvoid_01);
    GameAddPoint(LVADD_9);
}

void Em35PlAvoid_01(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0:
        if (Muku(&pl->pos, &pl->catch_em->pos, pl->ang.y, PI) < 0.0f) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 152), EmMotion(pl, 153), 3, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 152), EmMotion(pl, 153), 3, 0x41, 0);
        }
        GameAddPoint(LVADD_11);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->work0 = 50;
        pl->work1 = 15;
        pl->r_no[2]++;
    case 1:
        Em35PlAvoidCamera((cEm35*)pl->catch_em);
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
        } else {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* Looks at the player from the front. */
void Em35PlAvoidCamera(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    Vec hit;
    Vec d;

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
        PSVECSubtract(&hit, &wk->camera.target, &d);
        float len = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z) - 250.0f;
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, len);
        PSVECAdd(&wk->camera.target, &d, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SquareDistance(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

void Em35PlDamage_02(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 151), NULL, 3, 1, 0);
        pl->atari_info.flag &= ~0x200;
        if (pG->pl_life > 0) {
            PlSetDamageSe(0);
        } else {
            PlSetDamageSe(13);
        }
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x11, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        Em35PlDamageCamera((cEm35*)pl->catch_em);
        if (MotionMove(pl, NULL) && pG->pl_life > 0) {
            pPL->setRno(1, 0, 10, 0);
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* Looks down at the player from behind. */
void Em35PlDamageCamera(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    cParts* parts;
    Vec pos;

    wk->camera.fovy = cam->fovy;
    pos.x = 0.0f;
    pos.y = 3000.0f;
    pos.z = -3000.0f;
    PSMTXMultVec(pPL->mat, &pos, &pos);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 0.1f);
    parts = pPL->getPartsPtr(0);
    PosToPos(&cam->target, &parts->world, &wk->camera.target, 0.3f);
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SquareDistance(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

/* Takes the player by the neck. */
void Em35_R1_ck_0C(cEm35* em)
{
    if (em->hp <= 0) {
        return;
    }
    if ((em->motion.seq_flag & 2) && Em35CatchCk(em)) {
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        if (em->motion.flag & 0x40) {
            *(u32*)em->r_no = 0x01000D01;
        } else {
            *(u32*)em->r_no = 0xD01;
        }
    }
}

void Em35_R1_0C(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->pl_ang_dir < 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 10, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 10, 0x41, 0);
        }
        wk->timer2 = 45;
        em->r_no[2]++;
    case 1:
        if (wk->timer2) {
            wk->timer2--;
            wk->flag |= 0x80;
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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

void Em35_R1_0D(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.offSca();
        Em35StartPosSet(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 52), EmMotion(em, 53), 5, 1, 0);
        PlSetFace(1);
        SetPlDamage(em, Em35PlCatch_02);
        PlSetDamageSe(0);
        wk->timer = 15;
        wk->work0 = 40;
        PlGachaInit();
        em->dmg_info.set(0, 0);
        em->r_no[2]++;
    case 1:
        PlGachaMove();
        if (em->motion.seq_flag & 1) {
            LifeDownSet2(pPL, 250, 0, 1);
            SndCall(5, 5, &pPL->pos, pPL->id, 0, pPL);
            SndCall(1, 0x12, &pPL->pos, pPL->id, 0, pPL);
            SndCall(1, 7, &pPL->pos, pPL->id, 0, pPL);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        if (MotionMove(em, NULL)) {
            if (PlGachaGet() < 50 || pG->pl_life <= 1) {
                em->r_no[2] = 4;
            } else {
                em->r_no[2] = 2;
            }
            break;
        }
        if (em->motion.seq_frame > 99.7f && em->motion.seq_frame < 100.3f) {
            if (PlGachaGet() < 50 || pG->pl_life <= 1) {
                em->r_no[2] = 4;
            } else {
                em->r_no[2] = 2;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 63), 0, 1, 0);
        em->atari_info.onSca();
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 60), EmMotion(em, 61), 0, 1, 0);
        em->atari_info.onSca();
        LifeDownSet2(pPL, 500, 0, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            wk->wait_time = 90;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    em->catch_pos = em->pos;
}

void Em35PlCatch_02(cPlayer* pl)
{
    Vec ofs;

    STA_ON(STATUS_FLAG_30);
    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.flag &= ~0x300;
        pl->atari_info.offSca();
        ofs.x = -61.37f;
        ofs.y = 0.0f;
        ofs.z = 1774.91f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 140), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2C, 0xE, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        pl->r_no[2] = pl->catch_em->r_no[2];
        if (*(u16*)pPL->catch_em->r_no != 0xD01) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 2:
        ofs.x = -406.3f;
        ofs.y = 0.0f;
        ofs.z = 1014.0f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 143), NULL, 0, 1, 0);
        SndCall(1, 0x3D, &pPL->pos, pPL->id, 0, pPL);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (*(u16*)pPL->catch_em->r_no != 0xD01) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 4:
        ofs.x = -406.3f;
        ofs.y = 0.0f;
        ofs.z = 1014.0f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->catch_em->mat, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 142), NULL, 0, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2C, 0xF, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 5:
        pl->dmg_info.set(0, 2);
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                pl->r_no[2]++;
            }
            break;
        }
        if (pl->motion.seq_frame > 38.7f && pl->motion.seq_frame < 39.3f) {
            SndCall(8, 0x13, &pPL->pos, pl->catch_em->id, 0, pPL);
            SndCall(8, 0x58, &pl->pos, pl->catch_em->id, 0, pl);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        if (pl->motion.seq_frame > 77.7f && pl->motion.seq_frame < 78.3f) {
            SndCall(8, 0x14, &pPL->pos, pl->catch_em->id, 0, pPL);
            SndCall(8, 0x59, &pl->pos, pl->catch_em->id, 0, pl);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
            if (pG->pl_life <= 0) {
                PlSetDamageSe(13);
            }
        }
        break;
    case 6:
        pl->atari_info.flag |= 0x300;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 138), NULL, 0, 1, 0);
        SndCall(1, 0x29, &pl->getPartsPtr(0)->world, 0, 0, pPL);
        SndCall(1, 4, &pl->pos, 0, 0, pl);
        pl->r_no[2]++;
    case 7:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.seq_frame > 21.7f && pl->motion.seq_frame < 22.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.seq_frame > 19.7f && pl->motion.seq_frame < 20.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

/* On the beams: waits. */
void Em35_R1_0F(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 72), NULL, 10, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 73), NULL, 10, 5, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if ((Rnd() & 3) == 0 && em->pl_dist > 25000000.0f && Em35WayDownCk(em, wk->way_no)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if ((Rnd() & 3) == 0 && em->pl_dist > 25000000.0f && Em35WayUpCk(em, wk->way_no)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x19;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            Em35WayAct(em);
        }
        break;
    }
}

/* Jumps to the beam in front of him, sometimes with a blow. */
void Em35_R1_10(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    float height;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        height = em->pos.y - pPL->pos.y;
        height = ABSF(height);
        if (wk->pl_ang < RAD(30.0f) && em->pl_dist < 49000000.0f && height < 500.0f && (Rnd() & 1) && pG->rank >= 2) {
            if (wk->pl_ang_dir < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 112), EmMotion(em, 113), 3, 0x41, 0);
                em->r_no[3] = 1;
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 112), EmMotion(em, 113), 3, 1, 0);
                em->r_no[3] = 0;
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 78), EmMotion(em, 79), 3, 1, 0);
            em->r_no[3] = 0;
        }
        wk->atk_hit = 0;
        wk->avoid = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->atk_hit) {
                Em35WayAct2(em);
            } else {
                Em35WayAct(em);
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            if (em->r_no[3] == 0) {
                Em35AtkHitCk(em, 9, 0xE);
                Em35AtkHitCk(em, 9, 0xF);
                Em35AtkHitCk(em, 9, 0x10);
                Em35AtkHitCk(em, 9, 0x22);
            } else {
                Em35AtkHitCk(em, 8, 8);
                Em35AtkHitCk(em, 8, 9);
                Em35AtkHitCk(em, 8, 10);
                Em35AtkHitCk(em, 8, 0x1F);
            }
        }
        if ((em->motion.seq_flag & 4) && wk->pl_ang < RAD(90.0f) && em->pl_dist < 25000000.0f) {
            ActBtn.set(ACTION_TYPE_CROUCH, SCE_PRIORITY_11, (void*)Em35ActAvoid, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    }
}

/* Jumps up to a beam. */
void Em35_R1_11(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 124), EmMotion(em, 125), 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em35WayAct(em);
        }
        break;
    }
}

/* Jumps down to a beam. */
void Em35_R1_12(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 126), EmMotion(em, 127), 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em35WayAct(em);
        }
        break;
    }
}

/* Jumps over a beam to the one behind it. */
void Em35_R1_13(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 128), EmMotion(em, 129), 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em35WayAct(em);
        }
        break;
    }
}

/* Jumps back to a beam. */
void Em35_R1_14(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    float height;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 80), EmMotion(em, 81), 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            height = em->pos.y - pPL->pos.y;
            height = ABSF(height);
            if (em->pl_dist < 30250000.0f && height < 500.0f) {
                if (em->pl_dist < 2250000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1B;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (em->pl_dist < 9000000.0f && wk->pl_ang < RAD(15.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (em->pl_dist < 9000000.0f && (Rnd() & 1)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1C;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (wk->pl_ang < RAD(52.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1E;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (em->r_no[3] && Em35WayBackCk(em, wk->way_no)) {
                em->r_no[2] = 0;
                break;
            }
            if ((Rnd() & 1) && Em35WayDownCk(em, wk->way_no)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1A;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if ((Rnd() & 1) && Em35WayUpCk(em, wk->way_no)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x19;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0xF;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Turns round on a beam. */
void Em35_R1_15(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 90), EmMotion(em, 91), 10, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em35WayAct(em);
        }
        break;
    }
}

/* Goes a short way along the beam. */
void Em35_R1_16(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 82), EmMotion(em, 83), 10, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 82), EmMotion(em, 83), 10, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em35WayAct(em);
        }
        break;
    }
}

/* Goes a long way along the beam. */
void Em35_R1_17(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 84), EmMotion(em, 85), 10, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 84), EmMotion(em, 85), 10, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em35WayAct(em);
        }
        break;
    }
}

/* Goes over the end of the beam to the next one; move_rest is the way that is left. */
void Em35_R1_18(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    Vec move;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 97), 10, 0x41, 0);
            wk->move_rest.x = -(SQRTF(Em35WayDist(&em->pos, em->ang.y, wk->way_no, 1)) - 1500.0f);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 97), 10, 1, 0);
            wk->move_rest.x = SQRTF(Em35WayDist(&em->pos, em->ang.y, wk->way_no, 0)) - 1500.0f;
        }
        wk->move_rest.y = 0.0f;
        wk->move_rest.z = 0.0f;
        PSMTXMultVecSR(em->mat, &wk->move_rest, &wk->move_rest);
        em->r_no[2]++;
    case 1:
        PSVECScale(&wk->move_rest, &move, 0.1f);
        PSVECAdd(&em->pos, &move, &em->pos);
        PSVECSubtract(&wk->move_rest, &move, &wk->move_rest);
        if (MotionMove(em, NULL)) {
            Em35WayAct(em);
        }
        break;
    }
}

/* Climbs to the beam above. */
void Em35_R1_19(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 86), EmMotion(em, 87), 10, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            Em35WayAct(em);
        }
        break;
    }
}

/* Lets himself down to the beam below, sometimes with a blow. */
void Em35_R1_1A(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (wk->pl_ang < RAD(90.0f)) {
            if (em->pl_dist < 9000000.0f && wk->pl_ang < RAD(60.0f) && pG->rank >= 2) {
                MotionSetCore(em, &em->motion, EmMotion(em, 114), EmMotion(em, 115), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 88), EmMotion(em, 89), 10, 1, 0);
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 98), EmMotion(em, 99), 10, 1, 0);
        }
        wk->atk_hit = 0;
        wk->avoid = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->atk_hit) {
                Em35WayAct2(em);
            } else {
                Em35WayAct(em);
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em35AtkHitCk(em, 8, 8);
            Em35AtkHitCk(em, 8, 9);
            Em35AtkHitCk(em, 8, 10);
            Em35AtkHitCk(em, 8, 0x1F);
            Em35AtkHitCk(em, 8, 0x2B);
            Em35AtkHitCk(em, 8, 0x2C);
            Em35AtkHitCk(em, 8, 0x2D);
            Em35AtkHitCk(em, 8, 0x2E);
            Em35AtkHitCk(em, 8, 0x2F);
        }
        if ((em->motion.seq_flag & 4) && em->pl_dist < 9000000.0f) {
            ActBtn.set(ACTION_TYPE_CROUCH, SCE_PRIORITY_11, (void*)Em35ActAvoid, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    }
}

/* On the beams: strikes at what is close. */
void Em35_R1_1B(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 flag;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (wk->pl_ang_dir < 0.0f) {
            em->r_no[3] = 1;
            flag = 0x41;
        } else {
            em->r_no[3] = 0;
            flag = 1;
        }
        if (wk->pl_ang < RAD(90.0f)) {
            mot = EmMotion(em, 102);
            seq = EmMotion(em, 103);
        } else {
            mot = EmMotion(em, 100);
            seq = EmMotion(em, 101);
        }
        MotionSetCore(em, &em->motion, mot, seq, 3, flag, 0);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (!wk->atk_hit) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                Em35WayAct2(em);
            } else {
                Em35WayAct(em);
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            if (em->r_no[3] == 0) {
                Em35AtkHitCk(em, 8, 8);
                Em35AtkHitCk(em, 8, 9);
                Em35AtkHitCk(em, 8, 10);
                Em35AtkHitCk(em, 8, 0x1F);
            } else {
                Em35AtkHitCk(em, 9, 0xE);
                Em35AtkHitCk(em, 9, 0xF);
                Em35AtkHitCk(em, 9, 0x10);
                Em35AtkHitCk(em, 9, 0x22);
            }
        }
        break;
    }
}

/* On the beams: strikes with an arm and what hangs on it. */
void Em35_R1_1C(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    void* mot;
    void* seq;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        mot = EmMotion(em, 104);
        seq = EmMotion(em, 105);
        if (wk->pl_ang > RAD(90.0f)) {
            mot = EmMotion(em, 134);
            seq = EmMotion(em, 135);
        }
        if (wk->pl_ang_dir < 0.0f) {
            em->r_no[3] = 1;
        } else {
            em->r_no[3] = 0;
        }
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, mot, seq, 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, mot, seq, 3, 1, 0);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 6, 0, 0, em, NULL);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (!wk->atk_hit) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                Em35WayAct2(em);
            } else {
                Em35WayAct(em);
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            if (em->r_no[3] == 0) {
                Em35AtkHitCk(em, 8, 8);
                Em35AtkHitCk(em, 8, 9);
                Em35AtkHitCk(em, 8, 10);
                Em35AtkHitCk(em, 8, 0x1F);
                Em35AtkHitCk(em, 8, 0x2B);
                Em35AtkHitCk(em, 8, 0x2C);
                Em35AtkHitCk(em, 8, 0x2D);
                Em35AtkHitCk(em, 8, 0x2E);
                Em35AtkHitCk(em, 8, 0x2F);
            } else {
                Em35AtkHitCk(em, 9, 0xE);
                Em35AtkHitCk(em, 9, 0xF);
                Em35AtkHitCk(em, 9, 0x10);
                Em35AtkHitCk(em, 9, 0x22);
                Em35AtkHitCk(em, 9, 0x25);
                Em35AtkHitCk(em, 9, 0x26);
                Em35AtkHitCk(em, 9, 0x27);
                Em35AtkHitCk(em, 9, 0x28);
                Em35AtkHitCk(em, 9, 0x29);
            }
        }
        break;
    }
}

/* On the beams: a heavy blow with what hangs on the arm. */
void Em35_R1_1D(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    void* mot;
    void* seq;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        mot = EmMotion(em, 110);
        seq = EmMotion(em, 111);
        if (wk->pl_ang_dir < 0.0f) {
            MotionSetCore(em, &em->motion, mot, seq, 3, 1, 0);
            em->r_no[3] = 0;
        } else {
            MotionSetCore(em, &em->motion, mot, seq, 3, 0x41, 0);
            em->r_no[3] = 1;
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 6, 0, 0, em, NULL);
        wk->atk_hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (!wk->atk_hit) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                Em35WayAct2(em);
            } else {
                Em35WayAct(em);
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            if (em->r_no[3] == 0) {
                Em35AtkHitCk(em, 10, 8);
                Em35AtkHitCk(em, 10, 9);
                Em35AtkHitCk(em, 10, 10);
                Em35AtkHitCk(em, 10, 0x1F);
                Em35AtkHitCk(em, 10, 0x2B);
                Em35AtkHitCk(em, 10, 0x2C);
                Em35AtkHitCk(em, 10, 0x2D);
                Em35AtkHitCk(em, 10, 0x2E);
                Em35AtkHitCk(em, 10, 0x2F);
            } else {
                Em35AtkHitCk(em, 11, 0xE);
                Em35AtkHitCk(em, 11, 0xF);
                Em35AtkHitCk(em, 11, 0x10);
                Em35AtkHitCk(em, 11, 0x22);
                Em35AtkHitCk(em, 11, 0x25);
                Em35AtkHitCk(em, 11, 0x26);
                Em35AtkHitCk(em, 11, 0x27);
                Em35AtkHitCk(em, 11, 0x28);
                Em35AtkHitCk(em, 11, 0x29);
            }
        }
        break;
    }
}

/* On the beams: a long blow, aimed to the side on which the player stands. */
void Em35_R1_1E(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    Vec pos;
    float ang;
    float rate;

    switch (em->r_no[2]) {
    case 0:
        wk->aim_rate = 0.0f;
        wk->aim_hokan = 10;
        wk->aim_frame = 0;
        wk->atk_hit = 0;
        pos.x = -87.72f;
        pos.y = 0.0f;
        pos.z = 678.9f;
        PSMTXMultVec(em->mat, &pos, &pos);
        ang = Muku(&pos, &pPL->pos, em->ang.y, PI);
        if (ang > 0.0f) {
            ang *= 1.3f;
        }
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < -RAD(45.0f)) {
            ang = -RAD(45.0f);
        }
        rate = ang * -(255.0f / RAD(45.0f));
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        if (rate < -255.0f) {
            rate = -255.0f;
        }
        wk->aim_rate = rate;
        em->r_no[2]++;
    case 1:
        Em35AimMotionSet(em, EmMotion(em, 106), EmMotion(em, 109), EmMotion(em, 108), EmMotion(em, 107), NULL, NULL, 1);
        if (MotionMove(em, NULL)) {
            if (!wk->atk_hit) {
                GameAddPoint(LVADD_11);
            }
            if (wk->atk_hit) {
                Em35WayAct2(em);
            } else {
                Em35WayAct(em);
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em35AtkHitCk(em, 12, 8);
            Em35AtkHitCk(em, 12, 9);
            Em35AtkHitCk(em, 12, 10);
            Em35AtkHitCk(em, 12, 0x1F);
            Em35AtkHitCk(em, 12, 0x2B);
            Em35AtkHitCk(em, 12, 0x2C);
            Em35AtkHitCk(em, 12, 0x2D);
            Em35AtkHitCk(em, 12, 0x2E);
            Em35AtkHitCk(em, 12, 0x2F);
        }
        break;
    }
}

/* Has fallen from the beams: crawls to the place where he can come up again. */
void Em35_R1_20(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    u32 no;
    float min;
    float dist;
    cParts* parts;
    Vec target;
    Vec pos;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 74), EmMotion(em, 75), 10, 5, em->r_no[3]);
        wk->timer = 15;
        wk->work0 = 0;
        wk->timer2 = (u8)(Rnd() % 30);
        em->atari_info.offSca();
        em->r_no[2]++;
    case 1:
        if (wk->timer2) {
            wk->timer2--;
        } else {
            parts = em->getPartsPtr(0);
            wk->timer2 = (u8)(Rnd() % 30) + 60;
            SndCall(8, 0x40, &parts->world, em->id, 0, em);
        }
        if (em->pos.y < -6000.0f) {
            no = 0;
            min = 999999730000.0f;
            for (u32 i = 0; i < 3; i++) {
                dist = SQ_DIST_XZ(&em->pos, &Em35_way_pos[i]);
                if (dist < min) {
                    min = dist;
                    no = i;
                }
            }
        } else {
            no = 4;
            if (em->pos.x < 35000.0f) {
                no = 3;
            }
        }
        target = Em35_way_pos[no];
        RouteCkToPos(em, &target, &pos, 0, NULL);
        Muku(&em->pos, &pos, em->ang.y, PI);
        em->ang.y += Muku(&em->pos, &pos, em->ang.y, RAD(15.0f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        dist = SQ_DIST_XZ(&em->pos, &target);
        if (dist < 1000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x22;
            em->r_no[2] = 0;
            em->r_no[3] = no;
        }
        break;
    }
    wk->work0++;
    if (wk->work0 % 3 == 0) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0xC, 0, 0, em, NULL);
    }
    if (wk->work0 % 6 == 0) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0xD, 0, 0, em, NULL);
    }
}

/* Turns round on the ground. */
void Em35_R1_21(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 0x30;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 132), EmMotion(em, 133), 10, 1, em->r_no[3]);
        wk->work0 = 0;
        em->atari_info.offSca();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x20;
            em->r_no[2] = 0;
            em->r_no[3] = 0x22;
        }
        break;
    }
    wk->work0++;
    if (wk->work0 % 3 == 0) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0xC, 0, 0, em, NULL);
    }
    if (wk->work0 % 6 == 0) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2C, 0xD, 0, 0, em, NULL);
    }
}

/* Comes up to the beam at the place r_no[3]; move_rest is the way that is left, dest_ang the angle. */
void Em35_R1_22(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    Mtx mat;
    Vec speed;
    Vec ang_speed;
    Vec move;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->pos.y < -6000.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 130), EmMotion(em, 131), 5, 0, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 76), EmMotion(em, 77), 5, 0, 0);
        }
        em->atari_info.off();
        wk->dest_ang = 0.0f;
        if (em->ang.y > RAD(90.0f) || em->ang.y < -RAD(90.0f)) {
            wk->dest_ang = PI;
        }
        PSMTXRotRad(mat, 'y', wk->dest_ang);
        TransMatrix(mat, Em35_way_pos[em->r_no[3]]);
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = -73.81f;
        PSMTXMultVec(mat, &move, &move);
        PSVECSubtract(&move, &em->pos, &wk->move_rest);
        wk->dmg_sum = 0;
        em->r_no[2]++;
    case 1:
        if (!(em->motion.seq_flag & 4)) {
            wk->flag |= 0x20;
        }
        em->ang.y += Muku2(em->ang.y, wk->dest_ang, RAD(11.25f));
        PSVECScale(&wk->move_rest, &move, 0.05f);
        PSVECAdd(&em->pos, &move, &em->pos);
        PSVECSubtract(&wk->move_rest, &move, &wk->move_rest);
        MotionGetSpeed(em, &em->motion, 0, &speed, &ang_speed);
        PSMTXRotRad(mat, 'y', wk->dest_ang);
        PSMTXMultVecSR(mat, &speed, &speed);
        MotionAddSpeed(em, &em->motion, &speed, &ang_speed);
        if (MotionMove(em, NULL)) {
            em->ang.y = wk->dest_ang;
            PSVECAdd(&em->pos, &wk->move_rest, &em->pos);
            Em35WayAct(em);
        }
        break;
    }
}

void Em35_R0_Damage(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em35_Dm_tbl[em->r_no[1]](em);
}

/* Was hit: a short stop. */
void Em35_R1_Dm_00(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    cParts* parts0;
    cParts* parts1;
    Mtx mat;
    Vec pos0;
    Vec pos1;

    switch (em->r_no[2]) {
    case 0:
        parts0 = em->getPartsPtr(0x1E);
        parts1 = em->getPartsPtr(0x22);
        PSMTXInverse(em->mat, mat);
        PSMTXMultVec(mat, &parts0->world, &pos0);
        PSMTXMultVec(mat, &parts1->world, &pos1);
        if (pos0.z < pos1.z) {
            em->r_no[3] = 1;
            MotionSetCore(em, &em->motion, EmMotion(em, 50), NULL, 3, 0x41, 0);
        } else {
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 50), NULL, 3, 1, 0);
        }
        SndStop(wk->voice_id, 0);
        wk->voice_id = SndCall(8, 0x29, &em->pos, em->id, 0, em);
        wk->voice_id = SndCall(8, 0x32, &em->pos, em->id, 0, em);
        em->atari_info.onSca();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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

/* Was hit in the head: falls on his knees. */
void Em35_R1_Dm_01(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 48), EmMotion(em, 49), 3, 1, 0);
        SndStop(wk->voice_id, 0);
        wk->voice_id = SndCall(8, 0x2F, &em->pos, em->id, 0, em);
        wk->voice_id = SndCall(8, 0x34, &em->pos, em->id, 0, em);
        em->atari_info.onSca();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        if (em->motion.seq_flag & 1) {
            SndStop(wk->voice_id, 0);
            wk->voice_id = SndCall(8, 0x3A, &em->pos, em->id, 0, em);
            wk->voice_id = SndCall(8, 0x37, &em->pos, em->id, 0, em);
        }
        break;
    }
}

/* Was hit hard: staggers back. */
void Em35_R1_Dm_02(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    cParts* parts0;
    cParts* parts1;
    Mtx mat;
    Vec pos0;
    Vec pos1;

    switch (em->r_no[2]) {
    case 0:
        parts0 = em->getPartsPtr(0x1E);
        parts1 = em->getPartsPtr(0x22);
        PSMTXInverse(em->mat, mat);
        PSMTXMultVec(mat, &parts0->world, &pos0);
        PSMTXMultVec(mat, &parts1->world, &pos1);
        if (pos0.z < pos1.z) {
            em->r_no[3] = 1;
            MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 3, 0x41, 0);
        } else {
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 3, 1, 0);
        }
        SndStop(wk->voice_id, 0);
        wk->voice_id = SndCall(8, 0x2C, &em->pos, em->id, 0, em);
        wk->voice_id = SndCall(8, 0x33, &em->pos, em->id, 0, em);
        em->atari_info.onSca();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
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

/* Burns: loses life for a time. */
void Em35_R1_Dm_03(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    cParts* parts0;
    cParts* parts1;
    Mtx mat;
    Vec pos0;
    Vec pos1;

    switch (em->r_no[2]) {
    case 0:
        parts0 = em->getPartsPtr(0x1E);
        parts1 = em->getPartsPtr(0x22);
        PSMTXInverse(em->mat, mat);
        PSMTXMultVec(mat, &parts0->world, &pos0);
        PSMTXMultVec(mat, &parts1->world, &pos1);
        if (pos0.z < pos1.z) {
            em->r_no[3] = 1;
            MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 3, 0x41, 0);
        } else {
            em->r_no[3] = 0;
            MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 3, 1, 0);
        }
        LifeDownSet2(em, 100, 0, 0);
        SndStop(wk->voice_id, 0);
        wk->voice_id = SndCall(8, 0x2C, &em->pos, em->id, 0, em);
        wk->voice_id = SndCall(8, 0x33, &em->pos, em->id, 0, em);
        em->atari_info.onSca();
        wk->timer = 50;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(120.0f) && em->pl_dist < 6250000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(60.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        if (wk->timer) {
            wk->timer--;
            LifeDownSet2(em, 10, 0, 0);
            if (wk->timer == 0 && em->hp <= 0) {
                em->r_no[0] = 3;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

/* The upper half was hit: falls from the beam. */
void Em35_R1_Dm_04(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    float ang;
    float floor;
    u32 no;
    float min;
    float dist;
    Vec pos;
    Vec pos0;
    Vec pos1;

    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        ang = ABSF(ang);
        pos0.x = 0.0f;
        pos0.y = 500.0f;
        pos0.z = 0.0f;
        pos1.x = 0.0f;
        pos1.y = 500.0f;
        pos1.z = -2000.0f;
        PSMTXMultVec(em->mat, &pos0, &pos0);
        PSMTXMultVec(em->mat, &pos1, &pos1);
        if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800) || ang > RAD(90.0f)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 119), EmMotion(em, 120), 3, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 116), EmMotion(em, 117), 3, 1, 0);
        }
        SndStop(wk->voice_id, 0);
        wk->voice_id = SndCall(8, 0x3B, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            MotionSetCore(em, &em->motion, EmMotion(em, 118), NULL, 3, 1, 0);
            MotionMove(em, NULL);
            em->r_no[2]++;
            break;
        }
        if (em->motion.seq_flag & 1) {
            floor = SatMgr.getFloor(&em->pos, NULL, em->old_pos.y - em->pos.y + 2000.0f, 100000.0f, 0);
            if (em->pos.y < floor) {
                em->pos.y = floor;
                MotionSetCore(em, &em->motion, EmMotion(em, 118), NULL, 3, 1, 0);
                MotionMove(em, NULL);
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        wk->voice_id = SndCall(8, 0x3E, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x20;
        if (MotionMove(em, NULL)) {
            if (em->hp > 0) {
                no = 0;
                min = 999999730000.0f;
                for (u32 i = 0; i < 3; i++) {
                    dist = SQ_DIST_XZ(&em->pos, &Em35_way_pos[i]);
                    if (dist < min) {
                        min = dist;
                        no = i;
                    }
                }
                RouteCkToPos(em, &Em35_way_pos[no], &pos, 0, NULL);
                ang = Muku(&em->pos, &pos, em->ang.y, PI);
                ang = ABSF(ang);
                if (ang > RAD(120.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x21;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    MotionMove(em, NULL);
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x20;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else {
                em->clearStatus(EM_STATUS_5);
                em->setStatus(EM_STATUS_8);
                em->atari_info.flag &= ~0x300;
                em->r_no[2]++;
            }
        }
        break;
    }
}

/* The upper half was hit on the ground. */
void Em35_R1_Dm_05(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    float ang;
    u32 no;
    float min;
    float dist;
    Vec pos;

    wk->flag |= 0x20;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 121), EmMotion(em, 122), 3, 1, 0);
        SndStop(wk->voice_id, 0);
        wk->voice_id = SndCall(8, 0x29, &em->pos, em->id, 0, em);
        em->atari_info.onSca();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->hp > 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x20;
                em->r_no[2] = 0;
                em->r_no[3] = 10;
            } else {
                em->clearStatus(EM_STATUS_5);
                em->setStatus(EM_STATUS_8);
                em->atari_info.flag &= ~0x300;
                em->r_no[2]++;
            }
            break;
        }
        if (em->motion.seq_flag & 4) {
            no = 0;
            min = 999999730000.0f;
            for (u32 i = 0; i < 3; i++) {
                dist = SQ_DIST_XZ(&em->pos, &Em35_way_pos[i]);
                if (dist < min) {
                    min = dist;
                    no = i;
                }
            }
            RouteCkToPos(em, &Em35_way_pos[no], &pos, 0, NULL);
            ang = Muku(&em->pos, &pos, em->ang.y, PI);
            ang = ABSF(ang);
            if (ang > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x21;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                MotionMove(em, NULL);
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x20;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

void Em35_R0_Die(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em35_Die_tbl[em->r_no[1]](em);
}

/* Dies where he stands and fades. */
void Em35_R1_Die_00(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 3, 1, 0);
        em->clearStatus(EM_STATUS_5);
        em->setStatus(EM_STATUS_8);
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->atari_info.flag &= ~0x300;
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->timer = 30;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            break;
        }
        em->alpha -= 0.02f;
        if (em->alpha < 0.0f) {
            em->alpha = 0.0f;
            em->be_flag &= ~BE_TRANS;
        }
        break;
    }
}

/* Lies dead in the barn. */
void Em35_R1_Die_01(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        em->pos.x = 36817.0f;
        em->pos.y = -7963.56f;
        em->pos.z = -59757.32f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 0, 1, 0);
        EffectEspDelete(1, wk->eff_kind, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind, em);
        EffectEfmDelete(1, wk->eff_kind, em);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        em->r_no[2]++;
        break;
    }
}

/* The way to the player; target_route = where he goes next, target_ang_dir = the angle to it. */
void Em35RouteCk(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    Vec pos;

    if (em->hp <= 0) {
        return;
    }
    if (em->type == 1) {
        wk->pl_route = pPL->pos;
        wk->flag |= 1;
        wk->pl_ang_dir = Muku(&em->pos, &wk->pl_route, em->ang.y, PI);
        wk->pl_ang = ABSF(wk->pl_ang_dir);
        wk->target_route = wk->pl_route;
        wk->target_ang_dir = wk->pl_ang_dir;
        wk->target_ang = wk->pl_ang;
        wk->target_dist = em->pl_dist;
        wk->target = pPL;
        wk->flag &= ~4;
        return;
    }
    if (pPL->pos.y > em->pos.y + 1000.0f) {
        wk->pl_route = pPL->pos;
        wk->flag |= 1;
        wk->pl_ang_dir = Muku(&em->pos, &wk->pl_route, em->ang.y, PI);
        wk->pl_ang = ABSF(wk->pl_ang_dir);
        wk->target_route = wk->pl_route;
        wk->target_ang_dir = wk->pl_ang_dir;
        wk->target_ang = wk->pl_ang;
        wk->target_dist = em->pl_dist;
        wk->target = pPL;
        if (pPL->pos.x < 33000.0f && pPL->pos.z > -61300.0f) {
            if (em->pos.z < -60000.0f) {
                pos.x = 35686.0f;
                pos.y = -8100.0f;
                pos.z = -58425.0f;
                RouteCkToPos(em, &pos, &wk->target_route, 0, NULL);
                wk->target_ang_dir = Muku(&em->pos, &wk->target_route, em->ang.y, PI);
                wk->target_ang = ABSF(wk->target_ang_dir);
            }
        } else if (pPL->pos.x > 38000.0f && pPL->pos.z > -63000.0f) {
            if (em->pos.x > 36500.0f) {
                pos.x = 37419.0f;
                pos.y = -8100.0f;
                pos.z = -61700.0f;
                RouteCkToPos(em, &pos, &wk->target_route, 0, NULL);
                wk->target_ang_dir = Muku(&em->pos, &wk->target_route, em->ang.y, PI);
                wk->target_ang = ABSF(wk->target_ang_dir);
            }
        } else {
            if (em->pos.z > -61500.0f) {
                pos.x = 36391.0f;
                pos.y = -8100.0f;
                pos.z = -63645.0f;
                RouteCkToPos(em, &pos, &wk->target_route, 0, NULL);
                wk->target_ang_dir = Muku(&em->pos, &wk->target_route, em->ang.y, PI);
                wk->target_ang = ABSF(wk->target_ang_dir);
            }
        }
        return;
    }
    if (RouteCkToPos(em, &pPL->pos, &wk->pl_route, 0, NULL)) {
        wk->flag |= 1;
    }
    wk->pl_ang_dir = Muku(&em->pos, &wk->pl_route, em->ang.y, PI);
    wk->pl_ang = ABSF(wk->pl_ang_dir);
    if (em->r_no[0] == 0) {
        wk->pl_ang_dir = 0.0f;
        wk->pl_ang = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    wk->target_route = wk->pl_route;
    wk->target_ang_dir = wk->pl_ang_dir;
    wk->target_ang = wk->pl_ang;
    wk->target_dist = em->pl_dist;
    wk->target = pPL;
}

void Em35NeckMove(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    float ang;

    em->getPartsPtr(4);
    parts = pPL->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    if (wk->flag & 0x10) {
        ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f));
        wk->neck_ang = wk->neck_ang * 0.95f + ang * 0.05f;
    } else {
        wk->neck_ang *= 0.95f;
    }
    if (em->type == 1) {
        parts = em->getPartsPtr(3);
        parts->flag |= 0x40000000;
        parts->add_ang.x = 0.0f;
        parts->add_ang.y = wk->neck_ang;
        parts->add_ang.z = 0.0f;
    } else {
        ang = wk->neck_ang * 0.25f;
        parts = em->getPartsPtr(2);
        parts->flag |= 0x40000000;
        parts->add_ang.x = 0.0f;
        parts->add_ang.y = ang;
        parts->add_ang.z = 0.0f;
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
    }
}

/* Whether one of his arms hits the player; no = the attack, parts = the part of the arm. */
bool Em35AtkHitCk(cEm35* em, u32 no, int parts)
{
    EM35_WORK* wk = &em->wk;
    cParts* p;
    ATK_INFO* atk;
    int hit;

    if (wk->atk_hit) {
        return false;
    }
    atk = &Em35_atk[no];
    p = em->getPartsPtr(parts);
    hit = EmAtkHitCk(atk, &p->world, &p->old_world, 0);
    if (hit) {
        if (hit & 1) {
            wk->atk_hit = 1;
            switch (no) {
            default:
                EmPlBloodSet(em, &p->world, 1, 0xFF, 0xFF);
                break;
            case 0:
            case 1:
                if (no == 0) {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x14);
                } else {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x15);
                }
                pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                pPL->ang.y = LIMIT_ANGLE(pPL->ang.y);
                PlSetDamage(8, 0, 0);
                SndCall(8, 0x11, &em->pos, em->id, 0, em);
                break;
            case 2:
                PlSetFace(1);
                SetPlDamage(em, Em35PlDamage_02);
                SndCall(8, 0x11, &em->pos, em->id, 0, em);
                break;
            case 3:
                SndCall(8, 0x47, &em->pos, em->id, 0, em);
                break;
            case 4:
                PlSetFace(1);
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                SetPlDamage(em, Em35PlDamage_01);
                SndCall(8, 0x47, &em->pos, em->id, 0, em);
                break;
            case 5:
            case 6:
                if (no == 5) {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x14);
                } else {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x15);
                }
                if (pPL->pos.y > em->pos.y + 2000.0f && !Em35PlWindowCk(em)) {
                    pPL->ang.y = GetXZAngle(&p->world, &p->old_world);
                    PlSetDamage(8, 0, 0);
                }
                SndCall(8, 0x11, &em->pos, em->id, 0, em);
                break;
            case 7:
                EmPlBloodSet(em, &p->world, 1, 0xFF, 0xFF);
                pG->pl_life = 1;
                em->dmg_info.time = 0x80;
                pPL->dmg_info.time = 0x80;
                SndCall(8, 0x1E, &em->pos, em->id, 0, em);
                break;
            case 8:
            case 9:
                if (no == 8) {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x14);
                } else {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x15);
                }
                pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                pPL->ang.y = LIMIT_ANGLE(pPL->ang.y);
                PlSetDamage(8, 0, 0);
                SndCall(8, 0x11, &em->pos, em->id, 0, em);
                break;
            case 10:
            case 11:
                if (no == 10) {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x1A);
                } else {
                    pPL->dmg_info.pos = em->pos;
                    EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x1B);
                }
                pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                pPL->ang.y = LIMIT_ANGLE(pPL->ang.y);
                PlSetDamage(8, 0, 0);
                SndCall(8, 0x11, &em->pos, em->id, 0, em);
                break;
            case 12:
                pPL->dmg_info.pos = em->pos;
                EmPlBloodSet2(em, &p->world, 1, 0x2C, 0x19);
                pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                pPL->ang.y = LIMIT_ANGLE(pPL->ang.y);
                PlSetDamage(8, 0, 0);
                SndCall(8, 0x11, &em->pos, em->id, 0, em);
                break;
            }
        }
        if (hit & 2) {
            EmSubBloodSet(em, &p->world, 1, 0xFF, 0xFF);
            wk->atk_hit = 1;
        }
        QuakeExec(0, 0, 5, 22.0f, 2);
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        return true;
    }
    return false;
}

/* Whether the hit throws the player over the rail above him. */
bool Em35PlWindowCk(cEm35* em)
{
    Vec pos;
    Vec old;
    Vec hit;
    Vec nor;
    Vec d;

    if (pPL->pos.y < em->pos.y + 2000.0f) {
        return false;
    }
    pos = pPL->pos;
    pos.y += 500.0f;
    old = em->pos;
    old.y = pos.y;
    if (SatMgr.hitCheck(pos, old, &hit, &nor, 0, 0) & 0x100000) {
        PSVECScale(&nor, &d, 300.0f);
        PSVECAdd(&hit, &d, &d);
        pPL->pos.x = d.x;
        pPL->pos.z = d.z;
        pPL->ang.y = Vu0Atan2f(-nor.x, -nor.z);
        SetPlDamage(em, Em35PlDamage_00);
        return true;
    }
    return false;
}

bool Em35HeadHitCk(cEm35* em)
{
    YARARE_INFO* yarare = em->dmg_info.yarare;

    if (yarare->parts_no == 3) {
        return true;
    }
    if (yarare->parts_no == 4) {
        return true;
    }
    if (yarare->parts_no == 5) {
        return true;
    }
    return yarare->parts_no == 6;
}

/* Whether one of his hands has the player. */
bool Em35CatchCk(cEm35* em)
{
    Vec pos;
    bool hit;
    cParts* parts;

    if (pPL->dmg_info.isDamage()) {
        return false;
    }
    if (pG->pl_life <= 0) {
        return false;
    }
    if (!(em->motion.seq_flag & 2)) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_30)) {
        return false;
    }
    pos = pPL->pos;
    pos.y += 1600.0f;
    hit = false;
    if (em->motion.flag & 0x40) {
        parts = em->getPartsPtr(0x4D);
        if (SQ_DIST(&parts->world, &pos) < 160000.0f) {
            hit = true;
        }
        parts = em->getPartsPtr(0x1A);
        if (SQ_DIST(&parts->world, &pos) < 160000.0f) {
            hit = true;
        }
        parts = em->getPartsPtr(0x19);
        if (SQ_DIST(&parts->world, &pos) < 160000.0f) {
            hit = true;
        }
        parts = em->getPartsPtr(0x18);
        if (SQ_DIST(&parts->world, &pos) < 160000.0f) {
            hit = true;
        }
    } else {
        parts = em->getPartsPtr(0x4A);
        if (SQ_DIST(&parts->world, &pos) < 160000.0f) {
            hit = true;
        }
        parts = em->getPartsPtr(0x14);
        if (SQ_DIST(&parts->world, &pos) < 160000.0f) {
            hit = true;
        }
        parts = em->getPartsPtr(0x13);
        if (SQ_DIST(&parts->world, &pos) < 160000.0f) {
            hit = true;
        }
        parts = em->getPartsPtr(0x12);
        if (SQ_DIST(&parts->world, &pos) < 160000.0f) {
            hit = true;
        }
    }
    if (!hit) {
        return false;
    }
    pPL->dmg_info.set(0, 2);
    em->dmg_info.set(0, 2);
    VibSetData(DataAdr(pG->core_data, 7), 7, 1);
    return true;
}

/* In the barn: puts him beside the nearest of the three low beams. */
void Em35StartPosSet(cEm35* em)
{
    Vec pos[3] = { { 36500.0f, -7950.0f, -63186.0f }, { 36500.0f, -7950.0f, -58162.0f }, { 36500.0f, -7950.0f, -53152.0f } };
    u8 type[3] = { 0, 1, 2 };
    Vec to;
    float min;
    float dist;
    u32 no;

    if (pG->room_no != 0x11F) {
        return;
    }
    no = 0;
    min = 10000000272564224.0f;
    for (u32 i = 0; i < 3; i++) {
        dist = SQ_DIST(&em->pos, &pos[i]);
        if (dist > min) {
            continue;
        }
        min = dist;
        no = i;
    }
    to = pos[no];
    switch (type[no]) {
    case 0:
    default:
        em->ang.y = PI;
        to.z += 4819.2f;
        break;
    case 1:
        if (ABSF(em->ang.y) < RAD(90.0f)) {
            em->ang.y = 0.0f;
            to.z -= 4819.2f;
        } else {
            em->ang.y = PI;
            to.z += 4819.2f;
        }
        break;
    case 2:
        em->ang.y = 0.0f;
        to.z -= 4819.2f;
        break;
    }
    em->setPos(to);
}

/* Whether the player stands with his back to him. */
bool Em35PlBackCk(cEm35* em)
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
    if (pG->rank < 4) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(90.0f)) {
        return false;
    }
    PSMTXInverse(pPL->mat, mat);
    PSMTXMultVec(mat, &em->pos, &pos);
    if (pos.x > 1000.0f) {
        return false;
    }
    if (pos.x < -1000.0f) {
        return false;
    }
    return true;
}

void Em35ClothSet(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->type != 1) {
        return;
    }
    wk->cloth.num = 6;
    wk->cloth.parts_no = em35ClothParts;
    wk->cloth.left = NULL;
    wk->cloth.right = NULL;
    wk->cloth.left2 = NULL;
    wk->cloth.right2 = NULL;
    wk->cloth.parent_no = em35ClothParent;
    wk->cloth.child_no = em35ClothChild;
    wk->cloth.limit_ang = em35ClothLimitAng;
    wk->cloth.wind_phase = NULL;
    wk->cloth.wind_rate = NULL;
    wk->cloth.gravity_tbl = NULL;
    wk->cloth.resist_tbl = NULL;
    wk->cloth.at = NULL;
    wk->cloth.at_num = 0;
    wk->cloth.gravity = 15.0f;
    wk->cloth.resist = 0.9f;
    wk->cloth.repeat = 0;
    wk->cloth.wind_ang = 0.0f;
    wk->cloth.spring = 0.05f;
    wk->cloth.move_rate = 0.0f;
    wk->cloth.flag = 0;
    wk->cloth.parts = NULL;
    PenClothSet(em, &wk->cloth, 100.0f);
}

void Em35ClothMove(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    cParts* parts;

    if (em->type != 1) {
        return;
    }
    if (wk->flag & 0x40) {
        return;
    }
    PenClothMove2(em, &wk->cloth);
    for (u32 i = 0x35; i < 0x42; i++) {
        parts = em->getPartsPtr(i);
        PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
        parts->world.x = parts->mat[3][0];
        parts->world.y = parts->mat[3][1];
        parts->world.z = parts->mat[3][2];
    }
}

void Em35ClothSet2(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->type != 1) {
        return;
    }
    wk->cloth2.num = 2;
    wk->cloth2.parts_no = em35ClothParts2;
    wk->cloth2.left = NULL;
    wk->cloth2.right = NULL;
    wk->cloth2.left2 = NULL;
    wk->cloth2.right2 = NULL;
    wk->cloth2.parent_no = em35ClothParent2;
    wk->cloth2.child_no = em35ClothChild2;
    wk->cloth2.limit_ang = em35ClothLimitAng2;
    wk->cloth2.wind_phase = NULL;
    wk->cloth2.wind_rate = NULL;
    wk->cloth2.at = em35ClothAt2;
    wk->cloth2.gravity_tbl = NULL;
    wk->cloth2.resist_tbl = em35ClothResist2;
    wk->cloth2.at_num = 5;
    wk->cloth2.at_em = em;
    wk->cloth2.gravity = 15.0f;
    wk->cloth2.resist = 0.8f;
    wk->cloth2.repeat = 0;
    wk->cloth2.wind_ang = 0.0f;
    wk->cloth2.spring = 1.0f;
    wk->cloth2.move_rate = 0.0f;
    wk->cloth2.flag = 0x100;
    wk->cloth2.parts = NULL;
    PenClothSet(em, &wk->cloth2, 100.0f);
}

void Em35ClothMove2(cEm35* em)
{
    if (em->type != 1) {
        return;
    }
    PenClothMove3(em, &em->wk.cloth2, 0);
}

void Em35ClothSet3(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->type != 0) {
        return;
    }
    wk->cloth2.num = 2;
    wk->cloth2.parts_no = em35ClothParts3;
    wk->cloth2.left = NULL;
    wk->cloth2.right = NULL;
    wk->cloth2.left2 = NULL;
    wk->cloth2.right2 = NULL;
    wk->cloth2.parent_no = em35ClothParent3;
    wk->cloth2.child_no = em35ClothChild3;
    wk->cloth2.limit_ang = em35ClothLimitAng3;
    wk->cloth2.wind_phase = NULL;
    wk->cloth2.wind_rate = NULL;
    wk->cloth2.gravity_tbl = NULL;
    wk->cloth2.resist_tbl = em35ClothResist3;
    wk->cloth2.at_num = 5;
    wk->cloth2.at = em35ClothAt3;
    wk->cloth2.at_em = em;
    wk->cloth2.gravity = 15.0f;
    wk->cloth2.resist = 0.8f;
    wk->cloth2.repeat = 0;
    wk->cloth2.wind_ang = 0.0f;
    wk->cloth2.spring = 1.0f;
    wk->cloth2.move_rate = 0.0f;
    wk->cloth2.flag = 0x100;
    wk->cloth2.parts = NULL;
    PenClothSet(em, &wk->cloth2, 100.0f);
}

void Em35ClothMove3(cEm35* em)
{
    if (em->type != 0) {
        return;
    }
    PenClothMove3(em, &em->wk.cloth2, 0);
}

/* On the beams: chooses the next thing to do. */
void Em35WayAct(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    float height = em->pos.y - pPL->pos.y;

    height = ABSF(height);
    if (pPL->pos.y > em->pos.y + 1000.0f) {
        if (Em35WayJumpUpCk(em, wk->way_no) && (Rnd() & 1)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x11;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 100000000.0f && Em35WayUpCk(em, wk->way_no)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (pPL->pos.y < em->pos.y - 1000.0f) {
        if (Em35WayJumpDownCk(em, wk->way_no) && (Rnd() & 1)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 25000000.0f && Em35WayDownCk(em, wk->way_no)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1A;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (Em35AimedCk(em) && (Rnd() & 1) && wk->way_no != 0xFF && (Rnd() & 1)) {
        if (Em35WayUpCk(em, wk->way_no)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (Em35WayDownCk(em, wk->way_no)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1A;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->pl_dist < 30250000.0f && height < 500.0f) {
        if (em->pl_dist < 2250000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1B;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 9000000.0f && wk->pl_ang < RAD(15.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 9000000.0f && wk->pl_ang < RAD(60.0f) && (Rnd() & 1)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1C;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 9000000.0f && wk->pl_ang > RAD(120.0f) && (Rnd() & 1)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1C;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->pl_ang < RAD(55.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (wk->pl_ang > RAD(90.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x15;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->pl_ang > RAD(45.0f)) {
        if (wk->pl_ang_dir < 0.0f) {
            if (Em35WayMoveCk(em, 1)) {
                return;
            }
        } else {
            if (Em35WayMoveCk(em, 0)) {
                return;
            }
        }
    }
    if (Em35WayJumpUpCk(em, wk->way_no) && (Rnd() & 1)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x11;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em35WayJumpDownCk(em, wk->way_no) && (Rnd() & 1)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x12;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if ((Rnd() & 1) && pG->rank >= 2 && Em35WayFront2Ck(em, wk->way_no)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em35WayFrontCk(em, wk->way_no)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x10;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em35WayMoveCk(em, 1)) {
        return;
    }
    if (Em35WayMoveCk(em, 0)) {
        return;
    }
    if (wk->pl_ang_dir < 0.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x16;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 0x16;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* On the beams: gets away from the player. */
void Em35WayAct2(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (Em35WayBackCk(em, wk->way_no)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x14;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return;
    }
    if (Em35WayUpCk(em, wk->way_no)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x19;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em35WayDownCk(em, wk->way_no)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x1A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (Em35WayFrontCk(em, wk->way_no)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x10;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->pl_ang_dir > 0.0f) {
        if (Em35WayMoveCk(em, 1)) {
            return;
        }
    } else {
        if (Em35WayMoveCk(em, 0)) {
            return;
        }
    }
    em->r_no[0] = 1;
    em->r_no[1] = 0xF;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

/* Whether the player aims at him. */
bool Em35AimedCk(cEm35* em)
{
    float ang;
    Mtx mat;
    Vec pos;

    if (pPL->r_no[0] != 0) {
        return false;
    }
    if (pPL->r_no[1] != 6) {
        return false;
    }
    if (em->pl_dist > 144000000.0f) {
        return false;
    }
    if (pG->wep_no == WEP_KNIFE) {
        return false;
    }
    if (ItemMgr.bulletNumCurrent() == 0) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(45.0f)) {
        return false;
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

/* The beam of this kind that is nearest to pos, 0xFF = none. */
u8 Em35WayNo(Vec* pos, u8 type)
{
    u8 no = 0xFF;
    float min = 100000000.0f;
    float ang;
    float len;
    float dist;
    EM35_WAY* way;
    Mtx mat;
    Vec to;

    for (u8 i = 0; i < 17; i++) {
        way = &Em35_way[i];
        if (way->type != type) {
            continue;
        }
        if (ABSF(way->pos[0].y - pos->y) > 500.0f) {
            continue;
        }
        ang = GetXZAngle(&way->pos[0], &way->pos[1]);
        len = SQRTF(SQ_DIST_XZ(&way->pos[0], &way->pos[1]));
        PSMTXRotRad(mat, 'y', ang);
        TransMatrix(mat, way->pos[0]);
        PSMTXInverse(mat, mat);
        PSMTXMultVec(mat, pos, &to);
        if (to.z < 0.0f) {
            continue;
        }
        if (to.z > len) {
            continue;
        }
        dist = ABSF(to.x);
        if (dist > min) {
            continue;
        }
        min = dist;
        no = i;
    }
    return no;
}

/* Square of the distance to the end of the beam towards which ang points, or to the other one. */
float Em35WayDist(Vec* pos, float ang, u8 no, u8 back)
{
    EM35_WAY* way;
    u32 end;
    float dist;

    if (no == 0xFF) {
        return 0.0f;
    }
    way = &Em35_way[no];
    end = 0;
    switch (way->type) {
    case 0:
    default:
        if (ang > RAD(90.0f)) {
            end = 1;
        }
        if (ang < -RAD(90.0f)) {
            end = 1;
        }
        break;
    case 1:
        if (ang > 0.0f) {
            end = 1;
        }
        break;
    }
    if (back) {
        if (end) {
            end = 0;
        } else {
            end = 1;
        }
    }
    if (end == 0) {
        dist = SQ_DIST_XZ(pos, &way->pos[0]);
    } else {
        dist = SQ_DIST_XZ(pos, &way->pos[1]);
    }
    return dist;
}

/* Whether there is a beam in front of him and nothing in between. */
bool Em35WayFrontCk(cEm35* em, u8 no)
{
    EM35_WAY* way;
    Vec pos0;
    Vec pos1;

    if (no == 0xFF) {
        return false;
    }
    way = &Em35_way[no];
    switch (Em35WayDir(em->ang.y, no)) {
    case 0:
        if (way->next[0] == 0xFF) {
            return false;
        }
        break;
    case 1:
        if (way->next[1] == 0xFF) {
            return false;
        }
        break;
    default:
        return false;
    }
    pos0.x = 300.0f;
    pos0.y = 1000.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 1000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    pos0.x = -300.0f;
    pos0.y = 1000.0f;
    pos0.z = 0.0f;
    pos1.x = -300.0f;
    pos1.y = 1000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    return true;
}

/* Whether there is a beam behind him and nothing in between. */
bool Em35WayBackCk(cEm35* em, u8 no)
{
    EM35_WAY* way;
    Vec pos0;
    Vec pos1;

    if (no == 0xFF) {
        return false;
    }
    way = &Em35_way[no];
    switch (Em35WayDir(em->ang.y, no)) {
    case 0:
        if (way->next[1] == 0xFF) {
            return false;
        }
        break;
    case 1:
        if (way->next[0] == 0xFF) {
            return false;
        }
        break;
    default:
        return false;
    }
    pos0.x = 300.0f;
    pos0.y = 1000.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 1000.0f;
    pos1.z = -5500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    pos0.x = -300.0f;
    pos0.y = 1000.0f;
    pos0.z = 0.0f;
    pos1.x = -300.0f;
    pos1.y = 1000.0f;
    pos1.z = -5500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    return true;
}

/* Whether there are two beams in front of him. */
bool Em35WayFront2Ck(cEm35* em, u8 no)
{
    EM35_WAY* way;
    u8 next;

    if (no == 0xFF) {
        return false;
    }
    if (em->pl_dist < 100000000.0f) {
        return false;
    }
    if (!Em35WayFrontCk(em, no)) {
        return false;
    }
    way = &Em35_way[no];
    switch (Em35WayDir(em->ang.y, no)) {
    case 0:
        next = way->next[0];
        break;
    case 1:
        next = way->next[1];
        break;
    default:
        return false;
    }
    if (!Em35WayFrontCk(em, next)) {
        return false;
    }
    return true;
}

bool Em35WayUpCk(cEm35* em, u8 no)
{
    EM35_WAY* way;

    if (no == 0xFF) {
        return false;
    }
    if (em->pos.y > -6000.0f) {
        return false;
    }
    way = &Em35_way[no];
    return way->up != 0xFF;
}

bool Em35WayDownCk(cEm35* em, u8 no)
{
    EM35_WAY* way;

    if (no == 0xFF) {
        return false;
    }
    if (em->pos.y < -6000.0f) {
        return false;
    }
    way = &Em35_way[no];
    return way->down != 0xFF;
}

/* Whether he can jump to the beam that is behind the one above him. */
bool Em35WayJumpUpCk(cEm35* em, u8 no)
{
    EM35_WAY* way;
    Vec pos0;
    Vec pos1;

    if (no == 0xFF) {
        return false;
    }
    if (em->pos.y > -6000.0f) {
        return false;
    }
    if (!Em35WayUpCk(em, no)) {
        return false;
    }
    way = &Em35_way[no];
    way = &Em35_way[way->up];
    switch (Em35WayDir(em->ang.y, no)) {
    case 0:
        if (way->next[0] == 0xFF) {
            return false;
        }
        break;
    case 1:
        if (way->next[1] == 0xFF) {
            return false;
        }
        break;
    default:
        return false;
    }
    pos0.x = 300.0f;
    pos0.y = 5000.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = 5000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    pos0.x = -300.0f;
    pos0.y = 5000.0f;
    pos0.z = 0.0f;
    pos1.x = -300.0f;
    pos1.y = 5000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    return true;
}

/* Whether he can jump to the beam that is behind the one below him. */
bool Em35WayJumpDownCk(cEm35* em, u8 no)
{
    EM35_WAY* way;
    Vec pos0;
    Vec pos1;

    if (no == 0xFF) {
        return false;
    }
    if (em->pos.y < -6000.0f) {
        return false;
    }
    if (!Em35WayDownCk(em, no)) {
        return false;
    }
    way = &Em35_way[no];
    way = &Em35_way[way->down];
    switch (Em35WayDir(em->ang.y, no)) {
    case 0:
        if (way->next[1] == 0xFF) {
            return false;
        }
        break;
    case 1:
        if (way->next[0] == 0xFF) {
            return false;
        }
        break;
    default:
        return false;
    }
    pos0.x = 300.0f;
    pos0.y = -3000.0f;
    pos0.z = 0.0f;
    pos1.x = 300.0f;
    pos1.y = -3000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    pos0.x = -300.0f;
    pos0.y = -3000.0f;
    pos0.z = 0.0f;
    pos1.x = -300.0f;
    pos1.y = -3000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    return true;
}

/* Goes to one of the ends of the beam, or turns there to the next one. */
bool Em35WayMoveCk(cEm35* em, u8 back)
{
    EM35_WORK* wk = &em->wk;
    float dist = Em35WayDist(&em->pos, em->ang.y, wk->way_no, back);

    if (dist > 12250000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x17;
        em->r_no[2] = 0;
        em->r_no[3] = back;
        return true;
    }
    if (dist > 2250000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x16;
        em->r_no[2] = 0;
        em->r_no[3] = back;
        return true;
    }
    if (Em35WayNextCk(em->ang.y, wk->way_no, back)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x18;
        em->r_no[2] = 0;
        em->r_no[3] = back;
        return true;
    }
    return false;
}

/* Whether a beam follows on the side, seen from someone who looks in the direction ang. */
bool Em35WayNextCk(float ang, u8 no, u8 back)
{
    EM35_WAY* way;
    u32 dir;

    if (no == 0xFF) {
        return false;
    }
    way = &Em35_way[no];
    dir = Em35WayDir(ang, no);
    if (back) {
        switch (dir) {
        case 0:
            dir = 1;
            break;
        case 1:
            dir = 0;
            break;
        case 2:
            dir = 3;
            break;
        case 3:
            dir = 2;
            break;
        }
    }
    switch (dir) {
    case 0:
        if (way->left[0] != 0xFF) {
            return true;
        }
        break;
    case 1:
        if (way->left[1] != 0xFF) {
            return true;
        }
        break;
    case 2:
        if (way->next[0] != 0xFF) {
            return true;
        }
        break;
    case 3:
        if (way->next[1] != 0xFF) {
            return true;
        }
        break;
    }
    return false;
}

/* The direction on a beam: 0, 1 across one along x, 2, 3 across one along z. */
u32 Em35WayDir(float ang, u8 no)
{
    EM35_WAY* way;
    u32 dir;

    if (no == 0xFF) {
        return 0;
    }
    way = &Em35_way[no];
    dir = 0;
    switch (way->type) {
    case 0:
    default:
        if (ang > RAD(90.0f)) {
            dir = 1;
        }
        if (ang < -RAD(90.0f)) {
            dir = 1;
        }
        break;
    case 1:
        dir = 2;
        if (ang > 0.0f) {
            dir = 3;
        }
        break;
    }
    return dir;
}

int Em35GetDamage(cEm35* em)
{
    u32 near = 0;
    int damage;

    if (em->dmg_info.yarare->dist2 < 16000000.0f) {
        near = 1;
    }
    damage = 20;
    if (em->dmg_info.kind < WEP_NUM) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (em->type == 0) {
        if (Em35HeadHitCk(em)) {
            damage *= 2;
        }
    }
    return damage;
}

void Em35AimMotionSet(cEm35* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM35_WORK* wk = &em->wk;
    float rate = fabsf(wk->aim_rate);
    void* mot;
    void* seq;
    MOTION_INFO* info;

    MotionSetCore(em, &em->motion, mot0, mot3, wk->aim_hokan, flag, wk->aim_frame);
    if (wk->aim_rate < 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->aim_hokan, flag, wk->aim_frame);
    em->blend_motion = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->aim_hokan) {
        wk->aim_hokan--;
    }
    wk->aim_frame++;
    if (wk->aim_frame >= em->motion.seq_max_frame) {
        wk->aim_frame = 0;
    }
}

/* His heart beats as long as he lives. */
void Em35HeartMove(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0x34);
    float sca = SINF(wk->heart_ang) * 0.3f + 1.0f;

    parts->sca.x = sca;
    parts->sca.y = sca;
    parts->sca.z = sca;
    ScaleMatrix(parts->mat, parts->sca);
    if (em->hp > 0) {
        wk->heart_ang += RAD(9.0f);
        wk->heart_ang = LIMIT_ANGLE(wk->heart_ang);
    }
}

void cEm35::setDiePose()
{
    cEm35* em = this;

    em->atari_info.off();
    em->pos.x = 36817.0f;
    em->pos.y = -7963.56f;
    em->pos.z = -59757.32f;
    em->ang.x = 0.0f;
    em->ang.y = 0.0f;
    em->ang.z = 0.0f;
    MotionSetCore(em, &em->motion, EmMotion(em, 123), NULL, 0, 1, 0);
    MotionMove(em, NULL);
    em->r_no[0] = 3;
    em->r_no[1] = 1;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

void cEm35::setUpperStart()
{
    cEm35* em = this;
    EM35_WORK* wk = &em->wk;

    em->pos.x = 36500.0f;
    em->pos.y = -8000.0f;
    em->pos.z = -58220.0f;
    em->ang.x = 0.0f;
    em->ang.y = PI;
    em->ang.z = 0.0f;
    MotionSetCore(em, &em->motion, EmMotion(em, 72), NULL, 0, 5, 0);
    MotionMove(em, NULL);
    wk->flag &= ~0x40;
    em->be_flag |= BE_CLOTH_RESET;
    em->r_no[0] = 1;
    em->r_no[1] = 0xF;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

/* Whether he comes down on the player. */
bool Em35DropAtkCk(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;

    if (wk->target_ang > RAD(30.0f)) {
        return false;
    }
    if (wk->target_dist < 56250000.0f) {
        return false;
    }
    if (em->hp > em->max_hp / 10 * 8) {
        return false;
    }
    if (pG->rank < 4) {
        return false;
    }
    pos0.x = 0.0f;
    pos0.y = 500.0f;
    pos0.z = 0.0f;
    pos1.x = 0.0f;
    pos1.y = 500.0f;
    pos1.z = 10000.0f;
    PSMTXMultVec(em->mat, &pos0, &pos0);
    PSMTXMultVec(em->mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return false;
    }
    em->r_no[0] = 1;
    em->r_no[1] = 2;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

/* The four things that hang on him. */
void Em35ObjSet(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    if (em->type != 0) {
        return;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    for (u32 i = 0; i < 4; i++) {
        wk->obj[i] = SetObj00(DataAdr(em->motion_data, 155), DataAdr(em->motion_data, 156), &pos, &ang);
        if (wk->obj[i] == NULL) {
            continue;
        }
        wk->obj[i]->sca.x = 0.7f;
        wk->obj[i]->sca.y = 0.7f;
        wk->obj[i]->sca.z = 0.7f;
        wk->obj[i]->light_info.flag = 0x80;
        OyaSetObj00(wk->obj[i], em, i + 2);
        wk->obj[i]->atari_info.off();
    }
}

void Em35ObjMove(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->type != 0) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        if (wk->obj[i] == NULL) {
            continue;
        }
        if (STA_CK(STATUS_FLAG_25) && em->hp > 0) {
            wk->obj[i]->be_flag |= BE_TRANS;
            wk->obj[i]->model_type = 0;
        } else {
            wk->obj[i]->be_flag &= ~BE_TRANS;
            wk->obj[i]->model_type = 1;
        }
    }
}
