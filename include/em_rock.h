#ifndef EM_ROCK_H
#define EM_ROCK_H

#include "types.h"
#include "em.h"

struct ATK_INFO;
class cEm;
struct tagVec;

class cEmRock : public cEm {
public:
    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(ATK_INFO*);
    void setThrow(tagVec*, ATK_INFO*);
    void setThrow2(tagVec*, ATK_INFO*);
    void setSeFall(u8, u8, u8);
    void setEffFall(u8, u8);
    void setEffAlways(u8, u8);
    void setYarareCube(float, float, float, tagVec*);
    void setTransMode(u32);
    void setPlMotion(u32*);
    void setScale(float);
    void setDropMot(u32, u32, u32, u32);
    void setDropMot2(u32, u32, u32, u32, u32, u32, u32);
    void setBreakR11E();
};

int SetRock(u32, u32, tagVec*, tagVec*, u8);

#endif
