/* Part of the rotation matrices of math.cpp for the vector unit of the PS2. */
#ifndef VU0ROT_H
#define VU0ROT_H

#include "types.h"
#include "vec.h"

/* The last row: 0, 0, 0, 1. */
inline void SetLastRow(Mtx m)
{
    asm("sqc2 vf0, 0x30(%0)" : : "r"(m) : "memory");
}

#endif
