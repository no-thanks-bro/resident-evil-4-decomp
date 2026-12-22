#ifndef OBJ26_H
#define OBJ26_H

#include "types.h"
#include "obj.h"

struct OBJ26_WORK {
    u8 field_0x00[8];    /* 0x00 */
    cModel* model;       /* 0x08: what it hangs on */
    u8 field_0x0c[0x14]; /* 0x0C */
    Vec scale;           /* 0x20: the size it grows to */
};

class cObj26 : public cObj {
public:
    OBJ26_WORK wk; /* 0x3F0 */

    virtual void move();
};

void Obj26_InitLight(cObj26* obj);

#endif
