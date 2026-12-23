#ifndef CAMERA_H
#define CAMERA_H

#include "types.h"
#include "vec.h"

struct tagGEOM_HEXAHEDRON;
struct tagVec;

/* Where a camera is and where it looks */
struct CAMERA_POINT {
    Vec pos;                         /* 0x00 */
    Vec target;                      /* 0x10 */
    float roll;                      /* 0x20 */
    float fovy;                      /* 0x24 */
    /* size 0x30 */
};

struct CAMERA {
    Mtx mtx;              /* 0x00: from the camera to the world */
    Mtx view;             /* 0x40 */
    Mtx proj;             /* 0x80 */
    Vec up;               /* 0xC0: the y axis */
    Vec back;             /* 0xD0: the z axis, from the target to the camera */
    Vec right;            /* 0xE0: the x axis */
    Vec field_0xf0;       /* 0xF0 */
    union {
        CAMERA_POINT point;   /* 0x100 */
        struct {
            Vec pos;          /* 0x100 */
            Vec target;       /* 0x110 */
            float roll;       /* 0x120 */
            float fovy;       /* 0x124: in degrees */
        };
    };
    u8 field_0x130[4];    /* 0x130 */
    float distance;       /* 0x134: between pos and target */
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
