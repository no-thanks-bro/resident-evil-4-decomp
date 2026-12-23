#ifndef EM_H
#define EM_H

#include "types.h"
#include "wep_no.h"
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

/* cEm::id of the things of a room that are made like enemies. Below 0x10 is the player and who goes with
   him, from 0x10 to 0x4F an enemy: the number of his module. */
enum EM_ID {
    EM_ID_OBJ = 0x50,
    EM_ID_DOOR,
    EM_ID_WEP,
    EM_ID_BOX,
    EM_ID_RACK = 0x55,
    EM_ID_WINDOW,
    EM_ID_TORCH,
    EM_ID_BARREL,
    EM_ID_TREE,
    EM_ID_ROCK,
    EM_ID_SWITCH,
    EM_ID_ITEM,
    EM_ID_HIT,
    EM_ID_BARRED,
    EM_ID_MINE,
    EM_ID_SHIELD,
    EM_ID_BAR
};

class cDmgInfo {
public:
    Vec pos;                         /* 0x00 */
    float dist2;                     /* 0x10: square of the distance of the shot, YARARE_INFO::dist2 */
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

/* A hit with one of these weapons does nothing to a thing of the room. */
#define IS_NO_DAMAGE_TO_THINGS(kind)                                                              \
    ((kind) == WEP_KICK || (kind) == WEP_GRE_FIRE || (kind) == WEP_GRE_LIGHT ||                   \
     (kind) == WEP_KLAUSER_GRE_LIGHT || (kind) == WEP_MINE || (kind) == WEP_EGG ||                 \
     (kind) == WEP_EGG_BROWN || (kind) == WEP_EGG_GOLD)

class cEm : public cModel {
public:
    YARARE_INFO yarare;              /* 0x3E0: the first part of its body that can be hit */
    cDmgInfo dmg_info;               /* 0x420 */
    Vec target;                      /* 0x440 */
    Vec catch_ofs;                   /* 0x450: how far it still has to go to its place when it holds somebody */
    Vec catch_pos;                   /* 0x460: where it stands while it holds somebody */
    Vec carry_move;                  /* 0x470: how far the thing it stands on has moved */
    u32* motion_data;                /* 0x480: a data file with its motions */
    u32* org_motion_data;            /* 0x484: its own one, while motion_data is that of an enemy who holds it */
    void (*scenario)(cEm*);          /* 0x488: what an event makes it do */
    u8 field_0x48c[0x4];             /* 0x48C */
    cEm* catch_em;                   /* 0x490: who holds it, or whom it holds */
    u32 carry_flag;                  /* 0x494: 1 = carry_move is valid */
    float pl_dist;                   /* 0x498: square of the distance to the player, without the height */
    float sub_dist;                  /* 0x49C: the same to the partner */
    float catch_ang;                 /* 0x4A0: how far it still has to turn, with catch_ofs */
    float guard_r;                   /* 0x4A4: how near somebody has to come */
    s32 status;                      /* 0x4A8 */
    u32 em_flag;                     /* 0x4AC: a meaning of its own for each kind of enemy */
    s16 hp;                          /* 0x4B0 */
    s16 max_hp;                      /* 0x4B2 */
    u16 item_id;                     /* 0x4B4: setItem(): what it leaves behind, 0xFFFF = nothing */
    u16 item_num;                    /* 0x4B6 */
    u16 item_flag_no;                /* 0x4B8 */
    u16 item_room_flag_no;           /* 0x4BA */
    u8 target_kind;                  /* 0x4BC */
    u8 set_no;                       /* 0x4BD: what it does at first */
    u8 field_0x4be[0x2];             /* 0x4BE */
    u8 list_no;                      /* 0x4C0: its line in the list of enemies, 0xFF = none */
    u8 field_0x4c1[0x1];             /* 0x4C1 */
    u8 route_flag;                   /* 0x4C2: 1 = route_near is known in this round, RouteCk() */
    s8 route_point;                  /* 0x4C3: the point it goes to next, -1 = none */
    s8 route_goal;                   /* 0x4C4: the one nearest to its target */
    s8 route_near;                   /* 0x4C5: the one nearest to itself */
    u8 field_0x4c6[0x1];             /* 0x4C6 */
    s8 route_ck;                     /* 0x4C7: 1 = it takes its turn in RouteCk() */
    u8 field_0x4c8[0x2];             /* 0x4C8 */
    u8 character;                    /* 0x4CA: how it behaves */
    s8 item_eff_type;                /* 0x4CB */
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
#define EmMotion(em, no) ((void*)DataAdr((em)->motion_data, no))

/* How far a motion is, 0 to 255: the next one goes on from there. */
#define MotionRate(mot) ((u8)((mot)->seq_frame * 255.0f / (mot)->seq_max_frame))

/* Square of the distance of two points, with and without the height. */
#define SQ_DIST(a, b)                                                                                                  \
    (((a)->x - (b)->x) * ((a)->x - (b)->x) + ((a)->y - (b)->y) * ((a)->y - (b)->y) + ((a)->z - (b)->z) * ((a)->z - (b)->z))
#define SQ_DIST_XZ(a, b) (((a)->x - (b)->x) * ((a)->x - (b)->x) + ((a)->z - (b)->z) * ((a)->z - (b)->z))

#endif
