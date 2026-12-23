#ifndef OBJ15_H
#define OBJ15_H

#include "types.h"
#include "obj.h"

class cSat;
class cPlayer;
class cEmHit;
class cEm;
struct tagVec;

struct OBJ15_WORK {
    u8 field_0x00[4];      /* 0x00 */
    s32 wait;              /* 0x04: after a round, till it aims again */
    u8 field_0x08[2];      /* 0x08 */
    s16 fire_time;         /* 0x0A */
    u8 fire_req;           /* 0x0C: setFire was called */
    u8 fire;               /* 0x0D */
    u8 bullet;             /* 0x0E */
    u8 break_mode;         /* 0x0F: 1 = cannot be broken by a hit */
    float base_ang;        /* 0x10: the direction it was placed in */
    float max_rot;         /* 0x14: how far it turns from there, PI = all around */
    s32 target_time;       /* 0x18: till it goes back to the player */
    u8 snd_on;             /* 0x1C: the barrel turns */
    u8 field_0x1d[3];      /* 0x1D */
    u32 snd;               /* 0x20: the sound of the barrel */
    cSat* eat;             /* 0x24 */
    cEmHit* hit[3];        /* 0x28 */
    cEm* ride;             /* 0x34: who shoots with it */
    cEm* target;           /* 0x38 */
    /* size 0x40 */
};

/* A gun on a stand that an enemy shoots with. */
class cObjGatling : public cObj {
public:
    OBJ15_WORK wk; /* 0x3F0 */

    virtual void move();

    void setRide(cEm*);
    void setFire();
    void stopFire();
    int ckReload();
    void setReload();
    void setEat(u32, u32);
    void setMaxRot(float);
    int ckBreak();
    void setBreakMode(u8);
    void setBreak();
};

cObjGatling* SetObjGatling(u32, u32, tagVec*, tagVec*);

#endif
