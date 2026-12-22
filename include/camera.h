#ifndef CAMERA_H
#define CAMERA_H

#include "types.h"
#include "vec.h"

struct tagGEOM_HEXAHEDRON;
struct tagVec;

struct CAMERA {
    Mtx field_0x00;       /* 0x00 */
    Mtx view;             /* 0x40 */
    Mtx view_proj;        /* 0x80 */
    Vec up;               /* 0xC0 */
    Vec field_0xd0;       /* 0xD0 */
    Vec field_0xe0;       /* 0xE0 */
    Vec field_0xf0;       /* 0xF0 */
    Vec pos;              /* 0x100 */
    Vec target;           /* 0x110 */
    float roll;           /* 0x120 */
    float fovy;           /* 0x124: in degrees */
    u8 field_0x128[0xC];  /* 0x128 */
    float field_0x134;    /* 0x134 */
    u8 field_0x138[8];    /* 0x138 */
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
tagGEOM_HEXAHEDRON* CameraViewFrustumPtr(CAMERA*);
void CameraGetUpVec(CAMERA*, tagVec*);
void CamPos2ScrnVec(float, float, tagVec&);

#endif
