#ifndef OBJ12_H
#define OBJ12_H

#include "types.h"
#include "obj.h"

class cEm;
struct tagVec;

class cObj12 : public cObj {
public:
    virtual void move();

    void setParent(cEm*, u32, u32);
    void chainMove();
    void setFall(tagVec*, u8);
    void setFallSe(u8, u8, u8);
    void fallMove();
    void throwMove();
    void setBurn();
};

int SetObj12(u32, u32, tagVec*, tagVec*);

#endif
