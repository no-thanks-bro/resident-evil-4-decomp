#ifndef SCR_SMD_H
#define SCR_SMD_H

#include "types.h"

class cObj;
class cSmd;
struct tagVec;

struct cSmxData {
};

class cSmd {
public:
    int getWorkPtr(int);
    int getBinPtr(int);
    int getTplPtr(int);
    int getMotPtr(int);
    int getWorkNum();
};

int SmdInit(cSmd*, cSmxData*, cSmd*);
void SmdClear(int);
void SmdSetup(int);
void SmxSetFlag(cObj*, u32);
int SmdGetObjPtr(int);
int SmdGetObjNum();
int SmdGetWorkPtr(int);
int SmdGetGroupObjPtr(int);
int SmdGetGroupObjPtr2(int);
int SmdGetGroupNext(cObj*);
void SmdSetTrans(int, int);
int SetObjSmd(u32, u32, const tagVec&, const tagVec&, u8, bool);

#endif
