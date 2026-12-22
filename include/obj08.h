#ifndef OBJ08_H
#define OBJ08_H

#include "types.h"
#include "vec.h"
#include "obj.h"

struct ATK_INFO;
class cEm;
class cObj;
struct tagVec;

struct OBJ08_WORK {
    u32 flag;           /* 0x00: 0x1 = new motion, 0x2 = has a motion, 0x8 = turns, 0x10 = hits enemies, 0x20 = hits the player */
    void* motion;       /* 0x04 */
    u16 motion_flag;    /* 0x08 */
    Vec ang_speed;      /* 0x10 */
    Vec speed;          /* 0x20 */
    float gravity;      /* 0x30 */
    float size;         /* 0x34 */
    cEm* em;            /* 0x38: who has thrown it */
    int time;           /* 0x3C: how long it still flies */
    ATK_INFO* atk;      /* 0x40 */
    u32 weapon;         /* 0x44 */
    u32 est_fly;        /* 0x48: effects; the numbers in them at 0x58 */
    u32 est_wall;       /* 0x4C */
    u32 est_floor;      /* 0x50 */
    u32 est_hit;        /* 0x54 */
    u32 est_fly_no;     /* 0x58 */
    u32 est_wall_no;    /* 0x5C */
    u32 est_floor_no;   /* 0x60 */
    u32 est_hit_no;     /* 0x64 */
    u16 se_type;        /* 0x68: 0xFFFF = none */
    u16 se_no;          /* 0x6A */
    u8 est_parent;      /* 0x6C: the effect of a hit belongs to the enemy */
};

/* Something that an enemy throws or shoots. */
class cObj08 : public cObj {
public:
    OBJ08_WORK wk; /* 0x3F0 */

    virtual void move();
};

cObj* SetObj08(cEm*, u32, u32, tagVec*, tagVec*, u32, ATK_INFO*);
void SetObj08Spd(cObj*, tagVec*, float, float, int);
void SetObj08Est(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u8);
void SetObj08Se(cObj*, u16, u16);

#endif
