/* What belongs to a player besides his class: hair and clothes, the effects of steps, voices. */
#include "fade_white.h"
#include "pl_sub.h"
#include "act_btn.h"
#include "atari.h"
#include "eff_sys.h"
#include "em_cloth.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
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
    em->be_flag &= ~BE_CLOTH_RESET;
}

/* event: 1 = with the shapes for a scene */
void PlClothSetGirl(cEm* em, CLOTH_INFO* skirt, CLOTH_INFO* hair, CLOTH_INFO* ribbon, u32 event)
{
    if (pG->sub_costume == 2) {
        setArmorHair(em, hair, event);
    } else {
        setGirlHair(em, hair, event);
        if (pG->sub_costume == 1) {
            setGirlRibbon(em, ribbon);
        } else {
            setGirlSkirt(em, skirt, event);
        }
    }
}

void PlClothMoveGirl(cEm* em, CLOTH_INFO* skirt, CLOTH_INFO* hair, CLOTH_INFO* ribbon)
{
    if (pG->sub_costume == 2) {
        moveArmorHair(em, hair);
        em->be_flag &= ~0xC00000;
        em->be_flag &= ~BE_CLOTH_RESET;
        return;
    }
    moveGirlHair(em, hair);
    if (pG->sub_costume == 1) {
        moveGirlRibbon(em, ribbon);
        bendGirlRibbon(em);
    } else {
        moveGirlSkirt(em, skirt);
    }
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}

void PlClothSetLuis(cEm* em, CLOTH_INFO* hair)
{
    setLuisHair(em, hair);
}

void PlClothMoveLuis(cEm* em, CLOTH_INFO* hair)
{
    moveLuisHair(em, hair);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}

void PlClothSetAda4(cEm* em, CLOTH_INFO*, CLOTH_INFO* dress, CLOTH_INFO*, u32 event)
{
    setAdaDress(em, dress, event);
}

void PlClothMoveAda4(cEm* em, CLOTH_INFO*, CLOTH_INFO* dress, CLOTH_INFO*)
{
    moveAdaDress(em, dress);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~BE_CLOTH_RESET;
}

