#ifndef SUB_H
#define SUB_H

#include "types.h"

class cEm;
struct tagVec;

int HitCheckPoint4(tagVec*, tagVec*);
float GetXZAngle(const tagVec*, const tagVec*);
float GetXYAngle(const tagVec*, const tagVec*);
float GetXZAngleLocal(const tagVec*, const tagVec*, float);
float GetDistance(const tagVec*, const tagVec*);
float GetDistance(const tagVec&, const tagVec&);
float GetDistanceXZ(const tagVec*, const tagVec*);
float Muku(tagVec*, tagVec*, float, float);
float Muku2(float, float, float);
float Muku3(float, tagVec*, float);
int Front_check(cEm*, cEm*, float);
int Front_check(cEm*, tagVec*, float);
int Front_check(tagVec*, float, tagVec*, float);
void AddSpeed(cEm*, const tagVec&);
float RootSumSquare3(tagVec*);
float GetDistance3(tagVec*, tagVec*);
void RotVector(const tagVec*, const tagVec*, tagVec*);
void BoxWorldCalc(tagVec*, tagVec*, tagVec*, tagVec*);
int GetScreenPos(tagVec, tagVec*);
void PosToPos(tagVec*, tagVec*, tagVec*, float);
int LineSphereCrossCk(tagVec*, tagVec*, tagVec*, float, tagVec*);
int SphereHitCk(tagVec*, tagVec*, float, float);
void CalcParabolaVector(tagVec&, tagVec&, tagVec&, float);
float CalcStopDist(float, float);
int CalcMovePosDist(tagVec*, const tagVec*, float);

#endif
