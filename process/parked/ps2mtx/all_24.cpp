/* All 24 functions of ps2mtx, with data: every one is a MATCH (tools/try.py --all --data).
   Not in src/ because tools/check_rules.py does not allow the instructions of three helpers (ordinary FPU and integer
   instructions in asm; the game's code cannot come from the compiler: `addi $10, $0, -2`, fixed $8-$10 / $f6-$f8).
   When the rule allows them: move the helpers into the headers named below, this file to src/ps2mtx.cpp. */

/* ---- include/vu0math.h, behind ABSF (em40 has it as a function of its own: LIMIT_ANGLE__Ff, matches at -O0 too) */
/* The angle that is the same direction, from -pi to pi. */
inline f32 LIMIT_ANGLE(register f32 ang)
{
    f32 inv_pi = 0.3183098732f;
    f32 pi = 3.1415926535f;
    register f32 ret;
    asm volatile("lwc1 $f6, 0(%2)\n"
        "mfc1 $8, %1\n"
        "slt $8, $0, $8\n"
        "mul.s $f7, %1, $f6\n"
        "cvt.w.s $f8, $f7\n"
        "lwc1 $f6, 0(%3)\n"
        "mfc1 $9, $f8\n"
        "addi $10, $0, -2\n"
        "add $9, $9, $8\n"
        "and $9, $9, $10\n"
        "mtc1 $9, $f8\n"
        "cvt.s.w $f7, $f8\n"
        "mul.s $f8, $f7, $f6\n"
        "sub.s %0, %1, $f8"
        : "=f"(ret) : "f"(ang), "r"(&inv_pi), "r"(&pi) : "$8", "$9", "$10", "$f6", "$f7", "$f8");
    return ret;
}

/* ---- include/vu0ps2mtx.h */
#define MAKE_ABS(x) asm volatile("abs.s %0, %0" : "=f"(x) : "0"(x))

inline void MTXClear(Mtx m)
{
    asm("sq $0, 0x00(%0)\n"
        "sq $0, 0x10(%0)\n"
        "sq $0, 0x20(%0)\n"
        "sq $0, 0x30(%0)"
        : : "r"(m) : "memory");
}


/* ---- src/ps2mtx.cpp */
#include "ps2mtx.h"
#include "libc.h"
#include "ps2global.h"
#include "vu0math.h"
#include "vu0ps2mtx.h"

#define PI 3.1415926535f

extern f32 g_zmin;
extern f32 g_zmax;

static f32 screenScaleX = 0.863f;
static f32 screenScaleY = 4.0f / 3.0f;

extern "C" {

void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z)
{
    PSMTXIdentity(m);
    m[3][0] = x;
    m[3][1] = y;
    m[3][2] = z;
}

void PSMTXScale(Mtx m, f32 x, f32 y, f32 z)
{
    PSMTXIdentity(m);
    m[0][0] = x;
    m[1][1] = y;
    m[2][2] = z;
}

void PSMTXCopy(const Mtx src, Mtx dst)
{
    asm("lq $8, 0x00(%0)\n"
        "lq $9, 0x10(%0)\n"
        "lq $10, 0x20(%0)\n"
        "lq $11, 0x30(%0)\n"
        "sq $8, 0x00(%1)\n"
        "sq $9, 0x10(%1)\n"
        "sq $10, 0x20(%1)\n"
        "sq $11, 0x30(%1)"
        : : "r"(src), "r"(dst) : "$8", "$9", "$10", "$11", "memory");
}

