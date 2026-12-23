#include "include_asm.h"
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
void Em36DamageCk(cEm36* em);
void Em36_R0_Init(cEm36* em);
void Em36_R0_Move(cEm36* em);
void Em36_R1_ck_none(cEm36* em);
void Em36_R1_1A(cEm36* em);
void Em36_R1_1B(cEm36* em);
void Em36_R1_1C(cEm36* em);
void Em36_R1_1D(cEm36* em);
void Em36_R1_1E(cEm36* em);
void Em36_R1_00(cEm36* em);
void Em36_R1_01(cEm36* em);
void Em36_R1_02(cEm36* em);
void Em36_R1_03(cEm36* em);
void Em36_R1_04(cEm36* em);
void Em36_R1_05(cEm36* em);
void Em36_R1_06(cEm36* em);
void Em36_R1_07(cEm36* em);
void Em36_R1_08(cEm36* em);
void Em36_R1_09(cEm36* em);
void Em36PlDamage_00(cPlayer* pl);
void Em36SubDamage_00(cSubChar* sub);
void Em36_R1_ck_0A(cEm36* em);
void Em36_R1_0A(cEm36* em);
void Em36_R1_0B(cEm36* em);
void Em36PlCatch_00(cPlayer* pl);
void Em36_R1_ck_0C(cEm36* em);
void Em36_R1_0C(cEm36* em);
void Em36_R1_0D(cEm36* em);
void Em36PlCatch_01(cPlayer* pl);
void Em36_R1_0E(cEm36* em);
void Em36PlCatch_02(cPlayer* pl);
void Em36_R1_ck_0F(cEm36* em);
void Em36_R1_0F(cEm36* em);
void Em36_R1_17(cEm36* em);
void Em36_R1_18(cEm36* em);
void Em36_R1_19(cEm36* em);
void Em36_R1_10(cEm36* em);
void Em36_R1_11(cEm36* em);
void Em36_R1_12(cEm36* em);
void Em36_R1_13(cEm36* em);
void Em36_R1_ck_14(cEm36* em);
void Em36_R1_14(cEm36* em);
void Em36_R1_15(cEm36* em);
void Em36PlCatch_03(cPlayer* pl);
void Em36_R1_16(cEm36* em);
void Em36_R0_Damage(cEm36* em);
void Em36_R1_Dm_00(cEm36* em);
void Em36_R1_Dm_01(cEm36* em);
void Em36_R1_Dm_02(cEm36* em);
void Em36_R1_Dm_03(cEm36* em);
void Em36_R1_Dm_04(cEm36* em);
void Em36_R1_Dm_05(cEm36* em);
void Em36_R0_Die(cEm36* em);
void Em36_R1_Die_00(cEm36* em);
void Em36_R1_Die_01(cEm36* em);
void Em36RouteCk(cEm36* em);
void Em36WaistMove(cEm36* em);
bool Em36PartsHitCk(cEm36* em, u32 no, int parts);
bool Em36AtkHitCk(cEm36* em, u32 no, Vec* pos, Vec* old);
int Em36HitPartsNo(cEm36* em);
int Em36PartsBreak(cEm36* em);
bool Em36CrawlCk(cEm36* em);
void Em36PartsRevive(cEm36* em);
void Em36YarareSwitch(cEm36* em);
bool Em36CatchCk(cEm36* em);
bool Em36CatchCk2(cEm36* em);
bool Em36CatchCk3(cEm36* em);
bool Em36WallBetweenCk(cEm36* em);
void Em36ParasiteSet(cEm36* em);
void Em36ParasiteMove(cEm36* em);
void Em36FloorMove(cEm36* em);
int Em36GetDamage(cEm36* em);
void Em36HitEffSet(cEm36* em, u32 no);
void Em36DoorCk(cEm36* em);
bool Em36NextAct(cEm36* em);
void Em36SetPartsModel(cEm36* em, u32 no, u32 type);
void Em36EffMove(cEm36* em);
void Em36PartsLost(cEm36* em, u32 no);
void Em36BloodSet(cEm36* em);
bool Em36FindCk(cEm36* em);
bool Em36WallCk(cEm36* em);
bool Em36WallAngCk(cEm36* em);
void Em36BreathSe(cEm36* em);
void Em36MotionVoice(cEm36* em);
void Em36SetVoice(cEm36* em, u32 no, u32 wait);
void Em36NeedleMove(cEm36* em);
bool Em36FlashCk(cEm36* em);
void Em36ScaleMove(cEm36* em);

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
     10,  17,  22,  23,  24,  25,  18,  19,  20,  21,  26,  27,  28,  29,  30,  31,
     33,  32,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,
     63,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,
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

