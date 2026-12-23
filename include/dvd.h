#ifndef DVD_H
#define DVD_H

#include "types.h"
#include "ps2_dma.h"
#include "ps2dvd.h"


enum { DVD_BLOCK_NUM = 64 };

/* Where the blocks of a file were loaded to */
struct DVD_READINFO {
    u32 addr[DVD_BLOCK_NUM]; /* 0x000 */
    u32 size[DVD_BLOCK_NUM]; /* 0x100 */
    u32 mram_size;           /* 0x200 */
    u32 aram_size;           /* 0x204 */
    u8 field_0x208[8];       /* 0x208 */
};

/* A request for a transfer between the main memory and the memory of the sound processor */
struct cAramQueue {
    volatile u32 flag; /* 0x00: ARAM_... */
    u32 type;          /* 0x04: 0 = to the sound memory, 1 = back */
    u32 src;           /* 0x08 */
    u32 dst;           /* 0x0C */
    u32 size;          /* 0x10 */
    cAramQueue* next;  /* 0x14 */

    void clear() { flag = 0; }
};

enum { ARAM_USED = 1, ARAM_END = 0x4000000 };

/* The arguments of DvdRead */
struct DVD_REQ_WORK {
    u32 mram;       /* 0x00 */
    u32 aram;       /* 0x04 */
    u16 no;         /* 0x08: number of the file, 0xFFFF = by name */
    u16 prio;       /* 0x0A */
    u16 mode;       /* 0x0C: DVD_MODE_... */
    u32 offset;     /* 0x10 */
    u32 size;       /* 0x14 */
    char name[32];  /* 0x18 */
};

extern DVD_REQ_WORK DvdReqWork;

enum {
    DVD_MODE_BLOCK = 0x1, /* waits until the file is there */
    DVD_MODE_DEBUG_ALLOC = 0x2,
    DVD_MODE_ALLOC = 0x4,
    DVD_MODE_ALLOC_BACK = 0x8,
    DVD_MODE_INTERRUPT = 0x100
};

/* cDvdQueue::flag */
#define DVD_USED 0x1
#define DVD_ALLOC 0x2
#define DVD_DEBUG_ALLOC 0x4
#define DVD_ALLOC_BACK 0x8
#define DVD_READING 0x20
#define DVD_INTERRUPT 0x100
#define DVD_LEAVE 0x800
#define DVD_RESULT 0x70000
#define DVD_RESULT_READ 0x10000
#define DVD_RESULT_OK 0x20000
#define DVD_RESULT_CANCEL 0x30000
#define DVD_RESULT_ERROR 0x40000
#define DVD_CANCEL 0x100000
#define DVD_ERROR 0x200000
#define DVD_END 0x400000
#define DVD_ARAM_BUSY 0x1000000
#define DVD_FILE_BUSY 0x2000000
#define DVD_OK 0x4000000
#define DVD_FORGET 0x20000000  /* nobody asks for the result */
#define DVD_BLOCK 0x40000000

/* A file that is read or waits for it */
class cDvdQueue {
public:
    volatile s32 flag;          /* 0x000: DVD_... */
    s8 r_no_0;                  /* 0x004 */
    s8 r_no_1;                  /* 0x005 */
    u8 field_0x06[2];           /* 0x006 */
    DVDFileInfo info;           /* 0x008 */
    u32 field_0x44;             /* 0x044 */
    s32 entry;                  /* 0x048: -1 = no such file */
    u16 no;                     /* 0x04C */
    u8 prio;                    /* 0x04E: the lowest is read first */
    u8 id;                      /* 0x04F */
    cDvdQueue* next;            /* 0x050 */
    u32 mram;                   /* 0x054 */
    u32 aram;                   /* 0x058 */
    u32 mram_now;               /* 0x05C */
    u32 aram_now;               /* 0x060 */
    u32 read_addr;              /* 0x064: where the part goes */
    u32 file_size;              /* 0x068 */
    s32 disc_size;              /* 0x06C: DVDGetSize() */
    s32 rest;                   /* 0x070: bytes of the part that are not read yet */
    s32 read_size;              /* 0x074: of the last read */
    u32 offset;                 /* 0x078: in the file */
    u32 base[2];                /* 0x07C: start of each level in the file */
    u32 start_tick;             /* 0x084 */
    ARQRequest arq;             /* 0x088 */
    u8 field_0xa8;              /* 0x0A8 */
    u8 level;                   /* 0x0A9 */
    u8 heap;                    /* 0x0AA */
    s8 error;                   /* 0x0AB */
    char name[32];              /* 0x0AC */
    u32 block_addr[2][DVD_BLOCK_NUM / 2]; /* 0x0CC */
    u32 block_size[2][DVD_BLOCK_NUM / 2]; /* 0x1CC */
    u32 mram_size;              /* 0x2CC: bytes that are in main memory */
    u32 aram_size;              /* 0x2D0 */
    bool system_flag;           /* 0x2D4: SYSTEM_FLAG_0E when it was asked for */
    u16 block_no[2];            /* 0x2D8 */

