#ifndef EM_H
#define EM_H

#include "types.h"
#include "vec.h"
#include "manager.h"
#include "model.h"
#include "ptr.h"

class cModel;
struct YARARE_INFO;
class cEm;
class cPlayer;
struct tagVec;

enum EM_STATUS {
    EM_STATUS_0, EM_STATUS_1, EM_STATUS_2, EM_STATUS_3, EM_STATUS_4, EM_STATUS_5,
    EM_STATUS_6, EM_STATUS_7, EM_STATUS_8, EM_STATUS_9, EM_STATUS_A, EM_STATUS_B
};

class cEmMgr : public cManager<cEm> {
public:
    s32 field_0x1c;                  /* 0x1C */
    /* size 0x20 or more */

    cEmMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual void log(char*, ...);
    virtual void destroy(cEm*);
    virtual int construct(cEm*, u32);

    int arrayAlloc(u32);
    void move();
    int isBattle();
    void destroyAll();
    cEm* getEmPtr(u8 id, cEm* em);
};

class cDmgInfo {
public:
    Vec pos;                         /* 0x00 */
    float field_0x10;                /* 0x10 */
    YARARE_INFO* yarare;             /* 0x14 ? */
    u8 flag;                         /* 0x18 */
    u8 time;                         /* 0x19 */
    u8 field_0x1a;                   /* 0x1A */
    u8 field_0x1b[0x1];              /* 0x1B */
    u8 field_0x1c;                   /* 0x1C ? */
    /* size 0x20 or more */

    cDmgInfo();

    void set(u8, u8, u8, tagVec&, float, YARARE_INFO*);
    void set(u8, u8);
    void clear();
    void move();
};

class cEm : public cModel {
public:
    u8 field_0x3e0[0x10];            /* 0x3E0 */
    s32 field_0x3f0;                 /* 0x3F0 ? */
    float field_0x3f4;               /* 0x3F4 ? */
    float field_0x3f8;               /* 0x3F8 ? */
    s32 field_0x3fc;                 /* 0x3FC ? */
    float field_0x400;               /* 0x400 ? */
    float field_0x404;               /* 0x404 ? */
    float field_0x408;               /* 0x408 */
    u16 field_0x40c;                 /* 0x40C */
    u8 field_0x40e[0x2];             /* 0x40E */
    s32 field_0x410;                 /* 0x410 ? */
    s32 field_0x414;                 /* 0x414 ? */
    void* field_0x418;               /* 0x418 ? */
    s32 field_0x41c;                 /* 0x41C ? */
    cDmgInfo dmg_info;               /* 0x420 */
    Vec target;                      /* 0x440 */
    s32 field_0x450;                 /* 0x450 ? */
    s32 field_0x454;                 /* 0x454 ? */
    u8 field_0x458;                  /* 0x458 ? */
    u8 field_0x459[0x3];             /* 0x459 */
    s32 field_0x45c;                 /* 0x45C ? */
    Vec field_0x460;                 /* 0x460 */
    Vec field_0x470;                 /* 0x470 */
    u32* field_0x480;                /* 0x480: a data file with its motions */
    void* field_0x484;               /* 0x484 ? */
    s32 field_0x488;                 /* 0x488 ? */
    u8 field_0x48c[0x4];             /* 0x48C */
    cModel* field_0x490;             /* 0x490 */
    u32 field_0x494;                 /* 0x494 */
    float field_0x498;               /* 0x498 */
    float field_0x49c;               /* 0x49C */
    float field_0x4a0;               /* 0x4A0 */
    float field_0x4a4;               /* 0x4A4 */
    s32 status;                      /* 0x4A8 */
    s32 field_0x4ac;                 /* 0x4AC */
    s16 field_0x4b0;                 /* 0x4B0 */
    u16 field_0x4b2;                 /* 0x4B2 ? */
    u16 field_0x4b4;                 /* 0x4B4 */
    u16 field_0x4b6;                 /* 0x4B6 */
    u16 field_0x4b8;                 /* 0x4B8 */
    u16 field_0x4ba;                 /* 0x4BA */
    u8 field_0x4bc;                  /* 0x4BC */
    u8 field_0x4bd;                  /* 0x4BD */
    u8 field_0x4be[0x2];             /* 0x4BE */
    u8 field_0x4c0;                  /* 0x4C0 */
    u8 field_0x4c1[0x1];             /* 0x4C1 */
    u8 field_0x4c2;                  /* 0x4C2 */
    s8 field_0x4c3;                  /* 0x4C3 */
    s8 field_0x4c4;                  /* 0x4C4 */
    s8 field_0x4c5;                  /* 0x4C5 */
    u8 field_0x4c6[0x1];             /* 0x4C6 */
    s8 field_0x4c7;                  /* 0x4C7 */
    u8 field_0x4c8[0x2];             /* 0x4C8 */
    u8 field_0x4ca;                  /* 0x4CA */
    s8 field_0x4cb;                  /* 0x4CB */
    /* size 0x4D0 */

    cEm();
    virtual void move();
    virtual void setItem(u16, u16, u16, u16, s8);
    virtual void setNoItem();
    virtual int checkThrow();

    void setStatus(EM_STATUS);
    void clearStatus(EM_STATUS);
    int checkStatus(EM_STATUS);
    int initWork();
    void setTarget(u8, float, float, float);    // inline
};

int IsGanado(int);

extern cEmMgr EmMgr;
/* The player, and who goes with him. A cPtr has the effect of the plain pointer under optimisation. */
#ifdef __OPTIMIZE__
extern cPtr<cPlayer> pPL;
extern cPtr<cPlayer> pSUB;
#else
extern cPlayer* pPL;
extern cPlayer* pSUB;
#endif
extern void (*EmInitFunc)(cEm*);

#endif
