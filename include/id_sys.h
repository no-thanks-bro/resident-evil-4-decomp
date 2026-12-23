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
    u8 be_flag;                      /* 0x00: 0xFF = free, 1 = in use, 4 = moves, 8 = is drawn */
    u8 field_0x01;                   /* 0x01 */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03;                   /* 0x03 */
    u8 field_0x04;                   /* 0x04 */
    u8 field_0x05;                   /* 0x05 */
    u8 field_0x06;                   /* 0x06 */
    u8 field_0x07;                   /* 0x07 */
    u8 field_0x08[0x8];              /* 0x08 */
    Mtx field_0x10;                  /* 0x10: with the one of its parent */
    Mtx field_0x50;                  /* 0x50 */
    ID_UNIT* parent;                 /* 0x90: parent */
    ID_UNIT* child;                  /* 0x94: the first one */
    ID_UNIT* prev_unit;              /* 0x98: the one in front of it with the same parent */
    ID_UNIT* next_unit;              /* 0x9C: the one behind it with the same parent */
    u8 tex_no;                       /* 0xA0: 0xFF = none */
    u8 field_0xa1;                   /* 0xA1 */
    u8 ptn_no;                       /* 0xA2: which picture of its texture */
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
    u8 stop_flag;                    /* 0xB2: 1 = its way, 2 = its scale, ... stand still */
    u8 anm_flag;                     /* 0xB3: 2 = moveAnm() leaves ptn_no alone */
    u8 field_0xb4;                   /* 0xB4 ? */
    u8 field_0xb5;                   /* 0xB5 ? */
    u8 field_0xb6;                   /* 0xB6 ? */
    u8 field_0xb7;                   /* 0xB7 ? */
    u8 field_0xb8;                   /* 0xB8 */
    u8 end_flag;                     /* 0xB9: a bit for each of them that has come to its end */
    u8 field_0xba[0x6];              /* 0xBA */
    Vec pos;                         /* 0xC0 */
    Vec field_0xd0;                  /* 0xD0: where it is on its way, with 0xC0 */
    Vec vtx[4];                      /* 0xE0: the corners */
    float width;                     /* 0x120 */
    float height;                    /* 0x124 */
    u8 field_0x128[0x8];             /* 0x128 */
    u8 r0;                           /* 0x130: the color it begins with */
    u8 g0;                           /* 0x131 */
    u8 b0;                           /* 0x132 */
    u8 a0;                           /* 0x133 */
    u8 r1;                           /* 0x134: the one it ends with */
    u8 g1;                           /* 0x135 */
    u8 b1;                           /* 0x136 */
    u8 a1;                           /* 0x137 */
    float r;                         /* 0x138: the present one */
    float g;                         /* 0x13C */
    float b;                         /* 0x140 */
    float a;                         /* 0x144 */
    u8 field_0x148[0x8];             /* 0x148 */
    Vec ang;                         /* 0x150 */
    Vec field_0x160;                 /* 0x160 */
    float field_0x170;               /* 0x170 */
    float field_0x174;               /* 0x174 */
    float field_0x178;               /* 0x178 */
    float field_0x17c;               /* 0x17C */
    OTW otw;                         /* 0x180 */
    FUNC_PATH_PTR* field_0x198;      /* 0x198 */
    B_SPLINE_3_PTR* field_0x19c;     /* 0x19C */
    HERMITE_1_PTR* field_0x1a0;      /* 0x1A0 */
    HERMITE_1_PTR* field_0x1a4;      /* 0x1A4 */
    HERMITE_1_PTR* field_0x1a8;      /* 0x1A8 */
    HERMITE_1_PTR* field_0x1ac;      /* 0x1AC */
    /* size 0x1B0 or more */
};

/* The start of a file with units */
struct _ID_FILE_HEADER {
    char version[5];                 /* 0x00: "1.00" or "2.00" */
    u8 num;                          /* 0x05: units */
    u8 field_0x06[0xa];              /* 0x06 */
    /* size 0x10 */
};

