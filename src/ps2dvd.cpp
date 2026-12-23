#include "ps2dvd.h"
#include "cri_adx.h"
#include "eekernel.h"
#include "libc.h"
#include "main_mem.h"
#include "ps2os.h"
#include "ps2scheduler.h"
#include "sif.h"
#include "sifdev.h"

#define AFS_NUM 3

/* Number of a file: the AFS file it is in and its place there */
#define FILE_DIR(id) ((id) >> 12)
#define FILE_NO(id) ((id) & 0xFFF)

/* Memory for the sectors of which only a part is wanted */
#define SECTOR_BUFFER ((u8*)0x500800)

/* The task that waits for the end of a read */
#define TASK_DVD 2

/* DVDFileInfo::userData, the state of the game's request */
#define REQ_WAIT 0x40000000
#define REQ_SYNC 0x100

inline int checkReq(volatile u32& flag, u32 bit)
{
    return flag & bit;
}

struct DVD_CB {
    DVDFileInfo* info;
    u8* addr;             /* 0x4 */
    s32 length;           /* 0x8 */
    s32 offset;           /* 0xC */
    DVDCallback callback; /* 0x10 */
    u8* buffer;           /* 0x14 */
};

struct CANCEL_PARAM {
    DVDFileInfo* info;
    DVDCallback callback;
};

const char* afsfile[AFS_NUM + 1] = { "\\BIO4DAT.AFS", "\\BIO4MOV.AFS", "\\BIO4MOV2.AFS", NULL };
int last_fno = -1;
CANCEL_PARAM cancel_param = { NULL, NULL };

static const int afsfilenum[AFS_NUM] = { 2628, 515, 153 };

char* afsfilelist[AFS_NUM];
int* afssizelist[AFS_NUM];
ADXF cur_adxf;
DVD_CB dvdcb;

static void execCancel();
static void checkFile(int* dir, int* no);

int DVDFastOpen(int id, DVDFileInfo* info)
{
    while (1) {
        ADXF adxf;

        if (id == 0) {
            info->adxf = NULL;
            info->length = 0;
            break;
        }
        adxf = DVDOpenADXFileFromNo(FILE_DIR(id), FILE_NO(id));
        if (adxf != NULL) {
            info->adxf = adxf;
            info->length = ADXF_GetFsizeSct(adxf) * ADXF_SECTOR_SIZE;
            break;
        }
        ADXM_ExecMain();
    }
    return 1;
}

int DVDConvertPathToEntrynum(const char* path)
{
    int id;

    if (*path == '/') {
        path++;
    }
    id = DVDNameToIDPlusNo(path);
    return FILE_NO(id) != 0 ? id : -1;
}

int DVDReadAsyncPrio(DVDFileInfo* info, u8* addr, s32 length, s32 offset, DVDCallback callback, s32 prio)
{
    u8* buffer;
    int skip;
    int size;
    int direct = 0;
    volatile u32* req;

    if (addr != SECTOR_BUFFER && ((u32)addr & 0x3F) == 0 && (length & 0x7FF) == 0 && (offset & 0x7FF) == 0) {
        direct = 1;
    }
    if (direct) {
        buffer = addr;
        skip = 0;
    } else {
        buffer = SECTOR_BUFFER;
        skip = (offset % ADXF_SECTOR_SIZE + 63) / 64 * 64;
    }
    if (skip != 0) {
        buffer -= skip;
        if (length > ADXF_SECTOR_SIZE) {
            length -= skip;
        }
    }
    if (offset != 0) {
        ADXF_Seek(info->adxf, offset / ADXF_SECTOR_SIZE, ADXF_SEEK_SET);
    }
    if (offset > ADXF_SECTOR_SIZE) {
        offset %= ADXF_SECTOR_SIZE;
    }
    size = length + offset;
    size += ADXF_SECTOR_SIZE - 1;
    ADXF_ReadNw(info->adxf, size / ADXF_SECTOR_SIZE, buffer);
    req = info->userData;
    if (!checkReq(*req, REQ_WAIT) && !checkReq(*req, REQ_SYNC)) {
        dvdcb.info = info;
        dvdcb.addr = addr;
        dvdcb.length = length;
        dvdcb.offset = offset;
        dvdcb.callback = callback;
        dvdcb.buffer = buffer;
        cur_adxf = info->adxf;
        TaskExec(TASK_DVD, (void*)DVDReadAsyncCallBack, NULL);
        return 1;
    }
    while (1) {
        int stat;

        ADXM_ExecMain();
        stat = ADXF_GetStat(info->adxf);
        if (stat == ADXF_STAT_READEND) {
            break;
        }
        if (stat == ADXF_STAT_ERROR) {
            return 0;
        }
        if (!checkReq(*req, REQ_WAIT) && !CheckMainThread()) {
            TaskSleep(1);
        }
    }
    FlushCache(0);
    if (addr != SECTOR_BUFFER && !direct) {
        memcpy(addr, buffer + offset % ADXF_SECTOR_SIZE, length);
    }
    callback(length, info);
    return 1;
}

