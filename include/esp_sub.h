#ifndef ESP_SUB_H
#define ESP_SUB_H

#include "types.h"
#include "gx.h"

/* The special parents: the effect stands in front of the camera. */
#define IS_SCREEN_PARTS(no) ((no) >= 0xF8 && (no) <= 0xFD)

/* How the corners of an effect are brought to the screen: cEsp::field_0x13 */
enum { ESP_POS_2D, ESP_POS_3D, ESP_POS_SCREEN };

struct ESPSEQ_CONTROL;
struct cEffectCore;
class cEsp;
class cModel;
struct tagVec;

struct ESP_VECTOR {
    float x;
    float y;
    float z;
};

/* One line of an effect file. A value with a "rand" beside it is changed by -rand to +rand. */
struct cEspSeqTbl {
    u8 field_0x00;          /* 0x00 */
    u8 id;                  /* 0x01: kind of effect */
    u8 tex_id;              /* 0x02 */
    u8 field_0x03;          /* 0x03 */
    u16 start;              /* 0x04: frame of the file in which it is made */
    u8 model_no;            /* 0x06: a model of the room, 0 = none */
    u8 parts_no;            /* 0x07 */
    u32 flag;               /* 0x08 */
    ESP_VECTOR pos;         /* 0x0C */
    ESP_VECTOR pos_rand;    /* 0x18 */
    ESP_VECTOR speed;       /* 0x24 */
    float speed_rate;       /* 0x30 */
    ESP_VECTOR speed_rand;  /* 0x34 */
    ESP_VECTOR accel;       /* 0x40 */
    ESP_VECTOR accel_rand;  /* 0x4C */
    ESP_VECTOR ang;         /* 0x58: in degrees */
    ESP_VECTOR ang_rand;    /* 0x64 */
    ESP_VECTOR ang_speed;   /* 0x70 */
    ESP_VECTOR ang_speed_rand; /* 0x7C */
    float width;            /* 0x88 */
    float height;           /* 0x8C */
    float size_rand;        /* 0x90 */
    float scale_speed;      /* 0x94 */
    float scale_rate;       /* 0x98 */
    _GXColor color;         /* 0x9C */
    float r_rate;           /* 0xA0 */
    float g_rate;           /* 0xA4 */
    float b_rate;           /* 0xA8 */
    float a_rate;           /* 0xAC */
    u16 fade_in_time;       /* 0xB0 */
    u16 keep_time;          /* 0xB2 */
    u16 move_start;         /* 0xB4 */
    u16 scale_start;        /* 0xB6 */
    u16 life;               /* 0xB8 */
    u16 time;               /* 0xBA */
    u8 anm_no;              /* 0xBC */
    u8 anm_speed;           /* 0xBD */
    u16 anm_count;          /* 0xBE */
    u8 parent_time;         /* 0xC0 */
    u8 field_0xc1;          /* 0xC1 */
    u8 blend;               /* 0xC2 */
    u8 type;                /* 0xC3 */
    u8 field_0xc4;          /* 0xC4 */
    u8 mask_tex_id;         /* 0xC5 */
    u8 fade_start;          /* 0xC6 */
    u8 fade_end;            /* 0xC7 */
    /* What the rest means depends on the kind of effect. */
    s8 prm[4];              /* 0xC8 */
    int prm_int[3];         /* 0xCC */
    ESP_VECTOR prm_vec[3];  /* 0xD8 */
    u8 prm_sub[4];          /* 0xFC */
    u8 field_0x100[4];      /* 0x100 */
    u8 gen_path_no;         /* 0x104: the path along which kind 2 makes them */
    u8 gen_path_file;       /* 0x105 */
    u8 gen_path_pos;        /* 0x106: where on it, in hundredths */
    u8 gen_path_pos_rand;   /* 0x107 */
    /* For a line that is a generator. */
    u8 is_gen;              /* 0x108 */
    u8 gen_id;              /* 0x109: its kind, 0xFF = the file is repeated */
    u8 field_0x10a;         /* 0x10A */
    u8 gen_flag;            /* 0x10B */
    u8 gen_wait;            /* 0x10C: frames between two effects */
    u8 gen_num;             /* 0x10D: how many more at once */
    s8 gen_rnd;             /* 0x10E */
    u8 field_0x10f;         /* 0x10F */
    s16 gen_life;           /* 0x110 */
    u8 field_0x112[6];      /* 0x112 */
    ESP_VECTOR gen_path_scale; /* 0x118: in tenths, 0 = as it is */
    u8 gen_size;            /* 0x124: how these change until the end */
    u8 gen_speed;           /* 0x125 */
    u8 gen_alpha;           /* 0x126 */
    s8 gen_wait_change;     /* 0x127 */
    u8 gen_wait_rand;       /* 0x128 */
    u8 gen_path_ang_x;      /* 0x129: 256 = one turn */
    u8 gen_path_ang_y;      /* 0x12A */
    u8 gen_path_flag;       /* 0x12B: 0x1, 0x2 = the effects look along the path */
};

void EspCommonTrans(cEsp*);
int EspEstSetSelect(u32, u8, u32, cEsp**, int);
int EspSeqSet(cEspSeqTbl*, cEffectCore*, u32*, cModel*, float ((*)[4])[4], u32, float, cEsp**, ESPSEQ_CONTROL*, tagVec*);
u64 GetBlendMode(u8);
int EspTransPoly(cEsp*, tagVec*, tagVec*, _GXColor, u16);
int EspCalcViewPos(tagVec*, tagVec*, float ((*)[4])[4], int);
int EspCalcVertex3D(int (*)[4], tagVec*, tagVec*, float ((*)[4])[4], int);
int EspCalcVertex2D(int (*)[4], tagVec*, float ((*)[4])[4], int);
int EspCalcVertexScr(int (*)[4], tagVec*, float ((*)[4])[4], int, bool);
void EspTrans3D(cEsp*, int (*)[4], tagVec*, _GXColor, u16);
void EspTrans2D(cEsp*, int (*)[4], tagVec*, _GXColor, u16);
int EspCalcVertexSimmer(cEsp*, tagVec*, tagVec, float ((*)[4])[4], float, _GXColor, int);
int Esp08_CalcVertexSimmer(cEsp*, tagVec*, tagVec, float ((*)[4])[4], float, _GXColor, int&);
int Esp18_CalcVertexSimmer(cEsp*, tagVec*, tagVec*, float ((*)[4])[4]);
void EspTransMesh(cEsp*, int, int, _GXColor, u16);
void EspMTXInverse(float ((*)[4])[4], float ((*)[4])[4]);
int EspCalcVertexScissor(tagVec*, tagVec*, float ((*)[4])[4], int);
void EspTransFan(cEsp*, int, _GXColor, u16);
void EspGetScissorPos(int (*)[4], tagVec*, int, int);
void EspCommonTransVu1(cEsp*);

#endif
