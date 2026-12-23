#ifndef OBJ02_H
#define OBJ02_H

#include "types.h"
#include "obj.h"

/* Swings around a base angle: angle = base + width * sin(phase + speed * time) */
struct OBJ_SWING {
    float phase_z; /* 0x00 */
    float width_z; /* 0x04 */
    float speed_z; /* 0x08 */
    float time;    /* 0x0C */
    float phase_x; /* 0x10 */
    float width_x; /* 0x14 */
    float speed_x; /* 0x18 */
    float phase_y; /* 0x1C */
    float width_y; /* 0x20 */
    float speed_y; /* 0x24 */
    float base_x;  /* 0x28 */
    float base_y;  /* 0x2C */
    float base_z;  /* 0x30 */
};

/* The work as the file of the room gives it */
struct OBJ_SCR_WORK {
    u32 field_0x00[0x1D];
    _GXColor color; /* 0x74 */
};

class cObjScr : public cObj {
public:
    union {
        struct {
            Vec speed;       /* 0x3F0 */
            u8 flag;         /* 0x400: 0x1 = turns the first part, not the model */
        } rotate;
        OBJ_SWING swing;     /* 0x3F0 */
        OBJ_SCR_WORK work;   /* 0x3F0 */
    };
    u8 field_0x470[0x78];    /* 0x470 */
    u8 flag;                 /* 0x4E8: 0x1, 0x4 = the next object belongs to the same group */
    void (*callback)(cObjScr*); /* 0x4EC */

    cObjScr();
    virtual void move();

    void moveRotate();
    void moveSwingRot();
    void SetCallBack(void (*)(cObjScr*));
};

#endif
