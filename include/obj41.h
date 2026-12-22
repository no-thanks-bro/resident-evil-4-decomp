#ifndef OBJ41_H
#define OBJ41_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cEmHit;
class cEm;
class cObj;
class cObj41;

class cObj41 : public cObj {
public:
    u8 field_0x3f0[0x4];             /* 0x3F0 */
    cModel* field_0x3f4;             /* 0x3F4 */
    u8 field_0x3f8[0x4];             /* 0x3F8 */
    s32 field_0x3fc;                 /* 0x3FC ? */
    float field_0x400;               /* 0x400 ? */
    u8 field_0x404[0xc];             /* 0x404 */
    Vec field_0x410;                 /* 0x410 */
    s32 field_0x420;                 /* 0x420 ? */
    u8 field_0x424[0xc];             /* 0x424 */
    float field_0x430[4];            /* 0x430 ? */
    u8 field_0x440[4];               /* 0x440 ? */
    u8 field_0x444[4];               /* 0x444 ? */
    u8 field_0x448[4];               /* 0x448 ? */
    s16 field_0x44c;                 /* 0x44C ? */
    u8 field_0x44e[0x2];             /* 0x44E */
    cEmHit* field_0x450;             /* 0x450 */
    /* size 0x460 or more */

    virtual void move();
};

int SetObj41(cEm*, u32);
void MotSetObj41(u32, cObj*, u32, u8);
int Obj41CatchCk(cObj41*);
void em3fPlSEReset();
int em3fPlSECtrl(u16*);

#endif
