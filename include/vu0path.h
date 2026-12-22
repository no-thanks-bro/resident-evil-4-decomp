/* Sums of matrices with weights, for the vector unit of the PS2. */
#ifndef VU0PATH_H
#define VU0PATH_H

#include "types.h"
#include "vec.h"

/* a_sum += a * weight; b_sum += b * weight. Only the three axes of the sums are written, and the first
   row of each is what all three are added to. */
inline void AddWeightedMatrices(Mtx a_sum, const Mtx a, Mtx b_sum, const Mtx b, f32 weight)
{
    asm("mfc1 $8, %4\n"
        "lqc2 vf20, 0(%1)\n"
        "lqc2 vf21, 0x10(%1)\n"
        "lqc2 vf22, 0x20(%1)\n"
        "lqc2 vf23, 0(%3)\n"
        "lqc2 vf24, 0x10(%3)\n"
        "lqc2 vf25, 0x20(%3)\n"
        "qmtc2.ni $8, vf26\n"
        "lqc2 vf14, 0(%0)\n"
        "lqc2 vf15, 0(%0)\n"
        "lqc2 vf16, 0(%0)\n"
        "lqc2 vf17, 0(%2)\n"
        "lqc2 vf18, 0(%2)\n"
        "lqc2 vf19, 0(%2)\n"
        "vmulx.xyzw vf20, vf20, vf26x\n"
        "vmulx.xyzw vf21, vf21, vf26x\n"
        "vmulx.xyzw vf22, vf22, vf26x\n"
        "vmulx.xyzw vf23, vf23, vf26x\n"
        "vmulx.xyzw vf24, vf24, vf26x\n"
        "vmulx.xyzw vf25, vf25, vf26x\n"
        "vadd.xyzw vf14, vf14, vf20\n"
        "vadd.xyzw vf15, vf15, vf21\n"
        "vadd.xyzw vf16, vf16, vf22\n"
        "vadd.xyzw vf17, vf17, vf23\n"
        "vadd.xyzw vf18, vf18, vf24\n"
        "vadd.xyzw vf19, vf19, vf25\n"
        "sqc2 vf14, 0(%0)\n"
        "sqc2 vf15, 0x10(%0)\n"
        "sqc2 vf16, 0x20(%0)\n"
        "sqc2 vf17, 0(%2)\n"
        "sqc2 vf18, 0x10(%2)\n"
        "sqc2 vf19, 0x20(%2)"
        : : "r"(a_sum), "r"(a), "r"(b_sum), "r"(b), "f"(weight) : "$8", "memory");
}

#endif
