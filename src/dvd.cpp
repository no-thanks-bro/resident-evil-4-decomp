#include "dvd.h"
#include "cri_adx.h"
#include "dvd.h"
#include "global.h"
#include "libc.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "pad.h"
#include "ps2dvd.h"
#include "ps2gx.h"
#include "ps2os.h"
#include "ps2pad.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "trans.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/dvd.cpp"

/* Memory that MemorySwap uses */
enum { SWAP_ADDR_A = 0x500800, SWAP_ADDR_B = 0x510800, SWAP_SIZE = 0x10000 };

typedef void (cDvdQueue::*DVD_FUNC)();

typedef void (cDvdQueue::*DVD_TRANS_FUNC)(u32 src, u32 dst, u32 size);

/* A part of a file and where it goes */
struct DVD_BLK {
    u32 type;       /* 0x00: 0xFFFFFFFF = end of the list */
    u32 size;       /* 0x04 */
    u32 addr;       /* 0x08: 0 = behind the part before */
    u32 offset;     /* 0x0C */
    u32 snd_blk;    /* 0x10: block of the sound data */
    u32 snd_id;     /* 0x14 */
    u32 snd_no;     /* 0x18: which one of the music or enemy blocks */
    u32 pad_0x1c;
};

struct DVD_BLK_LIST {
    DVD_BLK blk[32];
};

struct DVD_BLK_WORK {
    DVD_BLK_LIST list[2];
} __attribute__((aligned(16)));

struct DVD_BLK_PTR {
    DVD_BLK* p[2];
};

DVD_REQ_WORK DvdReqWork;
cDvd Dvd;
cAram Aram;

/* The parts of the file that is read now; ...Bak: of the one that it interrupts */
static DVD_BLK_PTR blkPtr;
static DVD_BLK_PTR blkPtrBak;
static DVD_BLK_WORK blkWork __attribute__((aligned(64)));
static DVD_BLK_WORK blkWorkBak __attribute__((aligned(64)));
u32 startAddrBak;

enum {
    DVD_BLK_MRAM = 0,
    DVD_BLK_SND_HD = 1,
    DVD_BLK_SND_BD = 2,
    DVD_BLK_ARAM = 3,
    DVD_BLK_NEST = 4, /* a list of parts of its own */
    DVD_BLK_SKIP = 0xFFFFFFFE,
    DVD_BLK_END = 0xFFFFFFFF
};

struct TRANS_FUNC_TBL {
    DVD_TRANS_FUNC func[4];
};

/* GUESS: the game removed this function; known is only its color. */
void DvdClearColorInit()
{
    _GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetCopyClear(color, 0xFFFFFF);
}

int DvdRead(u16 no, u32 mram, u32 aram, u32 a, u32 b, u32 mode, char* file, short line)
{
    memset(&DvdReqWork, 0, sizeof(DVD_REQ_WORK));
    DvdReqWork.no = no;
    DvdReqWork.mram = mram;
    DvdReqWork.aram = aram;
    DvdReqWork.field_0x10 = a;
    DvdReqWork.field_0x14 = b;
    DvdReqWork.prio = 4;
    DvdReqWork.mode = mode;
    return Dvd.ReadReq();
}

int DvdReadN(const char* name, u32 mram, u32 aram, u32 a, u32 b, u32 mode, char* file, short line)
{
    memset(&DvdReqWork, 0, sizeof(DVD_REQ_WORK));
    sprintf(DvdReqWork.name, "%s", name);
    DvdReqWork.no = 0xFFFF;
    DvdReqWork.mram = mram;
    DvdReqWork.aram = aram;
    DvdReqWork.field_0x10 = a;
    DvdReqWork.field_0x14 = b;
    DvdReqWork.prio = 4;
    DvdReqWork.mode = mode;
    return Dvd.ReadReq();
}

void MemorySwap(void* a, void* b, u32 size)
{
    if (Dvd.now) {
        while (Dvd.now->flag & DVD_READING) {
            Dvd.now->Read();
        }
    }
    u8* p = (u8*)a;
    u8* q = (u8*)b;
    u32 rest = (size + 0x1F) & 0xFFFFFFE0;
    DCFlushRange(a, size);
    while (rest) {
        u32 n = rest > SWAP_SIZE ? SWAP_SIZE : rest;
        memcpy((void*)SWAP_ADDR_A, p, n);
        rest -= n;
        memcpy((void*)SWAP_ADDR_B, q, n);
        memcpy(p, (void*)SWAP_ADDR_B, n);
        p += n;
        memcpy(q, (void*)SWAP_ADDR_A, n);
        q += n;
    }
    DCFlushRange(a, size);
}

void cDvdQueue::trans2mram(u32 src, u32 dst, u32 size)
{
    mem_copy((void*)dst, (void*)src, size);
    mram_size += size;
    DCFlushRange((void*)dst, size);
}

static void transCallBack(u32 arg)
{
    ARQRequest* request = (ARQRequest*)arg;
    cDvdQueue* q = (cDvdQueue*)request->owner;

    q->flag &= ~DVD_ARAM_BUSY;
    q->aram_size += request->length;
}

void cDvdQueue::trans2aram(u32 src, u32 dst, u32 size)
{
    size = (size + 0x1F) / 32 * 32;
    DCFlushRange((void*)src, size);
    ARQPostRequest(&arq, (u32)this, 0, 1, src, dst, size, transCallBack);
}

static void readCallBack(s32 result, DVDFileInfo* info)
{
    cDvdQueue* q = (cDvdQueue*)info->userData;

    q->flag &= ~DVD_FILE_BUSY;
    switch (result) {
    case -3:
        q->flag |= DVD_CANCEL;
        break;
    case -1:
        q->flag |= DVD_ERROR;
        break;
    default:
        if ((long)result != (u32)(q->read_size + 0x1F) / 32 * 32) {
            q->read_size = result;
        }
        break;
    }
}

