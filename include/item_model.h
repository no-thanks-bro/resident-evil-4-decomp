#ifndef ITEM_MODEL_H
#define ITEM_MODEL_H

#include "types.h"

class cItmSys {
public:
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C ? */
    /* size 0x10 or more */

    void WorkClear();
    void Init();
    int DataLoad(u32);
    int ItmRegist(u32, u32, u8);
    int GetBinAddr(u8, u32*);
    int GetTplAddr(u8, u32*);
};

void ItemModelInit();
void ItemModelRoomInit();
void ItemModelDataLoad(u32);
int ItemGetBinAddr(u8, u32*);
int ItemGetTplAddr(u8, u32*);
int ItemGetBinTplAddr(u8, u32*, u32*);

#endif
