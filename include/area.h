#ifndef AREA_H
#define AREA_H

#include "types.h"

struct tagGEOM_CONE_REV;
struct tagVec;

struct AREA_HIT_DATA {
};

int AreaHitCheck(AREA_HIT_DATA*, const tagVec*);
int AreaViewCheck(AREA_HIT_DATA*, tagGEOM_CONE_REV*);
void AreaGetCenterPos(tagVec&, const AREA_HIT_DATA&);
void AreaGetInsidePos(tagVec&, const AREA_HIT_DATA&);
void AreaDataInit(AREA_HIT_DATA*, tagVec*, float, float, u8);

#endif
