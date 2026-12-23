#include "include_asm.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em35.h"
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
#include "light.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pen_cloth.h"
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
void Em35DamageCk(cEm35* em);
void Em35DamageCk2(cEm35* em);
void Em35_R0_Init(cEm35* em);
void Em35_R0_Move(cEm35* em);
void Em35_R1_ck_none(cEm35* em);
void Em35_R1_0E(cEm35* em);
void Em35_R1_1F(cEm35* em);
void Em35_R1_00(cEm35* em);
void Em35_R1_01(cEm35* em);
void Em35_R1_02(cEm35* em);
void Em35_R1_03(cEm35* em);
void Em35_R1_04(cEm35* em);
void Em35_R1_ck_06(cEm35* em);
void Em35_R1_06(cEm35* em);
void Em35_R1_07(cEm35* em);
void Em35PlCatch_00(cPlayer* pl);
void Em35ActAvoid(cEm* e);
void Em35PlAvoid_00(cPlayer* pl);
void Em35_R1_0B(cEm35* em);
void Em35PlDamage_00(cPlayer* pl);
void Em35_R1_05(cEm35* em);
void Em35_R1_08(cEm35* em);
void Em35PlDamage_01(cPlayer* pl);
void Em35_R1_ck_09(cEm35* em);
void Em35_R1_09(cEm35* em);
void Em35_R1_0A(cEm35* em);
void Em35PlCatch_01(cPlayer* pl);
void Em35ActAvoid2(cEm* e);
void Em35PlAvoid_01(cPlayer* pl);
void Em35PlAvoidCamera(cEm35* em);
void Em35PlDamage_02(cPlayer* pl);
void Em35PlDamageCamera(cEm35* em);
void Em35_R1_ck_0C(cEm35* em);
void Em35_R1_0C(cEm35* em);
void Em35_R1_0D(cEm35* em);
void Em35PlCatch_02(cPlayer* pl);
void Em35_R1_0F(cEm35* em);
void Em35_R1_10(cEm35* em);
void Em35_R1_11(cEm35* em);
void Em35_R1_12(cEm35* em);
void Em35_R1_13(cEm35* em);
void Em35_R1_14(cEm35* em);
void Em35_R1_15(cEm35* em);
void Em35_R1_16(cEm35* em);
void Em35_R1_17(cEm35* em);
void Em35_R1_18(cEm35* em);
void Em35_R1_19(cEm35* em);
void Em35_R1_1A(cEm35* em);
void Em35_R1_1B(cEm35* em);
void Em35_R1_1C(cEm35* em);
void Em35_R1_1D(cEm35* em);
void Em35_R1_1E(cEm35* em);
void Em35_R1_20(cEm35* em);
void Em35_R1_21(cEm35* em);
void Em35_R1_22(cEm35* em);
void Em35_R0_Damage(cEm35* em);
void Em35_R1_Dm_00(cEm35* em);
void Em35_R1_Dm_01(cEm35* em);
void Em35_R1_Dm_02(cEm35* em);
void Em35_R1_Dm_03(cEm35* em);
void Em35_R1_Dm_04(cEm35* em);
void Em35_R1_Dm_05(cEm35* em);
void Em35_R0_Die(cEm35* em);
void Em35_R1_Die_00(cEm35* em);
void Em35_R1_Die_01(cEm35* em);
void Em35RouteCk(cEm35* em);
void Em35NeckMove(cEm35* em);
bool Em35AtkHitCk(cEm35* em, u32 no, int parts);
bool Em35PlWindowCk(cEm35* em);
bool Em35HeadHitCk(cEm35* em);
bool Em35CatchCk(cEm35* em);
void Em35StartPosSet(cEm35* em);
bool Em35PlBackCk(cEm35* em);
void Em35ClothSet(cEm35* em);
void Em35ClothMove(cEm35* em);
void Em35ClothSet2(cEm35* em);
void Em35ClothMove2(cEm35* em);
void Em35ClothSet3(cEm35* em);
void Em35ClothMove3(cEm35* em);
void Em35WayAct(cEm35* em);
void Em35WayAct2(cEm35* em);
bool Em35AimedCk(cEm35* em);
u8 Em35WayNo(Vec* pos, u8 type);
float Em35WayDist(Vec* pos, float ang, u8 no, u8 back);
bool Em35WayFrontCk(cEm35* em, u8 no);
bool Em35WayBackCk(cEm35* em, u8 no);
bool Em35WayFront2Ck(cEm35* em, u8 no);
bool Em35WayUpCk(cEm35* em, u8 no);
bool Em35WayDownCk(cEm35* em, u8 no);
bool Em35WayJumpUpCk(cEm35* em, u8 no);
bool Em35WayJumpDownCk(cEm35* em, u8 no);
bool Em35WayMoveCk(cEm35* em, u8 no);
bool Em35WayNextCk(float ang, u8 no, u8 back);
u32 Em35WayDir(float ang, u8 no);
int Em35GetDamage(cEm35* em);
void Em35AimMotionSet(cEm35* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag);
void Em35HeartMove(cEm35* em);
bool Em35DropAtkCk(cEm35* em);
void Em35ObjSet(cEm35* em);
void Em35ObjMove(cEm35* em);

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

