#ifndef MERCENARIES_H
#define MERCENARIES_H

#include "types.h"

class IDSystem;

enum ID_CLASS { ID_CLASS_0 };

enum MERCE_TYPE { MERCE_TYPE_0 };

enum TIMER_STATE { TIMER_STATE_0 };

struct MercSysInitWork {
};

struct MercSysSaveWork {
};

struct MercSysWork {
};

class MercID {
public:
    void init(u32);
    void set();
    void kill();
    void dispMissionStart();
    void dispTimeUp();
};

class MercResult {
public:
    int init(MercSysWork*);
    int move(MercSysWork*);
    void quit();
};

class AdaResult {
public:
    void init();
    int move(u32);
    void quit();
};

int MercSysInitStage();
int MercSysInitRoom(MercSysInitWork*);
int MercSysMoveStart(MercSysWork*);
int MercSysMoveScore(MercSysWork*);
int MercSysMoveMain(MercSysWork*);
int MercSysComboEnd(MercSysWork*);
int MercSysResultInit(MercSysWork*);
int MercSysResultMove(MercSysWork*);
void MercSysGetSaveWork(MercSysSaveWork*);
void MercSysSetSaveWork(MercSysSaveWork*);
int MercSysSetPoint(MERCE_TYPE, int);
int MercSysSetAddTime(int);
int MercSysSetBonusTime(int);
void IdSetTrans(IDSystem*, int, ID_CLASS, bool);
void IdSetAnmStart(IDSystem*, int, ID_CLASS, bool);
void IdSetColInit(IDSystem*, int, ID_CLASS);
void IdSetColLoop(IDSystem*, int, ID_CLASS, bool);
void IdSetColStart(IDSystem*, int, int, ID_CLASS);
void IdSetNum(IDSystem*, int, ID_CLASS, int, int, int, u32);
void IdSetTexNo(IDSystem*, int, ID_CLASS, int);
int IdIsAnimEnd(IDSystem*, int, ID_CLASS);

#endif
