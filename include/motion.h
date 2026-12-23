#ifndef MOTION_H
#define MOTION_H

#include "types.h"
#include "vec.h"

class cParts;
struct CAMERA;
class cModel;
struct tagVec;

struct ATTACH_CAMERA;

/* MOTION_INFO::flag */
enum {
    MOTION_BACK = 0x2,         /* from the last frame to the first */
    MOTION_LOOP = 0x4,
    MOTION_STOP = 0x8,
    MOTION_MIRROR = 0x40,      /* left and right are exchanged */
    MOTION_NO_CAMERA = 0x100,
    MOTION_SEQ_BACK = 0x1000   /* the sequence itself goes backwards */
};

/* What a step of a motion came to */
enum {
    MOTION_STATE_LOOP = 1,     /* it begins again */
    MOTION_STATE_LOOP_BACK = 2,
    MOTION_STATE_END = 4,
    MOTION_STATE_END_BACK = 8
};

/* What a sequence says for one of its frames */
union MOTION_SEQ {
    struct {
        u8 flag;
        u8 se_no;          /* 0x1: a sound effect to play, 0 = none */
        u16 frame;         /* 0x2: the frame of the motion, in parts of 64 */
    };
    u32 all;
};

/* Where in its keys a track is, for each axis */
struct MOTION_KEY_NO {
    u16 ang[3];
    u16 pos[3];
};

struct MOTION_INFO {
    Vec speed;             /* 0x00: the last way */
    Vec ang;               /* 0x10: where the motion itself has turned to */
    Vec old_ang;           /* 0x20 */
    Vec loop_ang;          /* 0x30: from the first to the last frame */
    Vec pos;               /* 0x40: where the motion itself has gone to */
    Vec old_pos;           /* 0x50 */
    Vec loop_pos;          /* 0x60: from the first to the last frame */
    Vec calc_pos;          /* 0x70: the place for which its parts were computed */
    void* data;            /* 0x80 */
    u32* key;              /* 0x84: the keys of each track */
    union {
        u16 key_no[4][3];  /* 0x88: where in the keys a track is, for each axis */
        MOTION_KEY_NO root_key[2]; /* 0x88: for the motion as a whole, and for one that is mixed in */
    };
    float max_frame;       /* 0xA0 */
    float frame;           /* 0xA4 */
    float now_frame;       /* 0xA8: the last frame that was shown */
    float old_frame;       /* 0xAC: the one before */
    u8* track_kind;        /* 0xB0: what a track moves */
    u16* track_type;       /* 0xB4: 4 bits what it is for, 4 how its keys are stored; before it, in the high byte, the value it moves */
    u16 pos_track;         /* 0xB8: the track that moves the whole model, 0xFFFF = none */
    u16 ang_track;         /* 0xBA: the one that turns it */
    u16 flag;              /* 0xBC */
    u16 end_state;         /* 0xBE: MOTION_STATE_...: whether it has come to its end in this frame */
    int state;             /* 0xC0 */
    MOTION_SEQ* seq;       /* 0xC4: a line for each frame, NULL = every frame of the motion */
    MOTION_SEQ next_seq;   /* 0xC8 */
    union {
        MOTION_SEQ now_seq; /* 0xCC */
        struct {
            u8 seq_flag;   /* 0xCC: the marks of the sequence for this frame */
            u8 se_no;      /* 0xCD: a sound effect to play now, 0 = none */
        };
    };
    MOTION_SEQ old_seq;    /* 0xD0 */
    float seq_frame;       /* 0xD4: the frame of the sequence */
    float seq_speed;       /* 0xD8: how many frames it goes on each time */
    u16 seq_max_frame;     /* 0xDC: the number of its frames */
    u8 hokan_num;          /* 0xDE: how many frames the last pose goes over into the motion */
    u8 hokan_count;        /* 0xDF: how many of them are left */
    float blend_ratio;     /* 0xE0 */
    ATTACH_CAMERA* attach_camera; /* 0xE4: a camera that the motion moves too */
    u8 track_num;          /* 0xE8 */
    u8 field_0xe9[7];      /* 0xE9 */
};

/* One track of a motion at one time */
struct _HERMITE_SET {
    float frame;
    float max_frame;
    u32 field_0x8;
    u8 type; /* 0xC: how its keys are stored */
    u32 key; /* 0x10 */
};

void PartsWorldPosCalc(cModel*);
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
u16 FcvGetMaxFrame(void*);
float MotionGetMaxFrame(MOTION_INFO*);
float MotionGetCurrentFrame(MOTION_INFO*);
int MotionCheckCrossFrame(MOTION_INFO*, float);
int MotionGetState(cModel*);
int HermiteInterpolation(_HERMITE_SET*, float*, u16*, bool);
int Fcc_next_axis_addr(u8, u16);

/* How far a sequence is, 0 to 255. */
#define MotionFrame255(info) ((u8)((info)->seq_frame * 255.0f / (info)->seq_max_frame))

#endif
