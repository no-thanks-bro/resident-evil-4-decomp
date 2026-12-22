#ifndef CAM_QFPS_H
#define CAM_QFPS_H

#include "types.h"

struct CAMERA_POINT;
struct _CAMERA_DATA;
struct _CUT_INFO;
struct tagVec;

struct QFPS_OFFSET {
};

class CameraQuasiFPS {
public:
    void LRinfo(void*);
    int LRcheck();
    void calcDepressionRatio();
    void setPlayerLocation(float (*)[3], tagVec*);
    void calcBaseMatrix(float (*)[3]);
    int checkFBLR();
    void setBlendCount(int);
    void setFloorRatio(float);
    void checkCameraType();
    void calcOffset(QFPS_OFFSET*);
    void hitCheck(float (*)[3], QFPS_OFFSET*, CAMERA_POINT*);
    void setBlendData(QFPS_OFFSET ((*)[1])[2], QFPS_OFFSET ((*)[1])[2]);
    void setAreaData(_CAMERA_DATA*);
    void offsetCorrection();
    void bindDefaultCamera();
    void bindAreaCamera(_CUT_INFO*);
    void init();
    void move();
};

#endif
