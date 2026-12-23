#include "camera.h"
#include "cam_ctrl.h"
#include "global.h"
#include "include_asm.h"
#include "main.h"
#include "main_sub.h"
#include "math.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "quake.h"
#include "view.h"
#include "vu0math.h"

enum {
    PROJ_PERSPECTIVE = 1,
    PROJ_ORTHO = 2
};

static const float ASPECT = 4.0f / 3.0f;

int ProjType = PROJ_PERSPECTIVE;

/* A matrix from its axes and its position. */
static inline void setAxes(Mtx m, const Vec& x, const Vec& y, const Vec& z, const Vec& pos)
{
    m[0][0] = x.x;
    m[0][1] = x.y;
    m[0][2] = x.z;
    m[0][3] = 0.0f;
    m[1][0] = y.x;
    m[1][1] = y.y;
    m[1][2] = y.z;
    m[1][3] = 0.0f;
    m[2][0] = z.x;
    m[2][1] = z.y;
    m[2][2] = z.z;
    m[2][3] = 0.0f;
    m[3][0] = pos.x;
    m[3][1] = pos.y;
    m[3][2] = pos.z;
    m[3][3] = 1.0f;
}

/* The axes from the position, the target and an approximate up vector. */
void CameraSetOrientationUp(CAMERA* cam)
{
    PSVECSubtract(&cam->pos, &cam->target, &cam->back);
    VECNormalize(&cam->back, &cam->back)
    PSVECCrossProduct(&cam->up, &cam->back, &cam->right);
    VECNormalize(&cam->right, &cam->right)
    PSVECCrossProduct(&cam->back, &cam->right, &cam->up);
    setAxes(cam->mtx, cam->right, cam->up, cam->back, cam->pos);
}

/* The axes from the position, the target and the roll. */
void CameraSetOrientationRoll(CAMERA* cam)
{
    Vec x;
    Vec y = { 0.0f, -1.0f, 0.0f };
    Vec z;
    Mtx m;

    PSVECSubtract(&cam->pos, &cam->target, &z);
    if (z.x != 0.0f || z.z != 0.0f) {
        PSVECCrossProduct(&y, &z, &x);
    } else {
        x.x = cam->mtx[0][0];
        x.y = cam->mtx[0][1];
        x.z = cam->mtx[0][2];
        if (PSVECMag(&x) == 0.0f) {
            x.x = 1.0f;
            x.y = 0.0f;
            x.z = 0.0f;
        }
    }
    PSVECCrossProduct(&z, &x, &y);
    PSMTXRotAxisRad(m, &z, cam->roll);
    PSMTXMultVec(m, &x, &x);
    PSMTXMultVec(m, &y, &y);
    VECNormalize(&x, &x)
    VECNormalize(&y, &y)
    VECNormalize(&z, &z)
    setAxes(cam->mtx, x, y, z, cam->pos);
    cam->up = y;
    cam->back = z;
    cam->right = x;
}

/* The same without a roll. */
void CameraSetOrientationZeroRoll(CAMERA* cam)
{
    Vec x;
    Vec y = { 0.0f, -1.0f, 0.0f };
    Vec z;

    PSVECSubtract(&cam->pos, &cam->target, &z);
    if (z.x != 0.0f || z.z != 0.0f) {
        PSVECCrossProduct(&y, &z, &x);
    } else {
        x.x = cam->mtx[0][0];
        x.y = cam->mtx[0][1];
        x.z = cam->mtx[0][2];
        if (PSVECMag(&x) == 0.0f) {
            x.x = 1.0f;
            x.y = 0.0f;
            x.z = 0.0f;
        }
    }
    PSVECCrossProduct(&z, &x, &y);
    VECNormalize(&x, &x)
    VECNormalize(&y, &y)
    VECNormalize(&z, &z)
    setAxes(cam->mtx, x, y, z, cam->pos);
    cam->up = y;
    cam->back = z;
    cam->right = x;
}

/* The angle between the camera's x axis and the one it would have without a roll. */
float CameraGetRoll(CAMERA* cam)
{
    Vec v = { 1.0f, 0.0f, 0.0f };
    CAMERA level = *cam;
    Mtx inv;

    CameraSetOrientationZeroRoll(&level);
    PSMTXInverse(level.mtx, inv);
    PSMTXMultVecSR(inv, &v, &v);
    PSMTXMultVecSR(cam->mtx, &v, &v);
    return Vu0Atan2f(v.y, v.x);
}

/* Turn the whole camera around an axis through pos. */
void CameraRotAxisPosRad(CAMERA* cam, Vec* axis, Vec* pos, float rad)
{
    Mtx m;

    MtxRotAxisPosRad(m, *axis, *pos, rad);
    PSMTXMultVec(m, &cam->target, &cam->target);
    PSMTXMultVec(m, &cam->pos, &cam->pos);
    PSMTXMultVecSR(m, &cam->up, &cam->up);
    CameraSetOrientationUp(cam);
    cam->roll = CameraGetRoll(cam);
}