static void setLeonHair(cEm* em, CLOTH_INFO* info)
{
    if (pG->pl_costume == 4) {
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
    if (pG->pl_costume != 4) {
        PenClothMove(em, info);
    }
}

static void setLeonJacket(cEm* em, CLOTH_INFO* info)
{
    if (pG->pl_costume != 0) {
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
    if (pG->pl_costume == 0) {
        PenClothMove3(em, info, true);
    }
}

static void setLeonHolster(cEm* em, CLOTH_INFO* info)
{
    if (pG->pl_costume != 1) {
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
    if (pG->pl_costume == 1) {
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
    PSMTXIdentity(parts->local_mat);
    TransMatrix(parts->local_mat, parts->pos);
    PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
    parts->world.x = parts->mat[3][0];
    parts->world.y = parts->mat[3][1];
    parts->world.z = parts->mat[3][2];
    PSMTXConcat(parts->mat, turn, mat);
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
    PSMTXRotRad(parts->local_mat, 'x', ang.x);
    TransMatrix(parts->local_mat, parts->pos);
    PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
    PSMTXConcat(parts->mat, turn, mat);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    PSMTXMultVecSR(mat, &axis, &axis);
    PSMTXRotAxisRad(rot, &axis, ang.y);
    PSMTXConcat(rot, parts->mat, parts->mat);
    TransMatrix(parts->mat, parts->world);
    PSMTXConcat(parts->mat, turn, mat);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    PSMTXMultVecSR(mat, &axis, &axis);
    PSMTXRotAxisRad(rot, &axis, ang.z);
    PSMTXConcat(rot, parts->mat, parts->mat);
    TransMatrix(parts->mat, parts->world);

    parts = em->getPartsPtr(0x8E);
    PSMTXIdentity(parts->local_mat);
    TransMatrix(parts->local_mat, parts->pos);
    PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
    parts->world.x = parts->mat[3][0];
    parts->world.y = parts->mat[3][1];
    parts->world.z = parts->mat[3][2];
    PSMTXConcat(parts->mat, turn, mat);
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
    PSMTXRotRad(parts->local_mat, 'x', ang.x);
    TransMatrix(parts->local_mat, parts->pos);
    PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
    PSMTXConcat(parts->mat, turn, mat);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    PSMTXMultVecSR(mat, &axis, &axis);
    PSMTXRotAxisRad(rot, &axis, ang.y);
    PSMTXConcat(rot, parts->mat, parts->mat);
    TransMatrix(parts->mat, parts->world);
    PSMTXConcat(parts->mat, turn, mat);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    PSMTXMultVecSR(mat, &axis, &axis);
    PSMTXRotAxisRad(rot, &axis, ang.z);
    PSMTXConcat(rot, parts->mat, parts->mat);
    TransMatrix(parts->mat, parts->world);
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
    if (pG->pl_costume != 4) {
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
    if (pG->pl_costume == 4) {
        PenClothMove3(em, info, true);
    }
}

/* Changes the player to another one: the two swap their life and their money. */
void PlSelect(u8 no)
{
    if (pG->pl_type != no) {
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
    pG->pl_type = no;
    PlSetCostume();
    pG->pl_read_flag |= 1;
}

/* Which costume the player wears, by the story and what he has. */
int PlSetCostume()
{
    if (SYS_CK(SYSTEM_FLAG_00)) {
        return pG->pl_costume;
    }
    if (SYS_CK(SYSTEM_FLAG_01)) {
        return pG->pl_costume;
    }
    if (SYS_CK(SYSTEM_FLAG_13)) {
        return pG->pl_costume;
    }
    switch (pG->pl_type) {
    case 0:
        switch (pG->sub_costume) {
        default:
            if (ItemMgr.num(ITEM_TACTICAL_VEST, ITEM_CHAR_TYPE_0)) {
                pG->pl_costume = 2;
            } else if (SCF_CK(SCENARIO_FLAG_0A)) {
                pG->pl_costume = 1;
            } else {
                pG->pl_costume = 0;
            }
            break;
        case 2:
            pG->pl_costume = 4;
            break;
        case 1:
            pG->pl_costume = 3;
            break;
        }
        break;
    case 2:
        switch (pG->sub_costume) {
        default:
            pG->pl_costume = 0;
            break;
        case 1:
            pG->pl_costume = 1;
            break;
        case 2:
            pG->pl_costume = 3;
            break;
        }
        break;
    default:
        pG->pl_costume = pG->sub_costume;
        break;
    }
    pG->pl_read_flag |= 1;
    return pG->pl_costume;
}

/* Loads the data of the player again, for another player or costume. */
void PlChangeData()
{
    pPL->weaponRelease();
    PlDataRelease();
    EspDataRelease(3, 1, 1);
    pPL->cModel::push();
    pG->pl_read_flag |= 1;
    ReadPlayerData(pG->pl_type, pG->pl_costume);
    cPlayer* pl = pPL;
    pl->setModel();
    pl->setMotion();
    EspDataLoad(PlData(26), 3, ESP_DATALOAD_FLG_0);
    pPL->weaponInit();
    pl->be_flag |= BE_MOVE;
    pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
    pl->mot_hokan = 0;
    pl->mot_frame = 0;
    pl->initCloth();
}

/* How often the player has pressed the buttons to get free. */
void PlGachaInit()
{
    pPL->gacha_num = 0;
}

void PlGachaMove()
{
    cPlayer* pl = pPL;

    ActBtn.set(ACTION_TYPE_SHAKE_OFF, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_11, ACTION_FUNC_TYPE_CALL, NULL);
    if (Key.trg & 0xF) {
        pl->gacha_num++;
    }
    if (Key.trg & 0xC0000000) {
        pl->gacha_num++;
    }
    if (Key.trg & 0xC000000) {
        pl->gacha_num++;
    }
}

u32 PlGachaGet()
{
    s32 num = pPL->gacha_num;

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
    case PL_R0_MOVE:
        switch (pl->r_no[1]) {
        case PL_R1_STAND:
            status = 0x1;
            break;
        case PL_R1_WALK:
        case PL_R1_TURN:
        case PL_R1_QUICK_TURN:
            status = 0x2;
            break;
        case PL_R1_BACK:
            status = 0x4;
            break;
        case PL_R1_RUN:
            status = 0x8;
            break;
        case PL_R1_WEAPON:
        case PL_R1_KNIFE:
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
        case PL_R1_SQUAT:
            status = 0x8000;
            break;
        case PL_R1_PUSH:
            status = 0x400;
            break;
        case PL_R1_STEP_UP:
            status = 0x100;
            break;
        case PL_R1_LADDER:
            status = 0x40000;
            break;
        case PL_R1_STEP_DOWN:
            status = 0x200;
            break;
        case 18:
            status = 0x10000;
            break;
        case PL_R1_FALL:
            status = 0x80000;
            break;
        default:
            status = 0x80000000;
            break;
        }
        break;
    case PL_R0_DAMAGE:
    case 4:
        status = 0x80;
        break;
    case PL_R0_DIE:
        status = 0x2000;
        break;
    default:
        status = 0x80000000;
        break;
    }
    if (pl->pl_flag & 2) {
        status |= 0x20000;
    }
    return status;
}

void PlSetCrouch()
{
    pPL->setRno(PL_R0_MOVE, PL_R1_SQUAT, 0, 0);
}

void PlSetHand(u32 mode, u32 no)
{
    pPL->wep->setTrans(mode != 1, no);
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
    pl->catch_em = em;
}

void EndPlDamage()
{
    cPlayer* pl = pPL;

    pl->motion_data = pl->org_motion_data;
    pl->dmg_info.clear();
    pPL->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
    pl->atari_info.on();
    pl->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    if (pG->pl_type != 1) {
        pl->wep->setTrans(true, 0);
        if (pl->wep->obj) {
            pl->wep->obj->setHand();
        }
    }
    pl->atari_info.set(400.0f, 200.0f, 10);
    pl->endDamage();
}

void SetSubAux(void (*func)(cSubChar*), void (*end)(cSubChar*))
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->id != 2) {
        sub->aux_func = func;
        sub->aux_end_func = end;
        sub->dmg_info.flag = 0;
        sub->setRno(SUB_R0_CORE, SUB_R1_AUX, 0, 0);
    }
}

void SetSubBulldozer(void (*func)(cSubChar*), void (*end)(cSubChar*))
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->id != 2) {
        sub->aux_func = func;
        sub->aux_end_func = end;
        sub->setRno(SUB_R0_BULL, 0, 0, 0);
    }
}

/* An enemy holds the partner: from now on func moves him. */
void SetSubDamage(cEm* em, void (*func)())
{
    cEm* sub = pSUB;

    if (sub) {
        if (sub->id == 2) {
            cSubSubLeon* leon = (cSubSubLeon*)sub;
            leon->setEmFunc(func);
            leon->setRno(4, 0, 0, 0);
            sub->dmg_info.set(0, 10);
            sub->atari_info.onOba();
            sub->catch_em = em;
        } else if (sub->id == 3) {
            ((cSubChar*)sub)->setEmFunc(func);
            sub->setRno(4, 0, 0, 0);
            sub->dmg_info.set(0, 10);
            sub->atari_info.onOba();
            sub->catch_em = em;
        } else {
            cSubLuis* luis = (cSubLuis*)sub;
            luis->setEmFunc(func);
            luis->setRno(4, 0, 0, 0);
            sub->dmg_info.set(0, 10);
            sub->atari_info.onOba();
            sub->catch_em = em;
        }
    }
}

void EndSubDamage()
{
    cEm* sub = pSUB;

    if (sub) {
        if (sub->id == 3) {
            sub->motion_data = sub->org_motion_data;
            sub->dmg_info.clear();
            ((cSubChar*)sub)->endDamage();
            sub->setRno(0, 0, 0, 0);
            sub->atari_info.on();
            sub->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            sub->atari_info.set(400.0f, 200.0f, 10);
        } else if (sub->id == 4) {
            sub->motion_data = sub->org_motion_data;
            sub->dmg_info.clear();
            ((cSubLuis*)sub)->endDamage();
            sub->setRno(0, 0, 0, 0);
            sub->atari_info.on();
            sub->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            sub->atari_info.set(400.0f, 200.0f, 10);
        } else if (sub->id == 2) {
            sub->motion_data = sub->org_motion_data;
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
            switch (pG->sub_costume) {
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
            PSMTXMultVec(pPL->mat, &p, &p);
            em->setPos(p);
            setAngY(em, ang);
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 200.0f;
            PSMTXMultVec(pPL->mat, &p, &p);
            cPlayer* pl = pPL;
            pl->setPos(p);
            setAngY(pl, ang);
        } else {
            em->setPos(pos);
            setAngY(em, ang);
        }
        em->em_flag |= 1;
        pSUB = (cPlayer*)em;
    }
}

/* option: bit 0 = at once, bit 1 = the player can not call him */
void SubCharCtrl(SCC_MODE mode, u32 option)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->hp > 0 && sub->id != 2) {
        switch (mode) {
        case SCC_MODE_WAIT:
            sub->control(cSubChar::MODE_WAIT);
            if (option & 1) {
                sub->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 1);
                sub->move();
            }
            break;
        case SCC_MODE_FOLLOW:
            sub->control(cSubChar::MODE_FOLLOW);
            if (option & 1) {
                sub->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 1);
                sub->move();
            }
            break;
        case SCC_MODE_DESTROY:
            EmMgr.destroy(sub);
            pSUB = NULL;
            break;
        case SCC_MODE_STOP:
            sub->control(cSubChar::MODE_STOP);
            break;
        case SCC_MODE_WARP:
            sub->control(cSubChar::MODE_WARP);
            break;
        case SCC_MODE_EVENT:
            sub->dmg_info.flag = 0;
            sub->setRno(SUB_R0_EVENT, 0, 0, 0);
            break;
        case SCC_MODE_INIT:
            sub->control(cSubChar::MODE_INIT);
            break;
        case SCC_MODE_STAY:
            sub->control(cSubChar::MODE_STAY);
            break;
        }
        if (option & 2) {
            sub->flag |= 0x80;
        } else {
            sub->flag &= ~0x80;
        }
        if (sub->r_no[0] != SUB_R0_CORE || sub->r_no[1] != SUB_R1_AUX) {
            sub->aux_func = NULL;
        }
        sub->aux_end_func = NULL;
    }
}

