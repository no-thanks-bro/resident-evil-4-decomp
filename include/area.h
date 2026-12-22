#ifndef AREA_H
#define AREA_H

#include "types.h"

struct tagGEOM_CONE_REV;
struct tagVec;

/* An upright area: four corners. A circle uses only the first one, as its middle. */
struct AREA_SQUARE {
    float y;
    float height;       /* 0x04 */
    float r;            /* 0x08: half the width, or the radius */
    float corner[4][2]; /* 0x0C: x and z */
};

/* A cone that looks into a direction */
struct AREA_CONE {
    float y;
    float height; /* 0x04 */
    float length; /* 0x08 */
    float x;      /* 0x0C */
    float z;      /* 0x10 */
    float ang_x;  /* 0x14 */
    float ang_y;  /* 0x18 */
    float field_0x1c;
    float angle;  /* 0x20: 0 = all around */
    float field_0x24;
    float field_0x28;
};

enum { AREA_TYPE_SQUARE = 1, AREA_TYPE_CIRCLE = 2, AREA_TYPE_CONE = 3 };

struct AREA_HIT_DATA {
    u8 flag;
    u8 type;                         /* 0x01 */
    u16 field_0x02;                  /* 0x02 */
    union {
        AREA_SQUARE square;
        AREA_CONE cone;
    };                               /* 0x04 */
};

int AreaHitCheck(AREA_HIT_DATA*, const tagVec*);
int AreaViewCheck(AREA_HIT_DATA*, tagGEOM_CONE_REV*);
void AreaGetCenterPos(tagVec&, const AREA_HIT_DATA&);
void AreaGetInsidePos(tagVec&, const AREA_HIT_DATA&);
void AreaDataInit(AREA_HIT_DATA*, tagVec*, float, float, u8);

#endif
