#ifndef OBJ1D_H
#define OBJ1D_H

#include "types.h"
#include "obj.h"

struct CLOTH_INFO;
class cEm;
struct tagVec;

class cObjChain : public cObj {
public:
    virtual void move();

    void setParent(cEm*, u32, tagVec*, u32);
    void setParent2(cEm*, u32, tagVec*, u32, tagVec*, u32);
    void setChain(CLOTH_INFO*);
    void chainMove();
};

int SetChain(u32, u32, tagVec*, tagVec*);

#endif
