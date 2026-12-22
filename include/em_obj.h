#ifndef EM_OBJ_H
#define EM_OBJ_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cSat;
struct tagVec;

class cEmObj : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 */
    u8 field_0x4d4[0x290];           /* 0x4D4 */
    cSat* field_0x764;               /* 0x764 */
    cSat* field_0x768;               /* 0x768 */
    u8 field_0x76c[0x4];             /* 0x76C */
    Vec field_0x770;                 /* 0x770 */
    Vec field_0x780;                 /* 0x780 */
    Vec field_0x790;                 /* 0x790 ? */
    Vec field_0x7a0;                 /* 0x7A0 ? */
    s32 field_0x7b0;                 /* 0x7B0 */
    s32 field_0x7b4;                 /* 0x7B4 */
    s32 field_0x7b8;                 /* 0x7B8 */
    s32 field_0x7bc;                 /* 0x7BC */
    u8 field_0x7c0;                  /* 0x7C0 */
    u8 field_0x7c1;                  /* 0x7C1 */
    /* size 0x7D0 or more */

    void EmObjInit();
    void EmObjMove();
    void setSat(float, float, float, tagVec*, u32, u32, u32);
    void setSatMain();
    void clrSat();
    void setEat(float, float, float, tagVec*, u32, u32, u32);
    void setEatMain();
    void clrEat();
    void setYarare(u32, float, float, float, tagVec*, u32, u32);
    void setEff(u8);
    int getEff();
    void setEtc(u8);
    int getEtc();
};

#endif
