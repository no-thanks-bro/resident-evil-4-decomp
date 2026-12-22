#ifndef CAM_MOTION_H
#define CAM_MOTION_H

#include "types.h"
#include "cam_app.h"

class CameraMotion : public cCamera {
public:
    CameraMotion(void*, u16, u32, float);
    virtual ~CameraMotion();
    virtual void move();
};

#endif
