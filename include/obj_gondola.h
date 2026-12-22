#ifndef OBJ_GONDOLA_H
#define OBJ_GONDOLA_H

#include "types.h"
#include "obj.h"

struct MOTION_INFO;
class cEm;
struct tagVec;

class cObjGondola : public cObj {
public:
    u8 field_0x3f0[0x8];             /* 0x3F0 */
    u8 field_0x3f8;                  /* 0x3F8 ? */
    u8 field_0x3f9[0x3];             /* 0x3F9 */
    s32 field_0x3fc;                 /* 0x3FC ? */
    s32 field_0x400;                 /* 0x400 ? */
    u8 field_0x404[0x1c];            /* 0x404 */
    cEm* field_0x420;                /* 0x420 ? */
    u8 field_0x424[0x10];            /* 0x424 */
    s32 field_0x434;                 /* 0x434 ? */
    u8 field_0x438[0x10];            /* 0x438 */
    void* field_0x448[5];            /* 0x448 ? */
    MOTION_INFO* field_0x45c;        /* 0x45C */
    s32 field_0x460;                 /* 0x460 */
    s32 field_0x464;                 /* 0x464 ? */
    u8 field_0x468[0x8];             /* 0x468 */
    /* size 0x470 or more */

    virtual void move();

    void setMoveMotion(u32, u16);
    int ckRide();
    void setRideEm(cEm*);
    void setGetOffEm(cEm*);
    void setDamage();
    void setBreak();
    void setRidePL();
    void setGetOffPL();
    void setSubMotion(MOTION_INFO*, u32, u32);
    void setVib();
};

int SetGondola(u32, u32, tagVec*, tagVec*);

#endif
