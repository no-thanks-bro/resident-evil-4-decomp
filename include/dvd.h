#ifndef DVD_H
#define DVD_H

#include "types.h"

struct cAramQueue;
class cDvdQueue;

struct DVD_READINFO {
    long field_0x00;                 /* 0x00 ? */
    long field_0x08;                 /* 0x08 ? */
    long field_0x10;                 /* 0x10 ? */
    long field_0x18;                 /* 0x18 ? */
    long field_0x20;                 /* 0x20 ? */
    long field_0x28;                 /* 0x28 ? */
    long field_0x30;                 /* 0x30 ? */
    u8 field_0x38[6][0x20];          /* 0x38 ?: long first in each */
    u8 field_0xf8[0x8];              /* 0xF8 */
    long field_0x100;                /* 0x100 ? */
    long field_0x108;                /* 0x108 ? */
    long field_0x110;                /* 0x110 ? */
    u8 field_0x118[7][0x20];         /* 0x118 ?: long first in each */
    u8 field_0x1f8[0x8];             /* 0x1F8 */
    s32 field_0x200;                 /* 0x200 ? */
    s32 field_0x204;                 /* 0x204 ? */
    /* size 0x208 or more */
};

struct cAramQueue {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    cAramQueue* field_0x14;          /* 0x14 */
    /* size 0x18 or more */
};

class cDvdQueue {
public:
    s32 field_0x00;                  /* 0x00 */
    s8 field_0x04;                   /* 0x04 */
    s8 field_0x05;                   /* 0x05 */
    u8 field_0x06[0x2e];             /* 0x06 */
    cDvdQueue* field_0x34;           /* 0x34 */
    u8 field_0x38[0x4];              /* 0x38 */
    s32 field_0x3c;                  /* 0x3C ? */
    u8 field_0x40[0x8];              /* 0x40 */
    s32 field_0x48;                  /* 0x48 */
    u16 field_0x4c;                  /* 0x4C ? */
    u8 field_0x4e;                   /* 0x4E */
    u8 field_0x4f;                   /* 0x4F */
    void* field_0x50;                /* 0x50 ? */
    s32 field_0x54;                  /* 0x54 */
    s32 field_0x58;                  /* 0x58 */
    s32 field_0x5c;                  /* 0x5C */
    s32 field_0x60;                  /* 0x60 */
    s32 field_0x64;                  /* 0x64 ? */
    s32 field_0x68;                  /* 0x68 */
    s32 field_0x6c;                  /* 0x6C ? */
    s32 field_0x70;                  /* 0x70 ? */
    s32 field_0x74;                  /* 0x74 ? */
    s32 field_0x78;                  /* 0x78 */
    s32 field_0x7c[2];               /* 0x7C ? */
    s32 field_0x84;                  /* 0x84 ? */
    u8 field_0x88[0x20];             /* 0x88 */
    u8 field_0xa8;                   /* 0xA8 */
    u8 field_0xa9;                   /* 0xA9 */
    u8 field_0xaa;                   /* 0xAA */
    s8 field_0xab;                   /* 0xAB */
    u8 field_0xac[0x20];             /* 0xAC */
    s32 field_0xcc;                  /* 0xCC ? */
    u8 field_0xd0[0x4];              /* 0xD0 */
    s32 field_0xd4;                  /* 0xD4 ? */
    u8 field_0xd8[0x4];              /* 0xD8 */
    s32 field_0xdc;                  /* 0xDC ? */
    u8 field_0xe0[0x4];              /* 0xE0 */
    s32 field_0xe4;                  /* 0xE4 ? */
    u8 field_0xe8[0x4];              /* 0xE8 */
    s32 field_0xec;                  /* 0xEC ? */
    u8 field_0xf0[0x4];              /* 0xF0 */
    s32 field_0xf4;                  /* 0xF4 ? */
    u8 field_0xf8[0x4];              /* 0xF8 */
    s32 field_0xfc;                  /* 0xFC ? */
    u8 field_0x100[0x4];             /* 0x100 */
    u8 field_0x104[6][0x20];         /* 0x104 ?: int first in each */
    u8 field_0x1c4[0x8];             /* 0x1C4 */
    s32 field_0x1cc;                 /* 0x1CC ? */
    u8 field_0x1d0[0x4];             /* 0x1D0 */
    s32 field_0x1d4;                 /* 0x1D4 ? */
    u8 field_0x1d8[0x4];             /* 0x1D8 */
    s32 field_0x1dc;                 /* 0x1DC ? */
    u8 field_0x1e0[0x4];             /* 0x1E0 */
    u8 field_0x1e4[7][0x20];         /* 0x1E4 ?: int first in each */
    u8 field_0x2c4[0x8];             /* 0x2C4 */
    s32 field_0x2cc;                 /* 0x2CC */
    s32 field_0x2d0;                 /* 0x2D0 ? */
    s32 field_0x2d4;                 /* 0x2D4 */
    u16 field_0x2d8;                 /* 0x2D8 ? */
    u8 field_0x2da[0x2];             /* 0x2DA */
    /* size 0x2DC or more */

