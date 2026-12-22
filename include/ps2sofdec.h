#ifndef PS2SOFDEC_H
#define PS2SOFDEC_H

#include "types.h"

class cSofdec {
public:
    void initApp();
    int startApp();
    void initSync();
    int appMain();
    void finishMovie();
    int initWork();
    void Initialize(const char*, u32);
    void initSub(u16, u32);
    int initSubSub(u32);
    int Move();
    void ThreadMove(cSofdec*);
    void PlayPause(bool);
    void PlayCancel();
    void ResetPlayCancel();
    void DispReset();
    int GetFno();
};

void SofdecInit();

#endif