void cDvdQueue::readInit()
{
    u32 size;
    void* p;

    switch (r_no_1) {
    case 0:
        memset(&blkWork, 0, sizeof(blkWork));
        if (!fileOpen()) {
            r_no_0 = 3;
            r_no_1 = 0;
            flag |= DVD_ERROR;
            error = -1;
            break;
        }
        if (file_size == 0) {
            file_size = fileGetLength();
            field_0x6c = DVDGetSize(entry);
        } else {
            field_0x6c = 0;
        }
        setResult(DVD_RESULT_READ);
        r_no_1 = 1;
    case 1:
        blkPtr.p[level] = blkWork.list[level].blk;
        blkPtr.p[level]->type = field_0xa8;
        blkPtr.p[level]->size = file_size;
        blkPtr.p[level]->offset = offset;
        blkPtr.p[level]->snd_blk = 0;
        blkPtr.p[level]->addr = 0;
        blkPtr.p[level][1].type = 0xFFFFFFFF;
        if (flag & 0x80000000 || (flag & (DVD_ALLOC | DVD_DEBUG_ALLOC | DVD_ALLOC_BACK) && level == 0)) {
            r_no_1 = 3;
        } else {
            r_no_1 = 10;
        }
        break;
    case 3:
        size = file_size;
        blkPtr.p[level]->type = 0;
        if (flag & DVD_ALLOC) {
            u32 old = MemGetCurrentHeap();
            if (heap != old) {
                MemSetCurrentHeap(heap);
            }
            if (flag & 0x10) {
                u32 num = (size + 0x7FF) / 2048;
                for (;;) {
                    p = temp_mem_alloc(num * 2048, NULL, 0);
                    if (p == NULL) {
                        TaskSleep(1);
                    } else {
                        break;
                    }
                }
            } else {
                p = mem_alloc((size + 0x7FF) / 2048 * 2048, NULL, 0, true, 0xD, 0x40);
            }
            MemSetCurrentHeap(old);
        } else if (flag & 0x80000000) {
            if (flag & 0x10) {
                u32 num = (size + 0x7FF) / 2048;
                for (;;) {
                    p = temp_mem_alloc(num * 2048, NULL, 0);
                    if (p == NULL) {
                        TaskSleep(1);
                    } else {
                        break;
                    }
                }
            } else {
                p = mem_alloc((size + 0x7FF) / 2048 * 2048, NULL, 0, true, 0xD, 0x40);
            }
            startAddrBak = mram;
        } else if (flag & DVD_ALLOC_BACK) {
            u32 old = MemGetCurrentHeap();
            if (heap != old) {
                MemSetCurrentHeap(heap);
            }
            p = OSAllocFromHeap(MemGetCurrentHeap(), (size + 0x7FF) / 2048 * 2048, 0x80);
            MemSetCurrentHeap(old);
        } else {
            u32 old = MemGetCurrentDbgHeap();
            if (heap != old) {
                MemSetCurrentDbgHeap(heap);
            }
            p = NULL;
            MemSetCurrentDbgHeap(heap);
        }
        if (p == NULL) {
            r_no_0 = 3;
            r_no_1 = 0;
            flag |= DVD_ERROR;
            error = -3;
        } else {
            mram = (u32)p;
            r_no_1 = 10;
        }
        break;
    case 10:
        r_no_0 = 1;
        r_no_1 = 0;
        if (level == 0) {
            if (flag & 0x10 && !(flag & 0x80000000)) {
                size = blkPtr.p[level]->size;
                mram -= (size + 0x1F) / 32 * 32;
            }
            mram_now = mram;
            aram_now = aram;
        }
        break;
    }
}

static void transFromRam(cDvdQueue* q);

static DVD_TRANS_FUNC transFunc[4] = {
    &cDvdQueue::trans2mram, &cDvdQueue::trans2mram, &cDvdQueue::trans2aram, &cDvdQueue::trans2aram
};

void cDvdQueue::readMain()
{
    DVD_BLK** blk = &blkPtr.p[level];
    u32 no;
    int n;

    switch (r_no_1) {
    case 0:
        switch ((*blk)->type) {
        case DVD_BLK_END:
            if (level == 0) {
                if (flag & 0x80000000) {
                    transFromRam(this);
                }
                r_no_0 = 3;
                r_no_1 = 0;
                flag |= DVD_OK;
            } else {
                level--;
                blk[-1]++;
            }
            break;
        case DVD_BLK_SKIP:
            (*blk)++;
            break;
        case DVD_BLK_NEST:
            if (level == 1) {
                OSReport("DVD: 連結ファイルのネストはこれ以上できません\n");
                (*blk)++;
            } else {
                level++;
                r_no_0 = 0;
                r_no_1 = 1;
            }
            break;
        case DVD_BLK_MRAM:
        case DVD_BLK_ARAM:
            rest = (*blk)->size;
            if ((*blk)->addr) {
                read_addr = (*blk)->addr;
            } else if ((*blk)->type == DVD_BLK_MRAM) {
                read_addr = mram_now;
            } else {
                read_addr = aram_now;
            }
            block_addr[level][block_no[level]] = read_addr;
            offset = base[level] + (*blk)->offset;
            r_no_1 = 1;
            break;
        case DVD_BLK_SND_HD:
            no = (*blk)->snd_blk;
            switch (no) {
            case 8:
                n = SndEmDataReadCheck((*blk)->snd_id);
                if (n == -1) {
                    if ((*blk)->addr) {
                        *blk += 3;
                    } else {
                        *blk += 2;
                    }
                    return;
                }
                no = n + 8;
                (*blk)[0].snd_no = n;
                (*blk)[1].snd_no = n;
            case 5:
            case 6:
                SndMem.hd[no] = Snd.hd_free;
                Snd.hd_free += ((*blk)->size + 0x1F) / 32 * 32;
                break;
            case 3:
                n = SndBgmDataReadCheck((*blk)->snd_id);
                if (n == -1) {
                    *blk += 2;
                    return;
                }
                no = n + 3;
                (*blk)[0].snd_no = n;
                (*blk)[1].snd_no = n;
                Snd.bgm_hd_end -= ((*blk)->size + 0x1F) / 32 * 32;
                SndMem.hd[no] = Snd.bgm_hd_end;
                break;
            }
            if ((*blk)->addr) {
                read_addr = (*blk)->addr;
                SndMem.hd[no] = SndCseHdAddrInit(no, read_addr, (*blk)->size);
            } else {
                SndMem.hd[no] = 0;
            }
            read_addr = SndMem.hd[no];
            Snd.blk_flag[0] &= ~(1 << no);
            rest = (*blk)->size;
            offset = base[level] + (*blk)->offset;
            r_no_1 = 1;
            break;
        case DVD_BLK_SND_BD:
            no = (*blk)->snd_blk;
            switch (no) {
            case 8:
                no += (*blk)->snd_no;
            case 5:
            case 6:
                SndMem.bd[no] = Snd.bd_free;
                Snd.bd_free += ((*blk)->size + 0x1F) / 32 * 32;
                break;
            case 3:
                no += (*blk)->snd_no;
                Snd.bgm_bd_end -= ((*blk)->size + 0x1F) / 32 * 32;
                SndMem.bd[no] = Snd.bgm_bd_end;
                break;
            case 0:
                SndMem.bd[0] = 0x4100;
                break;
            case 1:
                SndMem.bd[1] = 0x44100;
                break;
            case 2:
                SndMem.bd[2] = 0x174100;
                break;
            case 7:
                SndMem.bd[7] = 0x1B4100;
                break;
            }
            if ((*blk)->addr) {
                read_addr = (*blk)->addr;
                SndMem.bd[no] = SndCseBdAddrInit((*blk)->size);
            } else {
                SndMem.bd[no] = 0;
            }
            read_addr = SndMem.bd[no];
            rest = (*blk)->size;
            offset = base[level] + (*blk)->offset;
            r_no_1 = 1;
            break;
        }
        break;
    case 1:
        start_tick = OSGetTick();
        flag |= DVD_READING;
        if (read_addr % 64 == 0 && rest % 2048 == 0 && offset % 2048 == 0
            && (((*blk)->type == DVD_BLK_SND_BD && (*blk)->addr) || (*blk)->type < DVD_BLK_SND_BD)) {
            read_size = rest;
            fileReadAsync((void*)read_addr, rest, offset);
        } else {
            read_size = rest > SWAP_SIZE * 2 ? SWAP_SIZE * 2 : rest;
            fileReadAsync((void*)SWAP_ADDR_A, read_size, offset);
        }
        r_no_1 = 2;
        break;
    case 2:
        if (flag & DVD_FILE_BUSY) {
            break;
        }
        if (flag & DVD_CANCEL) {
            r_no_0 = 3;
            r_no_1 = 0;
        } else if (flag & DVD_ERROR) {
            r_no_1 = 1;
            flag &= ~(DVD_ERROR | DVD_READING);
        } else {
            if (read_addr % 64 == 0 && rest % 2048 == 0 && offset % 2048 == 0
                && (((*blk)->type == DVD_BLK_SND_BD && (*blk)->addr) || (*blk)->type < DVD_BLK_SND_BD)) {
                mram_size += read_size;
            } else {
                u32 src = SWAP_ADDR_A;
                u32 ofs = offset % 2048;
                u32 top = (ofs + 0x3F) / 64 * 64;
                if (top && ofs != top) {
                    src -= top - ofs;
                }
                if ((*blk)->type == DVD_BLK_SND_BD && (*blk)->addr) {
                    trans2mram(src, read_addr, read_size);
                } else {
                    (this->*transFunc[(*blk)->type])(src, read_addr, read_size);
                }
            }
            flag &= ~DVD_READING;
            r_no_1 = 3;
        }
        break;
    case 3:
        if (flag & DVD_ARAM_BUSY) {
            break;
        }
        rest -= read_size;
        offset += read_size;
        read_addr += read_size;
        if (rest <= 0) {
            switch ((*blk)->type) {
            case DVD_BLK_SND_BD:
                SndBlkInit((*blk)->snd_blk, (*blk)->snd_id, (*blk)->snd_no);
                if ((*blk)->addr) {
                    no = (*blk)->snd_blk;
                    SndCseBdInitReq(no + (*blk)->snd_no, (*blk)->size, read_addr - ((*blk)->size + 0x1F) / 32 * 32);
                }
                break;
            case DVD_BLK_MRAM:
            case DVD_BLK_ARAM:
                if ((*blk)->addr == 0) {
                    if ((*blk)->type == DVD_BLK_MRAM) {
                        mram_now += ((*blk)->size + 0x1F) / 32 * 32;
                    } else {
                        aram_now += ((*blk)->size + 0x1F) / 32 * 32;
                    }
                }
                block_size[level][block_no[level]] = (*blk)->size;
                break;
            }
            (*blk)++;
            r_no_1 = 0;
            block_no[level]++;
        } else {
            r_no_1 = 1;
        }
        break;
    }
}

