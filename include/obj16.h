#ifndef OBJ16_H
#define OBJ16_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cCtrl;
class cEm;
class cObj;
struct tagVec;

struct OBJ16_WORK {
    u32 flag;                 /* 0x00: 0x1 = it goes even if its enemy lives, 0x2 = it only becomes smaller (Japan) */
    int timer;                /* 0x04 */
    int timer2;               /* 0x08 */
    int field_0x0c;           /* 0x0C */
    cEm* em;                  /* 0x10: the enemy it belongs to */
    cEm* parent;              /* 0x14: what it hangs on: the enemy, or for type 1 another cObj16 */
    int parts_no;             /* 0x18: the part of the parent */
    int voice_wait;           /* 0x1C */
    int voice;                /* 0x20 */
    int lost_wait;            /* 0x24: until it becomes smaller and goes */
    int field_0x28;           /* 0x28 */
    int die_eff_wait;         /* 0x2C */
    int eff_wait;             /* 0x30 */
    float neck_ang;           /* 0x34: how far it has turned to its target */
    void* motion[11];         /* 0x38 */
    void* pl_motion;          /* 0x64: of the player when it has hit him */
    void* pl_seq;             /* 0x68 */
    int field_0x6c;           /* 0x6C */
    s16 atk_wait;             /* 0x70 */
    u8 field_0x72;            /* 0x72 */
    u8 field_0x73;            /* 0x73 */
    u8 field_0x74;            /* 0x74 */
    u8 open;                  /* 0x75 */
    s8 field_0x76;            /* 0x76 */
    u8 eff_id;                /* 0x77: the marks of its effects */
    u8 eff_id2;               /* 0x78 */
    u8 field_0x79;            /* 0x79 */
    u8 atk_enable;            /* 0x7A */
    u8 atk_hit;               /* 0x7B */
    Vec scale;                /* 0x80: the size it grows to */
    cCtrl* ctrl;              /* 0x90 */
};

/* The parasite that comes out of the neck of an enemy. */
class cObj16 : public cObj {
public:
    OBJ16_WORK wk;                   /* 0x3F0 */
    u8 field_0x490[0x20];            /* 0x490 */
    s16 field_0x4b0;                 /* 0x4B0 ? */
    /* size 0x4C0 or more */

    virtual void move();

    void setScale(tagVec*);
    void setDieEff();
    void clearLostWait();
    void clearLostJpn();
    void setLostWait(int);
    void setMotData(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
    void setPlDmgMot(u32, u32);
    void setAtk(u8);
    void setCritical();
    void setDamage();
    int ckAtkEnable();
    void setBurn();
    int ckAtkHit();
};

cObj* SetObj16(u32, u32, cEm*, cEm*, u32, u32, tagVec*, tagVec*);
void MotSetObj16(cObj*, u32, u32, u32);

#endif
