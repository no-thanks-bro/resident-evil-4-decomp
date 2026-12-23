#include "sub.h"
#include "camera.h"
#include "em.h"
#include "global.h"
#include "math.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "vu0math.h"

/* Whether a point lies in a four-sided area, seen from above. */
int HitCheckPoint4(Vec* p, Vec* area)
{
    float x3, z3, x2, z2, x1, z1, x0, z0;
    float px, pz;

    x0 = area[0].x;
    z0 = area[0].z;
    px = p->x - x0;
    pz = p->z - z0;
    x1 = area[1].x - x0;
    z1 = area[1].z - z0;
    x3 = area[3].x - x0;
    z3 = area[3].z - z0;
    if (x1 * pz > z1 * px || x3 * pz < z3 * px) {
        return 0;
    }
    x2 = area[2].x - x0;
    z2 = area[2].z - z0;
    px -= x2;
    pz -= z2;
    x1 -= x2;
    z1 -= z2;
    x3 -= x2;
    z3 -= z2;
    if (x1 * pz < z1 * px || x3 * pz > z3 * px) {
        return 0;
    }
    return 1;
}

float GetXZAngle(const Vec* from, const Vec* to)
{
    return LIMIT_ANGLE(Vu0Atan2f(to->x - from->x, to->z - from->z));
}

float GetXYAngle(const Vec* from, const Vec* to)
{
    float x = to->x - from->x;
    float y = to->y - from->y;

    return LIMIT_ANGLE(Vu0Atan2f(y, x));
}

/* The direction to a point as seen by somebody who looks in the direction ang. */
float GetXZAngleLocal(const Vec* from, const Vec* to, float ang)
{
    return LIMIT_ANGLE(GetXZAngle(from, to) - ang);
}

/* The square of the distance, like the next two. */
float GetDistance(const Vec* a, const Vec* b)
{
    return PSVECSquareDistance(a, b);
}

float GetDistance(const Vec& a, const Vec& b)
{
    return PSVECSquareDistance(&a, &b);
}

float GetDistanceXZ(const Vec* a, const Vec* b)
{
    float x = b->x - a->x;
    float z = b->z - a->z;

    return x * x + z * z;
}

/* How far to turn from the direction ang towards a point, at most by limit. */
float Muku(Vec* from, Vec* to, float ang, float limit)
{
    float d = LIMIT_ANGLE(GetXZAngle(from, to) - ang);

    if (d > 0.0f) {
        if (d < limit) {
            limit = d;
        }
    } else {
        if (d > -limit) {
            limit = -d;
        }
    }
    return d >= 0.0f ? limit : -limit;
}

/* How far to turn from one direction to another, at most by limit. */
float Muku2(float from, float to, float limit)
{
    float d = to - from;

    if (d < 0.0f) {
        d += 2 * PI;
    }
    if (d < PI) {
        if (d < limit) {
            limit = d;
        }
    } else {
        to = d - 2 * PI;
        if (-to < limit) {
            limit = to;
        } else {
            limit = -limit;
        }
    }
    return limit;
}

float Muku3(float from, Vec* dir, float limit)
{
    return Muku2(from, Vu0Atan2f(dir->x, dir->z), limit);
}

int Front_check(cEm* em, cEm* target, float limit)
{
    float ang = GetXZAngleLocal(&em->pos, &target->pos, em->ang.y);

    if (ang < -limit || ang > limit) {
        return 0;
    }
    return 1;
}

int Front_check(cEm* em, Vec* target, float limit)
{
    float ang = GetXZAngleLocal(&em->pos, target, em->ang.y);

    if (ang < -limit || ang > limit) {
        return 0;
    }
    return 1;
}

int Front_check(Vec* pos, float dir, Vec* target, float limit)
{
    float ang = GetXZAngleLocal(pos, target, dir);

    if (ang < -limit || ang > limit) {
        return 0;
    }
    return 1;
}

/* Moves an enemy by a speed in its own directions. */
void AddSpeed(cEm* em, const Vec& speed)
{
    Vec v;
    Mtx m;

    low_RotMatrix(m, em->ang);
    PSMTXMultVec(m, &speed, &v);
    em->pos.x += v.x;
    em->pos.y += v.y;
    em->pos.z += v.z;
}

float RootSumSquare3(Vec* v)
{
    register float len;
    asm("lqc2 vf20, 0(%1)\n"
        "vaddw.x vf31, vf0, vf0w\n"
        "vmul.xyz vf20, vf20, vf20\n"
        "vadday.x ACC, vf20, vf20y\n"
        "vmaddz.x vf20, vf31, vf20z\n"
        "vsqrt Q, vf20x\n"
        "vwaitq\n"
        "cfc2.ni %0, vi22"
        : "=r"(len) : "r"(v));
    return len;
}