/* A unit in a file of version 1.00 */
struct ID_DATA_1 {
    u8 flag;                         /* 0x00 */
    u8 field_0x01[0x3];              /* 0x01 */
    u8 no;                           /* 0x04 */
    u8 field_0x05;                   /* 0x05 */
    u8 field_0x06;                   /* 0x06 */
    u8 parent;                       /* 0x07: 0xFF = none */
    u8 field_0x08;                   /* 0x08 */
    u8 field_0x09;                   /* 0x09 */
    u8 field_0x0a;                   /* 0x0A */
    u8 field_0x0b;                   /* 0x0B */
    u8 field_0x0c;                   /* 0x0C */
    u8 field_0x0d;                   /* 0x0D */
    u8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f;                   /* 0x0F */
    tagVec pos;                      /* 0x10 */
    tagVec vtx[4];                   /* 0x20 */
    float width;                     /* 0x60 */
    float height;                    /* 0x64 */
    u8 color[4];                     /* 0x68 */
    u8 field_0x6c[0x4];              /* 0x6C */
    float ang_x;                     /* 0x70: in degrees */
    float ang_y;                     /* 0x74 */
    float ang_z;                     /* 0x78 */
    u8 field_0x7c;                   /* 0x7C */
    u8 field_0x7d;                   /* 0x7D */
    u8 field_0x7e;                   /* 0x7E */
    u8 field_0x7f;                   /* 0x7F */
    u8 field_0x80;                   /* 0x80 */
    u8 field_0x81;                   /* 0x81 */
    u8 field_0x82[0x2];              /* 0x82 */
    u32 path;                        /* 0x84: from the start of the file, as the ones behind it; 0 = none */
    u32 path_curve;                  /* 0x88 */
    u32 path_time;                   /* 0x8C */
    u32 scale_time;                  /* 0x90 */
    u32 color_time;                  /* 0x94 */
    u32 ang_time;                    /* 0x98 */
    u8 field_0x9c[0x4];              /* 0x9C */
};

/* A unit in a file of version 2.00 */
struct ID_DATA_2 {
    u8 flag;                         /* 0x00 */
    u8 field_0x01[0x3];              /* 0x01 */
    u8 no;                           /* 0x04 */
    u8 field_0x05;                   /* 0x05 */
    u8 field_0x06;                   /* 0x06 */
    u8 parent;                       /* 0x07: 0xFF = none */
    u8 field_0x08;                   /* 0x08 */
    u8 field_0x09;                   /* 0x09 */
    u8 field_0x0a;                   /* 0x0A */
    u8 field_0x0b;                   /* 0x0B */
    u8 field_0x0c;                   /* 0x0C */
    u8 field_0x0d;                   /* 0x0D */
    u8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f;                   /* 0x0F */
    tagVec pos;                      /* 0x10 */
    tagVec vtx[4];                   /* 0x20 */
    float width;                     /* 0x60 */
    float height;                    /* 0x64 */
    u8 color[4];                     /* 0x68 */
    u8 end_color[4];                 /* 0x6C */
    tagVec ang;                      /* 0x70: in degrees */
    u8 field_0x80;                   /* 0x80 */
    u8 field_0x81;                   /* 0x81 */
    u8 field_0x82;                   /* 0x82 */
    u8 field_0x83;                   /* 0x83 */
    u8 field_0x84;                   /* 0x84 */
    u8 field_0x85;                   /* 0x85 */
    u8 field_0x86[0x2];              /* 0x86 */
    u32 path;                        /* 0x88: from the start of the file, as the ones behind it; 0 = none */
    u32 path_curve;                  /* 0x8C */
    u32 path_time;                   /* 0x90 */
    u32 scale_time;                  /* 0x94 */
    u32 color_time;                  /* 0x98 */
    u32 ang_time;                    /* 0x9C */
};

class IDSystem {
public:
    s32 field_0x00;                  /* 0x00: places for units */
    s32 field_0x04;                  /* 0x04: units in use */
    s32 field_0x08;                  /* 0x08 ? */
    u32 field_0x0c[8];               /* 0x0C: a bit for each class: it is there */
    u32 field_0x2c[8];               /* 0x2C: it is not drawn */
    ID_UNIT* field_0x4c;             /* 0x4C: the first one without a parent */
    ID_UNIT* field_0x50;             /* 0x50: all units */
    /* size 0x54 or more */

    void gameInit(int);
    void roomInit();
    void free();
    int setCk(ID_CLASS);
    void dispSw(ID_CLASS, bool);
    void unitPush(ID_UNIT*);
    ID_UNIT* unitPull();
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

    static Mtx m_scrn_mat;
    static int m_wrap_mode;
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
