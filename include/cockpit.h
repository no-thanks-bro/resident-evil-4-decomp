#ifndef COCKPIT_H
#define COCKPIT_H

#include "types.h"
#include "global_data.h"
#include "id_sys.h"
#include "mercenaries.h"

struct cEm4e;

struct COUNT_DOWN_SAVE {
    s32 flag;                        /* 0x00 */
    u32 frame;                       /* 0x04 */
    s32 is_disp;                     /* 0x08: the clock was on the screen */
    u8 stop_flag;                    /* 0x0C: ID_UNIT::stop_flag */
    s16 time;                        /* 0x0E: of the movement in or out */
    u32 warn_frame;                  /* 0x10 */
    /* size 0x14 */
};

class CountDown {
public:
    s32 flag;                        /* 0x00 */
    s8 min;                          /* 0x04 */
    s8 sec;                          /* 0x05 */
    s8 csec;                         /* 0x06: hundredths */
    u32 frame;                       /* 0x08: what is left, 30 in a second */
    u32 warn_frame;                  /* 0x0C: from here on the clock has the other colour */
    u32 count;                       /* 0x10: changes of the tenths, 0 to 5 */
    /* size 0x14 */

    enum { FLAG_USE = 1, FLAG_STOP = 8, FLAG_HIDE = 0x10 };

    void flagOn(s32 bit) { flag |= bit; }
    void flagOff(s32 bit) { flag &= ~bit; }
    bool isEnd()
    {
        bool ret = false;

        if (checkState((TIMER_STATE)FLAG_USE)) {
            if (frame == 0) {
                ret = true;
            }
        }
        return ret;
    }
    bool checkState(TIMER_STATE);
    void roomInit();
    void move();
    void disp(bool);
    void frameIn();
    void frameOut();
    void initTime(int, int, int);
    void initTimeFrame(int);
    void warnTime(int, int, int);
    void getTime(int&, int&, int&);
    int getFrame();
    void save(COUNT_DOWN_SAVE*);
    void load(COUNT_DOWN_SAVE*);
};

inline bool CountDown::checkState(TIMER_STATE state) { return (flag & state) != 0; }

class BulletInfo {
public:
    u8 field_0x00[0x10];             /* 0x00 */
    s32 icon;                        /* 0x10: the picture of the weapon, -1 = none yet */
    /* size 0x14 */

    void roomInit();
    void move();
};

class ActionButton {
public:
    u8 btn;                          /* 0x00: 0 = none */
    u8 btn_old;                      /* 0x01 */
    u8 field_0x02[0x1];              /* 0x02 */
    u8 key_type;                     /* 0x03: SYSTEM_SAVE::key_type of the picture */
    /* size 0x4 */

    /* Which buttons are shown, and with cActionButton::checkButton() which ones he has to press. For those with
       a number only the picture is known: who shows them looks at the buttons himself. */
    enum DISP_FLAG {
        BTN_NONE, BTN_A, BTN_A_2, BTN_L_R, BTN_A_B, BTN_B, BTN_SUB, BTN_9 = 9, BTN_10, BTN_11, BTN_12, BTN_13, BTN_A_14,
        BTN_15, BTN_16
    };

    void roomInit();
    void move();
};

class cEm;

class LifeMeter {
public:
    cEm* boss;                       /* 0x00: whose life is shown too */
    float life;                      /* 0x04: goes slowly to the life of the player */
    s8 level;                        /* 0x08: how much the greatest life has grown */
    float color[4];                  /* 0x0C */
    float color2[4];                 /* 0x1C */
    float sub_life;                  /* 0x2C: the same of the partner */
    s8 sub_level;                    /* 0x30 */
    float sub_color[4];              /* 0x34 */
    float sub_color2[4];             /* 0x44 */
    u8 good_color[4];                /* 0x54 */
    u8 caution_color[4];             /* 0x58 */
    u8 danger_color[4];              /* 0x5C */
    u8 good_color2[4];               /* 0x60 */
    u8 caution_color2[4];            /* 0x64 */
    u8 danger_color2[4];             /* 0x68 */
    /* size 0x6C */

    void roomInit();
    void move();
    void fix(u32);
    void disp(bool);
    void frameOut();
    void frameIn();
};

class Cockpit {
public:
    LifeMeter life_meter;            /* 0x00 */
    BulletInfo bullet_info;          /* 0x6C */
    u8 field_0x80[0x20];             /* 0x80 */
    CountDown count_down;            /* 0xA0 */
    COUNT_DOWN_SAVE count_down_save; /* 0xB4 */
    ActionButton action_button;      /* 0xC8 */
    /* size 0xCC or more */

    void gameInit();
    void roomInit();
    void move();
    void msgWindow(bool);
    void lifeMeterDisp(bool);
    void saveCountDown() { count_down.save(&count_down_save); }
    void loadCountDown() { count_down.load(&count_down_save); }
    CountDown* getCountDown() { return &count_down; }
    void startCountDown(int min, int sec, int csec)
    {
        count_down.flagOn(CountDown::FLAG_USE);
        count_down.initTime(min, sec, csec);
    }
    void stopCountDown()
    {
        count_down.flagOff(CountDown::FLAG_USE);
        count_down.frameOut();
    }
};

extern Cockpit Cckpt;

/* The picture of the text in the language of the game */
static inline void setLanguageAnm(ID_UNIT* unit)
{
    unit->anm_flag |= 2;
    switch (pSys->language) {
    case 0:
    case 1:
    case 2:
    case 7:
        unit->ptn_no = 0;
        break;
    case 4:
        unit->ptn_no = 1;
        break;
    case 3:
        unit->ptn_no = 2;
        break;
    case 6:
        unit->ptn_no = 3;
        break;
    case 5:
        unit->ptn_no = 4;
        break;
    }
}

#endif
