#include "ps2snd.h"
#include "CseApi.h"
#include "area.h"
#include "atari.h"
#include "cri_adx.h"
#include "dvd.h"
#include "ealMidSeq.h"
#include "eflSifRpc.h"
#include "em.h"
#include "emlSe.h"
#include "esp_call.h"
#include "flr_at.h"
#include "global.h"
#include "libc.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "player.h"
#include "ps2_dma.h"
#include "ps2dvd.h"
#include "ps2global.h"
#include "ps2mtx.h"
#include "ps2scheduler.h"
#include "ps2sofdec.h"
#include "read.h"
#include "rnd.h"
#include "roomdata.h"
#include "se_at.h"
#include "sscrn.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ps2snd.cpp"

/* Where the files that stay in the memory begin */
#define SND_FILE_ADR 0x520800

#define SND_SE_NUM 48
#define SND_STR_NUM 3
#define SND_EM_NUM 6

/* The time of a fade of the sound library, from milliseconds */
#define FADE_TIME(ms) (0xFFFC0000 / (ms))

/* What SndCseHdAddrInit() is asked for in place of an address */
enum {
    SND_ADR_TSB = 0xFFF1,
    SND_ADR_PHD = 0xFFF2,
    SND_ADR_SIT = 0xFFF4,
    SND_ADR_SEQ = 0xFFF5
};

struct SND_VOL {
    s8 vol;
    s8 field_0x1;
    s8 field_0x2;
    s8 field_0x3;
};

/* A question to the I/O processor about a sound */
struct SND_RPC {
    RPC_HEAD head;
    SE_PARAM param; /* 0x8 */
};

/* A block of sound data that waits for its transfer */
struct SND_BD {
    u32 blk;
    u32 size; /* 0x4 */
    u32 adr;  /* 0x8 */
};

/* The file "DSE" of a room: the sounds of doors, by the room behind them */
struct SND_DSE_ITEM {
    u16 room;
    u16 no[5]; /* 0x2 */
};

struct SND_DSE {
    u32 num;
    SND_DSE_ITEM item[1]; /* 0x4 */
};

/* What SndSeMove() calculates for a sound */
struct SND_SE_CALC {
    u8 field_0x00[0x49];
    s8 pan;   /* 0x49 */
    s8 pan2;  /* 0x4A */
    s8 vol;   /* 0x4B */
    s8 vol2;  /* 0x4C */
    u8 field_0x4d[5];
    s16 pitch; /* 0x52 */
    u8 field_0x54[0x60];
};

SND_WORK Snd;
SND_MEM SndMem;
u32 ARAM_FREE_BASE;
static SND_WORK* pSnd;
u32 doorse_guid;
u32 snd_room_addr;
ADXCS adxcs[3];
void* adxcs_work[3];
u32 SpuMap[0x400] __attribute__((aligned(64)));
u8 phdBuf[14][0x1800] __attribute__((aligned(64)));
u8 tsbBuf[2][0x1000] __attribute__((aligned(64)));
u8 seqBuf[2][0x1C00] __attribute__((aligned(64)));
/* GUESS: nothing reads these bytes; known is only that 1 to 64 of them stand here. The sizes of the files, as sitsize has them? */
u32 seqsize[2];
u8 sitBuf[14][0x2000] __attribute__((aligned(64)));
u32 sitsize[14];
u8 sblBuf[14][0x800] __attribute__((aligned(64)));
SND_BD bdList[8];
u16 vol_mas_bgm;
u16 vol_mas_se;
SND_STR* pStat;

/* The volumes of the music that is read while it plays, by number */
SND_VOL bio4bg_p[82] = {
    { 75, 80, 64 }, { 70, 75, 64 }, { 70, 75, 64 }, { 80, 80, 64 }, { 95, 100, 64 },
    { 90, 70, 64 }, { 92, 77, 64 }, { 100, 110, 64 }, { 100, 100, 64 }, { 75, 95, 64 },
    { 55, 50, 64 }, { 95, 80, 64 }, { 85, 90, 64 }, { 80, 100, 64 }, { 85, 90, 64 },
    { 75, 90, 64 }, { 85, 90, 64 }, { 100, 100, 64 }, { 80, 80, 64 }, { 70, 75, 64 },
    { 90, 95, 64 }, { 90, 90, 64 }, { 90, 90, 64 }, { 85, 100, 64 }, { 90, 90, 64 },
    { 85, 95, 64 }, { 95, 100, 64 }, { 95, 85, 64 }, { 92, 85, 64 }, { 70, 75, 64 },
    { 85, 90, 64 }, { 92, 90, 64 }, { 105, 95, 64 }, { 100, 95, 64 }, { 95, 88, 64 },
    { 90, 105, 64 }, { 105, 95, 64 }, { 85, 85, 64 }, { 110, 100, 64 }, { 80, 90, 64 },
    { 90, 90, 64 }, { 90, 90, 64 }, { 93, 93, 64 }, { 103, 103, 64 }, { 110, 100, 64 },
    { 93, 98, 64 }, { 85, 90, 64 }, { 100, 100, 64 }, { 90, 85, 64 }, { 95, 95, 64 },
    { 85, 90, 64 }, { 90, 90, 64 }, { 105, 105, 64 }, { 90, 90, 64 }, { 80, 80, 64 },
    { 100, 100, 64 }, { 95, 95, 64 }, { 85, 85, 64 }, { 110, 110, 64 }, { 85, 85, 64 },
    { 85, 85, 64 }, { 95, 95, 64 }, { 85, 85, 64 }, { 85, 85, 64 }, { 83, 83, 64 },
    { 100, 100, 64 }, { 85, 85, 64 }, { 90, 90, 64 }, { 110, 110, 64 }, { 90, 85, 64 },
    { 85, 80, 64 }, { 100, 90, 64 }, { 100, 90, 64 }, { 90, 80, 64 }, { 110, 100, 64 },
    { 85, 90, 64 }, { 110, 100, 64 }, { 110, 100, 64 }, { 105, 95, 64 }, { 105, 95, 64 },
    { 105, 95, 64 }, { 0, 0, 0 }
};

/* The same for the other sounds */
SND_VOL bio4se_p[281] = {
    { 127, 127, 64, 100 }, { 127, 127, 64, 100 }, { 0, 0, 0 }, { 120, 120, 64 }, { 127, 127, 64, 100 },
    { 127, 127, 64, 100 }, { 0, 0, 0 }, { 110, 110, 64, 100 }, { 120, 120, 64, 100 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 90, 90, 64, 100 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 120, 120, 64, 100 },
    { 120, 120, 64 }, { 120, 120, 64, 100 }, { 90, 90, 64, 100 }, { 90, 90, 64, 100 }, { 90, 90, 64, 100 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 120, 120, 64, 100 }, { 125, 125, 64, 100 },
    { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 127, 127, 64, 100 }, { 90, 90, 64, 100 },
    { 110, 110, 64, 100 }, { 120, 120, 64 }, { 127, 127, 64, 100 }, { 127, 127, 64, 100 }, { 127, 127, 64, 90 },
    { 125, 125, 64 }, { 110, 110, 64, 100 }, { 110, 110, 64, 100 }, { 120, 120, 64, 100 }, { 127, 127, 64, 100 },
    { 80, 80, 64 }, { 80, 80, 64 }, { 127, 127, 64, 100 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 127, 127, 64, 100 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 120, 120, 64, 100 },
    { 120, 120, 64 }, { 127, 127, 64, 127 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 },
    { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 },
    { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 },
    { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 },
    { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 127, 127, 64 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 },
    { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 },
    { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 },
    { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64 },
    { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 },
    { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 },
    { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 },
    { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 },
    { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 120, 120, 64 }, { 127, 127, 64, 90 },
    { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 },
    { 120, 120, 64, 100 }, { 127, 127, 64, 100 }, { 127, 127, 64, 90 }, { 127, 127, 64, 80 }, { 120, 120, 64, 100 },
    { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 127, 127, 64, 100 }, { 127, 127, 64, 100 }, { 120, 120, 64 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 },
    { 0, 0, 0 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 }, { 120, 120, 64, 100 },
    { 120, 120, 64, 100 }
};

s16 sndcalc_wait_cnt = 0;
u32 bdBuf_p = 0;
u32 sitfg = 0;
int bdInitExec = 0;
int bdInitExec2 = 0;
int bdInitReqExec = 0;

static s8 SndCalcDistVol(SND_CURVE* curve, float dist, float vol);
static s16 SndCalcDistPitch(SND_CURVE* curve, float dist);
static bool SndWallCheck(tagVec* pos);
static void SndSetRndSe(u16 blk, u16* no);
static s8 SndStrGetFree();
static SND_STR* SndStrSearch(int type, int no);
static SND_STR* SndStrSearch(u32 id);
static void SndCalcPos(float* ang, float* ang_x, float* dist, tagVec* pos);
static void SndSeMove();
static void SndCseBdInitTask(void*);
static void SndAdxStart(ADXCS adxcs, int type, int no);
void SndSeqFadeOutAll_sec(u8, u8);

/* Does the sound still play? */
int CseBH4CheckVoiceStatusByGUID(u32 guid)
{
    SND_RPC rpc;

    memset(&rpc, 0, sizeof(rpc));
    rpc.head.command = 0x20000002;
    rpc.param.guid = guid;
    rpc.param.flag = SE_FLAG_GUID;
    return ((u8*)flSifRpcSend(RPC_STATUS, &rpc, sizeof(rpc)))[0x1C];
}

int SndGetBgmVol(u16 blk, u16 no)
{
    static s8 vol_tbl[17][3] = {
        { 90, 0, 0 },
        { 55, 0, 0 },
        { 100, 0, 0 },
        { 80, 0, 0 },
        { 105, 0, 0 },
        { 105, 0, 0 },
        { 110, 0, 0 },
        { 100, 115, 100 },
        { 20, 17, 0 },
        { 90, 70, 0 },
        { 90, 0, 0 },
        { 90, 65, 0 },
        { 90, 0, 0 },
        { 90, 70, 0 },
        { 90, 0, 0 },
        { 45, 0, 0 },
        { 65, 0, 0 }
    };
    u8 bgm = pSnd->bgm_blk[blk - 3];

    if (bgm > 16) {
        return 0;
    }
    if (no >= 3) {
        return 0;
    }
    return vol_tbl[bgm][no];
}

SND_SIT* Snd_get_sit_adrs(u16 blk, u16 no)
{
    SND_SIT* sit = (SND_SIT*)sitBuf[blk];
    return &sit[no];
}

u16 snd_random = 3383;

int Snd_rnd()
{
    u16 x = snd_random;
    int old = *(s16*)&snd_random; /* FAKE: read a second time as a signed number */
    int next = old * 3;
    int val;

    x = val = ((next + (x >> 8)) & 0xFF) << 8 | (next & 0xFF);
    if (snd_random == *(s16*)&val) { /* FAKE: the same number as signed */
        snd_random++;
    } else {
        snd_random = x;
    }
    return x >> 8;
}

/* By how much a volume must change in a frame to get to another one in that time. */
int SndSeqVolCalc(s8 now, s8 to, int time)
{
    s8 add;
    float frame;

    time /= 2;
    if (time == 0) {
        time = 1;
    }
    frame = (float)time;
    frame /= 200.0f;
    frame *= 60.0f;
    if (frame < 1.0f) {
        frame = 1.0f;
    }
    add = (to - now) / frame;
    if (now < to) {
        if (add <= 7) {
            add = 8;
        }
    } else if (now > to) {
        if (add >= -7) {
            add = -8;
        }
    }
    return add;
}

