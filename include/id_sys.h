#ifndef ID_SYS_H
#define ID_SYS_H

#include "types.h"
#include "mercenaries.h"

struct ID_UNIT {
};

struct _ID_FILE_HEADER {
};

class IDSystem {
public:
    void gameInit(int);
    void roomInit();
    void free();
    int setCk(ID_CLASS);
    void dispSw(ID_CLASS, bool);
    void unitPush(ID_UNIT*);
    int unitPull();
    void unitParent(ID_UNIT*, ID_UNIT*);
    int unitPtr(u8, ID_CLASS);
    void set(_ID_FILE_HEADER*, u8, ID_CLASS, u8, u8, u32);
    void kill(u8, ID_CLASS);
    void move();
    void beMove(ID_UNIT*, bool);
    void setTime(ID_UNIT*, short);
    void movePos(ID_UNIT*);
    void trans();
    void unitTrans(ID_UNIT*);

    // static variable: m_scrn_mat
    // static variable: m_wrap_mode
};

void IdCalcVertex(ID_UNIT*);
void IdGeneralTrans(ID_UNIT*);
void IdCommonTrans(ID_UNIT*);
void IdNegativeTrans(ID_UNIT*, u32);
void IdShimmerTrans(ID_UNIT*, u8, u32);
void IdAllocBuffer();
void IdFreeBuffer();

#endif