/* Can the player tell the partner to wait or to come? */
int SubCharCheckCtrl()
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub->id == 2) {
        return 0;
    }
    if (sub->flag & 0x80) {
        return 1;
    }
    if (!(sub->flag & 0x40)) {
        return 0;
    }
    if (sub->flag & 1) {
        return 0;
    }
    if (sub->flag & 8) {
        return 0;
    }
    if (sub->r_no[0] != SUB_R0_CORE) {
        return 0;
    }
    switch (sub->r_no[1]) {
    case 3:
    case SUB_R1_AUX:
    case SUB_R1_HIDE:
    default:
        return 0;
    case SUB_R1_FOOTWORK:
    case SUB_R1_MOVE:
    case SUB_R1_BEHIND:
    case SUB_R1_KAGAMU:
    case SUB_R1_BEHIND2:
    case SUB_R1_PANTS:
    case SUB_R1_DOWN:
    case SUB_R1_FENCE:
    case SUB_R1_FALL:
    case SUB_R1_ACTION:
    case 11:
    case SUB_R1_LADDER:
    case 13:
    case SUB_R1_BACK:
    case SUB_R1_STOOP:
    case SUB_R1_FALL_WAIT:
    case SUB_R1_LADDER_WAIT:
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
            sub->work1 = 1;
            return;
        case 1:
            break;
        default:
            return;
        }
        sub->hide_pos = pos;
        sub->work0 = kind;
        sub->setRno(SUB_R0_CORE, SUB_R1_HIDE, 0, 0);
    }
}