/* The task that waits for the end of a read. */
void DVDReadAsyncCallBack()
{
    int stat;

    while (ADXM_ExecMain(), (stat = ADXF_GetStat(cur_adxf)) != ADXF_STAT_READEND) {
        if (stat == ADXF_STAT_STOP) {
            execCancel();
            TaskExit();
        } else if (stat == ADXF_STAT_ERROR) {
            dvdcb.callback(-1, dvdcb.info);
            TaskExit();
        }
        TaskSleep(1);
    }
    execCancel();
    FlushCache(0);
    if (dvdcb.addr != SECTOR_BUFFER
        && (((u32)dvdcb.addr & 0x3F) != 0 || (dvdcb.length & 0x7FF) != 0 || (dvdcb.offset & 0x7FF) != 0)) {
        u8* from = dvdcb.offset % ADXF_SECTOR_SIZE + dvdcb.buffer;

        memcpy(dvdcb.addr, from, dvdcb.length);
    }
    dvdcb.callback(dvdcb.length, dvdcb.info);
    TaskExit();
}

void DVDReadExec()
{
    int stat;

    ADXM_ExecMain();
    stat = ADXF_GetStat(cur_adxf);
    if (stat == ADXF_STAT_READEND) {
        FlushCache(0);
        if (dvdcb.addr != SECTOR_BUFFER
            && (((u32)dvdcb.addr & 0x3F) != 0 || (dvdcb.length & 0x7FF) != 0 || (dvdcb.offset & 0x7FF) != 0)) {
            u8* from = dvdcb.offset % ADXF_SECTOR_SIZE + dvdcb.buffer;

            memcpy(dvdcb.addr, from, dvdcb.length);
        }
        dvdcb.callback(dvdcb.length, dvdcb.info);
        execCancel();
    } else if (stat == ADXF_STAT_STOP) {
        execCancel();
    } else if (stat == ADXF_STAT_ERROR) {
        dvdcb.callback(-1, dvdcb.info);
    }
}

int DVDClose(DVDFileInfo* info)
{
    if (info->adxf != NULL) {
        ADXF_Close(info->adxf);
    }
    return 1;
}

int DVDGetDriveStatus()
{
    return 0;
}

int DVDOpenDir()
{
    return 1;
}

int DVDReadDir()
{
    return 1;
}

int DVDCloseDir()
{
    return 1;
}

int DVDCancelAsync(DVDFileInfo* info, DVDCallback callback)
{
    ADXF adxf = info->adxf;

    if (TaskStatus(TASK_DVD) != 0 && adxf == cur_adxf) {
        ADXF_StopNw(adxf);
        cancel_param.info = info;
        cancel_param.callback = callback;
    } else {
        callback(0, info);
    }
    return 1;
}

/* GUESS: the game removed this function; known is only its text. */
int DVDOpenPath(const char* dir, const char* name)
{
    char path[48];

    sprintf(path, "%s%s", dir, name);
    return DVDConvertPathToEntrynum(path);
}

/* A file whose name is written with other letters.
   GUESS: the game removed this function; known is only the table of the letters. */