INCLUDE_ASM(Em36DamageCk__FP5cEm36);
INCLUDE_ASM(move__5cEm36);
INCLUDE_ASM(Em36_R0_Init__FP5cEm36);

void Em36_R0_Move(cEm36* em)
{
    Em36_R1_tbl[em->r_no[1] * 2](em);
    Em36_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em36_R1_ck_none(cEm36* em)
{
}

INCLUDE_ASM(Em36_R1_1A__FP5cEm36);
INCLUDE_ASM(Em36_R1_1B__FP5cEm36);
INCLUDE_ASM(Em36_R1_1C__FP5cEm36);
INCLUDE_ASM(Em36_R1_1D__FP5cEm36);
INCLUDE_ASM(Em36_R1_1E__FP5cEm36);
INCLUDE_ASM(Em36_R1_00__FP5cEm36);
INCLUDE_ASM(Em36_R1_01__FP5cEm36);
INCLUDE_ASM(Em36_R1_02__FP5cEm36);
INCLUDE_ASM(Em36_R1_03__FP5cEm36);
INCLUDE_ASM(Em36_R1_04__FP5cEm36);
INCLUDE_ASM(Em36_R1_05__FP5cEm36);
INCLUDE_ASM(Em36_R1_06__FP5cEm36);
INCLUDE_ASM(Em36_R1_07__FP5cEm36);
INCLUDE_ASM(Em36_R1_08__FP5cEm36);
INCLUDE_ASM(Em36_R1_09__FP5cEm36);
INCLUDE_ASM(Em36PlDamage_00__FP7cPlayer);
INCLUDE_ASM(Em36SubDamage_00__FP8cSubChar);
INCLUDE_ASM(Em36_R1_ck_0A__FP5cEm36);
INCLUDE_ASM(Em36_R1_0A__FP5cEm36);
INCLUDE_ASM(Em36_R1_0B__FP5cEm36);
INCLUDE_ASM(Em36PlCatch_00__FP7cPlayer);
INCLUDE_ASM(Em36_R1_ck_0C__FP5cEm36);
INCLUDE_ASM(Em36_R1_0C__FP5cEm36);
INCLUDE_ASM(Em36_R1_0D__FP5cEm36);
INCLUDE_ASM(Em36PlCatch_01__FP7cPlayer);
INCLUDE_ASM(Em36_R1_0E__FP5cEm36);
INCLUDE_ASM(Em36PlCatch_02__FP7cPlayer);
INCLUDE_ASM(Em36_R1_ck_0F__FP5cEm36);
INCLUDE_ASM(Em36_R1_0F__FP5cEm36);
INCLUDE_ASM(Em36_R1_17__FP5cEm36);
INCLUDE_ASM(Em36_R1_18__FP5cEm36);
INCLUDE_ASM(Em36_R1_19__FP5cEm36);
INCLUDE_ASM(Em36_R1_10__FP5cEm36);
INCLUDE_ASM(Em36_R1_11__FP5cEm36);
INCLUDE_ASM(Em36_R1_12__FP5cEm36);
INCLUDE_ASM(Em36_R1_13__FP5cEm36);
INCLUDE_ASM(Em36_R1_ck_14__FP5cEm36);
INCLUDE_ASM(Em36_R1_14__FP5cEm36);
INCLUDE_ASM(Em36_R1_15__FP5cEm36);
INCLUDE_ASM(Em36PlCatch_03__FP7cPlayer);
INCLUDE_ASM(Em36_R1_16__FP5cEm36);

void Em36_R0_Damage(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em36_Dm_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em36_R1_Dm_00__FP5cEm36);
INCLUDE_ASM(Em36_R1_Dm_01__FP5cEm36);
INCLUDE_ASM(Em36_R1_Dm_02__FP5cEm36);
INCLUDE_ASM(Em36_R1_Dm_03__FP5cEm36);
INCLUDE_ASM(Em36_R1_Dm_04__FP5cEm36);
INCLUDE_ASM(Em36_R1_Dm_05__FP5cEm36);

void Em36_R0_Die(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em36_Die_tbl[em->r_no[1]](em);
}

INCLUDE_ASM(Em36_R1_Die_00__FP5cEm36);
INCLUDE_ASM(Em36_R1_Die_01__FP5cEm36);
INCLUDE_ASM(Em36RouteCk__FP5cEm36);

void Em36WaistMove(cEm36* em)
{
    Vec ang;
}

bool Em36PartsHitCk(cEm36* em, u32 no, int parts)
{
    cParts* p = em->getPartsPtr(parts);

    return Em36AtkHitCk(em, no, &p->world, &p->field_0xa0);
}

INCLUDE_ASM(Em36AtkHitCk__FP5cEm36UiP6tagVecT2);

int Em36HitPartsNo(cEm36* em)
{
    if (em->dmg_info.yarare == NULL) {
        return 0;
    }
    switch (em->dmg_info.yarare->field_0x2e) {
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

int Em36PartsBreak(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    cParts* parts;

    switch (Em36HitPartsNo(em)) {
    case 0:
    default:
        if (!(wk->lost & 0x20)) {
            wk->lost |= 0x20;
            Em36SetPartsModel(em, 0, 1);
            EstSet(em, -1, NULL, NULL, 0x2D, 1, 0, wk->field_0x974, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x3B, 0, wk->field_0x974, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->field_0x96c = 91;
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
            EffectEspDelete(1, wk->field_0x971, em, NULL);
            EffectEspgenDelete(1, wk->field_0x971, em);
            EffectEfmDelete(1, wk->field_0x971, em);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x12, 0, wk->field_0x974, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->field_0x96c = 91;
            wk->lost_time[1] = 450;
            break;
        }
        return 0;
    case 2:
        if (!(wk->lost & 1)) {
            wk->lost |= 1;
            Em36SetPartsModel(em, 2, 1);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x1B, 0, wk->field_0x974, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x35, 0, wk->field_0x974, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->field_0x96c = 91;
            wk->lost_time[2] = 450;
            break;
        }
        return 0;
    case 3:
        if (!(wk->lost & 2)) {
            wk->lost |= 2;
            Em36SetPartsModel(em, 3, 1);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x1C, 0, wk->field_0x974, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x36, 0, wk->field_0x974, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->field_0x96c = 91;
            wk->lost_time[3] = 450;
            break;
        }
        return 0;
    case 4:
        if (!(wk->lost & 4)) {
            wk->lost |= 4;
            Em36SetPartsModel(em, 4, 1);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x1D, 0, wk->field_0x974, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x2D, 0x37, 0, wk->field_0x974, em, NULL);
            SndCall(8, 0x18, &em->pos, em->id, 0, em);
            wk->field_0x96c = 91;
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
        EstSet(em, -1, NULL, NULL, 0x2D, 0x1E, 0, wk->field_0x974, em, NULL);
        EstSet(em, -1, NULL, NULL, 0x2D, 0x38, 0, wk->field_0x974, em, NULL);
        SndCall(8, 0x18, &em->pos, em->id, 0, em);
        wk->field_0x96c = 91;
        wk->lost_time[5] = 450;
        break;
    }
    return 1;
}

bool Em36CrawlCk(cEm36* em)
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

void Em36PartsRevive(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    cParts* parts;

    if (em->hp <= 0) {
        return;
    }
    if (wk->lost & 0x10) {
        if (wk->lost_time[1] == 9) {
            EstSet(em, -1, NULL, NULL, 0x2D, 0x39, 0, wk->field_0x974, em, NULL);
        }
        if (wk->lost_time[1] == 0) {
            wk->lost &= ~0x10;
            Em36SetPartsModel(em, 1, 0);
            Em36PartsLost(em, 1);
            SndCall(8, 0x17, &em->pos, em->id, 0, em);
            switch (em->field_0x11d) {
            case 0:
            case 1:
            default:
                EstSet(em, -1, NULL, NULL, 0x2D, 8, 1, wk->field_0x971, em, NULL);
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
            EstSet(em, -1, NULL, NULL, 0x2D, 0x3A, 0, wk->field_0x974, em, NULL);
        }
        if (wk->lost_time[0] == 0) {
            wk->lost &= ~0x20;
            Em36SetPartsModel(em, 0, 0);
            Em36PartsLost(em, 0);
            SndCall(8, 0x17, &em->pos, em->id, 0, em);
        }
    }
    if (wk->field_0x96c) {
        if (wk->field_0x96c % 30 == 1) {
            SndCall(8, 0x27, &em->pos, em->id, 0, em);
        }
        wk->field_0x96c--;
    }
}

void Em36YarareSwitch(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    if (wk->lost & 0x10) {
        wk->yarare[13].field_0x2c &= ~1;
        wk->yarare[14].field_0x2c &= ~1;
        wk->yarare[15].field_0x2c &= ~1;
    } else {
        wk->yarare[13].field_0x2c |= 1;
        wk->yarare[14].field_0x2c |= 1;
        wk->yarare[15].field_0x2c |= 1;
    }
    if (wk->lost & 0x20) {
        em->yarare.field_0x2c &= ~1;
        wk->yarare[5].field_0x2c &= ~1;
        wk->yarare[6].field_0x2c &= ~1;
    } else {
        em->yarare.field_0x2c |= 1;
        wk->yarare[5].field_0x2c |= 1;
        wk->yarare[6].field_0x2c |= 1;
    }
    if (wk->lost & 1) {
        wk->yarare[21].field_0x2c &= ~1;
        wk->yarare[22].field_0x2c &= ~1;
        wk->yarare[23].field_0x2c &= ~1;
        wk->yarare[24].field_0x2c &= ~1;
    } else {
        wk->yarare[21].field_0x2c |= 1;
        wk->yarare[22].field_0x2c |= 1;
        wk->yarare[23].field_0x2c |= 1;
        wk->yarare[24].field_0x2c |= 1;
    }
    if (wk->lost & 2) {
        wk->yarare[26].field_0x2c &= ~1;
        wk->yarare[27].field_0x2c &= ~1;
        wk->yarare[28].field_0x2c &= ~1;
        wk->yarare[29].field_0x2c &= ~1;
    } else {
        wk->yarare[26].field_0x2c |= 1;
        wk->yarare[27].field_0x2c |= 1;
        wk->yarare[28].field_0x2c |= 1;
        wk->yarare[29].field_0x2c |= 1;
    }
    if (wk->lost & 4) {
        wk->yarare[17].field_0x2c &= ~1;
    } else {
        wk->yarare[17].field_0x2c |= 1;
    }
    if (wk->lost & 8) {
        wk->yarare[19].field_0x2c &= ~1;
    } else {
        wk->yarare[19].field_0x2c |= 1;
    }
}

bool Em36CatchCk(cEm36* em)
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
    if (!(em->motion.field_0xcc & 2)) {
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
    PSMTXInverse(em->field_0x10, inv);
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
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
    return true;
}

bool Em36CatchCk2(cEm36* em)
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
    if (!(em->motion.field_0xcc & 2)) {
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
    PSMTXInverse(em->field_0x10, inv);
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
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
    return true;
}

bool Em36CatchCk3(cEm36* em)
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
    if (!(em->motion.field_0xcc & 2)) {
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
    VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
    return true;
}

bool Em36WallBetweenCk(cEm36* em)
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

INCLUDE_ASM(Em36ParasiteSet__FP5cEm36);

void Em36ParasiteMove(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    u32 i;

    for (i = 0; i < 5; i++) {
        EM36_PARASITE* parasite = &wk->parasite[i];
        if (parasite->obj) {
            Mtx inv;
            Vec pos;

            PSMTXInverse(em->getPartsPtr(0)->field_0x10, inv);
            PSMTXMultVec(inv, &parasite->obj->getPartsPtr(0)->world, &pos);
            wk->yarare[parasite->yarare].field_0x00 = pos;
            if (STA_CK(STATUS_FLAG_25) && parasite->hp > 0 && em->hp > 0) {
                parasite->obj->be_flag |= 2;
                wk->yarare[parasite->yarare].field_0x2c |= 1;
                parasite->obj->field_0x156 = 0;
            } else {
                parasite->obj->be_flag &= ~2;
                wk->yarare[parasite->yarare].field_0x2c &= ~1;
                parasite->obj->field_0x156 = 1;
            }
        }
    }
}

void Em36FloorMove(cEm36* em)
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
        ang = em->atari_info.field_0x10 * em->sca.z - 100.0f;
        pos0.x = 0.0f;
        pos0.y = 1000.0f;
        pos0.z = ang;
        pos1.x = 0.0f;
        pos1.y = 1000.0f;
        pos1.z = -ang;
        PSMTXMultVec(em->field_0x10, &pos0, &pos0);
        PSMTXMultVec(em->field_0x10, &pos1, &pos1);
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
        if (wk->field_0x8f0) {
            wk->field_0x8f0--;
        }
    } else {
        ang = 0.0f;
        wk->field_0x8f0 = 30;
    }
    wk->field_0x8e0.x = wk->field_0x8e0.x * 0.95f + ang * 0.05f;
    RotMatrix(mat, wk->field_0x8e0);
    ang = wk->field_0x8e0.x;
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
    if (wk->field_0x8f0 == 0 || wk->field_0x8f0 == 30) {
        ang = 0.0f;
    }
    ang *= 150.0f;
    wk->field_0x8f4 = wk->field_0x8f4 * 0.9f + ang * 0.1f;
    add.x = 0.0f;
    add.y = 0.0f;
    add.z = wk->field_0x8f4;
    PSMTXMultVecSR(em->field_0x10, &add, &add);
    PSVECAdd(&em->pos, &add, &em->pos);
    PSMTXConcat(em->field_0x10, mat, em->field_0x10);
    TransMatrix(em->field_0x10, em->pos);
}

int Em36GetDamage(cEm36* em)
{
    EM36_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near = 0;
    int damage;

    if (yarare->field_0x30 < 16000000.0f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    switch (em->dmg_info.kind) {
    case 9:
    case 10:
    case 0x28:
        if (STA_CK(STATUS_FLAG_25)) {
            int hp = 0;
            u32 i;
            for (i = 0; i < 5; i++) {
                EM36_PARASITE* parasite = &wk->parasite[i];
                if (parasite->obj) {
                    u32 bit = 0x80000000 >> i;
                    if (yarare == &wk->yarare[parasite->yarare]) {
                        parasite->hp = 0;
                        em->field_0x4ac &= ~bit;
                        list->field_0x04 = em->field_0x4ac;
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

INCLUDE_ASM(setR307Appear__5cEm36);

void Em36HitEffSet(cEm36* em, u32 no)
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

    parts = em->getPartsPtr(yarare->field_0x2e - 1);
    PSMTXInverse(parts->field_0x10, inv);
    PSMTXMultVec(inv, &yarare->field_0x10, &pos);
    PSMTXMultVec(parts->field_0x10, &yarare->field_0x00, &pos0);
    PSMTXCopy(parts->field_0x10, inv);
    PSMTXInverse(parts->field_0x10, inv);
    PSMTXMultVec(inv, &yarare->field_0x10, &pos1);
    if (yarare->field_0x2c & 2) {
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
            tbl->parts_no = yarare->field_0x2e - 1;
            if (tbl->id != 0x16) {
                tbl->ang.x = ang.x;
                tbl->ang.y = ang.y;
                tbl->ang.z = ang.z;
            }
        }
    }
    EstSet(em, -1, NULL, NULL, 0x2D, eff, 1, wk->field_0x973, em, NULL);
}

void Em36DoorCk(cEm36* em)
{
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
        ang = Muku2(dw->field_0x460, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(dw->field_0x4b0, &em->pos, &pos);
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

bool Em36NextAct(cEm36* em)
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
    if (wk->field_0x954 == 0 && (wk->flag & 1) && !(wk->lost & 3) && dis > 2250000.0f && dis < 12250000.0f && dis_y < 250.0f
        && (wk->flag & 0x800) && wk->pl_ang_abs < RAD(45.0f)) {
        switch (em->field_0x11d) {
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
        wk->field_0x954 = (u8)(Rnd() % 150) + 150;
        if (pG->rank < 4) {
            wk->field_0x954 = (u8)(Rnd() % 150) + 300;
        }
        if (pG->rank >= 7) {
            wk->field_0x954 = (u8)(Rnd() % 150) + 90;
        }
    }
    if (dis < 2250000.0f && dis_y < 500.0f) {
        if ((wk->flag & 1) && !(wk->lost & 3) && Rnd() % 10 >= 5 && (wk->flag & 0x800) && !(wk->flag & 4)) {
            switch (em->field_0x11d) {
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
        switch (em->field_0x11d) {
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

void Em36SetPartsModel(cEm36* em, u32 no, u32 type)
{
    EM36_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 adr;

    switch (em->field_0x11d) {
    case 0:
    case 1:
    default:
        switch (no) {
        case 0:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 5);
            } else {
                adr = DataAdr(em->field_0x480, 6);
            }
            break;
        case 1:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 7);
            } else {
                adr = DataAdr(em->field_0x480, 8);
            }
            break;
        case 2:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 9);
            } else {
                adr = DataAdr(em->field_0x480, 10);
            }
            break;
        case 3:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 11);
            } else {
                adr = DataAdr(em->field_0x480, 12);
            }
            break;
        case 4:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 13);
            } else {
                adr = DataAdr(em->field_0x480, 14);
            }
            break;
        case 5:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 15);
            } else {
                adr = DataAdr(em->field_0x480, 16);
            }
            break;
        case 6:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 17);
            } else {
                adr = DataAdr(em->field_0x480, 18);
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
                adr = DataAdr(em->field_0x480, 22);
            } else {
                adr = DataAdr(em->field_0x480, 23);
            }
            break;
        case 1:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 24);
            } else {
                adr = DataAdr(em->field_0x480, 25);
            }
            break;
        case 2:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 26);
            } else {
                adr = DataAdr(em->field_0x480, 27);
            }
            break;
        case 3:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 28);
            } else {
                adr = DataAdr(em->field_0x480, 29);
            }
            break;
        case 4:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 30);
            } else {
                adr = DataAdr(em->field_0x480, 31);
            }
            break;
        case 5:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 32);
            } else {
                adr = DataAdr(em->field_0x480, 33);
            }
            break;
        case 6:
            if (type == 0) {
                adr = DataAdr(em->field_0x480, 34);
            } else {
                adr = DataAdr(em->field_0x480, 35);
            }
            break;
        default:
            return;
        }
        break;
    }
    switch (em->field_0x11d) {
    case 0:
    default:
        info = ModInfoMgr.create(adr, DataAdr(em->field_0x480, 19));
        break;
    case 1:
        info = ModInfoMgr.create(adr, DataAdr(em->field_0x480, 20));
        break;
    case 2:
    case 3:
        info = ModInfoMgr.create(adr, DataAdr(em->field_0x480, 36));
        break;
    }
    if (info) {
        if (wk->parts_info[no]) {
            em->swapModelInfo(wk->parts_info[no]->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->parts_info[no] = info;
        info->be_flag |= 8;
    }
}

INCLUDE_ASM(Em36EffMove__FP5cEm36);

void Em36PartsLost(cEm36* em, u32 no)
{
    EM36_WORK* wk = &em->wk;
    u32 i;

    for (i = 0; i < 3; i++) {
        if (wk->field_0x850[no][i]) {
            wk->field_0x850[no][i]->clearLostWait();
            wk->field_0x850[no][i] = NULL;
        }
    }
}

INCLUDE_ASM(Em36BloodSet__FP5cEm36);
INCLUDE_ASM(Em36FindCk__FP5cEm36);
INCLUDE_ASM(ckFindPL__5cEm36);
INCLUDE_ASM(setFindPL__5cEm36);
INCLUDE_ASM(Em36WallCk__FP5cEm36);
INCLUDE_ASM(Em36WallAngCk__FP5cEm36);

void Em36BreathSe(cEm36* em)
{
    EM36_WORK* wk = &em->wk;

    if (wk->voice_wait) {
        wk->voice_wait--;
    } else {
        wk->voice_wait = (u8)(Rnd() % 30) + 59;
        wk->voice_id = SndCall(8, 0x1F, &em->pos, em->id, 0, em);
    }
}

void Em36MotionVoice(cEm36* em)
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

void Em36SetVoice(cEm36* em, u32 no, u32 wait)
{
    EM36_WORK* wk = &em->wk;
    cParts* parts;

    SndStop(wk->voice_id, 0);
    parts = em->getPartsPtr(3);
    wk->voice_id = SndCall(8, no, &parts->world, em->id, 0, em);
    wk->voice_wait = wait;
}

INCLUDE_ASM(Em36NeedleMove__FP5cEm36);
INCLUDE_ASM(Em36FlashCk__FP5cEm36);

void Em36ScaleMove(cEm36* em)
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
    sca.y = wk->field_0x914;
    sca.z = 1.0f;
    ScaleMatrix(mat, sca);
    for (parts = em->parts; parts; parts = parts->next_parts) {
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x10);
        parts->field_0x10[3][0] = parts->world.x;
        parts->field_0x10[3][1] = parts->world.y;
        parts->field_0x10[3][2] = parts->world.z;
    }
}

/* inline functions */
INCLUDE_ASM(create__t8cManager1Z6cLightUi);
INCLUDE_ASM(create__t8cManager1Z6cLight);
INCLUDE_ASM(create__t8cManager1Z6cLightUiUi);
INCLUDE_ASM(beginEvent__5cUnitUi);
INCLUDE_ASM(endEvent__5cUnitUi);
INCLUDE_ASM(_$_5cEm36);
INCLUDE_ASM(__tf5cEm36);
INCLUDE_ASM(__tf5cUnit);
INCLUDE_ASM(_$_5cUnit);
INCLUDE_ASM(__dl__5cUnitPvUi);
