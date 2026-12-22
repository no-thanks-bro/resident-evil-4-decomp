/* Series for sine, cosine and arc tangent, and the camera matrix, for the vector unit of the PS2. */
#ifndef VU0PS2MTX_H
#define VU0PS2MTX_H

#include "types.h"
#include "vec.h"

/* x becomes its absolute value. */
#define MAKE_ABS(x) asm volatile("abs.s %0, %0" : "=f"(x) : "0"(x))

/* Sets all of a matrix to 0. */
inline void MTXClear(Mtx m)
{
    asm("sq $0, 0x00(%0)\n"
        "sq $0, 0x10(%0)\n"
        "sq $0, 0x20(%0)\n"
        "sq $0, 0x30(%0)"
        : : "r"(m) : "memory");
}

/* x + c[3] x^3 + c[2] x^5 + c[1] x^7 + c[0] x^9 */
inline f32 SinSeries(f32 x, const f32 *c)
{
    register f32 r;
    asm volatile("mfc1 $8, %1\n"
        "qmtc2.ni $8, vf22\n"
        "lqc2 vf21, 0(%2)\n"
        "vmr32.w vf22, vf22\n"
        "vaddx.x vf20, vf0, vf22x\n"
        "vmul.x vf22, vf22, vf22\n"
        "vmulx.yzw vf20, vf20, vf0x\n"
        "vmulw.xyzw vf23, vf21, vf22w\n"
        "vmulx.xyzw vf23, vf23, vf22x\n"
        "vmulx.xyz vf23, vf23, vf22x\n"
        "vaddw.x vf20, vf20, vf23w\n"
        "vmulx.xy vf23, vf23, vf22x\n"
        "vaddz.x vf20, vf20, vf23z\n"
        "vmulx.x vf23, vf23, vf22x\n"
        "vaddy.x vf20, vf20, vf23y\n"
        "vaddx.x vf20, vf20, vf23x\n"
        "qmfc2.ni $8, vf20\n"
        "mtc1 $8, %0"
        : "=&f"(r) : "f"(x), "r"(c) : "$8");
    return r;
}

/* 1 + c[3] x^2 + c[2] x^4 + c[1] x^6 + c[0] x^8 */
inline f32 CosSeries(f32 x, const f32 *c)
{
    register f32 r;
    asm volatile("mfc1 $8, %1\n"
        "qmtc2.ni $8, vf22\n"
        "vaddw.x vf20, vf0, vf0w\n"
        "vmul.x vf22, vf22, vf22\n"
        "lqc2 vf21, 0(%2)\n"
        "vmulx.xyzw vf23, vf21, vf22x\n"
        "vaddw.x vf20, vf20, vf23w\n"
        "vmulx.xyz vf23, vf23, vf22x\n"
        "vaddz.x vf20, vf20, vf23z\n"
        "vmulx.xy vf23, vf23, vf22x\n"
        "vaddy.x vf20, vf20, vf23y\n"
        "vmulx.x vf23, vf23, vf22x\n"
        "vaddx.x vf20, vf20, vf23x\n"
        "qmfc2.ni $8, vf20\n"
        "mtc1 $8, %0"
        : "=&f"(r) : "f"(x), "r"(c) : "$8");
    return r;
}

/* b / a */
inline f32 DivideBy(f32 a, f32 b)
{
    register f32 r;
    asm volatile("mfc1 $8, %1\n"
        "mfc1 $9, %2\n"
        "qmtc2.ni $8, vf20\n"
        "qmtc2.ni $9, vf21\n"
        "vdiv Q, vf0w, vf20x\n"
        "vwaitq\n"
        "vmulq.x vf21, vf21, Q\n"
        "qmfc2.ni $8, vf21\n"
        "mtc1 $8, %0"
        : "=&f"(r) : "f"(a), "f"(b) : "$8", "$9");
    return r;
}