void cDvdQueue::readCancelWait()
{
    if (flag & DVD_CANCEL) {
        r_no_0 = 3;
    }
}

void cDvdQueue::readExit()
{
    fileClose();
    if (flag & DVD_OK) {
        setResult(DVD_RESULT_OK);
    } else if (flag & DVD_CANCEL) {
        setResult(DVD_RESULT_CANCEL);
    } else if (flag & DVD_ERROR) {
        setResult(DVD_RESULT_ERROR);
    }
    flag |= DVD_END;
}

static DVD_FUNC ReadFunc[4] = {
    &cDvdQueue::readInit, &cDvdQueue::readMain, &cDvdQueue::readCancelWait, &cDvdQueue::readExit
};

int cDvdQueue::Read()
{
    int ret = 1;
    bool on = SYS_CK(SYSTEM_FLAG_0E) != 0;

    if (system_flag) {
        SYS_ON(SYSTEM_FLAG_0E);
    } else {
        SYS_OFF(SYSTEM_FLAG_0E);
    }
    (this->*ReadFunc[r_no_0])();
    if (on) {
        SYS_ON(SYSTEM_FLAG_0E);
    } else {
        SYS_OFF(SYSTEM_FLAG_0E);
    }
    if (flag & DVD_END) {
        ret = 0;
    } else if (!ckFlag(DVD_USED)) {
        ret = 0;
    }
    return ret;
}

void cDvdQueue::Initialize()
{
    DVD_REQ_WORK* req = &DvdReqWork;

    if (req->no != 0xFFFF) {
        entry = req->no;
        sprintf(name, "%s", DVDIndexToName(req->no >> 12, req->no & 0xFFF));
    } else {
        entry = DVDConvertPathToEntrynum(req->name);
        sprintf(name, "%s", req->name);
    }
    no = req->no;
    mram = req->mram;
    aram = req->aram;
    offset = req->field_0x10;
    file_size = req->field_0x14;
    prio = req->prio;
    if (req->mode & DVD_MODE_ALLOC_BACK) {
        field_0xa8 = 3;
    } else {
        field_0xa8 = 0;
    }
    if (req->mode & DVD_MODE_BLOCK) {
        flag |= DVD_BLOCK;
    } else if (req->mode & DVD_MODE_INTERRUPT) {
        flag |= DVD_INTERRUPT;
    }
    if (req->mode & 0x8000) {
        flag |= 0x80000000;
    }
    if (req->mode & DVD_MODE_ALLOC) {
        heap = MemGetCurrentHeap();
        flag |= DVD_ALLOC;
    } else if (req->mode & DVD_MODE_ALLOC_BACK && req->mode & DVD_MODE_DEBUG_ALLOC) {
        heap = MemGetCurrentDbgHeap();
        flag |= DVD_ALLOC_BACK;
        flag |= DVD_DEBUG_ALLOC;
    } else if (req->mode & DVD_MODE_ALLOC_BACK) {
        heap = MemGetCurrentHeap();
        flag |= DVD_ALLOC_BACK;
    } else if (req->mode & DVD_MODE_DEBUG_ALLOC) {
        heap = MemGetCurrentDbgHeap();
        flag |= DVD_DEBUG_ALLOC;
    }
    if (req->mode & 0x10) {
        flag |= 0x10;
    }
    if (req->mode & 0x20) {
        flag |= 0x10;
    }
    if (req->mode & 0x40) {
        flag |= DVD_FORGET;
    }
    system_flag = SYS_CK(SYSTEM_FLAG_0E) != 0;
}

/* Puts the request into the list, behind all that are as urgent. Returns its number. */
int cDvdQueue::LinkQueue()
{
    if (Dvd.wait == NULL) {
        Dvd.wait = this;
        next = NULL;
    } else {
        cDvdQueue* p = Dvd.wait;
        for (;;) {
            if (p == Dvd.wait && prio < p->prio) {
                next = p;
                Dvd.wait = this;
                break;
            }
            if (p->next == NULL) {
                p->next = this;
                next = NULL;
                break;
            }
            if (prio < p->next->prio) {
                next = p->next;
                p->next = this;
                break;
            }
            p = p->next;
        }
    }
    setResult(0);
    return id;
}

