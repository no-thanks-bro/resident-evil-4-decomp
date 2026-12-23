#ifndef PL0F_H
#define PL0F_H

#include "types.h"
#include "em.h"
#include "em_cloth.h"
#include "vec.h"

class cObj;
class cObjChain;

/* A point of the boat that floats: 0 = the bow, 1 = the stern */
struct PL0F_POINT {
    u32 pull;                        /* 0x00: the rope holds it at pull_pos in this frame */
    Vec offset;                      /* 0x10: from the middle of the boat */
    Vec pos;                         /* 0x20 */
    Vec old_pos;                     /* 0x30 */
    Vec speed;                       /* 0x40 */
    Vec pull_pos;                    /* 0x50: the other end of the rope */
    float len;                       /* 0x60: of the rope */
    float dist[2];                   /* 0x64: to each point */
};

struct PL0F_WORK {
    u32 flag;                        /* 0x00: 0x1 = he is on board, 0x2 = the engine pulls */
    int time;                        /* 0x04 */
    int time2;                       /* 0x08 */
    int count;                       /* 0x0C */
    cEm* boss;                       /* 0x10: the monster that pulls the boat */
    u8 field_0x14[0xc];              /* 0x14 */
    Vec shake;                       /* 0x20 */
    Vec shake_ang;                   /* 0x30 */
    u8 field_0x40[0x14];             /* 0x40 */
    float tiller_ang;                /* 0x54 */
    float roll_wave;                 /* 0x58 */
    float pitch_wave;                /* 0x5C */
    float roll;                      /* 0x60 */
    float pitch;                     /* 0x64 */
    int field_0x68;                  /* 0x68 */
    float speed;                     /* 0x6C */
    float slip_ang;                  /* 0x70: from where it looks to where it goes */
    float slip_abs;                  /* 0x74: the same without the sign */
    int engine_time;                 /* 0x78: how long the engine has pulled */
    int wave_time;                   /* 0x7C: until the next waves */
    int engine_se;                   /* 0x80 */
    u8 core;                         /* 0x84: its effects */
    u8 fell;                         /* 0x85: he has been in the water before */
    u8 towed;                        /* 0x86 */
    u8 arrow;                        /* 0x87: the side that is shown, 1 = left, 2 = right */
    Vec boss_pos[10];                /* 0x90: where the monster was in the last frames */
    u32 boss_pos_no;                 /* 0x130 */
    u32 tiller;                      /* 0x134: 0x1 = ahead, 0x2 = back, 0x4 = right, 0x8 = left */
    u8 field_0x138[8];               /* 0x138 */
    Vec land_pos;                    /* 0x140: where he goes ashore */
    float land_ang;                  /* 0x150 */
    CLOTH_INFO cloth;                /* 0x154: the rope */
    cObjChain* chain;                /* 0x1B4 */
    cObj* anchor;                    /* 0x1B8 */
    PL0F_POINT point[2];             /* 0x1C0 */
};

/* The boat on the lake */
class cPl0f : public cEm {
public:
    PL0F_WORK wk;                    /* 0x4D0 */

    virtual void move();
    virtual void setPos(tagVec*, float);
    virtual void setBossStart(tagVec*, float);
    virtual void stopEngine();

    void setTiller();
    void setTillerFront();
};

bool testSearchEm2f(cEm*);

#endif
