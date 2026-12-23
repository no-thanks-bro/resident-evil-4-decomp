#ifndef EM_H
#define EM_H

#include "types.h"
#include "libc.h"
#include "main_mem.h"
#include "vec.h"
#include "manager.h"
#include "model.h"
#include "at_check.h"

class cModel;
class cEm;
class cPlayer;
struct tagVec;

enum EM_STATUS {
    EM_STATUS_0, EM_STATUS_1, EM_STATUS_2, EM_STATUS_3, EM_STATUS_4, EM_STATUS_5,
    EM_STATUS_6, EM_STATUS_7, EM_STATUS_8, EM_STATUS_9, EM_STATUS_A, EM_STATUS_B
};

class cDmgInfo {
public:
    Vec pos;                         /* 0x00 */
    float field_0x10;                /* 0x10 */
    YARARE_INFO* yarare;             /* 0x14 ? */
    u8 flag;                         /* 0x18 */
    u8 time;                         /* 0x19 */
    u8 kind;                         /* 0x1A */
    u8 field_0x1b[0x1];              /* 0x1B */
    u8 field_0x1c;                   /* 0x1C ? */
    /* size 0x20 or more */

    cDmgInfo();

    bool isDamage() { return flag != 0 || time != 0; }

    void set(u8 flag, u8 time, u8 kind, tagVec& pos, float, YARARE_INFO*);
    void set(u8 flag, u8 time);
    void clear();
    void move();
};

class cEm : public cModel {
public:
    YARARE_INFO yarare;              /* 0x3E0: the first part of its body that can be hit */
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
    u32* field_0x484;                /* 0x484 */
    s32 field_0x488;                 /* 0x488 ? */
    u8 field_0x48c[0x4];             /* 0x48C */
    cEm* field_0x490;                /* 0x490 */
    u32 field_0x494;                 /* 0x494 */
    float pl_dist;                   /* 0x498: square of the distance to the player, without the height */
    float field_0x49c;               /* 0x49C */
    float field_0x4a0;               /* 0x4A0 */
    float field_0x4a4;               /* 0x4A4 */
    s32 status;                      /* 0x4A8 */
    u32 field_0x4ac;                 /* 0x4AC */
    s16 hp;                          /* 0x4B0 */
    s16 max_hp;                      /* 0x4B2 */
    u16 field_0x4b4;                 /* 0x4B4 */
    u16 field_0x4b6;                 /* 0x4B6 */
    u16 field_0x4b8;                 /* 0x4B8 */
    u16 field_0x4ba;                 /* 0x4BA */
    u8 target_kind;                  /* 0x4BC */
    u8 field_0x4bd;                  /* 0x4BD */
    u8 field_0x4be[0x2];             /* 0x4BE */
    u8 list_no;                      /* 0x4C0: its line in the list of enemies, 0xFF = none */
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
    bool checkStatus(EM_STATUS);
    int initWork();
    void setTarget(u8 kind, float x, float y, float z)
    {
        target_kind = kind;
        target.x = x;
        target.y = y;
        target.z = z;
    }
};

/* The player, the enemies and the things that are made like them. */
class cEmMgr : public cManager<cEm> {
public:
    s32 serial_no;                   /* 0x1C: for the next one that is created */

    cEmMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual void log(char*, ...);
    virtual void destroy(cEm*);
    virtual int construct(cEm*, u32);

    bool arrayAlloc(u32);
    void move();
    int isBattle();
    void destroyAll();
    cEm* getEmPtr(u8 id, cEm* em);

    /* Makes the enemy in the place of p into one of the class T. */
    template <class T> T* cknew(void* p) { return new (p) T; }
};

int IsGanado(int);

extern cEmMgr EmMgr;
/* The player, and who goes with him. */
extern cPlayer* pPL;
extern cPlayer* pSUB;
extern cPlayer* pSUB2;
extern cEm* errEm;
extern void (*EmInitFunc)(cEm*);
extern void (*PlInitFunc)(cEm*);

/* A motion of an enemy's data file. */
#define EmMotion(em, no) ((void*)DataAdr((em)->field_0x480, no))

/* How far a motion is, 0 to 255: the next one goes on from there. */
#define MotionRate(mot) ((u8)((mot)->field_0xd4 * 255.0f / (mot)->field_0xdc))

/* Square of the distance of two points, with and without the height. */
#define SQ_DIST(a, b)                                                                                                  \
    (((a)->x - (b)->x) * ((a)->x - (b)->x) + ((a)->y - (b)->y) * ((a)->y - (b)->y) + ((a)->z - (b)->z) * ((a)->z - (b)->z))
#define SQ_DIST_XZ(a, b) (((a)->x - (b)->x) * ((a)->x - (b)->x) + ((a)->z - (b)->z) * ((a)->z - (b)->z))

#endif
