#ifndef MES_H
#define MES_H

#include "types.h"

class MessageFont;
struct OSFontHeader;

class RomFont {
public:
    OSFontHeader* field_0x00;        /* 0x00 ? */
    /* size 0x4 */

    RomFont(OSFontHeader*);

    void setup(void*);
    void draw(int, int, int, int);
};

class MessageFont {
public:
    s32 field_0x00;                  /* 0x00 ? */
    void* field_0x04;                /* 0x04 ? */
    s32 field_0x08;                  /* 0x08 ? */
    u8 field_0x0c[0xc];              /* 0x0C */
    s8* field_0x18;                  /* 0x18 ? */
    u16 field_0x1c;                  /* 0x1C ? */
    u16 field_0x1e;                  /* 0x1E ? */
    u8 field_0x20;                   /* 0x20 ? */
    u8 field_0x21;                   /* 0x21 */
    u8 field_0x22[0x2];              /* 0x22 */
    /* size 0x24 or more */

    int getSize(short, s8&, s8&);
    void create(short, short, void*, s8*);
};

class MessageData {
public:
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C ? */
    s32 field_0x10;                  /* 0x10 ? */
    s32 field_0x14;                  /* 0x14 ? */
    s32 field_0x18;                  /* 0x18 */
    s32 field_0x1c;                  /* 0x1C ? */
    s32 field_0x20;                  /* 0x20 ? */
    s32 field_0x24;                  /* 0x24 ? */
    s32 field_0x28;                  /* 0x28 ? */
    /* size 0x2C or more */

    int getAddr(int, int);
    int getMesNum(int);
    int getSpaceWidth();
};

class Message {
public:
    u8 field_0x00[0x4];              /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    u8 field_0x08;                   /* 0x08 */
    u8 field_0x09;                   /* 0x09 ? */
    u8 field_0x0a;                   /* 0x0A ? */
    u8 field_0x0b;                   /* 0x0B ? */
    s32 field_0x0c;                  /* 0x0C */
    float field_0x10;                /* 0x10 */
    float field_0x14;                /* 0x14 ? */
    u8 field_0x18;                   /* 0x18 ? */
    s8 field_0x19;                   /* 0x19 */
    u16 field_0x1a;                  /* 0x1A */
    u16 field_0x1c;                  /* 0x1C */
    u16 field_0x1e;                  /* 0x1E */
    MessageFont* field_0x20;         /* 0x20 */
    u16 field_0x24;                  /* 0x24 */
    u16 field_0x26;                  /* 0x26 */
    u16 field_0x28;                  /* 0x28 */
    u8 field_0x2a[0x1e];             /* 0x2A */
    u16 field_0x48;                  /* 0x48 */
    u16 field_0x4a[16];              /* 0x4A ? */
    s16 field_0x6a;                  /* 0x6A ? */
    u8 field_0x6c[0x2];              /* 0x6C */
    s16 field_0x6e;                  /* 0x6E ? */
    s8 field_0x70;                   /* 0x70 */
    u8 field_0x71;                   /* 0x71 ? */
    u8 field_0x72;                   /* 0x72 */
    u8 field_0x73[0x1];              /* 0x73 */
    u16 field_0x74;                  /* 0x74 */
    s8 field_0x76;                   /* 0x76 */
    u8 field_0x77[0x1];              /* 0x77 */
    u16 field_0x78;                  /* 0x78 */
    u8 field_0x7a[0x2];              /* 0x7A */
    s32 field_0x7c;                  /* 0x7C */
    s32 field_0x80;                  /* 0x80 */
    u16 field_0x84;                  /* 0x84 ? */
    u16 field_0x86;                  /* 0x86 */
    s16 field_0x88;                  /* 0x88 ? */
    s16 field_0x8a;                  /* 0x8A */
    u8 field_0x8c[0x2];              /* 0x8C */
    s16 field_0x8e;                  /* 0x8E ? */
    u16 field_0x90;                  /* 0x90 */
    u8 field_0x92[0x4];              /* 0x92 */
    u8 field_0x96;                   /* 0x96 */
    u8 field_0x97;                   /* 0x97 ? */
    void* field_0x98;                /* 0x98 */
    s32 field_0x9c;                  /* 0x9C */
    MessageFont* field_0xa0;         /* 0xA0 */
    s32 field_0xa4[2];               /* 0xA4 */
    s32 field_0xac[2];               /* 0xAC */
    s32 field_0xb4[2];               /* 0xB4 */
    s32 field_0xbc[3];               /* 0xBC */
    s32 field_0xc8;                  /* 0xC8 */
    void* field_0xcc;                /* 0xCC */
    void* field_0xd0[8];             /* 0xD0 */
    u8 field_0xf0;                   /* 0xF0 ? */
    s8 field_0xf1;                   /* 0xF1 */
    u8 field_0xf2;                   /* 0xF2 ? */
    u8 field_0xf3;                   /* 0xF3 */
    s8 field_0xf4;                   /* 0xF4 */
    s8 field_0xf5;                   /* 0xF5 ? */
    u8 field_0xf6[0x2];              /* 0xF6 */
    /* 0xF8: virtual table */
    /* size 0xFC or more */

