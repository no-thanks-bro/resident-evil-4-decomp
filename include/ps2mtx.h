#ifndef PS2MTX_H
#define PS2MTX_H

#include "types.h"

float Vu0Sinf(float);
float Vu0Cosf(float);
float Vu0Tanf(float);
float Vu0Atan2f(float, float);

extern "C" {
void PSMTXTrans();
void PSMTXScale();
void PSMTXCopy();
void PSMTXConcat();
void PSMTXRotRad();
void PSMTXMultVec();
void PSMTXInverse();
void PSMTXTranspose();
void PSMTXMultVecSR();
void PSVECNormalize();
void PSMTXRotAxisRad();
void PSMTXTransApply();
void PSMTXQuat();
void C_MTXLookAt();
void C_MTXPerspective();
void C_MTXOrtho();
void C_VECReflect();
void C_QUATMtx();
void C_QUATSlerp();
void PSMTX44MultVec();
}

#endif
