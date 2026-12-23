#ifndef PLAYER_H
#define PLAYER_H

#include "types.h"
#include "vec.h"
#include "motion.h"
#include "at_check.h"
#include "em.h"

class cPlWep;
class cPlWaist;
class cPlPush;
class cPlNeck;
class cPlBody;
class cObjSpear;
class cMotBase;
class cModelInfo;
class cEm;
struct PlEffRoom;

/* An address in the data file of the player. */
#define PlData(no) DataAdr(pG->pl_data, no)

/* r_no[0] of the player: Pl_func_tbl */
enum {
    PL_R0_MOVE,
    PL_R0_DAMAGE,
    PL_R0_DIE,
    PL_R0_SCENARIO,
    PL_R0_EVENT = 5,
    PL_R0_SUB_DIE
};

/* r_no[1] while he moves by himself: Pl_func_move_tbl */
enum {
    PL_R1_STAND,
    PL_R1_WALK,
    PL_R1_BACK,
    PL_R1_RUN,
    PL_R1_TURN,
    PL_R1_QUICK_TURN,
    PL_R1_WEAPON,
    PL_R1_STEP_UP,
    PL_R1_STEP_DOWN,
    PL_R1_PUSH,
    PL_R1_SPECIAL,
    PL_R1_KNIFE,
    PL_R1_FENCE,
    PL_R1_FALL = 14,
    PL_R1_BOAT,
    PL_R1_LADDER,
    PL_R1_SQUAT,
    PL_R1_JUMP = 19,
    PL_R1_CALL
};

/* r_no[2] while he has a weapon in the hand: the table of each file pl_... of a weapon */
enum {
    PL_WEP_READY,
    PL_WEP_SET,
    PL_WEP_FIRE,
    PL_WEP_DOWN,
    PL_WEP_RELOAD,
    PL_WEP_NEXT,
    PL_WEP_DROP
};

class cPlayer : public cEm {
public:
    s32 work0;                       /* 0x4D0: 0x4D0 to 0x500: for the action he is at */
    s32 work1;                       /* 0x4D4 */
    s32 work2;                       /* 0x4D8 */
    s32 work3;                       /* 0x4DC */
    s32 work4;                       /* 0x4E0 */
    s32 work5;                       /* 0x4E4 ? */
    s32 work6;                       /* 0x4E8 ? */
    s32 work7;                       /* 0x4EC */
    float work_f;                    /* 0x4F0 */
    u8 field_0x4f4[0xc];             /* 0x4F4 */
    Vec work_vec;                    /* 0x500 */
    Vec land_pos;                    /* 0x510: where he will come down, landCheck() */
    u32 event_flag;                  /* 0x520: 0x100 = Event_motion() ends with its motion */
    u32 pl_flag;                     /* 0x524 */
    u32* mot_tbl;                    /* 0x528: the motions, 95 of them */
    u32* room_mot_tbl;               /* 0x52C: motions of the room, set by PlRegistMotion */
    MOTION_INFO motion2;             /* 0x530: one that is mixed in */
    u8 mot_frame;                    /* 0x620: where the next motion begins */
    u8 mot_hokan;                    /* 0x621: how many frames the last pose goes over into it */
    u8 turn_time;                    /* 0x622: how long the button for a quick turn still counts */
    u8 call_time;                    /* 0x623: until the partner can be called again */
    float mot_blend;                 /* 0x624: how far motion2 is mixed in, -255 to 255 */
    s32 snd_id;                      /* 0x628: a sound that ends with what he does */
    cEm* lock_em;                    /* 0x62C: whom he aims at */
    cEm* boat;                       /* 0x630: what he rides on */
    cObjSpear* spear;                /* 0x634 ? */
    float boat_aim_x;                /* 0x638 */
    s32 gacha_num;                   /* 0x63C: PlGachaMove(): how often he has pressed the buttons to get free */
    u8 field_0x640[0x2];             /* 0x640 */
    u8 eye_mode;                     /* 0x642: PlSetEyeMode() */
    u8 binocular_step;               /* 0x643: moveBinocular() */
    u8 damaged;                      /* 0x644: 1 = setDamage() in this frame */
    u8 field_0x645[0x1];             /* 0x645 */
    u16 damage_power;                /* 0x646: of the hits in a row, he falls at 0xFF */
    u8 field_0x648[0x8];             /* 0x648 */
    Vec water_pos;                   /* 0x650: where he was when PlWaterProc() last looked */
    YARARE_INFO yarare_add[4];       /* 0x660: chest, head, legs */
    u8 field_0x760[0x180];           /* 0x760 */
    s32 sat_flag;                    /* 0x8E0: for cSatMgr::check() */
    s32 special_func;                /* 0x8E4: what moves him in moveSpecial() */
    const PlEffRoom* room_eff;       /* 0x8E8: the effects of the room for feet and water */
    cEm* boss;                       /* 0x8EC: PlRegistBoss(): the special rocket is only for him, cObjLauncher::ckBoss() */
    s32 boss_flag;                   /* 0x8F0: the flag of the room that ckBoss() sets */
    u8 field_0x8f4[0xc];             /* 0x8F4 */
    Vec fall_dir;                    /* 0x900: into which he falls off an edge */
    Vec jump_dir;                    /* 0x910 */
    float jump_height;               /* 0x920: from here to where he lands */
    u8 field_0x924[0xc];             /* 0x924 */
    Vec front_cross;                 /* 0x930: wallCheck(): where the wall in front of him is */
    Vec front_norm;                  /* 0x940: its normal */
    s32 front_attr;                  /* 0x950: its attributes */
    u8 field_0x954[0x4];             /* 0x954 */
    cPlWep* wep;                     /* 0x958 */
    cPlNeck* neck;                   /* 0x95C */
    cPlWaist* waist;                 /* 0x960 */
    cPlBody* body;                   /* 0x964 */
    u8 field_0x968[0x8];             /* 0x968 */
    cPlPush* push;                   /* 0x970 */
    cMotBase* mot_base;              /* 0x974 */
    u8 field_0x978[0x8];             /* 0x978 */
    Vec field_0x980;                 /* 0x980 */
    s32 laser_full;                  /* 0x990: 1 = the last shot of the laser was a loaded one */
    float fade_speed;                /* 0x994: of alpha, in visibleCtrl() */
    u8 field_0x998[0x8];             /* 0x998 */
    /* size 0x9A0 */

