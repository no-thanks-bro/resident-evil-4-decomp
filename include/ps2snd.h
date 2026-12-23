#ifndef PS2SND_H
#define PS2SND_H

#include "types.h"
#include "vec.h"

class cModel;
struct tagVec;
struct SE_AT;
struct SE_AT_FILE;

/* A piece of music of the sequencer; one for each of the two banks 3 and 4 */
struct SND_SEQ {
    u8 used;    /* 0x0 */
    u8 stop;    /* 0x1: it was stopped */
    s8 vol;     /* 0x2 */
    s8 vol_def; /* 0x3: the volume it has by itself */
    u32 seq_no; /* 0x4 */
    s16 no;     /* 0x8 */
    u8 field_0xa[2];
    u8 mute;    /* 0xC: the volume of before, 0 = not mute */
    u8 field_0xd;
    s8 vol_to;  /* 0xE: where the volume goes */
    s8 vol_add; /* 0xF: by how much in a frame, 0 = it is there */
};

/* A piece of music or a sound that is read while it plays */
struct SND_STR {
    u8 used;    /* 0x0 */
    u8 stop;    /* 0x1: it was stopped or is silent */
    s8 vol;     /* 0x2 */
    s8 vol_def; /* 0x3 */
    u32 id;     /* 0x4: the player, an index of adxcs */
    s16 no;     /* 0x8 */
    u16 type;   /* 0xA: 0 = music, 1 = the others */
    u32 field_0xc;
};

/* A sound whose volume, direction and pitch are calculated while it plays */
struct SND_SE {
    u8 flag;       /* 0x00: 0x80 = in use, 0x40 = nothing to do any more */
    s8 vol2_curve; /* 0x01: the curves of the file "STB", -1 = none */
    s8 vol_curve;  /* 0x02 */
    s8 pitch_curve; /* 0x03 */
    s8 field_0x04;
    u8 vol;        /* 0x05 */
    int floor;     /* 0x08: depends on the floor the player stands on */
    int dist;      /* 0x0C: depends on the distance */
    int dir;       /* 0x10: depends on the direction */
    u16 blk;       /* 0x14 */
    u16 no;        /* 0x16 */
    u32 guid;      /* 0x18 */
    u32 guid2;     /* 0x1C: of the second part */
    Vec pos;       /* 0x20 */
    tagVec* pos_p; /* 0x30: it moves with this */
    cModel* model; /* 0x34: as long as it is there */
    u8 field_0x38[8];
};

/* The sounds an enemy made in this moment */
struct SND_EM_CALL {
    u16 used;
    u16 em;  /* 0x2 */
    u16 cnt; /* 0x4 */
    u16 no;  /* 0x6 */
};

/* The file "STB" of a room: how sounds change with the distance */
struct SND_CURVE_POINT {
    float dist;
    s16 field_0x4;
    s16 val; /* 0x6 */
};

struct SND_CURVE {
    u32 num;
    float scale;              /* 0x4: of the distances */
    SND_CURVE_POINT point[1]; /* 0x8 */
};

struct SND_DIST {
    s8 vol2_curve;
    s8 vol_curve;      /* 0x1 */
    s8 pitch_curve[2]; /* 0x2: mono and stereo, surround */
    s8 field_0x4[2];   /* 0x4 */
};

struct SND_STB {
    u8 field_0x00[0x20];
    s16 reverb;          /* 0x20 */
    u8 field_0x22[0x1E];
    u32 dist[32];        /* 0x40: offsets of SND_DIST */
    u32 vol_curve[32];   /* 0xC0: offsets of SND_CURVE */
    u32 pitch_curve[32]; /* 0x140 */
    u32 curve[32];       /* 0x1C0 */
};

/* The state of the sound */
struct SND_WORK {
    u8 field_0x00[0x20];
    u32 blk_flag[1];        /* 0x20: a bit for each block that is there */
    SND_SEQ seq[2];         /* 0x24 */
    SND_STR str[4];         /* 0x44 */
    u32 bgm_hd_end;         /* 0x84: the music's headers lie in front of it */
    u32 bgm_bd_end;         /* 0x88 */
    u8 bgm_blk[2];          /* 0x8C: which music is in blocks 3 and 4, 0xFF = none */
    u16 door_no;            /* 0x8E */
    u32 field_0x90;         /* 0x90 */
    SE_AT_FILE* se_at_file; /* 0x94: the sounds of places in the room */
    SE_AT* se_at;           /* 0x98 */
    SND_STB* stb;           /* 0x9C */
    SND_SE se[48];          /* 0xA0 */
    SND_EM_CALL em_call[32]; /* 0xCA0 */
    u32 hd_free;            /* 0xDA0: free memory for headers */
    u32 bd_free;            /* 0xDA4: free sound memory */
    u8 em_blk[6];           /* 0xDA8: whose sounds are in blocks 8 to 13, 0xFF = none */
    u32 bgm_tbl[6];         /* 0xDB0: the music of the room, 16 bits for each block */
    u32 str_tbl[6];         /* 0xDC8 */
    u8 str_no[2];           /* 0xDE0 */
    s16 flr_id[2];          /* 0xDE2: the part of the floor that changed the music, -1 = none */
    u8 field_0xde6[0xA];
    /* size 0xDF0 */
};

extern SND_WORK Snd;

/* Which music a room has: a list of rooms, and for each a table of the cases */
struct SND_BGM_FILE {
    u32 data;
    u32 room; /* 0x4 */
};

struct SND_BGM_ITEM {
    u32 no;
    u32 bgm[6]; /* 0x4 */
    u32 str[6]; /* 0x1C */
};