/* The data of a block are not there any more. */
static inline void SndBlkOff(u32 blk)
{
    Flg_off(pSnd->blk_flag, blk);
    Flg_off(&sitfg, blk);
}

/* A sound that is not there was called. */
void SndNoDataLog(u16 blk, u16 no)
{
}

void SndInit()
{
    u32 adr = SND_FILE_ADR;
    u32 size;
    int id;

    pSnd = &Snd;
    memset(pSnd, 0, sizeof(SND_WORK));
    SndAdxInit();
    pSys->sound_mode = CSE_SOUND_STEREO;
    SndMem.bgm = (SND_BGM_FILE*)adr;
    id = DvdRead(0x16B, SND_FILE_ADR, 0, 0, 0, 1, SOURCE_FILE, 509);
    Dvd.ReadCheck(id, &size, NULL, NULL);
    adr += (size + 0x1F) / 32 * 32;
    SndMem.field_0x98 = adr;
    ReadMemcardData(adr, &size);
    SndMem.field_0x9c = SndMem.field_0x98 + size;
    SndDriverInit();
    memset(bdList, 0, sizeof(bdList));
}

void SndInit2()
{
    u32* map;

    memset(pSnd, 0, 0xDE8);
    map = SpuMap;
    map += 12;
    for (int i = 0; i < SND_EM_NUM; i++) {
        *map++ = 0;
    }
    CseResetMasterFade();
    CseResetBankFade(3);
    CseResetBankFade(4);
    for (int i = 0; i < SND_EM_NUM; i++) {
        pSnd->em_blk[i] = 0xFF;
    }
    for (int i = 0; i < 2; i++) {
        pSnd->bgm_blk[i] = 0xFF;
    }
    SndBgmTblInit();
    pSnd->door_no = 0xFFFF;
}

/* Every room begins with the first case of its table. */
void SndBgmTblInit()
{
    u16* room = (u16*)((u32)SndMem.bgm + SndMem.bgm->room);

    for (int i = 0; *room != 0xFFFF; i++, room++) {
        ROOM_SAVE* save = RoomData.getRoomSavePtr2(*room);
        if (save) {
            u32* data = (u32*)((u32)SndMem.bgm + SndMem.bgm->data);
            SND_BGM_TBL* tbl = (SND_BGM_TBL*)((u32)data + data[i]);
            for (int j = 0; j < 6; j++) {
                save->bgm[j] = tbl->item[0].bgm[j];
                save->str[j] = tbl->item[0].str[j];
            }
        }
    }
}

void SndDriverInit()
{
    snd_random = 3383;
    SndSetMasterVol(0x10001, 100);
    SndSetMasterVol(0x10002, 100);
    CseSetMasterVolume(100);
    for (int i = 0; i < 3; i++) {
    }
}

void SndSystemReset()
{
    bdInitExec = 0;
    bdInitExec2 = 0;
    bdInitReqExec = 0;
    memset(bdList, 0, sizeof(bdList));
    SndAllStop();
    SEQQuit();
    SYNQuit();
    AXARTQuit();
    MIXQuit();
    AXQuit();
    AIReset();
    SndDriverInit();
}

/* An angle as a place between left and right */
static s8 SndGetPan(float ang)
{
    float a = ABSF(ang);

    if (a >= 1.57079633f) {
        a = 3.1415927f - a;
    }
    if (!(ang >= 0.0f)) {
        return 64.0f - a * 40.743665f;
    }
    return a * 40.743665f + 64.0f;
}

/* The same between front and back */
static s8 SndGetPan2(float ang)
{
    float a = ABSF(ang);
    s8 pan = 127.0f - a * 40.743665f;

    return 127 - pan;
}

static s8 SndGetDistVol(s8 vol, s8 no, float dist)
{
    if (no != -1 && pSnd->stb && pSnd->stb->vol_curve[no]) {
        return SndCalcDistVol((SND_CURVE*)((u32)pSnd->stb + pSnd->stb->vol_curve[no]), dist, vol);
    }
    return vol;
}

static s8 SndCalcDistVol(SND_CURVE* curve, float dist, float vol)
{
    SND_CURVE_POINT* p = curve->point;
    u32 i;
    float val;

    for (i = 0; i < curve->num; i++, p++) {
        if (dist < p->dist) {
            break;
        }
    }
    if (i == 0) {
        val = p->val;
    } else if (i == curve->num) {
        val = p[-1].val;
    } else {
        float d = (float)(p[-1].val - p->val) / (p->dist - p[-1].dist);
        d *= dist - p[-1].dist;
        val = p[-1].val - d;
    }
    return vol * 0.0078125f * val;
}

static s16 SndGetDistPitch(s8 no, float dist)
{
    if (no != -1 && pSnd->stb && pSnd->stb->pitch_curve[no]) {
        return SndCalcDistPitch((SND_CURVE*)((u32)pSnd->stb + pSnd->stb->pitch_curve[no]), dist);
    }
    return 0;
}

static s16 SndCalcDistPitch(SND_CURVE* curve, float dist)
{
    SND_CURVE_POINT* p = curve->point;
    u32 i;
    float val;

    for (i = 0; i < curve->num; i++, p++) {
        if (dist < p->dist) {
            break;
        }
    }
    if (i == 0) {
        val = p->val;
    } else if (i == curve->num) {
        val = p[-1].val;
    } else {
        float d = (float)(p[-1].val - p->val) / (p->dist - p[-1].dist);
        d *= dist - p[-1].dist;
        val = p[-1].val - d;
    }
    return val;
}

static bool SndBlkCheck(u16 blk, u16 no)
{
    return Flg_ck(pSnd->blk_flag, blk) != 0;
}

/* A wall between the sound and the player */
static void SndSetWallVol(SND_SIT* sit, s8* vol, s8* vol2, tagVec* pos)
{
    if (pos) {
        if (sit->wall_vol > 0 && sit->wall_vol < 100) {
            if (SndWallCheck(pos) == true) {
                if (*vol) {
                    *vol = *vol * (sit->wall_vol / 100.0f);
                    if (*vol <= 0) {
                        *vol = 1;
                    }
                }
                if (*vol2) {
                    *vol2 = *vol2 * (sit->wall_vol / 100.0f);
                    if (*vol2 <= 0) {
                        *vol2 = 1;
                    }
                }
            }
        }
    }
}

static bool SndWallCheck(tagVec* pos)
{
    Vec from;
    Vec to;

    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z;
    to.x = pPL->pos.x;
    to.y = pPL->pos.y + 1500.0f;
    to.z = pPL->pos.z;
    return EatMgr.hitCheck(from, to, NULL, NULL, 0, 0x404000) != 0;
}

/* Where the player stands, only the sounds of that area are heard. */
static void SndSetAreaVol(SND_SIT* sit, s8* vol, s8* vol2, tagVec* pos)
{
    if (pos && sit->field_0x14 & 0x20) {
        FLR_AT* flr = FlrAtCheck(1, &pPL->pos, 0);
        if (flr && AreaHitCheck(&flr->area, pos) == 0) {
            if (*vol) {
                *vol = 1;
            }
            if (*vol2) {
                *vol2 = 1;
            }
        }
    }
}

static int SndSetFloorVol(SND_SIT* sit, s8* vol, s8* vol2)
{
    int ret = 0;

    if (sit->floor_vol) {
        if (FlrAtCheck(3, &pPL->pos, 0)) {
            if (*vol) {
                *vol = *vol * (sit->floor_vol / 100.0f);
                if (*vol <= 0) {
                    *vol = 1;
                }
            }
            if (*vol2) {
                *vol2 = *vol2 * (sit->floor_vol / 100.0f);
                if (*vol2 <= 0) {
                    *vol2 = 1;
                }
            }
            ret = 1;
        }
    }
    return ret;
}

/* A step: the sound depends on the floor. */
static int SndSetFootSe(u16* no, tagVec* pos)
{
    FLR_AT* flr;
    int ret;

    if (pos) {
        if (*no >= 16 && *no < 20) {
            flr = FlrAtCheck(0, pos, 2);
            if (flr) {
                *no = flr->field_0x44[0] * 30 + *no;
            }
        } else if (EspPlWaterCall((ESP_FOOT_TYPE)(*no >> 1), pos) == 1) {
            *no = *no + 30;
        } else {
            flr = FlrAtCheck(0, pos, 1);
            if (flr) {
                if (*no < 4) {
                    EspFootCall((ESP_FOOT_TYPE)(*no >> 1), flr->field_0x44[1], pos);
                }
                *no = flr->field_0x44[0] * 30 + *no;
            } else {
                if (*no < 4) {
                    EspFootCall((ESP_FOOT_TYPE)(*no >> 1), pFlrSys->field_0x4a[pFlrSys->field_0x08], pos);
                }
                *no = pFlrSys->field_0x09[pFlrSys->field_0x08] * 30 + *no;
            }
        }
    }
    SndSetRndSe(5, no);
    ret = SndBlkCheck(5, *no);
    if (!ret) {
        SndNoDataLog(5, *no);
    }
    return ret;
}

/* The block with the sounds of an enemy. The same sound is not played twice in a moment. */
static int SndSetEmSe(u16* blk, u16* no, u8 em)
{
    int i;
    int ret;

    *blk = 0xFFFF;
    for (i = 0; i < SND_EM_NUM; i++) {
        switch (em) {
        case 0xFF:
            *blk = 8;
            break;
        case 0x10:
        case 0x12:
        case 0x13:
            if (pSnd->em_blk[i] == 0x10) {
                *blk = i + 8;
            }
            break;
        case 0x11:
        case 0x14:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
            if (pSnd->em_blk[i] == 0x11) {
                *blk = i + 8;
            }
            break;
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x20:
            if (pSnd->em_blk[i] == 0x1D) {
                *blk = i + 8;
            }
            break;
        case 0x44:
            if (pSnd->em_blk[i] == 0x15) {
                *blk = i + 8;
            }
            break;
        default:
            if (pSnd->em_blk[i] == em) {
                *blk = i + 8;
            }
            break;
        }
    }
    if (*blk == 0xFFFF) {
        ret = 0;
    } else {
        SndSetRndSe(*blk, no);
        ret = SndBlkCheck(*blk, *no);
        if (ret == 1) {
            SND_EM_CALL* call = NULL;
            for (i = 0; i < 32; i++) {
                SND_EM_CALL* p = &pSnd->em_call[i];
                if (p->used == 0) {
                    call = p;
                } else if (p->em == em && p->no == *no) {
                    return 0;
                }
            }
            if (call) {
                call->used = 1;
                call->em = em;
                call->no = *no;
                call->cnt = 1;
            }
        } else {
            SndNoDataLog(*blk, *no);
        }
    }
    return ret;
}

static int SndSetCoreSe(u16* no, tagVec* pos)
{
    if (pos && *no == 15) {
        FLR_AT* flr = FlrAtCheck(0, pos, 4);
        if (flr) {
            *no = flr->field_0x44[2] + *no;
        } else if (pFlrSys->file) {
            *no = pFlrSys->file->field_0x08[0] + *no;
        }
    }
    return 1;
}

/* Take one of the sounds that belong together, not the one of the last time. The lists: how many, the last one, the sounds. */
static void SndSetRndSe(u16 blk, u16* no)
{
    s8 cnt = 5;

    if (blk != 3 && blk != 4) {
        if (SndBlkCheck(blk, *no)) {
            int rnd = Snd_get_sit_adrs(blk, *no)->rnd;
            if (rnd) {
                u32* list = (u32*)sblBuf[blk];
                if (list[rnd]) {
                    u16* p = (u16*)((u32)list + list[rnd]);
                    do {
                        *no = p[Rnd() % p[0] + 2];
                        cnt--;
                    } while (*no == p[1] && cnt);
                    p[1] = *no;
                }
            }
        }
    }
}

