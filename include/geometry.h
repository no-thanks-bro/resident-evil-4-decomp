#ifndef GEOMETRY_H
#define GEOMETRY_H

#include "types.h"
#include "vec.h"

struct _GXColor;
struct tagVec;

struct tagGEOM_CONE_REV {
    Vec field_0x00;                  /* 0x00 ? */
    Vec field_0x10;                  /* 0x10 */
    Vec field_0x20;                  /* 0x20 ? */
    /* size 0x30 or more */
};

struct tagGEOM_HEXAHEDRON {
    Vec field_0x00[6];               /* 0x00 ? */
    Vec field_0x60;                  /* 0x60 ? */
    u8 field_0x70[0x50];             /* 0x70 */
    Vec field_0xc0;                  /* 0xC0 ? */
    /* size 0xD0 or more */
};

struct tagGEOM_POINT {
};

struct tagGEOM_SPHERE {
    Vec field_0x00;                  /* 0x00 ? */
    float field_0x10;                /* 0x10 ? */
    /* size 0x20 or more */
};

int collision_point_cone_rev_play(tagGEOM_POINT*, tagGEOM_CONE_REV*, float);
int collision_point_cone_rev_play_face(tagGEOM_POINT*, tagGEOM_CONE_REV*, float, tagVec*, float);
int collision_sphere_hexahedron(tagGEOM_SPHERE*, tagGEOM_HEXAHEDRON*);
void bio4_GXSetCopyClear(_GXColor, u32);

#endif
