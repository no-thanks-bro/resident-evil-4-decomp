#ifndef COCKPIT_H
#define COCKPIT_H

#include "types.h"
#include "id_sys.h"
#include "mercenaries.h"

struct cEm4e;

struct COUNT_DOWN_SAVE {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    u8 field_0x0c;                   /* 0x0C */
    u8 field_0x0d[0x1];              /* 0x0D */
    s16 field_0x0e;                  /* 0x0E */
    s32 field_0x10;                  /* 0x10 */
    /* size 0x14 or more */
};

class CountDown {
public:
    s32 field_0x00;                  /* 0x00 */
    s8 field_0x04;                   /* 0x04 */
    s8 field_0x05;                   /* 0x05 */
    s8 field_0x06;                   /* 0x06 */
    u8 field_0x07[0x1];              /* 0x07 */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    /* size 0x14 or more */

    int checkState(TIMER_STATE);    // inline
    void roomInit();
    void move();
    void disp(bool);
    void frameIn();
    void frameOut();
    void initTime(int, int, int);
    void initTimeFrame(int);
    void warnTime(int, int, int);
    void getTime(int&, int&, int&);
    int getFrame();
    void save(COUNT_DOWN_SAVE*);
    void load(COUNT_DOWN_SAVE*);
};

class BulletInfo {
public:
    u8 field_0x00[0x10];             /* 0x00 */
    s32 field_0x10;                  /* 0x10 */
    /* size 0x14 or more */

    void roomInit();
    void move();
};

class ActionButton {
public:
    u8 field_0x00;                   /* 0x00 */
    u8 field_0x01;                   /* 0x01 */
    u8 field_0x02[0x1];              /* 0x02 */
    u8 field_0x03;                   /* 0x03 */
    /* size 0x4 or more */

    enum DISP_FLAG { DISP_FLAG_0 };

    void roomInit();
    void move();
};

class LifeMeter {
public:
    s32 field_0x00;                  /* 0x00 ? */
    float field_0x04;                /* 0x04 */
    s8 field_0x08;                   /* 0x08 ? */
    u8 field_0x09[0x3];              /* 0x09 */
    float field_0x0c;                /* 0x0C ? */
    float field_0x10;                /* 0x10 ? */
    float field_0x14;                /* 0x14 ? */
    u8 field_0x18[0x4];              /* 0x18 */
    float field_0x1c;                /* 0x1C ? */
    float field_0x20;                /* 0x20 ? */
    float field_0x24;                /* 0x24 ? */
    u8 field_0x28[0x4];              /* 0x28 */
    float field_0x2c;                /* 0x2C */
    s8 field_0x30;                   /* 0x30 ? */
    u8 field_0x31[0x3];              /* 0x31 */
    float field_0x34;                /* 0x34 ? */
    float field_0x38;                /* 0x38 ? */
    float field_0x3c;                /* 0x3C ? */
    u8 field_0x40[0x4];              /* 0x40 */
    float field_0x44;                /* 0x44 ? */
    float field_0x48;                /* 0x48 ? */
    float field_0x4c;                /* 0x4C ? */
    u8 field_0x50[0x4];              /* 0x50 */
    u8 field_0x54;                   /* 0x54 */
    u8 field_0x55;                   /* 0x55 ? */
    u8 field_0x56;                   /* 0x56 ? */
    u8 field_0x57;                   /* 0x57 ? */
    u8 field_0x58;                   /* 0x58 */
    u8 field_0x59;                   /* 0x59 ? */
    u8 field_0x5a;                   /* 0x5A ? */
    u8 field_0x5b;                   /* 0x5B ? */
    u8 field_0x5c;                   /* 0x5C */
    u8 field_0x5d;                   /* 0x5D ? */
    u8 field_0x5e;                   /* 0x5E ? */
    u8 field_0x5f;                   /* 0x5F ? */
    u8 field_0x60;                   /* 0x60 */
    u8 field_0x61;                   /* 0x61 ? */
    u8 field_0x62;                   /* 0x62 ? */
    u8 field_0x63;                   /* 0x63 ? */
    u8 field_0x64;                   /* 0x64 */
    u8 field_0x65;                   /* 0x65 ? */
    u8 field_0x66;                   /* 0x66 ? */
    u8 field_0x67;                   /* 0x67 ? */
    u8 field_0x68;                   /* 0x68 */
    u8 field_0x69;                   /* 0x69 ? */
    u8 field_0x6a;                   /* 0x6A ? */
    u8 field_0x6b;                   /* 0x6B ? */
    /* size 0x6C or more */

    void roomInit();
    void move();
    void fix(u32);
    void disp(bool);
    void frameOut();
    void frameIn();
};

class Cockpit {
public:
    LifeMeter life_meter;            /* 0x00 */
    BulletInfo field_0x6c;           /* 0x6C */
    u8 field_0x80[0x20];             /* 0x80 */
    CountDown field_0xa0;            /* 0xA0 */
    COUNT_DOWN_SAVE field_0xb4;      /* 0xB4 */
    ActionButton field_0xc8;         /* 0xC8 */
    /* size 0xCC or more */

    void gameInit();
    void roomInit();
    void move();
    void msgWindow(bool);
    void lifeMeterDisp(bool);
    void saveCountDown() { field_0xa0.save(&field_0xb4); }
    void loadCountDown() { field_0xa0.load(&field_0xb4); }
    void stopCountDown()
    {
        field_0xa0.field_0x00 &= ~1;
        field_0xa0.frameOut();
    }
};

extern Cockpit Cckpt;

#endif