    virtual ~Message();    // inline

    void init(u32, int, int, u32, u8, MessageFont*);
    void move();
    void WidthCk();
    void QueSet(u16, MessageFont*);
    void setNumber(u32, u16, u32);
    void putSelCursol();
    void putNextCursol(bool);
    void trans();
    int CommandExec();
    int CommandArg();
    void WaitEnd();
    int code00();
    int code01();
    int code02();
    int code03();
    int code04();
    int code05();
    int code06();
    int code07();
    int code08();
    int code09();
    int code0a();
    int code0b();
    int code0c();
    int code0d();
    int code0e();
    int code0f();
    int code10();
    int code11();
    int code12();
};

class MessageControl {
public:
    s32 field_0x00;                  /* 0x00 ? */
    Message field_0x04;              /* 0x04 */
    Message field_0x100;             /* 0x100 */
    u8 field_0x1fc[0x19];            /* 0x1FC */
    s8 field_0x215;                  /* 0x215 ? */
    u8 field_0x216[0x5c];            /* 0x216 */
    u16 field_0x272;                 /* 0x272 ? */
    u16 field_0x274;                 /* 0x274 ? */
    u8 field_0x276[0x1f4];           /* 0x276 */
    u16 field_0x46a;                 /* 0x46A ? */
    u16 field_0x46c;                 /* 0x46C ? */
    u8 field_0x46e[0x782];           /* 0x46E */
    u16 field_0xbf0;                 /* 0xBF0 ? */
    u16 field_0xbf2;                 /* 0xBF2 ? */
    u8 field_0xbf4[0x2d4];           /* 0xBF4 */
    Message field_0xec8;             /* 0xEC8 */
    u8* field_0xfc4;                 /* 0xFC4 ? */
    s32 field_0xfc8;                 /* 0xFC8 ? */
    s32 field_0xfcc;                 /* 0xFCC ? */
    u8 field_0xfd0[0x4];             /* 0xFD0 */
    s32 field_0xfd4;                 /* 0xFD4 */
    u8 field_0xfd8[0x40];            /* 0xFD8 */
    s32 field_0x1018;                /* 0x1018 ? */
    /* 0x101C: virtual table */
    /* size 0x1020 or more */

    enum LAYOUT_TYPE { LAYOUT_TYPE_0 };
    enum STATE_FLAG { STATE_FLAG_0 };

    virtual ~MessageControl();    // inline

    void setLayout(int, LAYOUT_TYPE);
    void setLanguage(u8);
    void setupFont(short, short, u8*, u8);
    int loadFont(short, short, int, u8);
    void init();
    void gameInit();
    void roomInit();
    void loadCommonFont();
    void loadSystemFont();
    void stageInit();
    void loadStageFont();
    void loadEventFont(int);
    void setState(STATE_FLAG);
    void unsetState(STATE_FLAG);
    int checkState(STATE_FLAG);
    void Move();
    void Move1();
    void Move2();
    void Trans();
    void setFontSize(int, short, short);
    void MesSet(u32, int, int, u32, int, u8, int);
    void Delete(int);
    void WaitEnd(int);
};

#endif
