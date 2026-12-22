#ifndef OBJ1B_H
#define OBJ1B_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cEm;
struct tagVec;

class cObjSpear : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 */
    s32 field_0x3f8;                 /* 0x3F8 ? */
    u8 field_0x3fc[0xc];             /* 0x3FC */
    cModel* field_0x408;             /* 0x408 */
    s32 field_0x40c;                 /* 0x40C */
    Vec field_0x410[3];              /* 0x410 ? */
    Vec field_0x440;                 /* 0x440 ? */
    u8 field_0x450[0x4];             /* 0x450 */
    s32 field_0x454;                 /* 0x454 */
    s32 field_0x458;                 /* 0x458 */
    u8 field_0x45c;                  /* 0x45C ? */
    u8 field_0x45d;                  /* 0x45D ? */
    u8 field_0x45e;                  /* 0x45E ? */
    u8 field_0x45f;                  /* 0x45F ? */
    u8 field_0x460;                  /* 0x460 */
    u8 field_0x461[0x6];             /* 0x461 */
    u8 field_0x467;                  /* 0x467 ? */
    u8 field_0x468;                  /* 0x468 ? */
    u8 field_0x469;                  /* 0x469 ? */
    u8 field_0x46a;                  /* 0x46A ? */
    u8 field_0x46b;                  /* 0x46B ? */
    u8 field_0x46c[0x4];             /* 0x46C */
    u8 field_0x470;                  /* 0x470 ? */
    /* size 0x480 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(u8, tagVec*);
    void setThrow(tagVec*);
    void setLost();
};

cObjSpear* SetSpear(u32, u32, tagVec*, tagVec*);

#endif
