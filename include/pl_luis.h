#ifndef PL_LUIS_H
#define PL_LUIS_H

#include "types.h"
#include "em.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "vec.h"

class cEmRack;
class cModelInfo;
class cSubLuis;

/* What he says: the sound and the subtitle */
class cVoice {
public:
    u8 on;                           /* 0x00 */
    int time;                        /* 0x04: until the subtitle goes away */
    u32 se;                          /* 0x08 */

    cVoice();
    void set(int mes, u16 se_no, int time);
    void move();
};

/* What he sees */
class cAnalysis {
public:
    cSubLuis* em;                    /* 0x00 */
    float field_0x04;                /* 0x04 */
    float pl_dist;                   /* 0x08 */
    int count;                       /* 0x0C */
    s8 danger;                       /* 0x10: how long he has been in danger, below 0 = in safety */
    cEm* target;                     /* 0x14 */
    float target_dist;               /* 0x18 */
    cFlag8 flag;                     /* 0x1C: 0x2 = he is aimed at, 0x4 = crouches, 0x8 = has an item, 0x10 = must avoid, 0x80 = the shelf */

    void init(cEm*);
    void move();
    int aimCheck();
};

/* What his body does */
class cRoutine {
public:
    enum TYPE {
        TYPE_STAY, TYPE_DAMAGE, TYPE_2, TYPE_3, TYPE_4, TYPE_WALK, TYPE_RUN, TYPE_TURN, TYPE_TURN180,
        TYPE_WEP_READY, TYPE_WEP_SET, TYPE_WEP_FIRE, TYPE_WEP_DOWN, TYPE_THROW_ITEM, TYPE_DOWN, TYPE_AVOID, TYPE_UP
    };

    cSubLuis* em;                    /* 0x00 */
    cMot3 mot;                       /* 0x10 */
    float elevation;                 /* 0x120: of what he aims at */
    u8 field_0x124[0x4];             /* 0x124 */
    int level;                       /* 0x128: only a type of the same or a higher level replaces this one */
    u8 r_no_old[3];                  /* 0x12C */
    u32 flag;                        /* 0x130: 0x1 = at its end */
    cVoice voice;                    /* 0x134 */
    u8 shot_num;                     /* 0x140 */
    int kind;                        /* 0x144: of the damage, or the side of a turn */
    int time;                        /* 0x148: of a turn; what he says when he is hit */
    u8 field_0x14c[0x8];             /* 0x14C */
    float range;                     /* 0x154: this near to pos is there */
    u8 field_0x158[0x18];            /* 0x158 */
    Vec pos;                         /* 0x170: where he goes */
    cEm* target;                     /* 0x180 */
    int miss_num;                    /* 0x184: the targets that he has lost */

    void init(cEm*);
    int move();
    void moveFootwork();
    void moveDamage();
    void moveDie();
    void moveEvent();
    void moveWalk();
    void moveRun();
    void moveWepReady();
    void moveWepSet();
    void moveWepFire();
    void moveWepDown();
    void moveThrowItem();
    void setItem();
    void moveDown();
    void moveUp();
    void moveBlast();
    void moveAvoid();
    void moveTurn();
    void moveTurn180();
    int set(TYPE);
    void end();
    int eor();
    void shot();
    int setNo(int no, int lv);
};

/* What he wants to do */
class cAction {
public:
    enum TYPE {
        TYPE_WAIT, TYPE_ATTACK, TYPE_CHASE_PL, TYPE_GO_2F, TYPE_ATTACK_PL, TYPE_DAMAGE, TYPE_EVENT,
        TYPE_GIVE_ITEM, TYPE_DOWN, TYPE_UP, TYPE_AVOID, TYPE_11C_BEGIN, TYPE_ESC_RACK
    };

    cEm* em;                         /* 0x00 */
    TYPE now;                        /* 0x04 */
    TYPE type;                       /* 0x08 */
    u8 step[3];                      /* 0x0C */
    u32 time;                        /* 0x10 */
    u8 field_0x14[0xc];              /* 0x14 */
    cFlag8 flag;                     /* 0x20: of the first look at the room: 0x1 = begun, 0x2 = done */

    int ckType(TYPE t) { return now == t; }

    void init(cEm*);
    void move(cAnalysis&, cRoutine&);
    void moveAttack(cAnalysis&, cRoutine&);
    void moveGo2F(cAnalysis&, cRoutine&);
    void moveAttackPl(cAnalysis&, cRoutine&);
    void moveGiveItem(cAnalysis&, cRoutine&);
    void moveDown(cAnalysis&, cRoutine&);
    void moveUp(cAnalysis&, cRoutine&);
    void moveAvoid(cAnalysis&, cRoutine&);
    void move11cBegin(cAnalysis&, cRoutine&);
    void moveEscRack(cAnalysis&, cRoutine&);
    void moveChasePl(cAnalysis&, cRoutine&);
    void set(TYPE);
    int chasePlAreaCheck();
};

/* Luis as the partner */
class cSubLuis : public cEm {
public:
    cSubLuis* self;                  /* 0x4D0: he himself */
    u8 field_0x4d4[0x2c];            /* 0x4D4 */
    cRoutine routine;                /* 0x500 */
    cAction action;                  /* 0x690 */
    cAnalysis analysis;              /* 0x6B4 */
    void (*em_func)();               /* 0x6D4: moves him while an enemy holds him */
    cObjWep* wep;                    /* 0x6D8 */
    cFlag8 flag;                     /* 0x6DC: 0x1 = hit, 0x2 = angry, 0x4 = has come down, 0x8 = the head is turned, 0x40 = an enemy holds him */
    int thank_time;                  /* 0x6E0: until he thanks for the help */
    YARARE_INFO parts_yarare[10];    /* 0x6F0 */
    u8 field_0x970[0x4];             /* 0x970 */
    cModelInfo* face;                /* 0x974 */
    u16 pl_life_old;                 /* 0x978 */
    u8 patience;                     /* 0x97A: how often the player may hit him */
    u8 pl_hit_time;                  /* 0x97B: since the player was hit */
    cEmRack* rack[3];                /* 0x97C */
    float neck_ang;                  /* 0x988 */

    cSubLuis();
    virtual ~cSubLuis();
    virtual void move();
    virtual void endDamage();
    void setEmFunc(void (*func)())
    {
        em_func = func;
        flag.on(0x40);
    }

    void init();
    void modelSet();
    void setFace(u8);
    void think();
    int rackCheck();
    void seqSeCtrl();
    int damageCheck();
    void equipWeapon();
    void endActionLuis();
    void moveEye();
    void neckSet(float, float);
    void neckMove();
};

/* The ammunition and the herbs that he throws to the player */
class cObjLuisItem : public cObj {
public:
    int time;                        /* 0x3F0 */
    Vec speed;                       /* 0x400 */
    Vec accel;                       /* 0x410 */

    virtual void move();

    void init(tagVec* pos, float ang);
};

/* The flag of room 11c that Luis sets when the player has shot him too often: he shoots back, and the room ends the fight. */
enum R11C_LUIS_FLAG {
    RMF_LUIS_ANGRY = 2
};

#endif
