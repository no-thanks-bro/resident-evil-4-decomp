#ifndef PAD_H
#define PAD_H

#include "types.h"

struct VIB_INFO {
};

void PadInit();
void PadRead();
void KeyStop(u64);
void KeyClear(u64);
void VibControl();
void VibSet(u32, u32, u32, u32);
void VibSetDataCore(VIB_INFO*, u32);
void VibSetData(u32, u32, u32);
void VibSetClear();
void VibSetClearType(u32);

#endif
