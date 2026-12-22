#ifndef PS2PAD_H
#define PS2PAD_H

#include "types.h"


extern "C" {
void PADInit();
void PADRead();
void PADClamp();
void PADControlMotor();
void PADReset();
void PADRecalibrate();
void PADSetAnalogMode();
}

#endif