INCLUDE_ASM(Em35DamageCk__FP5cEm35);

INCLUDE_ASM(Em35DamageCk2__FP5cEm35);

INCLUDE_ASM(move__5cEm35);

INCLUDE_ASM(Em35_R0_Init__FP5cEm35);

void Em35_R0_Move(cEm35* em)
{
    Em35_R1_tbl[em->r_no[1] * 2](em);
    Em35_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em35_R1_ck_none(cEm35* em)
{
}

INCLUDE_ASM(Em35_R1_0E__FP5cEm35);

INCLUDE_ASM(Em35_R1_1F__FP5cEm35);

INCLUDE_ASM(Em35_R1_00__FP5cEm35);

INCLUDE_ASM(Em35_R1_01__FP5cEm35);

INCLUDE_ASM(Em35_R1_02__FP5cEm35);

INCLUDE_ASM(Em35_R1_03__FP5cEm35);

INCLUDE_ASM(Em35_R1_04__FP5cEm35);

INCLUDE_ASM(Em35_R1_ck_06__FP5cEm35);

INCLUDE_ASM(Em35_R1_06__FP5cEm35);

INCLUDE_ASM(Em35_R1_07__FP5cEm35);

void Em35PlCatch_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->field_0x480 = pPL->field_0x490->field_0x480;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0: {
        Vec ofs;

        pl->atari_info.flag &= ~0x300;
        ofs.x = -101.81f;
        ofs.y = 0.0f;
        ofs.z = 3473.71f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->field_0x490->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->field_0x490->field_0x10, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 147), NULL, 5, 1, 0);
        pl->atari_info.set(400.0f * 1.2f, 400.0f, 10);
        pl->dmg_info.set(0, 0);
        pl->r_no[2]++;
    }
    case 1:
        MotionMove(pl, NULL);
        pl->r_no[2] = pl->field_0x490->r_no[2];
        if (*(u16*)pPL->field_0x490->r_no != 0x701) {
            SndStop(pl->field_0x4d0, 0);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.field_0xd4 > 72.7f && pl->motion.field_0xd4 < 73.3f) {
            pl->field_0x4d0 = SndCall(8, 0x4B, &pl->pos, pl->field_0x490->id, 0, pl);
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        if (pl->motion.field_0xd4 > 157.7f && pl->motion.field_0xd4 < 158.3f) {
            pl->field_0x4d0 = SndCall(8, 0x4D, &pl->pos, pl->field_0x490->id, 0, pl);
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        break;
    case 2: {
        Vec ofs;

        ofs.x = 30.01f;
        ofs.y = 0.0f;
        ofs.z = 244.65f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->field_0x490->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->field_0x490->field_0x10, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 148), NULL, 0, 1, 0);
        SndStop(pl->field_0x4d0, 0);
        SndCall(1, 0x3D, &pPL->pos, pPL->id, 0, pPL);
        pl->r_no[2]++;
    }
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (*(u16*)pPL->field_0x490->r_no != 0x701) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