int EmSeCall(u16 no, tagVec* pos, u8 em, u8 vol, u32 flag, cModel* model)
{
    return SndCall(8, no, pos, em, vol | flag, model);
}

int RoomSeCall(u16 no, tagVec* pos, u8 vol, u32 flag, cModel* model)
{
    return SndCall(6, no, pos, 0, flag | vol, model);
}

void PlSeCall(u16 no, tagVec* pos, u8 vol, u32 flag, cModel* model)
{
    SndCall(1, no, pos, 0, vol | flag, model);
}

void CoreSeCall(u16 no, tagVec* pos, u8 vol, u32 flag, cModel* model)
{
    SndCall(0, no, pos, 0, vol | flag, model);
}

void FootSeCall(u16 no, tagVec* pos, u8 vol, u32 flag)
{
    SndCall(5, no, pos, 0, vol | flag, NULL);
}

int DoorSeCall(u16 close)
{
    static u8 se_tbl[12] = { 100, 102, 104, 106, 117, 119, 121, 123, 125, 127, 129, 131 };
    u16 no = 0xFFFF;

    if (pG->room_no == 0x10E && pG->next_room_no == 0x10E && pG->field_0x7ed0 != 0) {
        return 0;
    }
    if (pG->room_no == 0x31D && pG->room_no_old == 0x31B && close) {
        pG->field_0x7e91 = 0;
        return 0;
    }
    SND_DSE* dse = (SND_DSE*)GetDataExt(pG->room_data, "DSE", 0);
    Flg_off(pSnd->blk_flag, 7);
    if (dse && dse->num) {
        for (u32 i = 0; i < dse->num; i++) {
            if (close == 0) {
                if (dse->item[i].room == pG->next_room_no) {
                    no = dse->item[i].no[pG->field_0x7e91];
                    break;
                }
            } else {
                if (dse->item[i].room == pG->room_no_old) {
                    no = dse->item[i].no[pG->field_0x7e91];
                    pG->field_0x7e91 = 0;
                    break;
                }
            }
        }
        if (no != 0xFFFF) {
            pSnd->door_no = no;
            u32 guid = SndCall(6, close + se_tbl[no], NULL, 0, 0, NULL);
            doorse_guid = guid;
            return guid;
        }
    }
    return 0;
}

int SndCall(u16 blk, u16 no, tagVec* pos, u8 em, u32 flag, cModel* model)
{
    SE_PARAM param;
    s8 vol;
    s8 vol2;
    float ang;
    float dist;
    u32 guid;
    u32 guid2 = 0;
    int vol2_curve = 0;
    int vol_curve = 0;
    int pitch_curve = 0;
    int curve = 0;
    u8 plain = 0;
    int dir_move;
    int floor = 0;
    int dist_move;
    int ret;
    int dir_on;
    int dist_on;
    s16 pitch;
    int pan;
    int pan2;
    int play = 1; /* nothing sets it to 0 */
    SND_SIT* sit;

    memset(&param, 0, sizeof(param));
    if (DBG_CK(DEBUG_FLAG_4C)) {
        return 0;
    }
    dir_move = 1;
    dir_on = 1;
    dist_move = 1;
    dist_on = 1;
    switch (blk) {
    case 8:
        ret = SndSetEmSe(&blk, &no, em);
        break;
    case 5:
        ret = SndSetFootSe(&no, pos);
        break;
    case 2:
        ret = SndSetCoreSe(&no, pos);
        break;
    case 3:
    case 4:
    case 6:
    case 7:
    default:
        SndSetRndSe(blk, &no);
        ret = SndBlkCheck(blk, no);
        if (!ret) {
            SndNoDataLog(blk, no);
        }
        break;
    }
    if (!ret) {
        return 0;
    }
    if (blk == 3 || blk == 4) {
        if (blk == 3) {
            ealMidSeqPlay(0, seqBuf[0]);
        } else {
            ealMidSeqPlay(1, seqBuf[1]);
        }
        if (blk == 3 || blk == 4) {
            if (flag & 0xFF) {
                vol = flag;
                vol2 = flag;
            } else {
                vol = SndGetBgmVol(blk, no);
            }
            pSnd->seq[blk - 3].used = 1;
            pSnd->seq[blk - 3].id = blk - 3;
            pSnd->seq[blk - 3].vol = vol;
            pSnd->seq[blk - 3].vol_def = SndGetBgmVol(blk, no);
            pSnd->seq[blk - 3].no = no;
            pSnd->seq[blk - 3].vol_add = 0;
            pSnd->seq[blk - 3].vol_to = pSnd->seq[blk - 3].vol;
            pSnd->seq[blk - 3].mute = 0;
            ealMidSeqSetSongVol(blk - 3, pSnd->seq[blk - 3].vol);
        }
        return 1;
    }
    if (!Flg_ck(&sitfg, blk)) {
        return 0;
    }
    sit = Snd_get_sit_adrs(blk, no);
    vol = sit->vol;
    vol2 = sit->vol2;
    pan = sit->pan;
    pan2 = sit->pan2;
    pitch = 0;
    if (sit->kind == 1 || sit->kind == 4 || STA_CK(STATUS_FLAG_0D)) {
        dist_move = 0;
        dist_on = 0;
        dir_move = 0;
        dir_on = 0;
    } else if (sit->dist == -1) {
        dist_on = 0;
    }
    if (sit->flag & 4) {
        plain = 1;
        play = 1;
    }
    if (pos) {
        SndCalcPos(&ang, NULL, &dist, pos);
        if (plain == 0 && dir_on == 1) {
            if (sit->pan < 0) {
                pan = SndGetPan(ang);
            } else {
                pan = sit->pan;
                dir_move = 0;
            }
            if (sit->pan2 < 0) {
                pan2 = SndGetPan2(ang);
            } else {
                pan2 = sit->pan2;
                dir_move = 0;
            }
        }
    } else {
        dist_move = 0;
        dist_on = 0;
        dir_move = 0;
    }
    if (sit->dist >= 0 && pSnd->stb && pSnd->stb->dist[sit->dist]) {
        SND_DIST* d = (SND_DIST*)((u32)pSnd->stb + pSnd->stb->dist[sit->dist]);
        if (dist_on == 1) {
            int surround = pSys->sound_mode != CSE_SOUND_SURROUND;
            vol2_curve = d->vol2_curve;
            vol_curve = d->vol_curve;
            vol = SndGetDistVol(vol, vol_curve, dist);
            vol2 = SndGetDistVol(vol2, vol2_curve, dist);
            pitch_curve = d->pitch_curve[surround];
            pitch = SndGetDistPitch(pitch_curve, dist);
            curve = d->field_0x4[surround];
        } else {
            dist_move = 0;
        }
    } else {
        dist_move = 0;
    }
    if (flag & 0xFF) {
        vol = flag;
        vol2 = flag;
        dist_move = 0;
    }
    SndSetWallVol(sit, &vol, &vol2, pos);
    SndSetAreaVol(sit, &vol, &vol2, pos);
    if (sit->floor_vol) {
        if (pos == NULL) {
            floor = 1;
        }
        dist_move = 1;
        SndSetFloorVol(sit, &vol, &vol2);
    }
    if (vol == 0 || vol2 == 0 || play == 0) {
        return 0;
    }
    if (pan == -1) {
        pan = 0x40;
    }
    if (pan2 == -1) {
        pan2 = 0x40;
    }
    param.flag = 0;
    param.attr = 0;
    if (sit->field_0x02 == 0 && sit->id1 == 0 && sit->id2 == 0) {
        param.flag |= 0x2900;
    } else {
        param.flag |= 0x2968;
    }
    if (sit->attr == -1) {
        param.attr = 0xF;
    } else {
        param.attr = 2;
    }
    if (pSys->sound_mode == CSE_SOUND_SURROUND && sit->kind) {
        if (pan2 < 0x40) {
            param.attr |= 0x80;
        }
        if (pan > 0x40) {
            param.attr |= 0x40;
        }
        param.vol = vol2;
    } else {
        param.vol = vol;
    }
    param.pan = pan;
    param.priority = sit->priority;
    param.bank = blk;
    param.note = sit->prog;
    param.id1 = sit->id1;
    param.id2 = sit->id2;
    param.field_0x12 = sit->field_0x02;
    param.song_vol = 0x7F;
    param.song_pan = 0x7F;
    if (sit->pitch != sit->pitch_max) {
        s16 range = sit->pitch_max - sit->pitch;
        s16 add;
        if (range <= 16) {
            add = Snd_rnd() % (range + 1);
        } else {
            add = (u8)(Snd_rnd() % 17u);
            add *= range / 16;
        }
        add += sit->pitch;
        pitch += add;
    } else {
        pitch += sit->pitch;
    }
    param.pitch = pitch;
    guid = mlSeKeyOn(&param, sit->prog >> 8);
    if (sit->flag & 0x2000) {
        sit++;
        param.flag = 0;
        if (sit->field_0x02 == 0 && sit->id1 == 0 && sit->id2 == 0) {
            param.flag |= 0x2900;
        } else {
            param.flag |= 0x2968;
        }
        param.priority = sit->priority;
        param.bank = blk;
        param.note = sit->prog;
        param.id1 = sit->id1;
        param.id2 = sit->id2;
        param.pan = sit->pan;
        param.song_vol = 0x7F;
        param.song_pan = 0x7F;
        if (param.pan == -1) {
            param.pan = 0x40;
        }
        param.pitch = pitch;
        param.field_0x12 = sit->field_0x02;
        guid2 = mlSeKeyOn(&param, sit->prog >> 8);
    }
    if (blk == 3 || blk == 4) {
        pSnd->seq[blk - 3].used = 1;
        pSnd->seq[blk - 3].id = guid;
        pSnd->seq[blk - 3].vol = vol;
        pSnd->seq[blk - 3].vol_def = sit->vol;
        pSnd->seq[blk - 3].no = no;
    }
    if (sit->kind == 3 || sit->kind == 5) {
        dist_move = 0;
        dir_move = 0;
    }
    if (guid) {
        if (dir_move || dist_move || sit->kind == 4 || sit->kind == 5) {
            for (int i = 0; i < SND_SE_NUM; i++) {
                SND_SE* se = &pSnd->se[i];
                if (se->flag == 0) {
                    se->flag = plain | 0x80;
                    if (sit->kind == 4 || sit->kind == 5) {
                        se->flag = plain | 0xC0;
                    }
                    se->guid = guid;
                    se->guid2 = guid2;
                    se->no = no;
                    se->blk = blk;
                    se->vol2_curve = vol2_curve;
                    se->vol_curve = vol_curve;
                    se->pitch_curve = pitch_curve;
                    se->field_0x04 = curve;
                    se->dir = dir_move;
                    se->dist = dist_move;
                    se->floor = floor;
                    se->model = model;
                    if (pos) {
                        se->pos.x = pos->x;
                        se->pos.y = pos->y;
                        se->pos.z = pos->z;
                        if (flag & 0x80000000 || model) {
                            se->pos_p = pos;
                        }
                    }
                    se->vol = vol;
                    break;
                }
            }
        }
    }
    return guid;
}

int SndSetDopPitch(u32 guid, short pitch)
{
    SE_PARAM param;

    memset(&param, 0, sizeof(param));
    param.flag = SE_CHG_VOL | SE_CHG_PITCH;
    param.pitch = pitch - 200;
    param.vol = 110;
    param.song_vol = 0x7F;
    param.song_pan = 0x7F;
    mlSeChgGuid(guid, &param);
    return 1;
}

