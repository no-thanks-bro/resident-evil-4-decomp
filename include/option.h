#ifndef OPTION_H
#define OPTION_H

#include "types.h"
#include "sce_com.h"

struct _ID_FILE_HEADER;

class OptionScreen {
public:
    s8 screen;                       /* 0x00: 0 = the menu, 1 = one of its screens, 2 = the types of the controller */
    s8 menu;                         /* 0x01: the line of the menu */
    s8 line;                         /* 0x02: the line of the screen */
    s8 step;                         /* 0x03 */
    u32 type;                        /* 0x04: 1 = called by the title */
    u32 mes_attr;                    /* 0x08 */
    s8 reverse;                      /* 0x0C: the switches as they are on the screen, 1 = the left side */
    s8 vibration;                    /* 0x0D */
    s8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f[0x1];              /* 0x0F */
    s8 sound;                        /* 0x10: the line of the sound that is set */
    s8 mes_color;                    /* 0x11 */
    s8 key_type;                     /* 0x12 */
    s8 wide;                         /* 0x13: 1 = the television is a wide one */
    /* size 0x14 */

    void init(u32);
    int move();
    void quit();
};

class GameResult {
public:
    u32* data;                       /* 0x00 */
    u8 field_0x04[0x4];              /* 0x04 */
    u32 time;                        /* 0x08 */
    /* size 0xC */

    void init(u32*);
    int move();
    void quit();
    void omake_init(u32*, bool);
    int omake_move();
};

class ChapterEnd {
public:
    u32* data;                       /* 0x00 */
    s32 chapter;                     /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    /* size 0xC */

    void init(u32*, CHAPTER_NO);
    int move();
    void quit();
    void skip(u32);
};

class omakeGet {
public:
    u32 tex;                         /* 0x00 */
    _ID_FILE_HEADER* id;             /* 0x04 */
    u8 field_0x08[0x24];             /* 0x08 */
    u32* data;                       /* 0x2C */
    s8 step;                         /* 0x30 */
    s8 time;                         /* 0x31 */
    u8 field_0x32[0x2];              /* 0x32 */
    /* size 0x34 */

    void init();
    int move(u32);
    void quit();
};

extern OptionScreen OptScrn;

void setLangExt3(char*);
void setEasyExt3(char*);
int OptionOpenCheck();

#endif
