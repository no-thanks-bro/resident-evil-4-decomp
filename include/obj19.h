#ifndef OBJ19_H
#define OBJ19_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cItemObj : public cObj {
public:
    u8 field_0x3f0[0x4];             /* 0x3F0 */
    float speed;                     /* 0x3F4: how fast it falls */

    cItemObj();
    virtual void move();
};

cItemObj* setItemObj(u32, u32, const tagVec&, const tagVec&);

#endif
