#ifndef OBJ04_H
#define OBJ04_H

#include "types.h"
#include "esp_array.h"
#include "gx.h"
#include "obj.h"
#include "vec.h"

/* Like the members of cEsp. */
struct OBJ04_WORK {
    cEffectCore core;     /* 0x00 */
    float speed_rate;     /* 0x0C */
    Vec accel;            /* 0x10 */
    Vec ang_speed;        /* 0x20 */
    float width;          /* 0x30 */
    float height;         /* 0x34 */
    float scale;          /* 0x38 */
    float scale_speed;    /* 0x3C */
    float scale_rate;     /* 0x40 */
    _GXColor start_color; /* 0x44 */
    float r;              /* 0x48: 0 to 255 */
    float g;              /* 0x4C */
    float b;              /* 0x50 */
    float a;              /* 0x54 */
    float r_rate;         /* 0x58 */
    float g_rate;         /* 0x5C */
    float b_rate;         /* 0x60 */
    float a_rate;         /* 0x64 */
    u16 fade_in_time;     /* 0x68 */
    u16 keep_time;        /* 0x6A */
    u16 move_start;       /* 0x6C */
    u16 scale_start;      /* 0x6E */
    u16 life;             /* 0x70: 0 = no end */
    u16 time;             /* 0x72 */
    cModel* model;        /* 0x74 */
    u32 model_no;         /* 0x78: field_0x114 of the model */
    cCoord* parent;       /* 0x7C: a part of the model, or pEffParentWorld */
    u8 parent_time;       /* 0x80: when it leaves the parent; 0xFF = never */
    u8 parts_no;          /* 0x81 */
    u8 stop;              /* 0x82: 1 = lies still */
    u8 motion_no;         /* 0x83 */
    u32 flag;             /* 0x84: 0x1 = hits the floor, 0x2 = hits walls too, 0x8 = has a motion */
    float floor_height;   /* 0x88: over the floor */
    u8 field_0x8c[4];     /* 0x8C */
    Vec rate;             /* 0x90: what is left of the speed: x = along the ground, y = upwards */
};

/* A model as an effect. */
class cObj04 : public cObj {
public:
    OBJ04_WORK wk; /* 0x3F0 */

    virtual void move();
};

void Efm04RotMatrix(cObj*, float ((*)[4])[4]);

#endif
