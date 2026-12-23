#ifndef PL_CLASS_H
#define PL_CLASS_H

#include "types.h"
#include "motion.h"

struct CLOTH_INFO;
class cModelInfo;
class cEm;
class cModel;

/* A key of a shape: how much of it there is in this frame */
struct PL_SHAPE_KEY {
    u32 frame;                       /* 0x00 */
    float ratio;                     /* 0x04 */
    u32 field_0x08;                  /* 0x08 */
    u32 field_0x0c;                  /* 0x0C */
};

struct PL_SHAPE_TRACK {
    u32 key;                         /* 0x00: where its keys are, from the start of the data */
    u16 no;                          /* 0x04: the shape */
    u16 key_num;                     /* 0x06 */
};

/* How one shape becomes another */
struct PL_SHAPE_DATA {
    u32 id;                          /* 0x00 */
    u32 track_num;                   /* 0x04 */
    PL_SHAPE_TRACK track[2];         /* 0x08 */
    PL_SHAPE_KEY key[2][2];          /* 0x18: for each track */
};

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
    PL_SHAPE_DATA shape[2];          /* 0x40 */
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

    static const float Speed;
    static const float Range;
    static const int lockTime;
};

class cPlWaist {
public:
    u8 field_0x00[0x4];              /* 0x00 */
    float field_0x04;                /* 0x04 */
    u8 field_0x08[0x8];              /* 0x08 */
    /* size 0x10 */

    cPlWaist();

    float set(float, float);

    static const float ROT_LIMIT;
    static const float ROT_SPEED;
    static const float ROT_SPEED2;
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

    cMot3Ratio()
    {
        now = target = keep = 0.0f;
    }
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
extern CLOTH_INFO adaDress;
extern CLOTH_INFO adaHair;
extern CLOTH_INFO adaRibbon;

/* The frames when a weapon can shoot again and when a reload can be left, for each weapon and level. */
extern const float PlShotFrameTbl[][5];
extern const float PlReloadEndTbl[][3];
extern const float PlReloadSpeedTbl[][3];

int dmMotCk();

/* Eight flags */
class cFlag8 {
public:
    u8 bits;

    void init() { bits = 0; }
    int check(u32 bit) { return bits & bit; }
    void on(u32 bit) { bits |= bit; }
    void off(u32 bit) { bits &= ~bit; }
};

#endif
