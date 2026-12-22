#ifndef OBJ1B_H
#define OBJ1B_H

#include "types.h"
#include "obj.h"

class cEm;
struct tagVec;

class cObjSpear : public cObj {
public:
    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(u8, tagVec*);
    void setThrow(tagVec*);
    void setLost();
};

int SetSpear(u32, u32, tagVec*, tagVec*);

#endif
