#ifndef ROUTE_H
#define ROUTE_H

#include "types.h"

class cEm;
struct tagVec;

void RouteCk();
int RouteCkTiming(cEm*);
int RouteCkToEm(cEm*, cEm*, tagVec*, u32);
void RouteCkEscEm(cEm*, cEm*, tagVec*);
int RouteCkToPos(cEm*, tagVec*, tagVec*, u32, float*);
int RouteCkPosToPos(tagVec*, tagVec*, tagVec*);
int RouteCkConnectPosCk(tagVec*, tagVec*);
float RouteCkPosToPosDis(tagVec*, tagVec*);
void RouteCkGetPoint(int, tagVec*);
int RouteCkGetPointNumber();
float RouteCkGetDist(int, int);
int RouteCkGetNearPoint(tagVec*);

#endif
