#ifndef MOTION_H
#define MOTION_H

#include "types.h"
#include "vec.h"

class cParts;
struct CAMERA;
class cModel;
struct tagVec;

struct MOTION_INFO {
    float field_0x00;      /* 0x00 */
    u8 field_0x04[4];      /* 0x04 */
    float field_0x08;      /* 0x08 */
    u8 field_0x0c[4];      /* 0x0C */
    float field_0x10;      /* 0x10 */
    u8 field_0x14[0xC];    /* 0x14 */
    Vec field_0x20;        /* 0x20 */
    float field_0x30;      /* 0x30 */
    u8 field_0x34[0xC];    /* 0x34 */
    float field_0x40;      /* 0x40 */
    u8 field_0x44[0xC];    /* 0x44 */
    Vec field_0x50;        /* 0x50 */
    Vec field_0x60;        /* 0x60 */
    Vec field_0x70;        /* 0x70 */
    void* data;            /* 0x80 */
    u32* key;              /* 0x84: the keys of each track */
    u16 key_no[4][3];      /* 0x88: where in the keys a track is, for each axis */
    float max_frame;       /* 0xA0 */
    float frame;           /* 0xA4 */
    float field_0xa8;      /* 0xA8 */
    float field_0xac;      /* 0xAC */
    u8* track_kind;        /* 0xB0: what a track moves */
    u8 (*track_type)[2];   /* 0xB4 */
    u16 field_0xb8;        /* 0xB8 */
    u16 field_0xba;        /* 0xBA */
    u16 flag;              /* 0xBC */
    u16 field_0xbe;        /* 0xBE */
    int state;             /* 0xC0 */
    void* field_0xc4;      /* 0xC4 */
    int field_0xc8;        /* 0xC8 */
    u8 field_0xcc;         /* 0xCC */
    u8 se_no;              /* 0xCD: a sound effect to play now, 0 = none */
    u8 field_0xce[6];      /* 0xCE */
    float field_0xd4;      /* 0xD4: the frame of the sequence */
    float field_0xd8;      /* 0xD8 */
    u16 field_0xdc;        /* 0xDC: the number of its frames */
    u8 field_0xde;         /* 0xDE */
    u8 field_0xdf[5];      /* 0xDF */
    void* field_0xe4;      /* 0xE4 ? */
    u8 track_num;          /* 0xE8 */
    u8 field_0xe9[7];      /* 0xE9 */
};

/* One track of a motion at one time */
struct _HERMITE_SET {
    float frame;
    float max_frame;
    int field_0x8;
    u8 type; /* 0xC */
    u32 key; /* 0x10 */
};

cParts* PartsWorldPosCalc(cModel*);
void MotionBlendOff(cModel*);
void MotionPause(cModel*);
void MotionPlay(cModel*);
void MotionClear(cModel*, u32);
void MotionSetCore(cModel*, MOTION_INFO*, void*, void*, u8, u16, u16);
int MotionMove(cModel*, CAMERA*);
int MotionMoveSub(cModel*, MOTION_INFO*);
void MotionMoveCore(cModel*, MOTION_INFO*, CAMERA*);
void MotionHokan(cModel*, MOTION_INFO*);
void MotionGetSpeed(cModel*, MOTION_INFO*, u8, tagVec*, tagVec*);
void MotionAddSpeed(cModel*, MOTION_INFO*, tagVec*, tagVec*);
int MotionSequenceCtrl(MOTION_INFO*);
int FcvGetMaxFrame(void*);
float MotionGetMaxFrame(MOTION_INFO*);
float MotionGetCurrentFrame(MOTION_INFO*);
int MotionCheckCrossFrame(MOTION_INFO*, float);
int MotionGetState(cModel*);
int HermiteInterpolation(_HERMITE_SET*, float*, u16*, bool);
int Fcc_next_axis_addr(u8, u16);

/* How far a sequence is, 0 to 255. */
#define MotionFrame255(info) ((u8)((info)->field_0xd4 * 255.0f / (info)->field_0xdc))

#endif