    bool ckFlag(s32 bit) { return (flag & bit) != 0; }
    bool isEmpty() { return !ckFlag(DVD_USED); }
    u32 getResult() { return (u32)(flag & DVD_RESULT) >> 16; }
    void setResult(s32 result)
    {
        flag &= ~DVD_RESULT;
        flag |= result;
    }

    void trans2mram(u32 src, u32 dst, u32 size);
    void trans2aram(u32 src, u32 dst, u32 size);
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
    void fileReadAsync(void* p, u32 size, u32 offset);
    int fileClose();
    void TransRam(u32 to, u32 direct, u32 src, u32 dst, u32 size);
};

enum { ARAM_QUEUE_NUM = 16, DVD_QUEUE_NUM = 16 };

class cAram {
public:
    cAramQueue* now;                  /* 0x00 */
    cAramQueue* wait;                 /* 0x04 */
    ARQRequest arq;                   /* 0x08 */
    cAramQueue queue[ARAM_QUEUE_NUM]; /* 0x28 */

    int DmaTransReq(u32 type, u32 src, u32 dst, u32 size, u8 sync);
    cAramQueue* pullAramQueue(u32& no);
    void DmaTrans(cAramQueue* q, u8 sync);
    int TransCheck(int no);
    int DmaCancel(int no);
    void DmaCancelAll();
};

class cDvd {
public:
    u32 field_0x00;                 /* 0x0000 */
    cDvdQueue* now;                 /* 0x0004 */
    cDvdQueue* wait;                /* 0x0008 */
    cDvdQueue queue[DVD_QUEUE_NUM]; /* 0x000C */
    u32 field_0x2dcc;               /* 0x2DCC */
    s32 drive_status;               /* 0x2DD0 */
    u8 next_id;                     /* 0x2DD4: never 0 */
    u8 field_0x2dd5[3];             /* 0x2DD5 */
    s32 field_0x2dd8;               /* 0x2DD8 ? */

    void removeWait(cDvdQueue* q)
    {
        if (q == wait) {
            wait = q->next;
        } else {
            cDvdQueue* p = wait;
            cDvdQueue* next = q->next;
            while (p->next != q) {
                p = p->next;
            }
            p->next = next;
        }
    }

    void Init();
    void ReadProc();
    void readProcMain(cDvdQueue* q);
    void ReadNblk2Blk(int id);
    void FileTblExistCheck();
    int FileExistCheck(const char* name, u32* size);
    int FileExistCheck(int no, u32* size);
    int ReadReq();
    void blockRead(cDvdQueue* q);
    void Watcher();
    int ReadCancel(int id, u32 mode);
    void ReadCancelAll();
    cDvdQueue* pullReadQueue();
    int ReadCheck(int id, u32* mram_size, u32* aram_size, u32* addr);
    int ReadCheck(int id, DVD_READINFO* info);
    int readCheckMain(int id, DVD_READINFO* info);
    cDvdQueue* getQueuePtr(u8 id);
    int ErrCheck(int, u32);
    int GetDiscNo();
};

int DvdRead(u16, u32, u32, u32, u32, u32, char*, short);
int DvdReadN(const char*, u32, u32, u32, u32, u32, char*, short);
void MemorySwap(void*, void*, u32);
void DvdReadProc();
void RomFontSetting();
int DvdQueueIsEmpty();

extern cDvd Dvd;
extern cAram Aram;

#endif
