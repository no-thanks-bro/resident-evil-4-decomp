#include "dvd.h"
#include "global.h"
#include "include_asm.h"
#include "libc.h"
#include "main.h"
#include "main_mem.h"
#include "ps2os.h"
#include "ps2scheduler.h"

/* Memory that MemorySwap uses */
enum { SWAP_ADDR_A = 0x500800, SWAP_ADDR_B = 0x510800, SWAP_SIZE = 0x10000 };

typedef void (cDvdQueue::*DVD_FUNC)();
extern DVD_FUNC ReadFunc[4];

/* A part of a file and where it goes */
struct DVD_BLK {
    u32 type;       /* 0x00: 0xFFFFFFFF = end of the list */
    u32 size;       /* 0x04 */
    u32 field_0x08; /* 0x08 */
    u32 offset;     /* 0x0C */
    u32 field_0x10; /* 0x10 */
    u32 pad_0x14[3];
};

struct DVD_BLK_WORK {
    DVD_BLK blk[2][32];
} __attribute__((aligned(16)));

struct DVD_BLK_PTR {
    DVD_BLK* p[2];
};

extern DVD_BLK_PTR blkPtr;
extern DVD_BLK_PTR blkPtrBak;
extern DVD_BLK_WORK blkWork;
extern DVD_BLK_WORK blkWorkBak;
extern u32 startAddrBak;

struct TRANS_FUNC_TBL {
    void (cDvdQueue::*func[4])(u32 src, u32 dst, u32 size);
};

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
        blkPtr.p[level] = blkWork.blk[level];
        blkPtr.p[level]->type = field_0xa8;
        blkPtr.p[level]->size = file_size;
        blkPtr.p[level]->offset = field_0x78;
        blkPtr.p[level]->field_0x10 = 0;
        blkPtr.p[level]->field_0x08 = 0;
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

INCLUDE_ASM(readMain__9cDvdQueue);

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
    field_0x78 = req->field_0x10;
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

INCLUDE_ASM(LinkQueue__9cDvdQueue);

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

INCLUDE_ASM(func_001B4C20);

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

void cDvd::FileTblExistCheck()
{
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

INCLUDE_ASM(readCheckMain__4cDvdiP12DVD_READINFO);

cDvdQueue* cDvd::getQueuePtr(u8 id)
{
    for (int i = 0; i < DVD_QUEUE_NUM; i++) {
        if (queue[i].id == id) {
            return &queue[i];
        }
    }
    return NULL;
}

INCLUDE_ASM(ErrCheck__4cDvdiUi);

INCLUDE_ASM(func_001B6B18);

INCLUDE_ASM(func_001B6C60);

INCLUDE_ASM(func_001B6D28);

int cDvd::GetDiscNo()
{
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
