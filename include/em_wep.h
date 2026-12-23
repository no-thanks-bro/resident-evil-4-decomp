#ifndef EM_WEP_H
#define EM_WEP_H

#include "types.h"
#include "vec.h"
#include "camera.h"
#include "em_cloth.h"
#include "em.h"

class cModel;
struct ATK_INFO;
class cEm;
struct tagVec;

/* What a thrown or carried weapon does. */
enum EM_WEP_FLAG {
    EM_WEP_FLAG_KEEP_SCALE = 1,      /* the scale of the parent's part counts too */
    EM_WEP_FLAG_NO_TRANS = 2,        /* not drawn */
    EM_WEP_FLAG_CLOTH = 4            /* it has something that hangs */
};

struct EM_WEP_WORK {
    u32 flag;                        /* 0x00: EM_WEP_FLAG */
    u32 timer;                       /* 0x04 */
    s32 count;                       /* 0x08: how long it still flies, or has flown */
    u32 hit_timer;                   /* 0x0C: until then it goes through walls */
    u32 bounce_se;                   /* 0x10: 1 = no sound of the first bounce yet */
    u8 field_0x14[0xc];              /* 0x14 */
    u32 drop_timer;                  /* 0x20: how long it stays with its parent */
    CLOTH_INFO cloth;                /* 0x24 */
    cEm* parent;                     /* 0x84: who holds it */
    cEm* owner;                      /* 0x88: who has thrown it */
    u32 parent_parts;                /* 0x8C */
    s32 se_id;                       /* 0x90: the sound of the flight */
    s32 at_no;                       /* 0x94: its event on the map, -1 = none */
    s32 bomb_timer;                  /* 0x98 */
    void* avoid_motion;              /* 0x9C: the motions of the player when he sees the grenade */
    void* front_motion;              /* 0xA0 */
    void* side_motion;               /* 0xA4 */
    void* avoid_seq;                 /* 0xA8 */
    u8 field_0xac[0x4];              /* 0xAC */
    CAMERA camera;                   /* 0xB0 */
    Vec eff_pos;                     /* 0x1F0: where the effect of setEffAlways2 is, as the part sees it */
    u8 eff_parts;                    /* 0x200 */
    u8 field_0x201[0x1];             /* 0x201 */
    u16 eff_time;                    /* 0x202: between two of them */
    s16 eff_timer;                   /* 0x204 */
    u8 field_0x206[0x2];             /* 0x206 */
    float gravity;                   /* 0x208 */
    float rocket_ang;                /* 0x20C */
    float rocket_ang_speed;          /* 0x210 */
    u8 field_0x214[0xc];             /* 0x214 */
    Vec fall_speed[3];               /* 0x220: of the three points it falls as */
    Vec speed;                       /* 0x250 */
    u8 se_fall[3];                   /* 0x260: sounds: file, number, kind; 0xFF = none */
    u8 se_fall_end;                  /* 0x263: 1 = has been heard */
    u8 fall_type;                    /* 0x264: which three points */
    u8 se_hit[3];                    /* 0x265 */
    u8 se_damage[3];                 /* 0x268 */
    u8 se_throw[3];                  /* 0x26B */
    u8 se_throw_time;                /* 0x26E */
    u8 se_hit_wall[3];               /* 0x26F */
    u8 se_always_timer;              /* 0x272 */
    u8 se_always_time;               /* 0x273 */
    u8 se_always[3];                 /* 0x274 */
    u8 eff_fall[2];                  /* 0x277: effects: file, number; 0xFF = none */
    u8 eff_hit[2];                   /* 0x279 */
    u8 eff_damage[2];                /* 0x27B */
    u8 eff_water[2];                 /* 0x27D */
    u8 eff_always[2];                /* 0x27F */
    u8 esp_no;                       /* 0x281 */
    u8 in_water;                     /* 0x282 */
    u8 avoid;                        /* 0x283: the player has pressed the button */
    ATK_INFO* atk;                   /* 0x284 */
};

class cEmWep : public cEm {
public:
    EM_WEP_WORK wk;                  /* 0x4D0 */
    /* size 0x760 */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm* parent, u32 parts_no, u32 keep_scale);
    void setFall(u8 type, tagVec* speed, float gravity);
    void setThrow(tagVec*, ATK_INFO*, float);
    void setThrowScythe(tagVec*, ATK_INFO*);
    void setShot(tagVec*, ATK_INFO*);
    void setShotArrow(tagVec*, ATK_INFO*);
    void setRocket(cEm*, tagVec*, ATK_INFO*);
    void setBombThrow(tagVec*, u32);
    void setFlashThrow(tagVec*, u32);
    void setGrenadeThrow(tagVec*, u32, u32, u32, u32, u32);
    void setSeFall(u8, u8, u8);
    void setSeDamage(u8, u8, u8);
    void setSeHit(u8, u8, u8);
    void setSeHitWall(u8, u8, u8);
    void setSeThrow(u8, u8, u8, u8);
    void setSeAlways(u8, u8, u8, u8);
    void setEffFall(u8, u8);
    void setEffDamage(u8, u8);
    void setEffHit(u8, u8);
    void setEffWater(u8, u8);
    void setEffAlways(u8, u8);
    void setEffAlways2(u8, u8, u8, tagVec*, short);
    void setYarare(float, float, tagVec*);
    void setYarareCube(float, float, float, tagVec*);
    void setTransMode(u32);
    void setAtNo(int);
    void setLost();
    void setWaitDrop();
    void setCloth(cEm*);
    void moveCloth();
    void setParentMatCalc(u32);
};

cEmWep* SetWeapon(u32, u32, tagVec*, tagVec*, u8);
int emWepShotHitVaseCk(tagVec*, tagVec*);
int emWepShotHitWindowCk(tagVec*, tagVec*);

#endif
