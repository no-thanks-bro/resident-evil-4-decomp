#ifndef OBJ08_H
#define OBJ08_H

#include "types.h"
#include "vec.h"
#include "obj.h"

struct ATK_INFO;
class cEm;
class cObj;
struct tagVec;

class cObj08 : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 ? */
    u16 field_0x3f8;                 /* 0x3F8 ? */
    u8 field_0x3fa[0x6];             /* 0x3FA */
    Vec field_0x400;                 /* 0x400 ? */
    Vec field_0x410;                 /* 0x410 ? */
    float field_0x420;               /* 0x420 ? */
    float field_0x424;               /* 0x424 ? */
    s32 field_0x428;                 /* 0x428 */
    s32 field_0x42c;                 /* 0x42C ? */
    ATK_INFO* field_0x430;           /* 0x430 ? */
    s32 field_0x434;                 /* 0x434 ? */
    u8 field_0x438[0x4];             /* 0x438 */
    s32 field_0x43c;                 /* 0x43C */
    s32 field_0x440;                 /* 0x440 ? */
    s32 field_0x444;                 /* 0x444 */
    u8 field_0x448[0x4];             /* 0x448 */
    s32 field_0x44c;                 /* 0x44C ? */
    s32 field_0x450;                 /* 0x450 ? */
    s32 field_0x454;                 /* 0x454 ? */
    u16 field_0x458;                 /* 0x458 */
    u16 field_0x45a;                 /* 0x45A */
    u8 field_0x45c;                  /* 0x45C ? */
    /* size 0x460 or more */

    virtual void move();
};

cObj* SetObj08(cEm*, u32, u32, tagVec*, tagVec*, u32, ATK_INFO*);
void SetObj08Spd(cObj*, tagVec*, float, float, int);
void SetObj08Est(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u8);
void SetObj08Se(cObj*, u16, u16);

#endif