    enum FACE_TYPE { FACE_TYPE_0, FACE_TYPE_1, FACE_TYPE_2 };

    cPlayer();
    virtual void beginEvent(u32);
    virtual void endEvent(u32);
    virtual void move();
    virtual void setNoSuspend(int);
    virtual void construct2() {}
    virtual int checkXbutton() { return 0; }
    virtual void setModel() = 0;
    virtual void setMotion() {}
    virtual void setRightHand(u32) = 0;
    virtual void setLeftHand(u32) = 0;
    virtual void setFace(FACE_TYPE) = 0;
    virtual void setHead(u32) {}
    virtual void setHead(u32, u32) {}
    virtual void setWound() {}
    virtual void moveMatCalcBefore() {}
    virtual void initCloth() {}
    virtual void moveCloth() {}

    void init0();
    void init1();
    void startUp();
    void motionSet(u32, u32, u32, u32, u8, u16, u16);
    int actionSelect();
    void dmgCheck();
    void setDamage(u8, u32, u32, u8, float);
    void visibleCtrl();
    int subScrCheck();
    void setFootwork();
    void seqSeCtrl();
    int isKamae();
    void checkCtrl();
    void keyConfig();
    void keyConfigTypeA();
    int actCheck();
    void beginDamage();
    void endDamage();
    int getLifeLevel();
    void interrupt();
    int endCamera();
    void endEvent0(u32);
    int checkEvent();
    void beginAction();
    void endAction(u8);
    void setSlow(float);
    void moveEyeNormal();
    void setLaserSight(bool, bool, bool);
    void moveBinocular();
    void dontFireCheck();
    void shadowCtrl();
    int keyReload();
    void adaDressMotReset();
    void subCharLiveCheck();    // inline
    void weaponRelease();
    void weaponLoad(u32, u32);
    void weaponInit();

    static const float SPEED_WALK_TURN;
    static const float SPEED_RUN_TURN;
};

extern void (*WeaponMoveFunc)(cPlayer*);

/* What moves the player, by r_no[0]; 4: set by SetPlDamage */
extern void (*Pl_func_tbl[])(cPlayer*);

extern void (*BoatMoveFunc)(cPlayer*);

/* Where he jumps over a fence or through a window, and whether PlFancePos holds that place. */
extern Vec PlFancePos;
extern s32 PlFanceFlag;

void PlayerInit();
void PlayerLifeReset();

#endif
