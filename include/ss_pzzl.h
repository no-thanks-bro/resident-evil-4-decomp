#ifndef SS_PZZL_H
#define SS_PZZL_H

#include "types.h"
#include "ss_lib.h"

struct CAMERA;
struct ID_UNIT;
class itemPiece;
class PzzlThinking;
class PiecePopUp;
class PiecePopDown;
class PieceSelect;
class PieceCommand;
class PieceCombine;
class SsItemExamine;
class CaseChange;

/* The case with the items: reads its data. */
class SsPzzlInit : public SWidget {
public:
    u32 step;                        /* 0x10 */

    SsPzzlInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*) { step = 0; }
    virtual void move(SUB_SCREEN*);
};

class SsPzzlMain : public SWidget {
public:
    int step;                        /* 0x10: 0 = in the case, 1 = in the main menu */
    int is_first;                    /* 0x14 */
    PzzlThinking* thinking;          /* 0x18 */
    PiecePopUp* pop_up;              /* 0x1C */
    PiecePopDown* pop_down;          /* 0x20 */
    PieceSelect* select;             /* 0x24 */
    PieceCommand* command;           /* 0x28 */
    PieceCombine* combine;           /* 0x2C */
    SsItemExamine* examine;          /* 0x30 */
    CaseChange* case_change;         /* 0x34 */
    SWidget* cur;                    /* 0x38: what the player does in the case */
    SWidget* next_state;             /* 0x3C */

    SsPzzlMain() : SWidget(6) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class PiecePopUp : public SWidget {
public:
    int time;                        /* 0x10 */

    PiecePopUp() : SWidget(1) {}
    virtual void init(SUB_SCREEN*) { time = 0; }
    virtual void move(SUB_SCREEN*);
};

class PiecePopDown : public SWidget {
public:
    int time;                        /* 0x10 */

    PiecePopDown() : SWidget(1) {}
    virtual void init(SUB_SCREEN*) { time = 0; }
    virtual void move(SUB_SCREEN*);
};

/* A piece is in the hand. */
class PzzlThinking : public SWidget {
public:
    PzzlThinking() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The cursor goes over the pieces. */
class PieceSelect : public SWidget {
public:
    int step;                        /* 0x10: 1 = asks whether the things beside the case shall go, 3 = a message */
    u32 result;                      /* 0x14: 1 = out of the screen, 2 = to the main menu, 4 = child 3; 8 = not yet */

    PieceSelect() : SWidget(4) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The list of commands for a piece */
class PieceCommand : public SWidget {
public:
    ID_UNIT* unit[16];               /* 0x10: see commandUnit */
    ID_UNIT* confirm[16];            /* 0x50: a question behind the list */
    int step;                        /* 0x90 */
    s8 num;                          /* 0x94: commands in the list */
    s8 old_cursor;                   /* 0x95 */
    s8 answer;                       /* 0x96 */
    s8 is_left;                      /* 0x97: the list is on the left side of the piece */
    s8 is_up;                        /* 0x98: and goes up from it */

    PieceCommand() : SWidget(6) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The second piece for a combination is chosen. */
class PieceCombine : public SWidget {
public:
    int step;                        /* 0x10 */

    PieceCombine() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The case goes away and comes back as another one. */
class CaseChange : public SWidget {
public:
    int step;                        /* 0x10 */
    ID_UNIT* unit;                   /* 0x14 */
    ID_UNIT* unit2;                  /* 0x18 */
    int is_wait;                     /* 0x1C: until the new one is there */
    void (*start_init)(SUB_SCREEN*); /* 0x20 */
    int (*start_check)(SUB_SCREEN*); /* 0x24 */
    void (*end_init)(SUB_SCREEN*);   /* 0x28 */
    int (*end_check)(SUB_SCREEN*);   /* 0x2C */

    CaseChange() : SWidget(1)
    {
        is_wait = 0;
        start_init = NULL;
        start_check = NULL;
        end_init = NULL;
        end_check = NULL;
    }
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

void pzzlEquipDisp(SUB_SCREEN*, bool);
void pzzlCursorDisp(SUB_SCREEN*, bool);
void drawGridLine(SUB_SCREEN*);
void puzzleCameraInit(SUB_SCREEN*, CAMERA*);
void pieceTblInit(SUB_SCREEN*);
void pieceModelOrientation(SUB_SCREEN*, itemPiece*);
void pieceModelDisp(SUB_SCREEN*);
void pieceModelInit(SUB_SCREEN*);
void pieceModelSet(itemPiece*);
void caseModelMove(u32);
void tempSpaceDisp(bool);

extern int g_case_y_scrn_ofs;
extern float g_case_z_wrld_ofs;

#endif