    void trans2mram(u32, u32, u32);
    void trans2aram(u32, u32, u32);
    void readInit();
    void readMain();
    void readCancelWait();
    void readExit();
    int Read();
    void Initialize();
    int LinkQueue();
    void PushQueue();
    void ErrMemFree();
    int fileOpen();
    int fileGetLength();
    void fileReadAsync(void*, u32, u32);
    int fileClose();
    void TransRam(u32, u32, u32, u32, u32);
};

class cAram {
public:
    cAramQueue* field_0x00;          /* 0x00 */
    cAramQueue* field_0x04;          /* 0x04 */
    u8 field_0x08[0x20];             /* 0x08 */
    s32 field_0x28;                  /* 0x28 */
    u8 field_0x2c[0x14];             /* 0x2C */
    s32 field_0x40;                  /* 0x40 ? */
    u8 field_0x44[0x164];            /* 0x44 */
    /* size 0x1A8 */

    int DmaTransReq(u32, u32, u32, u32, u8);
    cAramQueue* pullAramQueue(u32&);
    void DmaTrans(cAramQueue*, u8);
    int TransCheck(int);
    int DmaCancel(int);
    void DmaCancelAll();
};

class cDvd {
public:
    u8 field_0x00[0x4];              /* 0x00 */
    cDvdQueue* field_0x04;           /* 0x04 */
    cDvdQueue* field_0x08;           /* 0x08 */
    s32 field_0x0c;                  /* 0x0C ? */
    u8 field_0x10[0x4b];             /* 0x10 */
    u8 field_0x5b;                   /* 0x5B */
    u8 field_0x5c[0x28c];            /* 0x5C */
    s32 field_0x2e8;                 /* 0x2E8 ? */
    u8 field_0x2ec[0x4b];            /* 0x2EC */
    u8 field_0x337[14][0x2dc];       /* 0x337 ?: u8 first in each */
    u8 field_0x2b3f[0x291];          /* 0x2B3F */
    s32 field_0x2dd0;                /* 0x2DD0 ? */
    u8 field_0x2dd4;                 /* 0x2DD4 */
    u8 field_0x2dd5[0x3];            /* 0x2DD5 */
    s32 field_0x2dd8;                /* 0x2DD8 ? */
    /* size 0x2DDC */

    void Init();
    void ReadProc();
    void readProcMain(cDvdQueue*);
    void ReadNblk2Blk(int);
    void FileTblExistCheck();
    int FileExistCheck(const char*, u32*);
    int FileExistCheck(int, u32*);
    int ReadReq();
    void blockRead(cDvdQueue*);
    void Watcher();
    int ReadCancel(int, u32);
    void ReadCancelAll();
    cDvdQueue* pullReadQueue();
    int ReadCheck(int, u32*, u32*, u32*);
    int ReadCheck(int, DVD_READINFO*);
    int readCheckMain(int, DVD_READINFO*);
    cDvdQueue* getQueuePtr(u8);
    int ErrCheck(int, u32);
    int GetDiscNo();
};

extern cDvd Dvd;
extern cAram Aram;

int DvdRead(u16, u32, u32, u32, u32, u32, char*, short);
int DvdReadN(const char*, u32, u32, u32, u32, u32, char*, short);
void MemorySwap(void*, void*, u32);
void DvdReadProc();
void RomFontSetting();
int DvdQueueIsEmpty();

extern cDvd Dvd;
extern cAram Aram;

#endif
