/* Constants that every file of the game has: files compiled without optimisation keep them in .rodata, in this
   order. The names are ours. */
#ifndef ANGLE_H
#define ANGLE_H

#include "types.h"

const f32 PI = 3.14159265f;
const f32 PI_X_2 = 6.28318531f;
const f32 PI_1_2 = 1.57079633f;
const f32 PI_3_2 = 4.71238898f;
const f32 DEG_TO_RAD = 0.0174532925f;

const f32 ANGLE_45 = 0.785398163f;
const f32 ANGLE_90 = 1.57079633f;
const f32 ANGLE_180 = 3.14159265f;
const f32 ANGLE_360 = 6.28318531f;

const int CONST_100 = 0x100;    // meaning not known

#endif
