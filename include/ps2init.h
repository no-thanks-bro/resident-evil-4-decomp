#ifndef PS2INIT_H
#define PS2INIT_H

#include "types.h"

void InitSystem();
void DmaInit();
void InitGraphics();
void ClearVRAM(u8 r, u8 g, u8 b, u8 a);

#endif
