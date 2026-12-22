#include "emlSystem.h"
#include "cselib.h"
#include "eflSifRpc.h"
#include "emlRpcQueue.h"
#include "libc.h"

enum { BANK_ALL = 0xFF };

/* The requests to the I/O processor */
typedef struct INIT_REQUEST {
    RPC_HEAD head;
    int mode;
} INIT_REQUEST;

typedef struct MONO_REQUEST {
    RPC_HEAD head;
    u8 mono;
    u8 field_0x9[3];
} MONO_REQUEST;

typedef struct VOLUME_REQUEST {
    RPC_HEAD head;
    u8 bank;
    u8 volume;
    u8 field_0xa[2];
} VOLUME_REQUEST;

typedef struct FADE_REQUEST {
    RPC_HEAD head;
    u8 bank;
    int time;
    u8 volume; /* 0x10 */
} FADE_REQUEST;

typedef struct RESET_REQUEST {
    RPC_HEAD head;
    u8 bank;
    u8 field_0x9[3];
} RESET_REQUEST;

int mlSysInitSoundEngine(int mode) {
    INIT_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.mode = mode;
    flSifRpcSend(RPC_INIT, &request, sizeof(request));
    return 0;
}

int mlSysSetMono(int mono) {
    MONO_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = 0x10000009;
    request.mono = mono & 1;
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}

int mlSysSetMasterVolume(int volume) {
    return mlSysSetBankVolume(BANK_ALL, volume);
}

int mlSysSetBankVolume(int bank, int volume) {
    VOLUME_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = 0x1000000A;
    if (bank != BANK_ALL) {
        request.bank = bank & 0xF;
    } else {
        request.bank = bank;
    }
    request.volume = volume & 0x7F;
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}

int mlSysSetBankFade(int bank, int volume, int time) {
    FADE_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = 0x1000000B;
    if (bank != BANK_ALL) {
        request.bank = bank & 0xF;
    } else {
        request.bank = bank;
    }
    request.volume = volume & 0x7F;
    request.time = time;
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}

int mlSysResetMasterFade() {
    return mlSysResetBankFade(BANK_ALL);
}

int mlSysResetBankFade(int bank) {
    RESET_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = 0x1000000C;
    if (bank != BANK_ALL) {
        request.bank = bank & 0xF;
    } else {
        request.bank = bank;
    }
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}
