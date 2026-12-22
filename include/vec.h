#ifndef VEC_H
#define VEC_H

#include "types.h"

/* A point or a direction. Vec, the type to declare one with, lies on a 16 byte boundary for the
   vector unit; the struct itself has the alignment of a float, and is copied as such. */
typedef struct tagVec {
    float x;
    float y;
    float z;
    float w;
} Vec __attribute__((aligned(16)));

/* One row for each axis, then the position. */
typedef float Mtx[4][4];

struct tagVEC {
    float x;
    float y;
    float z;
    float w;
};

#endif