int DVDOpenCoded(const char* name, DVDFileInfo* info)
{
    const char* table = " n t  = PAaw j]GmvCBhux#z-35 X * +!Y}[J~.Dsd149Q)8^6I/WSR0Fg UeN cqL?Z2l&:{Ki_TyO7kbrHEV(fo; Mp ";
    char path[128];
    int i;

    for (i = 0; name[i] != '\0'; i++) {
        path[i] = table[name[i] - ' '];
    }
    path[i] = '\0';
    return DVDFastOpen(DVDConvertPathToEntrynum(path), info);
}

/* Reads the directories of the AFS files. The first file in each is the list of the names, behind it stand the sizes. */
void DVDLoadPartition()
{
    for (int i = 0; afsfile[i] != NULL; i++) {
        ADXF adxf;
        int size;
        int count;
        int pos;
        void* info = mem_alloc(ADXF_CALC_PTINFO_SIZE((u32)afsfilenum[i]), NULL, 0, true, 13, 16);

        ADXF_LoadPartitionNw(i, afsfile[i], NULL, info);
        while (ADXF_GetPtStat(i) != ADXF_STAT_READEND) {
            ADXM_ExecMain();
        }
        adxf = ADXF_OpenAfs(i, 0);
        size = ADXF_GetFsizeSct(adxf) * ADXF_SECTOR_SIZE;
        afsfilelist[i] = (char*)mem_alloc(size, NULL, 0, true, 13, 64);
        ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), afsfilelist[i]);
        while (ADXF_GetStat(adxf) != ADXF_STAT_READEND) {
            ADXM_ExecMain();
        }
        ADXF_Close(adxf);
        count = 0;
        for (pos = 0; pos < size; pos++) {
            if (afsfilelist[i][pos] >= 'a' && afsfilelist[i][pos] <= 'z') {
                afsfilelist[i][pos] -= 0x20;
            } else if (afsfilelist[i][pos] == '\r') {
                afsfilelist[i][pos] = '\0';
                count++;
            }
            if (count >= afsfilenum[i]) {
                pos += 2;
                break;
            }
        }
        pos = (pos + 3) & ~3;
        afssizelist[i] = (int*)(pos + afsfilelist[i]);
    }
}

int DVDGetSndNo(int type, int no)
{
    return type == 0 ? no + 1 : no + 0x52;
}

/* The place of a file in an AFS file, 0 when it is not there. */
int DVDNameToIndex(int dir, const char* name)
{
    char path[32];
    char* p;
    int i;
    int no;

    for (i = 0; *name != '\0'; i++, name++) {
        if (*name >= 'a' && *name <= 'z') {
            path[i] = *name - 0x20;
        } else if (*name == '/') {
            path[i] = '\\';
        } else {
            path[i] = *name;
        }
    }
    path[i] = '\0';
    p = afsfilelist[dir];
    while (*p != '\0') {
        p++;
    }
    p += 2;
    for (no = 1; no < afsfilenum[dir]; no++) {
        if (strcmp(path, p) == 0) {
            break;
        }
        while (*p != '\0') {
            p++;
        }
        p += 2;
    }
    if (no >= afsfilenum[dir]) {
        no = 0;
    }
    return no;
}

