//@ MotionCheckCrossFrame__FP11MOTION_INFOf set__8cPenWind hitCheck__6cDmgP4P6tagVecT1
#include "sample.h"
struct MOTION_INFO { u8 p0[0x80]; void *p80; u8 p84[0x20]; f32 now; u32 a8; f32 old; u8 pb0[16]; u32 flag; };
bool MotionCheckCrossFrame(MOTION_INFO *m, f32 f)
{
    if (m->p80 == 0) return false;
    if (m->flag & 0x04000000) return false;
    f32 now = m->now;
    f32 old = m->old;
    if (f == 0.0f && now == 0.0f && old == 0.0f) return true;
    if (old <= now) {
        if (f <= now && old < f) return true;
        return false;
    }
    if (old < f || f <= now) return true;
    return false;
}
void PenWindSet(f32, f32, f32);
class cPenWind { public: s8 a; u8 b, c; void set(); };
void cPenWind::set()
{
    f32 x = (f32)a * 3.1415927f;
    x /= 127.0f;
    f32 y = (f32)b * 0.01f;
    f32 z = (f32)c * 0.01f;
    PenWindSet(x, y, z);
}
inline void VECAdd(tagVec *a, tagVec *b, tagVec *d)
{
    asm volatile("lqc2 vf20, %1\n lqc2 vf21, %2\n vadd.xyz vf22, vf20, vf21\n vmove.w vf22, vf0\n sqc2 vf22, %0" : "=m"(*d) : "m"(*a), "m"(*b));
}
inline void VECScale(tagVec *a, tagVec *d, f32 s)
{
    asm volatile("mfc1 $2, %2\n lqc2 vf20, %1\n qmtc2.ni $2, vf21\n vmulx.xyzw vf22, vf20, vf21\n sqc2 vf22, %0" : "=m"(*d) : "m"(*a), "f"(s) : "$2");
}
int HitCheckPoint4(tagVec *, tagVec *);
class cDmgP4 { public: u8 p0[0x10]; int id; u8 p14[12]; tagVec p[4]; int hitCheck(tagVec *, tagVec *); };
int cDmgP4::hitCheck(tagVec *pos, tagVec *out)
{
    if (HitCheckPoint4(pos, p) == 0) return 0;
    if (out) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        for (u32 i = 0; i < 4; i++) VECAdd(out, &p[i], out);
        VECScale(out, out, 0.25f);
    }
    return id;
}
