/* Room 22c: the shooting range of the merchant with its four games */
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "dvd.h"
#include "em.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "emmark.h"
#include "est.h"
#include "fade.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "obj.h"
#include "option.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "quake.h"
#include "r22c.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st2.h"
#include "sub.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/r22c.cpp"

#define CAP_MAX 24
#define CAP_ROW 5
#define NUMBER_MAX 8
#define TARGET_MAX 25
#define RELOAD_TIME 120
#define EFF_GROUP 0x3F
#define ITEM_CAP ITEM_CAP_LEON_ROCKET_LAUNCHER
#define KEY_OK 0xC0000000

#define ID_CLASS_RESULT ((ID_CLASS)0x28)
#define ID_CLASS_RELOAD ((ID_CLASS)0x2C)
#define ID_CLASS_NUMBER 0x40

/* What the game remembers of this room. */
enum R22C_SAVE_FLAG {
    RSF_MERCHANT_DEAD_A = 0,
    RSF_MERCHANT_DEAD_B = 1,
    RSF_MERCHANT_DEAD_C = 2,
    RSF_MERCHANT_DEAD_D = 3
};

/* What holds until the player leaves. */
enum R22C_ROOM_FLAG {
    RMF_WEAPON_LENT = 0,
    RMF_BONUS_ON = 1,
    RMF_GAME_ON = 2,
    RMF_CURTAIN_MOVES = 3,
    RMF_GIVEN_UP = 4,
    RMF_TALKED = 5
};

/* What a line of a round does instead of making a target */
#define MARK_ASHLEY 0xFC             /* the targets of type 4 go down */
#define MARK_PAUSE 0xFD
#define MARK_RELOAD 0xFE

/* R22C_WORK::state */
enum RANGE_STATE { RANGE_INIT, RANGE_READY, RANGE_PLAY, RANGE_RESULT, RANGE_END };

/* R22C_WORK::game: which room the player came from */
enum RANGE_GAME { GAME_NONE, GAME_A, GAME_B, GAME_C, GAME_D };

/* R22C_WORK::flag */
enum RANGE_FLAG {
    RANGE_NIGHT = 0x1,
    RANGE_SHIP = 0x2,
    RANGE_SOUND_C = 0x4,
    RANGE_SOUND_D = 0x8,
    RANGE_EFF_3 = 0x10,
    RANGE_EFF_2 = 0x20,
    RANGE_EFF_1 = 0x40,
    RANGE_EFF_4 = 0x80,
    RANGE_NEW_RECORD = 0x100,
    RANGE_ALL_CAPS = 0x200,
};

/* A round is a table: the number of lines, the last frame, and the lines. A line is another table:
   frame, type, place and what the target does (MARK_INSTRUCTION). */

/* The bottle caps that the player has won and not yet received */
class cCap {
public:
    int num_[CAP_MAX];               /* 0x00 */

    cCap() { clear(); }
    void clear();
    int num(int no);
    int check();
    int selectCapRand(int no0, int no1, int no2, int no3, int no4);
    int getCapNum(int game);
    int checkAllCap(int game);
    int receiveItem();
    int getAllCapNum();
};

class ResultScreen {
public:
    int state;                       /* 0x00 */
    u32* file;                       /* 0x04 */

    void read();
    void reloadtime();
    void highscore(u32 score);
    void init();
    int move(u32 skip);
    void quit();
};

class R22C_WORK {
public:
    u8 state;                        /* 0x00 */
    u8 step;                         /* 0x01 */
    int time;                        /* 0x04: of the round */
    int total_time;                  /* 0x08 */
    int hit_num;                     /* 0x0C */
    int score;                       /* 0x10 */
    int target_num;                  /* 0x14 */
    int target_time;                 /* 0x18: of all targets that were hit */
    int game;                        /* 0x1C */
    int round;                       /* 0x20: 1 = the easy one, 2 = with three caps or more */
    int combo;                       /* 0x24 */
    int reload_time;                 /* 0x28 */
    int wait;                        /* 0x2C */
    u32 shot_cnt;                    /* 0x30: at the start of the round */
    u32 hit_cnt;                     /* 0x34 */
    cSat* eat;                       /* 0x38 */
    s16 weapon;                      /* 0x3C: 1 and 2 = the weapons of the range */
    s16 weapon_sel;                  /* 0x3E */
    int flag;                        /* 0x40 */
    u8 old_weapon;                   /* 0x44 */
    u8 old_weapon_type;              /* 0x45 */
    u8 ashley_hit;                   /* 0x46: type 3 */
    u8 head_hit;                     /* 0x47 */
    u8 miss_hit;                     /* 0x48: type 2 */
    u8 cap_result;                   /* 0x49: 1 = a cap, 2 = one of the four rare ones */
    int* table;                      /* 0x4C */
    _ITEM_SAVE_DATA* item;           /* 0x50 */
    int item_size;                   /* 0x54: SubScreenWk.case_size */
    cEmDoor* door[2];                /* 0x58 */
    u32 bgm;                         /* 0x60 */
    cEm* merchant;                   /* 0x64 */
    int eff_wait;                    /* 0x68 */
    u32 item_bit;                    /* 0x6C: the caps that he has, their case and item 0x49 */
    u32 se;                          /* 0x70 */
    SCE_TASK* task;                  /* 0x74 */
    cCap* cap;                       /* 0x78 */
    ResultScreen screen;             /* 0x7C */
    IDSystem number;                 /* 0x84: the points where a target was hit */
    int number_time[NUMBER_MAX];     /* 0xD8 */

    int weaponSelect(s16 no);
    void itemSave();
    int selectGame();
    void itemCheck();
    void itemCopy();
    void offFlag(int no) { flag &= ~no; }
};

static R22C_WORK* pWork;

