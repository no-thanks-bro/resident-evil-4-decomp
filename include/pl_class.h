#ifndef PL_CLASS_H
#define PL_CLASS_H

#include "types.h"
#include "motion.h"

struct CLOTH_INFO;
class cModelInfo;
class cEm;
class cModel;

class cPlBody {
public:
    u32 right_hand_model;            /* 0x00: 0 = none */
    u32 left_hand_model;             /* 0x04 */
    u32 face_model;                  /* 0x08: the address of its model */
    u32 wep_hand_model;              /* 0x0C: the hand that holds the weapon */
    cModelInfo* face;                /* 0x10 */
    s32 field_0x14;                  /* 0x14 ? */
    s32 field_0x18;                  /* 0x18 ? */
    cModelInfo* right_hand;          /* 0x1C */
    cModelInfo* left_hand;           /* 0x20 */
    cModelInfo* field_0x24;          /* 0x24 */
    cModelInfo* field_0x28;          /* 0x28 */
    cModelInfo* knife;               /* 0x2C: the knife at his shoulder */
    u32 left_hand_no;                /* 0x30: argument of setLeftHand */
    u32 left_hand_no_old;            /* 0x34 */
    cModel* field_0x38;              /* 0x38 */
    float field_0x3c;                /* 0x3C */
    s32 field_0x40;                  /* 0x40 ? */
    s32 field_0x44;                  /* 0x44 ? */
    s32 field_0x48;                  /* 0x48 ? */
    u16 field_0x4c;                  /* 0x4C ? */
    u16 field_0x4e;                  /* 0x4E ? */
    s32 field_0x50;                  /* 0x50 ? */
    u16 field_0x54;                  /* 0x54 ? */
    u16 field_0x56;                  /* 0x56 ? */
    s32 field_0x58;                  /* 0x58 ? */
    float field_0x5c;                /* 0x5C ? */
    s32 field_0x60;                  /* 0x60 ? */
    s32 field_0x64;                  /* 0x64 ? */
    s32 field_0x68;                  /* 0x68 ? */
    s32 field_0x6c;                  /* 0x6C ? */
    s32 field_0x70;                  /* 0x70 ? */
    s32 field_0x74;                  /* 0x74 ? */
    s32 field_0x78;                  /* 0x78 ? */
    s32 field_0x7c;                  /* 0x7C ? */
    s32 field_0x80;                  /* 0x80 ? */
    s32 field_0x84;                  /* 0x84 ? */
    s32 field_0x88;                  /* 0x88 ? */
    float field_0x8c;                /* 0x8C ? */
    s32 field_0x90;                  /* 0x90 ? */
    s32 field_0x94;                  /* 0x94 ? */
    s32 field_0x98;                  /* 0x98 ? */
    s32 field_0x9c;                  /* 0x9C ? */
    s32 field_0xa0;                  /* 0xA0 ? */
    u16 field_0xa4;                  /* 0xA4 ? */
    u16 field_0xa6;                  /* 0xA6 ? */
    s32 field_0xa8;                  /* 0xA8 ? */
    u16 field_0xac;                  /* 0xAC ? */
    u16 field_0xae;                  /* 0xAE ? */
    s32 field_0xb0;                  /* 0xB0 ? */
    float field_0xb4;                /* 0xB4 ? */
    s32 field_0xb8;                  /* 0xB8 ? */
    s32 field_0xbc;                  /* 0xBC ? */
    s32 field_0xc0;                  /* 0xC0 ? */
    s32 field_0xc4;                  /* 0xC4 ? */
    s32 field_0xc8;                  /* 0xC8 ? */
    s32 field_0xcc;                  /* 0xCC ? */
    s32 field_0xd0;                  /* 0xD0 ? */
    s32 field_0xd4;                  /* 0xD4 ? */
    s32 field_0xd8;                  /* 0xD8 ? */
    s32 field_0xdc;                  /* 0xDC ? */
    s32 field_0xe0;                  /* 0xE0 ? */
    float field_0xe4;                /* 0xE4 ? */
    s32 field_0xe8;                  /* 0xE8 ? */
    s32 field_0xec;                  /* 0xEC ? */
    /* size 0xF0 */

    cPlBody(cModel*);

    void move();
    void waistSet(float);
    void waistMove();
    void makeSpaeData();
    void initWepHand(u32);
};

class cPlNeck {
public:
    cModel* field_0x00;              /* 0x00 ? */
    cEm* field_0x04;                 /* 0x04 ? */
    s32 field_0x08;                  /* 0x08 */
    u16 field_0x0c;                  /* 0x0C */
    u8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f[0x1];              /* 0x0F */
    float field_0x10;                /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    /* size 0x1C */

    cPlNeck(cModel*);

    void init(u32, u32, u16);
    void move();
    void motSet(u32, u16);
    cEm* getTarget();
    void setMode(int);

    // static variable: Speed
    // static variable: Range
    // static variable: lockTime
};

class cPlWaist {
public:
    u8 field_0x00[0x4];              /* 0x00 */
    float field_0x04;                /* 0x04 */
    u8 field_0x08[0x8];              /* 0x08 */
    /* size 0x10 */

    cPlWaist();

    float set(float, float);

    // static variable: ROT_LIMIT
    // static variable: ROT_SPEED
    // static variable: ROT_SPEED2
};

class cMot3 {
public:
    cModel* field_0x00;              /* 0x00 */
    float field_0x04;                /* 0x04 */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    u8 field_0x18[0x8];              /* 0x18 */
    MOTION_INFO field_0x20;          /* 0x20 */
    /* size 0x110 or more */

    enum MODE { MODE_0 };

    cMot3();

    void set(cModel*, u32, u32, u32, u32, u32, MODE, u16, u16);
    void set0(u32, u8, u8);
    void move(float);
};

/* How far up or down the player aims, -1 to 1: `now` follows `target`. */
class cMot3Ratio {
public:
    float now;    /* 0x00 */
    float target; /* 0x04 */
    float keep;   /* 0x08: how much of `now` stays in a frame, 0 = none */

    void init(float ratio)
    {
        target = ratio;
        now = ratio;
    }
    float get() { return now; }
    void setKeep(float rate) { keep = rate; }
    void set(float ratio)
    {
        target = ratio;
        if (keep == 0.0f) {
            now = target;
        }
    }
    void limit(float min, float max)
    {
        if (target < min) {
            target = min;
        } else if (target > max) {
            target = max;
        }
        if (keep == 0.0f) {
            now = target;
        }
    }
    float move()
    {
        now = now * keep + target * (1.0f - keep);
        return now;
    }
};

extern cMot3 mot3;
extern cMot3Ratio m3r;

/* The parts of the clothes that swing */
extern CLOTH_INFO leonHair;
extern CLOTH_INFO leonJacket;
extern CLOTH_INFO leonHolster;
extern CLOTH_INFO girlHair;
extern CLOTH_INFO girlSkirt;
extern CLOTH_INFO girlSweater;

/* The frames when a weapon can shoot again and when a reload can be left, for each weapon and level. */
extern const float PlShotFrameTbl[][5];
extern const float PlReloadEndTbl[][3];
extern const float PlReloadSpeedTbl[][3];

int dmMotCk();

#endif
