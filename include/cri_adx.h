/* Files and streams (CRI's ADX library for the PS2). */
#ifndef CRI_ADX_H
#define CRI_ADX_H

#include "types.h"

/* The file system on the disc */
struct ADXPS2_SPRM_DVD {
    const char* rtdir;
    int field_0x04;
    int field_0x08;
    int field_0x0c;
    int field_0x10;
};

/* The cache of the list of files */
struct ADXPS2_FCACHE {
    const char* fname;
    int maxfile; /* 0x4 */
    void* work;  /* 0x8 */
    int size;    /* 0xC */
};

/* An open file */
typedef void* ADXF;

/* What ADXF_GetStat() and ADXF_GetPtStat() return */
enum {
    ADXF_STAT_STOP = 1,
    ADXF_STAT_READING = 2,
    ADXF_STAT_READEND = 3,
    ADXF_STAT_ERROR = 4
};

/* What ADXF_Seek() counts from */
enum {
    ADXF_SEEK_SET = 0,
    ADXF_SEEK_CUR = 1,
    ADXF_SEEK_END = 2
};

#define ADXF_SECTOR_SIZE 2048

/* The memory for the information about an AFS file with that many files in it */
#define ADXF_CALC_PTINFO_SIZE(num) (((num) + 0x8E) / 2 * 4)

extern "C" {
void ADXPS2_SetupMemFs(void* param);
void ADXPS2_SetupDvdFs(ADXPS2_SPRM_DVD* param);
int ADXPS2_LoadFcacheDvd(ADXPS2_FCACHE* cache);
void ADXM_SetupThrd(void* param);
void ADXM_SetCbErr(void (*func)(void* obj, const char* message), void* obj);
void ADXM_ExecMain();
void ADXM_ExecVint(int);
void ADXT_Init();
int ADXF_LoadPartitionNw(int partition, const char* name, void* dir, void* info);
int ADXF_GetPtStat(int partition);
ADXF ADXF_OpenAfs(int partition, int file);
void ADXF_Close(ADXF adxf);
int ADXF_ReadNw(ADXF adxf, int sectors, void* buf);
int ADXF_StopNw(ADXF adxf);
int ADXF_Seek(ADXF adxf, int sector, int type);
int ADXF_GetStat(ADXF adxf);
int ADXF_GetFsizeSct(ADXF adxf);
void ADXT_SetOutputMono(int sw);
}

/* A player of streams that fades */
typedef void* ADXCS;

struct ADXCS_CPRM {
    int field_0x00;
    int max_nch;    /* 0x04 */
    int sfreq;      /* 0x08 */
    int field_0x0c;
    int field_0x10;
    u8 field_0x14;
    int field_0x18;
    int field_0x1c;
    int field_0x20;
    int field_0x24;
};

/* What ADXCS_GetStat() returns */
enum {
    ADXCS_STAT_STOP,
    ADXCS_STAT_PREP,
    ADXCS_STAT_PLAYING,
    ADXCS_STAT_PLAYEND,
    ADXCS_STAT_ERROR
};

extern "C" {
void ADXCS_Init();
int ADXCS_CalcWorkCprm(ADXCS_CPRM* prm);
ADXCS ADXCS_Create(ADXCS_CPRM* prm, void* work, int size);
void ADXCS_StartAfs(ADXCS adxcs, int partition, int file);
void ADXCS_Stop(ADXCS adxcs);
int ADXCS_GetStat(ADXCS adxcs);
void ADXCS_Pause(ADXCS adxcs, int sw);
void ADXCS_SetOutVol(ADXCS adxcs, int vol);
void ADXCS_SetFadeInTime(ADXCS adxcs, int time);
void ADXCS_SetFadeOutTime(ADXCS adxcs, int time);
void ADXCS_SetVolChangeTime(ADXCS adxcs, int time);
int ADXCS_GetFadeStat(ADXCS adxcs);
void ADXCS_CancelFading(ADXCS adxcs);
}

#endif
