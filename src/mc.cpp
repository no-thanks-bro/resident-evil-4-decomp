#include "mc.h"
#include "cselib.h"
#include "libc.h"
#include "libmc.h"
#include "main_mem.h"

/* What the game uses of the memory card: one card, a folder for the system and one for each save */
#define CARD_NUM 1
#define FOLDER_NUM 21
#define FILE_NUM 4

/* The state of a card */
#define CARD_EXIST 0x1
#define CARD_FREE_SPACE 0x2
#define CARD_SAVE_FILE 0x4
#define CARD_NEW 0x8
#define CARD_FORMAT 0x10
#define CARD_INVALID_DATA 0x20
#define CARD_FREE_SYSTEM 0x100
#define CARD_FREE_GAME 0x200
#define CARD_FREE_ALL 0x400

/* The state of a file */
#define FILE_EXIST 0x1
#define FILE_TOO_LARGE 0x2
#define FILE_TOO_SMALL 0x4

/* A step that is not finished yet */
#define RESULT_BUSY -1

struct MC_FILE {
    u32 flag;             /* 0x00 */
    char name[32];        /* 0x04 */
    s32 size;             /* 0x24 */
    s32 type;             /* 0x28 */
    s32 real_size;        /* 0x2C: on the card */
    sceMcStDateTime date; /* 0x30 */
    u8* work;             /* 0x38 */
};

/* What the game asks for */
struct MC_REQUEST {
    s32 file;
    s32 folder;
    u8* buf;
};

struct MC_WORK {
    void (*exec)();                    /* 0x0000: the running request */
    char folder[FOLDER_NUM][32];       /* 0x0004 */
    u32 card[CARD_NUM];                /* 0x02A4 */
    MC_FILE file[FOLDER_NUM][FILE_NUM]; /* 0x02A8 */
    MC_REQUEST req;                    /* 0x1658 */
    s32 status;                        /* 0x1664 */
    s32 step;                          /* 0x1668: of the request */
    s32 error;                         /* 0x166C */
    s32 result;                        /* 0x1670: of the operation */
    s32 op_step;                       /* 0x1674 */
    s32 broken;                        /* 0x1678: not all was read or written */
    s32 retry;                         /* 0x167C */
    s32 fd;                            /* 0x1680 */
    s32 port;                          /* 0x1684 */
    s32 file_no;                       /* 0x1688 */
    s32 folder_no;                     /* 0x168C */
    s32 size;                          /* 0x1690 */
    u8* buf;                           /* 0x1694 */
    s32 field_0x1698;                  /* 0x1698 */
    s32 select;                        /* 0x169C: the answer to a question */
    s32 cmd;                           /* 0x16A0 */
    s32 ret;                           /* 0x16A4: what the library reports */
    s32 type;                          /* 0x16A8 */
    s32 free;                          /* 0x16AC */
    s32 format;                        /* 0x16B0 */
    s32 extra_no;                      /* 0x16B4: the icons are saved behind the data */
    u32 save_mode;                     /* 0x16B8 */
    u8* save_buf[FILE_NUM - 1];        /* 0x16BC */
};

static s32 checkFolderNo;
static MC_WORK mc;
static sceMcTblGetDir dirTable[6];

static void execCardCheck();
static void clearCard(u32* card);
static void clearFile(MC_FILE* file);
static void clearRequest();
static void startExec(void (*exec)());
static void endExec();
static int checkFolderName();
static void clearSelect();
static void judgeFirstCheck();
static void execFirstCheck();
static void execSave();
static void execLoad();
static void startOp();
static void endOp(int result);
static void setError(int ret);
static int opCheckCard(int port);
static int opCheckChange(int port);
static int opRead(int port, int folder, int file, u8* buf, int offset, int size);
static int opWrite(int port, int folder, int file, u8* buf, int offset, int size);
static int opMakeFolder(int folder, int port);
static int opCreateFile(int port, int folder, int file);
static int opFormat(int port);

void* operator new(unsigned int size)
{
    return mem_calloc(size, "operator new", 0, true, 13, 16);
}

void* operator new[](unsigned int size)
{
    return mem_calloc(size, "operator new", 0, true, 13, 16);
}

void operator delete(void* p)
{
    Mem_free(p);
}

void operator delete[](void* p)
{
    Mem_free(p);
}

void mcInitialize()
{
    scePrintf("CAPCOM RD3 Memory Card System Ver.%s-%d\n", "1.11", 1);
    sceMcInit();
    memset(&mc, 0, sizeof(mc));
}

void mcExecute()
{
    if (mc.exec != NULL) {
        mc.exec();
    }
}

