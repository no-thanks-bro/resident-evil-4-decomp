#ifndef OBJ08_H
#define OBJ08_H

#include "types.h"
#include "obj.h"

struct ATK_INFO;
class cEm;
class cObj;
struct tagVec;

class cObj08 : public cObj {
public:
    virtual void move();
};

int SetObj08(cEm*, u32, u32, tagVec*, tagVec*, u32, ATK_INFO*);
void SetObj08Spd(cObj*, tagVec*, float, float, int);
void SetObj08Est(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u8);
void SetObj08Se(cObj*, u16, u16);

#endif
