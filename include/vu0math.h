/* The vector functions, and small functions for numbers that the compiler has no instruction for. */
#ifndef VU0MATH_H
#define VU0MATH_H

#include "types.h"
#include "vec.h"
#include "vu0vec.h"

/* Sets the position of a matrix. */
inline void TransMatrix(Mtx m, const Vec &pos)
{
    asm("lqc2 vf28, 0(%1)\n"
        "vmove.w vf28, vf0\n"
        "sqc2 vf28, 0x30(%0)"
        : : "r"(m), "r"(&pos) : "memory");
}

inline f32 ABSF(register f32 x)
{
    asm("abs.s %0, %1" : "=&f"(x) : "f"(x) : "memory");
    return x;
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

/* sqrt without the test for a negative number that the compiler adds */
inline f32 FpuSqrt(f32 x)
{
    register f32 r;
    asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#endif