void cDvdQueue::PushQueue()
{
    flag &= ~DVD_USED;
}

void cDvdQueue::ErrMemFree()
{
    if (flag & (DVD_ALLOC | DVD_DEBUG_ALLOC | DVD_ALLOC_BACK) && mram) {
        if (flag & DVD_ALLOC) {
            Mem_free((void*)mram);
        } else {
            Debug_free((void*)mram);
        }
    }
}

int cDvdQueue::fileOpen()
{
    int ret = 1;

    if (entry == -1) {
        ret = 0;
    } else {
        DVDFastOpen(entry, &info);
    }
    return ret;
}

int cDvdQueue::fileGetLength()
{
    return info.length;
}

void cDvdQueue::fileReadAsync(void* p, u32 size, u32 offset)
{
    size = (size + 0x1F) / 32 * 32;
    flag |= DVD_FILE_BUSY;
    info.userData = (volatile u32*)this;
    DVDReadAsyncPrio(&info, (u8*)p, size, offset, readCallBack, 2);
}

int cDvdQueue::fileClose()
{
    int ret = 0;

    if (entry != -1) {
        DVDClose(&info);
        ret = 1;
    }
    return ret;
}

void cDvdQueue::TransRam(u32 to, u32 direct, u32 src, u32 dst, u32 size)
{
    static const TRANS_FUNC_TBL tbl = {
        { &cDvdQueue::trans2mram, &cDvdQueue::trans2mram, &cDvdQueue::trans2aram, &cDvdQueue::trans2aram }
    };
    TRANS_FUNC_TBL func = tbl;

    if (direct) {
        if (dst) {
            trans2mram(src, dst, size);
        }
    } else if (dst) {
        (this->*func.func[to])(src, dst, size);
    }
}

/* Brings the parts of a file that was read to the memory as a whole to their places. */
static void transFromRam(cDvdQueue* q)
{
    u32 base[2];
    u16 block_no[2] = { 0, 0 };
    u8 used[2][DVD_BLOCK_NUM / 2];
    s8 step = 0;
    DVD_BLK** blk = NULL;
    bool skip = false;
    u32 dst = 0;
    u32 src = 0;
    u8 level = 0;
    u32 start = 0;
    u32 now = 0;
    u32 size = 0;
    u32 no;
    int n;

    memset(used, 0, sizeof(used));
    do {
        switch (step) {
        case 0:
            blkPtr.p[level] = blkWork.list[level].blk;
            base[level] = level ? blkPtr.p[level - 1]->offset : 0;
            blkWork.list[level] = *(DVD_BLK_LIST*)(q->mram + base[level]);
            if (level == 0) {
                if (q->flag & 0x10) {
                    u32 total = 0;
                    DVD_BLK* p = &blkWork.list[0].blk[1];
                    while (p->type != DVD_BLK_END) {
                        if (p->type == DVD_BLK_MRAM) {
                            total += (p->size + 0x1F) / 32 * 32;
                        }
                        p++;
                    }
                    start = startAddrBak - (total + 0x1F) / 32 * 32;
                } else if (q->flag & DVD_ALLOC) {
                    start = q->mram;
                } else {
                    start = startAddrBak;
                }
                now = start;
            }
            step++;
            blkPtr.p[level]++;
            blk = &blkPtr.p[level];
        case 1:
            switch ((*blk)->type) {
            case DVD_BLK_END:
                if (level == 0) {
                    step = -1;
                } else {
                    level--;
                    blk[-1]++;
                }
                skip = true;
                break;
            case DVD_BLK_SKIP:
                (*blk)++;
                skip = true;
                break;
            case DVD_BLK_NEST:
                if (level == 1) {
                    OSReport("DVD: 連結ファイルのネストはこれ以上できません\n");
                    (*blk)++;
                } else {
                    level++;
                    step = 0;
                }
                skip = true;
                break;
            case DVD_BLK_MRAM:
            case DVD_BLK_ARAM:
                size = (*blk)->size;
                if ((*blk)->addr) {
                    dst = (*blk)->addr;
                } else if ((*blk)->type == DVD_BLK_MRAM) {
                    dst = now;
                    used[level][block_no[level]] = 1;
                } else {
                    dst = q->aram_now;
                }
                q->block_addr[level][block_no[level]] = dst;
                src = base[level] + (*blk)->offset;
                step++;
                break;
            case DVD_BLK_SND_HD:
                no = (*blk)->snd_blk;
                switch (no) {
                case 8:
                    n = SndEmDataReadCheck((*blk)->snd_id);
                    if (n == -1) {
                        if ((*blk)->addr) {
                            *blk += 3;
                        } else {
                            *blk += 2;
                        }
                        skip = true;
                        break;
                    }
                    no = n + 8;
                    (*blk)[0].snd_no = n;
                    (*blk)[1].snd_no = n;
                case 5:
                case 6:
                    SndMem.hd[no] = Snd.hd_free;
                    Snd.hd_free += ((*blk)->size + 0x1F) / 32 * 32;
                    break;
                case 3:
                    n = SndBgmDataReadCheck((*blk)->snd_id);
                    if (n == -1) {
                        *blk += 2;
                        skip = true;
                        break;
                    }
                    no = n + 3;
                    (*blk)[0].snd_no = n;
                    (*blk)[1].snd_no = n;
                    Snd.bgm_hd_end -= ((*blk)->size + 0x1F) / 32 * 32;
                    SndMem.hd[no] = Snd.bgm_hd_end;
                    break;
                }
                if (skip) {
                    break;
                }
                if ((*blk)->addr) {
                    SndMem.hd[no] = SndCseHdAddrInit(no, (*blk)->addr, (*blk)->size);
                } else {
                    SndMem.hd[no] = 0;
                }
                dst = SndMem.hd[no];
                Snd.blk_flag[0] &= ~(1 << no);
                size = (*blk)->size;
                src = base[level] + (*blk)->offset;
                step++;
                break;
            case DVD_BLK_SND_BD:
                no = (*blk)->snd_blk;
                switch (no) {
                case 8:
                    no += (*blk)->snd_no;
                case 5:
                case 6:
                    SndMem.bd[no] = Snd.bd_free;
                    Snd.bd_free += ((*blk)->size + 0x1F) / 32 * 32;
                    break;
                case 3:
                    no += (*blk)->snd_no;
                    Snd.bgm_bd_end -= ((*blk)->size + 0x1F) / 32 * 32;
                    SndMem.bd[no] = Snd.bgm_bd_end;
                    break;
                case 0:
                    SndMem.bd[0] = 0x4100;
                    break;
                case 1:
                    SndMem.bd[1] = 0x44100;
                    break;
                case 2:
                    SndMem.bd[2] = 0x174100;
                    break;
                case 7:
                    SndMem.bd[7] = 0x1B4100;
                    break;
                }
                if ((*blk)->addr) {
                    SndMem.bd[no] = SndCseBdAddrInit((*blk)->size);
                } else {
                    SndMem.bd[no] = 0;
                }
                dst = SndMem.bd[no];
                size = (*blk)->size;
                src = base[level] + (*blk)->offset;
                step++;
                break;
            }
            if (skip) {
                break;
            }
        case 2:
            q->TransRam((*blk)->type, (*blk)->type == DVD_BLK_SND_BD && (*blk)->addr, q->mram + src, dst, size);
            switch ((*blk)->type) {
            case DVD_BLK_SND_BD:
                SndBlkInit((*blk)->snd_blk, (*blk)->snd_id, (*blk)->snd_no);
                if ((*blk)->addr) {
                    no = (*blk)->snd_blk;
                    SndCseBdInitReq(no + (*blk)->snd_no, (*blk)->size, dst);
                }
                break;
            case DVD_BLK_MRAM:
            case DVD_BLK_ARAM:
                if ((*blk)->addr == 0) {
                    if ((*blk)->type == DVD_BLK_MRAM) {
                        now += ((*blk)->size + 0x1F) / 32 * 32;
                    } else {
                        q->aram_now += ((*blk)->size + 0x1F) / 32 * 32;
                    }
                }
                q->block_size[level][block_no[level]] = (*blk)->size;
                break;
            }
            (*blk)++;
            block_no[level]++;
            step = 1;
            break;
        default:
            step = -1;
            break;
        }
        skip = false;
    } while (step >= 0);
    if (!(q->flag & DVD_ALLOC) || now == start) {
        Mem_free((void*)q->mram);
    }
}

