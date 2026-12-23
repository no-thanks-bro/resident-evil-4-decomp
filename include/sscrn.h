#ifndef SSCRN_H
#define SSCRN_H

#include "types.h"
#include "camera.h"
#include "vec.h"
#include "mercenaries.h"

class pzlPlayer;
class cModel;
class cLight;
struct cItem;
class Merchant;
class IDSystem;
class cObj;
struct ID_UNIT;
struct SS_ITEM_WORK;
struct SS_MAP_WORK;
struct SS_FILE_WORK;
struct SS_CAP_WORK;
struct SS_SHOP_WORK;

enum OpeMdtNo { OpeMdtNo_0 };

enum SS_ATTR_FLAG { SS_ATTR_FLAG_0 };

enum SS_OPEN_FLAG { SS_OPEN_FLAG_0 };

struct SSCRN_SAVE_DATA {
    u8 field_0x00;                   /* 0x00 */
    u8 field_0x01[0x3];              /* 0x01 */
    /* size 0x4 */
};

/* The player on the screens shall have another weapon in the hand. */
struct SS_WEAPON_REQ {
    int on;                          /* 0x00 */
    u16 no;                          /* 0x04 */
    u16 attached;                    /* 0x06 */
};

struct SUB_SCREEN {
    char path[0x28];                 /* 0x00: of the data: SS/eng/... */
    u8 field_0x28;                   /* 0x28 */
    u8 field_0x29[0x3];              /* 0x29 */
    s32 field_0x2c;                  /* 0x2C */
    s32 field_0x30;                  /* 0x30 */
    s32 field_0x34;                  /* 0x34 */
    u32 field_0x38;                  /* 0x38: 0x1 = the models of the screens have their memory */
    s32 field_0x3c;                  /* 0x3C */
    s32 field_0x40;                  /* 0x40 */
    s32 field_0x44;                  /* 0x44 */
    u32 voice_id;                    /* 0x48: of the merchant, 0xFFFFFFFF = none */
    int (*exit_func)(SUB_SCREEN*);   /* 0x4C: goes on after the screen is left until it returns 1 */
    s32 field_0x50;                  /* 0x50 */
    s32 field_0x54;                  /* 0x54 */
    u8 field_0x58[0x8];              /* 0x58 */
    CAMERA camera;                   /* 0x60: of the game */
    Mtx field_0x1a0;                 /* 0x1A0 */
    Mtx field_0x1e0;                 /* 0x1E0 */
    s8 field_0x220;                  /* 0x220 */
    u8 field_0x221[0x1];             /* 0x221 */
    u16 field_0x222;                 /* 0x222 */
    s8 field_0x224;                  /* 0x224 */
    s8 field_0x225;                  /* 0x225 */
    s8 field_0x226;                  /* 0x226 */
    s8 field_0x227;                  /* 0x227 */
    s8 field_0x228;                  /* 0x228 */
    u8 field_0x229[0x3];             /* 0x229 */
    s32 field_0x22c;                 /* 0x22C */
    s32 field_0x230;                 /* 0x230 */
    s32 field_0x234;                 /* 0x234 */
    s32 field_0x238;                 /* 0x238 ? */
    s32 field_0x23c;                 /* 0x23C ? */
    s32 field_0x240;                 /* 0x240 */
    s32 field_0x244;                 /* 0x244 */
    s32 field_0x248;                 /* 0x248 */
    u32* field_0x24c;                /* 0x24C */
    u32* field_0x250;                /* 0x250 */
    u32* field_0x254;                /* 0x254: the data file of the case */
    u32* field_0x258;                /* 0x258: the data file of the key items */
    u32* field_0x25c;                /* 0x25C: the data file of the radio */
    u32 op_data;                     /* 0x260: the calls: a header, then the data file */
    u32* field_0x264;                /* 0x264: the data file of the screen */
    u32* field_0x268;                /* 0x268: a second one behind it */
    u32* field_0x26c;                /* 0x26C */
    u32* field_0x270;                /* 0x270 */
    u32* field_0x274;                /* 0x274 */
    u32* field_0x278;                /* 0x278: the data file of the call */
    s32 field_0x27c;                 /* 0x27C */
    u32* field_0x280;                /* 0x280: the data file of the weapon in the hand */
    u32 field_0x284;                 /* 0x284 */
    u32 field_0x288;                 /* 0x288 */
    cLight* light[8];                /* 0x28C */
    s32 field_0x2ac;                 /* 0x2AC */
    s32 field_0x2b0;                 /* 0x2B0 ? */
    s32 field_0x2b4;                 /* 0x2B4 ? */
    cItem* field_0x2b8;              /* 0x2B8 */
    cModel* field_0x2bc;             /* 0x2BC */
    s8 wep_step;                     /* 0x2C0: how far the change of the weapon in the hand is */
    s8 wep_req_no;                   /* 0x2C1: the free one of wep_req */
    s16 wep_time;                    /* 0x2C2 */
    SS_WEAPON_REQ wep_req[2];        /* 0x2C4 */
    s8 field_0x2d4;                  /* 0x2D4 ? */
    s8 field_0x2d5;                  /* 0x2D5 ? */
    s8 field_0x2d6;                  /* 0x2D6 */
    u8 field_0x2d7;                  /* 0x2D7 */
    u8 field_0x2d8;                  /* 0x2D8 */
    u8 field_0x2d9;                  /* 0x2D9 */
    s16 field_0x2da;                 /* 0x2DA ? */
    s8 field_0x2dc;                  /* 0x2DC ? */
    u8 field_0x2dd[0x3];             /* 0x2DD */
    Mtx field_0x2e0;                 /* 0x2E0 */
    u8 field_0x320[0x1];             /* 0x320 */
    s8 field_0x321;                  /* 0x321 ? */
    s8 field_0x322;                  /* 0x322 */
    u8 field_0x323[0xa];             /* 0x323 */
    u8 field_0x32d;                  /* 0x32D ? */
    s8 field_0x32e;                  /* 0x32E ? */
    s8 field_0x32f;                  /* 0x32F ? */
    pzlPlayer* field_0x330;          /* 0x330 */
    u8 field_0x334;                  /* 0x334 ? */
    u8 field_0x335[0x45];            /* 0x335 */
    u16 field_0x37a;                 /* 0x37A */
    u16 field_0x37c;                 /* 0x37C */
    u8 field_0x37e[0x2];             /* 0x37E */
    cItem* field_0x380;              /* 0x380 */
    SS_ITEM_WORK* item;              /* 0x384: of the key items */
    SS_MAP_WORK* map;                /* 0x388: of the map screen */
    SS_FILE_WORK* file;              /* 0x38C: of the list of files */
    SS_CAP_WORK* cap;                /* 0x390: of the bottle caps */
    SS_SHOP_WORK* shop;              /* 0x394: of the shop */
    Merchant* field_0x398;           /* 0x398 */
    s32 field_0x39c;                 /* 0x39C */
    s32 field_0x3a0;                 /* 0x3A0 */
    cObj* ope_obj;                   /* 0x3A4: the radio in the hand of the player */
    u8 field_0x3a8[0x8];             /* 0x3A8 */
    Vec field_0x3b0;                 /* 0x3B0 */
    Vec field_0x3c0;                 /* 0x3C0 */
    s32 field_0x3d0;                 /* 0x3D0 ? */
    u8 field_0x3d4[0x4];             /* 0x3D4 */
    s8 field_0x3d8;                  /* 0x3D8 */
    u8 field_0x3d9[0x3];             /* 0x3D9 */
    u32 field_0x3dc;                 /* 0x3DC */
    SSCRN_SAVE_DATA save;            /* 0x3E0 */
    s32 field_0x3e4;                 /* 0x3E4 */
    s32 field_0x3e8;                 /* 0x3E8 */
    /* size 0x3F0 or more */
};

