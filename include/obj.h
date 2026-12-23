#ifndef OBJ_H
#define OBJ_H

#include "types.h"
#include "libc.h"
#include "main_mem.h"
#include "manager.h"
#include "model.h"

class cObj;

class cObj : public cModel {
public:
    u8 field_0x3e0[0x4];             /* 0x3E0 */
    s32 smd_no;                      /* 0x3E4: the call of SmdSetup it comes from, -1 = none, -2 = new */
    u8 field_0x3e8[0x8];             /* 0x3E8 */
    /* size 0x3F0 or more */

    cObj();
};

class cObjMgr : public cManager<cObj> {
public:
    int serial_no; /* 0x1C: of the next object */

    enum ID {
        ID_OBJ00,
        ID_OBJ01,
        ID_SCR,
        ID_OBJ03,
        ID_OBJ04,
        ID_OBJ05,
        ID_BOX,
        ID_OBJ08 = 0x08,
        ID_OBJ09,
        ID_WEP_ITEM,
        ID_WEP,
        ID_ADA_ALLOW = 0x10,
        ID_ADA_BOW,
        ID_OBJ12,
        ID_LADDER,
        ID_BELL,
        ID_GATLING,
        ID_OBJ16,
        ID_OBJ18 = 0x18,
        ID_ITEM,
        ID_GRENADE,
        ID_SPEAR,
        ID_OBJ1C,
        ID_CHAIN,
        ID_LUIS_ITEM,
        ID_PILLAR,
        ID_OBA_MODEL,
        ID_RUGER,
        ID_ROCKET,
        ID_LAUNCHER,
        ID_KNIFE,
        ID_TOMPSON,
        ID_OBJ26,
        ID_MAUSER,
        ID_SNIPER,
        ID_GRE_FIRE,
        ID_GRE_LIGHT,
        ID_SHOTGUN,
        ID_MAGNUM,
        ID_MACHINEGUN,
        ID_CIVILIAN,
        ID_STRIKER,
        ID_HK_SNIPER,
        ID_GOVERNMENT,
        ID_FN57,
        ID_XD9,
        ID_VP70,
        ID_GONDOLA,
        ID_MINE,
        ID_ROBO,
        ID_MISSILE,
        ID_YAGURA,
        ID_EGG,
        ID_TROLLEY,
        ID_HAND_GRE,
        ID_HAND,
        ID_BULL,
        ID_GON = 0x40,
        ID_OBJ41,
        ID_LASER,
        ID_BATTERY,
    };

    cObjMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual void log(char* format, ...);
    virtual void destroy(cObj*);
    virtual int construct(cObj*, u32);

    int construct(cObj*, ID);
    void move();
};

extern cObjMgr ObjMgr;
extern cObjMgr ScrMgr; /* the moving parts of the room */
extern void (*ObjInitFunc[])(cObj*);    // by cObjMgr::ID

void ObjInitLight(cLightInfo* light);

#endif
