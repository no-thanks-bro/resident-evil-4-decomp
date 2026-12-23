#ifndef ID_SYS_H
#define ID_SYS_H

#include "types.h"
#include "vec.h"
#include "ps2otw.h"

struct ID_UNIT;
struct HERMITE_1_PTR;
struct FUNC_PATH_PTR;
struct B_SPLINE_3_PTR;

/* The units of one picture on the screen. These numbers are the same in the whole game; the others mean something else
   in each screen and are named in its file. */
enum ID_CLASS {
    ID_CLASS_0,
    ID_BUTTON = 0x20,                /* the button and the text of an action */
    ID_LIFE_METER,
    ID_COUNT_DOWN = 0x23,
    ID_BINOCULAR,
    ID_SCOPE,
    ID_EXAMINE,                      /* an item that the player looks at */
    ID_EXAMINE_INFO,                 /* what is known of it: the power of a weapon ... */
    ID_MSG_WINDOW = 0x2F,
    ID_WEAPON = 0x32,
    ID_MEDALLION,                    /* how many of the blue medallions are shot */
    ID_LASER,
    ID_BATTERY
};

/* ID_UNIT::be_flag */
enum {
    ID_BE_ALIVE = 0x1,               /* in use */
    ID_BE_NEW = 0x2,                 /* comes from the file that set() is reading: its children look for it */
    ID_BE_MOVE = 0x4,                /* moves, with its children: beMove() */
    ID_BE_TRANS = 0x8,               /* is drawn */
    ID_BE_FREE = 0xFF                /* the whole value: not in use */
};

