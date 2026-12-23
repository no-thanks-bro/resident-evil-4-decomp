#ifndef EM38_H
#define EM38_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "motion.h"
#include "camera.h"

class cCtrl;
class cObj;
class cPlayer;
class cEm38;

/* One of the two covers in the wall, behind which an arm waits. */
struct EM38_COVER {
    u8 step;                          /* 0x00 */
    u8 field_0x1;                     /* 0x01 */
    u8 parts;                         /* 0x02 */
    u8 parts2;                        /* 0x03 */
    s16 wait;                         /* 0x04 */
    s16 time;                         /* 0x06 */
    s16 turn;                         /* 0x08 */
    s16 life;                         /* 0x0A */
    s16 eff_wait;                     /* 0x0C */
    float wave;                       /* 0x10 */
    float ang;                        /* 0x14 */
    float speed;                      /* 0x18 */
    cEm38* em;                        /* 0x1C */
    /* size 0x20 */
};

/* What Salazar has in addition to every enemy. */
struct EM38_WORK {
    u32 flag;                         /* 0x0 */
    s32 field_0x4;                    /* 0x4 */
    s32 field_0x8;                    /* 0x8 */
    s32 field_0xc;                    /* 0xC */
    u8 field_0x10[0x20];              /* 0x10 */
    YARARE_INFO field_0x30;           /* 0x30 */
    YARARE_INFO field_0x70;           /* 0x70 */
    YARARE_INFO field_0xb0;           /* 0xB0 */
    YARARE_INFO field_0xf0;           /* 0xF0 */
    YARARE_INFO field_0x130;          /* 0x130 */
    YARARE_INFO field_0x170;          /* 0x170 */
    YARARE_INFO field_0x1b0;          /* 0x1B0 */
    YARARE_INFO field_0x1f0;          /* 0x1F0 */
    YARARE_INFO field_0x230;          /* 0x230 */
    YARARE_INFO field_0x270;          /* 0x270 */
    YARARE_INFO field_0x2b0;          /* 0x2B0 */
    YARARE_INFO field_0x2f0;          /* 0x2F0 */
    YARARE_INFO field_0x330;          /* 0x330 */
    YARARE_INFO field_0x370;          /* 0x370 */
    YARARE_INFO field_0x3b0;          /* 0x3B0 */
    YARARE_INFO field_0x3f0;          /* 0x3F0 */
    YARARE_INFO field_0x430;          /* 0x430 */
    YARARE_INFO field_0x470;          /* 0x470 */
    YARARE_INFO field_0x4b0;          /* 0x4B0 */
    YARARE_INFO field_0x4f0;          /* 0x4F0 */
    YARARE_INFO field_0x530;          /* 0x530 */
    YARARE_INFO field_0x570;          /* 0x570 */
    YARARE_INFO field_0x5b0;          /* 0x5B0 */
    YARARE_INFO field_0x5f0;          /* 0x5F0 */
    YARARE_INFO field_0x630;          /* 0x630 */
    YARARE_INFO field_0x670;          /* 0x670 */
    float field_0x6b0;                /* 0x6B0 */
    float field_0x6b4;                /* 0x6B4 */
    float field_0x6b8;                /* 0x6B8 */
    float field_0x6bc;                /* 0x6BC */
    float field_0x6c0;                /* 0x6C0 */
    float field_0x6c4;                /* 0x6C4 */
    float field_0x6c8;                /* 0x6C8 */
    u8 field_0x6cc[0x4];              /* 0x6CC */
    Vec field_0x6d0;                  /* 0x6D0 */
    Vec field_0x6e0;                  /* 0x6E0 */
    Vec field_0x6f0;                  /* 0x6F0 */
    cEm* field_0x700;                 /* 0x700 */
    cEm38* body;                      /* 0x704 */
    cEm38* arm;                       /* 0x708 */
    cEm38* arm2;                      /* 0x70C */
    cEm38* head;                      /* 0x710 */
    cEm38* cover_em;                  /* 0x714 */
    cModelInfo* model;                /* 0x718 */
    EM38_COVER cover[2];              /* 0x71C */
    float neck_ang_x;                 /* 0x75C */
    float neck_ang_y;                 /* 0x760 */
    cObj* obj;                        /* 0x764 */
    s32 atk_wait;                     /* 0x768 */
    s32 parasite_wait;                /* 0x76C */
    s32 face_damage;                  /* 0x770 */
    cCtrl* ctrl11;                    /* 0x774 */
    s16 se_wait;                      /* 0x778 */
    u8 field_0x77a[0x2];              /* 0x77A */
    s32 voice_wait;                   /* 0x77C */
    u8 field_0x780[0x4];              /* 0x780 */
    s16 voice_wait2;                  /* 0x784 */
    u8 field_0x786[0x2];              /* 0x786 */
    s32 shell_wait;                   /* 0x788 */
    s32 count;                        /* 0x78C */
    u8 shell_step;                    /* 0x790 */
    u8 hit;                           /* 0x791 */
    u8 avoid;                         /* 0x792 */
    u8 eff_kind;                      /* 0x793 */
    u8 eff_kind2;                     /* 0x794 */
    u8 field_0x795[0x3];              /* 0x795 */
    float aim;                        /* 0x798 */
    s32 aim_hokan;                    /* 0x79C */
    u32 aim_frame;                    /* 0x7A0 */
    void* mot;                        /* 0x7A4 */
    void* mot2;                       /* 0x7A8 */
    void* mot3;                       /* 0x7AC */
    void* mot4;                       /* 0x7B0 */
    u8 field_0x7b4[0x8];              /* 0x7B4 */
    u32 mot_flag;                     /* 0x7BC */
    MOTION_INFO motion2;              /* 0x7C0 */
    MOTION_INFO shell_motion;         /* 0x8B0 */
    CAMERA camera;                    /* 0x9A0 */
    /* size 0xAE0 */
};

class cEm38 : public cEm {
public:
    EM38_WORK wk;                     /* 0x4D0 */
    /* size 0xFB0 */

    virtual void move();
    virtual bool ckDown();
    bool ckHeadUp();
    void setAtkWait(int);
    void setIn();
    bool ckIn();
    void setCritical();
    bool ckCritical();
    bool ckShellClose();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em38SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
