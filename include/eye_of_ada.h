#ifndef EYE_OF_ADA_H
#define EYE_OF_ADA_H

#include "types.h"
#include "sce_com.h"

struct _ID_FILE_HEADER;

class IDAdaMissionEnd {
public:
    u32* field_0x00;                 /* 0x00 ? */
    /* size 0x4 or more */

    void init(u32*);
    int move();
    void quit();
    void skip(u32);
};

class IDAdaResult {
public:
    u32* field_0x00;                 /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    /* size 0x8 or more */

    void init(u32*);
    int move();
    void quit();
    void omake_init(u32*, bool);
    int omake_move();
};

class AdasReport {
public:
    void* field_0x00;                /* 0x00 */
    s32 field_0x04;                  /* 0x04 ? */
    s8 field_0x08;                   /* 0x08 */
    s8 field_0x09;                   /* 0x09 ? */
    u8 field_0x0a;                   /* 0x0A ? */
    u8 field_0x0b;                   /* 0x0B ? */
    _ID_FILE_HEADER* field_0x0c;     /* 0x0C */
    _ID_FILE_HEADER* field_0x10;     /* 0x10 */
    _ID_FILE_HEADER* field_0x14;     /* 0x14 */
    _ID_FILE_HEADER* field_0x18;     /* 0x18 */
    s32 field_0x1c;                  /* 0x1C */
    s32 field_0x20;                  /* 0x20 */
    s8 field_0x24;                   /* 0x24 ? */
    u8 field_0x25[0x3];              /* 0x25 */
    s32 field_0x28;                  /* 0x28 */
    s32 field_0x2c;                  /* 0x2C */
    s32 field_0x30;                  /* 0x30 */
    /* size 0x34 or more */

    void read();
    void room_init(u32);
    void init();
    int move();
    void quit();
    void dump();
    void setReportNo(int);
};

class AdaMissionStart {
public:
    void* field_0x00;                /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    /* size 0x10 or more */

    void read();
    void dump();
    void init(CHAPTER_NO);
    int move();
    void quit();
};

#endif
