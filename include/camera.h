#ifndef CAMERA_H
#define CAMERA_H

#include "types.h"

struct tagVec;

struct CAMERA {
};

void CameraSetOrientationUp(CAMERA*);
void CameraSetOrientationRoll(CAMERA*);
void CameraSetOrientationZeroRoll(CAMERA*);
float CameraGetRoll(CAMERA*);
void CameraRotAxisPosRad(CAMERA*, tagVec*, tagVec*, float);
void CameraTargetRot(CAMERA*, u8, float);
void CameraCamposRot(CAMERA*, u8, float);
void CameraCamposDistance(CAMERA*, float);
void CameraSetWithRoll(CAMERA*, tagVec*, tagVec*, float, float);
void CameraSetProjection(u32);
void CameraCurrentProjection();
void CameraGameInit();
void CameraRoomInit();
void CameraMove();
int CameraViewFrustumPtr(CAMERA*);
void CameraGetUpVec(CAMERA*, tagVec*);
void CamPos2ScrnVec(float, float, tagVec&);

#endif
