#ifndef EM31_H
#define EM31_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "em_cloth.h"
#include "camera.h"

class cModelInfo;
class cObj;
class cObj16;
class cObjPillar;
class cPlayer;
class cEm31;

/* One of the four eyes on its legs. */
struct EM31_EYE {
    u8 state;                         /* 0x0: 0, 1 = open, 2, 3 = shut, 4, 5 = broken */
    u8 shut;                          /* 0x1 */
    u8 lid_no;                        /* 0x2: the part that turns when it shuts */
    u8 parts_no;                      /* 0x3 */
    s32 timer;                        /* 0x4 */
    float lid_ang;                    /* 0x8 */
    float open_y;                     /* 0xC */
    float shut_y;                     /* 0x10 */
    s32 hp;                           /* 0x14 */
    cObj* obj;                        /* 0x18 */
    /* size 0x1C */
};

/* What em31 has in addition to every enemy. */
struct EM31_WORK {
    u32 flag;                         /* 0x0 */
    s32 timer;                        /* 0x4 */
    u8 field_0x8[0x4];                /* 0x8 */
    s32 dir;                          /* 0xC */
    u8 field_0x10[0x10];              /* 0x10 */
    Vec jump_move;                    /* 0x20 */
    YARARE_INFO yarare0;            /* 0x30 */
    YARARE_INFO yarare1;            /* 0x70 */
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
    YARARE_INFO field_0x6b0;          /* 0x6B0 */
    YARARE_INFO field_0x6f0;          /* 0x6F0 */
    YARARE_INFO field_0x730;          /* 0x730 */
    u8 field_0x770[0x40];             /* 0x770 */
    float route_ang;                  /* 0x7B0 */
    float route_ang_abs;                /* 0x7B4 */
    u8 field_0x7b8[0x8];              /* 0x7B8 */
    float target_ang;                 /* 0x7C0 */
    float target_ang_abs;                /* 0x7C4 */
    u8 field_0x7c8[0x8];              /* 0x7C8 */
    Vec route_pos;                    /* 0x7D0 */
    u8 field_0x7e0[0x10];             /* 0x7E0 */
    Vec target_pos;                   /* 0x7F0 */
    u8 field_0x800[0x4];              /* 0x800 */
    cEm31* parent;                    /* 0x804 */
    cEm31* body;                      /* 0x808 */
    cObj16* tentacle[4];              /* 0x80C */
    cObjPillar* pillar;               /* 0x81C */
    cObj* obj;                        /* 0x820 */
    s32 field_0x824;                  /* 0x824 */
    u8 field_0x828[0x60];             /* 0x828 */
    CLOTH_INFO cloth0;                /* 0x888 */
    CLOTH_INFO cloth1;                /* 0x8E8 */
    cModelInfo* field_0x948;          /* 0x948 */
    u8 field_0x94c[0x4];              /* 0x94C */
    CAMERA camera;                    /* 0x950 */
    Vec jump_pos;                     /* 0xA90 */
    u8 core_kind;                     /* 0xAA0 */
    u8 field_0xaa1[0x3];              /* 0xAA1 */
    s32 atk_wait;                     /* 0xAA4 */
    s32 dash_wait;                    /* 0xAA8 */
    s32 berserk_time;                 /* 0xAAC */
    s32 down_time;                    /* 0xAB0 */
    s32 smoke_wait;                   /* 0xAB4 */
    s32 act_wait;                     /* 0xAB8 */
    s32 total_damage;                 /* 0xABC */
    u32 voice_id;                     /* 0xAC0 */
    u32 breath_id;                    /* 0xAC4 */
    s16 breath_wait;                  /* 0xAC8 */
    u8 field_0xaca[0x2];              /* 0xACA */
    s32 field_0xacc;                  /* 0xACC */
    s16 tentacle_se_wait;             /* 0xAD0 */
    s16 shut_time;                    /* 0xAD2 */
    EM31_EYE eye[4];                  /* 0xAD4 */
    u8 hit;                           /* 0xB44 */
    u8 avoid;                         /* 0xB45 */
    u8 atk_enable;                    /* 0xB46 */
    u8 throw_count;                   /* 0xB47 */
    u8 down_rate;                     /* 0xB48 */
    u8 down_type;                     /* 0xB49 */
    /* size 0xB50 */
};

class cEm31 : public cEm {
public:
    EM31_WORK wk;                     /* 0x4D0 */
    /* size 0x1020 */

    virtual void move();
    virtual bool ckDownEnable();
    virtual void setDownBody();
    virtual void setDownCancel();
    virtual void setHitCrane(tagVec* pos);
    virtual void setDie();
    virtual void setDieNormal();
    virtual void setDieCancel();
    virtual void setAppearCancel();
    virtual int ckRocketEnable();
    virtual void setCranePos(u8 no);

    void setDamage();
    void setDamageCrane(u8);
    bool ckAtkEnable();
    void setAtk(u8);
    void setDashAtk();
    void setWait();
    void setClimb();
    void setPillarThrow();
    void setBerserkStart();
    void setBerserkEnd();
    void setJump();
    void setStamp(u8);
    void setCatch();
    void setCatchHit();
    void setStepCatch();
    void setStepCatchHit();
    void setDmNormal();
    void setDown(u8);
    void setDownDamage();
    bool ckWeakDamage();
    int getTotalDamage();
    bool ckBerserk();
    bool ckAtkHit();
    int ckEyeBreak();
    void setVoice(u32, int);
};

void Em31ClothSet(cEm*, CLOTH_INFO*);
void Em31ClothMove(cEm*, CLOTH_INFO*);
void Em31ClothSet2(cEm*, CLOTH_INFO*);
void Em31ClothMove2(cEm*, CLOTH_INFO*);
void Em31ClothSet3(cEm*, CLOTH_INFO*);
void Em31ClothMove3(cEm*, CLOTH_INFO*);

#endif