int mcGetStatus()
{
    if (mc.exec != NULL) {
        return mc.status;
    }
    return 0;
}

/* How many clusters of 1024 bytes a folder takes */
int mcGetFolderCluster(int folder)
{
    int num = 2;
    MC_FILE* file = &mc.file[folder][0];

    do {
        num += (file->size + 1023) / 1024;
        file++;
    } while (file < &mc.file[folder + 1][0]);
    return num + 2;
}

int mcGetFreeSize(int port)
{
    if (mcGetStatus() != 0) {
        return -1;
    }
    return mc.free;
}

void mcInitSystem()
{
    int i;
    int j;

    for (i = 0; i < CARD_NUM; i++) {
        clearCard(&mc.card[i]);
    }
    for (i = 0; i < FOLDER_NUM; i++) {
        for (j = 0; j < FILE_NUM; j++) {
            clearFile(&mc.file[i][j]);
        }
    }
    clearRequest();
}

void mcSetCurrentFolder(int folder, char* name)
{
    strcpy(mc.folder[folder], name);
}

int mcSetFileInfo(int folder, int no, char* name, int size, int type)
{
    if (no < 0 || no >= FILE_NUM) {
        return -5;
    }

    MC_FILE* file = &mc.file[folder][no];

    strcpy(file->name, name);
    file->size = size;
    file->type = type;
    return 1;
}

int mcSetFileWorkArea(int folder, int no, u8* buf)
{
    MC_REQUEST* req = &mc.req;

    if (no < 0 || no >= FILE_NUM) {
        return -5;
    }

    MC_FILE* file = &mc.file[folder][no];

    req->buf = buf;
    file->work = buf;
    req->file = no;
    req->folder = folder;
    return 1;
}

int mcIsExistCard(int port)
{
    u32* card = &mc.card[port];

    return *card & CARD_EXIST;
}

int mcIsExistFreeSpace(int port)
{
    u32* card = &mc.card[port];

    if (*card & CARD_FREE_SPACE) {
        return 1;
    }
    return 0;
}

int mcIsExistSaveFile(int port)
{
    u32* card = &mc.card[port];

    if (*card & CARD_SAVE_FILE) {
        return 1;
    }
    return 0;
}

int mcIsInvalidSaveData(int port)
{
    u32* card = &mc.card[port];

    if (*card & CARD_INVALID_DATA) {
        return 1;
    }
    return 0;
}

/* Tells only once that the card is new */
int mcIsNewCard(int port)
{
    u32* card = &mc.card[port];

    if (*card & CARD_NEW) {
        *card &= ~CARD_NEW;
        return 1;
    }
    return 0;
}

int mcIsFormat(int port)
{
    u32* card = &mc.card[port];

    if (*card & CARD_FORMAT) {
        return 1;
    }
    return 0;
}

int mcIsExistFile(int folder, int no)
{
    MC_FILE* file = &mc.file[folder][no];

    return file->flag & FILE_EXIST;
}

int mcIsInvalidFile(int folder, int no)
{
    MC_FILE* file = &mc.file[folder][no];

    if (file->flag & (FILE_TOO_LARGE | FILE_TOO_SMALL)) {
        return 1;
    }
    return 0;
}

int mcRequestFirstCheck()
{
    if (mcGetStatus() != 0) {
        return -1;
    }
    if (checkFolderName() < 0) {
        return -2;
    }
    startExec(execFirstCheck);
    return 1;
}

int mcRequestSave(int folder, int no, u8* buf, int size)
{
    if (mcGetStatus() != 0) {
        return -1;
    }
    if (checkFolderName() < 0) {
        return -2;
    }
    if (no < 0 || no >= FILE_NUM) {
        return -5;
    }
    mcSetFileWorkArea(folder, no, buf);
    mc.file_no = no;
    mc.folder_no = folder;
    mc.size = size;
    mc.extra_no = 0;
    if (mc.save_mode < 2 && (!(mc.file[folder][3].flag & FILE_EXIST)
                             || (mc.file[folder][3].flag & (FILE_TOO_LARGE | FILE_TOO_SMALL)))) {
        mc.save_mode = 2;
    } else if (mc.save_mode == 0 && (!(mc.file[folder][1].flag & FILE_EXIST)
                                     || mc.file[folder][1].size != mc.file[folder][1].real_size)) {
        mc.save_mode = 2;
    }
    startExec(execSave);
    return 1;
}

