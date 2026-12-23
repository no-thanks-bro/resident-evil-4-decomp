#ifndef ATARI_INFO_H
#define ATARI_INFO_H

#include "types.h"
#include "vec.h"

class cModel;
struct tagVec;

class cAtariInfo {
public:
    Vec ofs;                         /* 0x00: from the part */
    float r;                         /* 0x10: a box: half the width */
    float d;                         /* 0x14: a box: half the depth */
    float h;                         /* 0x18 */
    s16 parts_no;                    /* 0x1C: number + 1 of its part, 0 = the model */
    u16 flag;                        /* 0x1E */
    float aim_r;                     /* 0x20: the size that set() asks for */
    float aim_d;                     /* 0x24 */
    u16 aim_time;                    /* 0x28: frames until it is reached */
    u16 old_flag;                    /* 0x2A: 1 = old_pos does not count, it is set anew */
    cModel* sub_model;               /* 0x2C: it is pushed along */
    float field_0x30;                /* 0x30 */
    u8 field_0x34[0xc];              /* 0x34 */
    Vec pos;                         /* 0x40: where it is in the world */
    Vec old_pos;                     /* 0x50 */
    s32 next;                        /* 0x60: one more for the same model */
    /* size 0x70 */

    enum PRIORITY { PRIORITY_0, PRIORITY_1, PRIORITY_2, PRIORITY_3 };

    cAtariInfo();

    void init0(float, float, float, float, float, float, float, short, u16, u16);
    void init(float, float, float, float, float, float, float, short, u16, u16);
    /* For things that stand still */
    void init(float x, float y, float z, float r, float d, float f, float h) { init(x, y, z, r, d, f, h, 0, 2, 0); }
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
