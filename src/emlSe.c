#include "emlSe.h"
#include "cselib.h"
#include "eflSifRpc.h"
#include "emlMemMap.h"
#include "emlPhd.h"
#include "emlRpcQueue.h"
#include "libc.h"

/* What the I/O processor is asked to do */
enum {
    SE_KEY_ON = 0x10000000,
    SE_KEY_OFF = 0x10000001,
    SE_STOP = 0x10000002,
    SE_CHANGE = 0x10000003,
    SE_LFO = 0x10000004,
    SE_EFFECT = 0x10000007,
    SE_MIX = 0x10000008,
    SE_TRANSFER = 0x30000000
};

/* The requests */
typedef struct KEY_ON_REQUEST {
    RPC_HEAD head;
    SE_PARAM se;
    PHD_VOICE voice;
} KEY_ON_REQUEST;

typedef struct SE_REQUEST {
    RPC_HEAD head;
    SE_PARAM se;
} SE_REQUEST;

typedef struct LFO_REQUEST {
    RPC_HEAD head;
    SE_PARAM se;
    u16 value[4];
} LFO_REQUEST;

typedef struct EFFECT_REQUEST {
    RPC_HEAD head;
    u16 core;
    u16 mode;
    s16 depth;
    u8 delay;
    u8 feedback;
    u32 end_addr;
} EFFECT_REQUEST;

typedef struct TRANSFER_REQUEST {
    RPC_HEAD head;
    void* data;
    u32 addr;
    u32 size;
} TRANSFER_REQUEST;

typedef struct MIX_REQUEST {
    RPC_HEAD head;
    u16 core;
    u16 mix;
} MIX_REQUEST;

static int sendCommand(SE_PARAM* se, int command);

int mlSeSetLfo(SE_PARAM* se, u16 a, u16 b, u16 c, u16 d) {
    LFO_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_LFO;
    request.se = *se;
    request.value[0] = a;
    request.value[1] = b;
    request.value[2] = c;
    request.value[3] = d;
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}

int mlSeStop(SE_PARAM* se) {
    return sendCommand(se, SE_STOP);
}

int mlSeKeyOff(SE_PARAM* se) {
    return sendCommand(se, SE_KEY_OFF);
}

int mlSeStopAll() {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    return sendCommand(&se, SE_STOP);
}

int mlSeStopBankAll(int bank) {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_BANK;
    se.bank = bank & 0xF;
    return sendCommand(&se, SE_STOP);
}

int mlSeSetRealTimeParam(SE_PARAM* se) {
    return sendCommand(se, SE_CHANGE);
}

int mlSeSetEffect(int core, int mode, s16 depth, u8 delay, u8 feedback) {
    EFFECT_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_EFFECT;
    request.core = core;
    request.mode = mode;
    request.depth = depth;
    request.delay = delay;
    request.feedback = feedback;
    request.end_addr = mlMemMapGetEEA(core);
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}

/* Copies the sounds of a bank into the memory of the sound chip */
int mlSeSendBd2Spu(void* bd, u32 addr, u32 size) {
    TRANSFER_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_TRANSFER;
    request.data = bd;
    request.addr = addr;
    request.size = size;
    return mlRpcQueueSetData(RPC_TRANSFER, &request, sizeof(request));
}

static int sendKeyOn(PHD_VOICE* voice, SE_PARAM* se) {
    KEY_ON_REQUEST request;

    request.head.command = SE_KEY_ON;
    request.voice = *voice;
    request.se = *se;
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}

static __inline__ void clearPhdParam(PHD_PARAM* param) {
    memset(param, 0, sizeof(*param));
}

/* Starts all splits of a program that contain the note */
int mlSeKeyOn(SE_PARAM* se, u16 prog) {
    PHD_PARAM param;
    PHD_VOICE voice;
    void* phd;
    int num;
    int i;
    int guid;

    clearPhdParam(&param);
    phd = mlMemMapGetPhdAddr(se->bank);
    num = GetNumSplit(phd, prog);
    guid = 0;
    for (i = 0; i < num; i++) {
        if (GetPhdParam(&param, phd, prog, se->note, i) >= 0) {
            CalcPhdParam(&voice, &param, se->note, mlMemMapGetBankAddr(se->bank));
            guid = sendKeyOn(&voice, se);
        }
    }
    return guid;
}

