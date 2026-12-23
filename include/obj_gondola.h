#ifndef OBJ_GONDOLA_H
#define OBJ_GONDOLA_H

#include "types.h"
#include "obj.h"
#include "vec.h"

struct MOTION_INFO;
class cEm;
class cSat;

struct GONDOLA_WORK {
    u8 field_0x00[4];        /* 0x00 */
    int timer;               /* 0x04: until it falls */
    u8 pl_ride;              /* 0x08 */
    int sub_ride;            /* 0x0C: the partner is on it too */
    int wait;                /* 0x10 */
    u8 field_0x14[0xC];      /* 0x14 */
    Vec field_0x20;          /* 0x20 */
    cEm* ride_em[5];         /* 0x30 */
    cSat* sat[5];            /* 0x44 */
    cSat* eat[5];            /* 0x58 */
    MOTION_INFO* sub_motion; /* 0x6C */
    u32 vib_data;            /* 0x70: motion when it is hit */
    u32 break_data;          /* 0x74: motion when it falls */
};

/* A cabin that hangs on a rope and carries the player and enemies. */
class cObjGondola : public cObj {
public:
    GONDOLA_WORK wk; /* 0x3F0 */

    virtual void move();

    void setMoveMotion(u32, u16);
    int ckRide();
    void setRideEm(cEm*);
    void setGetOffEm(cEm*);
    void setDamage();
    void setBreak();
    void setRidePL();
    void setGetOffPL();
    void setSubMotion(MOTION_INFO*, u32, u32);
    void setVib();
};

cObjGondola* SetGondola(u32 model, u32 tpl, Vec* pos, Vec* ang);

#endif
