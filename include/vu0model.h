/* The matrices of the parts of a model, for the vector unit of the PS2. */
#ifndef VU0MODEL_H
#define VU0MODEL_H

#include "types.h"
#include "vec.h"

/* older = old; old = now */
inline void ShiftVec(Vec &older, Vec &old, const Vec &now)
{
    asm("lqc2 vf28, 0(%1)\n"
        "lqc2 vf29, 0(%2)\n"
        "sqc2 vf28, 0(%0)\n"
        "sqc2 vf29, 0(%1)"
        : : "r"(&older), "r"(&old), "r"(&now) : "memory");
}

/* ab = a * t + b * (1 - t) */
inline void LerpVec(const Vec *a, const Vec *b, Vec *ab, register f32 t)
{
    asm("lqc2 vf20, %1\n"
        "lqc2 vf21, %2\n"
        "qmtc2.ni %3, vf22\n"
        "vsubx.w vf23, vf0, vf22x\n"
        "vmulax.xyz ACC, vf20, vf22x\n"
        "vmaddw.xyz vf20, vf21, vf23w\n"
        "sqc2 vf20, %0"
        : "=m"(*ab) : "m"(*a), "m"(*b), "r"(t));
}

#endif
