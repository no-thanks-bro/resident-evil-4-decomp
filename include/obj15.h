#ifndef OBJ15_H
#define OBJ15_H

#include "types.h"
#include "obj.h"

class cSat;
class cPlayer;
class cEmHit;
class cEm;
struct tagVec;

class cObjGatling : public cObj {
public:
    u8 field_0x3f0[0x4];             /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 ? */
    u8 field_0x3f8[0x2];             /* 0x3F8 */
    s16 field_0x3fa;                 /* 0x3FA ? */
    u8 field_0x3fc;                  /* 0x3FC */
    u8 field_0x3fd;                  /* 0x3FD */
    u8 field_0x3fe;                  /* 0x3FE */
    u8 field_0x3ff;                  /* 0x3FF */
    float field_0x400;               /* 0x400 ? */
    float field_0x404;               /* 0x404 */
    s32 field_0x408;                 /* 0x408 ? */
    u8 field_0x40c;                  /* 0x40C ? */
    u8 field_0x40d[0x3];             /* 0x40D */
    s32 field_0x410;                 /* 0x410 */
    cSat* field_0x414;               /* 0x414 */
    cEmHit* field_0x418;             /* 0x418 */
    u8 field_0x41c[0x8];             /* 0x41C */
    cEm* field_0x424;                /* 0x424 ? */
    cPlayer* field_0x428;            /* 0x428 */
    u8 field_0x42c[0x4];             /* 0x42C */
    /* size 0x430 or more */

    virtual void move();

    void setRide(cEm*);
    void setFire();
    void stopFire();
    int ckReload();
    void setReload();
    void setEat(u32, u32);
    void setMaxRot(float);
    int ckBreak();
    void setBreakMode(u8);
    void setBreak();
};

int SetObjGatling(u32, u32, tagVec*, tagVec*);

#endif
