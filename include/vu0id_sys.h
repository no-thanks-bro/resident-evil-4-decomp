/* The corners of the net of a shimmer: vector unit code of id_sys. */
#ifndef VU0ID_SYS_H
#define VU0ID_SYS_H

#include "types.h"
#include "vec.h"

/* The matrix from the picture to the screen, in vf26 to vf29 */
inline void LoadNetMatrix(const Mtx mat)
{
    asm("lqc2 vf26, 0x00(%0)\n"
        "lqc2 vf27, 0x10(%0)\n"
        "lqc2 vf28, 0x20(%0)\n"
        "lqc2 vf29, 0x30(%0)"
        : : "r"(mat));
}

/* A point on the screen: divided by its depth, in 1/16 of a pixel */
inline void NetPoint(const Vec* pos, int* scr)
{
    register const Vec* from = pos;
    register int* to = scr;
    asm("lqc2 vf20, 0(%0)\n"
        "vmulax.xyzw ACC, vf26, vf20x\n"
        "vmadday.xyzw ACC, vf27, vf20y\n"
        "vmaddaz.xyzw ACC, vf28, vf20z\n"
        "vmaddw.xyzw vf30, vf29, vf20w\n"
        "vdiv Q, vf0w, vf30w\n"
        "vwaitq\n"
        "vmulq.xyzw vf30, vf30, Q\n"
        "vftoi4.xyzw vf30, vf30\n"
        "sqc2 vf30, 0(%1)"
        : : "r"(from), "r"(to) : "memory");
}

#endif