/* The button to get out of the way was pressed. */
void Em35ActAvoid(cEm* e)
{
    cEm35* em = (cEm35*)e;
    EM35_WORK* wk = &em->wk;

    wk->field_0xb45 = 1;
    SetPlDamage(em, Em35PlAvoid_00);
    GameAddPoint(LVADD_9);
}

void Em35PlAvoid_00(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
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
    pl->field_0x480 = pl->field_0x484;
}

INCLUDE_ASM(Em35_R1_0B__FP5cEm35);

void Em35PlDamage_00(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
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
        if (pl->motion.field_0xd4 > 39.7f && pl->motion.field_0xd4 < 40.3f) {
            SndCall(5, 5, &pPL->pos, pPL->id, 0, pPL);
            SndCall(1, 0x12, &pPL->pos, pPL->id, 0, pPL);
            SndCall(1, 7, &pPL->pos, pPL->id, 0, pPL);
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

INCLUDE_ASM(Em35_R1_05__FP5cEm35);

INCLUDE_ASM(Em35_R1_08__FP5cEm35);

void Em35PlDamage_01(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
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
    pl->field_0x480 = pl->field_0x484;
}

INCLUDE_ASM(Em35_R1_ck_09__FP5cEm35);

INCLUDE_ASM(Em35_R1_09__FP5cEm35);

INCLUDE_ASM(Em35_R1_0A__FP5cEm35);

void Em35PlCatch_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0: {
        Vec ofs;

        pl->atari_info.flag &= ~0x300;
        ofs.x = 755.75f;
        ofs.y = 0.0f;
        ofs.z = 2621.64f;
        pl->ang.x = 0.0f;
        pl->ang.y = pl->field_0x490->ang.y + PI;
        pl->ang.z = 0.0f;
        LIMIT_ANGLE(pl->ang.y);
        PSMTXMultVec(pl->field_0x490->field_0x10, &ofs, &pl->pos);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 144), NULL, 0, 1, 0);
        pl->field_0x4d0 = 100;
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2C, 0x10, 0, 0, pl, NULL);
        pl->r_no[2]++;
    }
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            if (pl->field_0x4d0 == 0) {
                pG->pl_life = 0;
            }
        }
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

void Em35ActAvoid2(cEm* e)
{
    SetPlDamage(e, Em35PlAvoid_01);
    GameAddPoint(LVADD_9);
}

