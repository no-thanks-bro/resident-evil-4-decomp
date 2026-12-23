#ifndef SS_FILE_H
#define SS_FILE_H

#include "types.h"
#include "ss_lib.h"

/* The screen with the list of files: reads its data. */
class SsFileInit : public SWidget {
public:
    int step;                        /* 0x10 */

    SsFileInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The screen itself */
class SsFileMain : public SWidget {
public:
    int step;                        /* 0x10: 0 = the files, 1 = the main menu */
    int is_begin;                    /* 0x14: a sound comes after some frames */
    int time;                        /* 0x18 */
    SWidget* select;                 /* 0x1C */
    SWidget* display;                /* 0x20 */
    Widget<SUB_SCREEN>* now;         /* 0x24 */
    Widget<SUB_SCREEN>* after;       /* 0x28: the state of the next frame */

    SsFileMain() : SWidget(5) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

#endif
