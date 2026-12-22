#ifndef OBJ20_H
#define OBJ20_H

#include "types.h"
#include "obj.h"

class cEm;
struct tagVec;

struct OBJ_OBA_MODEL_WORK {
    u8 field_0x00[0x10]; /* 0x00 */
    Vec offset;          /* 0x10: from the part it hangs on */
    u32 parts_no;        /* 0x20 */
    cEm* em;             /* 0x24: the enemy it belongs to */
};

/* A model that only an enemy's collision needs. */
class cObjObaModel : public cObj {
public:
    OBJ_OBA_MODEL_WORK wk; /* 0x3F0 */

    virtual void move();
};

cObjObaModel* SetObaModel(cEm*, u32, tagVec*, float, float, u8);

#endif
