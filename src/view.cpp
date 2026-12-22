#include "view.h"
#include "camera.h"
#include "global.h"
#include "main.h"
#include "ps2mtx.h"
#include "vu0math.h"

static const float ASPECT = 4.0f / 3.0f;

VIEW View;

void VIEW::gameInit(CAMERA* cam)
{
    camera = cam;
    roomInit();
}

void VIEW::roomInit()
{
    init();
}

void VIEW::init()
{
    initPerspective(camera->fovy, ASPECT, ZNEAR, ZFAR);
    orientation();
    last_fovy = camera->fovy;
    last_zfar = zfar;
}

void VIEW::move()
{
    if (last_fovy != camera->fovy || last_zfar != zfar) {
        initPerspective(camera->fovy, ASPECT, ZNEAR, zfar);
    }
    orientation();
    last_fovy = camera->fovy;
    last_zfar = zfar;
}

void VIEW::setFarPlane(float z)
{
    zfar = z;
}

/* The normal of a side of the box from three of its corners; p and q are for the two edges. */
#define FACE_NORMAL(box, no, c, c1, c2)                                         \
    PSVECSubtract(&(box)->corner[c1], &(box)->corner[c], &p);                   \
    PSVECSubtract(&(box)->corner[c2], &(box)->corner[c], &q);                   \
    PSVECCrossProduct(&p, &q, &(box)->normal[no]);                              \
    VECNormalize(&(box)->normal[no], &(box)->normal[no])

/* The sphere through the corners 0, 4, 5 and 6. */
static inline void calcSphere(tagGEOM_HEXAHEDRON* box, tagGEOM_SPHERE* sphere)
{
    Vec p[4];

    p[0].x = box->corner[0].x;
    p[0].y = box->corner[0].y;
    p[0].z = box->corner[0].z;
    p[1].x = box->corner[4].x;
    p[1].y = box->corner[4].y;
    p[1].z = box->corner[4].z;
    p[2].x = box->corner[5].x;
    p[2].y = box->corner[5].y;
    p[2].z = box->corner[5].z;
    p[3].x = box->corner[6].x;
    p[3].y = box->corner[6].y;
    p[3].z = box->corner[6].z;

    float x1 = p[1].x - p[0].x;
    float y1 = p[1].y - p[0].y;
    float z1 = p[1].z - p[0].z;
    float x2 = p[2].x - p[1].x;
    float y2 = p[2].y - p[1].y;
    float z2 = p[2].z - p[1].z;
    float x3 = p[3].x - p[2].x;
    float y3 = p[3].y - p[2].y;
    float z3 = p[3].z - p[2].z;
    float d1 = PSVECSquareMag(&p[0]) - PSVECSquareMag(&p[1]);
    float d2 = PSVECSquareMag(&p[1]) - PSVECSquareMag(&p[2]);
    float d3 = PSVECSquareMag(&p[2]) - PSVECSquareMag(&p[3]);
    float det = x1 * y2 * z3 + x2 * y3 * z1 + x3 * y1 * z2 - x1 * y3 * z2 - x2 * y1 * z3 - x3 * y2 * z1;

    det *= 2.0f;
    sphere->pos.x = (d1 * (y3 * z2 - y2 * z3) + d2 * (y1 * z3 - y3 * z1) + d3 * (y2 * z1 - y1 * z2)) / det;
    sphere->pos.y = (d1 * (z3 * x2 - z2 * x3) + d2 * (z1 * x3 - z3 * x1) + d3 * (z2 * x1 - z1 * x2)) / det;
    sphere->pos.z = (d1 * (x3 * y2 - x2 * y3) + d2 * (x1 * y3 - x3 * y1) + d3 * (x2 * y1 - x1 * y2)) / det;
    sphere->radius = PSVECDistance(&sphere->pos, &p[0]);
}

void VIEW::initPerspective(float fovy, float aspect, float znear, float zfar)
{
    tagGEOM_HEXAHEDRON* box = &frustum;
    Vec p, q;
    float t, w, z, near_h, far_h;
    u32 i;

    this->fovy = fovy;
    this->aspect = aspect;
    this->zfar = zfar;
    this->znear = znear;
    t = Vu0Sinf(this->fovy * 0.5f * 3.14159265f / 180.0f) / Vu0Cosf(this->fovy * 0.5f * 3.14159265f / 180.0f);

    near_h = this->znear * t;
    w = near_h * aspect;
    z = -this->znear;
    box->corner[0].z = z;
    box->corner[0].y = near_h;
    box->corner[0].x = w;
    box->corner[1].z = z;
    box->corner[1].y = near_h;
    box->corner[1].x = -w;
    box->corner[2].z = z;
    box->corner[2].y = -near_h;
    box->corner[2].x = -w;
    box->corner[3].z = z;
    box->corner[3].y = -near_h;
    box->corner[3].x = w;
    far_h = this->zfar * t;
    w = far_h * aspect;
    z = -this->zfar;
    box->corner[4].z = z;
    box->corner[4].y = far_h;
    box->corner[4].x = w;
    box->corner[5].z = z;
    box->corner[5].y = far_h;
    box->corner[5].x = -w;
    box->corner[6].z = z;
    box->corner[6].y = -far_h;
    box->corner[6].x = -w;
    box->corner[7].z = z;
    box->corner[7].y = -far_h;
    box->corner[7].x = w;
    FACE_NORMAL(box, 0, 0, 1, 3)
    FACE_NORMAL(box, 1, 0, 3, 4)
    FACE_NORMAL(box, 2, 0, 4, 1)
    FACE_NORMAL(box, 3, 1, 5, 2)
    FACE_NORMAL(box, 4, 2, 6, 3)
    FACE_NORMAL(box, 5, 4, 7, 5)

    box = &half;
    half = frustum;
    for (i = 0; i < 8; i++) {
        box->corner[i].x *= 0.5f;
        box->corner[i].y *= 0.5f;
    }
    FACE_NORMAL(box, 0, 0, 1, 3)
    FACE_NORMAL(box, 1, 0, 3, 4)
    FACE_NORMAL(box, 2, 0, 4, 1)
    FACE_NORMAL(box, 3, 1, 5, 2)
    FACE_NORMAL(box, 4, 2, 6, 3)
    FACE_NORMAL(box, 5, 4, 7, 5)
    orientation();

    box = &frustum;
    calcSphere(box, &sphere);
}

/* Turn everything to where the camera stands. */
void VIEW::orientation()
{
    CAMERA* cam = &pG->camera;
    u32 i;

    for (i = 0; i < 6; i++) {
        PSMTXMultVecSR(cam->mtx, &frustum.normal[i], &frustum_world.normal[i]);
        PSMTXMultVecSR(cam->mtx, &half.normal[i], &half_world.normal[i]);
    }
    for (i = 0; i < 8; i++) {
        PSMTXMultVec(cam->mtx, &frustum.corner[i], &frustum_world.corner[i]);
        PSMTXMultVec(cam->mtx, &half.corner[i], &half_world.corner[i]);
    }
    sphere_world = sphere;
    PSMTXMultVec(cam->mtx, &sphere.pos, &sphere_world.pos);
}
