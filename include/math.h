#ifndef MATH_H
#define MATH_H

#include "types.h"
#include "vec.h"

#define PI 3.1415926535f

void SetOrientationZX(Vec*, Vec*, Mtx);
void SetOrientationZY(Vec*, Vec*, Mtx);
void Matrix2AxisAngle(Mtx, Vec&);
void VecRadLimit(float*);
float VecAngle(const Vec&, const Vec&);
float VecElevation(const Vec&);
void MtxRotAxisPosRad(Mtx, const Vec&, const Vec&, float);
void VecLinearCombination(const Vec&, float, const Vec&, float, Vec&);
void VecInternalDivisionAngle(const Vec&, float, const Vec&, float, Vec&);
void VecLinearDecomposition(const Vec&, const Vec&, const Vec&, float*, float*);
void ScaleMatrix(Mtx, const Vec&);
void RotMatrix(Mtx, const Vec&);
void low_RotMatrix(Mtx, const Vec&);
void RotMatrixZXY(Mtx, const Vec&);
float hermite(float*, float*, float);
int de_Boor_Cox(int, float*, float, int, float*);
float MtxNNLUDecomposition(int, float*, int*);
float MtxNNInverse(int, float*, float*);
void MtxNNMultVecSR(int, int, float*, float*, float*);
float SQRTF(float);
float SINF(float);
float COSF(float);

#endif
