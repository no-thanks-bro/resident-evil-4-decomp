#ifndef CAM_CTRL_H
#define CAM_CTRL_H

#include "types.h"
#include "vec.h"
#include "camera.h"
#include "cam_qfps.h"
#include "cam_motion.h"

class cCamera;
struct _CUT_INFO;
struct _CAMERA_DATA;
struct ATTACH_CAMERA;
struct CAMERA;
class cEm;
class cModel;
struct tagVec;

struct ATTACH_CAMERA {
    s32 field_0x00;                  /* 0x00 */
    u8 field_0x04[0xc];              /* 0x04 */
    float field_0x10;                /* 0x10 ? */
    float field_0x14[3];             /* 0x14 ? */
    u8 field_0x20[3][0x10];          /* 0x20 ?: float first in each */
    float field_0x50;                /* 0x50 */
    u8 field_0x54[0xc];              /* 0x54 */
    float field_0x60;                /* 0x60 */
    u8 field_0x64[0xc];              /* 0x64 */
    float field_0x70;                /* 0x70 */
    float field_0x74;                /* 0x74 */
    u8 field_0x78[0x8];              /* 0x78 */
    float field_0x80;                /* 0x80 */
    float field_0x84;                /* 0x84 ? */
    u8 field_0x88[0x8];              /* 0x88 */
    float field_0x90;                /* 0x90 */
    float field_0x94;                /* 0x94 ? */
    u8 field_0x98[0x8];              /* 0x98 */
    u16 field_0xa0;                  /* 0xA0 */
    u8 field_0xa2[0x4];              /* 0xA2 */
    u16 field_0xa6;                  /* 0xA6 */
    u8 field_0xa8[0x4];              /* 0xA8 */
    u16 field_0xac;                  /* 0xAC */
    u8 field_0xae[0x4];              /* 0xAE */
    u16 field_0xb2;                  /* 0xB2 */
    u8 field_0xb4[0x4];              /* 0xB4 */
    u16 field_0xb8;                  /* 0xB8 */
    u8 field_0xba[0x4];              /* 0xBA */
    u8 field_0xbe;                   /* 0xBE */
    u8 field_0xbf;                   /* 0xBF */
    u8 field_0xc0;                   /* 0xC0 */
    u8 field_0xc1;                   /* 0xC1 */
    u8 field_0xc2;                   /* 0xC2 */
    u8 field_0xc3;                   /* 0xC3 */
    u8 field_0xc4;                   /* 0xC4 */
    u8 field_0xc5[0x3];              /* 0xC5 */
    /* size 0xC8 or more */
};

struct CAMERA_POINT {
    Vec field_0x00;                  /* 0x00 */
    Vec field_0x10;                  /* 0x10 */
    float field_0x20;                /* 0x20 */
    float field_0x24;                /* 0x24 */
    /* size 0x30 or more */
};

struct _CAMERA_DATA {
    u8 field_0x00[0x1];              /* 0x00 */
    u8 field_0x01;                   /* 0x01 ? */
    s8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03;                   /* 0x03 */
    float field_0x04;                /* 0x04 */
    float field_0x08;                /* 0x08 */
    float field_0x0c;                /* 0x0C */
    s32 field_0x10;                  /* 0x10 ? */
    float field_0x14;                /* 0x14 */
    float field_0x18;                /* 0x18 ? */
    float field_0x1c;                /* 0x1C ? */
    s32 field_0x20;                  /* 0x20 ? */
    void* field_0x24;                /* 0x24 */
    void* field_0x28;                /* 0x28 */
    void* field_0x2c;                /* 0x2C */
    void* field_0x30;                /* 0x30 */
    /* size 0x34 or more */
};

struct _CAM_B_SPLINE {
    s32 field_0x00;                  /* 0x00 */
    float field_0x04;                /* 0x04 */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C */
    float field_0x10;                /* 0x10 */
    u8 field_0x14[0x64];             /* 0x14 */
    float field_0x78;                /* 0x78 */
    u8 field_0x7c[0x64];             /* 0x7C */
    float field_0xe0;                /* 0xE0 */
    u8 field_0xe4[0x64];             /* 0xE4 */
    float field_0x148;               /* 0x148 */
    u8 field_0x14c[0x64];            /* 0x14C */
    float field_0x1b0;               /* 0x1B0 */
    u8 field_0x1b4[0x64];            /* 0x1B4 */
    float field_0x218;               /* 0x218 */
    u8 field_0x21c[0x64];            /* 0x21C */
    float field_0x280;               /* 0x280 */
    u8 field_0x284[0x64];            /* 0x284 */
    float field_0x2e8;               /* 0x2E8 */
    u8 field_0x2ec[0x64];            /* 0x2EC */
    float field_0x350;               /* 0x350 */
    /* size 0x354 or more */
};

struct _CUT_INFO {
    u8 field_0x00[0x8];              /* 0x00 */
    void* field_0x08;                /* 0x08 */
    _CAMERA_DATA* field_0x0c;        /* 0x0C */
    /* size 0x10 or more */
};

