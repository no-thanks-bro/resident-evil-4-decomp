#ifndef ACT_BTN_H
#define ACT_BTN_H

#include "types.h"
#include "cockpit.h"

/* How the function of an action is called */
enum ACTION_FUNC_TYPE { ACTION_FUNC_TYPE_CALL, ACTION_FUNC_TYPE_TASK, ACTION_FUNC_TYPE_SCE_AT };

enum ACTION_TYPE { ACTION_TYPE_0, ACTION_TYPE_MAX = 0x50 };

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
