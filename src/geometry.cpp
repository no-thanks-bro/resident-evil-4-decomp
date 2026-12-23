#include "geometry.h"
#include "global.h"
#include "math.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "vu0math.h"

_GXColor g_sysBgColor = { 0, 0, 0, 0 };

/* GUESS: nothing reads these bytes; known is only that zeros stand here. */
float geometry_unused0[2] = { 0.0f, 0.0f };

_GXColor clr_black = { 0, 0, 0, 0 };

/* No function reads it. */
float geometry_unused = -0.99999f;

/* The matrix that takes the axes x, y, z at p into the world. */
inline void SetAxes(Mtx m, const Vec* x, const Vec* y, const Vec* z, const Vec* p)
{
        m[0][0] = x->x;
        m[0][1] = x->y;
        m[0][2] = x->z;
        m[1][0] = y->x;
        m[1][1] = y->y;
        m[1][2] = y->z;
        m[2][0] = z->x;
        m[2][1] = z->y;
        m[2][2] = z->z;
        m[3][0] = p->x;
        m[3][1] = p->y;
        m[3][2] = p->z;
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = 1.0f;
}

/* Whether a sphere around the point meets the cone. */
int collision_point_cone_rev_play(tagGEOM_POINT* point, tagGEOM_CONE_REV* cone, float radius)
{
    Vec x;
    Vec y = { 0.0f, 1.0f, 0.0f };
    Vec z;
    Mtx m, inv;
    Vec p;
    float r;
    int hit = 0;

    if (VecAngle(cone->dir, y) != 0.0f) {
        PSVECCrossProduct(&y, &cone->dir, &x);
        VECNormalize(&x, &x)
        VECNormalize(&cone->dir, &y)
        PSVECCrossProduct(&x, &y, &z);
        VECNormalize(&z, &z)
        SetAxes(m, &x, &y, &z, &cone->pos);
    } else {
        PSMTXTrans(m, cone->pos.x, cone->pos.y, cone->pos.z);
    }
    PSMTXInverse(m, inv);
    PSMTXMultVec(inv, &point->pos, &p);
    if (p.y < 0.0f || p.y > cone->length) {
        /* above or below */
    } else {
        cone->radius = cone->length * Vu0Sinf(cone->angle);
        r = p.y * cone->radius / cone->length + radius;
        if (p.x * p.x + p.z * p.z < r * r) {
            hit = 1;
        }
    }
    return hit;
}

/* The same, only when the cone also comes against the direction face. */
int collision_point_cone_rev_play_face(tagGEOM_POINT* point, tagGEOM_CONE_REV* cone, float radius, Vec* face, float limit)
{
    int hit = collision_point_cone_rev_play(point, cone, radius);

    if (hit) {
        Vec v;

        PSVECScale(face, &v, -1.0f);
        if (VecAngle(cone->dir, v) < limit) {
            hit = 1;
        } else {
            hit = 0;
        }
    }
    return hit;
}

int collision_sphere_hexahedron(tagGEOM_SPHERE* sphere, tagGEOM_HEXAHEDRON* box)
{
    Vec v;
    int hit = 1;
    u32 i;

    PSVECSubtract(&sphere->pos, &box->corner[0], &v);
    for (i = 0; i < 6; i++) {
        if (i == 3) {
            PSVECSubtract(&sphere->pos, &box->corner[6], &v);
        }
        if (PSVECDotProduct(&v, &box->normal[i]) > sphere->radius + 0.01f) {
            hit = 0;
            break;
        }
    }
    return hit;
}

void bio4_GXSetCopyClear(_GXColor color, u32 z)
{
    pG->status_flag[1] |= 0x40;
    g_sysBgColor = color;
    GXSetCopyClear(clr_black, z);
}
