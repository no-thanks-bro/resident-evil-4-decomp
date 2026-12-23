#ifndef PL0E_H
#define PL0E_H

#include "types.h"
#include "em.h"
#include "motion.h"
#include "vec.h"

class cObj;
struct tagPATH_HEADER;

struct PL0E_WORK {
    u32 flag;                        /* 0x00: 0x1 = in the air, 0x2 = on the second way, 0x4 = the wave got him, 0x8 = a trick is done */
    int se_time;                     /* 0x04: until the engine stops in a jump */
    u8 field_0x08[0x8];              /* 0x08 */
    int fall;                        /* 0x10: the jump goes down */
    float ang_old;                   /* 0x14: where it looked in the last frame */
    u8 field_0x18[0x8];              /* 0x18 */
    Vec shake;                       /* 0x20 */
    Vec shake_ang;                   /* 0x30 */
    u8 field_0x40[0x18];             /* 0x40 */
    float roll_wave;                 /* 0x58 */
    float pitch_wave;                /* 0x5C */
    float roll;                      /* 0x60 */
    float pitch;                     /* 0x64 */
    int field_0x68;                  /* 0x68 */
    float speed;                     /* 0x6C */
    float slip_ang;                  /* 0x70: from where it looks to where it goes */
    float slip_abs;                  /* 0x74: the same without the sign */
    u8 field_0x78[0x4];              /* 0x78 */
    int wave_time;                   /* 0x7C */
    u8 field_0x80[0x4];              /* 0x80 */
    u8 core;                         /* 0x84: its effects */
    u8 field_0x85;                   /* 0x85 */
    u8 field_0x86;                   /* 0x86 */
    u8 field_0x87[0x5];              /* 0x87 */
    u32 tiller;                      /* 0x8C: 0x1 = ahead, 0x2 = back, 0x4 = right, 0x8 = left */
    cObj* flood;                     /* 0x90: the water that comes after him */
    u8 field_0x94[0x4];              /* 0x94 */
    cObj* rail_obj;                  /* 0x98: moves along the way */
    tagPATH_HEADER* rail;            /* 0x9C: the way */
    float rail_speed;                /* 0xA0 */
    float rail_pos;                  /* 0xA4: how far it is on the way */
    float rail_len;                  /* 0xA8 */
    u16 rail_key;                    /* 0xAC */
    Vec rail_now;                    /* 0xB0: the point of the way */
    Vec rail_old;                    /* 0xC0 */
    Vec ofs;                         /* 0xD0: from there to the boat */
    float ofs_speed;                 /* 0xE0: to the side */
    float jump_speed;                /* 0xE4 */
    float field_0xe8;                /* 0xE8 */
    float field_0xec;                /* 0xEC */
    float flood_dist;                /* 0xF0: how far the water is behind him */
    int die_time;                    /* 0xF4 */
    float field_0xf8;                /* 0xF8 */
    float cam_rate;                  /* 0xFC: 1 = the camera is far away */
    u8 field_0x100[0x20];            /* 0x100 */
    Vec center;                      /* 0x120 */
    u8 field_0x130[0x4];             /* 0x130 */
    u32 engine_se;                   /* 0x134 */
    u16 engine_pitch;                /* 0x138 */
    u8 jump_num;                     /* 0x13A */
    u8 field_0x13b;                  /* 0x13B */
    float lean;                      /* 0x13C: -255 = to the left, 255 = to the right */
    u32 mot_blend;                   /* 0x140 */
    u32 mot_frame;                   /* 0x144 */
    u32 mot_frame_old;               /* 0x148 */
    u8 field_0x14c[0x4];             /* 0x14C */
    MOTION_INFO lean_mot;            /* 0x150 */
};

/* The boat with which he flees along the way */
class cPl0e : public cEm {
public:
    PL0E_WORK wk;                    /* 0x4D0 */

    virtual void move();
    virtual void setPos(tagVec*, float);
    virtual void stopEngine();
    virtual void setRail(u32);
    virtual void set2ndRail();
    virtual void setRide();

    void setTiller();
    void setTillerFront();
};

#endif