void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab)
{
    asm("lqc2 vf20, 0x00(%0)\n"
        "lqc2 vf21, 0x10(%0)\n"
        "lqc2 vf22, 0x20(%0)\n"
        "lqc2 vf23, 0x30(%0)\n"
        "lqc2 vf24, 0x00(%1)\n"
        "lqc2 vf25, 0x10(%1)\n"
        "lqc2 vf26, 0x20(%1)\n"
        "lqc2 vf27, 0x30(%1)\n"
        "vmulax.xyzw ACC, vf20, vf24x\n"
        "vmadday.xyzw ACC, vf21, vf24y\n"
        "vmaddaz.xyzw ACC, vf22, vf24z\n"
        "vmaddw.xyzw vf28, vf23, vf24w\n"
        "vmulax.xyzw ACC, vf20, vf25x\n"
        "vmadday.xyzw ACC, vf21, vf25y\n"
        "vmaddaz.xyzw ACC, vf22, vf25z\n"
        "vmaddw.xyzw vf29, vf23, vf25w\n"
        "vmulax.xyzw ACC, vf20, vf26x\n"
        "vmadday.xyzw ACC, vf21, vf26y\n"
        "vmaddaz.xyzw ACC, vf22, vf26z\n"
        "vmaddw.xyzw vf30, vf23, vf26w\n"
        "vmulax.xyzw ACC, vf20, vf27x\n"
        "vmadday.xyzw ACC, vf21, vf27y\n"
        "vmaddaz.xyzw ACC, vf22, vf27z\n"
        "vmaddw.xyzw vf31, vf23, vf27w\n"
        "sqc2 vf28, 0x00(%2)\n"
        "sqc2 vf29, 0x10(%2)\n"
        "sqc2 vf30, 0x20(%2)\n"
        "sqc2 vf31, 0x30(%2)"
        : : "r"(a), "r"(b), "r"(ab) : "memory");
}

void PSMTXRotRad(Mtx m, char axis, f32 rad)
{
    f32 s, c;

    rad = LIMIT_ANGLE(rad);
    PSMTXIdentity(m);
    s = Vu0Sinf(rad);
    c = Vu0Cosf(rad);
    switch (axis) {
    case 'X':
    case 'x':
        m[1][1] = c;
        m[1][2] = s;
        m[2][1] = -s;
        m[2][2] = c;
        break;
    case 'Y':
    case 'y':
        m[0][0] = c;
        m[2][0] = s;
        m[0][2] = -s;
        m[2][2] = c;
        break;
    case 'Z':
    case 'z':
        m[0][0] = c;
        m[0][1] = s;
        m[1][0] = -s;
        m[1][1] = c;
        break;
    }
}

void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst)
{
    asm("lqc2 vf20, 0(%1)\n"
        "vmove.w vf20, vf0\n"
        "lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "lqc2 vf24, 0x30(%0)\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf25, vf24, vf20w\n"
        "sqc2 vf25, 0(%2)"
        : : "r"(m), "r"(src), "r"(dst) : "memory");
}

