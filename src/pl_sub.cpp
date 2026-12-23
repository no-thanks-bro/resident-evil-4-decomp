#include "pl_sub.h"
#include "act_btn.h"
#include "atari.h"
#include "eff_sys.h"
#include "em_cloth.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "include_asm.h"
#include "item.h"
#include "math.h"
#include "new.h"
#include "obj_wep.h"
#include "pad.h"
#include "pen_cloth.h"
#include "pl_class.h"
#include "pl_luis.h"
#include "pl_npc.h"
#include "pl_subleon.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

static void setLeonHair(cEm* em, CLOTH_INFO* info);
static void moveLeonHair(cEm* em, CLOTH_INFO* info);
static void setLeonJacket(cEm* em, CLOTH_INFO* info);
static void moveLeonJacket(cEm* em, CLOTH_INFO* info);
static void setLeonHolster(cEm* em, CLOTH_INFO* info);
static void moveLeonHolster(cEm* em, CLOTH_INFO* info);
static void setGirlHair(cEm* em, CLOTH_INFO* info, u32 event);
static void moveGirlHair(cEm* em, CLOTH_INFO* info);
static void setArmorHair(cEm* em, CLOTH_INFO* info, u32 event);
static void moveArmorHair(cEm* em, CLOTH_INFO* info);
static void setGirlSkirt(cEm* em, CLOTH_INFO* info, u32 event);
static void moveGirlSkirt(cEm* em, CLOTH_INFO* info);
static void setGirlRibbon(cEm* em, CLOTH_INFO* info);
static void moveGirlRibbon(cEm* em, CLOTH_INFO* info);
static void setLuisHair(cEm* em, CLOTH_INFO* info);
static void moveLuisHair(cEm* em, CLOTH_INFO* info);
static void setAdaDress(cEm* em, CLOTH_INFO* info, u32 event);
static void moveAdaDress(cEm* em, CLOTH_INFO* info);
static void setLeonMuffler(cEm* em, CLOTH_INFO* info);
static void moveLeonMuffler(cEm* em, CLOTH_INFO* info);
static void bendGirlRibbon(cEm* em);

static u8 leonHairParts[5] = {
    64, 65, 66, 67, 68,
};

static u8 leonHairParent[5] = {
    0xFF, 64, 65, 0xFF, 67,
};

static u8 leonHairChild[5] = {
    65, 66, 0xFF, 68, 0xFF,
};

static float leonHairLimitAng[5] = {
    0.3f, 0.35f, 0.4f, 0.3f, 0.35f,
};

static float leonHairWindPhase[5] = {
    0.0f, 0.0f, 0.0f, -1.5f, -1.5f,
};

static float leonHairWindRate[5] = {
    0.5f, 1.0f, 1.0f, 0.5f, 1.0f,
};

