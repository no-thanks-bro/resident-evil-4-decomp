#include "eflSpuMap.h"
#include "cselib.h"
#include "libc.h"

enum {
    SPU_TOP = 0x5020,    /* what is in front of it belongs to the system */
    SPU_END = 0x200000,
    EEA_MASK = 0x1FFFF   /* the effect area ends at the end of a block of 128 KB */
};

/* One division of the sound memory */
typedef struct SPU_PAGE {
    u32 size[BANK_MAX]; /* 0x00 */
    u32 eea[2];         /* 0x40: the end of the effect area, for each half of the sound chip */
} SPU_PAGE;

typedef struct SPU_MAP {
    char id[8]; /* "SPUMAPDT" */
    u32 page_num;
    u8 field_0xc[4];
    SPU_PAGE page[1];
} SPU_MAP;

static struct {
    u32 addr[BANK_MAX];
    u32 size[BANK_MAX];
    u32 eea[2];
} current;

static SPU_MAP* spu_map;
static u32 page_no;

int flSpuMapInit(void* map) {
    u32 i;

    if (strncmp(map, "SPUMAPDT", 8) != 0) {
        CSE_ERROR("SPUMAPデータでは無い\n");
        return CSE_ERR_SPUMAP;
    }
    for (i = 0; i < BANK_MAX; i++) {
        current.addr[i] = SPU_TOP;
        current.size[i] = 0;
    }
    current.eea[0] = SPU_END - 1;
    current.eea[1] = SPU_END - 1;
    spu_map = map;
    page_no = 0;
    return flSpuMapChgPage(0);
}

int flSpuMapChgPage(u32 page) {
    SPU_PAGE* data;
    u32 addr;
    int i;

    if (page >= spu_map->page_num) {
        CSE_ERROR("存在しないページ番号\n");
        return CSE_ERR_PAGE;
    }
    page_no = page;
    data = &spu_map->page[page];
    addr = SPU_TOP;
    for (i = 0; i < BANK_MAX; i++) {
        current.addr[i] = addr;
        current.size[i] = data->size[i];
        if (current.addr[i] + current.size[i] > SPU_END) {
            CSE_ERROR("SPUMAPアドレスオーバー\n");
            return CSE_ERR_SPU_ADDR;
        }
        addr += data->size[i];
    }
    if ((data->eea[0] & EEA_MASK) != EEA_MASK) {
        CSE_ERROR("CORE0 : EffectEndAddress指定エラー\n");
        return CSE_ERR_EFFECT_ADDR;
    }
    current.eea[0] = data->eea[0];
    if ((data->eea[1] & EEA_MASK) != EEA_MASK) {
        CSE_ERROR("CORE1 : EffectEndAddress指定エラー\n");
        return CSE_ERR_EFFECT_ADDR;
    }
    current.eea[1] = data->eea[1];
    return 0;
}

u32 flSpuMapGetBankAddr(u32 bank) {
    u32 result;

    if (bank < BANK_MAX) {
        result = current.addr[bank];
    } else {
        CSE_ERROR("存在しないバンク番号\n");
        result = CSE_ERR_BANK;
    }
    return result;
}

u32 flSpuMapGetEEA(int core) {
    return current.eea[core];
}
