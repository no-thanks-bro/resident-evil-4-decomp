#ifndef RND_H
#define RND_H

#include "types.h"

void RndInit(u16);
extern u16 Random;

u8 Rnd();
float fRand0_1();
float fRand1_1();
float fRandSeed0_1(u32*);
float fRandSeed1_1(u32*);

#endif
