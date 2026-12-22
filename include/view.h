#ifndef VIEW_H
#define VIEW_H

#include "types.h"
#include "geometry.h"
#include "vec.h"

struct CAMERA;

class VIEW {
public:
    u8 field_0x00[4];                /* 0x00 */
    CAMERA* camera;                  /* 0x04 */
    float aspect;                    /* 0x08 */
    float fovy;                      /* 0x0C: in degrees */
    float zfar;                      /* 0x10 */
    float znear;                     /* 0x14 */
    float last_fovy;                 /* 0x18: of the frame before */
    float last_zfar;                 /* 0x1C */
    u8 field_0x20[0x50];             /* 0x20 */
    tagGEOM_HEXAHEDRON half;         /* 0x70: half as wide and high as the view */
    tagGEOM_HEXAHEDRON half_world;   /* 0x170 */
    tagGEOM_HEXAHEDRON frustum;      /* 0x270: what the camera sees */
    tagGEOM_HEXAHEDRON frustum_world; /* 0x370 */
    u8 field_0x470[0x40];            /* 0x470 */
    tagGEOM_SPHERE sphere;           /* 0x4B0: around the frustum */
    tagGEOM_SPHERE sphere_world;     /* 0x4D0 */

    void gameInit(CAMERA*);
    void roomInit();
    void init();
    void move();
    void setFarPlane(float);
    void initPerspective(float, float, float, float);
    void orientation();
};

extern VIEW View;

#endif