int mcRequestLoad(int folder, int no, u8* buf, int size)
{
    if (mcGetStatus() != 0) {
        return -1;
    }
    if (checkFolderName() < 0) {
        return -2;
    }
    if (no < 0 || no >= FILE_NUM) {
        return -5;
    }
    mcSetFileWorkArea(folder, no, buf);
    mc.file_no = no;
    mc.folder_no = folder;
    mc.size = size;
    startExec(execLoad);
    return 1;
}

int mcGetSaveTime(int folder, int no)
{
    return (int)&mc.file[folder][no].date;
}

void mcSetSaveMode(int mode)
{
    mc.save_mode = mode;
}

void mcSetSaveBuff(int no, u8* buf)
{
    if (no != 0) {
        mc.save_buf[no - 1] = buf;
    }
}

int mcCardCheck(int port)
{
    if (mcGetStatus() != 0) {
        return 1;
    }
    mc.port = port;
    startExec(execCardCheck);
    return 0;
}

static void execCardCheck()
{
    switch (mc.step) {
    case 0:
        startOp();
        mc.status = 2;
        mc.step++;
    case 1:
        if (opCheckCard(mc.port) == RESULT_BUSY) {
            return;
        }
    }
    endExec();
}

static void clearCard(u32* card)
{
    *card = 0;
}

static void clearFile(MC_FILE* file)
{
    file->flag = 0;
    file->type = -1;
    file->work = NULL;
}

static void clearRequest()
{
    mc.req.file = -1;
}

static void startExec(void (*exec)())
{
    mc.exec = exec;
    mc.step = 0;
    mc.status = 1;
}

static void endExec()
{
    mc.exec = NULL;
}

/* Every folder must have its name */
static int checkFolderName()
{
    for (int i = 0; i < FOLDER_NUM; i++) {
        if (mc.folder[i][0] == '\0') {
            return -1;
        }
    }
    return 1;
}

static void clearSelect()
{
    mc.select = -1;
}

/* Which card is used, and the status that the first check ends with */
static void judgeFirstCheck()
{
    u32 state[2];
    int i;

    state[0] = state[1] = 0xFFFFFFFF;
    for (i = 0; i < CARD_NUM; i++) {
        if (!mcIsExistCard(i)) {
            if (mcIsInvalidSaveData(i)) {
                state[i] = 0x80000022;
            } else {
                state[i] = 0x80000005;
            }
        } else if (!mcIsFormat(i)) {
            state[i] = 0x80000008;
        } else if (mcIsExistSaveFile(i)) {
            state[i] = 0x80000007;
        } else if (!mcIsExistFreeSpace(i)) {
            state[i] = 0x80000006;
        } else {
            state[i] = 0x80000008;
        }
    }
    if (state[0] == state[1]) {
        mc.port = 2;
        mc.status = state[0];
    } else if (state[0] == 0x80000022) {
        mc.port = 0;
        mc.status = state[0];
    } else if (state[1] == 0x80000022) {
        mc.port = 1;
        mc.status = state[1];
    } else if (state[0] == 0x80000007) {
        mc.port = 0;
        mc.status = state[0];
    } else if (state[1] == 0x80000007) {
        mc.port = 1;
        mc.status = state[1];
    } else if (state[0] == 0x80000008) {
        mc.port = 0;
        mc.status = state[0];
    } else if (state[1] == 0x80000008) {
        mc.port = 1;
        mc.status = state[1];
    } else if (state[0] == 0x80000006) {
        mc.port = 0;
        mc.status = state[0];
    } else if (state[1] == 0x80000006) {
        mc.port = 1;
        mc.status = state[1];
    } else if (state[0] == 0x80000005) {
        mc.port = 0;
        mc.status = state[0];
    } else {
        mc.port = 1;
        mc.status = 0x80000005;
    }
}

static void execFirstCheck()
{
    switch (mc.step) {
    case 0:
        mc.port = 0;
        mc.step++;
    case 1:
        startOp();
        mc.status = 2;
        mc.step++;
    case 2:
        if (opCheckCard(mc.port) == RESULT_BUSY) {
            break;
        }
        if (!mcIsExistCard(mc.port)) {
            mc.step = 10;
            break;
        }
        if (mc.req.file == -1) {
            if (mcIsFormat(mc.port)) {
                if (mcIsExistSaveFile(mc.port)) {
                    if (!mcIsInvalidSaveData(mc.port)) {
                        mc.step = -1;
                    } else {
                        mc.step = 10;
                    }
                } else if (mcIsExistFreeSpace(mc.port)) {
                    mc.step = -1;
                } else {
                    mc.step = 10;
                }
            } else {
                mc.step = -1;
            }
            break;
        }
        if (mcIsFormat(mc.port) && mcIsExistSaveFile(mc.port) && !mcIsInvalidSaveData(mc.port)) {
            mc.step++;
        } else {
            mc.step = 10;
            break;
        }
    case 3:
        mc.file_no = mc.req.file;
        mc.folder_no = 0;
        if (mc.size == 0) {
            mc.size = mc.file[0][mc.file_no].size;
        }
        mc.buf = mc.req.buf;
        mc.status = 3;
        startOp();
        mc.step++;
    case 4:
        if (opRead(mc.port, mc.folder_no, mc.file_no, mc.buf, 0, mc.size) == RESULT_BUSY) {
            break;
        }
        if (mc.result == 0) {
            mc.step = 200;
            break;
        }
        mc.card[mc.port] |= CARD_INVALID_DATA;
        mc.step = 10;
    case 10:
        mc.port++;
        if (mc.port < CARD_NUM) {
            mc.step = 1;
        } else {
            judgeFirstCheck();
            mc.step = 100;
        }
        break;
    default:
        endExec();
        break;
    }
}

