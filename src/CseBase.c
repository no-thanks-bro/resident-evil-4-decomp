#include "CseBase.h"
#include "cselib.h"
#include "eflSifRpc.h"
#include "emlGuid.h"
#include "emlMemMap.h"
#include "emlRpcQueue.h"
#include "emlSe.h"
#include "emlSystem.h"
#include "emlTsb.h"

#define SOURCE_FILE "D:/ps2/Bio4/cselib/src/CseBase.c"

/* The transfers to the sound memory that the I/O processor still has to do */
typedef struct TRANS_STATUS {
    RPC_HEAD head;
    u8 sending;  /* 0x8 */
    u8 waiting;  /* 0x9 */
    u8 received; /* 0xA */
} TRANS_STATUS;

static struct {
    u32 count;
    u32 guid[16];
} work;

int cseSetupThrd(int priority) {
    flSifRpcSetupThrd(priority);
    return mlRpcQueueSetupThrd(priority + 1);
}

int cseInitSoundEngine(int mode) {
    u32 i;

    flSifRpcInit();
    mlRpcQueueInit();
    mlGuidInit();
    mlSysInitSoundEngine(mode);
    mlTsbInit();
    work.count = 0;
    for (i = 0; i < 16; i++) {
        work.guid[i] = 0xFFFFFFFF;
    }
    return 0;
}

int cseExecServer() {
    mlTsbExecServer();
    if (!QueryIntrContext()) {
        mlRpcQueueSend();
    } else {
        mlRpcQueueSendIntr();
    }
    work.count++;
    return 0;
}

/* mode 0: everything, 1: without what is being sent */
int cseCheckVTransStatus(int mode) {
    RPC_HEAD request;
    TRANS_STATUS* reply;
    u32 status;

    request.command = 0x20000000;
    reply = flSifRpcSend(RPC_STATUS, &request, sizeof(request));
    status = 0;
    if (mlRpcQueueGetNumVtransReq()) {
        status |= 1;
    }
    if (reply->received) {
        status |= 0x10;
    }
    if (reply->waiting) {
        status |= 0x100;
    }
    if (reply->sending) {
        status |= 0x1000;
    }
    switch (mode) {
    case 0:
        if (status == 0) {
            return 0;
        }
        return status | 0x80000000;
    case 1:
        if ((status & 0x111) == 0) {
            return 0;
        }
        return status | 0x80000000;
    default:
        CSE_ERROR("[C.S.E] Unknown parameter in cseCheckVtransStatus().\n");
        CSE_ASSERT(0, 0xBF);
        return 0;
    }
}

int cseMemMapInit(void* map) {
    return mlMemMapInit(map);
}

int cseMemMapChgPage(u32 page) {
    return mlMemMapChgPage(page);
}

int cseMemMapSetPhdAddr(u32 bank, void* phd) {
    return mlMemMapSetPhdAddr(bank, phd);
}

int cseTsbSetBankAddr(int bank, void* tsb) {
    return mlTsbSetBankAddr(bank, tsb);
}

int cseSendBd2Spu(void* bd, u32 size, u32 bank, u32 offset) {
    u32 addr = mlMemMapGetBankAddr(bank) + offset;

    return mlSeSendBd2Spu(bd, addr, size);
}
