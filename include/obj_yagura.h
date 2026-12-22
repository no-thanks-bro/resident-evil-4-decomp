#ifndef OBJ_YAGURA_H
#define OBJ_YAGURA_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObjYagura : public cObj {
public:
    virtual void move();

    void setMotionVib(u32);
    void setVib();
};

int SetYagura(u32, u32, tagVec*, tagVec*);

#endif
