#ifndef PL_WEP_H
#define PL_WEP_H

#include "types.h"

class cObjWep;
class cEm;
class cPlayer;
struct tagVec;

class cPlWep {
public:
    u8 field_0x00[0x20];             /* 0x00 */
    u8 field_0x20;                   /* 0x20 ? */
    u8 field_0x21;                   /* 0x21 ? */
    u8 field_0x22[0x1];              /* 0x22 */
    u8 field_0x23;                   /* 0x23 */
    u8 field_0x24;                   /* 0x24 */
    u8 field_0x25[0x1];              /* 0x25 */
    u8 field_0x26;                   /* 0x26 */
    u8 field_0x27[0x1];              /* 0x27 */
    float field_0x28;                /* 0x28 */
    float field_0x2c;                /* 0x2C */
    float field_0x30;                /* 0x30 */
    cObjWep* field_0x34;             /* 0x34 */
    cObjWep* field_0x38;             /* 0x38 */
    u8 field_0x3c[0x4];              /* 0x3C */
    u8 field_0x40;                   /* 0x40 */
    u8 field_0x41[0x3];              /* 0x41 */
    /* size 0x44 */

    cPlWep();

    float getAngle();
    float getPitch();
    void move();
    void setTrans(bool, u32);
    int lockInit();
    void lockMove();
    int lockNext();
};

extern void (*WeaponInitFunc)(cPlayer*);

int PlWepHitCheck(cPlayer*, tagVec*, u16, u32);
int PlWepHitCheck2(cPlayer*, tagVec*, tagVec*, u16, u32, float);
int PlWepHitCheck3(tagVec*, u16, float, u32);
float rangeDist(const tagVec*, const cEm*, float);
cEm* SearchLockEm(tagVec*, cEm*);
int SearchTargetEm(tagVec*, cEm*, float);
int PlCornerCheck();
extern u8 lockCtr;

void PlWepLockCtrl(cPlayer*, u8);
void PlWepLockRandInit();
void PlWepLockRand(cPlayer*, u8, float&, float&);
void PlWepAutoTrack(cPlayer*, float, u32);
void PlSetLockPitch(cPlayer*);
int GetWepSizeGroup(u8);

extern void (*WeaponInitFunc)(cPlayer*);

#endif
