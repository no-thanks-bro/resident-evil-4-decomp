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

/* The same without a wait behind it. */
inline void LoadScreenMatrix(const Mtx m)
{
    asm("lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "lqc2 vf24, 0x30(%0)"
        : : "r"(m));
}

/* A point on the screen: divided by its depth, in 1/16 of a pixel */
inline void ScreenPoint(const Vec *view, int *scr)
{
    asm("lqc2 vf20, 0(%0)\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf30, vf24, vf20w\n"
        "vdiv Q, vf0w, vf30w\n"
        "vwaitq\n"
        "vmulq.xyzw vf30, vf30, Q\n"
        "vftoi4.xyzw vf30, vf30\n"
        "sqc2 vf30, 0(%1)"
        : : "r"(view), "r"(scr) : "memory");
}

/* With its place in the picture, which is divided by the depth too */
inline void ScreenPoint(const Vec *view, Vec *st, int *scr)
{
    asm("lqc2 vf20, 0(%0)\n"
        "lqc2 vf31, 0(%1)\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf30, vf24, vf20w\n"
        "vdiv Q, vf0w, vf30w\n"
        "vwaitq\n"
        "vmulq.xyzw vf30, vf30, Q\n"
        "vmulq.xyzw vf31, vf31, Q\n"
        "vftoi4.xyzw vf30, vf30\n"
        "sqc2 vf30, 0(%2)\n"
        "sqc2 vf31, 0(%1)"
        : : "r"(view), "r"(st), "r"(scr) : "memory");
}

/* Two matrices: view in vf21 to vf24, clip in vf25 to vf28 */
inline void LoadClipMatrices(const Mtx view, const Mtx clip)
{
    asm("lqc2 vf21, 0x00(%0)\n"
        "lqc2 vf22, 0x10(%0)\n"
        "lqc2 vf23, 0x20(%0)\n"
        "lqc2 vf24, 0x30(%0)\n"
        "lqc2 vf25, 0x00(%1)\n"
        "lqc2 vf26, 0x10(%1)\n"
        "lqc2 vf27, 0x20(%1)\n"
        "lqc2 vf28, 0x30(%1)"
        : : "r"(view), "r"(clip));
}

/* A point as the camera sees it, and in the volume that is cut */
inline void ClipPoint(const Vec *src, Vec *view, Vec *clip)
{
    asm("lqc2 vf20, 0(%1)\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf30, vf24, vf20w\n"
        "vmulax.xyzw ACC, vf25, vf30x\n"
        "vmadday.xyzw ACC, vf26, vf30y\n"
        "vmaddaz.xyzw ACC, vf27, vf30z\n"
        "vmaddw.xyzw vf31, vf28, vf30w\n"
        "sqc2 vf30, %0\n"
        "sqc2 vf31, 0(%2)"
        : "=m"(*view) : "r"(src), "r"(clip) : "memory");
}

/* The sides of the volume that two points are beyond: six bits for b, above them six for a */
inline u32 ClipFlags(const Vec *a, const Vec *b)
{
    register u32 flags;
    asm("lqc2 vf20, 0(%1)\n"
        "lqc2 vf21, 0(%2)\n"
        "vclipw.xyz vf20, vf20w\n"
        "vclipw.xyz vf21, vf21w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2.ni %0, vi18"
        : "=r"(flags) : "r"(a), "r"(b));
    return flags;
}

/* out = pos + x * a + y * b, in x and y */
inline void AddSteps(const Vec *pos, const Vec *a, const Vec *b, f32 x, f32 y, Vec *out)
{
    asm("lqc2 vf20, 0(%0)\n"
        "lqc2 vf21, 0(%1)\n"
        "lqc2 vf22, 0(%2)\n"
        "mfc1 $8, %3\n"
        "mfc1 $9, %4\n"
        "qmtc2.ni $8, vf30\n"
        "qmtc2.ni $9, vf31\n"
        "vmulx.xy vf23, vf21, vf30x\n"
        "vmulx.xy vf24, vf22, vf31x\n"
        "vadd.xy vf20, vf20, vf23\n"
        "vadd.xy vf20, vf20, vf24\n"
        "sqc2 vf20, 0(%5)"
        : : "r"(pos), "r"(a), "r"(b), "f"(x), "f"(y), "r"(out) : "$8", "$9", "memory");
}

/* The length of (x, y) times scale */
inline void SetLength2(f32 *len, f32 x, f32 y, f32 scale)
{
    asm("pextlw $8, %2, %1\n"
        "qmtc2.ni $8, vf20\n"
        "vmul.xy vf21, vf20, vf20\n"
        "vaddy.x vf21, vf21, vf21y\n"
        "vsqrt Q, vf21x\n"
        "qmtc2.ni %3, vf20\n"
        "vwaitq\n"
        "vmulq.x vf22, vf20, Q\n"
        "qmfc2.ni $8, vf22\n"
        "sw $8, %0"
        : "=m"(*len) : "r"(x), "r"(y), "r"(scale) : "$8");
}

