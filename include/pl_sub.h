#ifndef PL_SUB_H
#define PL_SUB_H

#include "types.h"

struct CLOTH_AT;
struct CLOTH_INFO;
class cEm;
class cPlayer;
class cSubChar;
struct tagVec;

/* What the partner is told */
enum SCC_MODE {
    SCC_MODE_WAIT,
    SCC_MODE_FOLLOW,
    SCC_MODE_DESTROY,
    SCC_MODE_STOP,                   /* does nothing at all */
    SCC_MODE_WARP,                   /* to the player, and follows him */
    SCC_MODE_EVENT,                  /* an event moves her */
    SCC_MODE_INIT,
    SCC_MODE_STAY                    /* waits, and the player can not call her */
};

/* The effects of the steps in a room: where each one is, and its number. */
struct PlEffRoom {
    s32 stand_file;                  /* 0x00: a file and a number for EstSet(): in water, standing */
    u8 stand_no;                     /* 0x04 */
    s32 walk_file;                   /* 0x08 */
    u8 walk_no;                      /* 0x0C */
    s32 run_file;                    /* 0x10 */
    u8 run_no;                       /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    u8 field_0x1c;                   /* 0x1C */
    s32 foot0_file;                  /* 0x20: a step, ESP_FOOT_TYPE_0 */
    u8 foot0_no;                     /* 0x24 */
    s32 foot1_file;                  /* 0x28: ESP_FOOT_TYPE_1 */
    u8 foot1_no;                     /* 0x2C */
    /* size 0x30 */
};

void PlClothSetLeon(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*);
void PlClothMoveLeon(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*);
void PlClothSetGirl(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*, u32);
void PlClothMoveGirl(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*);
void PlClothSetLuis(cEm*, CLOTH_INFO*);
void PlClothMoveLuis(cEm*, CLOTH_INFO*);
/* Ada's hair, the same with each of her clothes */
extern float adaHairMax[14];
extern float adaHairWindS[14];
extern float adaHairWindR[14];
extern CLOTH_AT adaHairAt[6];

void PlClothSetAda4(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*, u32);
void PlClothMoveAda4(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*);
void PlSelect(u8);
int PlSetCostume();
void PlChangeData();
void PlGachaInit();
void PlGachaMove();
u32 PlGachaGet();
void PlSetDamageSe(int);
u32 PlGetStatus();
void PlSetCrouch();
void PlSetHand(u32, u32);
void PlDeleteEff();
void SubCharSetHand(u32);
void SetPlDamage(cEm*, void (*)(cPlayer*));
void EndPlDamage();
void SetSubAux(void (*)(cSubChar*), void (*)(cSubChar*));
void SetSubBulldozer(void (*)(cSubChar*), void (*)(cSubChar*));
void SetSubDamage(cEm*, void (*)());
void EndSubDamage();
void SubCharInit(u8, const tagVec&, float);
void SubCharCtrl(SCC_MODE, u32);
int SubCharCheckCtrl();
void SubCharCtrlHide(const tagVec&, int);
void SubCharMoveTo(float, float, float, float, u32);
void PlSetLadder(tagVec&, float, int);
void PlSetNeck(int);
void PlEndCamera();
void PlRegistMotion(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
void SubCharRegistMotion(u32, u32);
void PlRegistRoomEff(const PlEffRoom&);
void PlReloadBullet();
int joyFireOn();
int joyFireOff();
int joyFireTrg();
int joyKamae();
int joyLKamae();
void PlWaterProc(cPlayer*);
void PlMotionReset();
int SubCharCheckHealing();
int SubCharMotionReset();
void PlSetEyeMode(u8);
float PlGetDirY();
void PlRegistBoss(cEm*, u32);
int PlIsArmor();
int PlSetWhistle();
int PlGetWeaponNo();
void PlSetFace(int);
void SubCharSetFace(int);
void PlDataRelease();
void SubCharIgnorePants(int);

#endif
