#ifndef SS_TERM_H
#define SS_TERM_H

#include "types.h"
#include "eprintf.h"
#include "libc.h"
#include "ss_lib.h"
#include "sscrn.h"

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
    int field_0x10;                  /* 0x10 */
    int step;                        /* 0x14 */

    SsTermInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The screen itself */
class SsTermMain : public SWidget {
public:
    /* One text of a call */
    struct OpeMesSeq {
        int field_0x00;              /* 0x00 */
        int time;                    /* 0x04: when it comes */
        int mes_no;                  /* 0x08: -1 = none */
        int disp_time;               /* 0x0C: -1 = the call ends */
        /* size 0x10 */
    };
    enum { OPE_STR_WAIT = 0x8000000, OPE_SKIP = 0x10000000 };
    /* The call that runs */
    struct OPE_WORK {
        u32 flag;                    /* 0x00 */
        u32 str_id;                  /* 0x04: the voice, 0xFFFFFFFF = none */
        int mes_no;                  /* 0x08: the text that is shown */
        int seq_no;                  /* 0x0C: the next text */
        int disp_time;               /* 0x10: of the text */
        int time;                    /* 0x14 */
        int start_time;              /* 0x18 */
        int str_no;                  /* 0x1C */
        OpeMesSeq* seq;              /* 0x20 */
        u8* mes;                     /* 0x24: the texts */
        u8 field_0x28[8];            /* 0x28 */
        s8 speaker;                  /* 0x30: whose name is shown, -1 = nobody */
        /* size 0x34 */

        void flagOn(u32 bit) { flag |= bit; }
        void flagOff(u32 bit) { flag &= ~bit; }
        u32 flagCk(u32 bit) { return flag & bit; }
    };

    int step;                        /* 0x10 */
    int is_model;                    /* 0x14: the models move */
    int is_skip;                     /* 0x18 */
    OPE_WORK ope;                    /* 0x1C */
    u8 field_0x50[0x40];             /* 0x50 */

    SsTermMain() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);

    void OpeMesTblInit(SUB_SCREEN*);
    int GetOwNoRnd(int);
    void OpeMdtSet();
    void OpeMdtSetNo(OpeMdtNo);
    void OpeMdtSetSub(int, OpeMesSeq*, u8*);
    int OpeMesMove();
    int OpeSeqMove(OpeMesSeq*);
    void OpeMesSet(int, int);
    void OpeMesName();
    void OpeMesClear();
    void OpeSndStrPlay(int, float);
    void OpeSndStrStop();
};

#endif