struct ID_UNIT {
    u8 be_flag;                      /* 0x00: ID_BE_... */
    u8 link_no;                      /* 0x01: what its children have as their parent_no */
    u8 id_class;                     /* 0x02: the ID_CLASS it was set with */
    u8 no;                           /* 0x03: its number in the class, for unitPtr() */
    u8 type;                         /* 0x04: 1 = only moves its children, 2 = is not drawn */
    u8 field_0x05;                   /* 0x05 */
    u8 parent_no;                    /* 0x06: 0xFF = none */
    u8 field_0x07;                   /* 0x07 */
    u8 field_0x08[0x8];              /* 0x08 */
    Mtx mat;                         /* 0x10: with the one of its parent */
    Mtx local_mat;                   /* 0x50: the same, as the parent sees it */
    ID_UNIT* parent;                 /* 0x90: parent */
    ID_UNIT* child;                  /* 0x94: the first one */
    ID_UNIT* prev_unit;              /* 0x98: the one in front of it with the same parent */
    ID_UNIT* next_unit;              /* 0x9C: the one behind it with the same parent */
    u8 tex_no;                       /* 0xA0: 0xFF = none */
    u8 tex_no2;                      /* 0xA1: a second texture, for the shimmer */
    u8 ptn_no;                       /* 0xA2: which picture of its texture */
    u8 ptn_no2;                      /* 0xA3: which picture of it */
    u8 next_ptn;                     /* 0xA4: the picture of the next frame */
    u8 next_ptn2;                    /* 0xA5: and of the second texture */
    s16 path_frame;                  /* 0xA6: where it is in path_time */
    s16 scale_frame;                 /* 0xA8: in scale_time */
    s16 color_frame;                 /* 0xAA: in color_time */
    s16 ang_frame;                   /* 0xAC: in ang_time */
    u8 vtx_type;                     /* 0xAE: & 0xF: 0 = pos is the middle, 1 to 4 = one of the corners */
    u8 loop_flag;                    /* 0xAF: begins again at the end: 1 = its way, 2 = scale, 4 = color, 8 = angle */
    u8 scale_axis;                   /* 0xB0: 0x10 = only x, 0x20 = only y is scaled */
    u8 ang_axis;                     /* 0xB1: which angle ang_time gives: 0 = x, 1 = y, 2 = z */
    u8 stop_flag;                    /* 0xB2: 1 = its way, 2 = its scale, ... stand still */
    u8 anm_flag;                     /* 0xB3: 2 = moveAnm() leaves ptn_no alone */
    u8 ot_type;                      /* 0xB4 ? */
    u8 ot_no;                        /* 0xB5 ? */
    u8 trans_type;                   /* 0xB6: 0 = common, 1 = negative, 2, 3 = shimmer */
    u8 trans_arg;                    /* 0xB7: for the shimmer: how strong it is */
    u8 blend_type;                   /* 0xB8: how it is mixed with the picture */
    u8 end_flag;                     /* 0xB9: a bit for each of them that has come to its end */
    u8 field_0xba[0x6];              /* 0xBA */
    Vec pos;                         /* 0xC0 */
    Vec now_pos;                     /* 0xD0: pos and where it is on its way */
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
    Vec now_ang;                     /* 0x160: ang, one of its axes from ang_time */
    float u0;                        /* 0x170: the part of the texture that is shown */
    float u1;                        /* 0x174 */
    float v0;                        /* 0x178 */
    float v1;                        /* 0x17C */
    OTW otw;                         /* 0x180 */
    FUNC_PATH_PTR* path;             /* 0x198 */
    B_SPLINE_3_PTR* path_curve;      /* 0x19C */
    HERMITE_1_PTR* path_time;        /* 0x1A0: how far it is on its way, by the frame */
    HERMITE_1_PTR* scale_time;       /* 0x1A4: its scale by the frame */
    HERMITE_1_PTR* color_time;       /* 0x1A8: between the two colors, by the frame */
    HERMITE_1_PTR* ang_time;         /* 0x1AC: its angle by the frame */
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
    u8 link_no;                      /* 0x05: what its children have as their parent */
    u8 field_0x06;                   /* 0x06 */
    u8 parent;                       /* 0x07: 0xFF = none */
    u8 field_0x08;                   /* 0x08 */
    u8 type;                         /* 0x09 */
    u8 field_0x0a;                   /* 0x0A */
    u8 tex_no;                       /* 0x0B */
    u8 vtx_type;                     /* 0x0C */
    u8 loop_flag;                    /* 0x0D */
    u8 scale_axis;                   /* 0x0E */
    u8 ang_axis;                     /* 0x0F */
    tagVec pos;                      /* 0x10 */
    tagVec vtx[4];                   /* 0x20 */
    float width;                     /* 0x60 */
    float height;                    /* 0x64 */
    u8 color[4];                     /* 0x68 */
    u8 field_0x6c[0x4];              /* 0x6C */
    float ang_x;                     /* 0x70: in degrees */
    float ang_y;                     /* 0x74 */
    float ang_z;                     /* 0x78 */
    u8 blend_type;                   /* 0x7C */
    u8 stop_flag;                    /* 0x7D */
    u8 trans_type;                   /* 0x7E */
    u8 tex_no2;                      /* 0x7F */
    u8 anm_flag;                     /* 0x80 */
    u8 trans_arg;                    /* 0x81 */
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
    u8 link_no;                      /* 0x05: what its children have as their parent */
    u8 field_0x06;                   /* 0x06 */
    u8 parent;                       /* 0x07: 0xFF = none */
    u8 field_0x08;                   /* 0x08 */
    u8 type;                         /* 0x09 */
    u8 field_0x0a;                   /* 0x0A */
    u8 tex_no;                       /* 0x0B */
    u8 vtx_type;                     /* 0x0C */
    u8 loop_flag;                    /* 0x0D */
    u8 scale_axis;                   /* 0x0E */
    u8 ang_axis;                     /* 0x0F */
    tagVec pos;                      /* 0x10 */
    tagVec vtx[4];                   /* 0x20 */
    float width;                     /* 0x60 */
    float height;                    /* 0x64 */
    u8 color[4];                     /* 0x68 */
    u8 end_color[4];                 /* 0x6C */
    tagVec ang;                      /* 0x70: in degrees */
    u8 blend_type;                   /* 0x80 */
    u8 stop_flag;                    /* 0x81 */
    u8 trans_type;                   /* 0x82 */
    u8 tex_no2;                      /* 0x83 */
    u8 anm_flag;                     /* 0x84 */
    u8 trans_arg;                    /* 0x85 */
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
    s32 unit_num;                    /* 0x00: places for units */
    s32 use_num;                     /* 0x04: units in use */
    s32 field_0x08;                  /* 0x08 ? */
    u32 set_flag[8];                 /* 0x0C: a bit for each class: it is there */
    u32 hide_flag[8];                /* 0x2C: it is not drawn */
    ID_UNIT* root;                   /* 0x4C: the first one without a parent */
    ID_UNIT* unit_buff;              /* 0x50: all units */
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
