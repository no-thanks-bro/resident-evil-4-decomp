#ifndef SS_ITEM_H
#define SS_ITEM_H

#include "types.h"
#include "ss_lib.h"

class ItemSelect;
class ItemCommand;
class ItemCombine;
class SsItemExamine;

/* The screen of the key items and treasures: reads its data. */
class SsItemInit : public SWidget {
public:
    int step;                        /* 0x10 */

    SsItemInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The screen itself */
class SsItemMain : public SWidget {
public:
    int step;                        /* 0x10 */
    ItemSelect* select;              /* 0x14 */
    ItemCommand* command;            /* 0x18 */
    ItemCombine* combine;            /* 0x1C */
    SsItemExamine* examine;          /* 0x20 */
    Widget<SUB_SCREEN>* now;         /* 0x24 */
    Widget<SUB_SCREEN>* after;       /* 0x28: the state of the next frame */

    SsItemMain() : SWidget(6) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

extern int g_cap_bak; /* back from the bottle caps */

#endif
