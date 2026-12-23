#ifndef OBJ18_H
#define OBJ18_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cEm;
class cModel;
class cObj;
class cObjChain;
struct tagVec;

enum OBJ18_TYPE {
    OBJ18_TYPE_00,
    OBJ18_TYPE_LEON,
    OBJ18_TYPE_GIRL,
    OBJ18_TYPE_ADA,
    OBJ18_TYPE_LUIS,
    OBJ18_TYPE_05,
    OBJ18_TYPE_06,
    OBJ18_TYPE_07,
    OBJ18_TYPE_EM34,
    OBJ18_TYPE_EM37,
    OBJ18_TYPE_EM30,
    OBJ18_TYPE_EM2B,
    OBJ18_TYPE_0C,
    OBJ18_TYPE_0D,
    OBJ18_TYPE_0E,
    OBJ18_TYPE_0F,
    OBJ18_TYPE_10,
    OBJ18_TYPE_11,
    OBJ18_TYPE_12,
    OBJ18_TYPE_EM33,
    OBJ18_TYPE_EM33_2,
    OBJ18_TYPE_EM33_SHORT,
    OBJ18_TYPE_EM33_2_SHORT,
    OBJ18_TYPE_17,
    OBJ18_TYPE_18,
};

struct ID_NAME {
    u32 no[3];
};

struct OBJ18_WORK {
    u32 flag;              /* 0x00: 0x8 = goes over to its parent, 0x40 = cloth stands still */
    u8 field_0x04[0xC];    /* 0x04 */
    cModel* oya;           /* 0x10: the model it hangs on */
    u32 parts_no;          /* 0x14 */
    float ratio;           /* 0x18: 1 = has arrived at its parent */
    float ratio_speed;     /* 0x1C */
    u8 field_0x20[0x20];   /* 0x20 */
    Mtx mat;               /* 0x40: of the frame before */
    u8 field_0x80[4];      /* 0x80 */
    OBJ18_TYPE type;       /* 0x84 */
    u32 cmf;               /* 0x88 */
    cObjChain* chain;      /* 0x8C */
    u32 field_0x90[1];     /* 0x90: flags */
    ID_NAME name;          /* 0x94: that the event gives it */
    u8 field_0xa0[0x10];   /* 0xA0 */
};

/* A model of an event: a person or a thing in a hand. */
class cObj18 : public cObj {
public:
    OBJ18_WORK wk; /* 0x3F0 */

    virtual void move();
};

cObj* SetObj18(u32, u32, tagVec*, tagVec*, OBJ18_TYPE);
int DelObj18(cObj*);
void OyaSetObj18(cObj*, cEm*, u32);
int obj18GetOya(cModel**, cObj*);
void Obj18CmfSet(cObj*, u32);
u32 Obj18CmfGet(cObj*);

#endif