int SndStop(u32 guid, int)
{
    CseSeStopGuid(guid);
    for (int i = 0; i < SND_SE_NUM; i++) {
        if (pSnd->se[i].guid == guid) {
            if (pSnd->se[i].guid2) {
                CseSeStopGuid(pSnd->se[i].guid2);
            }
            break;
        }
    }
    return 1;
}

/* What stops when the player goes through a door */
void SndSeStopDoor()
{
    for (int i = 0; i < 14; i++) {
        if (i == 3 || i == 4) {
            continue;
        }
        if (i == 1) {
            continue;
        }
        if (i == 0) {
            continue;
        }
        if (STA_CK(STATUS_FLAG_2F) && (pSUB || pSUB2) && pG->sub_life <= 0) {
            if (i < 8) {
                CseSeStopBankAll(i);
            }
        } else {
            CseSeStopBankAll(i);
        }
    }
}

void SndBlkStop(u16 blk)
{
    CseSeStopBankAll(blk);
}

int SndEndCheck(u32 guid)
{
    return CseBH4CheckVoiceStatusByGUID(guid) == 0;
}

/* flag: 1 = get ready, 2 = play, 4 = change the volume, 8 = stop, 0x80000000 = go on if it is there */
u32 SndStrReq(int type, int no, u32 flag, int time, int vol, float)
{
    SND_STR* str;
    int id;

    if (DBG_CK(DEBUG_FLAG_4B)) {
        return 0xFFFFFFFF;
    }
    if (flag & 1) {
        str = SndStrSearch(type, no);
        if (type == 1 || !(flag & 0x80000000)) {
            str = NULL;
        }
        if (str == NULL) {
            id = SndStrGetFree();
            if (id == -1) {
                return id;
            }
            str = &pSnd->str[id];
        } else {
            if (str->stop == 1) {
                ADXCS_SetFadeInTime(adxcs[str->id], 120);
                if (type == 0) {
                    ADXCS_SetOutVol(adxcs[str->id], SndAdxSetVol(SndVolCalc(str->vol_def, vol_mas_bgm)));
                } else {
                    ADXCS_SetOutVol(adxcs[str->id], SndAdxSetVol(SndVolCalc(str->vol_def, vol_mas_se)));
                }
                SndAdxStart(adxcs[str->id], type, no);
                str->stop = 0;
                return str->id;
            }
            return 0xFFFFFFFF;
        }
        SND_VOL* tbl;
        if (type == 0) {
            tbl = &bio4bg_p[no];
        } else {
            tbl = &bio4se_p[no];
        }
        str->id = id;
        str->type = type;
        str->no = no;
        if (vol) {
            str->vol = vol;
        } else {
            str->vol = tbl->vol;
            vol = tbl->vol;
        }
        str->vol_def = tbl->vol;
        str->used = 1;
    } else {
        if (no == -1) {
            str = &pSnd->str[type];
        } else {
            str = SndStrSearch(type, no);
            if (str == NULL) {
                return 0xFFFFFFFF;
            }
        }
    }
    if (flag == 8 || (flag == 4 && vol == 0)) {
        str->stop = 1;
    } else {
        str->stop = 0;
    }
    if (flag & 2) {
        pSnd->str_no[type] = no;
    }
    int err = SndAdxStrReq(str->id, no, flag, vol, type, time);
    u32 ret = 0xFFFFFFFF;
    if (err == 0) {
        ret = str->id;
    }
    return ret;
}

int SndAdxStrReq(u32 id, u32 no, u32 flag, int vol, int type, int time)
{
    int ret = 1;

    if (time) {
        time = time * 60 / 200;
    }
    if (flag & 1) {
        ADXCS_Pause(adxcs[id], 1);
        SndAdxStart(adxcs[id], type, no);
        ret = 0;
    }
    if (flag & 2) {
        ADXCS_SetFadeInTime(adxcs[id], time);
        if (type == 0) {
            ADXCS_SetOutVol(adxcs[id], SndAdxSetVol(SndVolCalc(vol, vol_mas_bgm)));
        } else {
            ADXCS_SetOutVol(adxcs[id], SndAdxSetVol(SndVolCalc(vol, vol_mas_se)));
        }
        ADXCS_Pause(adxcs[id], 0);
        ret = 0;
    }
    if (flag == 8) {
        ADXCS_SetFadeOutTime(adxcs[id], time);
        ADXCS_Stop(adxcs[id]);
        if (time == 0) {
            pStat = SndStrSearch(id);
            memset(pStat, 0, sizeof(SND_STR));
        }
        ret = 0;
    }
    if (flag == 4) {
        if (vol == 0) {
            ADXCS_SetFadeOutTime(adxcs[id], time);
            ADXCS_Stop(adxcs[id]);
        } else {
            if (ADXCS_GetFadeStat(adxcs[id]) == 1) {
                ADXCS_CancelFading(adxcs[id]);
            }
            ADXCS_SetVolChangeTime(adxcs[id], time);
            if (type == 0) {
                ADXCS_SetOutVol(adxcs[id], SndAdxSetVol(SndVolCalc(vol, vol_mas_bgm)));
            } else {
                ADXCS_SetOutVol(adxcs[id], SndAdxSetVol(SndVolCalc(vol, vol_mas_se)));
            }
        }
        ret = 0;
    }
    return ret;
}

/* The library counts in tenths of a decibel. */
int SndAdxSetVol(int vol)
{
    s16 tbl[128] = {
        -999, -361, -326, -301, -281, -265, -252, -240, -230, -221, -213, -205,
        -198, -192, -186, -180, -175, -170, -165, -161, -156, -152, -149, -145,
        -141, -138, -135, -132, -128, -126, -123, -120, -117, -115, -112, -110,
        -107, -105, -103, -101, -98, -96, -94, -92, -90, -88, -87, -85,
        -83, -81, -79, -78, -76, -74, -73, -71, -70, -68, -67, -65,
        -64, -62, -61, -60, -58, -57, -56, -54, -53, -52, -51, -49,
        -48, -47, -46, -45, -44, -43, -41, -40, -39, -38, -37, -36,
        -35, -34, -33, -32, -31, -30, -29, -28, -27, -26, -25, -24,
        -24, -23, -22, -21, -20, -19, -18, -18, -17, -16, -15, -14,
        -13, -13, -12, -11, -10, -10, -9, -8, -7, -7, -6, -5,
        -4, -4, -3, -2, -2, -1, 0, 0
    };

    return tbl[vol];
}

int SndStrReq(u32 id, int flag, int time, int vol)
{
    SND_STR* str;

    if (id == 0xFFFFFFFF) {
        return 0;
    }
    if (DBG_CK(DEBUG_FLAG_4B)) {
        return 0;
    }
    str = SndStrSearch(id);
    if (str == NULL) {
        return 0;
    }
    if (flag == 8 || (flag == 4 && vol == 0)) {
        str->stop = 1;
    } else {
        str->stop = 0;
    }
    if (vol == 0 && time == 0 && flag == 2) {
        vol = str->vol_def;
    }
    return SndAdxStrReq(str->id, 0, flag, vol, flag, time) == 0;
}

/* mask: 1 = it is there, 0x10 = it plays */
int SndStrStatusCk(int type, int no, u32 mask)
{
    int stat = -1;
    SND_STR* str;

    if (no == -1) {
        str = &pSnd->str[type];
    } else {
        str = SndStrSearch(type, no);
    }
    if (str) {
        if (ADXCS_GetStat(adxcs[str->id]) == ADXCS_STAT_PREP) {
            stat = 3;
        }
        if (ADXCS_GetStat(adxcs[str->id]) == ADXCS_STAT_PLAYING) {
            stat = 0x13;
        }
        if (stat != -1 && stat & 1) {
            if (stat & mask) {
                return 1;
            }
            return 0;
        }
        str->id = 0;
        str->stop = 0;
        str->used = 0;
    }
    return 0;
}

