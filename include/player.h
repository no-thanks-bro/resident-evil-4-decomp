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
#define PlData(no) DataAdr(pG->field_0x58, no)

class cPlayer : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 */
    s32 field_0x4d4;                 /* 0x4D4 */
    s32 field_0x4d8;                 /* 0x4D8 */
    s32 field_0x4dc;                 /* 0x4DC */
    s32 field_0x4e0;                 /* 0x4E0 */
    s32 field_0x4e4;                 /* 0x4E4 ? */
    s32 field_0x4e8;                 /* 0x4E8 ? */
    s32 field_0x4ec;                 /* 0x4EC */
    float field_0x4f0;               /* 0x4F0 */
    u8 field_0x4f4[0xc];             /* 0x4F4 */
    Vec field_0x500;                 /* 0x500 */
    Vec field_0x510;                 /* 0x510 */
    u32 field_0x520;                 /* 0x520 */
    u32 field_0x524;                 /* 0x524 */
    u32* field_0x528;                /* 0x528: the motions, 95 of them */
    u32* field_0x52c;                /* 0x52C: motions of the room, set by PlRegistMotion */
    MOTION_INFO field_0x530;         /* 0x530 */
    u8 field_0x620;                  /* 0x620 */
    u8 field_0x621;                  /* 0x621 */
    u8 field_0x622;                  /* 0x622 */
    u8 call_time;                    /* 0x623: until the partner can be called again */
    float field_0x624;               /* 0x624 */
    s32 field_0x628;                 /* 0x628 */
    cEm* field_0x62c;                /* 0x62C */
    cEm* field_0x630;                /* 0x630 ? */
    cObjSpear* field_0x634;          /* 0x634 ? */
    u8 field_0x638[0x4];             /* 0x638 */
    s32 field_0x63c;                 /* 0x63C */
    u8 field_0x640[0x2];             /* 0x640 */
    u8 field_0x642;                  /* 0x642 ? */
    u8 field_0x643;                  /* 0x643 ? */
    u8 field_0x644;                  /* 0x644 */
    u8 field_0x645[0x1];             /* 0x645 */
    u16 field_0x646;                 /* 0x646 */
    u8 field_0x648[0x8];             /* 0x648 */
    Vec field_0x650;                 /* 0x650 */
    YARARE_INFO field_0x660;         /* 0x660 */
    YARARE_INFO field_0x6a0;         /* 0x6A0 */
    YARARE_INFO field_0x6e0;         /* 0x6E0 */
    YARARE_INFO field_0x720;         /* 0x720 */
    u8 field_0x760[0x180];           /* 0x760 */
    s32 field_0x8e0;                 /* 0x8E0 */
    s32 field_0x8e4;                 /* 0x8E4 */
    const PlEffRoom* field_0x8e8;    /* 0x8E8: the effects of the room for feet and water */
    cEm* field_0x8ec;                /* 0x8EC ? */
    s32 field_0x8f0;                 /* 0x8F0 */
    u8 field_0x8f4[0xc];             /* 0x8F4 */
    Vec field_0x900;                 /* 0x900 ? */
    Vec field_0x910;                 /* 0x910 */
    float field_0x920;               /* 0x920 ? */
    u8 field_0x924[0xc];             /* 0x924 */
    Vec field_0x930;                 /* 0x930 */
    Vec field_0x940;                 /* 0x940 */
    s32 field_0x950;                 /* 0x950 */
    u8 field_0x954[0x4];             /* 0x954 */
    cPlWep* field_0x958;             /* 0x958 */
    cPlNeck* neck;                   /* 0x95C */
    cPlWaist* waist;                 /* 0x960 */
    cPlBody* body;                   /* 0x964 */
    u8 field_0x968[0x8];             /* 0x968 */
    cPlPush* push;                   /* 0x970 */
    cMotBase* field_0x974;           /* 0x974 */
    u8 field_0x978[0x8];             /* 0x978 */
    Vec field_0x980;                 /* 0x980 */
    s32 field_0x990;                 /* 0x990 */
    float field_0x994;               /* 0x994 ? */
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
