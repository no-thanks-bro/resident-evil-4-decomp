#ifndef MATH_H
#define MATH_H

#include "types.h"

struct tagVec;

void SetOrientationZX(tagVec*, tagVec*, float (*)[4]);
void SetOrientationZY(tagVec*, tagVec*, float (*)[4]);
void Matrix2AxisAngle(float (*)[4], tagVec&);
void VecRadLimit(float*);
float VecAngle(const tagVec&, const tagVec&);
float VecElevation(const tagVec&);
void MtxRotAxisPosRad(float (*)[4], const tagVec&, const tagVec&, float);
void VecLinearCombination(const tagVec&, float, const tagVec&, float, tagVec&);
void VecInternalDivisionAngle(const tagVec&, float, const tagVec&, float, tagVec&);
void VecLinearDecomposition(const tagVec&, const tagVec&, const tagVec&, float*, float*);
void ScaleMatrix(float (*)[4], const tagVec&);
void RotMatrix(float (*)[4], const tagVec&);
void low_RotMatrix(float (*)[4], const tagVec&);
void RotMatrixZXY(float (*)[4], const tagVec&);
float hermite(float*, float*, float);
int de_Boor_Cox(int, float*, float, int, float*);
float MtxNNLUDecomposition(int, float*, int*);
float MtxNNInverse(int, float*, float*);
void MtxNNMultVecSR(int, int, float*, float*, float*);
float SQRTF(float);
float SINF(float);
float COSF(float);

#endif