/* Returns the number of the request, or -1. */
int cAram::DmaTransReq(u32 type, u32 src, u32 dst, u32 size, u8 sync)
{
    u32 no;
    cAramQueue* q = pullAramQueue(no);

    if (q == NULL) {
        OSReport("No ARAM Queue\n");
        return -1;
    }
    q->type = type;
    q->src = src;
    q->dst = dst;
    q->size = size;
    if (sync) {
        now = q;
        DmaTrans(q, 1);
    } else {
        if (wait == NULL) {
            wait = q;
        } else {
            cAramQueue* p = wait;
            while (p->next) {
                p = p->next;
            }
            p->next = q;
        }
        q->next = NULL;
    }
    return no;
}

cAramQueue* cAram::pullAramQueue(u32& no)
{
    for (int i = 0; i < ARAM_QUEUE_NUM; i++) {
        cAramQueue* q = &queue[i];
        if (q->flag == 0) {
            memset(q, 0, sizeof(cAramQueue));
            q->flag |= ARAM_USED;
            no = i;
            return q;
        }
    }
    return NULL;
}

static void aramCallBack(u32 arg)
{
    ARQRequest* request = (ARQRequest*)arg;
    cAramQueue* q = (cAramQueue*)request->owner;

    q->flag |= ARAM_END;
    Aram.now = NULL;
}

void cAram::DmaTrans(cAramQueue* q, u8 sync)
{
    q->size = (q->size + 0x1F) / 32 * 32;
    DCFlushRange((void*)(q->type == 0 ? q->src : q->dst), q->size);
    ARQPostRequest(&arq, (u32)q, q->type, 1, q->src, q->dst, q->size, aramCallBack);
    if (sync & 1) {
        do {
        } while (!(q->flag & ARAM_END));
        q->flag = 0;
    }
}

int cAram::TransCheck(int no)
{
    cAramQueue* q = &queue[no];

    if (q->flag == 0 || q->flag & ARAM_END) {
        q->flag = 0;
        return 1;
    }
    return 0;
}

int cAram::DmaCancel(int no)
{
    int ret = 0;

    if (now == &queue[no]) {
        while (!TransCheck(no)) {
        }
        ret = 1;
    } else if (wait) {
        for (cAramQueue* p = wait; p->next; p = p->next) {
            if (p->next == &queue[no]) {
                p->next = p->next->next;
                queue[no].clear();
                ret = 1;
                break;
            }
        }
    }
    return ret;
}

void cAram::DmaCancelAll()
{
    if (now) {
        for (int i = 0; i < ARAM_QUEUE_NUM; i++) {
            if (now == &queue[i]) {
                while (!TransCheck(i)) {
                }
                break;
            }
        }
    }
    while (wait) {
        wait->flag = 0;
        wait = wait->next;
    }
    ARQFlushQueue();
}

void cDvd::Init()
{
    DVDLoadPartition();
    FileTblExistCheck();
    memset(this, 0, sizeof(cDvd));
    memset(&Aram, 0, sizeof(cAram));
    next_id = 1;
}

void DvdReadProc()
{
    Dvd.ReadProc();
}

/* The task that reads one file. */
void cDvd::ReadProc()
{
    cDvdQueue* q = now;

    readProcMain(q);
    now = NULL;
    bool block = q->ckFlag(DVD_BLOCK);
    bool interrupt = q->ckFlag(DVD_INTERRUPT);
    if (q->flag & DVD_FORGET) {
        q->PushQueue();
    } else {
        q->flag |= DVD_LEAVE;
    }
    if (!block) {
        if (interrupt == true) {
            iTaskExit();
        } else {
            TaskExit();
        }
    }
}

void cDvd::readProcMain(cDvdQueue* q)
{
    while (q->Read() == 1) {
        if (!(q->flag & DVD_BLOCK)) {
            if (!(q->flag & DVD_INTERRUPT)) {
                TaskSleep(1);
            }
        } else {
            ErrCheck(-1, 0);
            systemResetCheck();
        }
    }
}

/* Waits for a file that was to be read in the background. */
void cDvd::ReadNblk2Blk(int id)
{
    cDvdQueue* q = getQueuePtr(id);

    if (q) {
        switch (q->getResult()) {
        case 1:
            q->flag |= DVD_BLOCK;
            if (q->ckFlag(DVD_INTERRUPT) == true) {
                iTaskKill();
            } else {
                TaskKill(5);
            }
            readProcMain(q);
            q->flag |= DVD_LEAVE;
            now = NULL;
            break;
        case 0:
            q->flag |= DVD_BLOCK;
            if (q == now) {
                now = NULL;
                if (q->flag & DVD_INTERRUPT) {
                    iTaskKill();
                } else {
                    TaskKill(5);
                }
            } else {
                if (q == wait) {
                    wait = q->next;
                } else {
                    cDvdQueue* p = wait;
                    cDvdQueue* next = q->next;
                    for (;;) {
                        if (p->next == q) {
                            p->next = next;
                            break;
                        }
                        p = p->next;
                    }
                }
            }
            blockRead(q);
            break;
        }
    }
}

/* Switched off. GUESS: the game has only the return and, unused, the two texts; the call is made up. */
void cDvd::FileTblExistCheck()
{
    return;
    DvdReadN("etc/sizetbl.dat", 0, 0, 0, 0, DVD_MODE_BLOCK | DVD_MODE_ALLOC, SOURCE_FILE, 0);
}

