#ifndef CAM_MOTION_H
#define CAM_MOTION_H

#include "types.h"
#include "cam_app.h"
#include "motion.h"

/* A camera that a motion file moves. */
class CameraMotion : public cCamera {
public:
    int is_end;            /* 0x150 */
    MOTION_INFO motion;    /* 0x160 */
    Mtx* base;             /* 0x250: what the motion is relative to, or NULL */
    u8 field_0x254[0x2C];  /* 0x254 */

    CameraMotion(void* data, u16 no, u32 flag, float frame);
    virtual ~CameraMotion();
    virtual void move();
};

#endif
