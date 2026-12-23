//@ GetDistance__FPC6tagVecT0 SphereHitCk__FP6tagVecT0ff CameraCamposDistance__FP6CAMERAf MotionAddSpeed__FP6cModelP11MOTION_INFOP6tagVecT2 VecAngle__FRC6tagVecT0 GetDistAlpha__FfP6tagVec At_surface_point_rel__FPC6tagVecN20 InterVectorXYZ__FP6tagVecPC6tagVecT1f VecLinearCombination__FRC6tagVecfT0fR6tagVec PosToPos__FP6tagVecN20f Get_normal__FP6tagVecT0 PSMTXTrans
#include "vu0math.h"
class CAMERA { public: u8 p0[0x20]; f32 m20, m24, m28; u8 p2c[0xd4]; Vec pos, aim; u8 p120[0x14]; f32 dist; };
class cModel { public: u8 p0[0x10]; f32 mat[4][4]; u8 p50[0x70]; Vec pc0, pd0; };
struct MOTION_INFO;
struct GLOBAL { u8 p[0x180]; Vec pos; };
extern GLOBAL *pG;
void CameraSetOrientationUp(CAMERA *);
extern "C" void PSMTXMultVecSR(f32 (*)[4], Vec *, Vec *);
extern "C" f32 acosf(f32);
f32 GetDistance(const Vec *a, const Vec *b) { return PSVECSquareDistance(a, b); }
bool SphereHitCk(Vec *a, Vec *b, f32 r1, f32 r2)
{
    Vec d;
    f32 r = r1 + r2;
    PSVECSubtract(a, b, &d);
    if (d.x * d.x + d.y * d.y + d.z * d.z < r * r) return true;
    return false;
}
void CameraCamposDistance(CAMERA *c, f32 dist)
{
    Vec v;
    v.x = c->m20; v.y = c->m24; v.z = c->m28;
    PSVECScale(&v, &v, dist);
    PSVECAdd(&c->aim, &v, &c->pos);
    c->dist = dist;
    CameraSetOrientationUp(c);
}
void MotionAddSpeed(cModel *m, MOTION_INFO *, Vec *spd, Vec *rot)
{
    Vec v;
    PSMTXMultVecSR(m->mat, spd, &v);
    PSVECAdd(&m->pc0, &v, &m->pc0);
    PSVECAdd(&m->pd0, rot, &m->pd0);
}
f32 VecAngle(const Vec &a, const Vec &b)
{
    f32 c = PSVECDotProduct(&a, &b) / (PSVECMag(&a) * PSVECMag(&b));
    return acosf(c < -1.0f ? -1.0f : (c > 1.0f ? 1.0f : c));
}
f32 GetDistAlpha(f32 d, Vec *p)
{
    if (d == 0.0f) return 1.0f;
    Vec v;
    PSVECSubtract(p, &pG->pos, &v);
    f32 r = PSVECMag(&v) / d;
    if (r > 1.0f) r = 1.0f; else if (r < 0.0f) r = 0.0f;
    return 1.0f - r;
}
f32 At_surface_point_rel(const Vec *p, const Vec *n, const Vec *q) { return PSVECDotProduct(n, q) - PSVECDotProduct(n, p); }
void InterVectorXYZ(Vec *d, const Vec *a, const Vec *b, f32 t)
{
    Vec v;
    PSVECScale(a, &v, t);
    PSVECScale(b, d, 1.0f - t);
    PSVECAdd(d, &v, d);
}
void VecLinearCombination(const Vec &a, f32 s, const Vec &b, f32 t, Vec &d)
{
    Vec v, w;
    PSVECScale(&a, &v, s);
    PSVECScale(&b, &w, t);
    PSVECAdd(&v, &w, &d);
}
void PosToPos(Vec *a, Vec *b, Vec *d, f32 t)
{
    Vec v, w;
    PSVECScale(a, &v, 1.0f - t);
    PSVECScale(b, &w, t);
    PSVECAdd(&v, &w, d);
}
extern "C" void PSVECNormalize(const Vec *, Vec *);
void Get_normal(Vec *p, Vec *n)
{
    Vec a, b;
    PSVECSubtract(&p[2], &p[0], &a);
    PSVECSubtract(&p[1], &p[0], &b);
    PSVECCrossProduct(&a, &b, n);
    PSVECNormalize(n, n);
}
extern "C" void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z)
{
    PSMTXIdentity(m);
    m[3][0] = x;
    m[3][1] = y;
    m[3][2] = z;
}