u32 PSMTXInverse(const Mtx src, Mtx inv)
{
    asm("lq $8, 0x00(%0)\n"
        "lq $9, 0x10(%0)\n"
        "lq $10, 0x20(%0)\n"
        "lqc2 vf20, 0x30(%0)\n"
        "vmove.xyzw vf21, vf20\n"
        "vsub.xyz vf20, vf20, vf20\n"
        "vmove.xyzw vf25, vf20\n"
        "qmfc2.ni $11, vf20\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "qmtc2.ni $8, vf22\n"
        "qmtc2.ni $9, vf23\n"
        "qmtc2.ni $10, vf24\n"
        "vmulax.xyz ACC, vf22, vf21x\n"
        "vmadday.xyz ACC, vf23, vf21y\n"
        "vmaddz.xyz vf20, vf24, vf21z\n"
        "vsub.xyz vf20, vf25, vf20\n"
        "sq $8, 0x00(%1)\n"
        "sq $9, 0x10(%1)\n"
        "sq $10, 0x20(%1)\n"
        "sqc2 vf20, 0x30(%1)"
        : : "r"(src), "r"(inv) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    return 1;
}

void PSMTXTranspose(const Mtx src, Mtx xPose)
{
    asm("lq $8, 0x00(%0)\n"
        "lq $9, 0x10(%0)\n"
        "lq $10, 0x20(%0)\n"
        "lq $11, 0x30(%0)\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "pcpyud $11, $13, $15\n"
        "sq $8, 0x00(%1)\n"
        "sq $9, 0x10(%1)\n"
        "sq $10, 0x20(%1)\n"
        "sq $11, 0x30(%1)"
        : : "r"(src), "r"(xPose) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void PSMTXMultVecSR(const Mtx m, const Vec *src, Vec *dst)
{
    asm("lqc2 vf20, 0(%1)\n"
        "lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "vmulax.xyz ACC, vf21, vf20x\n"
        "vmadday.xyz ACC, vf22, vf20y\n"
        "vmaddz.xyz vf24, vf23, vf20z\n"
        "vmove.w vf24, vf0\n"
        "sqc2 vf24, 0(%2)"
        : : "r"(m), "r"(src), "r"(dst) : "memory");
}

void PSVECNormalize(const Vec *src, Vec *unit)
{
    asm("lqc2 vf20, 0(%0)\n"
        "vmul.xyz vf21, vf20, vf20\n"
        "vaddy.x vf21, vf21, vf21y\n"
        "vaddz.x vf21, vf21, vf21z\n"
        "vrsqrt Q, vf0w, vf21x\n"
        "vmove.xyzw vf22, vf0\n"
        "vwaitq\n"
        "vmulq.xyz vf22, vf20, Q\n"
        "sqc2 vf22, 0(%1)"
        : : "r"(src), "r"(unit) : "memory");
}

void PSMTXRotAxisRad(Mtx m, const Vec *axis, f32 rad)
{
    Vec v;
    f32 s, c, t;
    f32 x, y, z, xx, yy, zz;

    s = Vu0Sinf(rad);
    c = Vu0Cosf(rad);
    t = 1.0f - c;
    VECNormalize(axis, &v)
    x = v.x;
    y = v.y;
    z = v.z;
    xx = x * x;
    yy = y * y;
    zz = z * z;
    PSMTXIdentity(m);
    m[0][0] = t * xx + c;
    m[1][0] = t * x * y - s * z;
    m[2][0] = t * x * z + s * y;
    m[3][0] = 0.0f;
    m[0][1] = t * x * y + s * z;
    m[1][1] = t * yy + c;
    m[2][1] = t * y * z - s * x;
    m[3][1] = 0.0f;
    m[0][2] = t * x * z - s * y;
    m[1][2] = t * y * z + s * x;
    m[2][2] = t * zz + c;
    m[3][2] = 0.0f;
}

void PSMTXTransApply(const Mtx src, Mtx dst, f32 x, f32 y, f32 z)
{
    Mtx m;

    PSMTXTrans(m, x, y, z);
    PSMTXConcat(m, src, dst);
}

void PSMTXQuat(Mtx m, const Quaternion *q)
{
    f32 s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;

    s = 2.0f / (q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w);
    xs = q->x * s;
    ys = q->y * s;
    zs = q->z * s;
    wx = q->w * xs;
    wy = q->w * ys;
    wz = q->w * zs;
    xx = q->x * xs;
    xy = q->x * ys;
    xz = q->x * zs;
    yy = q->y * ys;
    yz = q->y * zs;
    zz = q->z * zs;
    m[0][0] = 1.0f - (yy + zz);
    m[1][0] = xy - wz;
    m[2][0] = xz + wy;
    m[3][0] = 0.0f;
    m[0][1] = xy + wz;
    m[1][1] = 1.0f - (xx + zz);
    m[2][1] = yz - wx;
    m[3][1] = 0.0f;
    m[0][2] = xz - wy;
    m[1][2] = yz + wx;
    m[2][2] = 1.0f - (xx + yy);
    m[3][2] = 0.0f;
}

void C_MTXLookAt(Mtx m, const Vec *camPos, const Vec *camUp, const Vec *target)
{
    Vec pos, at, up;

    pos.x = camPos->x;
    pos.y = camPos->y;
    pos.z = camPos->z;
    pos.w = 0.0f;
    at.x = target->x;
    at.y = target->y;
    at.z = target->z;
    at.w = 0.0f;
    up.x = camUp->x;
    up.y = camUp->y;
    up.z = camUp->z;
    up.w = 0.0f;
    LookAtAxes(m, &pos, &at, &up);
    PSMTXInverse(m, m);
}

void C_MTXPerspective(Mtx m, f32 fovY, f32 aspect, f32 n, f32 f)
{
    PS2GLOBAL *gl, *unused;
    f32 ang;

    fovY *= PI / 180;
    ang = LIMIT_ANGLE(fovY);
    unused = &ps2gl; /* FAKE: the address is formed here, before the call, and again at the end */
    fovY = 224.0f / Vu0Tanf(ang * 0.5f);
    MTXClear(m);
    m[0][0] = fovY * screenScaleX;
    m[1][1] = fovY * screenScaleY;
    m[2][0] = 2048.0f;
    m[2][1] = 2048.0f;
    m[2][3] = 1.0f;
    m[2][2] = -(g_zmax * n - g_zmin * f) / (f - n);
    m[3][2] = (g_zmax * f * n - g_zmin * f * n) / (f - n);
    gl = &ps2gl;
    gl->field_0x110 = fovY;
}

void C_MTXOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f)
{
    f32 w = l - r;
    f32 h = t - b;
    f32 d = n - f;

    PSMTXIdentity(m);
    m[0][0] = 2.0f / -w;
    m[0][2] = m[1][2] = 0.0f;
    m[1][1] = 2.0f / h;
    m[2][2] = 1.0f / d;
    m[3][0] = (l + r) / w;
    m[3][1] = (t + b) / -h;
    m[3][2] = f / d;
}

void C_VECReflect(const Vec *src, const Vec *normal, Vec *dst)
{
    Vec a, b;
    f32 d;

    a.x = -src->x;
    a.y = -src->y;
    a.z = -src->z;
    VECNormalize(&a, &a)
    VECNormalize(normal, &b)
    d = PSVECDotProduct(&a, &b);
    dst->x = 2.0f * b.x * d - a.x;
    dst->y = 2.0f * b.y * d - a.y;
    dst->z = 2.0f * b.z * d - a.z;
    VECNormalize(dst, dst)
}

void C_QUATMtx(Quaternion *r, const Mtx m)
{
    s32 next[3] = { 1, 2, 0 };
    f32 q[3];
    f32 tr, s;
    s32 i, j, k;

    tr = m[0][0] + m[1][1] + m[2][2];
    if (tr > 0.0f) {
        s = sqrtf(tr + 1.0f);
        r->w = s * 0.5f;
        s = 0.5f / s;
        r->x = (m[1][2] - m[2][1]) * s;
        r->y = (m[2][0] - m[0][2]) * s;
        r->z = (m[0][1] - m[1][0]) * s;
    } else {
        i = 0;
        if (m[1][1] > m[0][0]) {
            i = 1;
        }
        if (m[2][2] > m[i][i]) {
            i = 2;
        }
        j = next[i];
        k = next[j];
        s = sqrtf(m[i][i] - (m[j][j] + m[k][k]) + 1.0f);
        q[i] = s * 0.5f;
        if (s != 0.0f) {
            s = 0.5f / s;
        }
        r->w = (m[j][k] - m[k][j]) * s;
        q[j] = (m[j][i] + m[i][j]) * s;
        q[k] = (m[k][i] + m[i][k]) * s;
        r->x = q[0];
        r->y = q[1];
        r->z = q[2];
    }
}

void C_QUATSlerp(const Quaternion *p, const Quaternion *q, Quaternion *r, f32 t)
{
    f32 c, th, s, tp, tq;

    tq = 1.0f;
    c = p->x * q->x + p->y * q->y + p->z * q->z + p->w * q->w;
    if (c < 0.0f) {
        c = -c;
        tq = -tq;
    }
    if (c <= 0.99999f) {
        th = acosf(c);
        s = Vu0Sinf(th);
        tp = Vu0Sinf((1.0f - t) * th) / s;
        tq *= Vu0Sinf(t * th) / s;
    } else {
        tp = 1.0f - t;
        tq *= t;
    }
    r->x = tp * p->x + tq * q->x;
    r->y = tp * p->y + tq * q->y;
    r->z = tp * p->z + tq * q->z;
    r->w = tp * p->w + tq * q->w;
}

void PSMTX44MultVec(const Mtx m, const Vec *src, Vec *dst)
{
    asm("lqc2 vf20, 0(%1)\n"
        "vmove.w vf20, vf0\n"
        "lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "lqc2 vf24, 0x30(%0)\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf25, vf24, vf20w\n"
        "sqc2 vf25, 0(%2)"
        : : "r"(m), "r"(src), "r"(dst) : "memory");
}

}

/* The series are good from -PI/2 to PI/2. */
f32 Vu0Sinf(f32 x)
{
    static const Vec c = { 2.60190291e-06f, -0.00019807418f, 0.00833302457f, -0.166666552f };

    if (x > PI / 2) {
        x -= (s32)(x / (2 * PI)) * (2 * PI);
        if (x > PI * 3 / 2) {
            x -= 2 * PI;
        }
        if (x > PI / 2) {
            x = PI - x;
        }
    } else if (x < -PI / 2) {
        x -= (s32)(x / (2 * PI)) * (2 * PI);
        if (x < -PI * 3 / 2) {
            x += 2 * PI;
        }
        if (x < -PI / 2) {
            x = -PI - x;
        }
    }
    return SinSeries(x, &c.x);
}

f32 Vu0Cosf(f32 x)
{
    static const Vec c = { 2.4801588e-05f, -0.00138888892f, 0.0416666679f, -0.5f };
    s32 neg = 0;

    MAKE_ABS(x);
    if (x > 2 * PI) {
        x -= (s32)(x / (2 * PI)) * (2 * PI);
    }
    if (x > PI) {
        x = 2 * PI - x;
    }
    if (x > PI / 2) {
        x = PI - x;
        neg = 1;
    }
    x = CosSeries(x, &c.x);
    if (neg) {
        x = -x;
    }
    return x;
}

f32 Vu0Tanf(f32 x)
{
    f32 s, c;

    if (x != 0.0f) {
        c = Vu0Cosf(x);
        s = Vu0Sinf(x);
    } else {
        s = 0.0f;
        c = 1.0f;
    }
    return DivideBy(c, s);
}

f32 Vu0Atan2f(f32 y, f32 x)
{
    static const Vec c[3] = {
        { 0.999999344f, -0.333298564f, 0.199465364f, -0.139085338f },
        { 0.0964200422f, -0.055909887f, 0.0218612291f, -0.00405405788f },
        { PI / 4 },
    };
    f32 ax = x;
    f32 ay = y;
    f32 r;

    MAKE_ABS(ax);
    MAKE_ABS(ay);

    if (ax < 0.00001f) {
        if (ay < 0.00001f) {
            return 0.0f;
        }
        if (y < 0.0f) {
            return -PI / 2;
        }
        return PI / 2;
    }
    if (ay < 0.00001f) {
        if (x < 0.0f) {
            if (y < 0.0f) {
                return -PI;
            }
            return PI;
        }
        return 0.0f;
    }
    r = AtanSeries(ax, ay, &c[0].x);
    if (x < 0.0f) {
        if (y < 0.0f) {
            r = r - PI;
        } else {
            r = PI - r;
        }
    } else if (y < 0.0f) {
        r = -r;
    }
    return r;
}
