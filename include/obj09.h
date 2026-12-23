#ifndef OBJ09_H
#define OBJ09_H

#include "types.h"
#include "vec.h"
#include "obj.h"
#include "esp_array.h"

class cObj;

/* A box that moves like a solid body. */
struct OBJ09_WORK {
    cEffectCore core;     /* 0x00 */
    float mass;           /* 0x0C */
    Vec inertia;          /* 0x10: around each axis */
    u8 field_0x20[0x10];  /* 0x20 */
    Vec old_pos;          /* 0x30 */
    Vec pos;              /* 0x40: of its centre */
    Mtx mat;              /* 0x50: how it is turned */
    Vec momentum;         /* 0x90: starts as speed * mass, moves pos as a speed */
    Vec field_0xa0;       /* 0xA0: ang_speed along the axes of the room */
    Vec size;             /* 0xB0 */
    Vec force;            /* 0xC0: all of this frame */
    Vec torque;           /* 0xD0 */
    Vec ang_speed;        /* 0xE0: along its own axes */
};

/* A box that falls, rolls, swims and is pushed away by the player. */
class cObj09 : public cObj {
public:
    OBJ09_WORK wk; /* 0x3F0 */

    virtual void move();
};

void Obj09HitCheck(cObj*);
float LinerEquation3(float (*)[3], float*, float*);

#endif
