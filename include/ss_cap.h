#ifndef SS_CAP_H
#define SS_CAP_H

#include "types.h"
#include "ss_lib.h"

/* The first state: waits for the data. */
class SsCapInit : public SWidget {
public:
    int step;                        /* 0x10 */

    SsCapInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The screen of the bottle caps itself */
class SsCapMain : public SWidget {
public:
    int step;                        /* 0x10 */
    SWidget* select;                 /* 0x14 */
    SWidget* examine;                /* 0x18 */
    Widget<SUB_SCREEN>* now;         /* 0x1C */
    Widget<SUB_SCREEN>* after;       /* 0x20: the state of the next frame */

    SsCapMain() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

#endif