/* Sends the partner to a place; ang = 193.0f: he may look anywhere there. option: bit 0 = he does not come back */
void SubCharMoveTo(float x, float y, float z, float ang, u32 option)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub->id != 2) {
        if (!(sub->flag & 8) || x != sub->go_pos.x || y != sub->go_pos.y || z != sub->go_pos.z ||
            ang != sub->go_ang) {
            sub->go_pos.x = x;
            sub->go_pos.y = y;
            sub->go_pos.z = z;
            sub->go_ang = ang;
            sub->control(cSubChar::MODE_GO);
            sub->analyze();
            sub->move();
            sub->state_flag &= ~0x40;
            if (option & 1) {
                sub->flag |= 0x10;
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
    PSMTXMultVecSR(pl->mat, &p, &p);
    PSVECAdd(&p, &pos, &p);
    pl->setPos(p);
    a.x = 0.0f;
    a.y = ang;
    a.z = 0.0f;
    pl->setAng(a);
    pl->setRno(PL_R0_MOVE, PL_R1_LADDER, 0, 0);
    if (num > 0) {
        pl->r_no[2] = 0;
        pl->work0 = num - 2;
    } else {
        pl->r_no[2] = 10;
        pl->work0 = -num - 2;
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
        if (pl->wep->obj) {
            pl->wep->obj->interrupt();
        }
        pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
    }
}

/* Other motions for the player in a room, 0 = as before. */
void PlRegistMotion(u32 mot0, u32 mot1, u32 mot2, u32 mot3, u32 mot4, u32 mot5, u32 mot6, u32 mot7, u32 mot8, u32 mot9,
                    u32 mot10, u32 mot11)
{
    cPlayer* pl = pPL;

    if (mot0) {
        pl->room_mot_tbl[0] = mot0;
    }
    if (mot1) {
        pl->room_mot_tbl[1] = mot1;
    }
    if (mot2) {
        pl->room_mot_tbl[2] = mot2;
    }
    if (mot3) {
        pl->room_mot_tbl[3] = mot3;
    }
    if (mot4) {
        pl->room_mot_tbl[4] = mot4;
    }
    if (mot5) {
        pl->room_mot_tbl[5] = mot5;
    }
    if (mot6) {
        pl->room_mot_tbl[6] = mot6;
    }
    if (mot7) {
        pl->room_mot_tbl[7] = mot7;
    }
    if (mot8) {
        pl->room_mot_tbl[8] = mot8;
    }
    if (mot9) {
        pl->room_mot_tbl[9] = mot9;
    }
    if (mot10) {
        pl->room_mot_tbl[10] = mot10;
    }
    if (mot11) {
        pl->room_mot_tbl[11] = mot11;
    }
}

void SubCharRegistMotion(u32 mot0, u32 mot1)
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub && sub->id != 2) {
        if (mot0) {
            sub->regist_mot = mot0;
        }
        if (mot1) {
            sub->regist_seq = mot1;
        }
    }
}

