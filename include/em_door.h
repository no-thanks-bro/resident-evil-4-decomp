#ifndef EM_DOOR_H
#define EM_DOOR_H

#include "types.h"
#include "em.h"

class cEm;
class cEmDoor;
struct tagVec;

enum KEY_FLAG { KEY_FLAG_0 };

class cEmDoor : public cEm {
public:
    virtual void move();

    void setLock(u32, u32, u32, u32);
    int ckLock();
    void setChain(u32, u32);
    void setEff(u8);
    void setYarare();
    int ckOpen();
    int ckKick(tagVec*);
    void setOpen(tagVec*, u32, u32, u32);
    void setOpen2(u32);
    void setShock(u32, tagVec*, u32);
    void setBreak(tagVec*);
    int ckObj();
    void setOpenLock(u8);
    void setCloseLock();
    void setClose();
    void setDowned(u8);
    void setNormal();
    void setKey(KEY_FLAG);
    void setDoor(cEmDoor*);
    void setSeCancel();
};

int SetDoor(u32, u32, tagVec*, tagVec*, u8, u8);
int DoorOpenCk(cEm*);
void SubOpenDoorSet(cEmDoor*);

#endif
