#ifndef ESP_H
#define ESP_H

#include "types.h"

class cEsp;

void EspDummyTrans(cEsp*);
void EspFuncTblInit();
void EspFuncTblSet(u8, cEsp*(*)(), void (*)(cEsp*));
int ESP_IsActive(cEsp*);

#endif