static void execSave()
{
    char path[64];
    MC_FILE* file;

    switch (mc.step) {
    case 0:
        mc.port = -1;
        mc.select = 0;
        mc.step++;
    case 1:
        if (mc.select == -1) {
            break;
        }
        if (mc.select == -2) {
            mc.step = -1;
            break;
        }
        mc.port = mc.select;
        startOp();
        mc.status = 2;
        if (mc.folder_no != 0 && mc.save_mode != 0 && mcIsExistCard(mc.port) && mcIsFormat(mc.port)
            && mcIsExistFile(mc.folder_no, 2)) {
            mc.step = 50;
            break;
        }
        mc.step++;
    case 2:
        if (!mcIsExistCard(mc.port)) {
            mc.status = 0x4000000A;
            clearSelect();
            mc.step = 100;
            break;
        }
        if (!mcIsFormat(mc.port)) {
            mc.step = 10;
        } else if (!mcIsExistFile(mc.folder_no, mc.file_no)) {
            if (mcIsExistFreeSpace(mc.port)) {
                mc.step++;
            } else {
                mc.status = 0x4000001A;
                clearSelect();
                mc.step = 100;
                break;
            }
        } else {
            if (mcIsInvalidFile(mc.folder_no, mc.file_no)) {
                mc.step++;
            } else {
                mc.step = 30;
            }
            break;
        }
    case 3:
        if (opCheckChange(mc.port) == RESULT_BUSY) {
            break;
        }
        if (mc.result == 0) {
            if (mc.select == 0) {
                mc.step = 20;
            } else if (mc.select == 1) {
                endExec();
            } else {
                startOp();
            }
        } else {
            mc.status = 0x4000000A;
            clearSelect();
            mc.step = 100;
        }
        break;
    case 10:
        if (opCheckChange(mc.port) == RESULT_BUSY) {
            break;
        }
        if (mc.result == 0) {
            if (mc.select == -1) {
                startOp();
                break;
            }
            if (mc.select == 0) {
                mc.step++;
            } else {
                endExec();
                break;
            }
        } else {
            mc.status = 0x4000000A;
            clearSelect();
            mc.step = 100;
            break;
        }
    case 11:
        startOp();
        mc.status = 12;
        mc.step++;
    case 12:
        if (opFormat(mc.port) == RESULT_BUSY) {
            break;
        }
        if (mc.result == 0) {
            mc.step = 20;
        } else {
            mc.status = 0x4000000D;
            clearSelect();
            mc.step = 100;
        }
        break;
    case 20:
        mc.status = 15;
        startOp();
        mc.step++;
        if (mc.file_no != 0) {
            mc.step++;
            break;
        }
    case 21:
        if (opMakeFolder(mc.folder_no, mc.port) == RESULT_BUSY) {
            break;
        }
        if (mc.result != 0) {
            mc.status = 0x48000010;
            clearSelect();
            mc.step = 100;
            break;
        }
        mc.step++;
    case 22:
        mc.status = 15;
        startOp();
        mc.step++;
    case 23:
        file = &mc.file[mc.folder_no][mc.file_no];
        opCreateFile(mc.port, mc.folder_no, mc.file_no);
        if (mc.result == RESULT_BUSY) {
            break;
        }
        if (mc.result == 0) {
            file->flag = FILE_EXIST;
            if (mc.file_no == 3) {
                mc.card[mc.port] |= CARD_SAVE_FILE;
            }
            mc.status = 0x40000019;
            mc.step = 40;
        } else {
            mc.status = 0x48000010;
            clearSelect();
            mc.step = 100;
        }
        break;
    case 30:
        mc.file_no = mc.req.file;
        mc.folder_no = mc.req.folder;
        file = &mc.file[mc.folder_no][mc.file_no];
        if (mc.size == 0) {
            mc.size = file->size;
        }
        mc.buf = mc.req.buf;
        mc.status = 23;
        startOp();
        mc.step++;
    case 31:
        if (mc.save_mode != 2 && mc.extra_no == 3) {
            if (opWrite(mc.port, mc.folder_no, mc.file_no, mc.buf + 0xC0, 0xC0, 68) == RESULT_BUSY) {
                break;
            }
        } else {
            if (opWrite(mc.port, mc.folder_no, mc.file_no, mc.buf, 0, mc.size) == RESULT_BUSY) {
                break;
            }
        }
    case 40:
        if (mc.extra_no < 3 && (mc.folder_no != 0 || mc.save_mode != 0)) {
            if (mc.save_mode == 0) {
                mc.extra_no = 3;
            } else if (mc.extra_no == 1 && mc.folder_no == 0) {
                mc.extra_no = 3;
            } else {
                mc.extra_no++;
            }
            mc.file_no = mc.extra_no;
            mc.size = 0;
            mcSetFileWorkArea(mc.folder_no, mc.extra_no, mc.save_buf[mc.extra_no - 1]);
            if (!mcIsExistFile(mc.folder_no, mc.file_no) || mcIsInvalidFile(mc.folder_no, mc.file_no)) {
                mc.step = 20;
            } else {
                mc.step = 30;
            }
        } else {
            mc.save_mode = 0;
            mc.extra_no = 0;
            endExec();
        }
        break;
    case 50:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        sceSnprintf(path, sizeof(path), "/%s/%s", mc.folder[mc.folder_no], mc.file[mc.folder_no][2].name);
        if (sceMcDelete(mc.port, 0, path) != 0) {
            break;
        }
        mc.step++;
    case 51:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret >= 0) {
            mc.fd = mc.ret;
            mc.file[mc.folder_no][2].flag &= ~FILE_EXIST;
        } else {
            endOp(1);
            setError(mc.ret);
        }
        mc.step = 2;
        break;
    default:
        endExec();
        break;
    }
}

