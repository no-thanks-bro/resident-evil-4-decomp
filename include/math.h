#ifndef MATH_H
#define MATH_H

#include "types.h"
#include "angle.h"
#include "vec.h"
#include "ps2mtx.h"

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

#define RAD(deg) ((deg) * (PI / 180.0f))

/* The square of the distance of two points. */
#define SquareDistance(a, b)                                                                           \
    (((a)->x - (b)->x) * ((a)->x - (b)->x) + ((a)->y - (b)->y) * ((a)->y - (b)->y) +                   \
     ((a)->z - (b)->z) * ((a)->z - (b)->z))

/* Takes the scale out of a matrix; x, y, z: work for its axes. */
#define MtxNormalizeXYZ(m, x, y, z)                                                \
    x.x = (m)[0][0];                                                            \
    x.y = (m)[0][1];                                                            \
    x.z = (m)[0][2];                                                            \
    y.x = (m)[1][0];                                                            \
    y.y = (m)[1][1];                                                            \
    y.z = (m)[1][2];                                                            \
    z.x = (m)[2][0];                                                            \
    z.y = (m)[2][1];                                                            \
    z.z = (m)[2][2];                                                            \
    if (x.x == 0.0f && x.y == 0.0f && x.z == 0.0f) {                            \
        x.x = 1.0f;                                                             \
    }                                                                           \
    VECNormalize(&x, &x);                                                       \
    if (y.x == 0.0f && y.y == 0.0f && y.z == 0.0f) {                            \
        y.y = 1.0f;                                                             \
    }                                                                           \
    VECNormalize(&y, &y);                                                       \
    if (z.x == 0.0f && z.y == 0.0f && z.z == 0.0f) {                            \
        z.z = 1.0f;                                                             \
    }                                                                           \
    VECNormalize(&z, &z);                                                       \
    (m)[0][0] = x.x;                                                            \
    (m)[0][1] = x.y;                                                            \
    (m)[0][2] = x.z;                                                            \
    (m)[1][0] = y.x;                                                            \
    (m)[1][1] = y.y;                                                            \
    (m)[1][2] = y.z;                                                            \
    (m)[2][0] = z.x;                                                            \
    (m)[2][1] = z.y;                                                            \
    (m)[2][2] = z.z;

/* The same with vectors of its own. */
#define MtxNormalize(m)              \
{                                    \
    Vec x;                           \
    Vec y;                           \
    Vec z;                           \
    MtxNormalizeXYZ(m, x, y, z)      \
}

/* A vector of length 0 stays one */
#define NORMALIZE(v)                                 \
    if ((v).x == 0.0f && (v).y == 0.0f && (v).z == 0.0f) { \
        (v).x = (v).y = (v).z = 0.0f;                \
    } else {                                         \
        PSVECNormalize(&(v), &(v));                  \
    }

/* A matrix from its axes and the position. */
inline void SetMatrix(Mtx m, const Vec& x, const Vec& y, const Vec& z, const Vec& pos)
{
    m[0][0] = x.x;
    m[0][1] = x.y;
    m[0][2] = x.z;
    m[0][3] = 0.0f;
    m[1][0] = y.x;
    m[1][1] = y.y;
    m[1][2] = y.z;
    m[1][3] = 0.0f;
    m[2][0] = z.x;
    m[2][1] = z.y;
    m[2][2] = z.z;
    m[2][3] = 0.0f;
    m[3][0] = pos.x;
    m[3][1] = pos.y;
    m[3][2] = pos.z;
    m[3][3] = 1.0f;
}

#endif
