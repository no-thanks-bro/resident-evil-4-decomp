#ifndef EXAMINE_H
#define EXAMINE_H

#include "types.h"

class cModel;

class ItemExamine {
public:
    void setup();
    void idSet();
    void init(u16, cModel*, int);
    void level(s8, s8, s8, s8);
    void move();
    void trans();
    void quit();
    void reset();
};

#endif
