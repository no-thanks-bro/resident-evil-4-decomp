#ifndef DVD_H
#define DVD_H

#include "types.h"

class cDvdQueue;

struct DVD_READINFO {
};

struct cAramQueue {
};

class cDvdQueue {
public:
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
    int DmaTransReq(u32, u32, u32, u32, u8);
    int pullAramQueue(u32&);
    void DmaTrans(cAramQueue*, u8);
    int TransCheck(int);
    int DmaCancel(int);
    void DmaCancelAll();
};

class cDvd {
public:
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
    int pullReadQueue();
    int ReadCheck(int, u32*, u32*, u32*);
    int ReadCheck(int, DVD_READINFO*);
    int readCheckMain(int, DVD_READINFO*);
    int getQueuePtr(u8);
    int ErrCheck(int, u32);
    int GetDiscNo();
};

int DvdRead(u16, u32, u32, u32, u32, u32, char*, short);
int DvdReadN(const char*, u32, u32, u32, u32, u32, char*, short);
void MemorySwap(void*, void*, u32);
void DvdReadProc();
void RomFontSetting();
int DvdQueueIsEmpty();

#endif
