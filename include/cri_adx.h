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

extern "C" {
void ADXPS2_SetupMemFs(void* param);
void ADXPS2_SetupDvdFs(ADXPS2_SPRM_DVD* param);
int ADXPS2_LoadFcacheDvd(ADXPS2_FCACHE* cache);
void ADXM_SetupThrd(void* param);
void ADXT_Init();
}

#endif