static void execLoad()
{
    MC_FILE* file;

    switch (mc.step) {
    case 0:
        mc.port = -1;
        mc.select = 0;
        mc.step++;
    case 1:
        if (mc.select == -1) {
            break;
        }
        if (mc.select == -2) {
            mc.step = -1;
            break;
        }
        mc.port = mc.select;
        startOp();
        mc.status = 2;
        mc.step++;
    case 2:
        if (!mcIsExistCard(mc.port)) {
            mc.status = 0x4000000A;
            clearSelect();
            mc.step = 100;
        } else if (!mcIsFormat(mc.port)) {
            mc.status = 0x4000001D;
            clearSelect();
            mc.step = 100;
        } else if (!mcIsExistFile(mc.folder_no, mc.file_no)) {
            mc.status = 0x4000001D;
            clearSelect();
            mc.step = 100;
        } else if (mcIsInvalidFile(mc.folder_no, mc.file_no)) {
            mc.status = 0x4000001B;
            clearSelect();
            mc.step = 100;
        } else {
            mc.step = 10;
        }
        break;
    case 10:
        mc.file_no = mc.req.file;
        mc.folder_no = mc.req.folder;
        file = &mc.file[mc.folder_no][mc.file_no];
        if (mc.size == 0) {
            mc.size = file->size;
        }
        mc.buf = mc.req.buf;
        mc.status = 32;
        startOp();
        mc.step++;
    case 11:
        if (opRead(mc.port, mc.folder_no, mc.file_no, mc.buf, 0, mc.size) == RESULT_BUSY) {
            break;
        }
    default:
        endExec();
        break;
    }
}

static void startOp()
{
    mc.result = RESULT_BUSY;
    mc.op_step = 0;
}

static void endOp(int result)
{
    mc.result = result;
    mc.op_step = -1;
}

static void setError(int ret)
{
    if (ret >= 0) {
        mc.error = 0;
        return;
    }
    switch (ret) {
    case sceMcResNoFormat:
        mc.error = 2;
        break;
    case sceMcResFullDevice:
        mc.error = 3;
        break;
    case sceMcResNoEntry:
    case sceMcResDeniedPermit:
    case sceMcResUpLimitHandle:
    case sceMcResFailReplace:
        mc.error = 5;
        break;
    default:
        mc.error = 1;
        break;
    }
}

