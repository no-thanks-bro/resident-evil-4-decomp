#ifndef ROOMDATA_H
#define ROOMDATA_H

#include "types.h"

struct ROOM_SAVE_HEAD {
};

class cRoomData {
public:
    void init();
    void initRoomSet();
    void save(ROOM_SAVE_HEAD*);
    void load(ROOM_SAVE_HEAD*);
    void clear(ROOM_SAVE_HEAD*);
    int getRoomSavePtr(u16);
    int getRoomSavePtr2(u16);
    void execInitFunc(u16);
    void execMainFunc(u16);
    int checkRoomRange(u8, u8);
    int checkRelRead(u16);
    void linkRelData(u16);
    void stopRelData();
    int checkPassed(u16, u8);
    void setPassed(u16, u8);
    void setDefaultPtr(u16);
};

#endif