/* Loads the I/O processor's modules; all stand in one file. */
void DVDLoadModules()
{
    int fd;
    int size;
    void* buf;
    u8* iop;
    sceSifDmaData dma;

    fd = sceOpen("cdrom0:\\MODULES.DAT;1", SCE_RDONLY);
    if (fd < 0) {
        OSReport("Can't load modules.dat fd = %d\n", fd);
    } else {
        OSReport("load %s\n", "cdrom0:\\MODULES.DAT;1");
    }
    size = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);
    buf = memalign(64, size);
    if (buf == NULL) {
        OSReport("Can't alloc memory\n");
    }
    if (size != sceRead(fd, buf, size)) {
        OSReport("Can't read modules.dat\n");
    }
    sceClose(fd);
    iop = (u8*)sceSifAllocIopHeap(size);
    dma.data = buf;
    dma.addr = iop;
    dma.size = size;
    dma.mode = 0;
    sceSifSetDma(&dma, 1);
    while (sceSifLoadModuleBuffer(iop, 0, NULL) < 0) {
        OSReport("Can't load module sio2man\n");
    }
    while (sceSifLoadModuleBuffer(iop + 0x1464, 0, NULL) < 0) {
        OSReport("Can't load module padman\n");
    }
    while (sceSifLoadModuleBuffer(iop + 0xC7CC, 0, NULL) < 0) {
        OSReport("Can't load module libsd\n");
    }
    while (sceSifLoadModuleBuffer(iop + 0x13D54, 40, "thpri=30\0spudma=0\0spuinit=1") < 0) {
        OSReport("Can't load module cse\n");
    }
    char arg[] = "thpri=39\0spucore=1\0sdinit=0\0\0";
    while (sceSifLoadModuleBuffer(iop + 0x1F09C, sizeof(arg), arg) < 0) {
        OSReport("Can't load module cri_adxi\n");
    }
    while (sceSifLoadModuleBuffer(iop + 0x31644, 0, NULL) < 0) {
        OSReport("Can't load module mcman\n");
    }
    while (sceSifLoadModuleBuffer(iop + 0x4AB44, 0, NULL) < 0) {
        OSReport("Can't load module mcserv\n");
    }
    free(buf);
    sceSifFreeIopHeap(iop);
}

void* DVDOpenADXFileFromNo(int dir, int no)
{
    checkFile(&dir, &no);
    return ADXF_OpenAfs(dir, no);
}

const char* DVDIndexToName(int dir, int no)
{
    char* p;

    if (dir >= AFS_NUM || no >= afsfilenum[dir]) {
        return "";
    }
    p = afsfilelist[dir];
    for (int i = 0; i < no; i++) {
        while (*p != '\0') {
            p++;
        }
        p += 2;
    }
    return p;
}

const char* DVDIndexToName(int id)
{
    int dir = FILE_DIR(id);
    int no = FILE_NO(id);
    char* p;

    if (dir >= AFS_NUM || no >= afsfilenum[dir]) {
        return "";
    }
    p = afsfilelist[dir];
    for (int i = 0; i < no; i++) {
        while (*p != '\0') {
            p++;
        }
        p += 2;
    }
    return p;
}

int DVDGetDataSize(int id)
{
    return afssizelist[FILE_DIR(id)][FILE_NO(id)];
}

int DVDGetDataSize(const char* name)
{
    int id = DVDNameToIDPlusNo(name);

    return afssizelist[FILE_DIR(id)][FILE_NO(id)];
}

/* The size of a file in whole sectors. */
int DVDGetSize(int dir, int no)
{
    return (afssizelist[dir][no] + 0x7FF) & 0xFFFFF800;
}

int DVDGetSize(int id)
{
    return DVDGetSize(FILE_DIR(id), FILE_NO(id));
}

void DVDDispSerial()
{
}

/* The number of a file, 0 when there is none of that name. */
int DVDNameToIDPlusNo(const char* name)
{
    char path[64];
    int no;
    int i;
    int dir;

    strcpy(path, name);
    strupr(path);
    for (i = 0; i < AFS_NUM; i++) {
        no = DVDNameToIndex(i, path);
        if (no != 0) {
            dir = i;
            break;
        }
    }
    if (i >= AFS_NUM) {
        return 0;
    }
    return no | dir << 12;
}

/* Tells the one who has cancelled a read that it is over. */
static void execCancel()
{
    if (cancel_param.callback != NULL) {
        cancel_param.callback(0, cancel_param.info);
        cancel_param.callback = NULL;
    }
}

/* A file that is on the disc several times: takes the copy next to the file that was opened last. */
static void checkFile(int* dir, int* no)
{
    if (last_fno > 0) {
        const char* name = DVDIndexToName(*dir, *no);

        for (int i = 0; i < 8; i++) {
            if (strcmp(name, DVDIndexToName(i + last_fno)) == 0) {
                *dir = FILE_DIR(i + last_fno);
                *no = FILE_NO(i + last_fno);
                break;
            }
        }
    }
    last_fno = *dir << 12 | *no;
}