int SscrnDataSize();
void SscrnDataSave(SSCRN_SAVE_DATA*);
void SscrnDataLoad(SSCRN_SAVE_DATA*);
void SubScreenAramRead(u8);
void SubScreenDllRead();
void sscrnSetLanguage(SUB_SCREEN*, u8);
void sscrnDataFilename(SUB_SCREEN*, const char*);
void SubScreenGameInit();
void SubScreenRoomInit();
void SubScreenWait(int);
void SubScreenWait2(int);
void SubScreenCall();
int SubScreenOpen(SS_OPEN_FLAG, SS_ATTR_FLAG);
int subscreenOpenSndCk();
void SubScreenExec();
void SubScreenReleaseDll();
void SubScreenExitCore(SUB_SCREEN*);

extern SUB_SCREEN SubScreenWk;
extern IDSystem IdSub; /* the pictures of the screens */
extern IDSystem IdNum; /* and those that are many of a kind: numbers, marks */
void SubScreenExit();
void numRetain(int);
ID_UNIT* numParent(ID_CLASS);
int OpeGetMdtNo();
void OpeSetMdtNo(OpeMdtNo);
int OpeMdtSetInit();
void OpeOwTypeSet(u8);
void OpeSetOpenTerm(OpeMdtNo, u32, float, float, float, float);
void OpeSetOpenTermCancel();
void OpeSetOpenTermEnd();

#endif
