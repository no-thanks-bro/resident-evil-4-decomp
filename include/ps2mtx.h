#ifndef PS2MTX_H
#define PS2MTX_H

#include "types.h"
#include "vec.h"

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
void PSMTXMultVec(const Mtx m, const tagVec* src, tagVec* dst);
u32 PSMTXInverse(const Mtx src, Mtx inv);
void PSMTXTranspose(const Mtx src, Mtx xPose);
void PSMTXMultVecSR(const Mtx m, const tagVec* src, tagVec* dst);
void PSVECNormalize(const tagVec* src, tagVec* unit);
void PSMTXRotAxisRad(Mtx m, const tagVec* axis, float rad);
void PSMTXTransApply(const Mtx src, Mtx dst, float x, float y, float z);
void PSMTXQuat();
void C_MTXLookAt(Mtx m, const tagVec* camPos, const tagVec* camUp, const tagVec* target);
void C_MTXPerspective(Mtx m, float fovY, float aspect, float n, float f);
void C_MTXOrtho(Mtx m, float t, float b, float l, float r, float n, float f);
void C_VECReflect(const tagVec* src, const tagVec* normal, tagVec* dst);
void C_QUATMtx();
void C_QUATSlerp();
void PSMTX44MultVec(const Mtx m, const tagVec* src, tagVec* dst);
}

#endif