int cDvd::FileExistCheck(const char* name, u32* size)
{
    int no;

    if (SYS_CK(SYSTEM_FLAG_0E)) {
        no = -1;
    } else {
        no = DVDConvertPathToEntrynum(name);
        if (size && no != -1) {
            *size = DVDGetSize(no);
        }
    }
    return no;
}

int cDvd::FileExistCheck(int no, u32* size)
{
    if (SYS_CK(SYSTEM_FLAG_0E)) {
        no = -1;
    } else if (size && no != -1) {
        *size = DVDGetSize(no);
    }
    return no;
}

int cDvd::ReadReq()
{
    cDvdQueue* q = pullReadQueue();

    int ret = -2;
    if (q) {
        q->Initialize();
        if (!(q->flag & DVD_BLOCK)) {
            ret = q->LinkQueue();
        } else {
            int id = q->id;
            blockRead(q);
            ret = id;
        }
    }
    return ret;
}

/* Reads a file at once, also when another one is being read. */
void cDvd::blockRead(cDvdQueue* q)
{
    cDvdQueue* old = NULL;

    if (now) {
        while (now->ckFlag(DVD_READING) == true) {
            now->Read();
            if (!(now->flag & DVD_BLOCK)) {
                DVDReadExec();
            }
        }
        old = now;
        blkWorkBak = blkWork;
        blkPtrBak = blkPtr;
    }
    now = q;
    ReadProc();
    if (old) {
        now = old;
        blkWork = blkWorkBak;
        blkPtr = blkPtrBak;
    }
}

void cDvd::Watcher()
{
    DVDDispSerial();
    if (now == NULL && wait) {
        bool start;
        if (wait->flag & DVD_INTERRUPT) {
            start = iTaskExec((void*)DvdReadProc) != NULL;
        } else {
            start = TaskExec(5, (void*)DvdReadProc, NULL) != NULL;
        }
        if (start) {
            now = wait;
            wait = now->next;
        }
    }
    if (Aram.now == NULL && Aram.wait) {
        Aram.now = Aram.wait;
        Aram.wait = Aram.wait->next;
        Aram.DmaTrans(Aram.now, 0);
    }
    ErrCheck(-1, 0);
}

static void cancelCallBack(s32 result, DVDFileInfo* info)
{
    cDvdQueue* q = (cDvdQueue*)info->userData;

    q->flag |= DVD_CANCEL;
    q->flag &= ~DVD_READING;
}

int cDvd::ReadCancel(int id, u32 mode)
{
    int ret = 0;
    cDvdQueue* q = getQueuePtr(id);

    if (q == NULL) {
        ret = -2;
    } else if ((q->flag & DVD_RESULT) == 0) {
        if (q == now) {
            q->flag |= DVD_CANCEL;
            if (mode == 0x40) {
                q->flag |= DVD_FORGET;
            }
            q->r_no_0 = 3;
        } else {
            removeWait(q);
            if (mode == 0x40) {
                q->PushQueue();
            } else {
                q->setResult(DVD_RESULT_CANCEL);
            }
        }
        ret = 0;
    } else if (q->getResult() == 1) {
        if (mode == 0x40) {
            q->flag |= DVD_FORGET;
        }
        q->info.userData = (volatile u32*)q;
        DVDCancelAsync(&q->info, cancelCallBack);
        q->r_no_0 = 2;
    } else if (q->getResult() == 2) {
        if (mode == 0x40) {
            q->PushQueue();
        }
    } else {
        ret = -1;
    }
    return ret;
}

void cDvd::ReadCancelAll()
{
    if (now) {
        now->info.userData = (volatile u32*)now;
        DVDCancelAsync(&now->info, cancelCallBack);
        if (CheckMainThread()) {
            while (!(now->flag & DVD_CANCEL)) {
                TaskScheduler();
            }
        } else {
            while (!(now->flag & DVD_CANCEL)) {
                TaskSleep(1);
            }
        }
        DVDClose(&now->info);
        if (now->flag & DVD_INTERRUPT) {
            iTaskKill();
        } else {
            TaskKill(5);
        }
    }
    memset(queue, 0, sizeof(queue));
    now = NULL;
    wait = NULL;
}

cDvdQueue* cDvd::pullReadQueue()
{
    for (int i = 0; i < DVD_QUEUE_NUM; i++) {
        cDvdQueue* q = &queue[i];
        if (q->isEmpty()) {
            memset(q, 0, sizeof(cDvdQueue));
            q->flag |= DVD_USED;
            q->id = next_id++;
            if (next_id == 0) {
                next_id = 1;
            }
            return q;
        }
    }
    return NULL;
}

int cDvd::ReadCheck(int id, u32* mram_size, u32* aram_size, u32* addr)
{
    DVD_READINFO info;
    int ret = readCheckMain(id, &info);

    if (ret == 1) {
        if (mram_size) {
            *mram_size = info.mram_size;
        }
        if (aram_size) {
            *aram_size = info.aram_size;
        }
        if (addr) {
            *addr = info.addr[0];
        }
    }
    return ret;
}

int cDvd::ReadCheck(int id, DVD_READINFO* info)
{
    return readCheckMain(id, info);
}

/* Returns 1 when the file is there, 0 when not yet, or an error (< 0). */
int cDvd::readCheckMain(int id, DVD_READINFO* info)
{
    int ret = 0;

    if (id >= 0) {
        cDvdQueue* q = getQueuePtr(id);
        if (q) {
            switch (q->getResult()) {
            case 2:
                if (!(q->flag & DVD_LEAVE)) {
                    ret = 0;
                    break;
                }
                if (info) {
                    memcpy(info->addr, q->block_addr, sizeof(info->addr));
                    memcpy(info->size, q->block_size, sizeof(info->size));
                    info->mram_size = q->mram_size;
                    info->aram_size = q->aram_size;
                }
                q->PushQueue();
                ret = 1;
                break;
            case 3:
                if (q->flag & DVD_LEAVE) {
                    q->ErrMemFree();
                    q->PushQueue();
                    ret = -4;
                } else {
                    ret = 0;
                }
                break;
            case 4:
                if (!(q->flag & DVD_LEAVE)) {
                    ret = 0;
                    break;
                }
                ret = q->error;
                q->ErrMemFree();
                q->PushQueue();
                break;
            case 0:
            case 1:
                ret = 0;
                break;
            }
        } else {
            ret = -5;
        }
    } else {
        ret = id;
    }
    return ret;
}

cDvdQueue* cDvd::getQueuePtr(u8 id)
{
    for (int i = 0; i < DVD_QUEUE_NUM; i++) {
        if (queue[i].id == id) {
            return &queue[i];
        }
    }
    return NULL;
}

enum { DISC_MES_NUM = 9, LANGUAGE_NUM = 8 };

/* Where the messages of drawError stand, for each language */
struct DISC_MES_POS {
    u16 x;
    u16 y;
};

