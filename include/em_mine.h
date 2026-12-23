#ifndef EM_MINE_H
#define EM_MINE_H

#include "types.h"
#include "vec.h"
#include "em.h"

struct tagVec;

struct EM_MINE_WORK {
    u32 flag;                        /* 0x00 */
    s32 timer;                       /* 0x04: until the next flash, or until it explodes */
    s32 flash_time;                  /* 0x08: from one flash to the next, gets shorter */
    cEm* parent;                     /* 0x0C: who it sticks to */
    cEm* old_parent;                 /* 0x10 */
    cEm* target;                     /* 0x14: who it flies to */
    u32 parent_parts;                /* 0x18 */
    s32 life_timer;                  /* 0x1C */
    s32 straight_timer;              /* 0x20: how long it flies straight at first */
    u8 field_0x24[0xc];              /* 0x24 */
    Vec speed;                       /* 0x30 */
    Vec fall_speed[3];               /* 0x40: of its three points when it falls */
    float gravity;                   /* 0x70 */
    u8 field_0x74[0xc];              /* 0x74 */
    Vec normal;                      /* 0x80: of the wall it has hit */
    u8 hit_wall;                     /* 0x90 */
    u8 level;                        /* 0x91: of the weapon */
    u8 in_water;                     /* 0x92 */
    u8 est_id;                       /* 0x93: the effect of the explosion */
    u8 est_no;                       /* 0x94 */
    u8 se_type;                      /* 0x95: and its sound */
    u8 se_no;                        /* 0x96 */
    u8 esp_no;                       /* 0x97: the effects that end with the flight */
    u32 wall_effect;                 /* 0x98: 0x1 = the wall has an effect of its own for the explosion */
};

/* What the mine thrower shoots; it sticks where it hits and explodes after a time. */
class cEmMine : public cEm {
public:
    /* field_0x11d */
    enum Type {
        TYPE_NORMAL,
        TYPE_HOMING,
        TYPE_ARROW,
        TYPE_BOMB_ARROW
    };

    EM_MINE_WORK wk;                 /* 0x4D0 */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32);
    void setLost();
    void setBomb();
    void setFall();
};

cEmMine* SetMine(u32, u32, tagVec*, tagVec*, u8);

#endif
