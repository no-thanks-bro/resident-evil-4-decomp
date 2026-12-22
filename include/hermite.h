#ifndef HERMITE_H
#define HERMITE_H

#include "types.h"

/* A curve of one value, piece by piece between points. */
struct _HERMITE_1_POINT {
    float time;    /* 0x0 */
    float value;   /* 0x4 */
    float out_tan; /* 0x8 */
    float in_tan;  /* 0xC */
};

struct HERMITE_1_PTR {
    int num;
    _HERMITE_1_POINT point[1]; /* 0x4 */
};

int Hermite_1CurveRight(HERMITE_1_PTR*, float);
int Hermite_1CurveCalc(HERMITE_1_PTR*, float, float*);
float Hermite_1CurveCalc(HERMITE_1_PTR*, float);
void Hermite_1(_HERMITE_1_POINT*, _HERMITE_1_POINT*, float, float*);
void Hermite_1_dt(_HERMITE_1_POINT*, _HERMITE_1_POINT*, float, float*);

#endif