float GetDistance3(Vec* a, Vec* b)
{
    register float dist;
    asm("lqc2 vf20, 0(%1)\n"
        "lqc2 vf21, 0(%2)\n"
        "vaddw.x vf31, vf0, vf0w\n"
        "vsub.xyz vf22, vf20, vf21\n"
        "vmul.xyz vf22, vf22, vf22\n"
        "vadday.x ACC, vf22, vf22y\n"
        "vmaddz.x vf22, vf31, vf22z\n"
        "vsqrt Q, vf22x\n"
        "vwaitq\n"
        "cfc2.ni %0, vi22"
        : "=r"(dist) : "r"(a), "r"(b));
    return dist;
}

void RotVector(const Vec* v, const Vec* ang, Vec* out)
{
    Mtx m;

    low_RotMatrix(m, *ang);
    PSMTXMultVec(m, v, out);
}

/* The eight corners of a box in the world. */
void BoxWorldCalc(Vec* corner, Vec* out, Vec* pos, Vec* ang)
{
    Mtx m;
    int i;

    RotMatrix(m, *ang);
    TransMatrix(m, *pos);
    for (i = 0; i < 8; i++) {
        PSMTXMultVec(m, &corner[i], &out[i]);
    }
}

/* Whether the point lies in front of the camera. */
int GetScreenPos(Vec pos, Vec* out)
{
    float projection[7];
    float viewport[6];
    Vec v;

    CameraCurrentProjection();
    GXGetProjectionv(projection);
    GXGetViewportv(viewport);
    GXProject(pos.x, pos.y, pos.z, pG->camera.view, projection, viewport, &out->x, &out->y, &out->z);
    PSMTXMultVec(pG->camera.view, &pos, &v);
    return v.z < -0.0f ? 1 : 0;
}

/* The point at t between a (0) and b (1). */
void PosToPos(Vec* a, Vec* b, Vec* out, float t)
{
    Vec v, w;

    PSVECScale(a, &v, 1.0f - t);
    PSVECScale(b, &w, t);
    PSVECAdd(&v, &w, out);
}

/* Whether the line from a to b meets a sphere, and where first. */
int LineSphereCrossCk(Vec* a, Vec* b, Vec* center, float radius, Vec* out)
{
    Vec ab, ac, foot, cross, v, w;
    float r2 = radius * radius;
    float len2, d, e;

    d = SquareDistance(a, center);
    if (d < r2) {
        if (out != NULL) {
            *out = *a;
        }
        return 1;
    }
    len2 = SquareDistance(a, b);
    if (len2 <= 0.1f) {
        return 0;
    }
    PSVECSubtract(b, a, &ab);
    PSVECSubtract(center, a, &ac);
    PSVECScale(&ab, &foot, PSVECDotProduct(&ab, &ac) / len2);
    PSVECAdd(&foot, a, &foot);
    e = SquareDistance(&foot, center);
    if (e >= r2) {
        return 0;
    }
    e = SQRTF(r2 - e);
    PSVECSubtract(a, &foot, &cross);
    d = PSVECMag(&cross);
    d = e / d;
    PSVECScale(&cross, &cross, d);
    PSVECAdd(&cross, &foot, &cross);
    d = SquareDistance(a, &cross);
    if (d > len2) {
        return 0;
    }
    PSVECSubtract(a, &cross, &v);
    PSVECSubtract(a, b, &w);
    if (PSVECDotProduct(&v, &w) < 0.0f) {
        return 0;
    }
    PSVECSubtract(b, &cross, &v);
    PSVECSubtract(b, a, &w);
    if (PSVECDotProduct(&v, &w) < 0.0f) {
        return 0;
    }
    if (out != NULL) {
        *out = cross;
    }
    return 1;
}

int SphereHitCk(Vec* a, Vec* b, float radiusA, float radiusB)
{
    Vec d;
    float r = radiusA + radiusB;

    PSVECSubtract(a, b, &d);
    if (d.x * d.x + d.y * d.y + d.z * d.z < r * r) {
        return 1;
    }
    return 0;
}

/* The speed for a throw from one point to another that rises by height above the higher of the two. */
void CalcParabolaVector(Vec& speed, Vec& from, Vec& to, float height)
{
    float t;

    if (height <= 0.0f) {
        PSVECSubtract(&to, &from, &speed);
        return;
    }
    if (from.y > to.y) {
        height += from.y;
    } else {
        height += to.y;
    }
    t = SQRTF(2.0f * (height - from.y) / 20.0f);
    t += SQRTF(2.0f * (height - to.y) / 20.0f);
    PSVECSubtract(&to, &from, &speed);
    PSVECScale(&speed, &speed, 1.0f / t);
    speed.y = SQRTF((height - from.y) * 40.0f);
}

/* The way until something with this speed stands still. */
float CalcStopDist(float speed, float brake)
{
    float d = 0.0f;

    do {
        d += speed;
        speed -= brake;
    } while (!(speed <= 0.0f));
    return d;
}

/* Moves pos towards a point. Returns whether it has reached it. */
int CalcMovePosDist(Vec* pos, const Vec* to, float dist)
{
    Vec v;

    if (GetDistance(pos, to) <= dist * dist) {
        *pos = *to;
        return 1;
    }
    PSVECSubtract(to, pos, &v);
    VECNormalize(&v, &v)
    PSVECScale(&v, &v, dist);
    PSVECAdd(pos, &v, pos);
    return 0;
}
