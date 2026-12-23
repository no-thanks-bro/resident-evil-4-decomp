#ifndef MERCENARIES_H
#define MERCENARIES_H

#include "types.h"
#include "vec.h"
#include "id_sys.h"

class cObj;
struct _ID_FILE_HEADER;
class IDSystem;

enum MERCE_TYPE { MERCE_TYPE_0 };

enum TIMER_STATE { TIMER_STATE_0 };

struct MercSysInitWork {
    Vec field_0x00;                  /* 0x00 */
    Vec field_0x10;                  /* 0x10 */
    s32 field_0x20;                  /* 0x20 ? */
    s32 field_0x24;                  /* 0x24 ? */
    s32 field_0x28;                  /* 0x28 ? */
    s32 field_0x2c;                  /* 0x2C ? */
    s32 field_0x30;                  /* 0x30 ? */
    s32 field_0x34;                  /* 0x34 ? */
    s32 field_0x38;                  /* 0x38 ? */
    s32 field_0x3c;                  /* 0x3C ? */
    s32 field_0x40;                  /* 0x40 ? */
    s32 field_0x44;                  /* 0x44 ? */
    s32 field_0x48;                  /* 0x48 ? */
    s32 field_0x4c;                  /* 0x4C ? */
    s32 field_0x50;                  /* 0x50 ? */
    s32 field_0x54;                  /* 0x54 ? */
    s32 field_0x58;                  /* 0x58 ? */
    s32 field_0x5c;                  /* 0x5C ? */
    s32 field_0x60;                  /* 0x60 ? */
    /* size 0x70 or more */
};

struct MercSysSaveWork {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    u8 field_0x08[3][0xc];           /* 0x08 ?: int first in each */
    u8 field_0x2c[0x4];              /* 0x2C */
    s32 field_0x30;                  /* 0x30 */
    /* size 0x34 or more */
};

struct MercSysWork {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 ? */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    s32 field_0x1c;                  /* 0x1C */
    s32 field_0x20;                  /* 0x20 ? */
    s32 field_0x24;                  /* 0x24 */
    s32 field_0x28;                  /* 0x28 */
    s32 field_0x2c;                  /* 0x2C */
    s32 field_0x30;                  /* 0x30 ? */
    u8 field_0x34[0x4];              /* 0x34 */
    s32 field_0x38;                  /* 0x38 ? */
    s32 field_0x3c;                  /* 0x3C ? */
    s32 field_0x40;                  /* 0x40 ? */
    s32 field_0x44;                  /* 0x44 ? */
    s32 field_0x48;                  /* 0x48 ? */
    s32 field_0x4c;                  /* 0x4C ? */
    s32 field_0x50;                  /* 0x50 ? */
    s32 field_0x54;                  /* 0x54 */
    s32 field_0x58;                  /* 0x58 ? */
    s32 field_0x5c;                  /* 0x5C ? */
    s32 field_0x60;                  /* 0x60 */
    s32 field_0x64;                  /* 0x64 */
    cObj* field_0x68;                /* 0x68 ? */
    u8 field_0x6c[0x4];              /* 0x6C */
    s32 field_0x70;                  /* 0x70 ? */
    u8 field_0x74[0x4];              /* 0x74 */
    s32 field_0x78;                  /* 0x78 ? */
    u8 field_0x7c[0x4];              /* 0x7C */
    s32 field_0x80;                  /* 0x80 ? */
    u8 field_0x84[0x10];             /* 0x84 */
    s32 field_0x94;                  /* 0x94 ? */
    s32 field_0x98;                  /* 0x98 ? */
    s32 field_0x9c;                  /* 0x9C ? */
    s32 field_0xa0;                  /* 0xA0 ? */
    s32 field_0xa4;                  /* 0xA4 ? */
    s32 field_0xa8;                  /* 0xA8 ? */
    s32 field_0xac;                  /* 0xAC ? */
    s32 field_0xb0;                  /* 0xB0 ? */
    u8 field_0xb4[0x4];              /* 0xB4 */
    u8 field_0xb8;                   /* 0xB8 ? */
    u8 field_0xb9;                   /* 0xB9 ? */
    u8 field_0xba[0x3];              /* 0xBA */
    u8 field_0xbd;                   /* 0xBD ? */
    u8 field_0xbe[0x6];              /* 0xBE */
    u8 field_0xc4;                   /* 0xC4 ? */
    u8 field_0xc5;                   /* 0xC5 ? */
    u8 field_0xc6;                   /* 0xC6 ? */
    u8 field_0xc7[0x5];              /* 0xC7 */
    s32 field_0xcc;                  /* 0xCC ? */
    /* size 0xD0 or more */
};

class MercID {
public:
    s32 field_0x00;                  /* 0x00 */
    _ID_FILE_HEADER* field_0x04;     /* 0x04 ? */
    _ID_FILE_HEADER* field_0x08;     /* 0x08 */
    _ID_FILE_HEADER* field_0x0c;     /* 0x0C */
    void* field_0x10;                /* 0x10 ? */
    IDSystem field_0x14;             /* 0x14 */
    /* size 0x68 or more */

    void init(u32);
    void set();
    void kill();
    void dispMissionStart();
    void dispTimeUp();
};

class MercResult {
public:
    s32 field_0x00;                  /* 0x00 ? */
    _ID_FILE_HEADER* field_0x04;     /* 0x04 ? */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C ? */
    s32 field_0x10;                  /* 0x10 ? */
    s32 field_0x14;                  /* 0x14 ? */
    _ID_FILE_HEADER* field_0x18;     /* 0x18 */
    _ID_FILE_HEADER* field_0x1c;     /* 0x1C */
    u8 field_0x20[0xc];              /* 0x20 */
    void* field_0x2c;                /* 0x2C ? */
    s8 field_0x30;                   /* 0x30 ? */
    u8 field_0x31;                   /* 0x31 */
    u8 field_0x32;                   /* 0x32 ? */
    u8 field_0x33;                   /* 0x33 ? */
    /* size 0x34 or more */

    int init(MercSysWork*);
    int move(MercSysWork*);
    void quit();
};

class AdaResult {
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

int MercSysInitStage();
int MercSysInitRoom(MercSysInitWork*);
int MercSysMoveStart(MercSysWork*);
int MercSysMoveScore(MercSysWork*);
int MercSysMoveMain(MercSysWork*);
int MercSysComboEnd(MercSysWork*);
int MercSysResultInit(MercSysWork*);
int MercSysResultMove(MercSysWork*);
void MercSysGetSaveWork(MercSysSaveWork*);
void MercSysSetSaveWork(MercSysSaveWork*);
int MercSysSetPoint(MERCE_TYPE, int);
int MercSysSetAddTime(int);
int MercSysSetBonusTime(int);
void IdSetTrans(IDSystem*, int, ID_CLASS, bool);
void IdSetAnmStart(IDSystem*, int, ID_CLASS, bool);
void IdSetColInit(IDSystem*, int, ID_CLASS);
void IdSetColLoop(IDSystem*, int, ID_CLASS, bool);
void IdSetColStart(IDSystem*, int, int, ID_CLASS);
void IdSetNum(IDSystem*, int, ID_CLASS, int, int, int, u32);
void IdSetTexNo(IDSystem*, int, ID_CLASS, int);
int IdIsAnimEnd(IDSystem*, int, ID_CLASS);

extern MercID mercId;

#endif