static int mark_1a_00[] = { 0, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_01[] = { 300, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_02[] = { 600, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_03[] = { 900, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_04[] = { 900, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_05[] = { 1200, 0, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_06[] = { 1200, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_07[] = { 1500, 1, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_08[] = { 1800, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_09[] = { 1800, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_10[] = { 2100, MARK_RELOAD };
static int mark_1a_11[] = { 3000, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_12[] = { 3000, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_13[] = { 3300, 1, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_14[] = { 3300, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_15[] = { 3600, 0, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_16[] = { 3600, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_17[] = { 3600, 0, 0, 300, -16000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_18[] = { 3900, 0, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -26000, 50, MARK_GO, 3000, 300, -26000, 50,
    MARK_GO, -3000, 300, -26000, 50, MARK_GO, 3000, 300, -26000, 50, MARK_FALL };
static int mark_1a_19[] = { 3900, 0, 3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -21000, 50, MARK_GO, 3000, 300, -21000, 50,
    MARK_GO, -3000, 300, -21000, 50, MARK_GO, 3000, 300, -21000, 50, MARK_FALL };
static int mark_1a_20[] = { 4200, 1, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_21[] = { 4200, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_22[] = { 4200, 1, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_23[] = { 4500, 1, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1a_24[] = { 4500, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -21000, 100, MARK_GO, -3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -21000, 100, MARK_GO, -3000, 300, -26000, 100, MARK_FALL };
static int mark_1a_25[] = { 4500, 0, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -21000, 100, MARK_GO, 3000, 300, -26000, 100,
    MARK_GO, 3000, 300, -21000, 100, MARK_GO, 3000, 300, -26000, 100, MARK_FALL };
static int round_1a[] = {
    26, 4800,
    (int)mark_1a_00, (int)mark_1a_01, (int)mark_1a_02, (int)mark_1a_03, (int)mark_1a_04, (int)mark_1a_05,
    (int)mark_1a_06, (int)mark_1a_07, (int)mark_1a_08, (int)mark_1a_09, (int)mark_1a_10, (int)mark_1a_11,
    (int)mark_1a_12, (int)mark_1a_13, (int)mark_1a_14, (int)mark_1a_15, (int)mark_1a_16, (int)mark_1a_17,
    (int)mark_1a_18, (int)mark_1a_19, (int)mark_1a_20, (int)mark_1a_21, (int)mark_1a_22, (int)mark_1a_23,
    (int)mark_1a_24, (int)mark_1a_25
};

static int mark_1b_00[] = { 0, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_01[] = { 300, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_02[] = { 900, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 600, MARK_FALL };
static int mark_1b_03[] = { 900, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_04[] = { 900, 1, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_05[] = { 1200, 1, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_06[] = { 1200, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_07[] = { 1500, 0, -800, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_08[] = { 1500, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_09[] = { 1500, 0, 800, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_10[] = { 1800, 0, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_11[] = { 1800, 0, 0, 300, -24500, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_12[] = { 1800, 0, 0, 300, -22500, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_13[] = { 1800, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_14[] = { 2400, MARK_RELOAD };
static int mark_1b_15[] = { 2700, 2, 0, 300, -16000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_16[] = { 3000, 1, 3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -21000, 80, MARK_GO, 3000, 300, -21000, 80,
    MARK_GO, -3000, 300, -21000, 80, MARK_GO, 3000, 300, -21000, 80, MARK_FALL };
static int mark_1b_17[] = { 3000, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_FALL };
static int mark_1b_18[] = { 3600, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_19[] = { 3600, 1, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_20[] = { 3600, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_21[] = { 3900, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_1b_22[] = { 3900, 0, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -26000, 100, MARK_GO, 3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -26000, 100, MARK_GO, 3000, 300, -26000, 100, MARK_FALL };
static int mark_1b_23[] = { 3900, 1, -3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -16000, 100, MARK_GO, -3000, 300, -16000, 100,
    MARK_GO, 3000, 300, -16000, 100, MARK_GO, -3000, 300, -16000, 100, MARK_FALL };
static int mark_1b_24[] = { 4500, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 100, MARK_FALL };
static int mark_1b_25[] = { 4500, 0, -3000, 300, -23500, MARK_STAND_UP, MARK_GO, 3000, 300, -23500, 100, MARK_FALL };
static int mark_1b_26[] = { 4500, 5, -3000, 300, -21000, MARK_STAND_UP, MARK_GO, 3000, 300, -21000, 100, MARK_FALL };
static int mark_1b_27[] = { 4500, 0, -3000, 300, -18500, MARK_STAND_UP, MARK_GO, 3000, 300, -18500, 100, MARK_FALL };
static int mark_1b_28[] = { 4500, 0, -3000, 300, -16000, MARK_STAND_UP, MARK_GO, 3000, 300, -16000, 100, MARK_FALL };
static int round_1b[] = {
    29, 6000,
    (int)mark_1b_00, (int)mark_1b_01, (int)mark_1b_02, (int)mark_1b_03, (int)mark_1b_04, (int)mark_1b_05,
    (int)mark_1b_06, (int)mark_1b_07, (int)mark_1b_08, (int)mark_1b_09, (int)mark_1b_10, (int)mark_1b_11,
    (int)mark_1b_12, (int)mark_1b_13, (int)mark_1b_14, (int)mark_1b_15, (int)mark_1b_16, (int)mark_1b_17,
    (int)mark_1b_18, (int)mark_1b_19, (int)mark_1b_20, (int)mark_1b_21, (int)mark_1b_22, (int)mark_1b_23,
    (int)mark_1b_24, (int)mark_1b_25, (int)mark_1b_26, (int)mark_1b_27, (int)mark_1b_28
};

static int mark_2a_00[] = { 0, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_01[] = { 0, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_02[] = { 300, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_03[] = { 300, 0, -3000, 300, -16000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_04[] = { 600, 2, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_05[] = { 600, 0, 3000, 300, -16000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_06[] = { 900, 0, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2a_07[] = { 900, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2a_08[] = { 1200, 1, 3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 60, MARK_GO, 3000, 300, -16000, 60, MARK_FALL };
static int mark_2a_09[] = { 1800, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -16000, 60, MARK_GO, -3000, 300, -26000, 60, MARK_FALL };
static int mark_2a_10[] = { 2400, MARK_RELOAD };
static int mark_2a_11[] = { 2700, 1, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -26000, 60, MARK_GO, 3000, 300, -26000, 60,
    MARK_GO, -3000, 300, -26000, 60, MARK_GO, 3000, 300, -26000, 60, MARK_FALL };
static int mark_2a_12[] = { 2700, 0, -3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -21000, 60, MARK_GO, -3000, 300, -21000, 60,
    MARK_GO, 3000, 300, -21000, 60, MARK_GO, -3000, 300, -21000, 60, MARK_FALL };
static int mark_2a_13[] = { 3300, 0, -3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -16000, 60, MARK_GO, -3000, 300, -21000, 60,
    MARK_GO, -3000, 300, -16000, 60, MARK_GO, -3000, 300, -21000, 60, MARK_FALL };
static int mark_2a_14[] = { 3300, 0, 3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 60, MARK_GO, 3000, 300, -21000, 60, MARK_GO, 3000, 300, -26000, 60,
    MARK_GO, 3000, 300, -21000, 60, MARK_FALL };
static int mark_2a_15[] = { 3900, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 0, 300, -26000, 60, MARK_GO, -3000, 300, -26000, 60, MARK_GO, 0, 300, -26000, 60,
    MARK_GO, -3000, 300, -26000, 60, MARK_GO, 0, 300, -26000, 60, MARK_GO, -3000, 300, -26000, 60, MARK_FALL };
static int mark_2a_16[] = { 3900, 2, 3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, 0, 300, -21000, 60, MARK_GO, 3000, 300, -21000, 60, MARK_GO, 0, 300, -21000, 60,
    MARK_GO, 3000, 300, -21000, 60, MARK_GO, 0, 300, -21000, 60, MARK_GO, 3000, 300, -21000, 60, MARK_FALL };
static int mark_2a_17[] = { 3900, 0, -3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, 0, 300, -16000, 60, MARK_GO, -3000, 300, -16000, 60, MARK_GO, 0, 300, -16000, 60,
    MARK_GO, -3000, 300, -16000, 60, MARK_GO, 0, 300, -16000, 60, MARK_GO, -3000, 300, -16000, 60, MARK_FALL };
static int mark_2a_18[] = { 4800, 1, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2a_19[] = { 4800, 2, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2a_20[] = { 4800, 0, -3000, 300, -16000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2a_21[] = { 5400, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2a_22[] = { 5400, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2a_23[] = { 5400, 0, 3000, 300, -16000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2a_24[] = { 6000, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 60, MARK_GO, -3000, 300, -26000, 60, MARK_FALL };
static int mark_2a_25[] = { 6000, 1, 3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -21000, 60, MARK_GO, 3000, 300, -21000, 60, MARK_FALL };
static int mark_2a_26[] = { 6000, 0, -3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -16000, 60, MARK_GO, -3000, 300, -16000, 60, MARK_FALL };
static int mark_2a_27[] = { 6600, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_28[] = { 6600, 1, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_29[] = { 6600, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_2a_30[] = { 6600, 2, -3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -21000, 60, MARK_GO, -3000, 300, -21000, 60,
    MARK_GO, 3000, 300, -21000, 60, MARK_GO, -3000, 300, -21000, 60, MARK_GO, 3000, 300, -21000, 60,
    MARK_GO, -3000, 300, -21000, 60, MARK_FALL };
static int round_2a[] = {
    31, 7500,
    (int)mark_2a_00, (int)mark_2a_01, (int)mark_2a_02, (int)mark_2a_03, (int)mark_2a_04, (int)mark_2a_05,
    (int)mark_2a_06, (int)mark_2a_07, (int)mark_2a_08, (int)mark_2a_09, (int)mark_2a_10, (int)mark_2a_11,
    (int)mark_2a_12, (int)mark_2a_13, (int)mark_2a_14, (int)mark_2a_15, (int)mark_2a_16, (int)mark_2a_17,
    (int)mark_2a_18, (int)mark_2a_19, (int)mark_2a_20, (int)mark_2a_21, (int)mark_2a_22, (int)mark_2a_23,
    (int)mark_2a_24, (int)mark_2a_25, (int)mark_2a_26, (int)mark_2a_27, (int)mark_2a_28, (int)mark_2a_29,
    (int)mark_2a_30
};

static int mark_2b_00[] = { 0, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_01[] = { 0, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_02[] = { 300, 0, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_03[] = { 300, 0, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_04[] = { 600, 0, -3000, 300, -16000, MARK_STAND_UP, MARK_GO, -3000, 300, -36000, 80, MARK_FALL };
static int mark_2b_05[] = { 1200, 1, 3000, 300, -16000, MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 80, MARK_FALL };
static int mark_2b_06[] = { 1800, 1, -3000, 300, -31000,
    MARK_STAND_UP, MARK_GO, 0, 300, -31000, 80, MARK_GO, -3000, 300, -31000, 80, MARK_GO, 0, 300, -31000, 80,
    MARK_GO, -3000, 300, -31000, 80, MARK_GO, 0, 300, -31000, 80, MARK_GO, -3000, 300, -31000, 80, MARK_FALL };
static int mark_2b_07[] = { 1800, 2, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 0, 300, -26000, 80, MARK_GO, 3000, 300, -26000, 80, MARK_GO, 0, 300, -26000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_GO, 0, 300, -26000, 80, MARK_GO, 3000, 300, -26000, 80, MARK_FALL };
static int mark_2b_08[] = { 1800, 0, -3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, 0, 300, -21000, 80, MARK_GO, -3000, 300, -21000, 80, MARK_GO, 0, 300, -21000, 80,
    MARK_GO, -3000, 300, -21000, 80, MARK_GO, 0, 300, -21000, 80, MARK_GO, -3000, 300, -21000, 80, MARK_FALL };
static int mark_2b_09[] = { 3000, 0, -3000, 300, -36000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_10[] = { 3000, 0, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_11[] = { 3000, 0, 3000, 300, -36000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_12[] = { 3300, MARK_RELOAD };
static int mark_2b_13[] = { 3600, 1, -3000, 300, -31000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -31000, 80, MARK_GO, 3000, 300, -21000, 80,
    MARK_GO, -3000, 300, -21000, 80, MARK_GO, -3000, 300, -31000, 80, MARK_FALL };
static int mark_2b_14[] = { 4500, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_FALL };
static int mark_2b_15[] = { 4500, 0, 0, 300, -31000,
    MARK_STAND_UP, MARK_GO, 0, 300, -26000, 80, MARK_GO, 0, 300, -31000, 80, MARK_GO, 0, 300, -26000, 80,
    MARK_GO, 0, 300, -31000, 80, MARK_FALL };
static int mark_2b_16[] = { 4500, 0, 3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 80, MARK_GO, 3000, 300, -36000, 80, MARK_GO, 3000, 300, -26000, 80,
    MARK_GO, 3000, 300, -36000, 80, MARK_FALL };
static int mark_2b_17[] = { 5700, 0, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_18[] = { 5700, 0, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_19[] = { 5700, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_20[] = { 5700, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_21[] = { 5700, 5, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_22[] = { 6000, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_23[] = { 6000, 1, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_24[] = { 6000, 1, -3000, 300, -16000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_25[] = { 6000, 0, 3000, 300, -16000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_2b_26[] = { 6000, 5, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int round_2b[] = {
    27, 7500,
    (int)mark_2b_00, (int)mark_2b_01, (int)mark_2b_02, (int)mark_2b_03, (int)mark_2b_04, (int)mark_2b_05,
    (int)mark_2b_06, (int)mark_2b_07, (int)mark_2b_08, (int)mark_2b_09, (int)mark_2b_10, (int)mark_2b_11,
    (int)mark_2b_12, (int)mark_2b_13, (int)mark_2b_14, (int)mark_2b_15, (int)mark_2b_16, (int)mark_2b_17,
    (int)mark_2b_18, (int)mark_2b_19, (int)mark_2b_20, (int)mark_2b_21, (int)mark_2b_22, (int)mark_2b_23,
    (int)mark_2b_24, (int)mark_2b_25, (int)mark_2b_26
};

static int mark_3a_00[] = { 0, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3a_01[] = { 180, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3a_02[] = { 360, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3a_03[] = { 360, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3a_04[] = { 600, 1, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 60, MARK_FALL };
static int mark_3a_05[] = { 900, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 600, MARK_FALL };
static int mark_3a_06[] = { 1200, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 80, MARK_GO, 3000, 300, -16000, 80, MARK_GO, 3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -26000, 80, MARK_FALL };
static int mark_3a_07[] = { 1200, 1, 3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -16000, 80, MARK_GO, 3000, 300, -16000, 80, MARK_FALL };
static int mark_3a_08[] = { 1800, 2, 0, 300, -16000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_3a_09[] = { 1800, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_3a_10[] = { 1800, 1, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_3a_11[] = { 1800, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_3a_12[] = { 2100, MARK_RELOAD };
static int mark_3a_13[] = { 2400, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_FALL };
static int mark_3a_14[] = { 2400, 1, 0, 300, -26000,
    MARK_STAND_UP, MARK_GO, 0, 300, -21000, 40, MARK_GO, 0, 300, -26000, 40, MARK_GO, 0, 300, -21000, 40,
    MARK_GO, 0, 300, -26000, 40, MARK_FALL };
static int mark_3a_15[] = { 2400, 0, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -16000, 80, MARK_GO, 3000, 300, -26000, 80, MARK_GO, 3000, 300, -16000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_FALL };
static int mark_3a_16[] = { 3000, 0, -3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -26000, 80, MARK_GO, 3000, 300, -26000, 80,
    MARK_GO, 3000, 300, -16000, 80, MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_GO, 3000, 300, -16000, 80, MARK_GO, -3000, 300, -16000, 80, MARK_FALL };
static int mark_3a_17[] = { 3000, 0, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -16000, 80, MARK_GO, -3000, 300, -16000, 80,
    MARK_GO, -3000, 300, -26000, 80, MARK_GO, 3000, 300, -26000, 80, MARK_GO, 3000, 300, -16000, 80,
    MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_GO, 3000, 300, -26000, 80, MARK_FALL };
static int mark_3a_18[] = { 4200, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -16000, 80, MARK_GO, 3000, 300, -16000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_GO, -3000, 300, -16000, 80,
    MARK_GO, 3000, 300, -16000, 80, MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_FALL };
static int mark_3a_19[] = { 4200, 0, 3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -16000, 80, MARK_GO, 3000, 300, -16000, 80, MARK_GO, 3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -26000, 80, MARK_GO, -3000, 300, -16000, 80, MARK_GO, 3000, 300, -16000, 80, MARK_FALL };
static int mark_3a_20[] = { 5400, 0, 0, 300, -26000,
    MARK_STAND_UP, MARK_GO, 0, 300, -21000, 80, MARK_GO, -3000, 300, -21000, 80, MARK_GO, -3000, 300, -16000, 80,
    MARK_GO, -3000, 300, -26000, 80, MARK_FALL };
static int mark_3a_21[] = { 5405, 0, 0, 300, -26000,
    MARK_STAND_UP, MARK_GO, 0, 300, -21000, 80, MARK_GO, 3000, 300, -21000, 80, MARK_GO, 3000, 300, -16000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_FALL };
static int mark_3a_22[] = { 6000, 1, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 90, MARK_FALL };
static int mark_3a_23[] = { 6000, 0, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 90, MARK_FALL };
static int mark_3a_24[] = { 6300, 0, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_3a_25[] = { 6300, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_3a_26[] = { 6300, 0, 0, 300, -16000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_3a_27[] = { 6300, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int round_3a[] = {
    28, 7500,
    (int)mark_3a_00, (int)mark_3a_01, (int)mark_3a_02, (int)mark_3a_03, (int)mark_3a_04, (int)mark_3a_05,
    (int)mark_3a_06, (int)mark_3a_07, (int)mark_3a_08, (int)mark_3a_09, (int)mark_3a_10, (int)mark_3a_11,
    (int)mark_3a_12, (int)mark_3a_13, (int)mark_3a_14, (int)mark_3a_15, (int)mark_3a_16, (int)mark_3a_17,
    (int)mark_3a_18, (int)mark_3a_19, (int)mark_3a_20, (int)mark_3a_21, (int)mark_3a_22, (int)mark_3a_23,
    (int)mark_3a_24, (int)mark_3a_25, (int)mark_3a_26, (int)mark_3a_27
};

static int mark_3b_00[] = { 0, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -16000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_FALL };
static int mark_3b_01[] = { 0, 0, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 80, MARK_GO, 3000, 300, -26000, 80, MARK_GO, 3000, 300, -36000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_FALL };
static int mark_3b_02[] = { 600, 0, 0, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_GO, 0, 300, -26000, 80, MARK_FALL };
static int mark_3b_03[] = { 600, 1, 0, 300, -31000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -31000, 80, MARK_GO, -3000, 300, -31000, 80,
    MARK_GO, 3000, 300, -31000, 80, MARK_GO, -3000, 300, -31000, 80, MARK_GO, 0, 300, -31000, 80, MARK_FALL };
static int mark_3b_04[] = { 1200, 2, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 450, MARK_FALL };
static int mark_3b_05[] = { 1200, 0, 3000, 300, -31000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -21000, 80, MARK_GO, -3000, 300, -21000, 80,
    MARK_GO, -3000, 300, -31000, 80, MARK_GO, 3000, 300, -31000, 80, MARK_FALL };
static int mark_3b_06[] = { 1200, 0, -3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -31000, 80, MARK_GO, 3000, 300, -31000, 80,
    MARK_GO, 3000, 300, -21000, 80, MARK_GO, -3000, 300, -21000, 80, MARK_FALL };
static int mark_3b_07[] = { 1800, 4, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_3b_08[] = { 1800, 4, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_3b_09[] = { 1830, 1, 3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -16000, 80, MARK_FALL };
static int mark_3b_10[] = { 2970, MARK_ASHLEY };
static int mark_3b_11[] = { 3000, MARK_RELOAD };
static int mark_3b_12[] = { 3300, 0, -3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 60, MARK_GO, -3000, 300, -36000, 60,
    MARK_GO, 3000, 300, -36000, 60, MARK_GO, -3000, 300, -36000, 60, MARK_FALL };
static int mark_3b_13[] = { 3300, 0, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 60, MARK_GO, -3000, 300, -26000, 60,
    MARK_GO, 3000, 300, -26000, 60, MARK_GO, -3000, 300, -26000, 60, MARK_FALL };
static int mark_3b_14[] = { 3300, 0, -3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -16000, 60, MARK_GO, -3000, 300, -16000, 60,
    MARK_GO, 3000, 300, -16000, 60, MARK_GO, -3000, 300, -16000, 60, MARK_FALL };
static int mark_3b_15[] = { 4200, 0, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -26000, 80, MARK_GO, -3000, 300, -36000, 80,
    MARK_GO, 3000, 300, -36000, 80, MARK_GO, 3000, 300, -26000, 80, MARK_FALL };
static int mark_3b_16[] = { 4200, 0, -3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 80, MARK_GO, 3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -26000, 80, MARK_GO, -3000, 300, -36000, 80, MARK_FALL };
static int mark_3b_17[] = { 5100, 1, -3000, 300, -36000, MARK_STAND_UP, MARK_WAIT, 420, MARK_FALL };
static int mark_3b_18[] = { 5100, 0, 3000, 300, -36000, MARK_STAND_UP, MARK_WAIT, 420, MARK_FALL };
static int mark_3b_19[] = { 5100, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 420, MARK_FALL };
static int mark_3b_20[] = { 5100, 1, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 420, MARK_FALL };
static int mark_3b_21[] = { 6000, 0, 0, 300, -36000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -36000, 80, MARK_GO, -3000, 300, -31000, 80,
    MARK_GO, -3000, 300, -36000, 80, MARK_GO, 3000, 300, -36000, 80, MARK_GO, 3000, 300, -31000, 80,
    MARK_GO, 3000, 300, -36000, 80, MARK_GO, 0, 300, -36000, 80, MARK_FALL };
static int mark_3b_22[] = { 6000, 0, 0, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 80, MARK_GO, 3000, 300, -21000, 80, MARK_GO, 3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -26000, 80, MARK_GO, -3000, 300, -21000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, 0, 300, -26000, 80, MARK_FALL };
static int mark_3b_23[] = { 6600, 1, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3b_24[] = { 6600, 0, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3b_25[] = { 6600, 5, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3b_26[] = { 6600, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3b_27[] = { 6600, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3b_28[] = { 6600, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3b_29[] = { 6600, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_3b_30[] = { 7800, MARK_ASHLEY };
static int round_3b[] = {
    31, 8400,
    (int)mark_3b_00, (int)mark_3b_01, (int)mark_3b_02, (int)mark_3b_03, (int)mark_3b_04, (int)mark_3b_05,
    (int)mark_3b_06, (int)mark_3b_07, (int)mark_3b_08, (int)mark_3b_09, (int)mark_3b_10, (int)mark_3b_11,
    (int)mark_3b_12, (int)mark_3b_13, (int)mark_3b_14, (int)mark_3b_15, (int)mark_3b_16, (int)mark_3b_17,
    (int)mark_3b_18, (int)mark_3b_19, (int)mark_3b_20, (int)mark_3b_21, (int)mark_3b_22, (int)mark_3b_23,
    (int)mark_3b_24, (int)mark_3b_25, (int)mark_3b_26, (int)mark_3b_27, (int)mark_3b_28, (int)mark_3b_29,
    (int)mark_3b_30
};

static int mark_4a_00[] = { 0, 0, -3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -21000, 80, MARK_GO, -3000, 300, -36000, 80,
    MARK_GO, -3000, 300, -21000, 80, MARK_GO, -3000, 300, -36000, 80, MARK_FALL };
static int mark_4a_01[] = { 0, 0, 0, 300, -21000,
    MARK_STAND_UP, MARK_GO, 0, 300, -36000, 80, MARK_GO, 0, 300, -21000, 80, MARK_GO, 0, 300, -36000, 80,
    MARK_GO, 0, 300, -21000, 80, MARK_FALL };
static int mark_4a_02[] = { 0, 0, 3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -21000, 80, MARK_GO, 3000, 300, -36000, 80, MARK_GO, 3000, 300, -21000, 80,
    MARK_GO, 3000, 300, -36000, 80, MARK_FALL };
static int mark_4a_03[] = { 900, 4, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 600, MARK_FALL };
static int mark_4a_04[] = { 900, 1, 3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -21000, 60, MARK_GO, -3000, 300, -26000, 60,
    MARK_GO, -3000, 300, -16000, 60, MARK_FALL };
static int mark_4a_05[] = { 900, 0, -3000, 300, -31000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -31000, 60, MARK_GO, 3000, 300, -26000, 60, MARK_GO, 3000, 300, -36000, 60,
    MARK_FALL };
static int mark_4a_06[] = { 1470, MARK_ASHLEY };
static int mark_4a_07[] = { 1500, 2, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_4a_08[] = { 1500, 2, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_4a_09[] = { 1500, 2, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_4a_10[] = { 1500, 2, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_4a_11[] = { 1500, 2, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_4a_12[] = { 1500, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4a_13[] = { 1500, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4a_14[] = { 2100, 2, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_15[] = { 2100, 2, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_16[] = { 2100, 2, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_17[] = { 2100, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_18[] = { 2100, 1, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_19[] = { 2700, 2, 0, 300, -36000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_20[] = { 2700, 2, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_21[] = { 2700, 2, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_22[] = { 2700, 2, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_23[] = { 2700, 1, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4a_24[] = { 3000, MARK_RELOAD };
static int mark_4a_25[] = { 3300, 2, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 1170, MARK_FALL };
static int mark_4a_26[] = { 3300, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 1170, MARK_FALL };
static int mark_4a_27[] = { 3300, 0, 0, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80,
    MARK_GO, 3000, 300, -26000, 80, MARK_GO, -3000, 300, -26000, 80, MARK_GO, 3000, 300, -26000, 80,
    MARK_GO, -3000, 300, -26000, 80, MARK_GO, 0, 300, -26000, 80, MARK_FALL };
static int mark_4a_28[] = { 3300, 0, 0, 300, -36000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -36000, 80, MARK_GO, 3000, 300, -36000, 80,
    MARK_GO, -3000, 300, -36000, 80, MARK_GO, 3000, 300, -36000, 80, MARK_GO, -3000, 300, -36000, 80,
    MARK_GO, 3000, 300, -36000, 80, MARK_GO, 0, 300, -36000, 80, MARK_FALL };
static int mark_4a_29[] = { 4500, 2, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 1200, MARK_FALL };
static int mark_4a_30[] = { 4500, 0, -3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 100, MARK_GO, 3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -36000, 100, MARK_GO, 3000, 300, -36000, 100,
    MARK_GO, 3000, 300, -26000, 100, MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -36000, 100,
    MARK_GO, 3000, 300, -36000, 100, MARK_GO, 3000, 300, -26000, 100, MARK_GO, -3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -36000, 100, MARK_FALL };
static int mark_4a_31[] = { 4500, 1, 3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -36000, 100,
    MARK_GO, 3000, 300, -36000, 100, MARK_GO, 3000, 300, -26000, 100, MARK_GO, -3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -36000, 100, MARK_GO, 3000, 300, -36000, 100, MARK_GO, 3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -36000, 100, MARK_GO, 3000, 300, -36000, 100,
    MARK_GO, 3000, 300, -26000, 100, MARK_FALL };
static int mark_4a_32[] = { 5700, 0, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_4a_33[] = { 5700, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_4a_34[] = { 5700, 0, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 300, MARK_FALL };
static int mark_4a_35[] = { 5730, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4a_36[] = { 5730, 5, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4a_37[] = { 5730, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4a_38[] = { 5760, 0, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4a_39[] = { 5760, 0, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4a_40[] = { 5760, 0, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4a_41[] = { 6600, 2, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 900, MARK_FALL };
static int mark_4a_42[] = { 6600, 2, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 900, MARK_FALL };
static int mark_4a_43[] = { 6600, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 900, MARK_FALL };
static int mark_4a_44[] = { 6600, 2, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 900, MARK_FALL };
static int mark_4a_45[] = { 6600, 1, -3000, 300, -26000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -26000, 50, MARK_GO, 3000, 300, -36000, 50,
    MARK_GO, -3000, 300, -36000, 50, MARK_FALL };
static int mark_4a_46[] = { 6600, 0, -3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -26000, 50, MARK_GO, 3000, 300, -26000, 50,
    MARK_GO, 3000, 300, -36000, 50, MARK_GO, 0, 300, -36000, 50, MARK_FALL };
static int mark_4a_47[] = { 6600, 1, -3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -26000, 50, MARK_GO, 3000, 300, -26000, 50,
    MARK_GO, 3000, 300, -36000, 50, MARK_FALL };
static int round_4a[] = {
    48, 7500,
    (int)mark_4a_00, (int)mark_4a_01, (int)mark_4a_02, (int)mark_4a_03, (int)mark_4a_04, (int)mark_4a_05,
    (int)mark_4a_06, (int)mark_4a_07, (int)mark_4a_08, (int)mark_4a_09, (int)mark_4a_10, (int)mark_4a_11,
    (int)mark_4a_12, (int)mark_4a_13, (int)mark_4a_14, (int)mark_4a_15, (int)mark_4a_16, (int)mark_4a_17,
    (int)mark_4a_18, (int)mark_4a_19, (int)mark_4a_20, (int)mark_4a_21, (int)mark_4a_22, (int)mark_4a_23,
    (int)mark_4a_24, (int)mark_4a_25, (int)mark_4a_26, (int)mark_4a_27, (int)mark_4a_28, (int)mark_4a_29,
    (int)mark_4a_30, (int)mark_4a_31, (int)mark_4a_32, (int)mark_4a_33, (int)mark_4a_34, (int)mark_4a_35,
    (int)mark_4a_36, (int)mark_4a_37, (int)mark_4a_38, (int)mark_4a_39, (int)mark_4a_40, (int)mark_4a_41,
    (int)mark_4a_42, (int)mark_4a_43, (int)mark_4a_44, (int)mark_4a_45, (int)mark_4a_46, (int)mark_4a_47
};

static int mark_4b_00[] = { 0, 4, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_01[] = { 0, 4, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_02[] = { 0, 4, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_03[] = { 0, 4, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_04[] = { 0, 4, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_05[] = { 0, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4b_06[] = { 0, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4b_07[] = { 60, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_4b_08[] = { 60, 0, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 180, MARK_FALL };
static int mark_4b_09[] = { 270, MARK_ASHLEY };
static int mark_4b_10[] = { 300, 2, -3000, 300, -31000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -31000, 50, MARK_WAIT, 300, MARK_FALL };
static int mark_4b_11[] = { 300, 2, 3000, 300, -21000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -21000, 50, MARK_WAIT, 300, MARK_FALL };
static int mark_4b_12[] = { 300, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4b_13[] = { 300, 0, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4b_14[] = { 300, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 240, MARK_FALL };
static int mark_4b_15[] = { 600, 2, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_16[] = { 600, 2, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_17[] = { 600, 2, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_18[] = { 600, 0, -1500, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_19[] = { 600, 0, 1500, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_20[] = { 900, 0, -3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 200, MARK_GO, 3000, 300, -16000, 200,
    MARK_GO, -3000, 300, -16000, 200, MARK_GO, -3000, 300, -36000, 200, MARK_FALL };
static int mark_4b_21[] = { 900, 0, 3000, 300, -16000,
    MARK_STAND_UP, MARK_GO, -3000, 300, -16000, 200, MARK_GO, -3000, 300, -36000, 200,
    MARK_GO, 3000, 300, -36000, 200, MARK_GO, 3000, 300, -16000, 200, MARK_FALL };
static int mark_4b_22[] = { 1500, MARK_RELOAD };
static int mark_4b_23[] = { 3000, 2, 0, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 100, MARK_GO, 3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -16000, 100, MARK_GO, 3000, 300, -16000, 100,
    MARK_GO, 3000, 300, -26000, 100, MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -36000, 100,
    MARK_FALL };
static int mark_4b_24[] = { 3000, 1, -3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 100, MARK_GO, 3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -16000, 100, MARK_GO, 3000, 300, -16000, 100,
    MARK_GO, 3000, 300, -26000, 100, MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -36000, 100,
    MARK_FALL };
static int mark_4b_25[] = { 3030, 0, -3000, 300, -36000,
    MARK_STAND_UP, MARK_GO, 3000, 300, -36000, 100, MARK_GO, 3000, 300, -26000, 100,
    MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -16000, 100, MARK_GO, 3000, 300, -16000, 100,
    MARK_GO, 3000, 300, -26000, 100, MARK_GO, -3000, 300, -26000, 100, MARK_GO, -3000, 300, -36000, 100,
    MARK_FALL };
static int mark_4b_26[] = { 4500, 2, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 30, MARK_FALL };
static int mark_4b_27[] = { 4500, 0, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 210, MARK_FALL };
static int mark_4b_28[] = { 4800, 2, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 30, MARK_FALL };
static int mark_4b_29[] = { 4800, 1, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 210, MARK_FALL };
static int mark_4b_30[] = { 5100, 2, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_31[] = { 5100, 0, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_32[] = { 5100, 0, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_33[] = { 5100, 0, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_34[] = { 5100, 0, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_35[] = { 5400, 1, 800, 300, -26000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_36[] = { 5400, 0, -800, 300, -26000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_37[] = { 5400, 2, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_38[] = { 5400, 2, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_39[] = { 5400, 2, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_40[] = { 5400, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_41[] = { 5400, 2, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_42[] = { 5400, 2, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_43[] = { 5400, 2, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_44[] = { 5400, 2, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 150, MARK_FALL };
static int mark_4b_45[] = { 6000, 0, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_46[] = { 6000, 1, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_47[] = { 6000, 2, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_48[] = { 6000, 2, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_49[] = { 6000, 2, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_50[] = { 6000, 2, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_51[] = { 6000, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_52[] = { 6000, 2, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_53[] = { 6000, 2, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 360, MARK_FALL };
static int mark_4b_54[] = { 6600, 1, -3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_55[] = { 6600, 0, 3000, 300, -36000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_56[] = { 6600, 2, 0, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_57[] = { 6600, 2, 3000, 300, -26000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_58[] = { 6600, 2, -3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_59[] = { 6600, 2, 0, 300, -21000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_60[] = { 6600, 2, 3000, 300, -21000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_61[] = { 6600, 2, -3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_62[] = { 6600, 2, 0, 300, -31000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int mark_4b_63[] = { 6600, 2, 3000, 300, -31000, MARK_STAND_UP, MARK_WAIT, 270, MARK_FALL };
static int round_4b[] = {
    64, 7500,
    (int)mark_4b_00, (int)mark_4b_01, (int)mark_4b_02, (int)mark_4b_03, (int)mark_4b_04, (int)mark_4b_05,
    (int)mark_4b_06, (int)mark_4b_07, (int)mark_4b_08, (int)mark_4b_09, (int)mark_4b_10, (int)mark_4b_11,
    (int)mark_4b_12, (int)mark_4b_13, (int)mark_4b_14, (int)mark_4b_15, (int)mark_4b_16, (int)mark_4b_17,
    (int)mark_4b_18, (int)mark_4b_19, (int)mark_4b_20, (int)mark_4b_21, (int)mark_4b_22, (int)mark_4b_23,
    (int)mark_4b_24, (int)mark_4b_25, (int)mark_4b_26, (int)mark_4b_27, (int)mark_4b_28, (int)mark_4b_29,
    (int)mark_4b_30, (int)mark_4b_31, (int)mark_4b_32, (int)mark_4b_33, (int)mark_4b_34, (int)mark_4b_35,
    (int)mark_4b_36, (int)mark_4b_37, (int)mark_4b_38, (int)mark_4b_39, (int)mark_4b_40, (int)mark_4b_41,
    (int)mark_4b_42, (int)mark_4b_43, (int)mark_4b_44, (int)mark_4b_45, (int)mark_4b_46, (int)mark_4b_47,
    (int)mark_4b_48, (int)mark_4b_49, (int)mark_4b_50, (int)mark_4b_51, (int)mark_4b_52, (int)mark_4b_53,
    (int)mark_4b_54, (int)mark_4b_55, (int)mark_4b_56, (int)mark_4b_57, (int)mark_4b_58, (int)mark_4b_59,
    (int)mark_4b_60, (int)mark_4b_61, (int)mark_4b_62, (int)mark_4b_63
};

/* The points: for each type of target by where it was hit */
static const int score_tbl[6][CAP_ROW] = {
    { 50, 100, 10, 25, 0 },
    { 50, 200, 20, 50, 0 },
    { -1000, -1000, -1000, -1000, 0 },
    { 500, 500, 100, 100, 0 },
    { -1000, -1000, -1000, -1000, 0 },
    { 50, 100, 10, 25, 0 },
};

static void talkMerchant();
static void checkCapSet();
static void returnWeapon();
static void gameTask();
static void rangeInit();
static void rangeReady();
static void rangePlay();
static void rangeResult();
static void rangeEnd();
static int countTarget();
static void bonusTask();
static void downAll();
static void merchantTask();
static void curtainTask();
static int isMerchantAlive();
static void merchantDead();
static void setObjColor(u16 no, u16 r, u16 g, u16 b);
static void initNumber();
static void clearNumber();
static void moveNumber();
static void setNumber(int num, const Vec& pos);
static void effectTask3();
static void effectTask1();
static void shipTask();
static void effectTask4();
static void highScoreTask();
static void giveUpTask();
static void downAshley();
static void ashleyTask();
static void leaveTask();
static void askReturnWeapon();

inline void hideObj(int no)
{
    cObj* obj = SmdGetObjPtr(no);
    obj->be_flag &= ~BE_TRANS;
}

inline void setDay()
{
    setObjColor(0x2A, 0xFF, 0xFF, 0xFF);
    setObjColor(0x2B, 0xFF, 0xFF, 0xE1);
    LightMgr.onKind(1);
    LightMgr.offKind(2);
}

inline void stopEffect()
{
    if (pWork->se) {
        SndStop(pWork->se, 0);
    }
    if (pWork->task) {
        SceKill(pWork->task);
    }
    EffectEspDelete(0, EFF_GROUP, NULL, NULL);
    EffectEspgenDelete(0, EFF_GROUP, NULL);
    EffectEfmDelete(0, EFF_GROUP, NULL);
}

void R22cInit()
{
    cObj* obj;

    pWork = (R22C_WORK*)mem_calloc(sizeof(R22C_WORK), NULL, 0, true, 13, 16);
    pWork->cap = new cCap;
    pWork->screen.read();
    initNumber();
    EmReadSearch(0x3E, NULL, 0);
    switch (pG->room_no_old) {
    case 0x204:
    default:
        pWork->game = GAME_A;
        break;
    case 0x211:
        pWork->game = GAME_B;
        break;
    case 0x220:
        pWork->game = GAME_C;
        break;
    case 0x305:
    case 0x31D:
        pWork->game = GAME_D;
        break;
    }
    SceExec(SCE_TASK_ANY, (void*)merchantTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)curtainTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)gameTask, NULL, 1);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)highScoreTask, NULL, 1);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)giveUpTask, NULL, 1);
    SceAtSetEnable(10, false);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)leaveTask, NULL, 1);
    SceAtSetActColor(2, SCEAT_ACT_COL_GREEN);
    if (getRoomEtcDoor(0, &pWork->door[0], 1) && getRoomEtcDoor(1, &pWork->door[1], 1)) {
        pWork->door[0]->setDoor(pWork->door[1]);
        pWork->door[0]->setCloseLock();
        pWork->door[1]->setCloseLock();
    }
    obj = SmdGetObjPtr(0);
    obj->be_flag &= ~BE_TRANS;
    obj = SmdGetObjPtr(1);
    obj->be_flag &= ~BE_TRANS;
    obj = SmdGetObjPtr(2);
    obj->be_flag &= ~BE_TRANS;
    hideObj(3);
    SceExec(SCE_TASK_ANY, (void*)ashleyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    setDay();
}

void R22cMain()
{
}

/* The merchant: he lends the weapons and takes them back. */
static void talkMerchant()
{
    SceAtSetEnable(1, false);
    if (!RMF_CK(RMF_TALKED)) {
        cEm* em = pWork->merchant;
        SndCall(8, 9, &em->pos, em->id, 0, NULL);
        RMF_ON(RMF_TALKED);
    }
    if (!RMF_CK(RMF_WEAPON_LENT)) {
        pWork->weaponSelect(0);
    } else {
        SceMesSet(6, 0x200, 1, 100, mesBottom());
        switch (SceMesGetSelection()) {
        case 1:
            SndCall(0, 4, NULL, 0, 0, NULL);
            returnWeapon();
            break;
        case 2:
            SndCall(0, 4, NULL, 0, 0, NULL);
            pWork->weaponSelect(0);
            break;
        case 3:
        case -1:
            SndCall(0, 5, NULL, 0, 0, NULL);
            break;
        }
    }
    SceAtSetEnable(1, true);
    SceExit();
}

/* no: 1 and 2 = the weapons of the range, 0 = the player chooses, 3 = what he chose last */
int R22C_WORK::weaponSelect(s16 no)
{
    int sel = no;
    cPlayer* pl = pPL;
    u32 stop_flag = pG->stop_flag[0];
    bool ask = sel == 0;
    u8 weapon;

    if (ask) {
        SceMesSet(4, 0x200, 1, 100, mesBottom());
        sel = SceMesGetSelection();
        if (sel == -1) {
            sel = 3;
        }
        if (sel != 3) {
            pG->stop_flag[0] = 0xFFFFFFFF;
            SPF_OFF(STOP_FLAG_08);
            SndCall(0, 4, NULL, 0, 0, NULL);
            FadeOut(1, 5);
            SceSleep(5);
            SceSleep(2);
            weapon_sel = sel;
        } else {
            SndCall(0, 5, NULL, 0, 0, NULL);
        }
    }
    weapon = pG->wep_no;
    switch (sel) {
    case 1:
        SPF_ON(STOP_FLAG_03);
        if (!RMF_CK(RMF_WEAPON_LENT)) {
            itemSave();
        }
        itemCheck();
        ItemMgr.clear();
        SubScreenWk.case_size = SubScreenWk.new_case_size = ItemMgr.set_range(0);
        itemCopy();
        pl->weaponRelease();
        if (ask) {
            if (weapon != WEP_SHOTGUN && weapon != WEP_MACHINEGUN && weapon != WEP_HAND_GRE) {
                weapon = WEP_SHOTGUN;
            }
            pl->weaponLoad(weapon, 0);
        }
        pl->weaponInit();
        ItemMgr.arm(ItemMgr.search(WeaponNo2WeaponId(weapon, 0)));
        pG->stop_flag[0] = stop_flag;
        if (ask) {
            SubScreenOpen(SS_OPEN_CASE, SS_ATTR_NONE);
        }
        break;
    case 2:
        SPF_ON(STOP_FLAG_03);
        if (!RMF_CK(RMF_WEAPON_LENT)) {
            itemSave();
        }
        itemCheck();
        ItemMgr.clear();
        SubScreenWk.case_size = SubScreenWk.new_case_size = ItemMgr.set_range(1);
        itemCopy();
        pl->weaponRelease();
        if (ask) {
            if (weapon != WEP_RUGER && weapon != WEP_SNIPER && weapon != WEP_HAND_GRE) {
                weapon = WEP_RUGER;
            }
            pl->weaponLoad(weapon, 0);
        }
        pl->weaponInit();
        ItemMgr.arm(ItemMgr.search(WeaponNo2WeaponId(weapon, 0)));
        pG->stop_flag[0] = stop_flag;
        if (ask) {
            SubScreenOpen(SS_OPEN_CASE, SS_ATTR_NONE);
        }
        break;
    default:
        pG->stop_flag[0] = stop_flag;
        break;
    }
    if (sel == 3) {
        sel = weapon_sel;
    }
    this->weapon = sel;
    return sel;
}

/* The player's own things stay with the merchant. */
void R22C_WORK::itemSave()
{
    old_weapon = pG->wep_no;
    old_weapon_type = pG->wep_type;
    RMF_ON(RMF_WEAPON_LENT);
    SceAtSetEnable(9, false);
    door[0]->setNormal();
    door[1]->setNormal();
    item = (_ITEM_SAVE_DATA*)mem_alloc(ItemMgr.saveDataSize(), NULL, 0, true, 13, 16);
    if (item) {
        ItemMgr.save(item);
        item_size = SubScreenWk.case_size;
    }
}

/* For a full row of caps, with the rare one, there is a present. */
static void checkCapSet()
{
    int i;
    int num;

    if (!SCF_CK(SCENARIO_FLAG_3C)) {
        for (i = 0, num = 0; i < CAP_ROW; i++) {
            if (ItemMgr.num(ITEM_CAP + i)) {
                num++;
            }
        }
        if (ItemMgr.num(ITEM_CAP_ADA_WONG)) {
            num++;
        }
        if (num == CAP_ROW + 1) {
            SCF_ON(SCENARIO_FLAG_3C);
            SceMesSet(14, 0, 1, 100, mesBottom());
            SceAtExecute(0x80);
            while (!SceAtItemFlgCk(0x80)) {
                SceSleep(1);
            }
        }
    }
    if (!SCF_CK(SCENARIO_FLAG_3D)) {
        for (i = 0, num = 0; i < CAP_ROW; i++) {
            if (ItemMgr.num(ITEM_CAP + 5 + i)) {
                num++;
            }
        }
        if (ItemMgr.num(ITEM_CAP_BELLA_SISTERS)) {
            num++;
        }
        if (num == CAP_ROW + 1) {
            SCF_ON(SCENARIO_FLAG_3D);
            SceMesSet(15, 0, 1, 100, mesBottom());
            SceAtExecute(0x81);
            while (!SceAtItemFlgCk(0x81)) {
                SceSleep(1);
            }
        }
    }
    if (!SCF_CK(SCENARIO_FLAG_3E)) {
        for (i = 0, num = 0; i < CAP_ROW; i++) {
            if (ItemMgr.num(ITEM_CAP + 10 + i)) {
                num++;
            }
        }
        if (ItemMgr.num(ITEM_CAP_DON_PEDRO)) {
            num++;
        }
        if (num == CAP_ROW + 1) {
            SCF_ON(SCENARIO_FLAG_3E);
            SceMesSet(16, 0, 1, 100, mesBottom());
            SceAtExecute(0x82);
            while (!SceAtItemFlgCk(0x82)) {
                SceSleep(1);
            }
        }
    }
    if (!SCF_CK(SCENARIO_FLAG_3F)) {
        for (i = 0, num = 0; i < CAP_ROW; i++) {
            if (ItemMgr.num(ITEM_CAP + 15 + i)) {
                num++;
            }
        }
        if (ItemMgr.num(ITEM_CAP_JJ)) {
            num++;
        }
        if (num == CAP_ROW + 1) {
            SCF_ON(SCENARIO_FLAG_3F);
            SceMesSet(17, 0, 1, 100, mesBottom());
            SceAtExecute(0x83);
            while (!SceAtItemFlgCk(0x83)) {
                SceSleep(1);
            }
        }
    }
}

/* The player gives the weapons back, and gets his own and the caps. */
static void returnWeapon()
{
    cPlayer* pl = pPL;
    u32 stop_flag;
    int num;

    pl->setNoSuspend(1);
    pWork->merchant->setNoSuspend(1);
    SceEventStart(false);
    FadeOut(2, 5);
    SceSleep(5);
    SceSleep(2);
    stop_flag = pG->stop_flag[0];
    SPF_ON(STOP_FLAG_03);
    pWork->itemCheck();
    ItemMgr.clear();
    SubScreenWk.case_size = SubScreenWk.new_case_size = pWork->item_size;
    ItemMgr.load(pWork->item);
    Mem_free(pWork->item);
    pWork->item = NULL;
    pWork->itemCopy();
    pl->weaponRelease();
    pl->weaponLoad(pWork->old_weapon, pWork->old_weapon_type);
    pl->weaponInit();
    if (itemType(ItemMgr.weapon_id) == ITEM_TYPE_WEAPON) {
        ItemMgr.arm(ItemMgr.equip);
    } else {
        ItemMgr.arm(ItemMgr.search(ItemMgr.weapon_id));
    }
    pG->stop_flag[0] = stop_flag;
    pl->setNoSuspend(1);
    RMF_OFF(RMF_WEAPON_LENT);
    SceAtSetEnable(9, true);
    pWork->door[0]->setCloseLock();
    pWork->door[1]->setCloseLock();
    FadeIn(2, 10);
    SceSleep(10);
    num = pWork->cap->receiveItem();
    if (num > 0) {
        cMes.getMes(0)->setNumber(num, 0, 0);
        SceMesSet(5, 0, 1, 100, mesBottom());
        SndCall(0, 0x13, &pWork->merchant->pos, 0, 0, NULL);
        if (ItemMgr.num(ITEM_BOTTLE_CAPS) == 0) {
            ItemMgr.get(ITEM_BOTTLE_CAPS, 0);
        }
    }
    pWork->score = 0;
    checkCapSet();
    SceEventEnd(0);
    pWork->merchant->setNoSuspend(0);
    pl->setNoSuspend(0);
}

/* Later in the game the player can choose one of the earlier games too. */
int R22C_WORK::selectGame()
{
    int no;
    int num;

    switch (pG->room_no_old) {
    case 0x204:
    default:
        no = GAME_A;
        break;
    case 0x211:
        SceMesSet(1, 0x200, 1, 100, mesBottom());
        no = SceMesGetSelection();
        if (no == 3) {
            no = GAME_NONE;
        }
        if (no == -1) {
            no = GAME_NONE;
        }
        break;
    case 0x220:
        SceMesSet(2, 0x200, 1, 100, mesBottom());
        no = SceMesGetSelection();
        if (no == 4) {
            no = GAME_NONE;
        }
        if (no == -1) {
            no = GAME_NONE;
        }
        break;
    case 0x305:
    case 0x31D:
        SceMesSet(3, 0x200, 1, 100, mesBottom());
        no = SceMesGetSelection();
        if (no == 5) {
            no = GAME_NONE;
        }
        if (no == -1) {
            no = GAME_NONE;
        }
        break;
    }
    if (no == GAME_NONE) {
        pWork->round = 0;
        return 0;
    }
    pWork->game = no;
    num = pWork->cap->getCapNum(no);
    pWork->round = num >= 3 ? 2 : 1;
    return no;
}

static void gameTask()
{
    static void (*tbl[])() = { rangeInit, rangeReady, rangePlay, rangeResult, rangeEnd };

    SndCall(6, 5, &pPL->parts->world, 0, 0, NULL);
    RMF_ON(RMF_GAME_ON);
    pWork->selectGame();
    if (pWork->round == 0) {
        SceExit();
    }
    pWork->state = RANGE_INIT;
    clearNumber();
    for (;;) {
        tbl[pWork->state]();
        moveNumber();
        SceSleep(1);
    }
}

static void rangeInit()
{
    SceAtSetEnable(0, false);
    SceAtSetEnable(9, false);
    pWork->door[0]->setCloseLock();
    pWork->door[1]->setCloseLock();
    SceAtSetEnable(10, true);
    STA_ON(STATUS_FLAG_0E);
    RMF_OFF(RMF_BONUS_ON);
    RMF_OFF(RMF_GIVEN_UP);
    pWork->weaponSelect(pWork->weapon);
    ItemMgr.reload();
    PlReloadBullet();
    pWork->time = 0;
    pWork->hit_num = 0;
    pWork->score = 0;
    pWork->total_time = 0;
    pWork->combo = 0;
    pWork->reload_time = 0;
    pWork->wait = 0;
    pWork->target_num = 0;
    pWork->target_time = 0;
    pWork->ashley_hit = 0;
    pWork->head_hit = 0;
    pWork->hit_cnt = pG->hit_cnt_all;
    pWork->shot_cnt = pG->shot_cnt_all;
    pWork->eff_wait = 0;
    pWork->se = 0;
    pWork->task = NULL;
    pWork->miss_hit = 0;
    pWork->offFlag(RANGE_NEW_RECORD);
    pWork->flag = 0;
    setDay();
    switch (pWork->game) {
    case GAME_A:
    default:
        switch (pWork->round) {
        case 1:
        default:
            pWork->table = round_1a;
            break;
        case 2:
            pWork->table = round_1b;
            break;
        }
        break;
    case GAME_B:
        switch (pWork->round) {
        case 1:
        default:
            pWork->table = round_2a;
            break;
        case 2:
            pWork->table = round_2b;
            break;
        }
        break;
    case GAME_C:
        switch (pWork->round) {
        case 1:
        default:
            pWork->table = round_3a;
            break;
        case 2:
            pWork->table = round_3b;
            break;
        }
        break;
    case GAME_D:
        switch (pWork->round) {
        case 1:
        default:
            pWork->table = round_4a;
            break;
        case 2:
            pWork->table = round_4b;
            break;
        }
        break;
    }
    pWork->bgm = SndStrReq(0, 0x32, 0x80000003, 0, 0, 0.0f);
    pWork->state = RANGE_READY;
}

static void rangeReady()
{
    pWork->time++;
    if (pWork->time > 60) {
        pWork->time = 0;
        pWork->state = RANGE_PLAY;
    }
    if ((pWork->game == GAME_B && pWork->round == 2) || (pWork->game == GAME_C && pWork->round == 2)
        || (pWork->game == GAME_D && pWork->round == 1) || (pWork->game == GAME_D && pWork->round == 2)) {
        RMF_ON(RMF_CURTAIN_MOVES);
    } else {
        RMF_OFF(RMF_CURTAIN_MOVES);
    }
}

static void rangePlay()
{
    if (pWork->wait == 0 && pWork->reload_time != 0) {
        if (!RMF_CK(RMF_BONUS_ON)) {
            if (pWork->reload_time == RELOAD_TIME) {
                pWork->screen.reloadtime();
            }
            pWork->reload_time--;
        }
    } else {
        do {
            int num = pWork->table[0];
            for (int i = 0; i < num; i++) {
                int* mark = (int*)pWork->table[i + 2];
                if (mark[0] == pWork->time) {
                    switch (mark[1]) {
                    default:
                        if (mark[1] != 2 && mark[1] != 4 && mark[1] != 3) {
                            pWork->target_num++;
                        }
                        ((cEmMark*)EmMgr.create(0x3E))->init(mark);
                        break;
                    case MARK_RELOAD:
                        pWork->reload_time = RELOAD_TIME;
                        SndStrReq(pWork->bgm, 4, 800, 0);
                        pWork->bgm = SndStrReq(0, 0x3E, 0x80000003, 0, 0, 0.0f);
                        break;
                    case MARK_PAUSE:
                        pWork->wait = 30;
                        break;
                    case MARK_ASHLEY:
                        downAshley();
                        break;
                    }
                }
            }
            if (pWork->time > pWork->table[1]) {
                if (!RMF_CK(RMF_BONUS_ON)) {
                    pWork->time = 0;
                    pWork->step = 0;
                    pWork->state = RANGE_RESULT;
                    break;
                }
                pWork->wait = 1;
            }
            if (STA_CK(STATUS_FLAG_47)) {
                pWork->combo = 0;
            }
            if (pWork->combo >= 5 && pWork->state == RANGE_PLAY) {
                pWork->combo = 0;
                if (!RMF_CK(RMF_BONUS_ON)) {
                    SceExec(SCE_TASK_ANY, (void*)bonusTask, NULL, 0, SCE_PRIORITY_2, NULL);
                    pWork->wait = 3;
                }
            }
            pWork->time++;
        } while (countTarget() == 0 && pWork->reload_time == 0 && pWork->wait == 0);
    }
    if ((pWork->game == GAME_B && pWork->round == 2) || (pWork->game == GAME_C && pWork->round == 2)
        || (pWork->game == GAME_D && pWork->round == 1) || (pWork->game == GAME_D && pWork->round == 2)) {
        RMF_ON(RMF_CURTAIN_MOVES);
    }
    if (pWork->wait) {
        pWork->wait--;
    }
    if (pWork->eff_wait) {
        pWork->eff_wait--;
    }
    pWork->total_time++;
}

static void rangeResult()
{
    switch (pWork->step) {
    case 0:
        pWork->step = 1;
        break;
    case 1:
        pWork->step = 2;
        break;
    case 2:
        if (countTarget() == 0) {
            SceAtSetEnable(10, false);
            if (pWork->score < 0) {
                pWork->score = 0;
            }
            if (pWork->eat) {
                hideObj(3);
                EatMgr.destroy(pWork->eat);
                pWork->eat = NULL;
            }
            if (pWork->score > pG->range_score[0]) {
                pG->range_score[0] = pWork->score;
                pWork->flag |= RANGE_NEW_RECORD;
            }
            if (pWork->cap->checkAllCap(pWork->game)) {
                pWork->flag |= RANGE_ALL_CAPS;
            }
            pWork->cap_result = 0;
            if (!isEnglishUS()) {
                int num = pWork->score / 1000;
                for (int i = 0; i < num; i++) {
                    if (pWork->cap->check()) {
                        num++;
                    }
                }
            } else {
                pWork->cap->check();
            }
            KeyStop(0x540EFCF1000UL);
            pWork->time = 0;
            pWork->step = 3;
        }
        break;
    case 3:
        if (pWork->time > 60) {
            pWork->step = 4;
            pWork->screen.init();
        }
        break;
    case 4: {
        u32 skip;

        stopEffect();
        skip = 0;
        if (pWork->time > 90 && (Key.trg & KEY_OK)) {
            pWork->step = 5;
            skip = 1;
        }
        pWork->screen.move(skip);
        break;
    }
    case 5:
        if (pWork->screen.move(0)) {
            pWork->screen.quit();
            SceAtSetEnable(10, true);
            pWork->step = 0;
            pWork->state = RANGE_END;
        }
        break;
    }
    pWork->time++;
}

static void rangeEnd()
{
    SndStrReq(pWork->bgm, 4, 200, 0);
    STA_OFF(STATUS_FLAG_0E);
    setDay();
    SPF_OFF(STOP_FLAG_00);
    RMF_OFF(RMF_GAME_ON);
    RMF_OFF(RMF_GIVEN_UP);
    SceAtSetEnable(0, true);
    SceAtSetEnable(9, false);
    pWork->door[0]->setNormal();
    pWork->door[1]->setNormal();
    SceAtSetEnable(10, false);
    SceExit();
}

/* How many targets stand that have to be hit? */
static int countTarget()
{
    int num = 0;

    for (cEm* em = EmMgr.active; em; em = (cEm*)em->next) {
        if (em->isAlive() && em->id == 0x3E && em->hp > 0) {
            switch (em->type) {
            case 0:
            case 1:
            case 3:
                num++;
                break;
            case 2:
            case 4:
                break;
            }
        }
    }
    return num;
}

/* A target was hit (part 4: the head came off). */
void R22cHitMark(int type, int part, tagVec& pos, bool down, int time)
{
    int point;

    if (pWork->state != RANGE_PLAY) {
        return;
    }
    if (type >= 10) {
        pWork->combo = 0;
        return;
    }
    if (type == 3) {
        pWork->ashley_hit++;
    } else if (type == 2) {
        pWork->miss_hit++;
    }
    if (part == 4) {
        point = 200;
    } else {
        point = score_tbl[type][part];
    }
    pWork->score += point;
    if (part == 0) {
        pWork->head_hit++;
    }
    setNumber(point, pos);
    if (down == true) {
        if (point > 0 && type != 3) {
            pWork->hit_num++;
        }
        pWork->target_time += time;
    }
    if (point > 0) {
        pWork->combo++;
    } else {
        pWork->combo = 0;
    }
}

/* After five hits in a row a target flies through the background. */
static void bonusTask()
{
    static int mark[] = { 0, 3, 2200, 3500, -37500, MARK_STAND_UP, MARK_GO, -2200, 3500, -37500, 30, MARK_FALL };
    cEmMark* em;
    u32 se;
    int i;

    RMF_ON(RMF_BONUS_ON);
    for (i = 0; i < 30; i++) {
        RMF_ON(RMF_CURTAIN_MOVES);
        SceSleep(1);
    }
    em = (cEmMark*)EmMgr.create(0x3E);
    em->init(mark);
    se = SndCall(6, 6, &em->pos, 0, 0, NULL);
    while (em->isAlive() && em->type == 3 && em->hp > 0) {
        if (se) {
            SndStop(se, 0);
        }
        RMF_ON(RMF_CURTAIN_MOVES);
        SceSleep(1);
    }
    for (i = 0; i < 15; i++) {
        RMF_ON(RMF_CURTAIN_MOVES);
        SceSleep(1);
    }
    RMF_OFF(RMF_BONUS_ON);
    SceExit();
}

static void downAll()
{
    for (cEm* em = EmMgr.active; em; em = (cEm*)em->next) {
        if (em->id == 0x3E && em->type < 10 && em->hp > 0) {
            ((cEmMark*)em)->setDown();
        }
    }
}

static void merchantTask()
{
    if (!isMerchantAlive()) {
        SceExit();
    }

    EM_LIST list;
    cEm* em;

    memset(&list, 0, sizeof(list));
    list.id = 0x18;
    list.type = 0;
    list.set_no = 0;
    list.em_flag = 0;
    list.pos_x = 290;
    list.pos_y = 0;
    list.pos_z = -564;
    list.ang_x = 0;
    list.ang_y = -8283;
    list.ang_z = 0;
    list.hp = 1000;
    list.guard_r = 0;
    list.character = 0;
    em = EmSetEvent(&list);
    pWork->merchant = em;
    em->dmg_info.set(0, 0x80);
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)talkMerchant, NULL, 1);
    SceSleep(10);

    cEmWrap wrap;
    wrap.setPtr(em, true);
    for (;;) {
        if (wrap.getHp() == 0) {
            merchantDead();
            SceExit();
        }
        SceSleep(1);
    }
}

/* The two halves of the wall behind the targets */
static void curtainTask()
{
    static int mark[] = { MARK_END };
    cEmMark* right;
    cEmMark* left;
    int type;
    int is_move;

    hideObj(5);
    hideObj(6);
    hideObj(0x33);
    hideObj(0x34);
    hideObj(0x35);
    hideObj(0x36);
    switch (pWork->game) {
    case GAME_A:
    default:
        type = 12;
        break;
    case GAME_B:
        type = 12;
        break;
    case GAME_C:
        type = 14;
        break;
    case GAME_D:
        type = 14;
        break;
    }
    right = (cEmMark*)EmMgr.create(0x3E);
    right->init(type | 1, 0.0f, 0.0f, 0.0f, mark);
    left = (cEmMark*)EmMgr.create(0x3E);
    left->init(type, 0.0f, 0.0f, 0.0f, mark);
    is_move = 0;
    for (;;) {
        if (RMF_CK(RMF_CURTAIN_MOVES)) {
            RMF_OFF(RMF_CURTAIN_MOVES);
            if (right->pos.x < 5000.0f) {
                right->pos.x += 100.0f;
                if (!is_move) {
                    SndCall(6, 3, &pPL->parts->world, 0, 0, NULL);
                    is_move = 1;
                }
            } else if (is_move) {
                SndCall(6, 4, &pPL->parts->world, 0, 0, NULL);
                right->pos.x = 5000.0f;
                is_move = 0;
            }
            float x = left->pos.x;
            if (x > -5000.0f) {
                left->pos.x = x - 100.0f;
            }
        } else {
            if (right->pos.x > 0.0f) {
                right->pos.x -= 100.0f;
                if (!is_move) {
                    SndCall(6, 3, &pPL->parts->world, 0, 0, NULL);
                    is_move = 1;
                }
            } else if (is_move) {
                SndCall(6, 4, &pPL->parts->world, 0, 0, NULL);
                right->pos.x = 0.0f;
                is_move = 0;
            }
            if (left->pos.x < 0.0f) {
                left->pos.x += 100.0f;
            } else {
                left->pos.x = 0.0f;
            }
        }
        right->matUpdate();
        left->matUpdate();
        SceSleep(1);
    }
}

static int isMerchantAlive()
{
    int no;

    switch (pWork->game) {
    case GAME_A:
    default:
        no = RSF_MERCHANT_DEAD_A;
        break;
    case GAME_B:
        no = RSF_MERCHANT_DEAD_B;
        break;
    case GAME_C:
        no = RSF_MERCHANT_DEAD_C;
        break;
    case GAME_D:
        no = RSF_MERCHANT_DEAD_D;
        break;
    }
    return !RSF_CK(pG->room_no, no);
}

static void merchantDead()
{
    int no;

    switch (pWork->game) {
    case GAME_A:
    default:
        no = RSF_MERCHANT_DEAD_A;
        break;
    case GAME_B:
        no = RSF_MERCHANT_DEAD_B;
        break;
    case GAME_C:
        no = RSF_MERCHANT_DEAD_C;
        break;
    case GAME_D:
        no = RSF_MERCHANT_DEAD_D;
        break;
    }
    RSF_ON(pG->room_no, no);
    SceAtSetEnable(1, false);
    SceAtSetEnable(0, false);
}

/* Something on the wall was hit. */
void R22cHitEffect(R22C_EFF_TYPE type)
{
    if (pWork->state != RANGE_PLAY || pWork->eff_wait) {
        return;
    }
    switch (type) {
    case R22C_EFF_TYPE_0:
        if (!(pWork->flag & RANGE_EFF_3)) {
            pWork->flag |= RANGE_EFF_3;
            pWork->task = SceExec(SCE_TASK_ANY, (void*)effectTask3, NULL, 0, SCE_PRIORITY_2, NULL);
            pWork->eff_wait = 480;
        }
        break;
    case R22C_EFF_TYPE_1:
        if (!(pWork->flag & RANGE_EFF_2)) {
            EstSet(NULL, -1, NULL, NULL, 1, 2, 0, EFF_GROUP, NULL, NULL);
            pWork->flag |= RANGE_EFF_2;
            pWork->eff_wait = 1200;
        }
        break;
    case R22C_EFF_TYPE_2:
        if (!(pWork->flag & RANGE_EFF_1)) {
            pWork->task = SceExec(SCE_TASK_ANY, (void*)effectTask1, NULL, 0, SCE_PRIORITY_2, NULL);
            pWork->flag |= RANGE_EFF_1;
            pWork->eff_wait = 1200;
        }
        break;
    case R22C_EFF_TYPE_4:
        if (!(pWork->flag & RANGE_EFF_4)) {
            pWork->flag |= RANGE_EFF_4;
            pWork->task = SceExec(SCE_TASK_ANY, (void*)effectTask4, NULL, 0, SCE_PRIORITY_2, NULL);
            pWork->eff_wait = 300;
        }
        break;
    case R22C_EFF_TYPE_3:
        if (!(pWork->flag & RANGE_SOUND_C)) {
            SndCall(6, 12, NULL, 0, 0, NULL);
            pWork->flag |= RANGE_SOUND_C;
        }
        break;
    case R22C_EFF_TYPE_5:
        if (pWork->flag & RANGE_NIGHT) {
            if (!(pWork->flag & RANGE_SHIP)) {
                pWork->flag |= RANGE_SHIP;
                pWork->task = SceExec(SCE_TASK_ANY, (void*)shipTask, NULL, 0, SCE_PRIORITY_2, NULL);
                pWork->eff_wait = 450;
                break;
            }
        }
        if (!(pWork->flag & RANGE_SOUND_D)) {
            SndCall(6, 13, NULL, 0, 0, NULL);
            pWork->flag |= RANGE_SOUND_D;
        }
        break;
    case R22C_EFF_TYPE_6:
        if ((pWork->flag & RANGE_NIGHT) == 0) {
            pWork->flag |= RANGE_NIGHT;
            setObjColor(0x2A, 0xAF, 0xB9, 0xC3);
            setObjColor(0x2B, 0xB9, 0xCD, 0xE1);
            LightMgr.offKind(1);
            LightMgr.onKind(2);
        }
        break;
    }
}

static void setObjColor(u16 no, u16 r, u16 g, u16 b)
{
    SmdGetObjPtr(no)->model_info->color.r = r;
    SmdGetObjPtr(no)->model_info->color.g = g;
    SmdGetObjPtr(no)->model_info->color.b = b;
}

void ResultScreen::read()
{
    static char name[] = "SS/___/id22c.dat";
    u32* data;

    setLangExt3(name + 3);
    Dvd.ReadCheck(DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 3776), NULL, NULL, (u32*)&data);
    file = data;
}

void ResultScreen::reloadtime()
{
    IdTexRelease(TEX_OWNER_6);
    IdTexDataLoad(DataAdr(file, 8), TEX_OWNER_6);
    IdSys.kill(0xFF, ID_CLASS_RELOAD);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(file, 7), 0xFF, ID_CLASS_RELOAD, 13, 6, 0);
}

void ResultScreen::highscore(u32 score)
{
    int digit[7];
    int num;
    int i;
    bool is_on;

    IdTexRelease(TEX_OWNER_COCKPIT);
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(file, 4), TEX_OWNER_7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(file, 6), 0xFF, ID_CLASS_RESULT, 13, 6, 0);
    num = score;
    for (int j = 0; j < 7; j++) {
        digit[j] = num % 10;
        num /= 10;
    }
    is_on = false;
    for (i = 6; i >= 0; i--) {
        ID_UNIT* unit = IdSys.unitPtr(i + 1, ID_CLASS_RESULT);
        if (!is_on && digit[i] == 0 && i != 0) {
            unit->be_flag &= ~ID_BE_TRANS;
        } else {
            is_on = true;
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
        }
    }
}

void ResultScreen::init()
{
    u16 se;

    IdTexRelease(TEX_OWNER_COCKPIT);
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(file, 4), TEX_OWNER_7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(file, 5), 0xFF, ID_CLASS_RESULT, 13, 6, 0);
    se = 0;
    if (pWork->cap_result) {
        se = 8;
    } else if (pWork->cap->checkAllCap(pWork->game)) {
        if (pWork->flag & RANGE_NEW_RECORD) {
            se = 8;
        }
    } else {
        se = 10;
    }
    if (se) {
        SndCall(6, se, NULL, 0, 0, NULL);
    }
}

int ResultScreen::move(u32 skip)
{
    int digit[6];
    ID_UNIT* unit;
    ID_UNIT* unit0 = IdSys.unitPtr(0, ID_CLASS_RESULT);
    ID_UNIT* unit3 = IdSys.unitPtr(3, ID_CLASS_RESULT);
    int is_end;
    int num;
    int i;
    bool is_on;

    if (skip) {
        unit0->stop_flag |= 0xF;
        unit3->stop_flag |= 0xF;
        state = 1;
    }
    switch (state) {
    case 0:
    default:
        is_end = 0;
        break;
    case 1:
        is_end = unit0->ang_frame <= 0;
        break;
    }
    num = pWork->hit_num;
    if (num > TARGET_MAX) {
        num = TARGET_MAX;
    }
    unit = IdSys.unitPtr(1, ID_CLASS_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = num % 10;
    num /= 10;
    unit = IdSys.unitPtr(2, ID_CLASS_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = num % 10;
    num = pWork->target_num;
    if (num > TARGET_MAX) {
        num = TARGET_MAX;
    }
    unit = IdSys.unitPtr(0x11, ID_CLASS_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = num % 10;
    num /= 10;
    unit = IdSys.unitPtr(0x12, ID_CLASS_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = num % 10;
    num = pWork->score;
    for (int j = 0; j < 6; j++) {
        digit[j] = num % 10;
        num /= 10;
    }
    is_on = false;
    for (i = 5; i >= 0; i--) {
        unit = IdSys.unitPtr(i + 0x21, ID_CLASS_RESULT);
        if (!is_on && digit[i] == 0 && i != 0) {
            unit->be_flag &= ~ID_BE_TRANS;
        } else {
            is_on = true;
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
        }
    }
    num = pWork->cap->getAllCapNum();
    unit = IdSys.unitPtr(0x31, ID_CLASS_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = num % 10;
    num /= 10;
    unit = IdSys.unitPtr(0x32, ID_CLASS_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = num % 10;
    switch (pWork->cap_result) {
    default:
        IdSys.unitPtr(0xFD, ID_CLASS_RESULT)->be_flag &= ~ID_BE_TRANS;
        IdSys.unitPtr(0xFE, ID_CLASS_RESULT)->be_flag &= ~ID_BE_TRANS;
        break;
    case 1:
        IdSys.unitPtr(0xFD, ID_CLASS_RESULT)->be_flag |= ID_BE_TRANS;
        IdSys.unitPtr(0xFE, ID_CLASS_RESULT)->be_flag &= ~ID_BE_TRANS;
        break;
    case 2:
        IdSys.unitPtr(0xFD, ID_CLASS_RESULT)->be_flag &= ~ID_BE_TRANS;
        IdSys.unitPtr(0xFE, ID_CLASS_RESULT)->be_flag |= ID_BE_TRANS;
        break;
    }
    return is_end;
}

void ResultScreen::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
}

static void initNumber()
{
    pWork->number.gameInit(0x80);
    clearNumber();
}

static void clearNumber()
{
    for (int i = 0; i < NUMBER_MAX; i++) {
        pWork->number_time[i] = 0;
    }
    pWork->number.roomInit();
}

static void moveNumber()
{
    for (int i = 0; i < NUMBER_MAX; i++) {
        if (pWork->number_time[i]) {
            pWork->number_time[i]--;
        } else {
            pWork->number_time[i] = 0;
        }
        if (pWork->number_time[i] == 0) {
            pWork->number.kill(0xFF, (ID_CLASS)(ID_CLASS_NUMBER + i));
        }
    }
    pWork->number.move();
    pWork->number.trans();
}

/* Shows points at a place in the room. */
static void setNumber(int num, const Vec& pos)
{
    int no = -1;

    for (int i = 0; i < NUMBER_MAX; i++) {
        if (pWork->number_time[i] == 0) {
            no = i;
            break;
        }
    }
    if (no >= 0) {
        Vec scr;
        int digit[4];
        ID_CLASS id;
        ID_UNIT* unit;
        int rest;
        int zero;

        pWork->number_time[no] = 30;
        id = (ID_CLASS)(ID_CLASS_NUMBER + no);
        pWork->number.set((_ID_FILE_HEADER*)DataAdr(pG->room_data, 33), 0xFF, id, 13, 6, 0);
        unit = pWork->number.unitPtr(0, id);
        GetScreenPos(pos, &scr);
        scr.x = (scr.x - 256.0f) * 1.25f;
        scr.y = (scr.y - 224.0f) * -0.8035714f;
        scr.z = 0.0f;
        unit->pos = scr;
        if (num < 0) {
            pWork->number.unitPtr(0xFE, id)->be_flag &= ~ID_BE_TRANS;
            ID_UNIT* minus = pWork->number.unitPtr(0xFD, id);
            unit->r0 = minus->r0;
            unit->g0 = minus->g0;
            unit->b0 = minus->b0;
            unit->a0 = minus->a0;
            num = -num;
        } else {
            pWork->number.unitPtr(0xFE, id)->be_flag |= ID_BE_TRANS;
        }
        rest = num;
        for (int j = 0; j < 4; j++) {
            digit[j] = rest % 10;
            rest /= 10;
        }
        zero = 0;
        for (int j = 3; j >= 0; j--) {
            if (digit[j] == 0) {
                zero++;
            } else {
                break;
            }
        }
        for (int i = 3; i >= 0; i--) {
            ID_UNIT* column = pWork->number.unitPtr(i + 1, id);

            if (i - zero >= 0) {
                column->anm_flag = 2;
                column->ptn_no = digit[i - zero];
            } else {
                column->be_flag &= ~ID_BE_TRANS;
            }
        }
    }
}

static void effectTask3()
{
    EstSet(NULL, -1, NULL, NULL, 1, 3, 0, EFF_GROUP, NULL, NULL);
    pWork->se = SndCall(6, 14, NULL, 0, 0, NULL);
    for (int i = 0; i < 480; i++) {
        SceSleep(1);
        if (pWork->state != RANGE_PLAY) {
            break;
        }
    }
    SndCall(6, 15, NULL, 0, 0, NULL);
    pWork->task = NULL;
    SceExit();
}

static void effectTask1()
{
    EstSet(NULL, -1, NULL, NULL, 1, 1, 0, EFF_GROUP, NULL, NULL);
    pWork->se = SndCall(6, 16, NULL, 0, 0, NULL);
    for (int i = 0; i < 1200; i++) {
        SceSleep(1);
        if (pWork->state != RANGE_PLAY) {
            break;
        }
    }
    SndCall(6, 17, NULL, 0, 0, NULL);
    pWork->task = NULL;
    SceExit();
}

/* This one brings points. */
static void shipTask()
{
    Vec pos = { 1000.0f, 3000.0f, -25200.0f };

    setNumber(300, pos);
    pWork->score += 300;
    EstSet(NULL, -1, NULL, NULL, 1, 5, 0, EFF_GROUP, NULL, NULL);
    pWork->se = SndCall(6, 18, NULL, 0, 0, NULL);
    for (int i = 0; i < 420; i++) {
        SceSleep(1);
        if (pWork->state != RANGE_PLAY) {
            break;
        }
    }
    SndCall(6, 19, NULL, 0, 0, NULL);
    pWork->task = NULL;
    SceExit();
}

/* Something falls from the sky and bursts among the targets. */
static void effectTask4()
{
    EstSet(NULL, -1, NULL, NULL, 1, 4, 0, EFF_GROUP, NULL, NULL);
    pWork->se = SndCall(6, 20, NULL, 0, 0, NULL);
    SceSleep(90);
    pWork->se = SndCall(6, 21, NULL, 0, 0, NULL);
    SceSleep(30);
    pWork->se = SndCall(6, 24, NULL, 0, 0, NULL);
    SceSleep(60);
    SceSleep(9);
    if (pWork->state == RANGE_PLAY) {
        cObj* obj = ObjMgr.create(cObjMgr::ID_SCR);

        obj->setPos(-3951.0f, 9000.0f, -25337.0f);
        obj->modelInit(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32));
        EstSet(obj, -1, NULL, NULL, 1, 6, 0, 0, obj, NULL);
        SceSleep(1);
        obj->setPos(-3951.0f, 3000.0f, -25337.0f);
        SceSleep(1);
        obj->setPos(-2999.0f, 2000.0f, -22657.0f);
        SceSleep(1);
        obj->setPos(-2055.0f, 1000.0f, -19877.0f);
        SceSleep(1);
        obj->setPos(-1113.0f, 400.0f, -17100.0f);
        EffectEspgenDelete(0, EFF_GROUP, obj);
        EstSet(NULL, -1, &obj->pos, NULL, 1, 7, 0, 0, NULL, NULL);
        QuakeExec(0, 0, 5, 22.0f, 2);
        pWork->se = SndCall(6, 22, NULL, 0, 0, NULL);
        PlWepHitCheck2(NULL, &obj->pos, &obj->pos, WEP_HAND_GRE, 0, 6000.0f);
        SceSleep(1);
        ObjMgr.destroy(obj);
    }
    pWork->task = NULL;
    SceExit();
}

/* The board with the best score */
static void highScoreTask()
{
    SceEventStart(false);
    SceAtSetEnable(7, false);
    CamCtrl.CutCall(4);
    SceSleep(35);
    pWork->screen.highscore(pG->range_score[0]);
    SceSleep(10);
    SndCall(6, 23, NULL, 0, 0, NULL);
    while (!(Key.trg & KEY_OK)) {
        SceSleep(1);
    }
    pWork->screen.quit();
    SceSleep(1);
    CamCtrl.Comeback(0);
    SceAtSetEnable(7, true);
    SceEventEnd(0);
    SceExit();
}

void R22C_WORK::itemCheck()
{
    pWork->item_bit = 0;
    if (ItemMgr.num(ITEM_BOTTLE_CAPS)) {
        pWork->item_bit |= 0x80000000;
        for (int i = 0; i < CAP_MAX; i++) {
            if (ItemMgr.num(ITEM_CAP + i)) {
                pWork->item_bit |= 1 << i;
            }
        }
    }
    if (ItemMgr.num(ITEM_FILE_TARGET_PRACTICE)) {
        pWork->item_bit |= 0x40000000;
    }
}

void R22C_WORK::itemCopy()
{
    if (pWork->item_bit & 0x80000000) {
        ItemMgr.get(ITEM_BOTTLE_CAPS, 0);
    }
    for (int i = 0; i < CAP_MAX; i++) {
        if (pWork->item_bit & (1 << i)) {
            ItemMgr.get(ITEM_CAP + i, 1);
        }
    }
    if (pWork->item_bit & 0x40000000) {
        ItemMgr.get(ITEM_FILE_TARGET_PRACTICE, 0);
    }
}

static void giveUpTask()
{
    SceMesSet(18, 0x200, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        SceAtSetEnable(10, false);
        SndCall(0, 4, NULL, 0, 0, NULL);
        RMF_ON(RMF_GIVEN_UP);
        downAll();
        stopEffect();
        pWork->time = 0;
        pWork->step = 0;
        pWork->state = RANGE_END;
        break;
    case -1:
    case 0:
    case 2:
    default:
        SndCall(0, 5, NULL, 0, 0, NULL);
        break;
    }
    SceExit();
}

static void downAshley()
{
    for (cEm* em = EmMgr.active; em; em = (cEm*)em->next) {
        if (em->id == 0x3E && em->type == 4) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
        }
    }
}

/* Ashley waits behind the player. */
static void ashleyTask()
{
    SceSleep(1);
    if (pSUB) {
        SubCharCtrl(SCC_MODE_STAY, 1);
        setPosAng(pSUB, -1600.0f, 0.0f, -270.0f, 3.0f);
        pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_1);
        for (;;) {
            pSUB->setPos(-1600.0f, 0.0f, -270.0f);
            pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_1);
            SceSleep(1);
        }
    }
    SceExit();
}

static void leaveTask()
{
    u32 no;

    if (RMF_CK(RMF_WEAPON_LENT)) {
        SceAtSetEnable(2, false);
        askReturnWeapon();
        if (!isMerchantAlive()) {
            SceAtSetEnable(1, false);
        }
        SceAtSetEnable(2, true);
        SceExit();
    }
    switch (pG->room_no_old) {
    case 0x204:
    default:
        no = 3;
        break;
    case 0x211:
        no = 4;
        break;
    case 0x220:
        no = 5;
        break;
    case 0x305:
        no = 6;
        break;
    case 0x31D:
        no = 8;
        break;
    }
    SceAtExecute(no);
    SceExit();
}

static void askReturnWeapon()
{
    SceMesSet(13, 0x200, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        SndCall(0, 4, NULL, 0, 0, NULL);
        returnWeapon();
        break;
    case -1:
    case 0:
    case 2:
    default:
        SndCall(0, 5, NULL, 0, 0, NULL);
        break;
    }
}

void cCap::clear()
{
    for (int i = 0; i < CAP_MAX; i++) {
        num_[i] = 0;
    }
}

/* no: 1 to 24 */
int cCap::num(int no)
{
    if (no < 1 || no > CAP_MAX) {
        no = 1;
    }
    return ItemMgr.num(ITEM_CAP - 1 + no) + num_[no - 1];
}

/* What does the player win? 1 = the rare cap of this game */
int cCap::check()
{
    int score_cap = isEnglishUS() ? 3000 : 1000;
    int no = 0;
    int score_rare = isEnglishUS() ? 4000 : 3500;
    int is_rare = 0;

    switch (pWork->game) {
    case GAME_A:
    default:
        if (num(21) == 0 && (pWork->score >= score_rare || (pWork->hit_num >= TARGET_MAX && pWork->miss_hit == 0))) {
            no = 21;
            is_rare = 1;
        } else if (pWork->score >= score_cap) {
            no = selectCapRand(1, 2, 3, 4, 5);
        }
        break;
    case GAME_B:
        if (num(22) == 0 && (pWork->score >= score_rare || (pWork->hit_num >= TARGET_MAX && pWork->miss_hit == 0))) {
            no = 22;
            is_rare = 1;
        } else if (pWork->score >= score_cap) {
            no = selectCapRand(6, 7, 8, 9, 10);
        }
        break;
    case GAME_C:
        if (num(23) == 0 && (pWork->score >= score_rare || (pWork->hit_num >= TARGET_MAX && pWork->miss_hit == 0))) {
            no = 23;
            is_rare = 1;
        } else if (pWork->score >= score_cap) {
            no = selectCapRand(11, 12, 13, 14, 15);
        }
        break;
    case GAME_D:
        if (num(24) == 0 && (pWork->score >= score_rare || (pWork->hit_num >= TARGET_MAX && pWork->miss_hit == 0))) {
            no = 24;
            is_rare = 1;
        } else if (pWork->score >= score_cap) {
            no = selectCapRand(16, 17, 18, 19, 20);
        }
        break;
    }
    if (no) {
        num_[no - 1]++;
        switch (no) {
        default:
            if (pWork->cap_result == 0) {
                pWork->cap_result = 1;
            }
            break;
        case 21:
        case 22:
        case 23:
        case 24:
            pWork->cap_result = 2;
            break;
        }
    }
    return is_rare;
}

/* One of five that the player does not have, 0 = he has all */
int cCap::selectCapRand(int no0, int no1, int no2, int no3, int no4)
{
    int tbl[CAP_ROW] = { no0, no1, no2, no3, no4 };
    u8 start = Rnd() % CAP_ROW;

    for (int i = 0; i < CAP_ROW; i++) {
        int no = tbl[(start + i) % CAP_ROW] - 1;

        if (ItemMgr.num(ITEM_CAP + no) == 0 && num_[no] == 0) {
            return tbl[(start + i) % CAP_ROW];
        }
    }
    return 0;
}

int cCap::getCapNum(int game)
{
    int first;
    int i;
    int count;

    switch (game) {
    case GAME_A:
    default:
        first = 1;
        break;
    case GAME_B:
        first = 6;
        break;
    case GAME_C:
        first = 11;
        break;
    case GAME_D:
        first = 16;
        break;
    }
    for (i = first, count = 0; i < first + CAP_ROW; i++) {
        if (num(i)) {
            count++;
        }
    }
    return count;
}

int cCap::checkAllCap(int game)
{
    int no;

    if (getCapNum(game) != CAP_ROW) {
        return 0;
    }
    switch (game) {
    case GAME_A:
    default:
        no = 21;
        break;
    case GAME_B:
        no = 22;
        break;
    case GAME_C:
        no = 23;
        break;
    case GAME_D:
        no = 24;
        break;
    }
    return num(no) != 0;
}

int cCap::receiveItem()
{
    int i;
    int count;

    for (i = 0, count = 0; i < CAP_MAX; i++) {
        if (num_[i]) {
            ItemMgr.get(ITEM_CAP + i, num_[i]);
            count += num_[i];
            num_[i] = 0;
        }
    }
    return count;
}

int cCap::getAllCapNum()
{
    int i;
    int count;

    for (i = 0, count = 0; i < CAP_MAX; i++) {
        count += num_[i];
    }
    return count;
}
