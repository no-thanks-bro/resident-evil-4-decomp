#ifndef OBJ18_H
#define OBJ18_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cEm;
class cModel;
class cObj;
struct tagVec;

enum OBJ18_TYPE { OBJ18_TYPE_0 };

class cObj18 : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    u8 field_0x3f4[0xc];             /* 0x3F4 */
    cModel* field_0x400;             /* 0x400 */
    s32 field_0x404;                 /* 0x404 ? */
    float field_0x408;               /* 0x408 ? */
    float field_0x40c;               /* 0x40C ? */
    u8 field_0x410[0x50];            /* 0x410 */
    Vec field_0x460;                 /* 0x460 ? */
    u8 field_0x470[0x4];             /* 0x470 */
    s32 field_0x474;                 /* 0x474 ? */
    /* size 0x480 or more */

    virtual void move();
};

cObj* SetObj18(u32, u32, tagVec*, tagVec*, OBJ18_TYPE);
int DelObj18(cObj*);
void OyaSetObj18(cObj*, cEm*, u32);
int obj18GetOya(cModel**, cObj*);
void Obj18CmfSet(cObj*, u32);
int Obj18CmfGet(cObj*);

#endif
