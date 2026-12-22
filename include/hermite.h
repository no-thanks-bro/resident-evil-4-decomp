#ifndef HERMITE_H
#define HERMITE_H

#include "types.h"

struct _HERMITE_1_POINT {
    s32 field_0x00;                  /* 0x00 ? */
    float field_0x04;                /* 0x04 */
    float field_0x08;                /* 0x08 */
    float field_0x0c;                /* 0x0C */
    /* size 0x10 or more */
};

struct HERMITE_1_PTR {
    _HERMITE_1_POINT field_0x00;     /* 0x00 */
    u8 field_0x10[0x4];              /* 0x10 */
    float field_0x14;                /* 0x14 ? */
    /* size 0x18 or more */
};

int Hermite_1CurveRight(HERMITE_1_PTR*, float);
int Hermite_1CurveCalc(HERMITE_1_PTR*, float, float*);
float Hermite_1CurveCalc(HERMITE_1_PTR*, float);
void Hermite_1(_HERMITE_1_POINT*, _HERMITE_1_POINT*, float, float*);
void Hermite_1_dt(_HERMITE_1_POINT*, _HERMITE_1_POINT*, float, float*);

#endif
