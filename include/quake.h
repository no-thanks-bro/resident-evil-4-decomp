#ifndef QUAKE_H
#define QUAKE_H

#include "types.h"

void QuakeMove();
void QuakeInit();
void QuakeExec(u32, u32, int, float, u32);
void QuakeKill(u32);

#endif