static int checkParam(SE_PARAM* se) {
    if (se->flag & SE_FLAG_PRIORITY) {
        se->priority &= 0x7F;
    } else {
        se->flag |= SE_FLAG_PRIORITY;
        se->priority = 0x7F;
    }
    if (se->flag & SE_FLAG_ID1) {
        if (!(se->flag & (SE_FLAG_GLOBAL | SE_FLAG_PHYSICAL | SE_FLAG_BANK))) {
            CSE_ERROR("You should set FLAG_GLOBAL, FLAG_PHYSICAL, or FLAG_BANK\n");
            return -1;
        }
    } else if (se->flag & SE_FLAG_ID2) {
        CSE_ERROR("You should set ID2\n");
        return -1;
    }
    if (se->flag & SE_FLAG_NOTE) {
        se->note &= 0x7F;
    }
    return 0;
}

static int sendCommand(SE_PARAM* se, int command) {
    SE_REQUEST request;

    memset(&request, 0, sizeof(request));
    switch (command) {
    case SE_KEY_OFF:
    case SE_STOP:
    case SE_CHANGE:
        break;
    default:
        CSE_ERROR(" : Match UNKNOWN Command!?\n");
        return 0;
    }
    request.head.command = command;
    request.se = *se;
    if (checkParam(&request.se) == -1) {
        return 0;
    }
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}

int mlSeSetMMIX(int core, u16 mix) {
    MIX_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_MIX;
    request.core = core;
    request.mix = mix;
    return mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
}

int mlSeStopGuid(u32 guid) {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_GUID;
    se.guid = guid;
    return mlSeStop(&se);
}

int mlSeChgGuid(u32 guid, SE_PARAM* param) {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_GUID;
    se.guid = guid;
    if (param->flag & SE_CHG_VOL) {
        se.flag |= SE_FLAG_VOL;
        se.vol = param->vol;
    }
    if (param->flag & SE_CHG_PAN) {
        se.flag |= SE_FLAG_PAN;
        se.pan = param->pan;
    }
    if (param->flag & SE_CHG_PITCH) {
        se.flag |= SE_FLAG_PITCH;
        se.pitch = param->pitch;
    }
    if (param->flag & SE_CHG_SONG_VOL) {
        se.flag |= SE_FLAG_SONG_VOL;
        se.song_vol = param->song_vol;
    }
    if (param->flag & SE_CHG_SONG_PAN) {
        se.flag |= SE_FLAG_SONG_PAN;
        se.song_pan = param->song_pan;
    }
    return sendCommand(&se, SE_CHANGE);
}

/* Changes all sounds with these numbers; 0xFFFFFFFF = any */
int mlSeChgID(u32 bank, u32 id1, u32 id2, SE_PARAM* param) {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    if (bank == 0xFFFFFFFF) {
        se.flag |= SE_FLAG_GLOBAL;
    } else {
        se.flag |= SE_FLAG_BANK;
        se.bank = bank;
    }
    if (id1 != 0xFFFFFFFF) {
        se.flag |= SE_FLAG_ID1;
        se.id1 = id1;
    }
    if (id2 != 0xFFFFFFFF) {
        se.flag |= SE_FLAG_ID2;
        se.id2 = id2;
    }
    if (param->flag & SE_CHG_VOL) {
        se.flag |= SE_FLAG_VOL;
        se.vol = param->vol;
    }
    if (param->flag & SE_CHG_PAN) {
        se.flag |= SE_FLAG_PAN;
        se.pan = param->pan;
    }
    if (param->flag & SE_CHG_PITCH) {
        se.flag |= SE_FLAG_PITCH;
        se.pitch = param->pitch;
    }
    if (param->flag & SE_CHG_SONG_VOL) {
        se.flag |= SE_FLAG_SONG_VOL;
        se.song_vol = param->song_vol;
    }
    if (param->flag & SE_CHG_SONG_PAN) {
        se.flag |= SE_FLAG_SONG_PAN;
        se.song_pan = param->song_pan;
    }
    return sendCommand(&se, SE_CHANGE);
}
