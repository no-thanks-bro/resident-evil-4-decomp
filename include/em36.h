#ifndef EM36_H
#define EM36_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cObj;
class cObj16;
class cModelInfo;

/* A parasite in its body; only the infrared sight shows it. */
struct EM36_PARASITE {
    cObj* obj;                        /* 0x00: its model */
    s16 hp;                           /* 0x04 */
    u8 field_0x6[0x2];                /* 0x06 */
    u32 yarare;                       /* 0x08: its number in EM36_WORK::yarare */
    /* size 0xC */
};

/* What a Regenerador has in addition to every enemy. */
struct EM36_WORK {
    u32 flag;                         /* 0x00 */
    s32 field_0x4;                    /* 0x04 */
    s32 field_0x8;                    /* 0x08 */
    s32 field_0xc;                    /* 0x0C */
    float field_0x10;                 /* 0x10 */
    s32 field_0x14;                   /* 0x14 */
    s32 field_0x18;                   /* 0x18 */
    u8 field_0x1c[0xc];               /* 0x1C */
    float field_0x28;                 /* 0x28 */
    u8 field_0x2c[0x4];               /* 0x2C */
    YARARE_INFO yarare[30];           /* 0x30 */
    float pl_ang;                     /* 0x7B0: to the player, on the way there */
    float pl_ang_abs;                 /* 0x7B4 */
    float sub_ang;                    /* 0x7B8: the same for his partner */
    float sub_ang_abs;                /* 0x7BC */
    float sub_dist;                   /* 0x7C0: square of the distance to the partner */
    float target_ang;                 /* 0x7C4: the same for the one it goes for */
    float target_ang_abs;             /* 0x7C8 */
    float target_dist;                /* 0x7CC */
    float pl_route;                   /* 0x7D0: how long the way to the player is */
    float sub_route;                  /* 0x7D4 */
    u8 field_0x7d8[0x8];              /* 0x7D8 */
    Vec pl_pos;                       /* 0x7E0: the next point of the way to the player */
    Vec sub_pos;                      /* 0x7F0 */
    Vec target_pos;                   /* 0x800 */
    cEm* target;                      /* 0x810 */
    EM36_PARASITE parasite[5];        /* 0x814 */
    cObj16* field_0x850[7][3];        /* 0x850: by the number of the part, as Em36SetPartsModel takes it */
    cModelInfo* parts_info[7];        /* 0x8A4 */
    u32 lost;                         /* 0x8C0: the parts that are shot off, one bit for each */
    s32 lost_time[7];                 /* 0x8C4: frames until a part has grown again */
    Vec field_0x8e0;                  /* 0x8E0 */
    s16 field_0x8f0;                  /* 0x8F0 */
    u8 field_0x8f2[0x2];              /* 0x8F2 */
    float field_0x8f4;                /* 0x8F4 */
    float field_0x8f8;                /* 0x8F8 */
    u8 field_0x8fc[0x4];              /* 0x8FC */
    Vec field_0x900;                  /* 0x900 */
    s32 field_0x910;                  /* 0x910 */
    float field_0x914;                /* 0x914 */
    float needle[14];                 /* 0x918: how far each needle is out, 0 to 1 */
    s32 field_0x950;                  /* 0x950 */
    s32 field_0x954;                  /* 0x954 */
    s32 field_0x958;                  /* 0x958 */
    s32 field_0x95c;                  /* 0x95C */
    u32 field_0x960;                  /* 0x960 */
    u32 voice_id;                     /* 0x964 */
    s16 voice_wait;                   /* 0x968: frames until it breathes again */
    s16 field_0x96a;                  /* 0x96A */
    s16 field_0x96c;                  /* 0x96C */
    s8 field_0x96e;                   /* 0x96E */
    u8 field_0x96f;                   /* 0x96F */
    u8 field_0x970;                   /* 0x970 */
    u8 field_0x971;                   /* 0x971 */
    u8 field_0x972;                   /* 0x972 */
    u8 field_0x973;                   /* 0x973 */
    u8 field_0x974;                   /* 0x974 */
    u8 field_0x975;                   /* 0x975 */
    /* size 0x980 */
};

class cEm36 : public cEm {
public:
    EM36_WORK wk;                     /* 0x4D0 */
    /* size 0xE50 */

    virtual void move();
    virtual void setR307Appear();
    virtual int ckFindPL();
    virtual void setFindPL();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em36SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
