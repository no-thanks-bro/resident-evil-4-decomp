#ifndef PAD_H
#define PAD_H

#include "types.h"

struct VIB_INFO {
    s32 field_0x00;                  /* 0x00 ? */
    u8 field_0x04[0x6];              /* 0x04 */
    u8 field_0x0a;                   /* 0x0A ? */
    u8 field_0x0b;                   /* 0x0B ? */
    /* size 0xC or more */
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
