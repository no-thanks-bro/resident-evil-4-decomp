#ifndef MOTION_H
#define MOTION_H

#include "types.h"

struct CAMERA;
class cModel;
struct tagVec;

struct MOTION_INFO {
};

struct _HERMITE_SET {
};

int PartsWorldPosCalc(cModel*);
void MotionBlendOff(cModel*);
void MotionPause(cModel*);
void MotionPlay(cModel*);
void MotionClear(cModel*, u32);
void MotionSetCore(cModel*, MOTION_INFO*, void*, void*, u8, u16, u16);
int MotionMove(cModel*, CAMERA*);
int MotionMoveSub(cModel*, MOTION_INFO*);
void MotionMoveCore(cModel*, MOTION_INFO*, CAMERA*);
void MotionHokan(cModel*, MOTION_INFO*);
void MotionGetSpeed(cModel*, MOTION_INFO*, u8, tagVec*, tagVec*);
void MotionAddSpeed(cModel*, MOTION_INFO*, tagVec*, tagVec*);
int MotionSequenceCtrl(MOTION_INFO*);
int FcvGetMaxFrame(void*);
float MotionGetMaxFrame(MOTION_INFO*);
float MotionGetCurrentFrame(MOTION_INFO*);
int MotionCheckCrossFrame(MOTION_INFO*, float);
int MotionGetState(cModel*);
int HermiteInterpolation(_HERMITE_SET*, float*, u16*, bool);
int Fcc_next_axis_addr(u8, u16);

#endif
