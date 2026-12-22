#ifndef SUB_H
#define SUB_H

#include "types.h"
#include "vec.h"

class cEm;

int HitCheckPoint4(Vec*, Vec*);
float GetXZAngle(const Vec*, const Vec*);
float GetXYAngle(const Vec*, const Vec*);
float GetXZAngleLocal(const Vec*, const Vec*, float);
float GetDistance(const Vec*, const Vec*);
float GetDistance(const Vec&, const Vec&);
float GetDistanceXZ(const Vec*, const Vec*);
float Muku(Vec*, Vec*, float, float);
float Muku2(float, float, float);
float Muku3(float, Vec*, float);
int Front_check(cEm*, cEm*, float);
int Front_check(cEm*, Vec*, float);
int Front_check(Vec*, float, Vec*, float);
void AddSpeed(cEm*, const Vec&);
float RootSumSquare3(Vec*);
float GetDistance3(Vec*, Vec*);
void RotVector(const Vec*, const Vec*, Vec*);
void BoxWorldCalc(Vec*, Vec*, Vec*, Vec*);
int GetScreenPos(Vec, Vec*);
void PosToPos(Vec*, Vec*, Vec*, float);
int LineSphereCrossCk(Vec*, Vec*, Vec*, float, Vec*);
int SphereHitCk(Vec*, Vec*, float, float);
void CalcParabolaVector(Vec&, Vec&, Vec&, float);
float CalcStopDist(float, float);
int CalcMovePosDist(Vec*, const Vec*, float);

#endif
