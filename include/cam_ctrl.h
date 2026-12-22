#ifndef CAM_CTRL_H
#define CAM_CTRL_H

#include "types.h"

struct CAMERA;
class cEm;
class cModel;
struct tagVec;

struct ATTACH_CAMERA {
};

struct CAMERA_POINT {
};

struct _CAMERA_DATA {
};

struct _CAM_B_SPLINE {
};

struct _CUT_INFO {
};

class CameraControl {
public:
    CameraControl();

    int HermiteExport(_CAMERA_DATA*, u8*);
    void Comeback(u32);
    void Disable();
    void AreaCheckOnOff(int);
    int CurrentAreaNo();
    int CurrentCameraNo();
    int LerpDataSearch(s8, s8, s8, s8);
    int calcAddr(u8*);
    void RoomDataRead(u8*);
    void CoreDataRead(u8*);
    void AreaOnOff(s8, s8, s8);
    void SetAreaAttr(s8, s8, u8);
    void UnsetAreaAttr(s8, s8, u8);
    void CutCall(s8);
    void switchCamera(_CUT_INFO*);
    void areaHitCheck();
    void roomInit();
    void Check();
    void Move();
    void CalcAim(_CAMERA_DATA*);
    float getCameraPitch();
    void r0_Wait();
    void r0_Debug();
    void r0_Fix();
    void r0_Pan();
    void r0_Track();
    void r0_RailPan();
    void r0_UpCut();
    void r0_RailBehind();
    void r0_Free();
    void resetCameraAngle();
    float getCameraDirection();
    void startPushObject();
    void endPushObject();
    void StartLookDownEm(cEm*);
    void EndLookDownEm();
    void startScope(tagVec*, tagVec*);
    void endScope();
    void getTrajectory(tagVec*, tagVec*);
    void saveScopeParam();
    void loadScopeParam();
    void SetBinocularRange(float, float, float, float);
    void HoldBinocular(u32, u32, tagVec*, tagVec*);
    void LowerBinocular();
    void GetBinocularIDAddr(u32&, u32&);
    void MotionSet(u32, float, int);
    int IsMotionSet();
    int IsMotionEnd();
    void setMotionBaseMatPtr(float ((*)[3])[3]);
    void clearAttachCamera();
    void registAttachCamera(ATTACH_CAMERA*, cModel*);
    void deleteAttachCamera(ATTACH_CAMERA*, cModel*);
    int getAttachModel(cModel*);
    int getAttachCamera(cModel*);
    void checkAttachCamera();
    void startBattery(float (*)[3], int, bool);
    void endBattery();
};

class CameraInterpolation {
public:
    void set(int, CAMERA_POINT&);
    void move(CAMERA_POINT&);
};

class CameraSmooth {
public:
    void init(CAMERA_POINT&);
    void move(CAMERA_POINT&);
};

int cameraHitCheck(tagVec*, tagVec*, tagVec, tagVec);
void CameraSetCutData(CAMERA*, _CAMERA_DATA*);
void CamCtrlShoulderSetSearchFrame(int);
void CamCtrlShoulderSetAim(tagVec&);
void Parametrize(_CAMERA_DATA*, _CAM_B_SPLINE*);
void searchRail(_CAM_B_SPLINE*, _CAMERA_DATA*, tagVec*, u32);
int cameraDataVersion(char*);

#endif
