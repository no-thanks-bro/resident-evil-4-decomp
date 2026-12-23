#ifndef CARD_H
#define CARD_H

#include "types.h"
#include "id_sys.h"
#include "cdataswap.h"
#include "game.h"
#include "global_data.h"
#include "item.h"
#include "main_mem.h"
#include "merchant.h"
#include "ps2card.h"
#include "roomdata.h"
#include "sscrn.h"

struct _ID_FILE_HEADER;
class cCard;

enum { SAVE_FILE_NUM = 20, SAVE_VERSION = 0x100 };

/* SAVE_INFO::type */
enum {
    SAVE_NORMAL = 1,
    SAVE_CHAPTER = 2, /* at the end of a chapter */
    SAVE_CLEAR = 3    /* at the end of the game */
};

/* The start of a saved game: what the list shows of it */
struct SAVE_INFO {
    u32 crc;                         /* 0x00: of the rest */
    u32 version;                     /* 0x04 */
    u32 type;                        /* 0x08 */
    u8 field_0x0c[0x8];              /* 0x0C */
    u32 game_time;                   /* 0x14: in seconds */
    u8 room;                         /* 0x18 */
    u8 stage;                        /* 0x19 */
    u16 save_cnt;                    /* 0x1A */
    u16 field_0x1c;                  /* 0x1C */
    u8 level;                        /* 0x1E: the difficulty */
    u8 chapter;                      /* 0x1F */
} __attribute__((aligned(16)));

/* A saved game */
struct SAVE_DATA {
    u32 crc_info;                    /* 0x0000: of the next 0x1C bytes */
    u32 version;                     /* 0x0004 */
    s32 type;                        /* 0x0008 */
    u8 field_0x0c[0x4];              /* 0x000C */
    SAVE_GLOBAL global;              /* 0x0010 */
    _ITEM_SAVE_DATA item;            /* 0x3520 */
    ROOM_SAVE_HEAD room_head;        /* 0x4724 */
    ROOM_SAVE room[108];             /* 0x4734 */
    SSCRN_SAVE_DATA sscrn;           /* 0xA254 */
    MERCHANT_DATA merchant;          /* 0xA258 */
    u32 crc;                         /* 0xA55C */
    /* size 0xA560 */
};

/* What is kept for all saved games, as it is on the card */
struct SYSTEM_SAVE_DATA {
    SYSTEM_SAVE save;                /* 0x00 */
    u32 crc;                         /* 0x38 */
    /* size 0x3C */
};

struct CARD_SLOT_INFO {
    s32 chan;                        /* 0x00: 2 = no card */
    u32 flag;                        /* 0x04 */
    s32 mem_size;                    /* 0x08 */
    s32 sector_size;                 /* 0x0C */
    s32 free;                        /* 0x10: clusters */
    s32 file[SAVE_FILE_NUM];         /* 0x14: 1 = is there, 2 = broken, 4 = of another version */
    CARDFileInfo info;               /* 0x64: the open file */
    CARDStat stat;                   /* 0x78 */
    u8 field_0xb4[0x30];             /* 0xB4 */
    /* size 0xE4 */
};

/* A piece of music that goes on behind the screen */
struct CARD_BGM {
    u32 id;                          /* 0x00: 0xFFFFFFFF = none */
    s8 vol;                          /* 0x04 */
};

class cCard {
public:
    u32 use_size;                    /* 0x00: the memory it needs */
    u8 step;                         /* 0x04: the line of the table of functions */
    u8 step2;                        /* 0x05: the steps below it */
    u8 step3;                        /* 0x06 */
    u8 step4;                        /* 0x07 */
    u32 stop_flag;                   /* 0x08: what stood in GLOBAL_WORK before */
    u32 disp_flag;                   /* 0x0C */
    s32 flag;                        /* 0x10: 1 = saved, 2 = the list comes in */
    s32 mode;                        /* 0x14: access_mode */
    s32 kind;                        /* 0x18: 0 = a saved game, 1 = the system data */
    u8 slot_no;                      /* 0x1C */
    s8 file_no;                      /* 0x1D */
    u8 file_num;                     /* 0x1E */
    u8 retry;                        /* 0x1F */
    s32 error;                       /* 0x20 */
    CARD_SLOT_INFO slot[3];          /* 0x24 */
    SAVE_DATA* save_data;            /* 0x2D0 */
    u32 save_size;                   /* 0x2D4 */
    SAVE_INFO* info_buf;             /* 0x2D8 */
    SAVE_INFO* info[SAVE_FILE_NUM];  /* 0x2DC */
    SYSTEM_SAVE_DATA* sys_save;      /* 0x32C */
    u32 sys_size;                    /* 0x330 */
    u32* mes_data;                   /* 0x334 */
    u32* data;                       /* 0x338: the file of the screen */
    s32 wait;                        /* 0x33C: frames that a text stays */
    s32 snd_wait;                    /* 0x340 */
    s32 result;                      /* 0x344: of the last card function */
    CARD_BGM bgm[4];                 /* 0x348 */
    u32 snd_id;                      /* 0x368 */
    s32 field_0x36c;                 /* 0x36C */
    s32 end;                         /* 0x370 */
    s32 active;                      /* 0x374 */
    u8 field_0x378[0x4];             /* 0x378 */
    char file_name[0x40];            /* 0x37C */
    cDataSwap swap;                  /* 0x3BC */
    s32 screen_w;                    /* 0x3D4: before */
    s32 mes_no;                      /* 0x3D8: of the error */
    u32 sys_flag;                    /* 0x3DC: SYSTEM_SAVE::field_0x04 on the card */
    u8 field_0x3e0[0x4];             /* 0x3E0 */
    /* size 0x3E4 */

    enum access_mode { ACCESS_LOAD, ACCESS_SAVE, ACCESS_FIRST_CHECK };

    cCard();

    ~cCard();

    void* operator new(u32 size) { return mem_calloc(size, NULL, 0, true, 13, 16); }
    void operator delete(void* p) { Mem_free(p); }

    void setStep(u8 no)
    {
        step = no;
        step2 = 0;
        step3 = 0;
        step4 = 0;
    }
    s8 getStep() { return step; }
    s8 getSlotNo() { return slot_no; }
    SAVE_INFO* getInfo(s8 no) { return info[no]; }
    void flagOff(int no) { flag &= ~no; }
    CARD_SLOT_INFO* getSlot(int no) { return &slot[no]; }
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

/* The list of the saved games */
class CardID {
public:
    u8 field_0x00[0x4];              /* 0x00 */
    u32 tex_data;                    /* 0x04 */
    _ID_FILE_HEADER* save_id;        /* 0x08: the frame when saving */
    _ID_FILE_HEADER* line_id;        /* 0x0C: a line of the list */
    _ID_FILE_HEADER* list_id;        /* 0x10 */
    _ID_FILE_HEADER* load_id;        /* 0x14: the frame when loading */
    _ID_FILE_HEADER* window_id;      /* 0x18 */
    _ID_FILE_HEADER* ada_line_id;    /* 0x1C */
    u32 action;                      /* 0x20 */
    IDSystem ids;                    /* 0x24 */
    s32 mode;                        /* 0x78 */
    s8 state;                        /* 0x7C */
    s8 step;                         /* 0x7D */
    u8 field_0x7e;                   /* 0x7E */
    u8 field_0x7f;                   /* 0x7F */
    /* size 0x80 */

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
