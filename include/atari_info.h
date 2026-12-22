#ifndef ATARI_INFO_H
#define ATARI_INFO_H

#include "types.h"

class cModel;
struct tagVec;

class cAtariInfo {
public:
    enum PRIORITY { PRIORITY_0 };

    cAtariInfo();

    void init0(float, float, float, float, float, float, float, short, u16, u16);
    void init(float, float, float, float, float, float, float, short, u16, u16);
    void set(float, float, int);
    void getSpeedVector(cModel*, tagVec*, tagVec*);
    void move();
    void getPos(const cModel*, tagVec&);
    void setPriority(PRIORITY);
};

#endif
