#ifndef CDATASWAP_H
#define CDATASWAP_H

#include "types.h"

class cModel;
struct tagVec;

class cDataSwap {
public:
    cDataSwap();

    ~cDataSwap();
    int SwapOut(u32, u32, u32);
    void SwapIn();
};

class cMotBase {
public:
    cMotBase();

    void set(cModel*, u32, tagVec&, tagVec&, u8);
    void set(cModel*, tagVec&, tagVec&, u8);
    void adjust();
    void move();
};

#endif
