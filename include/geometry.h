#ifndef GEOMETRY_H
#define GEOMETRY_H

#include "types.h"

struct _GXColor;
struct tagVec;

struct tagGEOM_CONE_REV {
};

struct tagGEOM_HEXAHEDRON {
};

struct tagGEOM_POINT {
};

struct tagGEOM_SPHERE {
};

int collision_point_cone_rev_play(tagGEOM_POINT*, tagGEOM_CONE_REV*, float);
int collision_point_cone_rev_play_face(tagGEOM_POINT*, tagGEOM_CONE_REV*, float, tagVec*, float);
int collision_sphere_hexahedron(tagGEOM_SPHERE*, tagGEOM_HEXAHEDRON*);
void bio4_GXSetCopyClear(_GXColor, u32);

#endif
