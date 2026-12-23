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

#define MERC_STAGE_NUM 4
#define MERC_PLAYER_NUM 5

/* What a room gives for the game: numbers of messages and the like. */
struct MERC_ROOM_DATA {
    s32 field_0x00;                  /* 0x00 */
    void* camera_motion;             /* 0x04: of the way the camera flies at the start */
    s32 field_0x08;                  /* 0x08 */
    u32 start_mes;                   /* 0x0C */
    u32 player_mes[MERC_PLAYER_NUM]; /* 0x10: more of it for a player, only the last is used */
    u32 get_mes[MERC_STAGE_NUM];     /* 0x24: what the first good result in a stage gives */
    u32 complete_mes;                /* 0x34: every player has the best rank everywhere */
    u32 extra_mes;                   /* 0x38: at the start, as long as the stage has not given its extra */
    u32 all_extra_mes;               /* 0x3C: at the start after that */
    s32 field_0x40;                  /* 0x40 */
    /* size 0x44 */
};

struct MercSysInitWork {
    Vec pos;                         /* 0x00: where the player starts */
    Vec ang;                         /* 0x10 */
    s32 field_0x20;                  /* 0x20 */
    void* camera_motion;             /* 0x24 */
    s32 field_0x28;                  /* 0x28 */
    u32 start_mes;                   /* 0x2C */
    u32 player_mes[MERC_PLAYER_NUM]; /* 0x30 */
    u32 get_mes[MERC_STAGE_NUM];     /* 0x44 */
    u32 complete_mes;                /* 0x54 */
    u32 extra_mes;                   /* 0x58 */
    u32 all_extra_mes;               /* 0x5C */
    s32 field_0x60;                  /* 0x60 */
    u8 field_0x64[0x1C];             /* 0x64 */
    /* size 0x80 */
};

/* The best of a stage */
struct MERC_BEST {
    u32 point;                       /* 0x00 */
    s32 player;                      /* 0x04 */
    s32 is_new;                      /* 0x08 */
    /* size 0xC */
};

struct MercSysSaveWork {
    MERC_BEST best[MERC_STAGE_NUM];             /* 0x00 */
    s32 rank[MERC_PLAYER_NUM][MERC_STAGE_NUM];  /* 0x30 */
    /* size 0x80 */
};

/* A part of the game that runs over several frames */
struct MERC_STEP {
    u8 active;                       /* 0x00 */
    u8 r_no;                         /* 0x01 */
    u8 count;                        /* 0x02 */
    u8 field_0x03[0x2];              /* 0x03 */
    /* size 0x5 */
};

struct MERC_RESULT_STEP {
    u8 active;                       /* 0x00 */
    u8 r_no;                         /* 0x01 */
    u8 count;                        /* 0x02 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    /* size 0xC */
};

struct MercSysWork {
    u32 score;                       /* 0x00: from here to 0x24 the result */
    s32 time;                        /* 0x04: left, in hundredths of a second */
    s32 max_combo;                   /* 0x08 */
    s32 kill_num;                    /* 0x0C */
    s32 result_player;               /* 0x10 */
    s32 rank;                        /* 0x14: 0 to 5 */
    s32 best_point;                  /* 0x18 */
    s32 best_player;                 /* 0x1C */
    s32 is_new;                      /* 0x20 */
    u32 point;                       /* 0x24 */
    s32 combo;                       /* 0x28: enemies in a row */
    s32 combo_time;                  /* 0x2C: frames left for the next one */
    s32 first_time;                  /* 0x30: the same after the first one */
    s32 field_0x34;                  /* 0x34 */
    s32 frame_kill;                  /* 0x38: enemies of this frame */
    s32 kill_cnt;                    /* 0x3C */
    s32 bonus_cnt;                   /* 0x40: enemies in this bonus time */
    s32 combo_max;                   /* 0x44 */
    s32 add_point;                   /* 0x48: of the combo, comes to the points when it ends */
    s32 disp_add_point;              /* 0x4C: the same while it is on the screen */
    s32 add_time;                    /* 0x50: frames that were picked up */
    s32 bonus_time;                  /* 0x54: frames left in which each enemy gives more */
    s32 snd_id;                      /* 0x58: the sound of the last 30 seconds */
    s32 player;                      /* 0x5C */
    s32 stage;                       /* 0x60 */
    u32 flag[1];                     /* 0x64 */
    cObj* camera_obj;                /* 0x68: carries the camera at the start */
    s32 field_0x6c;                  /* 0x6C */
    u32 str_id;                      /* 0x70: the music */
    MERC_ROOM_DATA room;             /* 0x74 */
    MERC_STEP start_step;            /* 0xB8 */
    MERC_STEP main_step;             /* 0xBD */
    MERC_RESULT_STEP result_step;    /* 0xC4 */
    /* size 0xD0 */
};

/* The pictures on the screen while the game runs */
class MercID {
public:
    u32 tex;                         /* 0x00 */
    _ID_FILE_HEADER* main_id;        /* 0x04 */
    _ID_FILE_HEADER* start_id;       /* 0x08 */
    _ID_FILE_HEADER* time_up_id;     /* 0x0C */
    u32* data;                       /* 0x10 */
    IDSystem id_sys;                 /* 0x14 */
    /* size 0x68 */

    void init(u32);
    void set();
    void kill();
    void dispMissionStart();
    void dispTimeUp();
};

class MercResult {
public:
    u32 tex;                         /* 0x00 */
    _ID_FILE_HEADER* player_id[MERC_PLAYER_NUM]; /* 0x04 */
    _ID_FILE_HEADER* get_id;         /* 0x18 */
    _ID_FILE_HEADER* complete_id;    /* 0x1C */
    u8 field_0x20[0xc];              /* 0x20 */
    u32* data;                       /* 0x2C */
    s8 r_no;                         /* 0x30 */
    s8 count;                        /* 0x31 */
    s8 field_0x32;                   /* 0x32 */
    s8 field_0x33;                   /* 0x33 */
    /* size 0x34 */

    int init(MercSysWork*);
    int move(MercSysWork*);
    void quit();
};

class AdaResult {
public:
    u32 tex;                         /* 0x00 */
    _ID_FILE_HEADER* id;             /* 0x04 */
    u8 field_0x08[0x24];             /* 0x08 */
    u32* data;                       /* 0x2C */
    s8 r_no;                         /* 0x30 */
    s8 count;                        /* 0x31 */
    s8 field_0x32;                   /* 0x32 */
    s8 field_0x33;                   /* 0x33 */
    /* size 0x34 */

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

extern MercSysWork MercSysWk;
extern MercID mercId;

#endif
