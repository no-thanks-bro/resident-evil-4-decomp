#ifndef ATARI_INFO_H
#define ATARI_INFO_H

#include "types.h"
#include "vec.h"

class cModel;
struct tagVec;

class cAtariInfo {
public:
    Vec field_0x00;                  /* 0x00 */
    float field_0x10;                /* 0x10 */
    float field_0x14;                /* 0x14 */
    float field_0x18;                /* 0x18 */
    s16 field_0x1c;                  /* 0x1C */
    u16 flag;                        /* 0x1E */
    float field_0x20;                /* 0x20 */
    float field_0x24;                /* 0x24 */
    u16 field_0x28;                  /* 0x28 */
    u16 field_0x2a;                  /* 0x2A */
    cModel* field_0x2c;              /* 0x2C */
    float field_0x30;                /* 0x30 */
    u8 field_0x34[0xc];              /* 0x34 */
    Vec pos;                         /* 0x40: where it is in the world */
    Vec old_pos;                     /* 0x50 */
    s32 field_0x60;                  /* 0x60 */
    /* size 0x70 */

    enum PRIORITY { PRIORITY_0, PRIORITY_1, PRIORITY_2, PRIORITY_3 };

    cAtariInfo();

    void init0(float, float, float, float, float, float, float, short, u16, u16);
    void init(float, float, float, float, float, float, float, short, u16, u16);
    /* For things that stand still */
    void init(float x, float y, float z, float r, float h, float f, float g) { init(x, y, z, r, h, f, g, 0, 2, 0); }
    void set(float, float, int);
    void getSpeedVector(cModel*, tagVec*, tagVec*);
    void move();
    void getPos(const cModel*, tagVec&);
    void setPriority(PRIORITY);
    void on() { flag |= 0x300; }
    void off() { flag &= ~0x300; }
    void onSca() { flag |= 0x100; }
    void offSca() { flag &= ~0x100; }
    void onOba() { flag |= 0x200; }
    void offOba() { flag &= ~0x200; }
};

#endif
