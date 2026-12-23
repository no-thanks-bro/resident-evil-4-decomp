/* The memory card (Sony's libmc). */
#ifndef LIBMC_H
#define LIBMC_H

#include "types.h"

/* The file icon.sys: how the console shows a folder */
struct sceMcIconSys {
    char Head[4];
    u16 Reserv1;
    u16 OffsLF;            /* 0x6, where the second line of the title begins */
    u32 Reserv2;
    u32 TransRate;         /* 0xC */
    int BgColor[4][4];     /* 0x10 */
    float LightDir[3][4];  /* 0x50 */
    float LightColor[3][4]; /* 0x80 */
    float Ambient[4];      /* 0xB0 */
    char TitleName[68];    /* 0xC0 */
    char FnameView[64];    /* 0x104 */
    char FnameCopy[64];    /* 0x144 */
    char FnameDel[64];     /* 0x184 */
    u8 Reserve3[512];
};

/* A date of the memory card */
struct sceMcStDateTime {
    u8 Resv2;
    u8 Sec;
    u8 Min;
    u8 Hour;
    u8 Day;
    u8 Month;
    u16 Year;
};

/* An entry of a directory */
struct sceMcTblGetDir {
    sceMcStDateTime _Create;
    sceMcStDateTime _Modify; /* 0x8 */
    u32 FileSizeByte;        /* 0x10 */
    u16 AttrFile;            /* 0x14 */
    u16 Reserve1;
    u32 Reserve2;
    u32 PdaAplNo;
    u8 EntryName[32];        /* 0x20 */
} __attribute__((aligned(64)));

/* What the functions report through sceMcSync */
#define sceMcResSucceed 0
#define sceMcResChangedCard -1
#define sceMcResNoFormat -2
#define sceMcResFullDevice -3
#define sceMcResNoEntry -4
#define sceMcResDeniedPermit -5
#define sceMcResNotEmpty -6
#define sceMcResUpLimitHandle -7
#define sceMcResFailReplace -8

#define sceMcTypePS2 2

/* How a file is opened */
#define SCE_RDONLY 0x0001
#define SCE_WRONLY 0x0002
#define SCE_CREAT 0x0200

extern "C" {
int sceMcInit();
int sceMcSync(int mode, int* cmd, int* result);
int sceMcGetInfo(int port, int slot, int* type, int* free, int* format);
int sceMcGetDir(int port, int slot, const char* name, u32 mode, int maxent, sceMcTblGetDir* table);
int sceMcOpen(int port, int slot, const char* name, int mode);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int mode);
int sceMcReadFast(int fd, void* buf, int size);
int sceMcWriteFast(int fd, void* buf, int size);
int sceMcMkdir(int port, int slot, const char* name);
int sceMcDelete(int port, int slot, const char* name);
int sceMcFormat(int port, int slot);
}

#endif
