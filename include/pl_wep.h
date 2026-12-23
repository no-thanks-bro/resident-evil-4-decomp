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
    u8 aim_dir;                      /* 0x24: by the keys when he begins to aim: 0 and 2 = up and down, 1 = neither */
    u8 field_0x25[0x1];              /* 0x25 */
    u8 reload_flag;                  /* 0x26: 1 = he goes on to reload */
    u8 field_0x27[0x1];              /* 0x27 */
    float aim_x;                     /* 0x28: up and down, before it trembles */
    float aim_y;                     /* 0x2C */
    float turn;                      /* 0x30: how far he still has to turn to where the camera looks */
    cObjWep* obj;                    /* 0x34 */
    cObjWep* obj2;                   /* 0x38: the one in the other hand, or its arrow */
    u8 field_0x3c[0x4];              /* 0x3C */
    u8 lock_time;                    /* 0x40: frames until the next enemy can be aimed at */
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
cEm* SearchTargetEm(tagVec*, cEm*, float);
int PlCornerCheck();

void PlWepLockCtrl(cPlayer*, u8);
void PlWepLockRandInit();
void PlWepLockRand(cPlayer*, u8, float&, float&);
void PlWepAutoTrack(cPlayer*, float, u32);
void PlSetLockPitch(cPlayer*);
int GetWepSizeGroup(u8);

#endif
