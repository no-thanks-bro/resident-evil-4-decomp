#ifndef EM_RACK_H
#define EM_RACK_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cSat;
struct tagVec;

class cEmRack : public cEm {
public:
    u8 field_0x4d0[0xc];             /* 0x4D0 */
    float field_0x4dc;               /* 0x4DC ? */
    float field_0x4e0;               /* 0x4E0 ? */
    float field_0x4e4;               /* 0x4E4 ? */
    u8 field_0x4e8[0x108];           /* 0x4E8 */
    float field_0x5f0;               /* 0x5F0 ? */
    u8 field_0x5f4[0x4];             /* 0x5F4 */
    cSat* field_0x5f8;               /* 0x5F8 ? */
    cSat* field_0x5fc;               /* 0x5FC ? */
    cSat* field_0x600;               /* 0x600 ? */
    u8 field_0x604;                  /* 0x604 */
    u8 field_0x605[0x82b];           /* 0x605 */
    Mtx field_0xe30;                 /* 0xE30 */
    u8 field_0xe70[0x40];            /* 0xE70 */
    float field_0xeb0;               /* 0xEB0 */
    float field_0xeb4;               /* 0xEB4 */
    float field_0xeb8;               /* 0xEB8 */
    float field_0xebc;               /* 0xEBC */
    u8 field_0xec0;                  /* 0xEC0 */
    u8 field_0xec1[0xf];             /* 0xEC1 */
    /* size 0xED0 or more */

    virtual void move();

    void setBreak(tagVec*);
    void setDown(tagVec*);
    void setShock();
    void setEff(u8);
    void setRange(float, float, float, float);
    int adjustRange(u8);
};

cEmRack* SetRack(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