int SndStrStatusCk(u32 id, u32 mask)
{
    int stat = -1;

    if (ADXCS_GetStat(adxcs[id]) == ADXCS_STAT_PREP) {
        stat = 3;
    }
    if (ADXCS_GetStat(adxcs[id]) == ADXCS_STAT_PLAYING) {
        stat = 0x13;
    }
    if (stat != -1 && stat & 1) {
        if (stat & mask) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/* A player that is free, or else one that was stopped */
static s8 SndStrGetFree()
{
    int i;

    for (i = 0; i < SND_STR_NUM; i++) {
        if (pSnd->str[i].used == 0) {
            return i;
        }
    }
    for (i = 0; i < SND_STR_NUM; i++) {
        if (pSnd->str[i].stop == 1) {
            return i;
        }
    }
    return 0;
}

static SND_STR* SndStrSearch(int type, int no)
{
    for (int i = 0; i < SND_STR_NUM; i++) {
        if (pSnd->str[i].used) {
            SND_STR* str = &pSnd->str[i];
            if (str->type == type && str->no == no) {
                return str;
            }
        }
    }
    return NULL;
}

static SND_STR* SndStrSearch(u32 id)
{
    for (int i = 0; i < SND_STR_NUM; i++) {
        if (pSnd->str[i].used) {
            SND_STR* str = &pSnd->str[i];
            if (str->id == id) {
                return str;
            }
        }
    }
    return NULL;
}

int SndStrVolSet(int type, int no, int vol, int time)
{
    SND_STR* str = SndStrSearch(type, no);
    int ret = 0;

    if (str) {
        ret = SndStrReq(str->id, 4, time, vol);
    }
    return ret;
}

int SndStrVolReset(int type, int no, int time)
{
    SND_STR* str = SndStrSearch(type, no);
    int ret = 0;

    if (str) {
        ret = SndStrReq(str->id, 4, time, str->vol_def);
    }
    return ret;
}

/* A part of the floor that changes the music: FLR_AT from 0x44, type 2 */
struct FLR_BGM {
    u8 on;       /* 0x0: 1, 2 = the volume of the music, 0x10 = play something else */
    u8 set;      /* 0x1: the same bits: set or put back, start or stop */
    s8 vol[2];   /* 0x2 */
    int time[2]; /* 0x4 */
    u16 type;    /* 0xC */
    u16 no;      /* 0xE */
    int str_time; /* 0x10 */
};

/* Every frame */
void SndWatcher()
{
    u32 i;
    SND_STR* str;

    if (STA_CK(STATUS_FLAG_03)) {
        return;
    }
    if (!SPF_CK(STOP_FLAG_14)) {
        SndSeMove();
        SeAtCheck();
    }
    for (i = 0; i < 2; i++) {
    }
    i = pG->field_0x8240[0] & 1;
    str = &pSnd->seq[i];
    if (str->used == 1 && str->vol != str->vol_to && str->vol_add) {
        if (str->vol < str->vol_to) {
            int vol = str->vol + str->vol_add;
            if (vol >= 0x80) {
                str->vol = 0x7F;
            } else {
                str->vol = vol;
            }
            if (str->vol >= str->vol_to) {
                str->vol = str->vol_to;
                str->vol_add = 0;
            }
        } else {
            int vol = str->vol + str->vol_add;
            if (vol >= 0x80) {
                str->vol = 0x7F;
            } else {
                str->vol = vol;
            }
            if (str->vol <= str->vol_to) {
                str->vol = str->vol_to;
                str->vol_add = 0;
            }
        }
        ealMidSeqSetSongVol(str->id, str->vol);
    }
    for (i = 0; i < SND_STR_NUM; i++) {
        str = &pSnd->str[i];
        if (str->used == 1) {
            int stat = ADXCS_GetStat(adxcs[str->id]);
            if (stat == ADXCS_STAT_PLAYEND || stat == ADXCS_STAT_STOP || stat == ADXCS_STAT_ERROR) {
                memset(str, 0, sizeof(SND_STR));
            }
        }
    }
    for (i = 0; i < 32; i++) {
        if (pSnd->em_call[i].used) {
            SND_EM_CALL* call = &pSnd->em_call[i];
            call->cnt--;
            if (call->cnt == 0) {
                memset(call, 0, sizeof(SND_EM_CALL));
            }
        }
    }
    if (STA_CK(STATUS_FLAG_0D)) {
        return;
    }
    if (STA_CK(STATUS_FLAG_74)) {
        return;
    }
    if (STA_CK(STATUS_FLAG_0B)) {
        return;
    }
    if (pSnd->field_0x90 == 0) {
        return;
    }
    FLR_AT* flr = FlrAtCheck(2, &pPL->pos, 0xFF);
    if (flr) {
        FLR_BGM* bgm = (FLR_BGM*)flr->field_0x44;
        for (i = 0; i < 2; i++) {
            if (bgm->on >> i & 1) {
                if (pSnd->flr_id[i] != flr->id) {
                    int ret;
                    if (bgm->set >> i & 1) {
                        ret = SndRoomBgmVolSet(i, bgm->vol[i], bgm->time[i]);
                    } else {
                        ret = SndRoomBgmVolReset(i, bgm->time[i]);
                    }
                    pSnd->flr_id[i] = ret == 1 ? flr->id : -1;
                }
            }
        }
        if (bgm->on & 0x10) {
            if (bgm->set & 0x10) {
                if (bgm->str_time) {
                    SndStrReq(bgm->type, bgm->no, 0x80000003, bgm->str_time, 0, 0.0f);
                } else {
                    SndStrReq(bgm->type, bgm->no, 0x80000003, 0, 0, 0.0f);
                }
            } else {
                if (bgm->str_time) {
                    SndStrReq(bgm->type, bgm->no, 4, bgm->str_time, 0, 0.0f);
                } else {
                    SndStrReq(bgm->type, bgm->no, 8, 0, 0, 0.0f);
                }
            }
        }
    }
}

/* What plays stops, unless the next room has the same. */
static void nextRoomStrCheck()
{
    ROOM_SAVE* save = RoomData.getRoomSavePtr2(pG->next_room_no);

    for (int i = 0; i < SND_STR_NUM; i++) {
        SND_STR* str = &pSnd->str[i];
        int stop = 0;
        if (save == NULL) {
            stop = 1;
        } else {
            u16 no = save->str[0];
            if (str->used) {
                if (!(no & 0x8000) || (no & 0xFF) != str->no) {
                    stop = 1;
                } else if (!(no & 0x4000)) {
                    stop = 1;
                }
            }
        }
        if (stop == 1) {
            if (SndStrStatusCk(str->type, str->no, 0x10)) {
                SndStrReq(i, -1, 4, 400, 0, 0.0f);
            } else {
                SndStrReq(str->id, 8, 0, 0);
            }
        }
    }
}

/* The memory that the music in block 3 needs */
static const u32 bgm_size[17] = {
    125440, 234256, 0, 160623, 129920, 149120, 121856, 152000, 128960,
    133280, 104768, 161312, 0, 0, 194944, 146528, 68416
};

void nextRoomBgmCheck(u16 room)
{
    int change = 1;
    u16 bgm;
    u32* map;
    ROOM_SAVE* save = RoomData.getRoomSavePtr2(room);

    if (save == NULL) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        SND_STR* seq = &pSnd->seq[i];
        if (i == 0) {
            if (save) {
                bgm = save->bgm[0];
                if (bgm & 0x8000) {
                    if ((bgm & 0xFF) == pSnd->bgm_blk[0]) {
                        change = 0;
                        if (!(bgm & 0x4000)) {
                            if (seq->used) {
                                SndRoomBgmVolSet(0, 0, 1);
                                seq->stop = 1;
                            }
                        }
                    }
                } else {
                    map = SpuMap;
                    map += 7;
                    map[0] = 0;
                    CseChangeMemMapPage(0);
                }
            }
            if (change == 1) {
                pSnd->bgm_blk[i] = 0xFF;
                SndBlkOff(i + 3);
                bgm = save->bgm[0];
                if (bgm & 0x8000) {
                    switch (bgm & 0xFF) {
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 11:
                    case 15:
                    case 16:
                        map = SpuMap;
                        map += 7;
                        map[0] = bgm_size[bgm & 0xFF];
                        map[1] = 0x27800;
                        CseChangeMemMapPage(0);
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 10:
                    case 12:
                    case 13:
                    case 14:
                        map = SpuMap;
                        map += 7;
                        map[0] = bgm_size[bgm & 0xFF];
                        map[1] = 0;
                        CseChangeMemMapPage(0);
                        break;
                    }
                }
                if (seq->used) {
                    ealMidSeqStop(i);
                    seq->stop = 1;
                }
            } else {
                if (pG->room_no == 0x210 && room == pG->room_no) {
                    SndRoomBgmStop(0, 0);
                }
            }
        } else {
            if (seq->used) {
                ealMidSeqStop(i);
                seq->stop = 1;
            }
            bgm = save->bgm[0] >> 16;
            if (bgm & 0x8000) {
                map = SpuMap;
                map += 8;
                map[0] = bgm_size[bgm & 0xFF];
                CseChangeMemMapPage(0);
            } else {
                map = SpuMap;
                map += 8;
                map[0] = 0;
                CseChangeMemMapPage(0);
            }
            pSnd->bgm_blk[i] = 0xFF;
            SndBlkOff(i + 3);
        }
    }
}

void nextRoomBgmPreCheck(u16 room)
{
    int change = 1;
    ROOM_SAVE* save = RoomData.getRoomSavePtr2(room);

    if (save) {
        SND_WORK* snd = pSnd;
        u16 bgm = save->bgm[0];
        if (bgm & 0x8000) {
            if ((bgm & 0xFF) == snd->bgm_blk[0]) {
                change = 0;
                if (!(bgm & 0x4000)) {
                    if (snd->seq[0].used) {
                        change = 1;
                    }
                }
            }
        }
        if (change == 1) {
            CseSetBankFade(3, 0, FADE_TIME(100));
        } else {
            if (pG->room_no == 0x210 && room == pG->room_no) {
                CseSetBankFade(3, 0, FADE_TIME(100));
            }
        }
        CseSetBankFade(4, 0, FADE_TIME(100));
    }
}

void SndNextRoomInit()
{
    u32* map = SpuMap;

    map += 12;
    nextRoomStrCheck();
    nextRoomBgmCheck(pG->next_room_no);
    memset(&pSnd->field_0x90, 0, 0xD58);
    SndBlkOff(6);
    SndBlkOff(5);
    for (int i = 0; i < SND_EM_NUM; i++) {
        pSnd->em_blk[i] = 0xFF;
        SndBlkOff(i + 8);
        *map++ = 0;
    }
    SndReadAddrInit();
}

void SndReadAddrInit()
{
}

int SndRoomStartInit()
{
    ROOM_SAVE* save;
    SND_CURVE* curve;
    SND_CURVE_POINT* p;
    u32 i;
    u32 j;

    sndcalc_wait_cnt = 90;
    CseResetMasterFade();
    CseResetBankFade(3);
    CseResetBankFade(4);
    pSnd->stb = (SND_STB*)GetDataExt(pG->room_data, "STB", 0);
    if (pSnd->stb) {
        SndSetReverb();
        for (i = 0; i < 32; i++) {
            if (pSnd->stb->vol_curve[i]) {
                curve = (SND_CURVE*)(pSnd->stb->vol_curve[i] + (u32)pSnd->stb);
                p = curve->point;
                for (j = 0; j < curve->num; j++, p++) {
                    p->dist *= curve->scale;
                }
            }
            if (pSnd->stb->pitch_curve[i]) {
                curve = (SND_CURVE*)(pSnd->stb->pitch_curve[i] + (u32)pSnd->stb);
                p = curve->point;
                for (j = 0; j < curve->num; j++, p++) {
                    p->dist *= curve->scale;
                    p->val *= 100;
                }
            }
            if (pSnd->stb->curve[i]) {
                curve = (SND_CURVE*)(pSnd->stb->curve[i] + (u32)pSnd->stb);
                p = curve->point;
                for (j = 0; j < curve->num; j++, p++) {
                    p->dist *= curve->scale;
                }
            }
        }
    }
    save = RoomData.getRoomSavePtr2(pG->room_no);
    if (save) {
        for (i = 0; i < 6; i++) {
            pSnd->bgm_tbl[i] = save->bgm[i];
            pSnd->str_tbl[i] = save->str[i];
        }
    }
    pSnd->flr_id[0] = -1;
    pSnd->flr_id[1] = -1;
    pSnd->field_0x90 = 1;
    return 0;
}

void SndRoomBgmLoad()
{
    for (int i = 0; i < 2; i++) {
        u16 bgm = pSnd->bgm_tbl[0] >> (i * 16);
        if (bgm & 0x8000) {
            SND_STR* seq = &pSnd->seq[i];
            if (seq->stop) {
                memset(seq, 0, sizeof(SND_STR));
            }
            SndBgmLoad2(bgm & 0xFF, i);
        }
    }
}

void SndRoomBgmStartCheck(u32 first)
{
    s8 vol = 0;
    int start = 0;

    while (bdInitExec) {
        TaskSleep(1);
    }
    if (first) {
        pG->field_0x7ec8 = 0;
    }
    for (int i = 0; i < 2; i++) {
        u16 bgm;
        if (SYS_CK(SYSTEM_FLAG_17) || first) {
            bgm = pSnd->bgm_tbl[pG->field_0x7ec8 + 1] >> (i * 16);
        } else {
            bgm = pSnd->bgm_tbl[0] >> (i * 16);
        }
        if (bgm & 0x8000) {
            if (bgm & 0x4000) {
                start = 1;
            }
            if (bgm & 0x2000) {
                vol = 1;
                start = 1;
            }
            if (pG->room_no == 0x20B) {
                pSnd->flr_id[0] = -1;
                pSnd->flr_id[1] = -1;
            }
            if (pG->room_no == 0x117) {
                if (pG->field_0x7ed0 == 0) {
                    vol = 1;
                }
            }
            if (start == 1) {
                SndRoomBgmStart(i, vol);
            }
        }
    }
}

int SndRoomBgmStart(u8 i, s8 vol)
{
    int ret = 0;
    u16 bgm = pSnd->bgm_tbl[0] >> (i * 16);
    u16 no = bgm >> 8 & 3;

    if (bgm & 0x8000) {
        SND_STR* seq = &pSnd->seq[i];
        if (seq->used == 0 || no != seq->no) {
            SndCall(i + 3, no, NULL, 0, vol, NULL);
            seq->stop = 0;
        } else {
            if (vol == 0) {
                vol = seq->vol_def;
            }
            if (ealMidSeqSetSongVol(seq->id, vol) == 0) {
                seq->vol = vol;
                seq->mute = 0;
            }
            seq->stop = 0;
        }
        ret = 1;
    }
    return ret;
}

void SndRoomBgmStop(u8 i, int time)
{
    SND_STR* seq = &pSnd->seq[i];

    if (seq->used == 1 && seq->stop == 0) {
        seq->stop = 1;
        if (time) {
            ealMidSeqStop(i);
            memset(seq, 0, sizeof(SND_STR));
        } else {
            ealMidSeqStop(i);
            memset(seq, 0, sizeof(SND_STR));
        }
    }
}

int SndRoomBgmVolSet(u8 i, int vol, int time)
{
    SND_STR* seq = &pSnd->seq[i];
    int ret = 0;

    if (seq->used == 1 && seq->stop == 0) {
        if (seq->vol_to != vol || seq->vol_add == 0) {
            seq->vol_to = vol;
            seq->vol_add = SndSeqVolCalc(seq->vol, vol, time);
            ret = 1;
        }
    }
    return ret;
}

int SndRoomBgmVolReset(u8 i, int time)
{
    SND_STR* seq = &pSnd->seq[i];
    int ret = 0;

    if (seq->used == 1 && seq->stop == 0) {
        if (SndRoomBgmVolSet(seq->id, seq->vol_def, time)) {
            ret = 1;
        }
    }
    return ret;
}

int SndRoomBgmMute(u8 i, bool on, s8 sec)
{
    SND_STR* seq = &pSnd->seq[i];
    int ret = 0;
    int time;

    if (sec != -1) {
        time = sec * 200;
    } else {
        time = 1;
    }
    if (seq->used == 1 && seq->stop == 0) {
        if (on == true) {
            if (seq->mute == 0) {
                seq->mute = seq->vol_add == 0 ? seq->vol : seq->vol_to;
                SndRoomBgmVolSet(seq->id, 1, time);
            }
            ret = 1;
        } else {
            if (seq->mute) {
                SndRoomBgmVolSet(seq->id, seq->mute, time);
                ret = 1;
            }
            seq->mute = 0;
        }
    }
    return ret;
}

void SndRoomBgmMuteAll(bool on, s8 sec)
{
    SndRoomBgmMute(0, on, sec);
    SndRoomBgmMute(1, on, sec);
}

void SndRoomStrStartCheck()
{
    u32 str;

    if (SYS_CK(SYSTEM_FLAG_17)) {
        str = pSnd->str_tbl[pG->field_0x7ec8 + 1];
    } else {
        str = pSnd->str_tbl[0];
    }
    if (str & 0x8000) {
        if (str & 0x4000) {
            SndRoomStrStart(1, 0, true);
        }
    }
}

void SndRoomStrStart(u8, u32 sec, bool go_on)
{
    u32 flag = 3;

    if (pG->room_no == 0x51F && STA_CK(STATUS_FLAG_67)) {
        return;
    }
    if (go_on == true) {
        flag |= 0x80000000;
    }
    if (pSnd->str_tbl[0] & 0x8000) {
        u8 no = pSnd->str_tbl[0];
        if (SndStrStatusCk(0, no, 0x10) == 0) {
            if (sec) {
                SndStrReq(0, no, flag, sec * 200, 0, 0.0f);
            } else {
                SndStrReq(0, no, flag, 0, 0, 0.0f);
            }
        } else {
            SND_STR* str = SndStrSearch(0, no);
            if (str->stop) {
                SndStrReq(str->id, 4, 600, str->vol_def);
            }
        }
    }
}

void SndRoomStrStop(int sec)
{
    SND_STR* str = SndStrSearch(0, (u8)pSnd->str_tbl[0]);

    if (str) {
        if (sec) {
            if (str->stop == 0) {
                SndStrReq(str->id, 4, sec * 200, 0);
            }
        } else {
            SndStrReq(str->id, 8, 0, 0);
        }
    }
}

int SndRoomStrVolSet(int vol, int time)
{
    SND_STR* str = SndStrSearch(0, (u8)pSnd->str_tbl[0]);
    int ret = 0;

    if (str) {
        ret = SndStrReq(str->id, 4, time, vol);
    }
    return ret;
}

int SndRoomStrVolReset(int time)
{
    SND_STR* str = SndStrSearch(0, (u8)pSnd->str_tbl[0]);
    int ret = 0;

    if (str) {
        ret = SndStrReq(str->id, 4, time, str->vol_def);
    }
    return ret;
}

int SndVolCalc(u8 vol, u8 master)
{
    return (u8)((float)vol * ((float)master / 127.0f));
}

/* flag: 1 = sounds, 2 = music; 0x10000 = set */
int SndSetMasterVol(u32 flag, u8 vol)
{
    int ret = 0;

    if (flag & 1) {
        if (flag & 0x10000) {
            vol_mas_se = vol;
            for (int i = 0; i < SND_STR_NUM; i++) {
                if (pSnd->str[i].used) {
                    ADXCS_SetVolChangeTime(adxcs[pSnd->str[i].id], 60);
                    ADXCS_SetOutVol(adxcs[pSnd->str[i].id], SndAdxSetVol(SndVolCalc(pSnd->str[i].vol, vol_mas_se)));
                }
            }
            ret = 1;
        } else if (flag & 0x20000) {
            return ret;
        }
    } else if (flag & 2) {
        if (flag & 0x10000) {
            vol_mas_bgm = vol;
            for (int i = 0; i < SND_STR_NUM; i++) {
                if (pSnd->str[i].used) {
                    ADXCS_SetVolChangeTime(adxcs[pSnd->str[i].id], 60);
                    ADXCS_SetOutVol(adxcs[pSnd->str[i].id], SndAdxSetVol(SndVolCalc(pSnd->str[i].vol, vol_mas_bgm)));
                }
            }
            ret = 1;
        }
    }
    return ret;
}

void SndSetOutputMode(u32 mode, u8)
{
    pSys->sound_mode = mode;
    switch (mode) {
    case 0:
        CseSetSoundMode(CSE_SOUND_MONO);
        break;
    case 1:
        CseSetSoundMode(CSE_SOUND_STEREO);
        break;
    case 2:
        CseSetSoundMode(CSE_SOUND_SURROUND);
        break;
    }
    if (pSys->sound_mode == CSE_SOUND_MONO) {
        ADXT_SetOutputMono(1);
    } else {
        ADXT_SetOutputMono(0);
    }
}

/* A matrix from its axes and its position */
static inline void SetAxisMatrix(Mtx m, const Vec& x, const Vec& y, const Vec& z, const Vec& pos)
{
    m[0][0] = x.x;
    m[0][1] = x.y;
    m[0][2] = x.z;
    m[0][3] = 0.0f;
    m[1][0] = y.x;
    m[1][1] = y.y;
    m[1][2] = y.z;
    m[1][3] = 0.0f;
    m[2][0] = z.x;
    m[2][1] = z.y;
    m[2][2] = z.z;
    m[2][3] = 0.0f;
    m[3][0] = pos.x;
    m[3][1] = pos.y;
    m[3][2] = pos.z;
    m[3][3] = 1.0f;
}

/* Where a sound is, seen by the camera, but from the place of the player */
static void SndCalcPos(float* ang, float* ang_x, float* dist, tagVec* pos)
{
    CAMERA* cam = &pG->camera;

    if (pos) {
        Vec v;
        Vec x;
        Vec y = { 0.0f, 1.0f, 0.0f };
        Vec z;
        Mtx m;
        Mtx inv;

        x.x = pG->camera.mtx[0][0];
        x.y = pG->camera.mtx[0][1];
        x.z = pG->camera.mtx[0][2];
        PSVECCrossProduct(&x, &y, &z);
        SetAxisMatrix(m, x, y, z, pPL->pos);
        PSMTXInverse(m, inv);
        PSMTXMultVec(inv, (Vec*)pos, &v);
        if (ang) {
            *ang = -Vu0Atan2f(v.x, -v.z);
        }
        if (ang_x) {
            *ang_x = Vu0Atan2f(v.y, -v.z);
        }
        if (dist) {
            *dist = SQRTF((pos->x - cam->pos.x) * (pos->x - cam->pos.x) + (pos->y - cam->pos.y) * (pos->y - cam->pos.y)
                + (pos->z - cam->pos.z) * (pos->z - cam->pos.z));
        }
    }
}

/* Every frame: the volume, direction and pitch of the sounds that move */
static void SndSeMove()
{
    SND_SE_CALC calc;
    SE_PARAM param;
    float ang;
    float dist;

    memset(&calc, 0, sizeof(calc));
    for (u32 i = 0; i < SND_SE_NUM; i++) {
        SND_SE* se = &pSnd->se[i];
        if (se->flag == 0) {
            continue;
        }
        if ((pG->field_0x8240[0] & 1) != (i & 1)) {
            continue;
        }
        if (--sndcalc_wait_cnt < 0) {
            sndcalc_wait_cnt = 0;
            if ((pG->field_0x8240[0] & 7) == (i & 7)) {
                if (CseBH4CheckVoiceStatusByGUID(se->guid) == 0) {
                    if (se->guid2) {
                        SndStop(se->guid2, 0);
                    }
                    memset(se, 0, sizeof(SND_SE));
                    continue;
                }
            }
        }
        if (se->flag & 0x40) {
            continue;
        }
        SND_SIT* sit = Snd_get_sit_adrs(se->blk, se->no);
        if (se->model) {
            if (se->model->isAlive()) {
                SndCalcPos(&ang, NULL, &dist, se->pos_p);
                se->pos.x = se->pos_p->x;
                se->pos.y = se->pos_p->y;
                se->pos.z = se->pos_p->z;
            } else {
                SndCalcPos(&ang, NULL, &dist, &se->pos);
            }
        } else if (se->pos_p) {
            SndCalcPos(&ang, NULL, &dist, se->pos_p);
            se->pos.x = se->pos_p->x;
            se->pos.y = se->pos_p->y;
            se->pos.z = se->pos_p->z;
        } else {
            SndCalcPos(&ang, NULL, &dist, &se->pos);
        }
        if (se->floor) {
            calc.vol = sit->vol;
            calc.vol2 = sit->vol2;
            SndSetFloorVol(sit, &calc.vol, &calc.vol2);
        } else {
            if (se->dist) {
                calc.vol = SndGetDistVol(sit->vol, se->vol_curve, dist);
                calc.vol2 = SndGetDistVol(sit->vol2, se->vol2_curve, dist);
                SndSetWallVol(sit, &calc.vol, &calc.vol2, &se->pos);
                SndSetAreaVol(sit, &calc.vol, &calc.vol2, &se->pos);
                SndSetFloorVol(sit, &calc.vol, &calc.vol2);
                calc.pitch = SndGetDistPitch(se->pitch_curve, dist);
            }
            if (se->dir) {
                if (sit->pan < 0) {
                    calc.pan = SndGetPan(ang);
                } else {
                    calc.pan = sit->pan;
                }
                if (sit->pan2 < 0) {
                    calc.pan2 = SndGetPan2(ang);
                } else {
                    calc.pan2 = sit->pan2;
                }
            }
        }
        memset(&param, 0, sizeof(param));
        if (se->floor) {
            param.flag = SE_FLAG_VOL;
        } else {
            if (se->dist) {
                param.flag = SE_FLAG_VOL;
            }
            if (calc.pitch) {
                param.flag |= SE_FLAG_PITCH;
            }
            if (se->dir) {
                param.flag |= SE_FLAG_PAN;
            }
        }
        if (pSys->sound_mode == CSE_SOUND_SURROUND && sit->kind) {
            u8 attr; /* FAKE: a direct store of the numbers keeps the 2 in a register for the whole loop */
            if (sit->attr == -1) {
                attr = 0xF;
                param.attr = attr;
            } else {
                attr = 2;
                param.attr = attr;
            }
            if (calc.pan2 < 0x40) {
                param.attr |= 0x80;
            }
            if (calc.pan > 0x40) {
                param.attr |= 0x40;
            }
            param.vol = calc.vol2;
        } else {
            param.vol = calc.vol;
        }
        param.pan = calc.pan;
        param.pitch = calc.pitch;
        param.song_vol = 0x7F;
        param.song_pan = 0x7F;
        param.flag |= SE_FLAG_GUID;
        param.guid = se->guid;
        mlSeSetRealTimeParam(&param);
        if (param.flag & SE_FLAG_VOL) {
            se->vol = param.vol;
        }
        if (sit->flag & 0x2000) {
            sit++;
            param.flag = 0;
            if (se->floor) {
                param.flag = SE_FLAG_VOL;
            } else {
                if (se->dist) {
                    param.flag = SE_FLAG_VOL;
                }
                if (calc.pitch) {
                    param.flag |= SE_FLAG_PITCH;
                }
                if (se->dir) {
                    param.flag |= SE_FLAG_PAN;
                }
            }
            if (pSys->sound_mode == CSE_SOUND_SURROUND && sit->kind) {
                param.vol = calc.vol2;
            } else {
                param.vol = calc.vol;
            }
            param.pan = calc.pan;
            param.pitch = calc.pitch;
            param.song_vol = 0x7F;
            param.song_pan = 0x7F;
            param.flag |= SE_FLAG_GUID;
            param.guid = se->guid2;
            mlSeSetRealTimeParam(&param);
        }
    }
}

void SndAllStop()
{
    CseSeStopAll();
    ealMidSeqStop(0);
    ealMidSeqStop(1);
    memset(&pSnd->seq[0], 0, sizeof(SND_STR));
    memset(&pSnd->seq[1], 0, sizeof(SND_STR));
    for (int i = 0; i < SND_STR_NUM; i++) {
        if (pSnd->str[i].used) {
            SndStrReq(pSnd->str[i].id, 8, 0, 0);
        }
    }
}

void SndAllStopMovie()
{
    SndBlkStop(1);
    SndBlkStop(2);
    SndRoomBgmMuteAll(true, 0);
    if (pG->room_no != 0x333 && pG->room_no != 0x317 && pG->room_no != 0x212 && pG->room_no != 0x332
        && pG->room_no != 0x51F && pG->room_no != 0x331 && pG->room_no != 0x119 && pG->room_no != 0x51D
        && pG->room_no != 0x500 && pG->room_no != 0x226) {
        for (int i = 0; i < SND_STR_NUM; i++) {
            if (pSnd->str[i].used) {
                SndStrReq(pSnd->str[i].id, 8, 200, 0);
            }
        }
    }
}

void SndAllFadeOut(int sec)
{
    SndSeStopDoor();
    SndSeqFadeOutAll_sec(3, sec);
    for (int i = 0; i < SND_STR_NUM; i++) {
        if (pSnd->str[i].used) {
            SndStrReq(i, -1, 4, sec * 200, 0, 0.0f);
        }
    }
}

void SndAllFadeOutDead()
{
    int sec = 2;

    if (pG->room_no == 0x310) {
        SndBlkStop(6);
    }
    SndSeqFadeOutAll_sec(3, sec);
    for (int i = 0; i < SND_STR_NUM; i++) {
        if (pSnd->str[i].used) {
            SndStrReq(i, -1, 4, sec * 200, 0, 0.0f);
        }
    }
}

/* The sounds go on without being heard. */
void Snd_se_pause_on2()
{
    SE_PARAM param;

    for (int i = 0; i < SND_SE_NUM; i++) {
        SND_SE* se = &pSnd->se[i];
        if (se->flag) {
            memset(&param, 0, sizeof(param));
            param.flag = SE_CHG_VOL | SE_CHG_PITCH;
            param.vol = 0;
            param.pitch = -0x8000;
            mlSeChgGuid(se->guid, &param);
            if (se->guid2) {
                mlSeChgGuid(se->guid2, &param);
            }
        }
    }
}

void Snd_se_pause_off2()
{
    SE_PARAM param;

    for (int i = 0; i < SND_SE_NUM; i++) {
        SND_SE* se = &pSnd->se[i];
        if (se->flag) {
            SND_SIT* sit = Snd_get_sit_adrs(se->blk, se->no);
            memset(&param, 0, sizeof(param));
            param.flag = SE_CHG_VOL | SE_CHG_PITCH;
            param.vol = se->vol;
            param.pitch = sit->pitch;
            mlSeChgGuid(se->guid, &param);
            if (se->guid2) {
                mlSeChgGuid(se->guid2, &param);
            }
        }
    }
}

void SndSePause(u32 on, short)
{
    if (on == 1) {
        Snd_se_pause_on2();
    } else {
        Snd_se_pause_off2();
    }
}

void SndSeAbsPause()
{
    Snd_se_pause_on2();
}

void SndSePauseAll(u32 on)
{
    SndSePause(on, -1);
}

/* The music of a room from now on: one of the cases of its table */
int SndBgmTblSet(u16 room, u8 no)
{
    ROOM_SAVE* save = RoomData.getRoomSavePtr2(room);
    SND_BGM_TBL* tbl = NULL;
    int ret = 0;

    if (save) {
        u16* p = (u16*)((u32)SndMem.bgm + SndMem.bgm->room);
        u8 i = 0;
        u32* data;
        for (;; i++) {
            if (*p == 0xFFFF) {
                break;
            }
            if (*p != room) {
                p++;
            } else {
                data = (u32*)((u32)SndMem.bgm + SndMem.bgm->data);
                tbl = (SND_BGM_TBL*)((u32)data + data[i]);
                break;
            }
        }
        if (tbl) {
            for (u8 i = 0; i < tbl->num; i++) {
                if (tbl->item[i].no == no) {
                    for (u8 j = 0; j < 6; j++) {
                        save->bgm[j] = tbl->item[i].bgm[j];
                        save->str[j] = tbl->item[i].str[j];
                        if (room == pG->room_no) {
                            pSnd->bgm_tbl[j] = tbl->item[i].bgm[j];
                            pSnd->str_tbl[j] = tbl->item[i].str[j];
                        }
                    }
                    ret = 1;
                    break;
                }
            }
        }
    }
    return ret;
}

/* The same without remembering it */
int SndBgmTblSet2(u16 room, u8 no)
{
    ROOM_SAVE* save = RoomData.getRoomSavePtr2(room);
    SND_BGM_TBL* tbl = NULL;
    int ret = 0;

    if (save) {
        u16* p = (u16*)((u32)SndMem.bgm + SndMem.bgm->room);
        u8 i = 0;
        u32* data;
        for (;; i++) {
            if (*p == 0xFFFF) {
                break;
            }
            if (*p != room) {
                p++;
            } else {
                data = (u32*)((u32)SndMem.bgm + SndMem.bgm->data);
                tbl = (SND_BGM_TBL*)((u32)data + data[i]);
                break;
            }
        }
        if (tbl) {
            for (u8 i = 0; i < tbl->num; i++) {
                if (tbl->item[i].no == no) {
                    for (u8 j = 0; j < 6; j++) {
                        pSnd->bgm_tbl[j] = tbl->item[i].bgm[j];
                        pSnd->str_tbl[j] = tbl->item[i].str[j];
                    }
                    ret = 1;
                    break;
                }
            }
        }
    }
    return ret;
}

/* kind: 1 = the first piece of music, 2 = the second, 4 = the stream */
void SndBgmTblSetEnable(u32 kind, bool keep)
{
    ROOM_SAVE* save = RoomData.getRoomSavePtr(pG->room_no);

    for (u32 i = 0; i < 6; i++) {
        if (kind & 1) {
            if (pSnd->bgm_tbl[i] & 0x8000) {
                pSnd->bgm_tbl[i] |= 0x4000;
            }
            if (keep == true && save) {
                if (save->bgm[i] & 0x8000) {
                    save->bgm[i] |= 0x4000;
                }
            }
        }
        if (kind & 2) {
            if (pSnd->bgm_tbl[i] & 0x80000000) {
                pSnd->bgm_tbl[i] |= 0x40000000;
            }
            if (keep == true && save) {
                if (save->bgm[i] & 0x80000000) {
                    save->bgm[i] |= 0x40000000;
                }
            }
        }
        if (kind & 4) {
            if (pSnd->str_tbl[i] & 0x8000) {
                pSnd->str_tbl[i] |= 0x4000;
            }
            if (keep == true && save) {
                if (save->str[i] & 0x8000) {
                    save->str[i] |= ~0x4000;
                }
            }
        }
    }
}

void SndBgmTblSetDisable(u32 kind, bool keep)
{
    ROOM_SAVE* save = RoomData.getRoomSavePtr(pG->room_no);

    for (u32 i = 0; i < 6; i++) {
        if (kind & 1) {
            if (pSnd->bgm_tbl[i] & 0x8000) {
                pSnd->bgm_tbl[i] &= ~0x4000;
            }
            if (keep == true && save) {
                if (save->bgm[i] & 0x8000) {
                    save->bgm[i] &= ~0x4000;
                }
            }
        }
        if (kind & 2) {
            if (pSnd->bgm_tbl[i] & 0x80000000) {
                pSnd->bgm_tbl[i] &= ~0x40000000;
            }
            if (keep == true && save) {
                if (save->bgm[i] & 0x80000000) {
                    save->bgm[i] &= ~0x40000000;
                }
            }
        }
        if (kind & 4) {
            if (pSnd->str_tbl[i] & 0x8000) {
                pSnd->str_tbl[i] &= ~0x4000;
            }
            if (keep == true && save) {
                if (save->str[i] & 0x8000) {
                    save->str[i] &= ~0x4000;
                }
            }
        }
    }
}

void SndSubScreenInit()
{
    SPF_ON(STOP_FLAG_14);
    SndSetMasterVol(0x10002, 33);
    CseSetBankFade(3, 0x20, FADE_TIME(1000));
    CseSetBankFade(4, 0x20, FADE_TIME(1000));
    SndSePauseAll(1);
}

void SndSubScreenExit()
{
    SndSetMasterVol(0x10002, 100);
    SndSePauseAll(0);
    CseResetBankFade(3);
    CseResetBankFade(4);
    SPF_OFF(STOP_FLAG_14);
}

void SndEventStrStop(u32 sec)
{
    for (u32 i = 0; i < SND_STR_NUM; i++) {
        SND_STR* str = &pSnd->str[i];
        if (str->used && str->type == 1) {
            if (sec) {
                SndStrReq(str->id, 4, sec * 200, 0);
            } else {
                SndStrReq(str->id, 8, sec * 200, 0);
            }
        }
    }
}

void SndEventInit()
{
    SPF_ON(STOP_FLAG_14);
    SndSePauseAll(1);
    SndRoomBgmMuteAll(true, 2);
}

void SndEventEnd()
{
    SPF_OFF(STOP_FLAG_14);
    SndSePauseAll(0);
    CseResetMasterFade();
    if (pG->room_no != 0x51F) {
        for (int i = 0; i < 2; i++) {
            if (SndRoomBgmMute(i, false, 1) == 0) {
                if (pSnd->seq[i].used == 0) {
                    u16 bgm = pSnd->bgm_tbl[0] >> (i * 16);
                    if (bgm & 0x8000) {
                        Snd_get_sit_adrs(i + 3, bgm >> 8 & 3);
                        SndRoomBgmStart(i, 1);
                    }
                }
            }
        }
    }
}

/* A free block for the sounds of an enemy, -1 = they are there or there is none */
int SndEmDataReadCheck(u32 id)
{
    for (int i = 0; i < SND_EM_NUM; i++) {
        if (Flg_ck(pSnd->blk_flag, i + 8) == 0) {
            return i;
        }
        if (pSnd->em_blk[i] == id) {
            return -1;
        }
    }
    return -1;
}

/* The data of a block were read. */
void SndBlkInit(u32 blk, u32 id, u32 no)
{
    switch (blk) {
    case 8:
        blk = no + 8;
        pSnd->em_blk[no] = id;
        break;
    case 3:
    case 4:
        pSnd->bgm_blk[blk - 3] = id;
        break;
    }
    if (blk != 3 && blk != 4) {
        SndSetSBL(blk);
    }
    Flg_on(pSnd->blk_flag, blk);
}

/* Lists of the sounds of which one is taken at random */
void SndSetSBL(u32 blk)
{
    u32 num = sitsize[blk] / sizeof(SND_SIT);
    u32* ofs = (u32*)sblBuf[blk];
    u16* p = (u16*)(ofs + 32);
    u32 j;

    *ofs = 0;
    for (int i = 1; i < 32; i++) {
        SND_SIT* sit = (SND_SIT*)sitBuf[blk];
        int cnt = 0;
        ofs++;
        for (j = 0; j < num; j++) {
            if (i == sit[j].rnd) {
                cnt++;
            }
        }
        if (cnt == 0) {
            *ofs = 0;
        } else {
            *ofs = (u32)p - (u32)sblBuf[blk];
            u16* head = p;
            *p++ = 0;
            *p++ = 0xFFFF;
            for (j = 0; j < num; j++) {
                if (i == sit[j].rnd) {
                    (*head)++;
                    *p++ = j;
                }
            }
        }
    }
}

void SndBgmLoad2(u16 no, u32 blk)
{
    static const char* bgm_name[17][2] = {
        { "bgm/mi000_a.snd", "bgm/mi000_b.snd" },
        { "bgm/mi001_a.snd", "bgm/mi001_b.snd" },
        { NULL, NULL },
        { "bgm/mi003_a.snd", "bgm/mi003_b.snd" },
        { "bgm/mi004_a.snd", "bgm/mi004_b.snd" },
        { "bgm/mi005_a.snd", "bgm/mi005_b.snd" },
        { "bgm/mi006_a.snd", "bgm/mi006_b.snd" },
        { "bgm/mi007_a.snd", "bgm/mi007_b.snd" },
        { "bgm/mi008_a.snd", "bgm/mi008_b.snd" },
        { "bgm/mi009_a.snd", "bgm/mi009_b.snd" },
        { "bgm/mi010_a.snd", "bgm/mi010_b.snd" },
        { "bgm/mi011_a.snd", "bgm/mi011_b.snd" },
        { NULL, NULL },
        { NULL, NULL },
        { "bgm/mi014_a.snd", "bgm/mi014_b.snd" },
        { "bgm/mi015_a.snd", "bgm/mi015_b.snd" },
        { "bgm/mi016_a.snd", "bgm/mi016_b.snd" }
    };

    if (SndBgmDataReadCheck(no) != -1) {
        const char* name = bgm_name[no][blk];
        if (name) {
            int id = DvdReadN(name, 0, 0, 0, 0, 0x8001, SOURCE_FILE, 5447);
            Dvd.ReadCheck(id, NULL, NULL, NULL);
        }
    }
}

int SndBgmDataReadCheck(u32 id)
{
    for (int i = 0; i < 2; i++) {
        if (Flg_ck(pSnd->blk_flag, i + 3) == 0) {
            return i;
        }
        if (pSnd->bgm_blk[i] == id) {
            return -1;
        }
    }
    return -1;
}

void SndSetReverb()
{
    CSE_EFFECT effect;
    s16* reverb;

    effect.mode = 4;
    effect.depth = 0;
    effect.delay = 0;
    effect.feedback = 0;
    reverb = &pSnd->stb->reverb;
    if (*reverb >= 70) {
        effect.depth = 1500;
    } else if (*reverb >= 50) {
        effect.depth = 1000;
    }
    CseSetEffect(1, &effect);
}

void SndCseInit()
{
    int id;
    int i;
    u32* map;

    ealMidSeqInit(0x13);
    id = DvdRead(0x16D, (u32)SpuMap, 0, 0, 0, 1, SOURCE_FILE, 6010);
    while (Dvd.ReadCheck(id, NULL, NULL, NULL) != 1) {
    }
    map = SpuMap;
    map += 4;
    for (i = 0; i < 14; i++) {
        *map++ = 0;
    }
    map = SpuMap;
    map += 4;
    *map++ = 125000;
    *map++ = 360000;
    *map++ = 100000;
    map[0] = 0x27800;
    map[1] = 0x27800;
    CseRegistMemMap(SpuMap);
    CseChangeMemMapPage(0);
}

int SndCseHdAddrInit(u32 blk, u32 kind, u32 size)
{
    if (kind == SND_ADR_TSB) {
        Flg_on(&sitfg, blk);
        u8* adr = tsbBuf[blk - 3];
        CseRegistTsb(blk, adr);
        return (u32)adr;
    }
    if (kind == SND_ADR_PHD) {
        u8* adr = phdBuf[blk];
        CseRegistPhd(blk, adr);
        return (u32)adr;
    }
    if (kind == SND_ADR_SIT) {
        Flg_on(&sitfg, blk);
        sitsize[blk] = size;
        return (u32)sitBuf[blk];
    }
    if (kind == SND_ADR_SEQ) {
        return (u32)seqBuf[blk - 3];
    }
    return 0;
}

int SndCseBdAddrInit(u32 size)
{
    bdBuf_p = (u32)temp_mem_alloc(size, NULL, 0);
    return bdBuf_p;
}

/* Send a block to the memory of the sound processor. What plays there must be over first. */
void SndCseBdInit(u32 blk, u32 size)
{
    u32 adr = bdBuf_p;
    u32* map;
    u32 i;

    if (bdInitExec) {
        SndCseBdInitReq(blk, size, adr);
    }
    bdInitExec = 1;
    if (blk >= 5) {
        map = SpuMap;
        map += 4;
        map += blk;
        *map = size;
        CseChangeMemMapPage(0);
    }
    if (blk == 5) {
        u32 end = 0;
        map = SpuMap;
        map += 4;
        for (i = 0; i < 6; i++) {
            if (i == 0) {
                end = 0;
            } else {
                end += *map;
                map++;
            }
        }
        end += size;
        if (snd_room_addr < end) {
            if (doorse_guid) {
                while (SndEndCheck(doorse_guid) != 1) {
                    TaskSleep(1);
                }
                doorse_guid = 0;
            }
        }
    }
    if (blk == 6) {
        map = SpuMap;
        map += 4;
        for (i = 0; i < 7; i++) {
            if (i == 0) {
                snd_room_addr = 0;
            } else {
                snd_room_addr = *map + snd_room_addr;
                map++;
            }
        }
    }
    if (blk == 6) {
        if (doorse_guid) {
            while (SndEndCheck(doorse_guid) != 1) {
                TaskSleep(1);
            }
            doorse_guid = 0;
        }
    }
    CseSeStopBankAll(blk);
    SubScreenWait2(5);
    TaskSleep(1);
    CseDownloadBd(blk, (void*)adr, size, 0);
    while (CseCheckDownloadStatus(0)) {
        SubScreenWait2(5);
        TaskSleep(1);
    }
    Mem_free((void*)adr);
    bdInitExec = 0;
}

void SndCseBdInitReq(u32 blk, u32 size, u32 adr)
{
    bdInitExec2 = 1;
    if (TaskStatus(4) && bdInitReqExec == 0) {
        while (bdInitExec) {
            SubScreenWait2(5);
            TaskSleep(1);
        }
        bdBuf_p = adr;
        SndCseBdInit(blk, size);
    } else {
        for (int i = 0; i < 8; i++) {
            if (bdList[i].adr == 0) {
                bdList[i].blk = blk;
                bdList[i].size = size;
                bdList[i].adr = adr;
                break;
            }
        }
        if (bdInitReqExec == 0) {
            TaskExec(4, (void*)SndCseBdInitTask, NULL);
            bool on = SYS_CK(SYSTEM_FLAG_15) != 0;
            if (!on) {
                SYS_ON(SYSTEM_FLAG_15);
            }
            SubScreenWait2(5);
            TaskSleep(1);
            if (!on) {
                SYS_OFF(SYSTEM_FLAG_15);
            }
        }
    }
    bdInitExec2 = 0;
}

/* Task 4: works off the list */
static void SndCseBdInitTask(void*)
{
    bdInitReqExec = 1;
    while (bdList[0].adr) {
        while (bdInitExec) {
            SubScreenWait2(5);
            TaskSleep(1);
        }
        bdBuf_p = bdList[0].adr;
        SndCseBdInit(bdList[0].blk, bdList[0].size);
        for (int i = 0; i < 7; i++) {
            bdList[i] = bdList[i + 1];
        }
        bdList[7].adr = 0;
    }
    bdInitReqExec = 0;
    TaskExit();
}

/* A piece that is in the seamless movies too is played from there, where the next bytes of the disc are. */
static void SndAdxStart(ADXCS player, int type, int no)
{
    static u16 fno_old = 0;
    int dir = 0;
    int file = DVDGetSndNo(type, no);
    u16 fno;

    if ((file == 0x36 && pG->room_no == 0x226)
        || (file == 0x32 && (pG->room_no == 0x332 || pG->room_no == 0x333))
        || (file == 0x8C && pG->room_no == 0x333)) {
        for (fno = 0x1202; fno & 0xFFF; fno--) {
            if (strcmp(DVDIndexToName(dir, file), DVDIndexToName(fno)) == 0) {
                break;
            }
        }
        if (fno & 0xFFF) {
            dir = fno >> 12;
            file = fno & 0xFFF;
        }
    } else if (Sofdec.isPlay()) {
        fno = Sofdec.GetFno() + 1;
        if (strcmp(DVDIndexToName(dir, file), DVDIndexToName(fno)) == 0) {
            dir = fno >> 12;
            file = fno & 0xFFF;
        }
    } else if (fno_old >> 12) {
        if (file == 1 || file == 0x1E) {
            if (fno_old >> 12 == 1) {
                fno = 0x11FB;
            } else {
                fno = 0x2001;
            }
        } else {
            fno = fno_old;
        }
        for (int i = 0; i < 8; fno++, i++) {
            if (strcmp(DVDIndexToName(dir, file), DVDIndexToName(fno)) == 0) {
                dir = fno >> 12;
                file = fno & 0xFFF;
                break;
            }
        }
    }
    ADXCS_StartAfs(player, dir, file);
    if (strcmp(DVDIndexToName(dir, file), DVDIndexToName(0x1E))) {
        fno_old = file | dir << 12;
    }
}

void SndAdxInit()
{
    ADXCS_CPRM prm;
    int size;

    memset(&prm, 0, sizeof(prm));
    prm.field_0x00 = 3;
    prm.max_nch = 2;
    prm.sfreq = 48000;
    prm.field_0x0c = 0;
    prm.field_0x10 = 1;
    prm.field_0x14 = 1;
    prm.field_0x18 = 0;
    prm.field_0x20 = 0;
    prm.field_0x1c = 0;
    ADXCS_Init();
    size = ADXCS_CalcWorkCprm(&prm);
    for (int i = 0; i < 3; i++) {
        adxcs_work[i] = mem_alloc(size, NULL, 0, true, 13, 16);
        adxcs[i] = ADXCS_Create(&prm, adxcs_work[i], size);
    }
}

/* Is something still on its way to the sound processor? */
int SndReadcheck()
{
    if (bdInitExec2 == 1) {
        return 1;
    }
    return bdInitExec;
}

inline void SndSeqFadeOutAll_sec(u8, u8)
{
    SndRoomBgmVolSet(0, 0, 1);
    SndRoomBgmVolSet(1, 0, 1);
}
