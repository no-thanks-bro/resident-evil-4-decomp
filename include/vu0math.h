/* Vector and matrix functions of the GameCube library, for the vector unit of the PS2.
   A Vec lies on a 16 byte boundary; its fourth word is set to 1 (or 0) by these functions. */
#ifndef VU0MATH_H
#define VU0MATH_H

#include "types.h"
#include "vec.h"

extern "C" {

inline void PSMTXIdentity(Mtx m)
{
    asm("qmfc2.ni $8, vf0\n"
        "pextuw $9, $0, $8\n"
        "prot3w $10, $9\n"
        "prot3w $11, $10\n"
        "sq $8, 0x30(%0)\n"
        "sq $9, 0x20(%0)\n"
        "sq $10, 0x10(%0)\n"
        "sq $11, 0(%0)"
        : : "r"(m) : "$8", "$9", "$10", "$11", "memory");
}

inline void PSVECAdd(const Vec *a, const Vec *b, Vec *ab)
{
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %2\n"
        "vadd.xyz vf22, vf20, vf21\n"
        "vmove.w vf22, vf0\n"
        "sqc2 vf22, %0"
        : "=m"(*ab) : "m"(*a), "m"(*b));
}

inline void PSVECSubtract(const Vec *a, const Vec *b, Vec *a_b)
{
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %2\n"
        "vsub.xyz vf22, vf20, vf21\n"
        "vmove.w vf22, vf0\n"
        "sqc2 vf22, %0"
        : "=m"(*a_b) : "m"(*a), "m"(*b));
}

inline void PSVECScale(const Vec *src, Vec *dst, register f32 scale)
{
    asm("lqc2 vf20, %1\n"
        "qmtc2.ni %2, vf21\n"
        "vmulx.xyzw vf22, vf20, vf21x\n"
        "sqc2 vf22, %0"
        : "=m"(*dst) : "m"(*src), "r"(scale));
}

inline f32 PSVECMag(const Vec *v)
{
    register f32 mag;
    asm("lqc2 vf20, %1\n"
        "vmul.xyz vf21, vf20, vf20\n"
        "vaddy.x vf21, vf21, vf21y\n"
        "vaddz.x vf21, vf21, vf21z\n"
        "vsqrt Q, vf21x\n"
        "vwaitq\n"
        "cfc2.ni %0, vi22"
        : "=r"(mag) : "m"(*v));
    return mag;
}

inline f32 PSVECSquareMag(const Vec *v)
{
    register f32 sqmag;
    asm("lqc2 vf20, %1\n"
        "vmul.xyz vf21, vf20, vf20\n"
        "vaddy.x vf21, vf21, vf21y\n"
        "vaddz.x vf21, vf21, vf21z\n"
        "qmfc2.ni %0, vf21"
        : "=r"(sqmag) : "m"(*v));
    return sqmag;
}

inline f32 PSVECDotProduct(const Vec *a, const Vec *b)
{
    register f32 dot;
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %2\n"
        "vmul.xyz vf22, vf20, vf21\n"
        "vaddy.x vf22, vf22, vf22y\n"
        "vaddz.x vf22, vf22, vf22z\n"
        "qmfc2.ni %0, vf22"
        : "=r"(dot) : "m"(*a), "m"(*b));
    return dot;
}

inline void PSVECCrossProduct(const Vec *a, const Vec *b, Vec *axb)
{
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %2\n"
        "vopmula.xyz ACC, vf20, vf21\n"
        "vopmsub.xyz vf22, vf21, vf20\n"
        "vsub.w vf22, vf22, vf22\n"
        "sqc2 vf22, %0"
        : "=m"(*axb) : "m"(*a), "m"(*b));
}

inline f32 PSVECSquareDistance(const Vec *a, const Vec *b)
{
    register f32 sqdist;
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %2\n"
        "vsub.xyz vf22, vf20, vf21\n"
        "vmul.xyz vf22, vf22, vf22\n"
        "vaddy.x vf22, vf22, vf22y\n"
        "vaddz.x vf22, vf22, vf22z\n"
        "qmfc2.ni %0, vf22"
        : "=r"(sqdist) : "m"(*a), "m"(*b));
    return sqdist;
}

inline f32 PSVECDistance(const Vec *a, const Vec *b)
{
    register f32 dist;
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %2\n"
        "vsub.xyz vf22, vf20, vf21\n"
        "vmul.xyz vf22, vf22, vf22\n"
        "vaddy.x vf22, vf22, vf22y\n"
        "vaddz.x vf22, vf22, vf22z\n"
        "vsqrt Q, vf22x\n"
        "vwaitq\n"
        "cfc2.ni %0, vi22"
        : "=r"(dist) : "m"(*a), "m"(*b));
    return dist;
}

}

/* Sets the position of a matrix. */
inline void TransMatrix(Mtx m, const Vec &pos)
{
    asm("lqc2 vf28, 0(%1)\n"
        "vmove.w vf28, vf0\n"
        "sqc2 vf28, 0x30(%0)"
        : : "r"(m), "r"(&pos) : "memory");
}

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
        : "=&f"(ret) : "f"(ang), "r"(&inv_pi), "r"(&pi) : "$8", "$9", "$10", "$f4", "$f6", "$f7", "$f8");
    return ret;
}

inline f32 ABSF(register f32 x)
{
    asm("abs.s %0, %1" : "=&f"(x) : "f"(x) : "memory");
    return x;
}

/* sqrt without the test for a negative number that the compiler adds */
inline f32 FpuSqrt(f32 x)
{
    register f32 r;
    asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#endif
