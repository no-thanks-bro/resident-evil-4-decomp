#ifndef R22C_H
#define R22C_H

#include "types.h"
#include "vec.h"

/* What is hit on the wall of the shooting range. */
enum R22C_EFF_TYPE {
    R22C_EFF_TYPE_0,
    R22C_EFF_TYPE_1,
    R22C_EFF_TYPE_2,
    R22C_EFF_TYPE_3,
    R22C_EFF_TYPE_4,
    R22C_EFF_TYPE_5,
    R22C_EFF_TYPE_6,
};

void R22cHitMark(int type, int part, tagVec& pos, bool down, int time);
void R22cHitEffect(R22C_EFF_TYPE type);

#endif
