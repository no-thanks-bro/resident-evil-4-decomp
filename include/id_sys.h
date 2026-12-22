#ifndef ID_SYS_H
#define ID_SYS_H

#include "types.h"
#include "vec.h"
#include "ps2otw.h"

struct ID_UNIT;
struct HERMITE_1_PTR;
struct FUNC_PATH_PTR;
struct B_SPLINE_3_PTR;

enum ID_CLASS { ID_CLASS_0 };

struct ID_UNIT {
    u8 field_0x00;                   /* 0x00 */
    u8 field_0x01[0x1];              /* 0x01 */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03[0x1];              /* 0x03 */
    u8 field_0x04;                   /* 0x04 */
    u8 field_0x05[0x3b];             /* 0x05 */
    Vec field_0x40;                  /* 0x40 ? */
    Mtx field_0x50;                  /* 0x50 */
    ID_UNIT* field_0x90;             /* 0x90 */
    ID_UNIT* field_0x94;             /* 0x94 */
    void* field_0x98;                /* 0x98 */
    ID_UNIT* field_0x9c;             /* 0x9C */
    u8 field_0xa0;                   /* 0xA0 */
    u8 field_0xa1;                   /* 0xA1 */
    u8 field_0xa2;                   /* 0xA2 */
    u8 field_0xa3;                   /* 0xA3 */
    u8 field_0xa4;                   /* 0xA4 */
    u8 field_0xa5;                   /* 0xA5 ? */
    s16 field_0xa6;                  /* 0xA6 ? */
    s16 field_0xa8;                  /* 0xA8 ? */
    s16 field_0xaa;                  /* 0xAA ? */
    s16 field_0xac;                  /* 0xAC ? */
    u8 field_0xae;                   /* 0xAE ? */
    u8 field_0xaf;                   /* 0xAF */
    u8 field_0xb0;                   /* 0xB0 ? */
    u8 field_0xb1;                   /* 0xB1 ? */
    u8 field_0xb2;                   /* 0xB2 */
    u8 field_0xb3;                   /* 0xB3 */
    u8 field_0xb4;                   /* 0xB4 ? */
    u8 field_0xb5;                   /* 0xB5 ? */
    u8 field_0xb6;                   /* 0xB6 ? */
    u8 field_0xb7;                   /* 0xB7 ? */
    u8 field_0xb8;                   /* 0xB8 */
    u8 field_0xb9;                   /* 0xB9 */
    u8 field_0xba[0x6];              /* 0xBA */
    Vec field_0xc0;                  /* 0xC0 */
    float field_0xd0;                /* 0xD0 */
    float field_0xd4;                /* 0xD4 */
    float field_0xd8;                /* 0xD8 */
    u8 field_0xdc[0x4];              /* 0xDC */
    Vec field_0xe0;                  /* 0xE0 */
    Vec field_0xf0;                  /* 0xF0 ? */
    Vec field_0x100;                 /* 0x100 ? */
    Vec field_0x110;                 /* 0x110 ? */
    float field_0x120;               /* 0x120 */
    float field_0x124;               /* 0x124 */
    u8 field_0x128[0x8];             /* 0x128 */
    u8 field_0x130;                  /* 0x130 */
    u8 field_0x131;                  /* 0x131 */
    u8 field_0x132;                  /* 0x132 */
    u8 field_0x133;                  /* 0x133 */
    u8 field_0x134;                  /* 0x134 */
    u8 field_0x135;                  /* 0x135 */
    u8 field_0x136;                  /* 0x136 */
    u8 field_0x137;                  /* 0x137 */
    float field_0x138;               /* 0x138 */
    float field_0x13c;               /* 0x13C */
    float field_0x140;               /* 0x140 */
    float field_0x144;               /* 0x144 */
    u8 field_0x148[0x8];             /* 0x148 */
    Vec field_0x150;                 /* 0x150 */
    Vec field_0x160;                 /* 0x160 */
    float field_0x170;               /* 0x170 */
    float field_0x174;               /* 0x174 */
    float field_0x178;               /* 0x178 */
    float field_0x17c;               /* 0x17C */
    OTW field_0x180;                 /* 0x180 */
    FUNC_PATH_PTR* field_0x198;      /* 0x198 */
    B_SPLINE_3_PTR* field_0x19c;     /* 0x19C */
    HERMITE_1_PTR* field_0x1a0;      /* 0x1A0 */
    HERMITE_1_PTR* field_0x1a4;      /* 0x1A4 */
    HERMITE_1_PTR* field_0x1a8;      /* 0x1A8 */
    HERMITE_1_PTR* field_0x1ac;      /* 0x1AC */
    /* size 0x1B0 or more */
};

