//@ movePos__8cSubCharR6tagVecf func_00014250__FP10SUB_SCREENP6CAMERA@sscrn:0x14250 func_00238240__FP4cObj@main:0x238240 func_00238B10__FP3cO9P6tagVecT1@main:0x238b10 setSrcDstPos__7cSceObj@st2_0:0x5838 func_00001BE8__FP6cModel@em2a:0x1be8 func_0000D660__FP6tagVecP6cModel@st3_1:0xd660 move__6cFencef@st2_1:0x192b0
#include "vu0math.h"
class cSubChar { public: u8 p0[0xc0]; Vec pos, pd0; void movePos(Vec &, f32); };
f32 Muku(Vec *, Vec *, f32, f32);
void RotVector(const Vec *, const Vec *, Vec *);
void cSubChar::movePos(Vec &p, f32 spd)
{
    f32 ang = Muku(&pos, &p, 0.0f, 3.1415927f);
    Vec v = { 0.0f, 0.0f, spd };
    Vec r = { 0.0f, ang, 0.0f };
    RotVector(&v, &r, &v);
    PSVECAdd(&pos, &v, &pos);
}
class CAMERA { public: u8 p0[0xc0]; Vec up; u8 pd0[0x30]; Vec pos, aim; u8 p120[0x14]; f32 dist; };
class SUB_SCREEN { public: u8 p0[0x32d]; u8 b; };
void CameraSetOrientationUp(CAMERA *);
void func_000146F8(SUB_SCREEN *, Vec *);
void func_00014250(SUB_SCREEN *s, CAMERA *c)
{
    func_000146F8(s, &c->pos);
    c->up.x = 0.0f;
    c->up.y = 0.0f;
    c->up.z = 1.0f;
    CameraSetOrientationUp(c);
    c->dist = PSVECDistance(&c->pos, &c->aim);
    s->b = 0;
}
struct OB8 { u8 p[0x24]; f32 y; u8 p2[8]; f32 dy; };
class cObj { public: u8 p0[0xc0]; Vec pos; u8 pd0[0x320]; OB8 w; };
void func_00238240(cObj *o)
{
    OB8 *w = &o->w;
    w->y -= w->dy;
    PSVECAdd(&o->pos, (Vec *)&o->w.p[0x20], &o->pos);
}
class cO9 { public: u8 p0[0x430]; Vec c; u8 p1[0x70]; Vec f, m; };
void func_00238B10(cO9 *o, Vec *p, Vec *f)
{
    Vec m, d;
    PSVECSubtract(p, &o->c, &d);
    PSVECCrossProduct(&d, f, &m);
    PSVECAdd(&o->f, f, &o->f);
    PSVECAdd(&o->m, &m, &o->m);
}
class cSceObj { public: u8 p0, type; u8 p2[0x4e]; Vec pos, ang, dpos, dang, src, srca, dst, dsta; void setSrcDstPos(); };
void cSceObj::setSrcDstPos()
{
    if (type == 1) {
        PSVECAdd(&pos, &dpos, &dst);
        PSVECAdd(&ang, &dang, &dsta);
        src = pos;
        srca = ang;
    } else {
        dst = pos;
        dsta = ang;
        PSVECAdd(&pos, &dpos, &src);
        PSVECAdd(&ang, &dang, &srca);
    }
}
extern "C" void PSMTXCopy(const Mtx, Mtx);
void RotMatrix(Mtx, const Vec &);
void ScaleMatrix(Mtx, const Vec &);
class cModel { public: u8 p0[0x10]; Mtx world, local; u8 p90[0x30]; Vec pos, ang, scale; void partsMatCalc(); void setPos(const Vec &); };
void func_00001BE8(cModel *m)
{
    RotMatrix(m->local, m->ang);
    TransMatrix(m->local, m->pos);
    ScaleMatrix(m->local, m->scale);
    PSMTXCopy(m->local, m->world);
    m->partsMatCalc();
}
void func_0000D660(Vec *d, cModel *m)
{
    Vec v = m->pos;
    PSVECAdd(&v, d, &v);
    m->setPos(v);
}
struct cSat { void setCoord(const Vec &, const Vec &); };
class cFence { public: cModel *model; cSat *sat; u8 p8[8]; Vec base, vec; f32 rate; void move(f32); };
void cFence::move(f32 t)
{
    Vec v = vec;
    PSVECScale(&v, &v, t);
    PSVECAdd(&base, &v, &v);
    model->pos = v;
    rate = t;
    Vec r = { 0.0f, 0.0f, 0.0f };
    sat->setCoord(model->pos, r);
}
