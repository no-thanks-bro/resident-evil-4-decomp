#ifndef ITEM_MODEL_H
#define ITEM_MODEL_H

#include "types.h"

/* The models of the items: a model and its textures for each item number. */
class cItmSys {
public:
    struct ITM_WORK {
        u32 bin;
        u32 tpl;
    };

    ITM_WORK work[256]; /* 0x000 */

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
