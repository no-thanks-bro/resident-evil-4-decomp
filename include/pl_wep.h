#ifndef PL_WEP_H
#define PL_WEP_H

#include "types.h"

class cEm;
class cPlayer;
struct tagVec;

class cPlWep {
public:
    cPlWep();

    float getAngle();
    float getPitch();
    void move();
    void setTrans(bool, u32);
    int lockInit();
    void lockMove();
    int lockNext();
};

int PlWepHitCheck(cPlayer*, tagVec*, u16, u32);
int PlWepHitCheck2(cPlayer*, tagVec*, tagVec*, u16, u32, float);
int PlWepHitCheck3(tagVec*, u16, float, u32);
float rangeDist(const tagVec*, const cEm*, float);
int SearchLockEm(tagVec*, cEm*);
int SearchTargetEm(tagVec*, cEm*, float);
int PlCornerCheck();
void PlWepLockCtrl(cPlayer*, u8);
void PlWepLockRandInit();
void PlWepLockRand(cPlayer*, u8, float&, float&);
void PlWepAutoTrack(cPlayer*, float, u32);
void PlSetLockPitch(cPlayer*);
int GetWepSizeGroup(u8);

#endif
