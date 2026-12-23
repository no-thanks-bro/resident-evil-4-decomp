#ifndef PL_SUB_H
#define PL_SUB_H

#include "types.h"

struct CLOTH_AT;
struct CLOTH_INFO;
class cEm;
class cPlayer;
class cSubChar;
struct tagVec;

enum SCC_MODE { SCC_MODE_0, SCC_MODE_1 };

struct PlEffRoom {
    s32 field_0x00;                  /* 0x00 ? */
    u8 field_0x04;                   /* 0x04 ? */
    u8 field_0x05[0x3];              /* 0x05 */
    s32 field_0x08;                  /* 0x08 ? */
    u8 field_0x0c;                   /* 0x0C ? */
    u8 field_0x0d[0x3];              /* 0x0D */
    s32 field_0x10;                  /* 0x10 ? */
    u8 field_0x14;                   /* 0x14 ? */
    u8 field_0x15[0xb];              /* 0x15 */
    s32 field_0x20;                  /* 0x20 ? */
    u8 field_0x24;                   /* 0x24 ? */
    u8 field_0x25[0x3];              /* 0x25 */
    s32 field_0x28;                  /* 0x28 ? */
    u8 field_0x2c;                   /* 0x2C ? */
    u8 field_0x2d[0x3];              /* 0x2D */
    /* size 0x30 or more */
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
