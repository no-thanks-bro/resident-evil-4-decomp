#ifndef AREA_H
#define AREA_H

#include "types.h"

struct tagGEOM_CONE_REV;
struct tagVec;

struct AREA_HIT_DATA {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 */
    u16 field_0x02;                  /* 0x02 ? */
    float field_0x04;                /* 0x04 */
    float field_0x08;                /* 0x08 */
    float field_0x0c;                /* 0x0C */
    float field_0x10;                /* 0x10 */
    float field_0x14;                /* 0x14 */
    float field_0x18;                /* 0x18 */
    float field_0x1c;                /* 0x1C */
    float field_0x20;                /* 0x20 */
    float field_0x24;                /* 0x24 */
    float field_0x28;                /* 0x28 */
    float field_0x2c;                /* 0x2C */
    /* size 0x30 or more */
};

int AreaHitCheck(AREA_HIT_DATA*, const tagVec*);
int AreaViewCheck(AREA_HIT_DATA*, tagGEOM_CONE_REV*);
void AreaGetCenterPos(tagVec&, const AREA_HIT_DATA&);
void AreaGetInsidePos(tagVec&, const AREA_HIT_DATA&);
void AreaDataInit(AREA_HIT_DATA*, tagVec*, float, float, u8);

#endif
