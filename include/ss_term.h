#ifndef SS_TERM_H
#define SS_TERM_H

#include "types.h"
#include "eprintf.h"
#include "libc.h"
#include "ss_lib.h"

/* A menu to choose a call by hand.
   GUESS: the game removed this function; known is only the texts in it and their order. */
inline void OpeTestMenuDisp(int x, int y, int cursor, const char* stage, int no, const char* kind, bool is_name)
{
    char name[32];

    eprintf(x - 8, y + cursor * 8, 0, 0, ">");
    eprintf(x, y, 0, 0, "Name:                 ");
    eprintf(x, y + 8, 0, 0, "               ");
    eprintf(x, y + 8, 0, 0, "No  :");
    eprintf(x + 40, y + 8, 0, 0, " xx ");
    eprintf(x + 80, y + 8, 0, 0, "[OK]");
    if (is_name) {
        sprintf(name, "%s%02d%s", stage, no, kind);
    } else {
        sprintf(name, "%s%s%02d%s", stage, stage, no, kind);
    }
    eprintf(x + 40, y, 0, 0, name);
    eprintf(x + 40, y + 8, 0, 0, " %02d", no);
    eprintf(x, y + 16, 0, 0, " [OK] ");
    eprintf(x + 48, y + 16, 0, 0, "[CANCEL]");
}

/* The screen of the radio: reads its data. */
class SsTermInit : public SWidget {
public:
    int step;                        /* 0x10 */
    int field_0x14;                  /* 0x14 */

    SsTermInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The screen itself */
class SsTermMain : public SWidget {
public:
    u8 field_0x10[0x80];             /* 0x10 */

    SsTermMain() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

#endif
