#ifndef OPTION_H
#define OPTION_H

#include "types.h"
#include "sce_com.h"

struct _ID_FILE_HEADER;

class OptionScreen {
public:
    s8 field_0x00;                   /* 0x00 */
    s8 field_0x01;                   /* 0x01 ? */
    s8 field_0x02;                   /* 0x02 ? */
    s8 field_0x03;                   /* 0x03 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    s8 field_0x0c;                   /* 0x0C */
    s8 field_0x0d;                   /* 0x0D */
    s8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f[0x1];              /* 0x0F */
    u8 field_0x10;                   /* 0x10 ? */
    s8 field_0x11;                   /* 0x11 */
    s8 field_0x12;                   /* 0x12 */
    s8 field_0x13;                   /* 0x13 */
    /* size 0x14 or more */

    void init(u32);
    int move();
    void quit();
};

class GameResult {
public:
    u32* field_0x00;                 /* 0x00 */
    u8 field_0x04;                   /* 0x04 ? */
    u8 field_0x05;                   /* 0x05 ? */
    u8 field_0x06;                   /* 0x06 ? */
    u8 field_0x07;                   /* 0x07 ? */
    s32 field_0x08;                  /* 0x08 */
    /* size 0xC or more */

    void init(u32*);
    int move();
    void quit();
    void omake_init(u32*, bool);
    int omake_move();
};

class ChapterEnd {
public:
    u32* field_0x00;                 /* 0x00 ? */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    /* size 0xC */

    void init(u32*, CHAPTER_NO);
    int move();
    void quit();
    void skip(u32);
};

class omakeGet {
public:
    s32 field_0x00;                  /* 0x00 ? */
    _ID_FILE_HEADER* field_0x04;     /* 0x04 */
    u8 field_0x08[0x24];             /* 0x08 */
    void* field_0x2c;                /* 0x2C ? */
    s8 field_0x30;                   /* 0x30 ? */
    u8 field_0x31;                   /* 0x31 */
    u8 field_0x32;                   /* 0x32 ? */
    u8 field_0x33;                   /* 0x33 ? */
    /* size 0x34 or more */

    void init();
    int move(u32);
    void quit();
};

extern OptionScreen OptScrn;

void setLangExt3(char*);
void setEasyExt3(char*);
int OptionOpenCheck();

#endif
