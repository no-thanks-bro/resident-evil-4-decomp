#ifndef ACT_BTN_H
#define ACT_BTN_H

#include "types.h"
#include "cockpit.h"

/* How the function of an action is called */
enum ACTION_FUNC_TYPE { ACTION_FUNC_TYPE_CALL, ACTION_FUNC_TYPE_TASK, ACTION_FUNC_TYPE_SCE_AT };

/* What the player does: his text stands beside the button. It is message ACTION_TYPE + 0x16 of the game. */
enum ACTION_TYPE {
    ACTION_TYPE_TALK, ACTION_TYPE_CHECK, ACTION_TYPE_JUMP_OUT, ACTION_TYPE_JUMP_IN, ACTION_TYPE_JUMP_DOWN,
    ACTION_TYPE_JUMP_OVER, ACTION_TYPE_PUSH, ACTION_TYPE_KICK, ACTION_TYPE_CLIMB_UP, ACTION_TYPE_CLIMB_DOWN,
    ACTION_TYPE_KNOCK_DOWN, ACTION_TYPE_RAISE_UP, ACTION_TYPE_JUMP, ACTION_TYPE_LOOK, ACTION_TYPE_LOOK_DOWN,
    ACTION_TYPE_BACK_TO_THE_WALL, ACTION_TYPE_OPEN, ACTION_TYPE_SWIM, ACTION_TYPE_JUMP_OVER_2, ACTION_TYPE_CROUCH,
    ACTION_TYPE_OPERATE, ACTION_TYPE_HELP, ACTION_TYPE_PIGGYBACK, ACTION_TYPE_THROW, ACTION_TYPE_SPRINT,
    ACTION_TYPE_CLIMB, ACTION_TYPE_JUMP_2, ACTION_TYPE_SLIDE_DOWN, ACTION_TYPE_CATCH, ACTION_TYPE_PULL_UP,
    ACTION_TYPE_WAIT, ACTION_TYPE_STAND_BACK, ACTION_TYPE_HIDE, ACTION_TYPE_FOLLOW_ME, ACTION_TYPE_GIVE_ME_A_HAND,
    ACTION_TYPE_GET_ON, ACTION_TYPE_GET_OFF, ACTION_TYPE_DODGE, ACTION_TYPE_HIDE_2, ACTION_TYPE_CRAWL,
    ACTION_TYPE_TAKE, ACTION_TYPE_CUT, ACTION_TYPE_ROTATE, ACTION_TYPE_SHAKE_OFF, ACTION_TYPE_SUPLEX,
    ACTION_TYPE_DUMMY, ACTION_TYPE_BEGIN, ACTION_TYPE_SAVE, ACTION_TYPE_NO_TEXT, ACTION_TYPE_ACCELERATE,
    ACTION_TYPE_ACCELERATE_2, ACTION_TYPE_SEND_ASHLEY, ACTION_TYPE_QUESTION_MARK, ACTION_TYPE_KNOCK_OVER,
    ACTION_TYPE_RESPOND, ACTION_TYPE_INFILTRATE, ACTION_TYPE_FAN_KICK, ACTION_TYPE_BACK_KICK, ACTION_TYPE_KNEE,
    ACTION_TYPE_NECK_BREAKER, ACTION_TYPE_THRUST_PUNCH, ACTION_TYPE_CHIKYO_CHAGI, ACTION_TYPE_JUMP_3,
    ACTION_TYPE_RING, ACTION_TYPE_HOP_DOWN, ACTION_TYPE_FIRE, ACTION_TYPE_ROTATE_2, ACTION_TYPE_GRAPPLE_GUN,
    ACTION_TYPE_MAX = 0x50
};

enum SCE_PRIORITY {
    SCE_PRIORITY_0,
    SCE_PRIORITY_2 = 2,
    SCE_PRIORITY_5 = 5,
    SCE_PRIORITY_6,
    SCE_PRIORITY_11 = 11,
    SCE_PRIORITY_12,
    SCE_PRIORITY_15 = 15
};

class cModel;

/* The actions the player can do at this moment with a button: the first one that is possible is offered. */
class cActionButton {
public:
    enum { WORK_NUM = 8, OT_NUM = 16 };

    struct ACT_WORK {
        u32 tag;      /* 0x00: the next one, as in an ordering table */
        void* func;   /* 0x04 */
        void* arg;    /* 0x08 */
        u8 type;      /* 0x0C: ACTION_TYPE */
        u8 prio;      /* 0x0D: SCE_PRIORITY */
        u8 func_type; /* 0x0E: ACTION_FUNC_TYPE */
        u8 disp_flag; /* 0x0F: ActionButton::DISP_FLAG */
        cModel* model; /* 0x10 */
        u32 flag;     /* 0x14 */
    };

    u32 ot[OT_NUM];          /* 0x00: by priority */
    u8 num;                  /* 0x40 */
    u8 stop;                 /* 0x41 */
    u8 active;               /* 0x42 */
    ACT_WORK work[WORK_NUM]; /* 0x44 */

    cActionButton() {}
    ~cActionButton() {}

    void init();
    void move();
    void disp(ACT_WORK*);
    bool checkButton(ACT_WORK*);
    bool checkPLStatus(ACT_WORK*);
    ACT_WORK* pullWork();
    void set(ACTION_TYPE, SCE_PRIORITY, void*, void*, u32, ActionButton::DISP_FLAG, ACTION_FUNC_TYPE, void*);
};

extern cActionButton ActBtn;

#endif
