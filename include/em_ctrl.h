#ifndef EM_CTRL_H
#define EM_CTRL_H

#include "types.h"
#include "vec.h"
#include "em_wrap.h"

/* A place on the way of an enemy */
struct TarWork {
    Vec pos;                         /* 0x00 */
    u32 mode;                        /* 0x10: how he goes there, see cEmWrap::setGoto */
    /* size 0x20 */
};

/* Leads an enemy over a list of places. */
class cEmControl {
public:
    int num;                         /* 0x000 */
    int now;                         /* 0x004 */
    int old;                         /* 0x008 */
    TarWork target[16];              /* 0x010 */
    cEmWrap em;                      /* 0x210 */
    int on;                          /* 0x21C */
    /* size 0x220 */

    bool SetControl(int no, tagVec* pos, int num, bool);
    bool SetControl(int no, TarWork* tbl, int num, bool);
    void SetTargetPos(tagVec* pos, int num);
    void SetTargetTbl(TarWork* tbl, int num);
    void EndControl();
};

/* He goes round until he finds the player. */
class cEmPatrol : public cEmControl {
public:
    bool SetPatrol(int no, tagVec* pos, int num, u8 level, bool);
    static void TaskMove(cEmPatrol* patrol);
};

/* He runs along the places once. */
class cEmRouteRun : public cEmControl {
public:
    bool SetRouteRun(int no, tagVec* pos, int num, u8 level, bool);
    bool SetRouteRun2(int no, tagVec* pos, int num, u8 level, bool);
    static void TaskMove(cEmRouteRun* run);
    static void TaskMove2(cEmRouteRun* run);
};

/* He guards a place as long as a function says so, else he attacks. */
class cEmGuard : public cEmControl {
public:
    float ang;                       /* 0x220: where he looks */
    int step;                        /* 0x224 */
    float guard_r;                   /* 0x228: his own one, for the attack */
    int attack;                      /* 0x22C */
    u8 field_0x230[0x4];             /* 0x230 */
    int field_0x234;                 /* 0x234 */
    bool (*func)(cEmWrap*);          /* 0x238 */
    /* size 0x240 */

    bool SetGuard(int no, tagVec* pos, int num, float ang, bool (*func)(cEmWrap*), u8 level, bool);
    static void TaskMove(cEmGuard* guard);
};

/* He goes along the places once, to each in its own way. */
class cEmRouteExec : public cEmControl {
public:
    bool SetRouteExec(int no, TarWork* tbl, int num, u8 level, bool);
    static void TaskMove(cEmRouteExec* route);
};

/* A number that goes round between two limits */
#define ROUND_LIMIT(x, min, max) ((x) < (min) ? (max) : ((max) < (x) ? (min) : (x)))

#endif