static DISC_MES_POS disc_mes_pos[LANGUAGE_NUM][DISC_MES_NUM] = {
    { { 0, 0 }, { 60, 120 }, { 50, 120 }, { 50, 120 }, { 50, 120 }, { 55, 120 }, { 50, 100 }, { 60, 140 }, { 60, 120 } },
    { { 0, 0 }, { 50, 120 }, { 80, 120 }, { 50, 170 }, { 50, 170 }, { 40, 140 }, { 50, 100 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 60, 120 }, { 50, 120 }, { 50, 170 }, { 50, 170 }, { 55, 140 }, { 50, 100 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 60, 120 }, { 50, 120 }, { 50, 170 }, { 100, 100 }, { 55, 140 }, { 50, 100 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 60, 120 }, { 50, 120 }, { 50, 170 }, { 100, 100 }, { 55, 140 }, { 50, 100 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 60, 120 }, { 50, 120 }, { 50, 170 }, { 100, 100 }, { 55, 140 }, { 50, 100 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 60, 120 }, { 50, 120 }, { 50, 170 }, { 100, 100 }, { 55, 140 }, { 50, 100 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 60, 120 }, { 50, 120 }, { 50, 170 }, { 100, 100 }, { 55, 140 }, { 50, 100 }, { 0, 0 }, { 0, 0 } },
};

static void drawError(int error, int disc);
static void drawErrorRom(int error, int disc);

static const _GXColor disc_error_color = { 0, 0, 0, 0 };

/* Shows what is wrong with the disc or the drive, until it is right again. */
int cDvd::ErrCheck(int id, u32 mode)
{
    int shown = 0;
    int ret = 1;
    int loop = 1;
    int disc = GetDiscNo();
    int black = 0;

    do {
        int error = -1;

        field_0x2dd0 = DVDGetDriveStatus();
        switch (field_0x2dd0) {
        case 1:
            if (mode == 0) {
                loop = 0;
            } else {
                error = 0;
            }
            break;
        case 0:
            if (field_0x2dd8 == 1) {
                field_0x2dd8 = 0;
            }
            loop = 0;
            break;
        case -1:
            error = 1;
            break;
        case 5:
            error = 2;
            break;
        case 4:
            error = 3;
            break;
        case 6:
            error = 4;
            break;
        case 11:
            error = 5;
            break;
        case 7:
            error = 6;
            break;
        }
        if (SYS_CK(SYSTEM_FLAG_10) || SYS_CK(SYSTEM_FLAG_16)) {
            error = -1;
            loop = 0;
        }
        if (error != -1) {
            SYS_OFF(SYSTEM_FLAG_15);
            mode = 1;
            ret = 1;
            if (shown == 0) {
                if (SYS_CK(SYSTEM_FLAG_0D)) {
                    black = 1;
                }
                SndSetMasterVol(0x10001, 0);
                SndSetMasterVol(0x10002, 0);
                PADControlMotor(0, 2);
                if (Sofdec.isPlay()) {
                    Sofdec.PlayPause(true);
                }
                if (pG->field_0x10 == 1) {
                    MesData.adr[4] = DataAdr(pG->field_0x50, 27);
                    MesData.field_0x18[4] = 0;
                    cMes.setLayout(15, (MessageControl::LAYOUT_TYPE)5);
                }
                systemVISetBlack(0);
                GXSetCopyClear(disc_error_color, 0xFFFFFF);
                GXCopyDisp(pCurrent_buff, true);
                SND_STR* str = Snd.str;
                for (u32 i = 0; i < 4; i++, str++) {
                    if (str->used == 1 && str->type == 1) {
                        if (SndStrStatusCk(str->id, 0x10)) {
                            SndStrReq(str->id, 8, 0, 0);
                        }
                    }
                }
                shown = 1;
            }
            Render_before();
            PadRead();
            if (error != 0) {
                if (pG->field_0x10 == 1) {
                    drawError(error, disc);
                } else {
                    drawErrorRom(error, disc);
                }
            }
            if (Sofdec.isPlay()) {
                ADXM_ExecMain();
            }
            Render_done();
            Render_swap();
            while (vsync_cnt < GetSystemVcnt()) {
            }
            vsync_cnt = 0;
            if (field_0x2dd0 != -1) {
                systemResetCheck();
            }
        }
    } while (loop);
    if (shown) {
        if (black == 1) {
            systemVISetBlack(1);
        }
        Render_before();
        Render_done();
        Render_swap();
        while (vsync_cnt < GetSystemVcnt()) {
        }
        vsync_cnt = 0;
        if (Sofdec.isPlay()) {
            Sofdec.PlayPause(false);
        }
        SndSetMasterVol(0x10001, 0x7F);
        SndSetMasterVol(0x10002, 0x7F);
    }
    return ret;
}

static void drawError(int error, int disc)
{
    bool off = DPF_CK(DISP_FLAG_14) != 0;
    DISC_MES_POS* pos = disc_mes_pos[pSys->field_0x08];
    u16 mes[12] = { 0, 0, 1, 3, 3, 6, 8, 7, 2, 4, 9, 9 };
    u16 no = error;

    if (error == 3 || error == 4) {
        error += disc * 7;
    } else if (error == 6) {
        error += disc;
    }
    pos += no;
    cMes.MesSet(mes[error], pos->x, pos->y, 0x1010090, 15, 0, 1);
    DPF_OFF(DISP_FLAG_14);
    cMes.Move();
    cMes.Trans();
    if (off == true) {
        DPF_ON(DISP_FLAG_14);
    }
}

static void drawRomFont(int x, int y, char* str)
{
    RomFont* font = new RomFont((OSFontHeader*)pG->field_0x0c);

    while (*str) {
        void* image;
        int font_x, font_y, width;

        str = OSGetFontTexture(str, &image, &font_x, &font_y, &width);
        font->setup(image);
        font->draw(x, y, font_x, font_y);
        x += width;
    }
    delete font;
}

