/* The memory of the sound processor: its pages and the banks in them. */
#include "emlMemMap.h"
#include "cselib.h"
#include "eflSpuMap.h"

static void* phd_addr[BANK_MAX];

int mlMemMapInit(void* map) {
    int i;
    int result;

    result = flSpuMapInit(map);
    if (result < 0) {
        return result;
    }
    for (i = 0; i < BANK_MAX; i++) {
        phd_addr[i] = NULL;
    }
    return 0;
}

int mlMemMapChgPage(u32 page) {
    int result = flSpuMapChgPage(page);

    if (result < 0) {
        return result;
    }
    return 0;
}

u32 mlMemMapGetBankAddr(u32 bank) {
    return flSpuMapGetBankAddr(bank);
}

u32 mlMemMapGetEEA(int core) {
    return flSpuMapGetEEA(core);
}

int mlMemMapSetPhdAddr(u32 bank, void* phd) {
    int result;

    if (bank < BANK_MAX) {
        phd_addr[bank] = phd;
        result = 0;
    } else {
        CSE_ERROR("存在しないバンク番号\n");
        result = CSE_ERR_BANK;
    }
    return result;
}

void* mlMemMapGetPhdAddr(u32 bank) {
    void* phd;

    if (bank < BANK_MAX) {
        phd = phd_addr[bank];
    } else {
        CSE_ERROR("存在しないバンク番号\n");
        phd = NULL;
    }
    return phd;
}
