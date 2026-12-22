#ifndef COCKPIT_H
#define COCKPIT_H

#include "types.h"
#include "mercenaries.h"

struct COUNT_DOWN_SAVE {
};

class CountDown {
public:
    int checkState(TIMER_STATE);    // inline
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

class Cockpit {
public:
    void gameInit();
    void roomInit();
    void move();
    void msgWindow(bool);
    void lifeMeterDisp(bool);
};

class LifeMeter {
public:
    void roomInit();
    void move();
    void fix(u32);
    void disp(bool);
    void frameOut();
    void frameIn();
};

class ActionButton {
public:
    enum DISP_FLAG { DISP_FLAG_0 };

    void roomInit();
    void move();
};

class BulletInfo {
public:
    void roomInit();
    void move();
};

#endif
