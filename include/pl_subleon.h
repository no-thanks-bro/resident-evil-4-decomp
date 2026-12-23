#ifndef PL_SUBLEON_H
#define PL_SUBLEON_H

#include "types.h"
#include "em.h"
#include "obj_wep.h"
#include "pl_class.h"
#include "vec.h"

class cSubSubLeon;

/* What he sees */
class cAnalysisLeon {
public:
    cSubSubLeon* em;                 /* 0x00 */
    float field_0x04;                /* 0x04 */
    float pl_dist;                   /* 0x08 */
    int count;                       /* 0x0C */
    s8 danger;                       /* 0x10: how long he has been in danger, below 0 = in safety */
    cEm* target;                     /* 0x14 */
    float target_dist;               /* 0x18 */
    cFlag8 flag;                     /* 0x1C */

    void init(cEm*);
    void move();
};

/* What his body does */
class cRoutineLeon {
public:
    enum TYPE {
        TYPE_STAY, TYPE_DAMAGE, TYPE_2, TYPE_3, TYPE_4, TYPE_WALK, TYPE_RUN, TYPE_TURN180, TYPE_WEP_READY,
        TYPE_WEP_SET, TYPE_WEP_FIRE, TYPE_WEP_DOWN
    };

    cSubSubLeon* em;                 /* 0x00 */
    cMot3 mot;                       /* 0x10 */
    float elevation;                 /* 0x120: of what he aims at */
    u8 field_0x124[0x4];             /* 0x124 */
    int level;                       /* 0x128: only a type of the same or a higher level replaces this one */
    u8 r_no_old[3];                  /* 0x12C */
    u32 flag;                        /* 0x130: 0x1 = at its end */
    u8 shot_num;                     /* 0x134 */
    s8 fire_num;                     /* 0x135: the shots that are left */
    int kind;                        /* 0x138: of the damage */
    int time;                        /* 0x13C */
    u8 field_0x140[0x8];             /* 0x140 */
    float range;                     /* 0x148: this near to pos is there */
    u8 field_0x14c[0x14];            /* 0x14C */
    Vec pos;                         /* 0x160: where he goes */
    cEm* target;                     /* 0x170 */
    int miss_num;                    /* 0x174: the targets that he has lost */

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
    void moveTurn180();
    int set(TYPE);
    void end();
    int eor();
    void shot();
    int setNo(u8 no, int lv);
};

/* What he wants to do */
class cActionLeon {
public:
    enum TYPE { TYPE_WAIT, TYPE_ATTACK, TYPE_GO_2F, TYPE_DAMAGE, TYPE_EVENT };

    cEm* em;                         /* 0x00 */
    TYPE now;                        /* 0x04 */
    TYPE type;                       /* 0x08 */
    u8 step[3];                      /* 0x0C */
    u32 time;                        /* 0x10 */
    u8 field_0x14[0xc];              /* 0x14 */
    cFlag8 flag;                     /* 0x20 */

    int ckType(TYPE t) { return now == t; }

    void init(cEm*);
    void move(cAnalysisLeon&, cRoutineLeon&);
    void moveAttack(cAnalysisLeon&, cRoutineLeon&);
    void moveGo2F(cAnalysisLeon&, cRoutineLeon&);
    void set(TYPE);
};

/* Leon as the partner */
class cSubSubLeon : public cEm {
public:
    cSubSubLeon* field_0x4d0;        /* 0x4D0: he himself */
    u8 field_0x4d4[0x2c];            /* 0x4D4 */
    cRoutineLeon routine;                /* 0x500 */
    cActionLeon action;                  /* 0x680 */
    cAnalysisLeon analysis;              /* 0x6A4 */
    void (*field_0x6c4)();           /* 0x6C4: moves him while an enemy holds him */
    cObjWep* wep;                    /* 0x6C8 */
    cFlag8 flag;                     /* 0x6CC: 0x1 = hit, 0x4 = has come up, 0x8 = the head is turned, 0x40 = an enemy holds him */
    int thank_time;                  /* 0x6D0 */
    YARARE_INFO parts_yarare[10];    /* 0x6E0 */
    u8 field_0x960[0x8];             /* 0x960 */
    u16 pl_life_old;                 /* 0x968 */
    u8 patience;                     /* 0x96A */
    u8 pl_hit_time;                  /* 0x96B */
    u8 field_0x96c[0xc];             /* 0x96C */
    int count;                       /* 0x978: the frames since he is here */
    float neck_ang;                  /* 0x97C */

    cSubSubLeon();
    virtual ~cSubSubLeon();
    virtual void move();
    virtual void endDamage();
    void setEmFunc(void (*func)())
    {
        field_0x6c4 = func;
        flag.on(0x40);
    }

    void init();
    void modelSet();
    void setFace(u8);
    void think();
    void seqSeCtrl();
    int damageCheck();
    void equipWeapon();
    void endActionLeon();
    void moveEye();
    void neckSet(float, float);
    void neckMove();
};

#endif
