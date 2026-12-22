#ifndef OBJ20_H
#define OBJ20_H

#include "types.h"
#include "obj.h"

class cModel;
class cEm;
struct tagVec;

class cObjObaModel : public cObj {
public:
    u8 field_0x3f0[0x20];            /* 0x3F0 */
    s32 field_0x410;                 /* 0x410 ? */
    cModel* field_0x414;             /* 0x414 ? */
    u8 field_0x418[0x8];             /* 0x418 */
    /* size 0x420 or more */

    virtual void move();
};

int SetObaModel(cEm*, u32, tagVec*, float, float, u8);

#endif
