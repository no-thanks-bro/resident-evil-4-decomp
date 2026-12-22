#ifndef ESP3F_H
#define ESP3F_H

#include "types.h"
#include "esp_array.h"

struct cEffectCore;
class cEsp;
struct cEspSeqTbl;

class cEsp3f : public cEsp {
public:
    u8 field_0x150[0x2];             /* 0x150 */
    u8 field_0x152;                  /* 0x152 ? */
    u8 field_0x153[0x1];             /* 0x153 */
    s32 field_0x154;                 /* 0x154 ? */
    s32 field_0x158;                 /* 0x158 ? */
    u8 field_0x15c[0x4];             /* 0x15C */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

int Esp3f_Create();
int Esp3f_Alloc(u32, u32, cEsp**, cEffectCore*);
int Esp3f_GetVecPtr(cEsp*, u32);

#endif
