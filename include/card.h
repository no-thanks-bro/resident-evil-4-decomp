#ifndef CARD_H
#define CARD_H

#include "types.h"

class cCard;

struct CARD_SLOT_INFO {
};

class cCard {
public:
    enum access_mode { access_mode_0 };

    cCard();

    ~cCard();
    void slotSelect();
    void inSlotCheck();
    void dataSelect();
    void loadMain();
    void makeSaveData();
    void makeSystemSaveData();
    void saveMain();
    void exit();
    void workDestroy();
    void errorDisp();
    void errorSet(int, u8);
    int initialize(access_mode);
    int initSub();
    int workAlloc();
    int getUseMemSize();
    void makeCardStatus(CARD_SLOT_INFO&);
    void firstCheck00();
    void firstCheck10();
    void firstCheck20();
    void firstCheck30();
    void MainLoop(access_mode);
    int existCheck(int, CARD_SLOT_INFO&);
    int mount(u8&, CARD_SLOT_INFO&);
    int unmount(int);
    int verifyCheck(u8&, CARD_SLOT_INFO&);
    int freeCheck(u8&, CARD_SLOT_INFO&);
    int fileOpen(CARD_SLOT_INFO&);
    int fileClose(CARD_SLOT_INFO&);
    int saveFileCheck(u8&, CARD_SLOT_INFO&);
    int systemFileCheck(u8&, CARD_SLOT_INFO&);
    int fileRead(u8&, void*, u32, u32, CARD_SLOT_INFO&);
    int fileWrite(u8&, void*, u32, CARD_SLOT_INFO&);
    int sysfileRead(u8&, u8&, bool);
    void createSysfile();
    void screenTrans();
    void cardMesSet(u32, u32, u32);
    void setMsgWindow(u32, bool);
    int cmpSaveTime(int, int);
};

class CardID {
public:
    void updateSaveInfo(cCard*);
    void init(int, u32*, cCard*);
    void move(cCard*);
    void wait(cCard*);
    void start(cCard*);
    void normal(cCard*);
    void up_down(cCard*);
    void save(cCard*);
    void quit();
    void setAction(u32);
};

void CardInit();
int CardCheckDone();
void CardMainTask(cCard::access_mode);
int CardLoad();
void CardSave(u32, u32);
void CardSysSave();
void CardFirstCheck();
void CardReset();
void CRCInit();
int CRCCalc(u8*, u32);
int CRCVerify(u8*, u32, u32);

#endif