/* Points on the screen: divided by their depth, in 1/16 of a pixel. Stops at the first one that lies beside the
   screen and returns the sides it is beyond. */
inline u32 ScreenPoints(const Vec *view, int (*scr)[4], int num, const Mtx clip, const Mtx proj)
{
    register u32 flags;
    asm("lqc2 vf21, 0x00(%6)\n"
        "lqc2 vf22, 0x10(%6)\n"
        "lqc2 vf23, 0x20(%6)\n"
        "lqc2 vf24, 0x30(%6)\n"
        "lqc2 vf25, 0x00(%7)\n"
        "lqc2 vf26, 0x10(%7)\n"
        "lqc2 vf27, 0x20(%7)\n"
        "lqc2 vf28, 0x30(%7)\n"
        "addiu $9, $0, 0x3F\n"
        "add $10, $0, %3\n"
        "0:\n"
        "lqc2 vf20, 0(%1)\n"
        "vmulax.xyzw ACC, vf25, vf20x\n"
        "vmadday.xyzw ACC, vf26, vf20y\n"
        "vmaddaz.xyzw ACC, vf27, vf20z\n"
        "vmaddw.xyzw vf30, vf28, vf20w\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf31, vf24, vf20w\n"
        "vdiv Q, vf0w, vf30w\n"
        "vclipw.xyz vf31, vf31w\n"
        "vwaitq\n"
        "vmulq.xyzw vf30, vf30, Q\n"
        "vmulq.xyzw vf29, vf29, Q\n"
        "vftoi4.xyzw vf30, vf30\n"
        "cfc2.ni $8, vi18\n"
        "and %0, $9, $8\n"
        "sqc2 vf30, 0(%2)\n"
        "addi %1, %1, 0x10\n"
        "addi %2, %2, 0x10\n"
        "bnez %0, 1f\n"
        "vnop\n"
        "addi $10, $10, -1\n"
        "bnez $10, 0b\n"
        "vnop\n"
        "1:"
        : "=&r"(flags), "=r"(view), "=r"(scr) : "r"(num), "1"(view), "2"(scr), "r"(clip), "r"(proj) : "$8", "$9", "$10", "memory");
    return flags;
}

/* The same with their places in the picture, which are divided by the depth too */
inline u32 ScreenPointsST(const Vec *view, Vec *st, int (*scr)[4], int num, const Mtx clip, const Mtx proj)
{
    register u32 flags;
    asm("lqc2 vf21, 0x00(%8)\n"
        "lqc2 vf22, 0x10(%8)\n"
        "lqc2 vf23, 0x20(%8)\n"
        "lqc2 vf24, 0x30(%8)\n"
        "lqc2 vf25, 0x00(%9)\n"
        "lqc2 vf26, 0x10(%9)\n"
        "lqc2 vf27, 0x20(%9)\n"
        "lqc2 vf28, 0x30(%9)\n"
        "addiu $9, $0, 0x3F\n"
        "add $10, $0, %4\n"
        "0:\n"
        "lqc2 vf20, 0(%1)\n"
        "lqc2 vf29, 0(%2)\n"
        "vmulax.xyzw ACC, vf25, vf20x\n"
        "vmadday.xyzw ACC, vf26, vf20y\n"
        "vmaddaz.xyzw ACC, vf27, vf20z\n"
        "vmaddw.xyzw vf30, vf28, vf20w\n"
        "vmulax.xyzw ACC, vf21, vf20x\n"
        "vmadday.xyzw ACC, vf22, vf20y\n"
        "vmaddaz.xyzw ACC, vf23, vf20z\n"
        "vmaddw.xyzw vf31, vf24, vf20w\n"
        "vdiv Q, vf0w, vf30w\n"
        "vclipw.xyz vf31, vf31w\n"
        "vwaitq\n"
        "vmulq.xyzw vf30, vf30, Q\n"
        "vmulq.xyzw vf29, vf29, Q\n"
        "vftoi4.xyzw vf30, vf30\n"
        "cfc2.ni $8, vi18\n"
        "and %0, $9, $8\n"
        "sqc2 vf30, 0(%3)\n"
        "sqc2 vf29, 0(%2)\n"
        "addi %1, %1, 0x10\n"
        "addi %3, %3, 0x10\n"
        "addi %2, %2, 0x10\n"
        "bnez %0, 1f\n"
        "vnop\n"
        "addi $10, $10, -1\n"
        "bnez $10, 0b\n"
        "vnop\n"
        "1:"
        : "=&r"(flags), "=r"(view), "=r"(st), "=r"(scr) : "r"(num), "1"(view), "2"(st), "3"(scr), "r"(clip), "r"(proj) : "$8", "$9", "$10", "memory");
    return flags;
}

#endif
