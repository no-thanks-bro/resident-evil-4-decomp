#ifndef CARD_H
#define CARD_H

#include "types.h"
#include "id_sys.h"
#include "cdataswap.h"

struct _ID_FILE_HEADER;
class cCard;

struct CARD_SLOT_INFO {
    s32 field_0x00;                  /* 0x00 */
    u8 field_0x04;                   /* 0x04 ? */
    u8 field_0x05;                   /* 0x05 */
    u8 field_0x06;                   /* 0x06 ? */
    u8 field_0x07;                   /* 0x07 ? */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    s32 field_0x18;                  /* 0x18 ? */
    u8 field_0x1c;                   /* 0x1C ? */
    s8 field_0x1d;                   /* 0x1D ? */
    u8 field_0x1e;                   /* 0x1E */
    u8 field_0x1f;                   /* 0x1F */
    s32 field_0x20;                  /* 0x20 */
    s32 field_0x24;                  /* 0x24 ? */
    s32 field_0x28;                  /* 0x28 */
    u8 field_0x2c[0xc];              /* 0x2C */
    s32 field_0x38[12];              /* 0x38 */
    s32 field_0x68;                  /* 0x68 ? */
    u8 field_0x6c[0x20];             /* 0x6C */
    s32 field_0x8c;                  /* 0x8C */
    u8 field_0x90[0x8];              /* 0x90 */
    u16 field_0x98;                  /* 0x98 ? */
    u8 field_0x9a[0x16];             /* 0x9A */
    s32 field_0xb0;                  /* 0xB0 ? */
    /* size 0xB4 or more */
};

class cCard {
public:
    CARD_SLOT_INFO field_0x00;       /* 0x00 */
    u8 field_0xb4[0x20];             /* 0xB4 */
    s32 field_0xd4;                  /* 0xD4 ? */
    u8 field_0xd8[0x30];             /* 0xD8 */
    s32 field_0x108;                 /* 0x108 ? */
    u8 field_0x10c[0xe0];            /* 0x10C */
    s32 field_0x1ec;                 /* 0x1EC ? */
    u8 field_0x1f0[0x10];            /* 0x1F0 */
    s32 field_0x200;                 /* 0x200 ? */
    u8 field_0x204[0xcc];            /* 0x204 */
    void* field_0x2d0;               /* 0x2D0 */
    s32 field_0x2d4;                 /* 0x2D4 */
    s32 field_0x2d8;                 /* 0x2D8 */
    void* field_0x2dc[20];           /* 0x2DC */
    void* field_0x32c;               /* 0x32C */
    s32 field_0x330;                 /* 0x330 */
    void* field_0x334;               /* 0x334 */
    s32 field_0x338;                 /* 0x338 */
    s32 field_0x33c;                 /* 0x33C */
    s32 field_0x340;                 /* 0x340 ? */
    s32 field_0x344;                 /* 0x344 */
    s32 field_0x348;                 /* 0x348 */
    u8 field_0x34c[3][0x8];          /* 0x34C ?: s8 first in each */
    u8 field_0x364[0x4];             /* 0x364 */
    s32 field_0x368;                 /* 0x368 */
    s32 field_0x36c;                 /* 0x36C ? */
    s32 field_0x370;                 /* 0x370 */
    s32 field_0x374;                 /* 0x374 */
    u8 field_0x378[0x44];            /* 0x378 */
    cDataSwap field_0x3bc;           /* 0x3BC */
    u8 field_0x3cc[0x8];             /* 0x3CC */
    s32 field_0x3d4;                 /* 0x3D4 ? */
    s32 field_0x3d8;                 /* 0x3D8 ? */
    s32 field_0x3dc;                 /* 0x3DC */
    /* size 0x3E0 or more */

    enum access_mode { access_mode_0 };

    cCard();

    ~cCard();
    void slotSelect();
    void inSlotCheck();
    void dataSelect();
    void loadMain();
    void makeSaveData();
    void makeSystemSaveData();
    void saveMain();
    void exit();
    void workDestroy();
    void errorDisp();
    void errorSet(int, u8);
    int initialize(access_mode);
    int initSub();
    int workAlloc();
    int getUseMemSize();
    void makeCardStatus(CARD_SLOT_INFO&);
    void firstCheck00();
    void firstCheck10();
    void firstCheck20();
    void firstCheck30();
    void MainLoop(access_mode);
    int existCheck(int, CARD_SLOT_INFO&);
    int mount(u8&, CARD_SLOT_INFO&);
    int unmount(int);
    int verifyCheck(u8&, CARD_SLOT_INFO&);
    int freeCheck(u8&, CARD_SLOT_INFO&);
    int fileOpen(CARD_SLOT_INFO&);
    int fileClose(CARD_SLOT_INFO&);
    int saveFileCheck(u8&, CARD_SLOT_INFO&);
    int systemFileCheck(u8&, CARD_SLOT_INFO&);
    int fileRead(u8&, void*, u32, u32, CARD_SLOT_INFO&);
    int fileWrite(u8&, void*, u32, CARD_SLOT_INFO&);
    int sysfileRead(u8&, u8&, bool);
    void createSysfile();
    void screenTrans();
    void cardMesSet(u32, u32, u32);
    void setMsgWindow(u32, bool);
    int cmpSaveTime(int, int);
};

class CardID {
public:
    u8 field_0x00[0x4];              /* 0x00 */
    s32 field_0x04;                  /* 0x04 ? */
    _ID_FILE_HEADER* field_0x08;     /* 0x08 ? */
    _ID_FILE_HEADER* field_0x0c;     /* 0x0C ? */
    _ID_FILE_HEADER* field_0x10;     /* 0x10 ? */
    _ID_FILE_HEADER* field_0x14;     /* 0x14 ? */
    _ID_FILE_HEADER* field_0x18;     /* 0x18 ? */
    _ID_FILE_HEADER* field_0x1c;     /* 0x1C ? */
    s32 field_0x20;                  /* 0x20 */
    IDSystem field_0x24;             /* 0x24 */
    s32 field_0x78;                  /* 0x78 */
    s8 field_0x7c;                   /* 0x7C */
    s8 field_0x7d;                   /* 0x7D ? */
    u8 field_0x7e;                   /* 0x7E ? */
    u8 field_0x7f;                   /* 0x7F ? */
    /* size 0x80 or more */

    void updateSaveInfo(cCard*);
    void init(int, u32*, cCard*);
    void move(cCard*);
    void wait(cCard*);
    void start(cCard*);
    void normal(cCard*);
    void up_down(cCard*);
    void save(cCard*);
    void quit();
    void setAction(u32);
};

void CardInit();
int CardCheckDone();
void CardMainTask(cCard::access_mode);
int CardLoad();
void CardSave(u32, u32);
void CardSysSave();
void CardFirstCheck();
void CardReset();
void CRCInit();
int CRCCalc(u8*, u32);
int CRCVerify(u8*, u32, u32);

#endif
