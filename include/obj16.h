#ifndef OBJ16_H
#define OBJ16_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cCtrl;
class cEm;
class cObj;
struct tagVec;

class cObj16 : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 */
    s32 field_0x3f8;                 /* 0x3F8 */
    u8 field_0x3fc[0x4];             /* 0x3FC */
    s32 field_0x400;                 /* 0x400 */
    cModel* field_0x404;             /* 0x404 */
    s32 field_0x408;                 /* 0x408 */
    s32 field_0x40c;                 /* 0x40C ? */
    s32 field_0x410;                 /* 0x410 */
    s32 field_0x414;                 /* 0x414 */
    u8 field_0x418[0x4];             /* 0x418 */
    s32 field_0x41c;                 /* 0x41C */
    s32 field_0x420;                 /* 0x420 */
    float field_0x424;               /* 0x424 ? */
    s32 field_0x428;                 /* 0x428 */
    s32 field_0x42c;                 /* 0x42C */
    s32 field_0x430;                 /* 0x430 */
    s32 field_0x434;                 /* 0x434 */
    s32 field_0x438;                 /* 0x438 */
    s32 field_0x43c;                 /* 0x43C */
    s32 field_0x440;                 /* 0x440 */
    s32 field_0x444;                 /* 0x444 */
    s32 field_0x448;                 /* 0x448 */
    s32 field_0x44c;                 /* 0x44C */
    s32 field_0x450;                 /* 0x450 */
    s32 field_0x454;                 /* 0x454 */
    s32 field_0x458;                 /* 0x458 ? */
    s32 field_0x45c;                 /* 0x45C ? */
    s16 field_0x460;                 /* 0x460 ? */
    u8 field_0x462[0x3];             /* 0x462 */
    u8 field_0x465;                  /* 0x465 */
    s8 field_0x466;                  /* 0x466 ? */
    u8 field_0x467;                  /* 0x467 */
    u8 field_0x468;                  /* 0x468 */
    u8 field_0x469[0x1];             /* 0x469 */
    u8 field_0x46a;                  /* 0x46A */
    u8 field_0x46b;                  /* 0x46B */
    u8 field_0x46c[0x4];             /* 0x46C */
    Vec field_0x470;                 /* 0x470 */
    cCtrl* field_0x480;              /* 0x480 ? */
    u8 field_0x484[0x2c];            /* 0x484 */
    s16 field_0x4b0;                 /* 0x4B0 ? */
    /* size 0x4C0 or more */

    virtual void move();

    void setScale(tagVec*);
    void setDieEff();
    void clearLostWait();
    void clearLostJpn();
    void setLostWait(int);
    void setMotData(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
    void setPlDmgMot(u32, u32);
    void setAtk(u8);
    void setCritical();
    void setDamage();
    int ckAtkEnable();
    void setBurn();
    int ckAtkHit();
};

cObj16* SetObj16(u32, u32, cEm*, cEm*, u32, u32, tagVec*, tagVec*);
void MotSetObj16(cObj*, u32, u32, u32);

#endif
