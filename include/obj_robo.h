#ifndef OBJ_ROBO_H
#define OBJ_ROBO_H

#include "types.h"
#include "obj.h"

class cSat;
class cEmHit;
class cModel;
struct tagVec;

struct ROBO_WORK {
    s8 mode;           /* 0x00: the number of its function R0... */
    s8 step;           /* 0x01 */
    u8 field_0x02[6]; /* 0x02 */
    u32 button;        /* 0x08: what the player has to press at the next pillar */
    cSat* sat[2];      /* 0x0C: the hit models of its two hands, on which one can stand, */
    cSat* eat[2];      /* 0x14: and the same for shots */
    cEmHit* hit[14];   /* 0x1C: what can be shot at; the last two are the switches */
    cSat* body_eat;    /* 0x54 */
    cModel* smd[2];    /* 0x58 */
    float speed;       /* 0x60 */
    int timer;         /* 0x64 */
    int break_time[6]; /* 0x68: how long each piece of the bridge has been falling */
    float break_x;     /* 0x80: up to here the bridge is broken */
    int door_timer;    /* 0x84 */
};

/* The giant statue that walks after the player. */
class cObjRobo : public cObj {
public:
    ROBO_WORK wk; /* 0x3F0 */

    virtual void move();

    void SetBeginEvent(u32);
    void SetEndEvent(u32);
    static void R0Init(cObjRobo*);
    static void R0WaitGondola(cObjRobo*);
    static void R0WalkPassage(cObjRobo*);
    static void R0WaitDoor(cObjRobo*);
    static void R0WalkBridge(cObjRobo*);
    static void R0WaitBreak(cObjRobo*);
    static void R0WaitDie(cObjRobo*);
    static void R0Event(cObjRobo*);
    void WalkSequence(cObjRobo*, bool);
    static void TaskSwitchFront(cObjRobo*);
    static void TaskSwitchBack(cObjRobo*);
    int WalkHitCk(cObjRobo*);
    void SatMove(cObjRobo*, tagVec*, u32);
    int SatMoveSub(cModel*, tagVec*, tagVec*);
};

cObjRobo* SetObjRobo(u32 model, u32 tpl, tagVec* pos, tagVec* ang);

/* The flags of r226 that the statue sets or reads as well: one of the saved game, and those that hold until the player leaves */
enum R226_ROBO_SAVE_FLAG {
    RSF_AMBUSH_DONE = 9
};
enum R226_ROBO_ROOM_FLAG {
    RMF_LEVER_FRONT_MOVES = 0,
    RMF_LEVER_BACK_MOVES = 1,
    RMF_ROBO_AT_DOOR = 15,
    RMF_LEVER_FRONT_ON = 16,
    RMF_LEVER_BACK_ON = 17,
    RMF_BRIDGE_BREAKS = 18,          /* one for each of the six pieces of the bridge */
    RMF_BRIDGE_FALLEN = 24,          /* the same a moment later: it does not carry the player any more */
    RMF_PL_CRUSHED = 32
};

#endif
