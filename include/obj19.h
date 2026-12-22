#ifndef OBJ19_H
#define OBJ19_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cItemObj : public cObj {
public:
    cItemObj();
    virtual void move();
};

cItemObj* setItemObj(u32, u32, const tagVec&, const tagVec&);

#endif
