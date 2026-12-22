#ifndef PL_CLASS_H
#define PL_CLASS_H

#include "types.h"

class cModel;

class cPlBody {
public:
    cPlBody(cModel*);

    void move();
    void waistSet(float);
    void waistMove();
    void makeSpaeData();
    void initWepHand(u32);
};

class cPlNeck {
public:
    cPlNeck(cModel*);

    void init(u32, u32, u16);
    void move();
    void motSet(u32, u16);
    int getTarget();
    void setMode(int);

    // static variable: Speed
    // static variable: Range
    // static variable: lockTime
};

class cPlWaist {
public:
    cPlWaist();

    float set(float, float);

    // static variable: ROT_LIMIT
    // static variable: ROT_SPEED
    // static variable: ROT_SPEED2
};

class cMot3 {
public:
    enum MODE { MODE_0 };

    cMot3();

    void set(cModel*, u32, u32, u32, u32, u32, MODE, u16, u16);
    void set0(u32, u8, u8);
    void move(float);
};

int dmMotCk();

#endif
