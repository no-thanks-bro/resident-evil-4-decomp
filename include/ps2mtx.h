#ifndef PS2MTX_H
#define PS2MTX_H

#include "types.h"
#include "vec.h"

struct Quaternion {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

float Vu0Sinf(float);
float Vu0Cosf(float);
float Vu0Tanf(float);
float Vu0Atan2f(float, float);

extern "C" {
void PSMTXTrans(Mtx m, float x, float y, float z);
void PSMTXScale(Mtx m, float x, float y, float z);
void PSMTXCopy(const Mtx src, Mtx dst);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void PSMTXRotRad(Mtx m, char axis, float rad);
void PSMTXMultVec(const Mtx m, const Vec* src, Vec* dst);
u32 PSMTXInverse(const Mtx src, Mtx inv);
void PSMTXTranspose(const Mtx src, Mtx xPose);
void PSMTXMultVecSR(const Mtx m, const Vec* src, Vec* dst);
void PSVECNormalize(const Vec* src, Vec* unit);
void PSMTXRotAxisRad(Mtx m, const Vec* axis, float rad);
void PSMTXTransApply(const Mtx src, Mtx dst, float x, float y, float z);
void PSMTXQuat(Mtx m, const Quaternion* q);
void C_MTXLookAt(Mtx m, const Vec* camPos, const Vec* camUp, const Vec* target);
void C_MTXPerspective(Mtx m, float fovY, float aspect, float n, float f);
void C_MTXOrtho(Mtx m, float t, float b, float l, float r, float n, float f);
void C_VECReflect(const Vec* src, const Vec* normal, Vec* dst);
void C_QUATMtx(Quaternion* r, const Mtx m);
void C_QUATSlerp(const Quaternion* p, const Quaternion* q, Quaternion* r, float t);
void PSMTX44MultVec(const Mtx m, const Vec* src, Vec* dst);
}

/* Zero for a vector without a length. */
#define VECNormalize(src, unit)                                                 \
    if ((src)->x == 0.0f && (src)->y == 0.0f && (src)->z == 0.0f) {             \
        (unit)->x = (unit)->y = (unit)->z = 0.0f;                               \
    } else {                                                                    \
        PSVECNormalize(src, unit);                                              \
    }

/* The direction of a vector on the ground. */
inline float GetDirY(tagVec* v)
{
    float ret = 0.0f;
    if (v->x == ret && v->z == ret) {
        return ret;
    }
    return Vu0Atan2f(v->x, v->z);
}

#endif