/* Turn the camera around one of its own axes; its position stays. */
void CameraTargetRot(CAMERA* cam, u8 axis, float rad)
{
    Vec v;

    switch (axis) {
    case 'x':
    case 'X':
        v.x = cam->mtx[0][0];
        v.y = cam->mtx[0][1];
        v.z = cam->mtx[0][2];
        break;
    case 'y':
    case 'Y':
        v.x = cam->mtx[1][0];
        v.y = cam->mtx[1][1];
        v.z = cam->mtx[1][2];
        break;
    case 'z':
    case 'Z':
        v.x = cam->mtx[2][0];
        v.y = cam->mtx[2][1];
        v.z = cam->mtx[2][2];
        break;
    }
    CameraRotAxisPosRad(cam, &v, &cam->pos, rad);
}

/* Turn the camera around one of its own axes; the target stays. */
void CameraCamposRot(CAMERA* cam, u8 axis, float rad)
{
    Vec v;

    switch (axis) {
    case 'x':
    case 'X':
        v.x = cam->mtx[0][0];
        v.y = cam->mtx[0][1];
        v.z = cam->mtx[0][2];
        break;
    case 'y':
    case 'Y':
        v.x = cam->mtx[1][0];
        v.y = cam->mtx[1][1];
        v.z = cam->mtx[1][2];
        break;
    case 'z':
    case 'Z':
        v.x = cam->mtx[2][0];
        v.y = cam->mtx[2][1];
        v.z = cam->mtx[2][2];
        break;
    }
    CameraRotAxisPosRad(cam, &v, &cam->target, rad);
}

/* Move the camera to that distance from its target. */
void CameraCamposDistance(CAMERA* cam, float distance)
{
    Vec v;

    v.x = cam->mtx[2][0];
    v.y = cam->mtx[2][1];
    v.z = cam->mtx[2][2];
    PSVECScale(&v, &v, distance);
    PSVECAdd(&cam->target, &v, &cam->pos);
    cam->distance = distance;
    CameraSetOrientationUp(cam);
}

void CameraSetWithRoll(CAMERA* cam, Vec* pos, Vec* target, float roll, float fovy)
{
    cam->pos = *pos;
    cam->target = *target;
    cam->roll = roll;
    cam->fovy = fovy;
    CameraSetOrientationRoll(cam);
}

void CameraSetProjection(u32 type)
{
    ProjType = type;
    switch (type) {
    case PROJ_PERSPECTIVE:
        GXSetProjection(pG->camera.proj, 0);
        break;
    case PROJ_ORTHO:
        GXSetProjection(pG->camera.proj, 1);
        break;
    }
}

void CameraCurrentProjection()
{
    CameraSetProjection(ProjType);
}

void CameraGameInit()
{
    Vec target = { 0.0f, 0.0f, 0.0f };
    Vec pos = { 0.0f, 1000.0f, 2000.0f };

    CameraSetWithRoll(&pG->camera, &pos, &target, 0.0f, 50.0f);
    CameraSetOrientationRoll(&pG->camera);
    ProjType = PROJ_PERSPECTIVE;
    CameraRoomInit();
}

void CameraRoomInit()
{
}

void CameraMove()
{
    CAMERA* cam = &pG->camera;

    CamCtrl.Check();
    if (!SPF_CK(STOP_FLAG_01)) {
        CamCtrl.Move();
        if (STA_CK(STATUS_FLAG_17) && !DBG_CK(DEBUG_FLAG_03)) {
            pG->camera = CamCtrl.camera;
            if (!(CamCtrl.state & 0x40) && CamCtrl.extra) {
                pG->camera = *CamCtrl.extra;
            }
        }
        CamCtrl.extra = NULL;
        CamCtrl.state &= ~0x40;
        if (!SPF_CK(STOP_FLAG_0F)) {
            QuakeMove();
        }
    }
    C_MTXPerspective(cam->proj, cam->fovy, ASPECT, ZNEAR, ZFAR);
    cam->distance = PSVECDistance(&cam->pos, &cam->target);
    C_MTXLookAt(cam->view, &cam->pos, &cam->up, &cam->target);
    View.move();
}

tagGEOM_HEXAHEDRON* CameraViewFrustumPtr(CAMERA* cam)
{
    return &View.frustum_world;
}

void CameraGetUpVec(CAMERA* cam, Vec* up)
{
    *up = cam->up;
}

/* The direction in the world to a point of the screen. */
void CamPos2ScrnVec(float x, float y, Vec& v)
{
    float half = pG->camera.fovy * 0.5f;

    v.x = -(x - Screen.w * 0.5f);
    v.y = y - Screen.h * 0.5f;
    v.x *= 640.0f / Screen.w;
    v.y *= 480.0f / Screen.h;
    half *= 3.14159265f;
    half /= 180.0f;
    v.z = -(Vu0Cosf(half) * 240.0f / Vu0Sinf(half));
    PSMTXMultVecSR(pG->camera.mtx, &v, &v);
}