/* The arc tangent of y / x for positive x and y: a series in (y - x) / (x + y) plus c[8]. */
inline f32 AtanSeries(f32 x, f32 y, const f32 *c)
{
    register f32 r;
    asm volatile("mfc1 $8, %1\n"
        "mfc1 $9, %2\n"
        "lqc2 vf4, 0(%3)\n"
        "lqc2 vf5, 0x10(%3)\n"
        "lqc2 vf6, 0x20(%3)\n"
        "qmtc2.ni $8, vf7\n"
        "qmtc2.ni $9, vf8\n"
        "vadd.x vf9, vf7, vf8\n"
        "vsub.x vf8, vf8, vf7\n"
        "vdiv Q, vf8x, vf9x\n"
        "vwaitq\n"
        "vaddq.x vf7, vf0, Q\n"
        "vmul.x vf8, vf7, vf7\n"
        "vmulax.x ACC, vf7, vf4x\n"
        "vmul.x vf7, vf7, vf8\n"
        "vmadday.x ACC, vf7, vf4y\n"
        "vmul.x vf7, vf7, vf8\n"
        "vmaddaz.x ACC, vf7, vf4z\n"
        "vmul.x vf7, vf7, vf8\n"
        "vmaddaw.x ACC, vf7, vf4w\n"
        "vmul.x vf7, vf7, vf8\n"
        "vmaddax.x ACC, vf7, vf5x\n"
        "vmul.x vf7, vf7, vf8\n"
        "vmadday.x ACC, vf7, vf5y\n"
        "vmul.x vf7, vf7, vf8\n"
        "vmaddaz.x ACC, vf7, vf5z\n"
        "vmul.x vf7, vf7, vf8\n"
        "vmaddaw.x ACC, vf7, vf5w\n"
        "vmaddw.x vf7, vf6, vf0w\n"
        "qmfc2.ni $8, vf7\n"
        "mtc1 $8, %0"
        : "=&f"(r) : "f"(x), "f"(y), "r"(c) : "$8", "$9");
    return r;
}

/* The matrix of a camera: axes from the direction to the target and the up vector, and its position. */
inline void LookAtAxes(Mtx m, const Vec *pos, const Vec *target, const Vec *up)
{
    asm volatile("lqc2 vf20, 0(%1)\n"
        "lqc2 vf21, 0(%2)\n"
        "vsub.xyzw vf23, vf20, vf21\n"
        "vmul.xyz vf22, vf23, vf23\n"
        "vaddy.x vf22, vf22, vf22y\n"
        "vaddz.x vf22, vf22, vf22z\n"
        "vrsqrt Q, vf0w, vf22x\n"
        "lqc2 vf22, 0(%3)\n"
        "vmul.xyzw vf26, vf0, vf0\n"
        "vwaitq\n"
        "vmulq.xyz vf23, vf23, Q\n"
        "vopmula.xyz ACC, vf22, vf23\n"
        "vopmsub.xyz vf24, vf23, vf22\n"
        "vsub.w vf24, vf24, vf24\n"
        "vmul.xyz vf25, vf24, vf24\n"
        "vaddy.x vf25, vf25, vf25y\n"
        "vaddz.x vf25, vf25, vf25z\n"
        "vrsqrt Q, vf0w, vf25x\n"
        "vadd.xyz vf26, vf26, vf20\n"
        "vwaitq\n"
        "vmulq.xyz vf24, vf24, Q\n"
        "vopmula.xyz ACC, vf23, vf24\n"
        "vopmsub.xyz vf25, vf24, vf23\n"
        "vsub.w vf25, vf25, vf25\n"
        "sqc2 vf24, 0(%0)\n"
        "sqc2 vf25, 0x10(%0)\n"
        "sqc2 vf23, 0x20(%0)\n"
        "sqc2 vf26, 0x30(%0)"
        : : "r"(m), "r"(pos), "r"(target), "r"(up) : "memory");
}

#endif
