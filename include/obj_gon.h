#ifndef OBJ_GON_H
#define OBJ_GON_H

#include "types.h"
#include "obj.h"

class cSat;
class cModel;
struct tagVec;

struct OBJ_GON_WORK {
    u8 field_0x00; /* 0x00 */
    s8 step;       /* 0x01 */
    cSat* sat[2];  /* 0x04: its floor and walls */
    cSat* eat[2];  /* 0x0C: the same for shots */
    cModel* smd;   /* 0x14 */
    u32 no;        /* 0x18: 0 to 3 */
    int moving;    /* 0x1C */
};

/* A gondola of the ride: carries whoever stands on it. */
class cObjGon : public cObj {
public:
    OBJ_GON_WORK wk; /* 0x3F0 */

    virtual void move();

    static void R0Init(cObjGon*);
    static void R0Move(cObjGon*);
    void SatMove(cObjGon*, tagVec*);
    int SatMoveSub(cObjGon*, cModel*, tagVec*, tagVec*);
};

cObjGon* SetObjGon(u32, u32, tagVec*, tagVec*, u32);

#endif
