#ifndef OBJ_GON_H
#define OBJ_GON_H

#include "types.h"
#include "obj.h"

class cSat;
class cModel;
struct tagVec;

class cObjGon : public cObj {
public:
    u8 field_0x3f0[0x1];             /* 0x3F0 */
    s8 field_0x3f1;                  /* 0x3F1 ? */
    u8 field_0x3f2[0x2];             /* 0x3F2 */
    s32 field_0x3f4;                 /* 0x3F4 ? */
    u8 field_0x3f8[0x4];             /* 0x3F8 */
    cSat* field_0x3fc[2];            /* 0x3FC ? */
    cModel* field_0x404;             /* 0x404 ? */
    s32 field_0x408;                 /* 0x408 */
    s32 field_0x40c;                 /* 0x40C ? */
    /* size 0x410 or more */

    virtual void move();

    void R0Init(cObjGon*);
    void R0Move(cObjGon*);
    void SatMove(cObjGon*, tagVec*);
    int SatMoveSub(cObjGon*, cModel*, tagVec*, tagVec*);
};

int SetObjGon(u32, u32, tagVec*, tagVec*, u32);

#endif