/* The same with the letters of the console, when the ones of the game are not there yet */
static void drawErrorRom(int error, int disc)
{
    switch (error) {
    case 1:
        switch (pSys->field_0x08) {
        case 0:
            drawRomFont(70, 120, "エラーが発生しました。");
            drawRomFont(70, 160, "本体のパワーボタンを押して電源を");
            drawRomFont(70, 200, "ＯＦＦにし、本体の取扱説明書の指示に");
            drawRomFont(70, 240, "従ってください。");
            break;
        case 3:
            drawRomFont(50, 100, "Ein Fehler ist aufgetreten.");
            drawRomFont(50, 140, "Bitte schalten Sie den");
            drawRomFont(50, 180, "PlayStation2 aus und lesen");
            drawRomFont(50, 220, "Sie die Bedienungsanleitung,");
            drawRomFont(50, 260, "um weitere Informationen zu erhalten.");
            break;
        case 4:
            drawRomFont(60, 100, "Une erreur est survenue.");
            drawRomFont(60, 140, "Eteignez la console et r\351f\351rez-vous");
            drawRomFont(60, 180, "au manuel d'instructions");
            drawRomFont(60, 220, "PlayStation2 pour de plus");
            drawRomFont(60, 260, "amples informations.");
            break;
        case 5:
            drawRomFont(70, 100, "Se ha producido un error.");
            drawRomFont(70, 140, "Apaga la consola y consulta el");
            drawRomFont(70, 180, "manual de instrucciones de");
            drawRomFont(70, 220, "PlayStation2 para obtener");
            drawRomFont(70, 260, "m\341s informaci\363n.");
            break;
        case 6:
            drawRomFont(50, 120, "Si \350 verificato un errore.");
            drawRomFont(50, 160, "Spegni e consulta il manuale");
            drawRomFont(50, 200, "di istruzioni del PlayStation2");
            drawRomFont(50, 240, "per ulteriori indicazioni.");
            break;
        case 1:
        case 2:
        case 7:
            drawRomFont(50, 120, "An error has occurred.");
            drawRomFont(50, 160, "Turn the power off and refer to");
            drawRomFont(50, 200, "the PlayStation2 Instruction");
            drawRomFont(50, 240, "Booklet for further instructions.");
            break;
        }
        break;
    case 2:
        switch (pSys->field_0x08) {
        case 0:
            drawRomFont(50, 140, "ディスクカバーが開いています。");
            drawRomFont(50, 180, "ゲームを続ける場合は、ディスクカバーを");
            drawRomFont(50, 220, "閉めてください。");
            break;
        case 3:
            drawRomFont(70, 140, "Der Disc-Deckel ist ge\366ffnet.");
            drawRomFont(70, 180, "Bitte den Disc-Deckel schlie\337en,");
            drawRomFont(70, 220, "um mit dem Spiel fortzufahren.");
            break;
        case 4:
            drawRomFont(90, 140, "Le couvercle est ouvert.");
            drawRomFont(90, 180, "Pour continuer \340 jouer,");
            drawRomFont(90, 220, "veuillez fermer le couvercle.");
            break;
        case 5:
            drawRomFont(110, 140, "La tapa est\341 abierta.");
            drawRomFont(110, 180, "Si quieres seguir jugando,");
            drawRomFont(110, 220, "debes cerrar la tapa.");
            break;
        case 6:
            drawRomFont(70, 140, "Il coperchio del disco \350 aperto.");
            drawRomFont(70, 180, "Se vuoi proseguire nel gioco,");
            drawRomFont(70, 220, "chiudi il coperchio del disco.");
            break;
        case 1:
        case 2:
        case 7:
            drawRomFont(70, 140, "The Disc Cover is open.");
            drawRomFont(70, 180, "If you want to continue the game,");
            drawRomFont(70, 220, "please close the Disc Cover.");
            break;
        }
        break;
    case 3:
    case 4:
        switch (pSys->field_0x08) {
        case 0:
            if (disc == 0) {
                drawRomFont(120, 160, "ｂｉｏｈａｚａｒｄ４のディスク１を");
            } else {
                drawRomFont(120, 160, "ｂｉｏｈａｚａｒｄ４のディスク２を");
            }
            drawRomFont(120, 200, "セットしてください。");
            break;
        case 3:
            drawRomFont(70, 160, "Bitte legen Sie die resident evil 4-");
            if (disc == 0) {
                drawRomFont(70, 200, "Disc 1 ein.");
            } else {
                drawRomFont(70, 200, "Disc 2 ein.");
            }
            break;
        case 4:
            drawRomFont(70, 160, "Veuillez ins\351rer le disque de jeu");
            if (disc == 0) {
                drawRomFont(70, 200, "1 de resident evil 4.");
            } else {
                drawRomFont(70, 200, "2 de resident evil 4.");
            }
            break;
        case 5:
            if (disc == 0) {
                drawRomFont(50, 160, "Coloca el disco 1 de resident evil 4.");
            } else {
                drawRomFont(50, 160, "Coloca el disco 2 de resident evil 4.");
            }
            break;
        case 6:
            if (disc == 0) {
                drawRomFont(90, 160, "Inserisci il disco di gioco 1 di");
            } else {
                drawRomFont(90, 160, "Inserisci il disco di gioco 2 di");
            }
            drawRomFont(90, 200, "resident evil 4.");
            break;
        case 1:
        case 2:
        case 7:
            drawRomFont(90, 160, "Please insert the resident evil 4");
            if (disc == 0) {
                drawRomFont(90, 200, "Game Disc 1.");
            } else {
                drawRomFont(90, 200, "Game Disc 2.");
            }
            break;
        }
        break;
    case 5:
        switch (pSys->field_0x08) {
        case 0:
            drawRomFont(60, 140, "ディスクを読めませんでした。");
            drawRomFont(60, 180, "くわしくは、本体の取扱説明書をお読み");
            drawRomFont(60, 220, "ください。");
            break;
        case 3:
            drawRomFont(30, 100, "Diese Game Disc kann nicht gelesen");
            drawRomFont(30, 140, "werden.");
            drawRomFont(30, 180, "Bitte lesen Sie die Bedienungsanleitung");
            drawRomFont(30, 220, "des PlayStation2, um weitere");
            drawRomFont(30, 260, "Informationen zu erhalten.");
            break;
        case 4:
            drawRomFont(70, 120, "La lecture du disque a \351chou\351.");
            drawRomFont(70, 160, "Veuillez vous r\351f\351rer au manuel");
            drawRomFont(70, 200, "d'instructions PlayStation2");
            drawRomFont(70, 240, "pour de plus amples informations.");
            break;
        case 5:
            drawRomFont(50, 120, "No se puede leer el disco.");
            drawRomFont(50, 160, "Consulta el manual de instrucciones");
            drawRomFont(50, 200, "de PlayStation2 para obtener");
            drawRomFont(50, 240, "m\341s informaci\363n.");
            break;
        case 6:
            drawRomFont(50, 120, "Impossibile leggere il disco di gioco.");
            drawRomFont(50, 160, "Per ulteriori indicazioni consulta il");
            drawRomFont(50, 200, "manuale di istruzioni del");
            drawRomFont(50, 240, "PlayStation2.");
            break;
        case 1:
        case 2:
        case 7:
            drawRomFont(50, 120, "The Game Disc could not be read.");
            drawRomFont(50, 160, "Please read the PlayStation2");
            drawRomFont(50, 200, "Instruction Booklet for more");
            drawRomFont(50, 240, "information.");
            break;
        }
        break;
    case 6:
        break;
    }
}

/* There is only one disc. GUESS: the game has only the return and, unused, the two sets of codes; their types and names are made up. */
int cDvd::GetDiscNo()
{
    const char* maker = "08";
    static const char* const game_code[4] = { "G4BJ", "G4BE", "G4BP", "G4BJ" };

    return 0;
}

void RomFontSetting()
{
    if (OSGetFontEncode() == 1) {
        pG->field_0x0c = 0x1ED3100;
    } else {
        pG->field_0x0c = 0x1FD3EE0;
    }
    OSInitFont((void*)pG->field_0x0c);
}

int DvdQueueIsEmpty()
{
    for (int i = 0; i < DVD_QUEUE_NUM; i++) {
        if (!Dvd.queue[i].isEmpty()) {
            return 0;
        }
    }
    return 1;
}
