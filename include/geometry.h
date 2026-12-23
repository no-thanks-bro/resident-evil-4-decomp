#ifndef GEOMETRY_H
#define GEOMETRY_H

#include "types.h"
#include "gx.h"
#include "vec.h"

struct tagGEOM_CONE_REV {
    Vec pos;    /* 0x00: the tip */
    Vec dir;    /* 0x10 */
    f32 angle;  /* 0x20: between the axis and the side */
    f32 length; /* 0x24 */
    f32 radius; /* 0x28: at the end, computed from the other two */
    u8 field_0x2c[0x24]; /* 0x2C */
    /* size 0x50 */
};

struct tagGEOM_HEXAHEDRON {
    Vec normal[6]; /* 0x00: three sides at corner[0], three at corner[6] */
    Vec corner[8]; /* 0x60 */
    Vec field_0xe0[2]; /* 0xE0 */
};

struct tagGEOM_POINT {
    Vec pos; /* 0x00 */
};

struct tagGEOM_SPHERE {
    Vec pos;    /* 0x00 */
    f32 radius; /* 0x10 */
};

int collision_point_cone_rev_play(tagGEOM_POINT*, tagGEOM_CONE_REV*, float);
int collision_point_cone_rev_play_face(tagGEOM_POINT*, tagGEOM_CONE_REV*, float, Vec*, float);
int collision_sphere_hexahedron(tagGEOM_SPHERE*, tagGEOM_HEXAHEDRON*);
extern _GXColor clr_black;

void bio4_GXSetCopyClear(_GXColor, u32);

extern _GXColor g_sysBgColor;

#endif
