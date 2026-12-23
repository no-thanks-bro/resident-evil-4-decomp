#ifndef PS2SND_H
#define PS2SND_H

#include "types.h"

class cModel;
struct tagVec;
struct SE_AT;
struct SE_AT_FILE;

/* A piece of music that is read while it plays */
struct SND_STR {
    u8 used;        /* 0x0 */
    u32 id;         /* 0x4 */
    u16 field_0x8;
    u16 field_0xa;
    u32 field_0xc;
};

/* The state of the sound */
struct SND_WORK {
    u8 field_0x00[0x20];
    u32 field_0x20;         /* 0x20: a bit for each block */
    u8 field_0x24[0x20];
    SND_STR str[4];         /* 0x44 */
    u32 bgm_hd_end;         /* 0x84: the music's headers lie in front of it */
    u32 bgm_bd_end;         /* 0x88 */
    u8 field_0x8c[4];
    u32 field_0x90;         /* 0x90 */
    SE_AT_FILE* se_at_file; /* 0x94: the sounds of places in the room */
    SE_AT* se_at;           /* 0x98 */
    u8 field_0x9c[0xD04];
    u32 hd_free;            /* 0xDA0: free memory for headers */
    u32 bd_free;            /* 0xDA4: free sound memory */
    /* size 0xDF0 or less */
};

extern SND_WORK Snd;

/* Where the blocks of sound data lie: 0 to 2 and 7 always, 3 and 4 music, 5 and 6 room, 8 on enemies */
struct SND_MEM {
    u8 field_0x00[0x14];
    u32 hd[14]; /* 0x14 */
    u32 bd[14]; /* 0x4C */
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

extern "C" {
void CseBH4CheckVoiceStatusByGUID();
void Snd_get_sit_adrs();
void Snd_rnd();
}

#endif
