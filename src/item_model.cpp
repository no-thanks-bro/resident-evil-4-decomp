#include "item_model.h"
#include "main_mem.h"
#include "new.h"

/* The file: three offsets from its start. The two address tables hold offsets from their own start. */
struct ITEM_MODEL_FILE {
    u32 num;
    u32 id_offset;  /* 0x4 */
    u32 bin_offset; /* 0x8 */
    u32 tpl_offset; /* 0xC */
};

struct ITEM_MODEL_ID {
    u8 id;
    u8 field_0x01[7];
};

struct ITEM_MODEL_ID_TABLE {
    u32 num;
    ITEM_MODEL_ID item[1];
};

struct ITEM_MODEL_OFFSET_TABLE {
    u32 num;
    u32 offset[1];
};

static cItmSys* pItmSys;

void ItemModelInit()
{
    ItemModelRoomInit();
}

void ItemModelRoomInit()
{
    pItmSys = (cItmSys*)mem_alloc(sizeof(cItmSys), NULL, 0, true, 13, 16);
    pItmSys->Init();
}

void ItemModelDataLoad(u32 addr)
{
    pItmSys->DataLoad(addr);
}

int ItemGetBinAddr(u8 id, u32* addr)
{
    return pItmSys->GetBinAddr(id, addr);
}

int ItemGetTplAddr(u8 id, u32* addr)
{
    return pItmSys->GetTplAddr(id, addr);
}

int ItemGetBinTplAddr(u8 id, u32* bin, u32* tpl)
{
    if (!ItemGetBinAddr(id, bin)) {
        return 0;
    }
    return ItemGetTplAddr(id, tpl) != 0;
}

void cItmSys::WorkClear()
{
    for (u32 i = 0; i < 256; i++) {
        work[i].bin = 0;
        work[i].tpl = 0;
    }
}

void cItmSys::Init()
{
    WorkClear();
}

int cItmSys::DataLoad(u32 addr)
{
    ITEM_MODEL_FILE* file = (ITEM_MODEL_FILE*)addr;
    ITEM_MODEL_ID_TABLE* id = (ITEM_MODEL_ID_TABLE*)(addr + file->id_offset);
    ITEM_MODEL_OFFSET_TABLE* bin = (ITEM_MODEL_OFFSET_TABLE*)(addr + file->bin_offset);
    ITEM_MODEL_OFFSET_TABLE* tpl = (ITEM_MODEL_OFFSET_TABLE*)(addr + file->tpl_offset);

    for (u32 i = 0; i < id->num; i++) {
        u8 no = id->item[i].id;
        pItmSys->ItmRegist((u32)bin + bin->offset[i], (u32)tpl + tpl->offset[i], no);
    }
    return 1;
}

int cItmSys::ItmRegist(u32 bin, u32 tpl, u8 id)
{
    work[id].bin = bin;
    work[id].tpl = tpl;
    return 1;
}

int cItmSys::GetBinAddr(u8 id, u32* addr)
{
    *addr = work[id].bin;
    return *addr != 0;
}

int cItmSys::GetTplAddr(u8 id, u32* addr)
{
    *addr = work[id].tpl;
    return *addr != 0;
}
