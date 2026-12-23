/* Many points with the same matrix, for the vector unit of the PS2: the matrix stays in vf21 to vf24. */
#ifndef VU0ESP_H
#define VU0ESP_H

#include "types.h"
#include "vec.h"

inline void LoadPointMatrix(const Mtx m)
{
    asm("lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "lqc2 vf24, 0x30(%0)\n"
        "vnop"
        : : "r"(m));
}

inline void MultPoint(const Vec *src, Vec *dst)
{
    asm("lqc2 vf20, 0(%0)\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf25, vf24, vf20w\n"
        "sqc2 vf25, 0(%1)\n"
        "vnop"
        : : "r"(src), "r"(dst) : "memory");
}

#endif