/* Looks at the card and at all files of the game */
static int opCheckCard(int port)
{
    char path[32];
    u32* card = &mc.card[port];
    MC_FILE* file;
    int i;

    switch (mc.op_step) {
    case 0:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        mc.retry = 0;
        mc.op_step++;
    case 1:
        if (sceMcGetInfo(port, 0, &mc.type, &mc.free, &mc.format) != 0) {
            break;
        }
        mc.op_step++;
    case 2:
        if (sceMcSync(1, &mc.cmd, &mc.ret) != 1) {
            break;
        }
        *card &= CARD_SAVE_FILE | CARD_NEW;
        if (mc.ret >= sceMcResNoFormat && mc.ret <= 0) {
            if (mc.type == sceMcTypePS2) {
                *card |= CARD_EXIST;
                if (mc.format != 0) {
                    *card |= CARD_FORMAT;
                    int system = mcGetFolderCluster(0);
                    int game = mcGetFolderCluster(1);
                    if (mc.free >= system + game) {
                        *card |= CARD_FREE_ALL | CARD_FREE_SPACE;
                    }
                    if (mc.free >= system) {
                        *card |= CARD_FREE_SYSTEM | CARD_FREE_SPACE;
                    }
                    if (mc.free >= game) {
                        *card |= CARD_FREE_GAME | CARD_FREE_SPACE;
                    }
                    if (mc.ret != sceMcResChangedCard) {
                        endOp(0);
                        break;
                    }
                    *card |= CARD_NEW;
                    *card &= ~CARD_SAVE_FILE;
                    file = &mc.file[0][0];
                    do {
                        file->flag = 0;
                        file++;
                    } while (file <= &mc.file[FOLDER_NUM - 1][FILE_NUM - 1]);
                    checkFolderNo = 0;
                    mc.op_step++;
                } else {
                    if (mc.ret == sceMcResNoFormat) {
                        *card |= CARD_NEW;
                    }
                    file = &mc.file[0][0];
                    do {
                        file->flag = 0;
                        file++;
                    } while (file <= &mc.file[FOLDER_NUM - 1][FILE_NUM - 1]);
                    endOp(0);
                    break;
                }
            } else {
                endOp(0);
                break;
            }
        } else {
            mc.retry++;
            if (mc.retry < 4) {
                mc.op_step--;
            } else {
                *card = 0;
                endOp(0);
            }
            break;
        }
    case 3:
        sceSnprintf(path, sizeof(path), "/%s/*", mc.folder[checkFolderNo]);
        if (sceMcGetDir(port, 0, path, 0, 6, dirTable) != 0) {
            break;
        }
        mc.op_step++;
    case 4:
        if (sceMcSync(1, &mc.cmd, &mc.ret) != 1) {
            break;
        }
        if (mc.ret >= 0) {
            *card |= CARD_SAVE_FILE;
            file = &mc.file[checkFolderNo][0];
            do {
                for (i = 0; i < mc.ret; i++) {
                    if (strcmp(file->name, (char*)dirTable[i].EntryName) == 0) {
                        file->flag |= FILE_EXIST;
                        file->date = dirTable[i]._Modify;
                        file->real_size = dirTable[i].FileSizeByte;
                        if (dirTable[i].FileSizeByte > file->size) {
                            file->flag |= FILE_TOO_LARGE;
                        } else if (dirTable[i].FileSizeByte < file->size) {
                            file->flag |= FILE_TOO_SMALL;
                            file->real_size = dirTable[i].FileSizeByte;
                        }
                        if (file->flag & (FILE_TOO_LARGE | FILE_TOO_SMALL)) {
                            *card |= CARD_INVALID_DATA;
                        }
                        break;
                    }
                }
                if (!(file->flag & FILE_EXIST)) {
                    *card |= CARD_INVALID_DATA;
                }
                file++;
            } while (file < &mc.file[checkFolderNo + 1][0]);
        } else if (mc.ret == sceMcResNoFormat || mc.ret < -10) {
            mc.op_step = 0;
            break;
        }
        if (checkFolderNo < FOLDER_NUM) {
            checkFolderNo++;
            mc.op_step--;
        } else {
            endOp(0);
        }
        break;
    }
    return mc.result;
}

/* Has the card been changed or removed? */
static int opCheckChange(int port)
{
    switch (mc.op_step) {
    case 0:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        mc.op_step++;
    case 1:
        if (sceMcGetInfo(port, 0, &mc.type, &mc.free, &mc.format) != 0) {
            break;
        }
        mc.op_step++;
    case 2:
        if (sceMcSync(1, &mc.cmd, &mc.ret) != 1) {
            break;
        }
        if (mc.ret == 0) {
            mc.result = 0;
        } else if (mc.ret == sceMcResChangedCard || mc.ret == sceMcResNoFormat) {
            if (mc.type == sceMcTypePS2) {
                mc.result = 3;
            } else {
                mc.result = 0;
            }
        } else if (mcIsExistCard(port)) {
            mc.result = 4;
        } else {
            mc.result = 0;
        }
        mc.op_step = -1;
        break;
    }
    return mc.result;
}

