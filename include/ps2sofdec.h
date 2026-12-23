#ifndef PS2SOFDEC_H
#define PS2SOFDEC_H

#include "types.h"
#include "cri_mw.h"

/* What belongs to a movie that plays */
struct SOFDEC_WORK {
    MWPLY ply;
    u8 field_0x04[0x20];
    MwsfdCrePrm prm;    /* 0x24 */
    int stat;           /* 0x54 */
    MwsfdFrmObj frame;  /* 0x58 */
    void* work;         /* 0xE0 */
    int field_0xe4;     /* 0xE4 */
    int field_0xe8;     /* 0xE8 */
    char name[0x40];    /* 0xEC */
    u16 fno;            /* 0x12C */
    int field_0x130[2]; /* 0x130 */
};

/* cSofdec::flag */
#define SOFDEC_PLAY 0x0001
#define SOFDEC_PAUSE 0x0004
#define SOFDEC_CANCEL 0x0020
#define SOFDEC_KEEP_BLACK 0x0100
#define SOFDEC_NO_TASK 0x0200
#define SOFDEC_DEMO 0x0400  /* in the game, which goes on; no button ends it */
#define SOFDEC_READ_SIZE 0x0800

class cSofdec {
public:
    u32 flag;
    SOFDEC_WORK wk;     /* 0x08 */
    u8 field_0x140[0x120]; /* 0x140 */
    s16 width;          /* 0x260 */
    s16 height;         /* 0x262 */
    int field_0x264;    /* 0x264 */
    u32 stop_flag;      /* 0x268: those of the game, put back at the end */
    u32 disp_flag;      /* 0x26C */
    int work_size;      /* 0x270 */
    u8 heap;            /* 0x274: the heap of before */
    s8 vcnt;            /* 0x275 */
    u16 frame_no;       /* 0x276 */
    u16 frame_num;      /* 0x278 */
    int resized;        /* 0x27C: the screen was made smaller */
    int field_0x280;
    char name[0x20];    /* 0x284 */
    u16 fno;            /* 0x2A4 */
    u8 field_0x2a8[0x18]; /* 0x2A8: the size of the class is known only by what stands behind Sofdec */

    cSofdec() { }
    ~cSofdec() { }

    void initApp();
    int startApp();
    void initSync();
    int appMain();
    void finishMovie();
    int initWork();
    int Initialize(const char*, u32);
    int InitializeName(const char*, u32);
    int initSub(u16, u32);
    int initSubSub(u32);
    int Move();
    static void ThreadMove(cSofdec*);
    void PlayPause(bool);
    void PlayCancel();
    bool isPlay()
    {
        if (flag & 1) {
            return true;
        }
        return false;
    }
    bool isCancel() { return (flag & SOFDEC_CANCEL) != 0; }
    void ResetPlayCancel();
    void DispReset();
    u16 GetFno();
};

extern cSofdec Sofdec;
extern u16 seamlessList[];

void SofdecInit();

#endif
