#ifndef OBJ_BATTERY_H
#define OBJ_BATTERY_H

#include "types.h"
#include "obj.h"

class cSat;
class cEmHit;
struct tagVec;

class cObjBattery : public cObj {
public:
    u8 field_0x3f0[0x4];             /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 ? */
    cSat* field_0x3f8;               /* 0x3F8 */
    cEmHit* field_0x3fc;             /* 0x3FC */
    u8 field_0x400[0x8];             /* 0x400 */
    s32 field_0x408;                 /* 0x408 */
    u8 field_0x40c[0x4];             /* 0x40C */
    s32 field_0x410;                 /* 0x410 ? */
    float field_0x414;               /* 0x414 */
    s32 field_0x418;                 /* 0x418 ? */
    u8 field_0x41c[0x4];             /* 0x41C */
    float field_0x420;               /* 0x420 */
    s32 field_0x424;                 /* 0x424 ? */
    s32 field_0x428;                 /* 0x428 ? */
    u8 field_0x42c[0x4];             /* 0x42C */
    s32 field_0x430;                 /* 0x430 */
    s32 field_0x434;                 /* 0x434 */
    s32 field_0x438;                 /* 0x438 ? */
    s32 field_0x43c;                 /* 0x43C ? */
    s32 field_0x440;                 /* 0x440 ? */
    u8 field_0x444[0xc];             /* 0x444 */
    /* size 0x450 or more */

    virtual void move();

    void yarareOnOff(bool);
    void setBreak();
    int getBarrelMtx();
};

int SetObjBattery(u32, u32, tagVec*, tagVec*, u32);

#endif