CLOTH_AT leonHairAt[4] = {
    { 0, 4, 4, 1.0f, 90.0f, { 0.0f, 90.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 85.0f, { 0.0f, 90.0f, 50.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 90.0f, { 0.0f, 100.0f, 25.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 75.0f, { 0.0f, 65.0f, 50.0f }, { 0.0f, 0.0f, 0.0f } },
};

static u8 leonJacketParts[7] = {
    69, 70, 71, 72, 73, 74, 75,
};

static u8 leonJacketLeft[7] = {
    70, 71, 72, 73, 74, 75, 0xFF,
};

static u8 leonJacketParent[7] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static u8 leonJacketChild[7] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static float leonJacketLimitAng[7] = {
    0.3f, 0.3f, 0.3f, 0.3f, 0.3f, 0.3f, 0.3f,
};

static float leonJacketWindPhase[7] = {
    0.0f, 0.9f, 1.5f, 1.7f, 1.9f, 2.4f, 3.1f,
};

static float leonJacketWindRate[7] = {
    0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f,
};

CLOTH_AT leonJacketAt[2] = {
    { 0, 2, 13, 0.9f, 145.0f, { -50.0f, 0.0f, 30.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 16, 0.9f, 160.0f, { 50.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

static u8 leonHolsterParts[2] = {
    29, 30,
};

static u8 leonHolsterLeft[2] = {
    0xFF, 0xFF,
};

static u8 leonHolsterRight[2] = {
    0xFF, 0xFF,
};

static u8 leonHolsterParent[2] = {
    0xFF, 0xFF,
};

static u8 leonHolsterChild[2] = {
    0xFF, 0xFF,
};

static float leonHolsterLimitAng[2] = {
    0.1f, 0.1f,
};

static float leonHolsterWindPhase[2] = {
    0.0f, 1.5f,
};

static float leonHolsterWindRate[2] = {
    0.1f, 0.1f,
};

CLOTH_AT leonHolsterAt[1] = {
    { 0, 2, 2, 1.0f, 90.0f, { 0.0f, 50.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

static u8 girlHairParts[5] = {
    64, 65, 66, 67, 68,
};

static u8 girlHairParent[5] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static u8 girlHairChild[5] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static float girlHairLimitAng[5] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

static float girlHairLimitAngEvt[5] = {
    0.2f, 0.2f, 0.2f, 0.2f, 0.2f,
};

static float girlHairWindPhase[5] = {
    1.4f, 0.4f, 1.4f, 0.4f, 1.4f,
};

static float girlHairWindRate[5] = {
    0.4f, 0.4f, 0.4f, 0.4f, 0.4f,
};

CLOTH_AT girlHairAt[5] = {
    { 0, 4, 4, 1.0f, 72.0f, { 0.0f, 50.0f, -10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 4, 0.5f, 75.0f, { 0.0f, 60.0f, 0.0f }, { 0.0f, 60.0f, 0.0f } },
    { 0, 3, 3, 1.0f, 100.0f, { 0.0f, -20.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { -3.0f, 100.0f, 42.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 68.0f, { -3.0f, 60.0f, 45.0f }, { 0.0f, 0.0f, 0.0f } },
};

CLOTH_AT girlHairAtEvt[7] = {
    { 0, 4, 4, 1.0f, 65.0f, { 0.0f, 50.0f, -10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 4, 0.5f, 80.0f, { 0.0f, 50.0f, 0.0f }, { 0.0f, 50.0f, 0.0f } },
    { 0, 3, 3, 1.0f, 90.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 65.0f, { 0.0f, 100.0f, 35.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 60.0f, { 0.0f, 70.0f, 50.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 2, 3, 0.3f, 100.0f, { -50.0f, 0.0f, -10.0f }, { -50.0f, 0.0f, -10.0f } },
    { 0, 2, 3, 0.3f, 100.0f, { 50.0f, 0.0f, -10.0f }, { 50.0f, 0.0f, -10.0f } },
};

static u8 armorHairParts[1] = {
    67,
};

static u8 armorHairParent[1] = {
    0xFF,
};

static u8 armorHairChild[1] = {
    0xFF,
};

static float armorHairLimitAng[1] = {
    1.0f,
};

static float armorHairWindPhase[1] = {
    1.4f,
};

static float armorHairWindRate[1] = {
    0.4f,
};

CLOTH_AT ArmergirlHairAt[5] = {
    { 0, 4, 4, 1.0f, 72.0f, { 0.0f, 50.0f, -10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 4, 0.5f, 75.0f, { 0.0f, 60.0f, 0.0f }, { 0.0f, 60.0f, 0.0f } },
    { 0, 3, 3, 1.0f, 100.0f, { 0.0f, -20.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { -3.0f, 100.0f, 42.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 68.0f, { -3.0f, 60.0f, 45.0f }, { 0.0f, 0.0f, 0.0f } },
};

static u8 girlSkirtParts[12] = {
    69, 70, 71, 72, 73, 74, 80, 79, 78, 77, 76, 75,
};

static u8 girlSkirtLeft[12] = {
    70, 71, 72, 73, 74, 80, 79, 78, 77, 76, 75, 69,
};

static u8 girlSkirtParent[12] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static u8 girlSkirtChild[12] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static float girlSkirtLimitAng[12] = {
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f,
};

static float girlSkirtLimitAngEvt[12] = {
    0.2f, 0.2f, 0.2f, 0.2f, 0.2f, 0.2f, 0.2f, 0.2f,
    0.2f, 0.2f, 0.2f, 0.2f,
};

static float girlSkirtWindPhase[12] = {
    0.0f, 0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 2.7f,
    2.4f, 1.8f, 1.3f, 0.7f,
};

static float girlSkirtWindRate[12] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f,
};

CLOTH_AT girlSkirtAt[11] = {
    { 0, 18, 18, 1.0f, 80.0f, { 10.0f, -50.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 80.0f, { 10.0f, -100.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 80.0f, { 10.0f, -150.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 80.0f, { 10.0f, -200.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 80.0f, { -10.0f, -50.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 80.0f, { -10.0f, -100.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 80.0f, { -10.0f, -150.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 80.0f, { -10.0f, -200.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 22, 0.5f, 80.0f, { 0.0f, -50.0f, -20.0f }, { 0.0f, -50.0f, -20.0f } },
    { 0, 18, 22, 0.5f, 80.0f, { 0.0f, -100.0f, -20.0f }, { 0.0f, -100.0f, -20.0f } },
    { 0, 18, 22, 0.5f, 85.0f, { 0.0f, -150.0f, -20.0f }, { 0.0f, -150.0f, -20.0f } },
};

CLOTH_AT girlSkirtAtEvt[11] = {
    { 0, 18, 18, 1.0f, 90.0f, { 10.0f, -50.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 90.0f, { 10.0f, -100.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 90.0f, { 10.0f, -150.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 90.0f, { 10.0f, -200.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 90.0f, { -10.0f, -50.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 90.0f, { -10.0f, -100.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 90.0f, { -10.0f, -150.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 90.0f, { -10.0f, -200.0f, -20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 22, 0.5f, 80.0f, { 0.0f, -50.0f, -20.0f }, { 0.0f, -50.0f, -20.0f } },
    { 0, 18, 22, 0.5f, 80.0f, { 0.0f, -100.0f, -20.0f }, { 0.0f, -100.0f, -20.0f } },
    { 0, 18, 22, 0.5f, 85.0f, { 0.0f, -150.0f, -20.0f }, { 0.0f, -150.0f, -20.0f } },
};

static u8 girlRibbonParts[12] = {
    144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155,
};

static u8 girlRibbonParent[12] = {
    0xFF, 144, 0xFF, 146, 0xFF, 148, 0xFF, 150, 0xFF, 152, 0xFF, 154,
};

static u8 girlRibbonChild[12] = {
    145, 0xFF, 147, 0xFF, 149, 0xFF, 151, 0xFF, 153, 0xFF, 155, 0xFF,
};

static float girlRibbonLimitAng[12] = {
    0.3f, 0.6f, 0.3f, 0.6f, 0.3f, 0.6f, 0.3f, 0.6f,
    0.3f, 0.6f, 0.3f, 0.6f,
};

static float girlRibbonWindPhase[12] = {
    0.0f, 0.0f, 0.5f, 0.5f, 1.0f, 1.0f, 1.5f, 1.5f,
    2.0f, 2.0f, 2.5f, 2.5f,
};

static float girlRibbonWindRate[12] = {
    0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f,
    0.5f, 1.0f, 0.5f, 1.0f,
};

CLOTH_AT girlRibbonAt[8] = {
    { 0, 2, 2, 1.0f, 110.0f, { -30.0f, 0.0f, 0.0f }, { -30.0f, 0.0f, 0.0f } },
    { 0, 2, 2, 1.0f, 110.0f, { 30.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f } },
    { 0, 1, 2, 0.75f, 110.0f, { -30.0f, 0.0f, 0.0f }, { -30.0f, 0.0f, 0.0f } },
    { 0, 1, 2, 0.75f, 110.0f, { 30.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f } },
    { 0, 1, 2, 0.5f, 110.0f, { -30.0f, 0.0f, 0.0f }, { -30.0f, 0.0f, 0.0f } },
    { 0, 1, 2, 0.5f, 110.0f, { 30.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f } },
    { 0, 17, 18, 0.2f, 140.0f, { 20.0f, 0.0f, 0.0f }, { 20.0f, 0.0f, 0.0f } },
    { 0, 17, 22, 0.2f, 140.0f, { -20.0f, 0.0f, 0.0f }, { -20.0f, 0.0f, 0.0f } },
};

static float ribbon_ofs_l = 50.0f;
static float ribbon_ofs_r = 50.0f;
static float ribbon_rate_x = 1.3f;
static float ribbon_rate_y = 0.3f;
static float ribbon_rate_z = 0.6f;
static float ribbon_ratio = 0.32f;

static u8 luisHairParts[26] = {
    64, 65, 66, 67, 68, 69, 70, 71, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static u8 luisHairParent[26] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static u8 luisHairChild[26] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static float luisHairLimitAng[26] = {
    0.3f, 0.3f, 0.15f, 0.15f, 0.15f, 0.15f, 0.3f, 0.3f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f,
};

static float luisHairWindPhase[26] = {
    1.0f, 1.5f, 2.0f, 2.5f, -2.5f, -2.0f, -1.5f, -1.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f,
};

static float luisHairWindRate[26] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f,
};

CLOTH_AT luisHairAt[7] = {
    { 0, 4, 4, 1.0f, 75.0f, { 0.0f, 50.0f, 8.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { 0.0f, 90.0f, 75.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 75.0f, { 0.0f, 70.0f, 35.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { 0.0f, 65.0f, 80.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { 0.0f, 35.0f, 80.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { 0.0f, 20.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 3, 1.0f, 90.0f, { 0.0f, 0.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
};

float adaHairMax[14] = {
    0.2f, 0.2f, 0.2f, 0.2f, 0.2f, 0.2f, 0.2f, 0.2f,
    0.2f, 0.2f, 0.1f, 0.1f, 0.1f, 0.1f,
};

float adaHairWindS[14] = {
    0.0f, 0.0f, 0.5f, 0.5f, 1.0f, 1.5f, 2.0f, 2.5f,
    3.0f, 3.0f, -2.5f, -2.5f, -2.0f, -2.0f,
};

float adaHairWindR[14] = {
    0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f,
};

CLOTH_AT adaHairAt[6] = {
    { 0, 4, 4, 1.0f, 65.0f, { 0.0f, 50.0f, -10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 4, 0.5f, 70.0f, { 0.0f, 50.0f, 0.0f }, { 0.0f, 50.0f, 0.0f } },
    { 0, 3, 3, 1.0f, 60.0f, { 0.0f, 30.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { -5.0f, 100.0f, 30.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { -3.0f, 70.0f, 30.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 4, 4, 1.0f, 70.0f, { 0.0f, 50.0f, 30.0f }, { 0.0f, 0.0f, 0.0f } },
};

u8 adaDressP[12] = {
    78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89,
};

u8 adaDressUp[12] = {
    0xFF, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88,
};

u8 adaDressDp[12] = {
    79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 0xFF,
};

static float adaDressLimitAng[12] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f,
};

static float adaDressWindPhase[12] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f,
};

static float adaDressWindRate[12] = {
    0.0f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f,
};

CLOTH_AT adaDressAt[6] = {
    { 0, 3, 4, 0.8f, 100.0f, { 0.0f, 0.0f, 50.0f }, { 0.0f, 0.0f, 20.0f } },
    { 0, 3, 2, 0.55f, 140.0f, { 0.0f, 0.0f, 20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 2, 0.3f, 130.0f, { 0.0f, 0.0f, 15.0f }, { 0.0f, 0.0f, 15.0f } },
    { 0, 2, 1, 0.8f, 120.0f, { 0.0f, 0.0f, 15.0f }, { 0.0f, 0.0f, 15.0f } },
    { 0, 6, 5, 0.6f, 100.0f, { 0.0f, -30.0f, 20.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 12, 11, 0.6f, 100.0f, { 0.0f, -30.0f, 20.0f }, { 0.0f, 0.0f, 0.0f } },
};

u8 leonMufflerP[6] = {
    72, 73, 74, 75, 76, 77,
};

u8 leonMufflerUp[6] = {
    0xFF, 72, 73, 0xFF, 75, 76,
};

u8 leonMufflerDp[6] = {
    73, 74, 0xFF, 76, 77, 0xFF,
};

static float leonMufflerLimitAng[6] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

static float leonMufflerWindPhase[6] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

static float leonMufflerWindRate[6] = {
    0.0f, 0.5f, 1.0f, 0.0f, 0.5f, 1.0f,
};

CLOTH_AT leonMufflerAt[3] = {
    { 0, 3, 2, 0.0f, 170.0f, { 0.0f, 0.0f, 15.0f }, { 0.0f, -100.0f, 30.0f } },
    { 0, 2, 1, 0.0f, 150.0f, { 0.0f, 0.0f, 15.0f }, { 0.0f, -50.0f, 15.0f } },
    { 0, 6, 1, 0.0f, 180.0f, { 0.0f, -30.0f, 20.0f }, { 0.0f, -200.0f, 60.0f } },
};

/* The clothes of Leon: which of them there are depends on his costume. */
void PlClothSetLeon(cEm* em, CLOTH_INFO* jacket, CLOTH_INFO* holster, CLOTH_INFO* hair)
{
    setLeonJacket(em, jacket);
    setLeonHolster(em, holster);
    setLeonHair(em, hair);
    setLeonMuffler(em, holster);
}

void PlClothMoveLeon(cEm* em, CLOTH_INFO* jacket, CLOTH_INFO* holster, CLOTH_INFO* hair)
{
    moveLeonJacket(em, jacket);
    moveLeonHolster(em, holster);
    moveLeonHair(em, hair);
    moveLeonMuffler(em, holster);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~0x200000;
}

/* event: 1 = with the shapes for a scene */
void PlClothSetGirl(cEm* em, CLOTH_INFO* skirt, CLOTH_INFO* hair, CLOTH_INFO* ribbon, u32 event)
{
    if (pG->field_0x7eed == 2) {
        setArmorHair(em, hair, event);
    } else {
        setGirlHair(em, hair, event);
        if (pG->field_0x7eed == 1) {
            setGirlRibbon(em, ribbon);
        } else {
            setGirlSkirt(em, skirt, event);
        }
    }
}

void PlClothMoveGirl(cEm* em, CLOTH_INFO* skirt, CLOTH_INFO* hair, CLOTH_INFO* ribbon)
{
    if (pG->field_0x7eed == 2) {
        moveArmorHair(em, hair);
        em->be_flag &= ~0xC00000;
        em->be_flag &= ~0x200000;
        return;
    }
    moveGirlHair(em, hair);
    if (pG->field_0x7eed == 1) {
        moveGirlRibbon(em, ribbon);
        bendGirlRibbon(em);
    } else {
        moveGirlSkirt(em, skirt);
    }
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~0x200000;
}

void PlClothSetLuis(cEm* em, CLOTH_INFO* hair)
{
    setLuisHair(em, hair);
}

void PlClothMoveLuis(cEm* em, CLOTH_INFO* hair)
{
    moveLuisHair(em, hair);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~0x200000;
}

void PlClothSetAda4(cEm* em, CLOTH_INFO*, CLOTH_INFO* dress, CLOTH_INFO*, u32 event)
{
    setAdaDress(em, dress, event);
}

void PlClothMoveAda4(cEm* em, CLOTH_INFO*, CLOTH_INFO* dress, CLOTH_INFO*)
{
    moveAdaDress(em, dress);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~0x200000;
}

static void setLeonHair(cEm* em, CLOTH_INFO* info)
{
    if (pG->field_0x7eeb == 4) {
        return;
    }
    info->num = 5;
    info->parts_no = leonHairParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = leonHairParent;
    info->child_no = leonHairChild;
    info->limit_ang = leonHairLimitAng;
    info->wind_phase = leonHairWindPhase;
    info->wind_rate = leonHairWindRate;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at = leonHairAt;
    info->at_num = 4;
    info->at_em = NULL;
    info->gravity = 15.0f;
    info->resist = 0.75f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.5f;
    info->flag = 0x302;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveLeonHair(cEm* em, CLOTH_INFO* info)
{
    if (pG->field_0x7eeb != 4) {
        PenClothMove(em, info);
    }
}

static void setLeonJacket(cEm* em, CLOTH_INFO* info)
{
    if (pG->field_0x7eeb != 0) {
        return;
    }
    info->num = 7;
    info->parts_no = leonJacketParts;
    info->left = leonJacketLeft;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = leonJacketParent;
    info->child_no = leonJacketChild;
    info->limit_ang = leonJacketLimitAng;
    info->wind_phase = leonJacketWindPhase;
    info->wind_rate = leonJacketWindRate;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at = leonJacketAt;
    info->at_num = 2;
    info->at_em = NULL;
    info->gravity = 25.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 0.1f;
    info->move_rate = 0.5f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveLeonJacket(cEm* em, CLOTH_INFO* info)
{
    if (pG->field_0x7eeb == 0) {
        PenClothMove3(em, info, true);
    }
}

static void setLeonHolster(cEm* em, CLOTH_INFO* info)
{
    if (pG->field_0x7eeb != 1) {
        return;
    }
    info->num = 2;
    info->parts_no = leonHolsterParts;
    info->left = leonHolsterLeft;
    info->right = leonHolsterRight;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = leonHolsterParent;
    info->child_no = leonHolsterChild;
    info->limit_ang = leonHolsterLimitAng;
    info->wind_phase = leonHolsterWindPhase;
    info->wind_rate = leonHolsterWindRate;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at = leonHolsterAt;
    info->at_num = 1;
    info->at_em = NULL;
    info->gravity = 25.0f;
    info->resist = 0.7f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.5f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveLeonHolster(cEm* em, CLOTH_INFO* info)
{
    if (pG->field_0x7eeb == 1) {
        PenClothMove3(em, info, false);
    }
}

static void setGirlHair(cEm* em, CLOTH_INFO* info, u32 event)
{
    info->num = 5;
    info->parts_no = girlHairParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = girlHairParent;
    info->child_no = girlHairChild;
    info->wind_phase = girlHairWindPhase;
    info->wind_rate = girlHairWindRate;
    if (event) {
        info->limit_ang = girlHairLimitAngEvt;
        info->at = girlHairAtEvt;
        info->at_num = 7;
    } else {
        info->limit_ang = girlHairLimitAng;
        info->at = girlHairAt;
        info->at_num = 5;
    }
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_em = NULL;
    info->gravity = 15.0f;
    info->resist = 0.75f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.5f;
    info->flag = 0x302;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveGirlHair(cEm* em, CLOTH_INFO* info)
{
    PenClothMove(em, info);
}

static void setArmorHair(cEm* em, CLOTH_INFO* info, u32 event)
{
    info->num = 1;
    info->parts_no = armorHairParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = armorHairParent;
    info->child_no = armorHairChild;
    info->wind_phase = armorHairWindPhase;
    info->wind_rate = armorHairWindRate;
    info->limit_ang = armorHairLimitAng;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at = ArmergirlHairAt;
    info->at_num = 5;
    info->at_em = NULL;
    info->gravity = 15.0f;
    info->resist = 0.75f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.5f;
    info->flag = 0x302;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveArmorHair(cEm* em, CLOTH_INFO* info)
{
    PenClothMove(em, info);
}

static void setGirlSkirt(cEm* em, CLOTH_INFO* info, u32 event)
{
    info->num = 12;
    info->parts_no = girlSkirtParts;
    info->left = girlSkirtLeft;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = girlSkirtParent;
    info->child_no = girlSkirtChild;
    if (event) {
        info->limit_ang = girlSkirtLimitAngEvt;
        info->at = girlSkirtAtEvt;
        info->at_num = 11;
    } else {
        info->limit_ang = girlSkirtLimitAng;
        info->at = girlSkirtAt;
        info->at_num = 11;
    }
    info->wind_phase = girlSkirtWindPhase;
    info->wind_rate = girlSkirtWindRate;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_em = NULL;
    info->gravity = 10.0f;
    info->resist = 0.9f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.5f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveGirlSkirt(cEm* em, CLOTH_INFO* info)
{
    if (STA_CK(STATUS_FLAG_2A)) {
        info->move_rate = 0.9f;
    } else {
        info->move_rate = 0.5f;
    }
    PenClothMove3(em, info, false);
}

static void setGirlRibbon(cEm* em, CLOTH_INFO* info)
{
    info->num = 12;
    info->parts_no = girlRibbonParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = girlRibbonParent;
    info->child_no = girlRibbonChild;
    info->limit_ang = girlRibbonLimitAng;
    info->wind_phase = girlRibbonWindPhase;
    info->wind_rate = girlRibbonWindRate;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at = girlRibbonAt;
    info->at_num = 8;
    info->at_em = NULL;
    info->gravity = 10.0f;
    info->resist = 0.7f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 0.1f;
    info->move_rate = 0.5f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveGirlRibbon(cEm* em, CLOTH_INFO* info)
{
    PenClothMove(em, info);
}

/* The ends of the ribbon give way to the arms when these are up. */
static void bendGirlRibbon(cEm* em)
{
    Mtx turn;
    Mtx mat;
    Mtx inv;
    Mtx rot;
    Vec pos;
    Vec axis;
    Vec ang;
    float lift;
    cParts* parts;
    cParts* from;
    cParts* to;

    PSMTXRotRad(turn, 'x', 43.0f * PI / 180.0f);
    em->getPartsPtr(4);

    parts = em->getPartsPtr(0x8D);
    PSMTXIdentity(parts->field_0x50);
    TransMatrix(parts->field_0x50, parts->pos);
    PSMTXConcat(parts->parent->field_0x10, parts->field_0x50, parts->field_0x10);
    parts->world.x = parts->field_0x10[3][0];
    parts->world.y = parts->field_0x10[3][1];
    parts->world.z = parts->field_0x10[3][2];
    PSMTXConcat(parts->field_0x10, turn, mat);
    PSMTXInverse(mat, inv);
    from = em->getPartsPtr(7);
    to = em->getPartsPtr(8);
    PosToPos(&from->world, &to->world, &pos, ribbon_ratio);
    PSMTXMultVec(inv, &pos, &pos);
    pos.y += ribbon_ofs_l;
    if (pos.y > 0.0f) {
        lift = asinf(pos.y / sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z));
    } else {
        lift = 0.0f;
    }
    ang.x = -lift * ribbon_rate_x;
    ang.y = -lift * ribbon_rate_y;
    ang.z = -lift * ribbon_rate_z;
    PSMTXRotRad(parts->field_0x50, 'x', ang.x);
    TransMatrix(parts->field_0x50, parts->pos);
    PSMTXConcat(parts->parent->field_0x10, parts->field_0x50, parts->field_0x10);
    PSMTXConcat(parts->field_0x10, turn, mat);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    PSMTXMultVecSR(mat, &axis, &axis);
    PSMTXRotAxisRad(rot, &axis, ang.y);
    PSMTXConcat(rot, parts->field_0x10, parts->field_0x10);
    TransMatrix(parts->field_0x10, parts->world);
    PSMTXConcat(parts->field_0x10, turn, mat);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    PSMTXMultVecSR(mat, &axis, &axis);
    PSMTXRotAxisRad(rot, &axis, ang.z);
    PSMTXConcat(rot, parts->field_0x10, parts->field_0x10);
    TransMatrix(parts->field_0x10, parts->world);

    parts = em->getPartsPtr(0x8E);
    PSMTXIdentity(parts->field_0x50);
    TransMatrix(parts->field_0x50, parts->pos);
    PSMTXConcat(parts->parent->field_0x10, parts->field_0x50, parts->field_0x10);
    parts->world.x = parts->field_0x10[3][0];
    parts->world.y = parts->field_0x10[3][1];
    parts->world.z = parts->field_0x10[3][2];
    PSMTXConcat(parts->field_0x10, turn, mat);
    PSMTXInverse(mat, inv);
    from = em->getPartsPtr(13);
    to = em->getPartsPtr(14);
    PosToPos(&from->world, &to->world, &pos, ribbon_ratio);
    PSMTXMultVec(inv, &pos, &pos);
    pos.y += ribbon_ofs_r;
    if (pos.y > 0.0f) {
        lift = asinf(pos.y / sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z));
    } else {
        lift = 0.0f;
    }
    ang.x = -lift * ribbon_rate_x;
    ang.y = lift * ribbon_rate_y;
    ang.z = lift * ribbon_rate_z;
    PSMTXRotRad(parts->field_0x50, 'x', ang.x);
    TransMatrix(parts->field_0x50, parts->pos);
    PSMTXConcat(parts->parent->field_0x10, parts->field_0x50, parts->field_0x10);
    PSMTXConcat(parts->field_0x10, turn, mat);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    PSMTXMultVecSR(mat, &axis, &axis);
    PSMTXRotAxisRad(rot, &axis, ang.y);
    PSMTXConcat(rot, parts->field_0x10, parts->field_0x10);
    TransMatrix(parts->field_0x10, parts->world);
    PSMTXConcat(parts->field_0x10, turn, mat);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    PSMTXMultVecSR(mat, &axis, &axis);
    PSMTXRotAxisRad(rot, &axis, ang.z);
    PSMTXConcat(rot, parts->field_0x10, parts->field_0x10);
    TransMatrix(parts->field_0x10, parts->world);
}

static void setLuisHair(cEm* em, CLOTH_INFO* info)
{
    info->num = 26;
    info->parts_no = luisHairParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = luisHairParent;
    info->child_no = luisHairChild;
    info->limit_ang = luisHairLimitAng;
    info->wind_phase = luisHairWindPhase;
    info->wind_rate = luisHairWindRate;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at = luisHairAt;
    info->at_num = 7;
    info->at_em = NULL;
    info->gravity = 15.0f;
    info->resist = 0.75f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.5f;
    info->flag = 0x302;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveLuisHair(cEm* em, CLOTH_INFO* info)
{
    PenClothMove(em, info);
}

static void setAdaDress(cEm* em, CLOTH_INFO* info, u32 event)
{
    info->num = 12;
    info->parts_no = adaDressP;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = adaDressUp;
    info->child_no = adaDressDp;
    info->limit_ang = adaDressLimitAng;
    info->wind_phase = adaDressWindPhase;
    info->wind_rate = adaDressWindRate;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at = adaDressAt;
    info->at_num = 6;
    info->at_em = NULL;
    info->gravity = 10.0f;
    info->resist = 0.6f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->move_rate = 0.5f;
    info->spring = 1.0f;
    info->flag = 0x200;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveAdaDress(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, true);
}

static void setLeonMuffler(cEm* em, CLOTH_INFO* info)
{
    if (pG->field_0x7eeb != 4) {
        return;
    }
    info->num = 6;
    info->parts_no = leonMufflerP;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = leonMufflerUp;
    info->child_no = leonMufflerDp;
    info->limit_ang = leonMufflerLimitAng;
    info->wind_phase = leonMufflerWindPhase;
    info->wind_rate = leonMufflerWindRate;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at = leonMufflerAt;
    info->at_num = 3;
    info->at_em = NULL;
    info->gravity = 10.0f;
    info->resist = 0.6f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->move_rate = 0.5f;
    info->spring = 1.0f;
    info->flag = 0x200;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveLeonMuffler(cEm* em, CLOTH_INFO* info)
{
    if (pG->field_0x7eeb == 4) {
        PenClothMove3(em, info, true);
    }
}

/* Changes the player to another one: the two swap their life and their money. */
void PlSelect(u8 no)
{
    if (pG->field_0x7eea != no) {
        s16 life = pG->pl_life_max;
        pG->pl_life_max = pG->sub_life_max;
        pG->sub_life_max = life;
        pG->pl_life = pG->pl_life_max;
        if (no == 0) {
            pG->sub_life = pG->sub_life_max;
        }
        ReleaseWepData();
        s32 money = pG->money;
        pG->money = pG->other_money;
        pG->other_money = money;
    }
    pG->field_0x7eea = no;
    PlSetCostume();
    pG->field_0x7ef0 |= 1;
}

/* Which costume the player wears, by the story and what he has. */
int PlSetCostume()
{
    if (SYS_CK(SYSTEM_FLAG_00)) {
        return pG->field_0x7eeb;
    }
    if (SYS_CK(SYSTEM_FLAG_01)) {
        return pG->field_0x7eeb;
    }
    if (SYS_CK(SYSTEM_FLAG_13)) {
        return pG->field_0x7eeb;
    }
    switch (pG->field_0x7eea) {
    case 0:
        switch (pG->field_0x7eed) {
        default:
            if (ItemMgr.num(0xFE, ITEM_CHAR_TYPE_0)) {
                pG->field_0x7eeb = 2;
            } else if (SCF_CK(SCENARIO_FLAG_0A)) {
                pG->field_0x7eeb = 1;
            } else {
                pG->field_0x7eeb = 0;
            }
            break;
        case 2:
            pG->field_0x7eeb = 4;
            break;
        case 1:
            pG->field_0x7eeb = 3;
            break;
        }
        break;
    case 2:
        switch (pG->field_0x7eed) {
        default:
            pG->field_0x7eeb = 0;
            break;
        case 1:
            pG->field_0x7eeb = 1;
            break;
        case 2:
            pG->field_0x7eeb = 3;
            break;
        }
        break;
    default:
        pG->field_0x7eeb = pG->field_0x7eed;
        break;
    }
    pG->field_0x7ef0 |= 1;
    return pG->field_0x7eeb;
}

/* Loads the data of the player again, for another player or costume. */
void PlChangeData()
{
    pPL->weaponRelease();
    PlDataRelease();
    EspDataRelease(3, 1, 1);
    pPL->cModel::push();
    pG->field_0x7ef0 |= 1;
    ReadPlayerData(pG->field_0x7eea, pG->field_0x7eeb);
    cPlayer* pl = pPL;
    pl->setModel();
    pl->setMotion();
    EspDataLoad(PlData(26), 3, ESP_DATALOAD_FLG_0);
    pPL->weaponInit();
    pl->be_flag |= 0x20;
    pl->setRno(0, 0, 0, 1);
    pl->field_0x621 = 0;
    pl->field_0x620 = 0;
    pl->initCloth();
}

/* How often the player has pressed the buttons to get free. */
void PlGachaInit()
{
    pPL->field_0x63c = 0;
}

void PlGachaMove()
{
    cPlayer* pl = pPL;

    ActBtn.set((ACTION_TYPE)0x2B, (SCE_PRIORITY)5, NULL, NULL, 2, (ActionButton::DISP_FLAG)0xB, ACTION_FUNC_TYPE_CALL, NULL);
    if (Key.trg & 0xF) {
        pl->field_0x63c++;
    }
    if (Key.trg & 0xC0000000) {
        pl->field_0x63c++;
    }
    if (Key.trg & 0xC000000) {
        pl->field_0x63c++;
    }
}

u32 PlGachaGet()
{
    s32 num = pPL->field_0x63c;

    if (pG->rank < 3) {
        num += num / 2;
    }
    return num;
}

/* no: 0 = one of three */
void PlSetDamageSe(int no)
{
    cPlayer* pl = pPL;

    if (no == 0) {
        no = Rnd() % 3 + 9;
    }
    SndCall(1, no, &pl->getPartsPtr(4)->world, 0, 0, NULL);
}

/* What the player does, one bit for each thing. */
u32 PlGetStatus()
{
    cPlayer* pl = pPL;
    u32 status;

    switch (pl->r_no[0]) {
    case 0:
        switch (pl->r_no[1]) {
        case 0:
            status = 0x1;
            break;
        case 1:
        case 4:
        case 5:
            status = 0x2;
            break;
        case 2:
            status = 0x4;
            break;
        case 3:
            status = 0x8;
            break;
        case 6:
        case 11:
            status = pl->r_no[2] ? 0x10 : 0;
            switch (pl->r_no[2]) {
            case 1:
                status |= 0x20;
                break;
            case 2:
                status |= 0x40;
                break;
            case 4:
                status |= 0x800;
                break;
            case 6:
                status |= 0x4000;
                break;
            default:
                status |= 0x80000000;
                break;
            }
            break;
        case 17:
            status = 0x8000;
            break;
        case 9:
            status = 0x400;
            break;
        case 7:
            status = 0x100;
            break;
        case 16:
            status = 0x40000;
            break;
        case 8:
            status = 0x200;
            break;
        case 18:
            status = 0x10000;
            break;
        case 14:
            status = 0x80000;
            break;
        default:
            status = 0x80000000;
            break;
        }
        break;
    case 1:
    case 4:
        status = 0x80;
        break;
    case 2:
        status = 0x2000;
        break;
    default:
        status = 0x80000000;
        break;
    }
    if (pl->field_0x524 & 2) {
        status |= 0x20000;
    }
    return status;
}

void PlSetCrouch()
{
    pPL->setRno(0, 0x11, 0, 0);
}

void PlSetHand(u32 mode, u32 no)
{
    pPL->field_0x958->setTrans(mode != 1, no);
}

void PlDeleteEff()
{
    EffectEspDelete(0, 0x3F, pPL, NULL);
    EffectEspgenDelete(0, 0x3F, pPL);
    EffectEfmDelete(0, 0x3F, pPL);
}

void SubCharSetHand(u32 no)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->id != 2) {
        sub->setHand(no);
    }
}

/* An enemy holds the player: from now on func moves him. */
void SetPlDamage(cEm* em, void (*func)(cPlayer*))
{
    cPlayer* pl = pPL;

    pl->beginDamage();
    Pl_func_tbl[4] = func;
    pPL->setRno(4, 0, 0, 0);
    pl->dmg_info.set(0, 10);
    pl->field_0x490 = em;
}

void EndPlDamage()
{
    cPlayer* pl = pPL;

    pl->field_0x480 = pl->field_0x484;
    pl->dmg_info.clear();
    pPL->setRno(0, 0, 0, 0);
    pl->atari_info.on();
    pl->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    if (pG->field_0x7eea != 1) {
        pl->field_0x958->setTrans(true, 0);
        if (pl->field_0x958->field_0x34) {
            pl->field_0x958->field_0x34->setHand();
        }
    }
    pl->atari_info.set(400.0f, 200.0f, 10);
    pl->endDamage();
}

void SetSubAux(void (*func)(cSubChar*), void (*end)(cSubChar*))
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->id != 2) {
        sub->field_0x6c4 = func;
        sub->field_0x6c8 = end;
        sub->dmg_info.flag = 0;
        sub->setRno(0, 0xF, 0, 0);
    }
}

void SetSubBulldozer(void (*func)(cSubChar*), void (*end)(cSubChar*))
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->id != 2) {
        sub->field_0x6c4 = func;
        sub->field_0x6c8 = end;
        sub->setRno(3, 0, 0, 0);
    }
}

/* An enemy holds the partner: from now on func moves him. */
void SetSubDamage(cEm* em, void (*func)())
{
    cEm* sub = pSUB;

    if (sub) {
        if (sub->id == 2) {
            cSubSubLeon* leon = (cSubSubLeon*)sub;
            leon->field_0x6c4 = func;
            leon->field_0x6cc |= 0x40;
            leon->setRno(4, 0, 0, 0);
            sub->dmg_info.set(0, 10);
            sub->atari_info.onOba();
            sub->field_0x490 = em;
        } else if (sub->id == 3) {
            ((cSubChar*)sub)->setEmFunc(func);
            sub->setRno(4, 0, 0, 0);
            sub->dmg_info.set(0, 10);
            sub->atari_info.onOba();
            sub->field_0x490 = em;
        } else {
            cSubLuis* luis = (cSubLuis*)sub;
            luis->field_0x6d4 = func;
            luis->field_0x6dc |= 0x40;
            luis->setRno(4, 0, 0, 0);
            sub->dmg_info.set(0, 10);
            sub->atari_info.onOba();
            sub->field_0x490 = em;
        }
    }
}

void EndSubDamage()
{
    cEm* sub = pSUB;

    if (sub) {
        if (sub->id == 3) {
            sub->field_0x480 = sub->field_0x484;
            sub->dmg_info.clear();
            ((cSubChar*)sub)->endDamage();
            sub->setRno(0, 0, 0, 0);
            sub->atari_info.on();
            sub->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            sub->atari_info.set(400.0f, 200.0f, 10);
        } else if (sub->id == 4) {
            sub->field_0x480 = sub->field_0x484;
            sub->dmg_info.clear();
            ((cSubLuis*)sub)->endDamage();
            sub->setRno(0, 0, 0, 0);
            sub->atari_info.on();
            sub->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            sub->atari_info.set(400.0f, 200.0f, 10);
        } else if (sub->id == 2) {
            sub->field_0x480 = sub->field_0x484;
            sub->dmg_info.clear();
            ((cSubSubLeon*)sub)->endDamage();
            sub->setRno(0, 0, 0, 0);
            sub->atari_info.on();
            sub->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            sub->atari_info.set(400.0f, 200.0f, 10);
        }
    }
}

static inline void setAngY(cModel* model, float y)
{
    Vec a;

    a.x = 0.0f;
    a.y = y;
    a.z = 0.0f;
    model->setAng(a);
}

/* Makes the partner; near the player he stands behind him. */
void SubCharInit(u8 kind, const Vec& pos, float ang)
{
    if (pSUB == NULL) {
        cEm* em;

        switch (kind) {
        case 0:
        default:
            em = EmMgr.createBack(2);
            break;
        case 1:
            switch (pG->field_0x7eed) {
            default:
                em = EmMgr.createBack(3);
                break;
            case 1:
                em = EmMgr.createBack(5);
                break;
            case 2:
                em = EmMgr.createBack(12);
                break;
            }
            if (em) {
                em->id = 3;
            }
            break;
        case 2:
            em = EmMgr.createBack(4);
            break;
        }
        if (!IsValidAdr(em)) {
            pSUB = NULL;
            return;
        }
        if (GetDistance(pos, pPL->pos) < 90000.0f) {
            Vec p;

            p.x = 0.0f;
            p.y = 0.0f;
            p.z = -200.0f;
            PSMTXMultVec(pPL->field_0x10, &p, &p);
            em->setPos(p);
            setAngY(em, ang);
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 200.0f;
            PSMTXMultVec(pPL->field_0x10, &p, &p);
            cPlayer* pl = pPL;
            pl->setPos(p);
            setAngY(pl, ang);
        } else {
            em->setPos(pos);
            setAngY(em, ang);
        }
        em->field_0x4ac |= 1;
        pSUB = (cPlayer*)em;
    }
}

/* option: bit 0 = at once, bit 1 = the player can not call him */
void SubCharCtrl(SCC_MODE mode, u32 option)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->hp > 0 && sub->id != 2) {
        switch (mode) {
        case 0:
            sub->control((cSubChar::MODE)1);
            if (option & 1) {
                sub->setRno(0, 0, 0, 1);
                sub->move();
            }
            break;
        case 1:
            sub->control((cSubChar::MODE)2);
            if (option & 1) {
                sub->setRno(0, 0, 0, 1);
                sub->move();
            }
            break;
        case 2:
            EmMgr.destroy(sub);
            pSUB = NULL;
            break;
        case 3:
            sub->control((cSubChar::MODE)0);
            break;
        case 4:
            sub->control((cSubChar::MODE)3);
            break;
        case 5:
            sub->dmg_info.flag = 0;
            sub->setRno(5, 0, 0, 0);
            break;
        case 6:
            sub->control((cSubChar::MODE)5);
            break;
        case 7:
            sub->control((cSubChar::MODE)6);
            break;
        }
        if (option & 2) {
            sub->field_0x500 |= 0x80;
        } else {
            sub->field_0x500 &= ~0x80;
        }
        if (sub->r_no[0] != 0 || sub->r_no[1] != 0xF) {
            sub->field_0x6c4 = NULL;
        }
        sub->field_0x6c8 = NULL;
    }
}

/* Can the player tell the partner to wait or to come? */
int SubCharCheckCtrl()
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub->id == 2) {
        return 0;
    }
    if (sub->field_0x500 & 0x80) {
        return 1;
    }
    if (!(sub->field_0x500 & 0x40)) {
        return 0;
    }
    if (sub->field_0x500 & 1) {
        return 0;
    }
    if (sub->field_0x500 & 8) {
        return 0;
    }
    if (sub->r_no[0] != 0) {
        return 0;
    }
    switch (sub->r_no[1]) {
    case 3:
    case 15:
    case 16:
    default:
        return 0;
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 17:
    case 18:
    case 19:
        return 1;
    }
}

/* Sends the partner to a place to hide. */
void SubCharCtrlHide(const Vec& pos, int kind)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub->id != 2) {
        switch (kind) {
        case 0:
            sub->field_0x680 = 1;
            return;
        case 1:
            break;
        default:
            return;
        }
        sub->field_0x690 = pos;
        sub->field_0x67c = kind;
        sub->setRno(0, 0x10, 0, 0);
    }
}

/* Sends the partner to a place; ang = 193.0f: he may look anywhere there. option: bit 0 = he does not come back */
void SubCharMoveTo(float x, float y, float z, float ang, u32 option)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub->id != 2) {
        if (!(sub->field_0x500 & 8) || x != sub->field_0x6d0.x || y != sub->field_0x6d0.y || z != sub->field_0x6d0.z ||
            ang != sub->field_0x6e0) {
            sub->field_0x6d0.x = x;
            sub->field_0x6d0.y = y;
            sub->field_0x6d0.z = z;
            sub->field_0x6e0 = ang;
            sub->control((cSubChar::MODE)4);
            sub->analyze();
            sub->move();
            sub->field_0x502 &= ~0x40;
            if (option & 1) {
                sub->field_0x500 |= 0x10;
            }
        }
    }
}

/* Puts the player on a ladder. num: its steps, below 0 = he goes down */
void PlSetLadder(Vec& pos, float ang, int num)
{
    cPlayer* pl = pPL;

    pl->atari_info.off();
    pl->dmg_info.set(0, 0x80);
    Vec p = { 0.0f, 0.0f, 0.0f };
    Vec a;
    PSMTXMultVecSR(pl->field_0x10, &p, &p);
    PSVECAdd(&p, &pos, &p);
    pl->setPos(p);
    a.x = 0.0f;
    a.y = ang;
    a.z = 0.0f;
    pl->setAng(a);
    pl->setRno(0, 0x10, 0, 0);
    if (num > 0) {
        pl->r_no[2] = 0;
        pl->field_0x4d0 = num - 2;
    } else {
        pl->r_no[2] = 10;
        pl->field_0x4d0 = -num - 2;
    }
}

void PlSetNeck(int mode)
{
    pPL->neck->setMode(mode);
}

void PlEndCamera()
{
    cPlayer* pl = pPL;

    if (pl->endCamera() && PlGetStatus() & 0x10) {
        if (pl->field_0x958->field_0x34) {
            pl->field_0x958->field_0x34->interrupt();
        }
        pl->setRno(0, 0, 0, 0);
    }
}

/* Other motions for the player in a room, 0 = as before. */
void PlRegistMotion(u32 mot0, u32 mot1, u32 mot2, u32 mot3, u32 mot4, u32 mot5, u32 mot6, u32 mot7, u32 mot8, u32 mot9,
                    u32 mot10, u32 mot11)
{
    cPlayer* pl = pPL;

    if (mot0) {
        pl->field_0x52c[0] = mot0;
    }
    if (mot1) {
        pl->field_0x52c[1] = mot1;
    }
    if (mot2) {
        pl->field_0x52c[2] = mot2;
    }
    if (mot3) {
        pl->field_0x52c[3] = mot3;
    }
    if (mot4) {
        pl->field_0x52c[4] = mot4;
    }
    if (mot5) {
        pl->field_0x52c[5] = mot5;
    }
    if (mot6) {
        pl->field_0x52c[6] = mot6;
    }
    if (mot7) {
        pl->field_0x52c[7] = mot7;
    }
    if (mot8) {
        pl->field_0x52c[8] = mot8;
    }
    if (mot9) {
        pl->field_0x52c[9] = mot9;
    }
    if (mot10) {
        pl->field_0x52c[10] = mot10;
    }
    if (mot11) {
        pl->field_0x52c[11] = mot11;
    }
}

void SubCharRegistMotion(u32 mot0, u32 mot1)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->id != 2) {
        if (mot0) {
            sub->field_0x6e8 = mot0;
        }
        if (mot1) {
            sub->field_0x6ec = mot1;
        }
    }
}

void PlRegistRoomEff(const PlEffRoom& eff)
{
    pPL->field_0x8e8 = &eff;
}

/* The weapons that show their bullets show how many there are now. */
void PlReloadBullet()
{
    cPlayer* pl = pPL;

    if (pG->field_0x7eea != 1) {
        switch (pG->field_0x7ee2) {
        case 13:
        case 19:
        case 22:
        case 23:
        case 25:
        case 28:
        case 31:
        case 32:
            if (pl->field_0x958->field_0x34) {
                pl->field_0x958->field_0x34->setMotion(pl);
            }
            break;
        }
    }
}

/* The button to shoot: held, not held, pressed. */
int joyFireOn()
{
    if (Key.on & 0x80) {
        if (STA_CK(STATUS_FLAG_0A) || STA_CK(STATUS_FLAG_40)) {
            STA_ON(STATUS_FLAG_11);
            if (pG->room_no == 0x11C && STA_CK(STATUS_FLAG_40)) {
                pG->room_flag[0] |= 0x20000000;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

int joyFireOff()
{
    if (!(Key.on & 0x80)) {
        if (STA_CK(STATUS_FLAG_0A) || STA_CK(STATUS_FLAG_40)) {
            STA_ON(STATUS_FLAG_11);
            return 0;
        }
        return 1;
    }
    return 0;
}

int joyFireTrg()
{
    if (Key.trg & 0x80) {
        if (STA_CK(STATUS_FLAG_0A) || STA_CK(STATUS_FLAG_40)) {
            STA_ON(STATUS_FLAG_11);
            return 0;
        }
        return 1;
    }
    return 0;
}

/* Does the player raise his weapon? */
int joyKamae()
{
    cPlayer* pl = pPL;

    if (!(pSys->field_0x00 & 0x4000000)) {
        switch (pG->field_0x7eea) {
        case 0:
        case 2:
        case 4:
            if (joyLKamae()) {
                return 0;
            }
        case 3:
        case 5:
            if (pPL->field_0x958->field_0x34->keyKamae()) {
                return 1;
            }
            break;
        case 1:
            break;
        }
    } else {
        switch (pG->field_0x7eea) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
            if (pl->field_0x524 & 0x1000) {
                return 0;
            }
            if (pl->field_0x958->field_0x34->keyKamae()) {
                return 1;
            }
            break;
        }
    }
    return 0;
}

/* And his knife? */
int joyLKamae()
{
    cPlayer* pl = pPL;

    if (!(pSys->field_0x00 & 0x4000000)) {
        switch (pG->field_0x7eea) {
        case 0:
        case 2:
        case 4:
            if (pG->field_0x7eea == 2 && !SYS_CK(SYSTEM_FLAG_13)) {
                break;
            }
            if (Key.on & 0x800) {
                return 1;
            }
            break;
        }
    } else {
        switch (pG->field_0x7eea) {
        case 0:
        case 2:
        case 4:
            if (pG->field_0x7eea == 2 && !SYS_CK(SYSTEM_FLAG_13)) {
                break;
            }
            if (pl->field_0x524 & 0x1000) {
                if (Key.on & 0x10) {
                    return 1;
                }
                break;
            }
            return 0;
        }
    }
    return 0;
}

static float water_power = 0.055f;
static float water_walk = 1000.0f;
static float water_run = 6000.0f;
static u8 water_cnt;
static u8 water_wait;

/* The waves around the player when he stands or goes in the water. */
void PlWaterProc(cPlayer* pl)
{
    if (!STA_CK(STATUS_FLAG_2A)) {
        if (++water_cnt % 13 == 0) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, pl->field_0x8e8->field_0x00, pl->field_0x8e8->field_0x04, 0, 0, pl, NULL);
        }
        float dist = GetDistance(&pl->field_0x650, &pl->pos);
        if (water_wait) {
            water_wait--;
        } else if (dist > water_run) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, pl->field_0x8e8->field_0x10, pl->field_0x8e8->field_0x14, 0, 0, pl, NULL);
            water_wait = 10;
        } else if (dist > water_walk) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, pl->field_0x8e8->field_0x08, pl->field_0x8e8->field_0x0c, 0, 0, pl, NULL);
            water_wait = 16;
        }
        if (dist > water_walk) {
            AddWaterPower(pPL->pos, water_power);
        }
        pl->field_0x650 = pl->pos;
    }
}

/* Ends what the player does. */
void PlMotionReset()
{
    pPL->motion.field_0xd8 = 1.0f;
    cPlayer* pl = pPL;
    if (pl->r_no[0] != 0) {
        return;
    }
    if (pl->r_no[1] == 0xF || pl->r_no[1] == 0x11 || pl->r_no[1] == 6) {
        return;
    }
    switch (pG->field_0x7eea) {
    case 0:
    case 2:
    case 4:
        if (pG->field_0x7eea != 2 || SYS_CK(SYSTEM_FLAG_13)) {
            if (pG->field_0x7eea == 2) {
                pl->setRightHand(1);
            }
            if (IsValidAdr(pl->body->knife)) {
                pl->body->knife->be_flag &= ~0x8;
            }
            if (pl->field_0x958->field_0x38) {
                pl->field_0x958->field_0x38->interrupt();
            }
            if (pl->field_0x958->field_0x34) {
                pl->field_0x958->field_0x34->interrupt();
            }
        }
        break;
    }
    pl->field_0x620 = 0;
    pl->field_0x621 = 0;
    pl->setRno(0, 0, 0, 1);
}

/* Can the player heal the partner? -1 = the partner does it to him */
int SubCharCheckHealing()
{
    Vec from;
    Vec to;
    Vec hit;
    Vec norm;

    if (STA_CK(STATUS_FLAG_42)) {
        return -1;
    }
    if (GetDistance(pPL->pos, pSUB->pos) > 25000000.0f) {
        return 0;
    }
    if (!STA_CK(STATUS_FLAG_48)) {
        from = pPL->getPartsPtr(4)->world;
        to = pSUB->getPartsPtr(4)->world;
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            return 0;
        }
        if (EmHitCheck(&hit, &norm, &from, &to, 1)) {
            return 0;
        }
    }
    if (pSUB->r_no[0] == 0 && pSUB->r_no[1] == 0x10) {
        return 0;
    }
    return 1;
}

int SubCharMotionReset()
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub == NULL || sub->r_no[0] != 0) {
        return 0;
    }
    if (sub->r_no[1] >= 2) {
        return 0;
    }
    sub->setRno(0, 0, 0, 1);
    return 1;
}

void PlSetEyeMode(u8 mode)
{
    pPL->field_0x642 = mode;
}

/* Where the upper body looks. */
float PlGetDirY()
{
    cPlayer* pl = pPL;

    return pl->ang.y + pl->waist->field_0x04;
}

void PlRegistBoss(cEm* em, u32 no)
{
    cPlayer* pl = pPL;

    pl->field_0x8ec = em;
    pl->field_0x8f0 = no;
}

int PlIsArmor()
{
    if (!SYS_CK(SYSTEM_FLAG_1A) && pG->field_0x7eea == 0) {
        return ItemMgr.num(0xFE) != 0;
    }
    return 0;
}

/* The player whistles for the partner. */
int PlSetWhistle()
{
    if (!(Key.trg & 0x200)) {
        return 0;
    }
    if (STA_CK(STATUS_FLAG_15)) {
        return 0;
    }
    if (!STA_CK(STATUS_FLAG_3D)) {
        return 0;
    }
    cPlayer* pl = pPL;
    if (pl->r_no[1] >= 7) {
        return 0;
    }
    if (pl->r_no[1] == 6) {
        switch (pl->r_no[2]) {
        case 2:
        case 4:
        case 6:
            return 0;
        }
    }
    pl->interrupt();
    pl->setRno(0, 0x14, 0, 0);
    return 1;
}

int PlGetWeaponNo()
{
    cPlayer* pl = pPL;

    if (pl->r_no[0] == 0 && pl->r_no[1] == 0xB && pl->r_no[2] != 3) {
        return 0x10;
    }
    if (!joyLKamae()) {
        return pG->field_0x7ee2;
    }
    return 0x10;
}

void PlSetFace(int no)
{
    cPlayer::FACE_TYPE type;

    switch (no) {
    default:
        type = cPlayer::FACE_TYPE_0;
        break;
    case 1:
        type = cPlayer::FACE_TYPE_1;
        break;
    case 2:
        type = cPlayer::FACE_TYPE_2;
        break;
    }
    pPL->setFace(type);
}

void SubCharSetFace(int no)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub->id == 3) {
        sub->setFace(no);
    }
}

/* Removes what was made with the data of the player. */
void PlDataRelease()
{
    cObj* obj = ObjMgr.getActiveWork();

    while (obj) {
        cObj* now = obj;
        obj = ObjMgr.getNext(obj);
        switch (now->id) {
        case cObjMgr::ID_GRENADE:
        case cObjMgr::ID_LAUNCHER:
        case cObjMgr::ID_GRE_FIRE:
        case cObjMgr::ID_GRE_LIGHT:
        case cObjMgr::ID_EGG:
            ObjMgr.destroy(now);
            break;
        }
    }
    cEm* em = EmMgr.getActiveWork();
    while (em) {
        cEm* now = em;
        em = EmMgr.getNext(em);
        if (now->id == 0x5F) {
            EmMgr.destroy(now);
        }
    }
}

void SubCharIgnorePants(int on)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->id != 2) {
        sub->ignorePants(on);
    }
}

INCLUDE_DATA