class CameraInterpolation {
public:
    Vec field_0x00;                  /* 0x00 */
    Vec field_0x10;                  /* 0x10 */
    float field_0x20;                /* 0x20 */
    float field_0x24;                /* 0x24 ? */
    u8 field_0x28[0x8];              /* 0x28 */
    u32 field_0x30;                  /* 0x30 */
    /* size 0x40 or more */

    void set(int, CAMERA_POINT&);
    void move(CAMERA_POINT&);
};

class CameraControl {
public:
    u8 field_0x00[0x2];              /* 0x00 */
    u8 field_0x02;                   /* 0x02 */
    u8 field_0x03[0x1];              /* 0x03 */
    ATTACH_CAMERA* field_0x04;       /* 0x04 */
    u8 field_0x08[0x8];              /* 0x08 */
    cModel* field_0x10;              /* 0x10 ? */
    u8 field_0x14[0x8];              /* 0x14 */
    cModel* field_0x1c;              /* 0x1C ? */
    float field_0x20;                /* 0x20 */
    float field_0x24;                /* 0x24 */
    u8 field_0x28;                   /* 0x28 */
    u8 field_0x29[0x3];              /* 0x29 */
    s32 field_0x2c;                  /* 0x2C */
    u32 field_0x30;                  /* 0x30 */
    u8 field_0x34;                   /* 0x34 */
    u8 field_0x35;                   /* 0x35 */
    u8 field_0x36;                   /* 0x36 */
    u8 field_0x37;                   /* 0x37 */
    u8 field_0x38[0x8];              /* 0x38 */
    CAMERA_POINT field_0x40;         /* 0x40 ? */
    u8 field_0x70[0x4];              /* 0x70 */
    void* field_0x74;                /* 0x74 */
    u8 field_0x78[0x8];              /* 0x78 */
    CAMERA field_0x80;               /* 0x80 */
    u8 field_0x1c0[0x140];           /* 0x1C0 */
    CAMERA* field_0x300;             /* 0x300 */
    u8 field_0x304[0xc];             /* 0x304 */
    CameraInterpolation field_0x310; /* 0x310 */
    CameraQuasiFPS field_0x350;      /* 0x350 */
    CameraMotion field_0x5f0;        /* 0x5F0 ? */
    cCamera* field_0x870;            /* 0x870 ? */
    s8 field_0x874;                  /* 0x874 */
    s8 field_0x875;                  /* 0x875 */
    s8 field_0x876;                  /* 0x876 */
    u8 field_0x877;                  /* 0x877 ? */
    _CUT_INFO* field_0x878;          /* 0x878 */
    s32 field_0x87c;                 /* 0x87C ? */
    Vec field_0x880;                 /* 0x880 */
    u8 field_0x890[0x30];            /* 0x890 */
    float field_0x8c0;               /* 0x8C0 */
    float field_0x8c4;               /* 0x8C4 ? */
    float field_0x8c8;               /* 0x8C8 */
    float field_0x8cc;               /* 0x8CC */
    float field_0x8d0;               /* 0x8D0 */
    s32 field_0x8d4;                 /* 0x8D4 */
    float field_0x8d8;               /* 0x8D8 */
    float field_0x8dc;               /* 0x8DC */
    Vec field_0x8e0;                 /* 0x8E0 */
    Vec field_0x8f0;                 /* 0x8F0 */
    u8 field_0x900[0x10];            /* 0x900 */
    /* size 0x910 or more */

    CameraControl();

    int HermiteExport(_CAMERA_DATA*, u8*);
    void SetExtraCamera(CAMERA* cam) { field_0x300 = cam; }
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
    void setMotionBaseMatPtr(float ((*)[4])[4]);
    void clearAttachCamera();
    void registAttachCamera(ATTACH_CAMERA*, cModel*);
    void deleteAttachCamera(ATTACH_CAMERA*, cModel*);
    cModel* getAttachModel(cModel*);
    ATTACH_CAMERA* getAttachCamera(cModel*);
    void checkAttachCamera();
    void startBattery(float (*)[4], int, bool);
    void endBattery();
};

class CameraSmooth {
public:
    u8 field_0x00[0x140];            /* 0x00 */
    s32 field_0x140;                 /* 0x140 */
    float field_0x144;               /* 0x144 */
    u8 field_0x148[0x8];             /* 0x148 */
    Vec field_0x150;                 /* 0x150 */
    Vec field_0x160;                 /* 0x160 */
    float field_0x170;               /* 0x170 */
    float field_0x174;               /* 0x174 ? */
    u8 field_0x178[0x18];            /* 0x178 */
    s32 field_0x190;                 /* 0x190 */
    u8 field_0x194[0xc];             /* 0x194 */
    Vec field_0x1a0;                 /* 0x1A0 ? */
    Vec field_0x1b0;                 /* 0x1B0 ? */
    Vec field_0x1c0;                 /* 0x1C0 ? */
    /* size 0x1D0 or more */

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

extern CameraControl CamCtrl;

#endif