void PlRegistRoomEff(const PlEffRoom& eff)
{
    pPL->room_eff = &eff;
}

/* The weapons that show their bullets show how many there are now. */
void PlReloadBullet()
{
    cPlayer* pl = pPL;

    if (pG->pl_type != 1) {
        switch (pG->wep_no) {
        case WEP_LAUNCHER:
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_KLAUSER_BOW:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            if (pl->wep->obj) {
                pl->wep->obj->setMotion(pl);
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

    if (!(pSys->option_flag & 0x4000000)) {
        switch (pG->pl_type) {
        case 0:
        case 2:
        case 4:
            if (joyLKamae()) {
                return 0;
            }
        case 3:
        case 5:
            if (pPL->wep->obj->keyKamae()) {
                return 1;
            }
            break;
        case 1:
            break;
        }
    } else {
        switch (pG->pl_type) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
            if (pl->pl_flag & 0x1000) {
                return 0;
            }
            if (pl->wep->obj->keyKamae()) {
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

    if (!(pSys->option_flag & 0x4000000)) {
        switch (pG->pl_type) {
        case 0:
        case 2:
        case 4:
            if (pG->pl_type == 2 && !SYS_CK(SYSTEM_FLAG_13)) {
                break;
            }
            if (Key.on & 0x800) {
                return 1;
            }
            break;
        }
    } else {
        switch (pG->pl_type) {
        case 0:
        case 2:
        case 4:
            if (pG->pl_type == 2 && !SYS_CK(SYSTEM_FLAG_13)) {
                break;
            }
            if (pl->pl_flag & 0x1000) {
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
            EstSet(pl, -1, NULL, NULL, pl->room_eff->stand_file, pl->room_eff->stand_no, 0, 0, pl, NULL);
        }
        float dist = GetDistance(&pl->water_pos, &pl->pos);
        if (water_wait) {
            water_wait--;
        } else if (dist > water_run) {
            EstSet(pl, -1, NULL, NULL, pl->room_eff->run_file, pl->room_eff->run_no, 0, 0, pl, NULL);
            water_wait = 10;
        } else if (dist > water_walk) {
            EstSet(pl, -1, NULL, NULL, pl->room_eff->walk_file, pl->room_eff->walk_no, 0, 0, pl, NULL);
            water_wait = 16;
        }
        if (dist > water_walk) {
            AddWaterPower(pPL->pos, water_power);
        }
        pl->water_pos = pl->pos;
    }
}

/* Ends what the player does. */
void PlMotionReset()
{
    pPL->motion.seq_speed = 1.0f;
    cPlayer* pl = pPL;
    if (pl->r_no[0] != PL_R0_MOVE) {
        return;
    }
    if (pl->r_no[1] == PL_R1_BOAT || pl->r_no[1] == PL_R1_SQUAT || pl->r_no[1] == PL_R1_WEAPON) {
        return;
    }
    switch (pG->pl_type) {
    case 0:
    case 2:
    case 4:
        if (pG->pl_type != 2 || SYS_CK(SYSTEM_FLAG_13)) {
            if (pG->pl_type == 2) {
                pl->setRightHand(1);
            }
            if (IsValidAdr(pl->body->knife)) {
                pl->body->knife->be_flag &= ~INFO_BE_TRANS;
            }
            if (pl->wep->obj2) {
                pl->wep->obj2->interrupt();
            }
            if (pl->wep->obj) {
                pl->wep->obj->interrupt();
            }
        }
        break;
    }
    pl->mot_frame = 0;
    pl->mot_hokan = 0;
    pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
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
    if (pSUB->r_no[0] == SUB_R0_CORE && pSUB->r_no[1] == SUB_R1_HIDE) {
        return 0;
    }
    return 1;
}

int SubCharMotionReset()
{
    cSubChar* sub = (cSubChar*)pSUB;

    if (sub == NULL || sub->r_no[0] != SUB_R0_CORE) {
        return 0;
    }
    if (sub->r_no[1] >= 2) {
        return 0;
    }
    sub->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 1);
    return 1;
}

void PlSetEyeMode(u8 mode)
{
    pPL->eye_mode = mode;
}

/* Where the upper body looks. */
float PlGetDirY()
{
    cPlayer* pl = pPL;

    return pl->ang.y + pl->waist->ang;
}

void PlRegistBoss(cEm* em, u32 no)
{
    cPlayer* pl = pPL;

    pl->boss = em;
    pl->boss_flag = no;
}

int PlIsArmor()
{
    if (!SYS_CK(SYSTEM_FLAG_1A) && pG->pl_type == 0) {
        return ItemMgr.num(ITEM_TACTICAL_VEST) != 0;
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
    if (pl->r_no[1] == PL_R1_WEAPON) {
        switch (pl->r_no[2]) {
        case 2:
        case 4:
        case 6:
            return 0;
        }
    }
    pl->interrupt();
    pl->setRno(PL_R0_MOVE, PL_R1_CALL, 0, 0);
    return 1;
}

int PlGetWeaponNo()
{
    cPlayer* pl = pPL;

    if (pl->r_no[0] == PL_R0_MOVE && pl->r_no[1] == PL_R1_KNIFE && pl->r_no[2] != 3) {
        return WEP_KNIFE;
    }
    if (!joyLKamae()) {
        return pG->wep_no;
    }
    return WEP_KNIFE;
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
        if (now->id == EM_ID_MINE) {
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
