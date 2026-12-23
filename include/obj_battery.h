#ifndef OBJ_BATTERY_H
#define OBJ_BATTERY_H

#include "types.h"
#include "obj.h"
#include "vec.h"

class cSat;
class cEmHit;

struct BATTERY_WORK {
    u8 field_0x00;     /* 0x00 */
    u8 field_0x01;     /* 0x01 */
    u32 snd_id;        /* 0x04: the sound that ends when it breaks */
    cSat* sat;         /* 0x08 */
    cEmHit* hit[3];    /* 0x0C: where it can be shot at */
    u32 type;          /* 0x18: 0 = fires as long as the button is held, 1 = one shot each time */
    int hp;            /* 0x1C */
    Vec turn;          /* 0x20: angle of the mount */
    Vec barrel;        /* 0x30: angle of the barrel */
    int firing;        /* 0x40 */
    int shot;          /* 0x44: a shot in this frame */
    int shot_time;     /* 0x48 */
    int wait;          /* 0x4C: until the barrel stops */
    int firing_time;   /* 0x50 */
};

/* A gun that the player can sit at. */
class cObjBattery : public cObj {
public:
    BATTERY_WORK wk; /* 0x3F0 */

    virtual void move();

    void yarareOnOff(bool);
    void setBreak();
    Mtx* getBarrelMtx();
};

cObjBattery* SetObjBattery(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u32 type);

#endif