struct _ID_FILE_HEADER {
    u8 field_0x00[0x5];              /* 0x00 */
    u8 field_0x05;                   /* 0x05 ? */
    u8 field_0x06[0xa];              /* 0x06 */
    u8 field_0x10;                   /* 0x10 ? */
    u8 field_0x11[0x3];              /* 0x11 */
    u8 field_0x14;                   /* 0x14 ? */
    u8 field_0x15;                   /* 0x15 ? */
    u8 field_0x16;                   /* 0x16 ? */
    u8 field_0x17;                   /* 0x17 ? */
    u8 field_0x18;                   /* 0x18 ? */
    u8 field_0x19;                   /* 0x19 ? */
    u8 field_0x1a[0x1];              /* 0x1A */
    u8 field_0x1b;                   /* 0x1B ? */
    u8 field_0x1c;                   /* 0x1C ? */
    u8 field_0x1d;                   /* 0x1D ? */
    u8 field_0x1e;                   /* 0x1E ? */
    u8 field_0x1f;                   /* 0x1F ? */
    u8 field_0x20[0x50];             /* 0x20 */
    float field_0x70;                /* 0x70 ? */
    float field_0x74;                /* 0x74 ? */
    u8 field_0x78;                   /* 0x78 ? */
    u8 field_0x79;                   /* 0x79 ? */
    u8 field_0x7a;                   /* 0x7A ? */
    u8 field_0x7b;                   /* 0x7B ? */
    u8 field_0x7c;                   /* 0x7C ? */
    u8 field_0x7d;                   /* 0x7D ? */
    u8 field_0x7e;                   /* 0x7E ? */
    u8 field_0x7f;                   /* 0x7F ? */
    float field_0x80;                /* 0x80 ? */
    float field_0x84;                /* 0x84 ? */
    float field_0x88;                /* 0x88 ? */
    u8 field_0x8c;                   /* 0x8C ? */
    u8 field_0x8d;                   /* 0x8D ? */
    u8 field_0x8e;                   /* 0x8E ? */
    u8 field_0x8f;                   /* 0x8F ? */
    u8 field_0x90;                   /* 0x90 ? */
    u8 field_0x91;                   /* 0x91 ? */
    u8 field_0x92;                   /* 0x92 ? */
    u8 field_0x93;                   /* 0x93 ? */
    s32 field_0x94;                  /* 0x94 ? */
    s32 field_0x98;                  /* 0x98 ? */
    s32 field_0x9c;                  /* 0x9C ? */
    s32 field_0xa0;                  /* 0xA0 ? */
    s32 field_0xa4;                  /* 0xA4 ? */
    s32 field_0xa8;                  /* 0xA8 ? */
    s32 field_0xac;                  /* 0xAC ? */
    /* size 0xB0 or more */
};

class IDSystem {
public:
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c[8];               /* 0x0C */
    s32 field_0x2c[8];               /* 0x2C */
    ID_UNIT* field_0x4c;             /* 0x4C */
    void* field_0x50;                /* 0x50 */
    /* size 0x54 or more */

    void gameInit(int);
    void roomInit();
    void free();
    int setCk(ID_CLASS);
    void dispSw(ID_CLASS, bool);
    void unitPush(ID_UNIT*);
    int unitPull();
    void unitParent(ID_UNIT*, ID_UNIT*);
    ID_UNIT* unitPtr(u8, ID_CLASS);
    void set(_ID_FILE_HEADER*, u8, ID_CLASS, u8, u8, u32);
    void kill(u8, ID_CLASS);
    void move();
    void beMove(ID_UNIT*, bool);
    void setTime(ID_UNIT*, short);
    void movePos(ID_UNIT*);
    void trans();
    void unitTrans(ID_UNIT*);

    // static variable: m_scrn_mat
    // static variable: m_wrap_mode
};

void IdCalcVertex(ID_UNIT*);
void IdGeneralTrans(ID_UNIT*);
void IdCommonTrans(ID_UNIT*);
void IdNegativeTrans(ID_UNIT*, u32);
void IdShimmerTrans(ID_UNIT*, u8, u32);
void IdAllocBuffer();
void IdFreeBuffer();

extern IDSystem IdSys;

#endif
