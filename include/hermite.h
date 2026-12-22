#ifndef HERMITE_H
#define HERMITE_H

#include "types.h"

struct HERMITE_1_PTR {
};

struct _HERMITE_1_POINT {
};

int Hermite_1CurveRight(HERMITE_1_PTR*, float);
int Hermite_1CurveCalc(HERMITE_1_PTR*, float, float*);
float Hermite_1CurveCalc(HERMITE_1_PTR*, float);
void Hermite_1(_HERMITE_1_POINT*, _HERMITE_1_POINT*, float, float*);
void Hermite_1_dt(_HERMITE_1_POINT*, _HERMITE_1_POINT*, float, float*);

#endif
