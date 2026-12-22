#ifndef ACT_BTN_H
#define ACT_BTN_H

#include "types.h"
#include "cockpit.h"

enum ACTION_FUNC_TYPE { ACTION_FUNC_TYPE_0 };

enum ACTION_TYPE { ACTION_TYPE_0 };

enum SCE_PRIORITY { SCE_PRIORITY_0 };

class cActionButton {
public:
    struct ACT_WORK;

    void init();
    void move();
    void disp(ACT_WORK*);
    int checkButton(ACT_WORK*);
    int checkPLStatus(ACT_WORK*);
    cActionButton* pullWork();
    void set(ACTION_TYPE, SCE_PRIORITY, void*, void*, u32, ActionButton::DISP_FLAG, ACTION_FUNC_TYPE, void*);
};

#endif
