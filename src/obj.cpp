/* The manager of the objects of a room, and which class each kind has. */
#include "new.h"
#include "obj.h"
#include "global.h"
#include "obj00.h"
#include "obj01.h"
#include "obj02.h"
#include "obj03.h"
#include "obj04.h"
#include "obj05.h"
#include "obj06.h"
#include "obj08.h"
#include "obj09.h"
#include "obj10.h"
#include "obj12.h"
#include "obj13.h"
#include "obj14.h"
#include "obj15.h"
#include "obj16.h"
#include "obj18.h"
#include "obj19.h"
#include "obj1b.h"
#include "obj1c.h"
#include "obj1d.h"
#include "obj20.h"
#include "obj26.h"
#include "obj41.h"
#include "obj_battery.h"
#include "obj_bull.h"
#include "obj_gon.h"
#include "obj_gondola.h"
#include "obj_missile.h"
#include "obj_pillar.h"
#include "obj_robo.h"
#include "obj_rocket.h"
#include "obj_subwep.h"
#include "obj_trolley.h"
#include "obj_wep.h"
#include "obj_yagura.h"
#include "shape.h"

enum {
    OBJ_ID_NUM = 0x44,
    OBJ_WORK_SIZE = 0x4F0 /* of the largest one, cObjScr */
};

cObjMgr ObjMgr;
cObjMgr ScrMgr;
void (*ObjInitFunc[OBJ_ID_NUM])(cObj*);

static void ObjMove(cObj* obj);

cObjMgr::cObjMgr() : cManager<cObj>(OBJ_WORK_SIZE, 2)
{
    serial_no = 0;
}

void cObjMgr::log(char* format, ...)
{
}

/* GUESS: the game removed this function; known is only a vector of zeros. */
void ObjInitLight(cLightInfo* light)
{
    light->init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 0.0f, 0.0f, 0.0f }, 0x10);
}

int cObjMgr::construct(cObj* obj, ID id)
{
    switch (id) {
    case ID_OBJ00:
        obj = new (obj) cObj00;
        break;
    case ID_OBJ01:
        obj = new (obj) cObj01;
        break;
    case ID_SCR:
        obj = new (obj) cObjScr;
        break;
    case ID_OBJ03:
        obj = new (obj) cObj03;
        break;
    case ID_OBJ04:
        obj = new (obj) cObj04;
        break;
    case ID_OBJ05:
        obj = new (obj) cObj05;
        break;
    case ID_BOX:
        obj = new (obj) cObjBox;
        break;
    case ID_OBJ08:
        obj = new (obj) cObj08;
        break;
    case ID_OBJ09:
        obj = new (obj) cObj09;
        break;
    case ID_WEP_ITEM:
        obj = new (obj) cWepItem;
        break;
    case ID_WEP:
        obj = new (obj) cObjWep;
        break;
    case ID_OBJ12:
        obj = new (obj) cObj12;
        break;
    case ID_LADDER:
        obj = new (obj) cObjLadder;
        break;
    case ID_BELL:
        obj = new (obj) cObjBell;
        break;
    case ID_GATLING:
        obj = new (obj) cObjGatling;
        break;
    case ID_OBJ16:
        obj = new (obj) cObj16;
        break;
    case ID_OBJ18:
        obj = new (obj) cObj18;
        break;
    case ID_ITEM:
        obj = new (obj) cItemObj;
        break;
    case ID_GRENADE:
        obj = new (obj) cObjGrenade;
        break;
    case ID_SPEAR:
        obj = new (obj) cObjSpear;
        break;
    case ID_OBJ1C:
        obj = new (obj) cObj1c;
        break;
    case ID_CHAIN:
        obj = new (obj) cObjChain;
        break;
    case ID_OBA_MODEL:
        obj = new (obj) cObjObaModel;
        break;
    case ID_ROCKET:
        obj = new (obj) cObjRocket;
        break;
    case ID_LAUNCHER:
        obj = new (obj) cObjLauncher;
        break;
    case ID_OBJ26:
        obj = new (obj) cObj26;
        break;
    case ID_GRE_FIRE:
        obj = new (obj) cObjGreFire;
        break;
    case ID_GRE_LIGHT:
        obj = new (obj) cObjGreLight;
        break;
    case ID_GONDOLA:
        obj = new (obj) cObjGondola;
        break;
    case ID_ROBO:
        obj = new (obj) cObjRobo;
        break;
    case ID_MISSILE:
        obj = new (obj) cObjMissile;
        break;
    case ID_YAGURA:
        obj = new (obj) cObjYagura;
        break;
    case ID_EGG:
        obj = new (obj) cObjEgg;
        break;
    case ID_TROLLEY:
        obj = new (obj) cObjTrolley;
        break;
    case ID_BULL:
        obj = new (obj) cObjBull;
        break;
    case ID_PILLAR:
        obj = new (obj) cObjPillar;
        break;
    case ID_GON:
        obj = new (obj) cObjGon;
        break;
    case ID_OBJ41:
        obj = new (obj) cObj41;
        break;
    case ID_BATTERY:
        obj = new (obj) cObjBattery;
        break;
    default:
        ObjInitFunc[id](obj);
        break;
    }
    obj->serial_no = serial_no;
    serial_no++;
    obj->id = id;
    return 1;
}

int cObjMgr::construct(cObj* obj, u32 id)
{
    return construct(obj, (ID)id);
}

void cObjMgr::move()
{
    dieCheck();

    cObj* obj = active;
    while (obj) {
        cObj* now = obj;
        obj = (cObj*)obj->next;
        if (now->be_flag & BE_MOVE) {
            ObjMove(now);
        }
    }
}

static void ObjMove(cObj* obj)
{
    if (!STA_CK(STATUS_FLAG_23) || obj->be_flag & BE_NO_SUSPEND) {
        obj->move();
        ShapeMove(obj->model_info);
        obj->updateOldPos();
    }
}

void cObjMgr::destroy(cObj* obj)
{
    if (obj->isAlive()) {
        obj->push();
        cManager<cObj>::destroy(obj);
    }
}

cObj::cObj()
{
    be_flag |= BE_ALIVE | BE_MOVE;
    model_type = 1;
}