void Em35PlAvoid_01(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0:
        if (Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, PI) < 0.0f) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 152), EmMotion(pl, 153), 3, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 152), EmMotion(pl, 153), 3, 0x41, 0);
        }
        GameAddPoint(LVADD_11);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->field_0x4d0 = 50;
        pl->field_0x4d4 = 15;
        pl->r_no[2]++;
    case 1:
        Em35PlAvoidCamera((cEm35*)pl->field_0x490);
        if (pl->field_0x4d4) {
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, RAD(11.25f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        MotionMove(pl, NULL);
        if (pl->motion.field_0xd4 > 11.7f && pl->motion.field_0xd4 < 12.3f) {
            EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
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
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PSMTXMultVec(pPL->field_0x10, &target, &target);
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
    pl->field_0x480 = pl->field_0x490->field_0x480;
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
        Em35PlDamageCamera((cEm35*)pl->field_0x490);
        if (MotionMove(pl, NULL) && pG->pl_life > 0) {
            pPL->setRno(1, 0, 10, 0);
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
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
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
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

INCLUDE_ASM(Em35_R1_ck_0C__FP5cEm35);

INCLUDE_ASM(Em35_R1_0C__FP5cEm35);

INCLUDE_ASM(Em35_R1_0D__FP5cEm35);

INCLUDE_ASM(Em35PlCatch_02__FP7cPlayer);

INCLUDE_ASM(Em35_R1_0F__FP5cEm35);

INCLUDE_ASM(Em35_R1_10__FP5cEm35);

INCLUDE_ASM(Em35_R1_11__FP5cEm35);

INCLUDE_ASM(Em35_R1_12__FP5cEm35);

INCLUDE_ASM(Em35_R1_13__FP5cEm35);

INCLUDE_ASM(Em35_R1_14__FP5cEm35);

INCLUDE_ASM(Em35_R1_15__FP5cEm35);

INCLUDE_ASM(Em35_R1_16__FP5cEm35);

INCLUDE_ASM(Em35_R1_17__FP5cEm35);

INCLUDE_ASM(Em35_R1_18__FP5cEm35);

INCLUDE_ASM(Em35_R1_19__FP5cEm35);

INCLUDE_ASM(Em35_R1_1A__FP5cEm35);

INCLUDE_ASM(Em35_R1_1B__FP5cEm35);

INCLUDE_ASM(Em35_R1_1C__FP5cEm35);

INCLUDE_ASM(Em35_R1_1D__FP5cEm35);

INCLUDE_ASM(Em35_R1_1E__FP5cEm35);

INCLUDE_ASM(Em35_R1_20__FP5cEm35);

INCLUDE_ASM(Em35_R1_21__FP5cEm35);

INCLUDE_ASM(Em35_R1_22__FP5cEm35);

void Em35_R0_Damage(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em35_Dm_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em35_R1_Dm_00__FP5cEm35);

INCLUDE_ASM(Em35_R1_Dm_01__FP5cEm35);

INCLUDE_ASM(Em35_R1_Dm_02__FP5cEm35);

INCLUDE_ASM(Em35_R1_Dm_03__FP5cEm35);

INCLUDE_ASM(Em35_R1_Dm_04__FP5cEm35);

INCLUDE_ASM(Em35_R1_Dm_05__FP5cEm35);

void Em35_R0_Die(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em35_Die_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em35_R1_Die_00__FP5cEm35);

INCLUDE_ASM(Em35_R1_Die_01__FP5cEm35);

INCLUDE_ASM(Em35RouteCk__FP5cEm35);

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
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    if (wk->flag & 0x10) {
        ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f));
        wk->field_0x950 = wk->field_0x950 * 0.95f + ang * 0.05f;
    } else {
        wk->field_0x950 *= 0.95f;
    }
    if (em->field_0x11d == 1) {
        parts = em->getPartsPtr(3);
        parts->field_0x114 |= 0x40000000;
        parts->field_0x1b0.x = 0.0f;
        parts->field_0x1b0.y = wk->field_0x950;
        parts->field_0x1b0.z = 0.0f;
    } else {
        ang = wk->field_0x950 * 0.25f;
        parts = em->getPartsPtr(2);
        parts->field_0x114 |= 0x40000000;
        parts->field_0x1b0.x = 0.0f;
        parts->field_0x1b0.y = ang;
        parts->field_0x1b0.z = 0.0f;
        parts = em->getPartsPtr(3);
        parts->field_0x114 |= 0x40000000;
        parts->field_0x1b0.x = 0.0f;
        parts->field_0x1b0.y = ang;
        parts->field_0x1b0.z = 0.0f;
        parts = em->getPartsPtr(4);
        parts->field_0x114 |= 0x40000000;
        parts->field_0x1b0.x = 0.0f;
        parts->field_0x1b0.y = ang;
        parts->field_0x1b0.z = 0.0f;
        parts = em->getPartsPtr(5);
        parts->field_0x114 |= 0x40000000;
        parts->field_0x1b0.x = 0.0f;
        parts->field_0x1b0.y = ang;
        parts->field_0x1b0.z = 0.0f;
    }
}

/* Whether one of his arms hits the player; no = the attack, parts = the part of the arm. */
bool Em35AtkHitCk(cEm35* em, u32 no, int parts)
{
    EM35_WORK* wk = &em->wk;
    cParts* p;
    ATK_INFO* atk;
    int hit;

    if (wk->field_0xb44) {
        return false;
    }
    atk = &Em35_atk[no];
    p = em->getPartsPtr(parts);
    hit = EmAtkHitCk(atk, &p->world, &p->field_0xa0, 0);
    if (hit) {
        if (hit & 1) {
            wk->field_0xb44 = 1;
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
                    pPL->ang.y = GetXZAngle(&p->world, &p->field_0xa0);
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
            wk->field_0xb44 = 1;
        }
        QuakeExec(0, 0, 5, 22.0f, 2);
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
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

    if (yarare->field_0x2e == 3) {
        return true;
    }
    if (yarare->field_0x2e == 4) {
        return true;
    }
    if (yarare->field_0x2e == 5) {
        return true;
    }
    return yarare->field_0x2e == 6;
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
    if (!(em->motion.field_0xcc & 2)) {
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
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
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
    PSMTXInverse(pPL->field_0x10, mat);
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

    if (em->field_0x11d != 1) {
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

    if (em->field_0x11d != 1) {
        return;
    }
    if (wk->flag & 0x40) {
        return;
    }
    PenClothMove2(em, &wk->cloth);
    for (u32 i = 0x35; i < 0x42; i++) {
        parts = em->getPartsPtr(i);
        PSMTXConcat(parts->parent->field_0x10, parts->field_0x50, parts->field_0x10);
        parts->world.x = parts->field_0x10[3][0];
        parts->world.y = parts->field_0x10[3][1];
        parts->world.z = parts->field_0x10[3][2];
    }
}

void Em35ClothSet2(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->field_0x11d != 1) {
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
    if (em->field_0x11d != 1) {
        return;
    }
    PenClothMove3(em, &em->wk.cloth2, 0);
}

void Em35ClothSet3(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->field_0x11d != 0) {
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
    if (em->field_0x11d != 0) {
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
        if (em->pl_dist < 9000000.0f && wk->field_0x7b4 < RAD(15.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1D;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 9000000.0f && wk->field_0x7b4 < RAD(60.0f) && (Rnd() & 1)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1C;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (em->pl_dist < 9000000.0f && wk->field_0x7b4 > RAD(120.0f) && (Rnd() & 1)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1C;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->field_0x7b4 < RAD(55.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x1E;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (wk->field_0x7b4 > RAD(90.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x15;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->field_0x7b4 > RAD(45.0f)) {
        if (wk->field_0x7b0 < 0.0f) {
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
    if (wk->field_0x7b0 < 0.0f) {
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
    if (wk->field_0x7b0 > 0.0f) {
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
    if (pG->field_0x7ee2 == 0x10) {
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
    PSMTXInverse(pPL->getPartsPtr(10)->field_0x10, mat);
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
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    pos0.x = -300.0f;
    pos0.y = 1000.0f;
    pos0.z = 0.0f;
    pos1.x = -300.0f;
    pos1.y = 1000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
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
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    pos0.x = -300.0f;
    pos0.y = 1000.0f;
    pos0.z = 0.0f;
    pos1.x = -300.0f;
    pos1.y = 1000.0f;
    pos1.z = -5500.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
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
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    pos0.x = -300.0f;
    pos0.y = 5000.0f;
    pos0.z = 0.0f;
    pos1.x = -300.0f;
    pos1.y = 5000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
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
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0x100800)) {
        return false;
    }
    pos0.x = -300.0f;
    pos0.y = -3000.0f;
    pos0.z = 0.0f;
    pos1.x = -300.0f;
    pos1.y = -3000.0f;
    pos1.z = 5500.0f;
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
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

    if (em->dmg_info.yarare->field_0x30 < 16000000.0f) {
        near = 1;
    }
    damage = 20;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (em->field_0x11d == 0) {
        if (Em35HeadHitCk(em)) {
            damage *= 2;
        }
    }
    return damage;
}

void Em35AimMotionSet(cEm35* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM35_WORK* wk = &em->wk;
    float rate = fabsf(wk->field_0xa44);
    void* mot;
    void* seq;
    MOTION_INFO* info;

    MotionSetCore(em, &em->motion, mot0, mot3, wk->field_0xa48, flag, wk->field_0xa4c);
    if (wk->field_0xa44 < 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->field_0xa48, flag, wk->field_0xa4c);
    em->field_0x310 = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->field_0xa48) {
        wk->field_0xa48--;
    }
    wk->field_0xa4c++;
    if (wk->field_0xa4c >= em->motion.field_0xdc) {
        wk->field_0xa4c = 0;
    }
}

/* His heart beats as long as he lives. */
void Em35HeartMove(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(0x34);
    float sca = SINF(wk->field_0xa14) * 0.3f + 1.0f;

    parts->sca.x = sca;
    parts->sca.y = sca;
    parts->sca.z = sca;
    ScaleMatrix(parts->field_0x10, parts->sca);
    if (em->hp > 0) {
        wk->field_0xa14 += RAD(9.0f);
        wk->field_0xa14 = LIMIT_ANGLE(wk->field_0xa14);
    }
}

INCLUDE_ASM(setDiePose__5cEm35);

INCLUDE_ASM(setUpperStart__5cEm35);

/* Whether he comes down on the player. */
bool Em35DropAtkCk(cEm35* em)
{
    EM35_WORK* wk = &em->wk;
    Vec pos0;
    Vec pos1;

    if (wk->field_0x7c4 > RAD(30.0f)) {
        return false;
    }
    if (wk->field_0x7c8 < 56250000.0f) {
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
    PSMTXMultVec(em->field_0x10, &pos0, &pos0);
    PSMTXMultVec(em->field_0x10, &pos1, &pos1);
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

    if (em->field_0x11d != 0) {
        return;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    for (u32 i = 0; i < 4; i++) {
        wk->field_0xa1c[i] = SetObj00(DataAdr(em->field_0x480, 155), DataAdr(em->field_0x480, 156), &pos, &ang);
        if (wk->field_0xa1c[i] == NULL) {
            continue;
        }
        wk->field_0xa1c[i]->sca.x = 0.7f;
        wk->field_0xa1c[i]->sca.y = 0.7f;
        wk->field_0xa1c[i]->sca.z = 0.7f;
        wk->field_0xa1c[i]->light_info.flag = 0x80;
        OyaSetObj00(wk->field_0xa1c[i], em, i + 2);
        wk->field_0xa1c[i]->atari_info.off();
    }
}

void Em35ObjMove(cEm35* em)
{
    EM35_WORK* wk = &em->wk;

    if (em->field_0x11d != 0) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        if (wk->field_0xa1c[i] == NULL) {
            continue;
        }
        if (STA_CK(STATUS_FLAG_25) && em->hp > 0) {
            wk->field_0xa1c[i]->be_flag |= 2;
            wk->field_0xa1c[i]->field_0x156 = 0;
        } else {
            wk->field_0xa1c[i]->be_flag &= ~2;
            wk->field_0xa1c[i]->field_0x156 = 1;
        }
    }
}

/* inline functions */
INCLUDE_ASM(beginEvent__5cUnitUi);

INCLUDE_ASM(endEvent__5cUnitUi);

INCLUDE_ASM(_$_5cEm35);

INCLUDE_ASM(__tf5cEm35);

INCLUDE_ASM(__tf5cUnit);

INCLUDE_ASM(_$_5cUnit);

INCLUDE_ASM(__dl__5cUnitPvUi);
