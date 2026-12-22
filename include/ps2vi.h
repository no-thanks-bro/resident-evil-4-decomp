#ifndef PS2VI_H
#define PS2VI_H

#include "types.h"


extern "C" {
void VIWaitForRetrace();
void VIInit();
void VIFlush();
void VIConfigure(void* mode);
void VISetBlack(int black);
}

#endif
