#ifndef ESP3F_H
#define ESP3F_H

#include "types.h"
#include "esp_array.h"

struct cEffectCore;
class cEsp;
struct cEspSeqTbl;

enum { ESP3F_CHILD_MAX = 28, ESP3F_MEMORY = 0x80 };

struct ESP3F_WORK {
    u8 field_0x00;   /* 0x00 */
    u8 field_0x01;   /* 0x01 */
    u8 child_num;    /* 0x02 */
    u8 num;          /* 0x03: pieces of memory in a child */
    cEsp* child[ESP3F_CHILD_MAX]; /* 0x04 */
};

/* Memory for other effects: a sprite that is not drawn, with more of them behind it. */
class cEsp3f : public cEsp {
public:
    ESP3F_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp3f_Create();
int Esp3f_Alloc(u32, u32, cEsp**, cEffectCore*);
Vec* Esp3f_GetVecPtr(cEsp*, u32);

#endif
