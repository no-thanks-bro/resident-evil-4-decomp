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

enum SS_ATTR_FLAG {
    SS_ATTR_NONE = 0x0,
    SS_ATTR_EVENT = 0x1,             /* the game waits as in an event */
    SS_ATTR_IN_EVENT = 0x2,          /* STATUS_FLAG_2A was on when it was opened */
    SS_ATTR_MESSAGE = 0x4            /* the case begins with a message */
};

/* The screen that comes first */
enum SS_OPEN_FLAG {
    SS_OPEN_CASE = 0x1,
    SS_OPEN_MAP = 0x2,
    SS_OPEN_CASE_GET = 0x4,          /* the case, with an item that the player has found and that needs a place */
    SS_OPEN_SHOP = 0x10,
    SS_OPEN_TERM = 0x20,             /* a call over the radio */
    SS_OPEN_FILE = 0x40,
    SS_OPEN_ITEM = 0x80,
    SS_OPEN_CAP = 0x100
};

struct SSCRN_SAVE_DATA {
    u8 mark_hidden;                  /* 0x00: a bit for each kind of mark on the map: it is not shown */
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
    u8 is_run;                       /* 0x28: 0 = the task ends */
    u8 field_0x29[0x3];              /* 0x29 */
    s32 open_flag;                   /* 0x2C: SS_OPEN_FLAG */
    s32 attr;                        /* 0x30: SS_ATTR_FLAG */
    s32 exit_flag;                   /* 0x34: which screen it was left from, 0 = still open */
    u32 model_flag;                  /* 0x38: 0x1 = the models of the screens have their memory */
    s32 wait_time;                   /* 0x3C: until it can be opened */
    s32 is_got;                      /* 0x40: 1 = the player keeps the thing he found */
    s32 model_off;                   /* 0x44: 1 = the models are not drawn */
    u32 voice_id;                    /* 0x48: of the merchant, 0xFFFFFFFF = none */
    int (*exit_func)(SUB_SCREEN*);   /* 0x4C: goes on after the screen is left until it returns 1 */
    s32 old_stop_flag;               /* 0x50: what stood in pG->stop_flag */
    s32 old_disp_flag;               /* 0x54: and in pG->disp_flag */
    u8 field_0x58[0x8];              /* 0x58 */
    CAMERA camera;                   /* 0x60: of the game */
    Mtx pl_mat;                      /* 0x1A0: of the player in the game */
    Mtx sub_mat;                     /* 0x1E0: of his partner */
    s8 map_no;                       /* 0x220: subscreenMapNo() */
    u8 field_0x221[0x1];             /* 0x221 */
    u16 room_no;                     /* 0x222: subscreenRoomNo() */
    s8 scope;                        /* 0x224: the player looked through a scope; 2 = STATUS_FLAG_25 was set too */
    s8 binocular;                    /* 0x225: he looked through the binocular */
    s8 field_0x226;                  /* 0x226 */
    s8 is_reload;                    /* 0x227: the weapon is loaded again when the screen closes */
    s8 is_costume;                   /* 0x228: he had item 0xFE, which changes his costume */
    u8 field_0x229[0x3];             /* 0x229 */
    s32 sub_healing;                 /* 0x22C: SubCharCheckHealing() */
    s32 data_adr;                    /* 0x230: the memory of the screens */
    s32 data_size;                   /* 0x234: what the files that are always there take of it */
    s32 heap_ofs;                    /* 0x238: where the heap begins in it */
    s32 field_0x23c;                 /* 0x23C ? */
    s32 cmmn_ofs;                    /* 0x240: where the common file is in it */
    s32 pzzl_ofs;                    /* 0x244: and the file of the case */
    s32 field_0x248;                 /* 0x248 */
    u32* cmmn_data;                  /* 0x24C: the data file for all screens */
    u32* read_buff;                  /* 0x250: each screen reads its data file to here */
    u32* pzzl_data;                  /* 0x254: the data file of the case */
    u32* item_data;                  /* 0x258: the data file of the key items */
    u32* term_data;                  /* 0x25C: the data file of the radio */
    u32 op_data;                     /* 0x260: the calls: a header, then the data file */
    u32* map_data;                   /* 0x264: the data file of the map */
    u32* map_data2;                  /* 0x268: a second one behind it */
    u32* file_data;                  /* 0x26C: the data file of the files */
    u32* cap_data;                   /* 0x270: the data file of the bottle caps */
    u32* shop_data;                  /* 0x274: the data file of the shop */
    u32* call_data;                  /* 0x278: the data file of the call */
    s32 file_tpl;                    /* 0x27C: memory for the picture in a file */
    u32* wep_data;                   /* 0x280: the data file of the weapon in the hand */
    u32 binocular_id0;               /* 0x284: for HoldBinocular() */
    u32 binocular_id1;               /* 0x288 */
    cLight* light[8];                /* 0x28C */
    s32 examine_buff;                /* 0x2AC: memory for the model that is looked at */
    s32 examine_bin;                 /* 0x2B0 ? */
    s32 examine_tpl;                 /* 0x2B4: behind it */
    cItem* examine_item;             /* 0x2B8 */
    cModel* examine_model;           /* 0x2BC */
    s8 wep_step;                     /* 0x2C0: how far the change of the weapon in the hand is */
    s8 wep_req_no;                   /* 0x2C1: the free one of wep_req */
    s16 wep_time;                    /* 0x2C2 */
    SS_WEAPON_REQ wep_req[2];        /* 0x2C4 */
    s8 screen_no;                    /* 0x2D4: the line of the main menu that is open, 4 = back to the game */
    s8 menu_cursor;                  /* 0x2D5: the line the cursor is on */
    s8 old_screen_no;                /* 0x2D6: the one before */
    u8 cursor_type;                  /* 0x2D7: in the case: 0 = none, 1 = a piece, 2 = the second one for a combination */
    u8 cursor_flag;                  /* 0x2D8: its movement begins again: 1 = it has moved, 2 = another state */
    u8 pl_fade_out;                  /* 0x2D9: the player on the screens fades: 0 = in, 1 = out */
    s16 pl_fade_time;                /* 0x2DA: 0 = all there, PLAYER_FADE_TIME = gone */
    s8 command_cursor;               /* 0x2DC: the line in the list of commands */
    u8 field_0x2dd[0x3];             /* 0x2DD */
    Mtx pl_map_mat;                  /* 0x2E0: pl_mat on the map */
    u8 field_0x320[0x1];             /* 0x320 */
    s8 room_model_num;               /* 0x321: models of the rooms on the map; those of the doors come behind */
    s8 pl_floor;                     /* 0x322: the floor the player is on, by the height on the map */
    u8 field_0x323[0xa];             /* 0x323 */
    u8 field_0x32d;                  /* 0x32D ? */
    s8 case_size;                    /* 0x32E ? */
    s8 new_case_size;                /* 0x32F: differs when a larger one was bought */
    pzlPlayer* pzl_player;           /* 0x330: the case with its pieces */
    u8 field_0x334;                  /* 0x334 ? */
    u8 field_0x335[0x45];            /* 0x335 */
    u16 get_id;                      /* 0x37A: the item that was found */
    u16 get_num;                     /* 0x37C: how many */
    u8 field_0x37e[0x2];             /* 0x37E */
    cItem* get_item;                 /* 0x380: it, beside the case */
    SS_ITEM_WORK* item;              /* 0x384: of the key items */
    SS_MAP_WORK* map;                /* 0x388: of the map screen */
    SS_FILE_WORK* file;              /* 0x38C: of the list of files */
    SS_CAP_WORK* cap;                /* 0x390: of the bottle caps */
    SS_SHOP_WORK* shop;              /* 0x394: of the shop */
    Merchant* merchant;              /* 0x398 */
    s32 ope_mdt_no;                  /* 0x39C: which call */
    s32 ope_str_id;                  /* 0x3A0: the ringing */
    cObj* ope_obj;                   /* 0x3A4: the radio in the hand of the player */
    u8 field_0x3a8[0x8];             /* 0x3A8 */
    Vec ope_old_pos;                 /* 0x3B0: of the player before the call */
    Vec ope_old_ang;                 /* 0x3C0 */
    s32 ope_cancel;                  /* 0x3D0: 1 = the player did not answer */
    u8 field_0x3d4[0x4];             /* 0x3D4 */
    s8 speaker;                      /* 0x3D8: whose name is shown over the text of a file, -1 = nobody */
    u8 field_0x3d9[0x3];             /* 0x3D9 */
    u32 dll;                         /* 0x3DC: the module of the screens */
    SSCRN_SAVE_DATA save;            /* 0x3E0 */
    s32 pl_mot_reset;                /* 0x3E4: PlMotionReset() when the screen closes */
    s32 sub_mot_reset;               /* 0x3E8: and SubCharMotionReset() */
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
/* ID_CLASS of IdSub that all these screens share */
#define ID_SS_MENU ID_CLASS_0        /* the main menu */
#define ID_SS_CASE ((ID_CLASS)1)
#define ID_SS_MONEY ((ID_CLASS)2)
#define ID_SS_MARK ((ID_CLASS)4)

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
