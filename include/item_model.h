#ifndef ITEM_MODEL_H
#define ITEM_MODEL_H

#include "types.h"

class cItmSys {
public:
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