static int opRead(int port, int folder, int no, u8* buf, int offset, int size)
{
    char path[64];
    MC_FILE* file = &mc.file[folder][no];

    switch (mc.op_step) {
    case 0:
        if (!mcIsExistCard(port)) {
            endOp(4);
            mc.error = 1;
            break;
        }
        if (!mcIsExistSaveFile(port) || !mcIsExistFile(folder, no)) {
            endOp(4);
            mc.error = 5;
            break;
        }
        if (mcIsInvalidFile(folder, no)) {
            endOp(4);
            mc.error = 4;
            break;
        }
        mc.broken = 0;
        mc.op_step++;
    case 1:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        mc.op_step++;
    case 2:
        sceSnprintf(path, sizeof(path), "/%s/%s", mc.folder[folder], file->name);
        if (sceMcOpen(port, 0, path, SCE_RDONLY) != 0) {
            break;
        }
        mc.op_step++;
    case 3:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret < 0) {
            endOp(1);
            setError(mc.ret);
            if (mc.ret < -10) {
                mc.card[port] = 0;
            }
            break;
        }
        mc.fd = mc.ret;
        mc.op_step++;
    case 4:
        if (offset != 0) {
            if (sceMcSeek(mc.fd, offset, 0) != 0) {
                break;
            }
        }
        mc.op_step++;
    case 5:
        if (offset != 0) {
            if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
                break;
            }
            if (mc.ret == offset) {
                mc.op_step++;
            } else if (mc.ret >= 0) {
                mc.broken = 1;
                mc.op_step = 8;
                break;
            } else {
                endOp(1);
                setError(mc.ret);
                if (mc.ret < -10) {
                    mc.card[port] = 0;
                }
                break;
            }
        } else {
            mc.op_step++;
        }
    case 6:
        if (sceMcReadFast(mc.fd, buf, size) != 0) {
            break;
        }
        mc.op_step++;
    case 7:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret == size) {
            mc.op_step++;
        } else if (mc.ret < 0) {
            endOp(1);
            setError(mc.ret);
            if (mc.ret < -10) {
                mc.card[port] = 0;
            }
            break;
        } else {
            mc.broken = 1;
            mc.op_step++;
        }
    case 8:
        if (sceMcClose(mc.fd) != 0) {
            break;
        }
        mc.op_step++;
    case 9:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret == 0) {
            if (mc.broken == 0) {
                endOp(0);
                mc.error = 0;
            } else {
                endOp(2);
                mc.error = 4;
            }
        } else {
            endOp(1);
            setError(mc.ret);
            if (mc.ret < -10) {
                mc.card[port] = 0;
            }
        }
        break;
    }
    return mc.result;
}

static int opWrite(int port, int folder, int no, u8* buf, int offset, int size)
{
    char path[64];
    MC_FILE* file = &mc.file[folder][no];

    switch (mc.op_step) {
    case 0:
        if (!mcIsExistCard(port)) {
            endOp(4);
            mc.error = 1;
            break;
        }
        if (!mcIsExistSaveFile(port) || !mcIsExistFile(folder, no)) {
            endOp(4);
            mc.error = 5;
            break;
        }
        if (mcIsInvalidFile(folder, no)) {
            endOp(4);
            mc.error = 4;
            break;
        }
        mc.broken = 0;
        mc.op_step++;
    case 1:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        mc.op_step++;
    case 2:
        sceSnprintf(path, sizeof(path), "/%s/%s", mc.folder[folder], file->name);
        if (sceMcOpen(port, 0, path, SCE_WRONLY) != 0) {
            break;
        }
        mc.op_step++;
    case 3:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret < 0) {
            endOp(1);
            setError(mc.ret);
            break;
        }
        mc.fd = mc.ret;
        mc.op_step++;
    case 4:
        if (offset != 0) {
            if (sceMcSeek(mc.fd, offset, 0) != 0) {
                break;
            }
        }
        mc.op_step++;
    case 5:
        if (offset != 0) {
            if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
                break;
            }
            if (mc.ret == offset) {
                mc.op_step++;
            } else if (mc.ret >= 0) {
                mc.broken = 1;
                mc.op_step = 8;
                break;
            } else {
                endOp(1);
                setError(mc.ret);
                break;
            }
        } else {
            mc.op_step++;
        }
    case 6:
        if (sceMcWriteFast(mc.fd, buf, size) != 0) {
            break;
        }
        mc.op_step++;
    case 7:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret == size) {
            file->real_size = file->size;
            mc.op_step++;
        } else if (mc.ret < 0) {
            endOp(1);
            setError(mc.ret);
            break;
        } else {
            mc.broken = 1;
            mc.op_step++;
        }
    case 8:
        if (sceMcClose(mc.fd) != 0) {
            break;
        }
        mc.op_step++;
    case 9:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret == 0) {
            if (mc.broken == 0) {
                endOp(0);
                mc.error = 0;
            } else {
                endOp(2);
                mc.error = 4;
            }
        } else {
            endOp(1);
            setError(mc.ret);
        }
        break;
    }
    return mc.result;
}

