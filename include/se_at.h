#ifndef SE_AT_H
#define SE_AT_H

#include "types.h"

void SeAtInit();
void SeAtCheck();
int SeAtSetOnOff(u32, u8);
int GetSeAtPtr(u32);
int SeAtSndCall(u32);

#endif
