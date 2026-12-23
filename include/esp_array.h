#ifndef ESP_ARRAY_H
#define ESP_ARRAY_H

#include "types.h"
#include "gx.h"
#include "espgen.h"
#include "ps2otw.h"
#include "vec.h"

class cCoord;
class cEsp;
class cModel;
struct cEspSeqTbl;
struct tagGEOM_HEXAHEDRON;

enum { ESP_BE_ALIVE = 0x1 };   /* cEsp::be_flag: in use */

/* A sprite. Every kind has a class of its own, with its work behind these members. */
class cEsp {
public:
    cEffectCore core;     /* 0x00 */
    u8 be_flag;           /* 0x0C: ESP_BE_ALIVE */
    u8 id;                /* 0x0D: the kind, N of cEspN */
    u8 tex_id;            /* 0x0E */
    u8 field_0x0f;        /* 0x0F */
    u8 r_no;              /* 0x10 */
    u8 field_0x11;        /* 0x11 */
    u8 field_0x12;        /* 0x12 */
    u8 pos_type;          /* 0x13: ESP_POS_... */
    u16 fade_end;         /* 0x14: nearer to the camera than this it is not seen */
    u16 fade_start;       /* 0x16 */
    u32 flag;             /* 0x18: from the table */
    cModel* model;        /* 0x1C */
    u32 model_no;         /* 0x20: serial_no of the model */
    cCoord* parent;       /* 0x24: a part of the model, or pEffParentWorld */
    u8 parts_no;          /* 0x28: 0xF8 and more: special parents */
    u8 parent_time;       /* 0x29: when it leaves the parent; 0xFF = never */
    u16 flag2;            /* 0x2A: 0x1000 = does not move, 0x2000 = does not turn */
    u8 field_0x2c[4];     /* 0x2C */
    Vec pos;              /* 0x30 */
    Vec speed;            /* 0x40 */
    float speed_rate;     /* 0x50 */
    u8 field_0x54[0xC];   /* 0x54 */
    Vec accel;            /* 0x60 */
    Vec ang;              /* 0x70 */
    Vec ang_speed;        /* 0x80 */
    float width;          /* 0x90 */
    float height;         /* 0x94 */
    float scale;          /* 0x98 */
    float scale_speed;    /* 0x9C */
    float scale_rate;     /* 0xA0 */
    _GXColor start_color; /* 0xA4 */
    float r;              /* 0xA8: 0 to 255 */
    float g;              /* 0xAC */
    float b;              /* 0xB0 */
    float a;              /* 0xB4 */
    float r_rate;         /* 0xB8 */
    float g_rate;         /* 0xBC */
    float b_rate;         /* 0xC0 */
    float a_rate;         /* 0xC4 */
    u16 fade_in_time;     /* 0xC8 */
    u16 keep_time;        /* 0xCA */
    u16 move_start;       /* 0xCC */
    u16 scale_start;      /* 0xCE */
    u16 life;             /* 0xD0: 0 = no end */
    u16 time;             /* 0xD2 */
    u8 anm_no;            /* 0xD4 */
    u8 anm_speed;         /* 0xD5: 0x20 = one picture in a frame */
    u16 anm_count;        /* 0xD6 */
    float radius;         /* 0xD8 */
    float field_0xdc;     /* 0xDC */
    Mtx mat;              /* 0xE0 */
    u8 type;              /* 0x120: 0 = turned to the camera */
    u8 shift_rate;        /* 0x121: how much the picture behind it is shifted, 32 = twice as far */
    u16 mask_count;       /* 0x122 */
    u8 mask_no;           /* 0x124 */
    u8 mask_tex_id;       /* 0x125 */
    u8 blend;             /* 0x126 */
    u8 field_0x127;       /* 0x127 */
    OTW otw;              /* 0x128 */
    OT_TYPE ot_type;      /* 0x140 */
    s16 shimmer;          /* 0x144: of the types 3, 4 (tenths of a degree in a frame) and 7 (how far) */
    s16 field_0x146;      /* 0x146 */

    bool isEmpty() { return (be_flag & ESP_BE_ALIVE) == 0; }

    cEsp();
    virtual ~cEsp();
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();

    void* operator new(u32);
    int CommonMove();
    int ColorUpdate();
    int AnmMove();
    int ColorSet(_GXColor&);
    void ApplyMatrix(float ((*parent)[4])[4]);
};

/* The places in the picture of the four corners. */
struct ST4 {
    Vec v[4];
};

/* What the camera sees, in its own space and in the world */
extern tagGEOM_HEXAHEDRON _esp_l_box;
extern tagGEOM_HEXAHEDRON _esp_box;
/* By the kind of the effect. */
extern void (*EspTransTbl[0x100])(cEsp*);
extern cEsp* (*EspCreateTbl[0x100])();

int PullEsp(cEsp**, u8);
void PushEsp(cEsp*);
int EspMove();
float EspGetCameraPan();
float EspGetCameraPan2();
int EspTrans();
int EspArrayAlloc(u32);
int EspArrayFree();
void EspArrayClear();
cEsp* EspGetDmyPtr();
void EspOtSort(tagVec*, float, float, OT_TYPE, u16&);

#endif