static int opMakeFolder(int folder, int port)
{
    char path[32];

    switch (mc.op_step) {
    case 0:
        if (!mcIsExistCard(port)) {
            endOp(4);
            mc.error = 1;
            break;
        }
        if (!mcIsFormat(port)) {
            endOp(4);
            mc.error = 2;
            break;
        }
        mc.broken = 0;
        mc.op_step++;
    case 1:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        mc.op_step++;
    case 2:
        sceSnprintf(path, sizeof(path), "/%s", mc.folder[folder]);
        if (sceMcMkdir(port, 0, path) != 0) {
            break;
        }
        mc.op_step++;
    case 3:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret == 0 || mc.ret == sceMcResNoEntry) {
            endOp(0);
        } else {
            endOp(1);
            setError(mc.ret);
        }
        break;
    }
    return mc.result;
}

static int opCreateFile(int port, int folder, int no)
{
    char path[64];
    MC_FILE* file = &mc.file[folder][no];

    switch (mc.op_step) {
    case 0:
        if (!mcIsExistCard(port)) {
            endOp(4);
            mc.error = 1;
            break;
        }
        if (!mcIsFormat(port)) {
            endOp(4);
            mc.error = 2;
            break;
        }
        mc.broken = 0;
        mc.op_step++;
    case 1:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        mc.op_step++;
    case 2:
        sceSnprintf(path, sizeof(path), "/%s/%s", mc.folder[folder], file->name);
        if (sceMcOpen(port, 0, path, SCE_WRONLY | SCE_CREAT) != 0) {
            break;
        }
        mc.op_step++;
    case 3:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret >= 0) {
            mc.fd = mc.ret;
            mc.buf = file->work;
            if (mc.size == 0) {
                mc.size = file->size;
            }
            mc.op_step++;
        } else {
            endOp(1);
            setError(mc.ret);
            break;
        }
    case 4:
        if (sceMcWriteFast(mc.fd, mc.buf, mc.size) != 0) {
            break;
        }
        mc.op_step++;
    case 5:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret == mc.size) {
            file->flag |= FILE_EXIST;
            mc.op_step++;
        } else if (mc.ret >= 0) {
            if (mc.size < mc.ret) {
                file->flag |= FILE_EXIST | FILE_TOO_LARGE;
            } else {
                file->flag |= FILE_EXIST | FILE_TOO_SMALL;
            }
            mc.broken = 1;
            mc.op_step++;
        } else {
            endOp(1);
            setError(mc.ret);
            break;
        }
    case 6:
        if (sceMcClose(mc.fd) != 0) {
            break;
        }
        mc.op_step++;
    case 7:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret == 0) {
            if (mc.broken == 0) {
                file->real_size = file->size;
                endOp(0);
                mc.error = 0;
            } else {
                endOp(2);
                mc.error = 4;
            }
        } else {
            endOp(1);
            setError(mc.ret);
        }
        break;
    }
    return mc.result;
}

static int opFormat(int port)
{
    u32* card = &mc.card[port];

    switch (mc.op_step) {
    case 0:
        if (!mcIsExistCard(port) || mcIsFormat(port)) {
            endOp(4);
            break;
        }
        mc.broken = 0;
        mc.op_step++;
    case 1:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        mc.op_step++;
    case 2:
        if (sceMcFormat(port, 0) != 0) {
            break;
        }
        mc.op_step++;
    case 3:
        if (sceMcSync(1, &mc.cmd, &mc.ret) == 0) {
            break;
        }
        if (mc.ret == 0) {
            *card |= CARD_FORMAT | CARD_FREE_SPACE;
            endOp(0);
        } else {
            endOp(1);
        }
        break;
    }
    return mc.result;
}
