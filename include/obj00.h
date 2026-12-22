#ifndef OBJ00_H
#define OBJ00_H

#include "types.h"
#include "obj.h"

class cEm;
class cObj;
struct tagVec;

class cObj00 : public cObj {
public:
    virtual void move();

    void setScrAtari(float);
};

int SetObj00(u32, u32, tagVec*, tagVec*);
void MotSetObj00(cObj*, u32, u32, u32);
void OyaSetObj00(cObj*, cEm*, u32);

#endif
