#ifndef OBJ_MISSILE_H
#define OBJ_MISSILE_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cEmHit;
class cEm;
struct tagVec;

class cObjMissile : public cObj {
public:
    u8 field_0x3f0[0x4];             /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 */
    s32 field_0x3f8;                 /* 0x3F8 ? */
    cModel* field_0x3fc;             /* 0x3FC */
    s32 field_0x400;                 /* 0x400 */
    s32 field_0x404;                 /* 0x404 */
    u8 field_0x408[0x8];             /* 0x408 */
    Vec field_0x410;                 /* 0x410 */
    cEmHit* field_0x420;             /* 0x420 */
    u8 field_0x424;                  /* 0x424 */
    u8 field_0x425[0xb];             /* 0x425 */
    s32 field_0x430;                 /* 0x430 ? */
    s32 field_0x434;                 /* 0x434 ? */
    float field_0x438;               /* 0x438 ? */
    /* size 0x440 or more */

    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFire(tagVec*);
};

cObjMissile* SetHeliMissile(u32, u32, tagVec*, tagVec*, u8);

#endif
