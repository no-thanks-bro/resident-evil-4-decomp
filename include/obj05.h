#ifndef OBJ05_H
#define OBJ05_H

#include "types.h"
#include "esp_array.h"
#include "gx.h"
#include "obj.h"
#include "vec.h"

/* Like the members of cEsp. */
struct OBJ05_WORK {
    cEffectCore core;     /* 0x00 */
    Vec ang_speed;        /* 0x10 */
    float width;          /* 0x20 */
    float height;         /* 0x24 */
    float scale;          /* 0x28 */
    float scale_speed;    /* 0x2C */
    float scale_rate;     /* 0x30 */
    _GXColor start_color; /* 0x34 */
    float r;              /* 0x38: 0 to 255 */
    float g;              /* 0x3C */
    float b;              /* 0x40 */
    float a;              /* 0x44 */
    float r_rate;         /* 0x48 */
    float g_rate;         /* 0x4C */
    float b_rate;         /* 0x50 */
    float a_rate;         /* 0x54 */
    u16 fade_in_time;     /* 0x58 */
    u16 keep_time;        /* 0x5A */
    u16 field_0x5c;       /* 0x5C */
    u16 scale_start;      /* 0x5E */
    u16 life;             /* 0x60: 0 = no end */
    u16 time;             /* 0x62 */
    u32 flag;             /* 0x64: 0x1 = hits the floor, 0x2 = hits walls too, 0x8 = the parts come to lie flat */
    u8 field_0x68[8];     /* 0x68 */
    Vec center;           /* 0x70: of the blast */
    u8 power;             /* 0x80: how fast the parts fly off */
    u8 spread;            /* 0x81: how fast the blast reaches them; 0xFF = at once */
    u8 random;            /* 0x82 */
    u8 rot;               /* 0x83: how fast they turn */
    float gravity;        /* 0x84 */
    float speed_rate;     /* 0x88 */
    u32 floor_height;     /* 0x8C: over the floor */
    float friction;       /* 0x90 */
    float bounce;         /* 0x94 */
    u8 field_0x98[8];     /* 0x98 */
    u32 seed;             /* 0xA0 */
};

/* A model as an effect that breaks into its parts. */
class cObj05 : public cObj {
public:
    OBJ05_WORK wk; /* 0x3F0 */

    virtual void move();
};

void Efm05RotMatrix(cObj*, float ((*)[4])[4]);

#endif