struct SND_BGM_TBL {
    u32 num;
    SND_BGM_ITEM item[1]; /* 0x4 */
};

/* Where the blocks of sound data lie: 0 to 2 and 7 always, 3 and 4 music, 5 and 6 room, 8 on enemies */
struct SND_MEM {
    u8 field_0x00[0x10];
    SND_BGM_FILE* bgm; /* 0x10 */
    u32 hd[14];      /* 0x14 */
    u32 bd[14];      /* 0x4C */
    u8 field_0x84[0x14];
    u32 field_0x98;  /* 0x98: the files of the memory card */
    u32 field_0x9c;  /* 0x9C: behind them */
};

extern SND_MEM SndMem;
extern u32 ARAM_FREE_BASE; /* first address behind the sound data */

int SndGetBgmVol(u16, u16);
int SndSeqVolCalc(s8, s8, int);
void SndInit();
void SndInit2();
void SndBgmTblInit();
void SndDriverInit();
void SndSystemReset();
int EmSeCall(u16, tagVec*, u8, u8, u32, cModel*);
int RoomSeCall(u16, tagVec*, u8, u32, cModel*);
void PlSeCall(u16, tagVec*, u8, u32, cModel*);
void CoreSeCall(u16, tagVec*, u8, u32, cModel*);
void FootSeCall(u16, tagVec*, u8, u32);
int DoorSeCall(u16);
int SndCall(u16, u16, tagVec*, u8, u32, cModel*);
int SndSetDopPitch(u32, short);
int SndStop(u32, int);
void SndSeStopDoor();
void SndBlkStop(u16);
int SndEndCheck(u32);
u32 SndStrReq(int, int, u32, int, int, float);
int SndAdxStrReq(u32, u32, u32, int, int, int);
int SndAdxSetVol(int);
int SndStrReq(u32, int, int, int);
int SndStrStatusCk(int, int, u32);
int SndStrStatusCk(u32, u32);
int SndStrVolSet(int, int, int, int);
int SndStrVolReset(int, int, int);
void SndWatcher();
void nextRoomBgmCheck(u16);
void nextRoomBgmPreCheck(u16);
void SndNextRoomInit();
void SndReadAddrInit();
int SndRoomStartInit();
void SndRoomBgmLoad();
void SndRoomBgmStartCheck(u32);
int SndRoomBgmStart(u8, s8);
void SndRoomBgmStop(u8, int);
int SndRoomBgmVolSet(u8, int, int);
int SndRoomBgmVolReset(u8, int);
int SndRoomBgmMute(u8, bool, s8);
void SndRoomBgmMuteAll(bool, s8);
void SndRoomStrStartCheck();
void SndRoomStrStart(u8, u32, bool);
void SndRoomStrStop(int);
int SndRoomStrVolSet(int, int);
int SndRoomStrVolReset(int);
int SndVolCalc(u8, u8);
int SndSetMasterVol(u32, u8);
void SndSetOutputMode(u32, u8);
void SndAllStop();
void SndAllStopMovie();
void SndAllFadeOut(int);
void SndAllFadeOutDead();
void Snd_se_pause_on2();
void Snd_se_pause_off2();
void SndSePause(u32, short);
void SndSeAbsPause();
void SndSePauseAll(u32);
int SndBgmTblSet(u16, u8);
int SndBgmTblSet2(u16, u8);
void SndBgmTblSetEnable(u32, bool);
void SndBgmTblSetDisable(u32, bool);
void SndSubScreenInit();
void SndSubScreenExit();
void SndEventStrStop(u32);
void SndEventInit();
void SndEventEnd();
int SndEmDataReadCheck(u32);
void SndBlkInit(u32, u32, u32);
void SndSetSBL(u32);
void SndBgmLoad2(u16, u32);
int SndBgmDataReadCheck(u32);
void SndSetReverb();
void SndCseInit();
int SndCseHdAddrInit(u32, u32, u32);
int SndCseBdAddrInit(u32);
void SndCseBdInit(u32, u32);
void SndCseBdInitReq(u32, u32, u32);
void SndAdxInit();
int SndReadcheck();

/* A sound of a block (file "SIT"); a second part may follow */
struct SND_SIT {
    u16 prog;     /* 0x00: the program in the high byte, the note in the low one */
    s8 field_0x02;
    u8 id2;       /* 0x03 */
    u8 priority;  /* 0x04 */
    s8 pan;       /* 0x05: negative = calculated */
    s8 vol;       /* 0x06 */
    s8 attr;      /* 0x07 */
    u8 id1;       /* 0x08 */
    s8 dist;      /* 0x09: SND_STB::dist, negative = none */
    s16 pitch;    /* 0x0A */
    s16 pitch_max; /* 0x0C: a random pitch from one to the other */
    s8 floor_vol; /* 0x0E: percent, on a floor of type 3 */
    u8 field_0x0f;
    u8 kind;      /* 0x10 */
    s8 pan2;      /* 0x11: these two are the ones of the front and back */
    s8 vol2;      /* 0x12 */
    s8 rnd;       /* 0x13: one of the sounds with the same number is taken */
    u8 field_0x14;
    s8 wall_vol;  /* 0x15: percent, behind a wall */
    u16 flag;     /* 0x16: 0x4 = not in surround, 0x2000 = it has a second part */
    u8 field_0x18[4];
    /* size 0x1C */
};

extern "C" {
int CseBH4CheckVoiceStatusByGUID(u32 guid);
SND_SIT* Snd_get_sit_adrs(u16 blk, u16 no);
int Snd_rnd();
}

#endif
