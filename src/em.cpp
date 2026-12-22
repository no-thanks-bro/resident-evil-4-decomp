/* FAKE: the three pointers to the players are of the class cPtr for all other files, only the plain form lies on 4 bytes. */
#define EM_DEFINES_PLAYERS
#include "em.h"
#include "em_bar.h"
#include "em_barred.h"
#include "em_barrel.h"
#include "em_box.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_item.h"
#include "em_mine.h"
#include "em_obj.h"
#include "em_rack.h"
#include "em_rock.h"
#include "em_shield.h"
#include "em_switch.h"
#include "em_torch.h"
#include "em_tree.h"
#include "em_wep.h"
#include "em_window.h"
#include "global.h"
#include "pl_ashley.h"
#include "pl_leon.h"
#include "ps2snd.h"
#include "read.h"
#include "route.h"
#include "shape.h"

cEmMgr EmMgr;
cPlayer* pPL;
cPlayer* pSUB;
cPlayer* pSUB2;
void (*EmInitFunc)(cEm*);
void (*PlInitFunc)(cEm*);

/* The result of the search in isBattle(). */
static int battle;

inline void setResult(int& result, int value)
{
    result = value;
}

static void moveEm(cEm* em);
static void checkBattle(cEm* em);

cEmMgr::cEmMgr() : cManager<cEm>(0xED0, 2)
{
    serial_no = 0;
}

void cEmMgr::log(char* format, ...)
{
}

int cEmMgr::construct(cEm* em, u32 id)
{
    switch (id) {
    case 0:
        switch (pG->field_0x7eea) {
        case 0:
            em = new (em) cPlLeon;
            break;
        case 1:
            em = new (em) cPlAshley;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            PlInitFunc(em);
            break;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        em->field_0x480 = (u32*)EmReadSearch(id, NULL, 0);
        if (em->field_0x480 == NULL) {
            return 0;
        }
        EmInitFunc(em);
        break;
    case 0x50:
        em = new (em) cEmObj;
        break;
    case 0x51:
        em = new (em) cEmDoor;
        break;
    case 0x52:
        em = new (em) cEmWep;
        break;
    case 0x53:
        em = new (em) cEmBox;
        break;
    case 0x55:
        em = new (em) cEmRack;
        break;
    case 0x56:
        em = new (em) cEmWindow;
        break;
    case 0x57:
        em = new (em) cEmTorch;
        break;
    case 0x58:
        em = new (em) cEmBarrel;
        break;
    case 0x59:
        em = new (em) cEmTree;
        break;
    case 0x5A:
        em = new (em) cEmRock;
        break;
    case 0x5B:
        em = new (em) cEmSwitch;
        break;
    case 0x5C:
        em = new (em) cEmItem;
        break;
    case 0x5D:
        em = new (em) cEmHit;
        break;
    case 0x5E:
        em = new (em) cEmBarred;
        break;
    case 0x5F:
        em = new (em) cEmMine;
        break;
    case 0x60:
        em = new (em) cEmShield;
        break;
    case 0x61:
        em = new (em) cEmBar;
        break;
    case 0xFF:
        em = new (em) cEm;
        break;
    default:
        em->field_0x480 = (u32*)EmReadSearch(id, NULL, 0);
        if (em->field_0x480 == NULL) {
            return 0;
        }
        EmInitFunc(em);
        break;
    }
    if (IsGanado(em->id) == true) {
        em->id = 0x10;
    }
    em->field_0x114 = serial_no;
    serial_no++;
    em->list_no = 0xFF;
    em->id = id;
    em->field_0x484 = em->field_0x480;
    em->be_flag |= 0x2000040;
    return 1;
}

bool cEmMgr::arrayAlloc(u32 count)
{
    cManager<cEm>::arrayAlloc(count);
    pPL = NULL;
    pSUB = NULL;
    pSUB2 = NULL;
    return true;
}

void cEmMgr::move()
{
    dieCheck();
    RouteCk();
    if (!(pG->stop_flag[0] & 0x20000000)) {
        forEach(moveEm);
    } else if (pSUB && !(pG->stop_flag[0] & 0x1000)) {
        moveEm(pSUB);
    }
}

void cEmMgr::destroy(cEm* em)
{
    if ((u32)em < 0x100000 || (u32)em > 0x7FFFFFF) {
        return;
    }
    if (em->isAlive()) {
        em->push();
        cManager<cEm>::destroy(em);
    }
}

int cEmMgr::isBattle()
{
    setResult(battle, false);
    forEach(checkBattle);
    return battle;
}

static void checkBattle(cEm* em)
{
    if (em->checkStatus(EM_STATUS_0)) {
        setResult(battle, true);
    }
}

static void destroyEm(cEm* em)
{
    if (em->id != 0) {
        EmMgr.destroy(em);
    }
}

void cEmMgr::destroyAll()
{
    forEach(destroyEm);
}

cEm* cEmMgr::getEmPtr(u8 id, cEm* em)
{
    if (em) {
        em = getNext(em);
    } else {
        em = getActiveWork();
    }
    while (em) {
        if (em->id == id) {
            return em;
        }
        em = getNext(em);
    }
    return NULL;
}

cEm::cEm()
{
    initWork();
}

void cEm::setStatus(EM_STATUS no)
{
    status |= 1 << no;
}

void cEm::clearStatus(EM_STATUS no)
{
    status &= ~(1 << no);
}

bool cEm::checkStatus(EM_STATUS no)
{
    u32 mask = 1 << no;

    return (status & mask) != 0;
}

int cEm::checkThrow()
{
    return 0;
}

void cEm::setItem(u16 item, u16 num, u16 flag, u16 a, s8 b)
{
    field_0x4b4 = item;
    field_0x4b6 = num;
    field_0x4b8 = flag;
    field_0x4ba = a;
    field_0x4cb = b;
}

void cEm::setNoItem()
{
    field_0x4b4 = 0xFFFF;
    field_0x4b6 = 0;
    field_0x4b8 = 0;
    field_0x4ba = 0;
    field_0x4cb = 0;
}

static void moveEm(cEm* em)
{
    if (!em->isAlive()) {
        EmMgr.destroy(em);
        return;
    }
    if (STA_CK(STATUS_FLAG_23) && !(em->be_flag & 0x800)) {
        return;
    }
    if (em == pPL) {
        return;
    }
    if (em == pSUB && pG->stop_flag[0] & 0x1000) {
        return;
    }
    float x = pPL->pos.x - em->pos.x;
    float z = pPL->pos.z - em->pos.z;
    em->pl_dist = x * x + z * z;
    em->field_0x49c = 1e16f;
    em->dmg_info.move();
    em->move();
    if (!em->isAlive()) {
        return;
    }
    em->be_flag &= ~0x20000000;
    ShapeMove(em->model_info);
    if (em->motion.se_no) {
        u32 no = em->motion.se_no - 1;
        Vec* pos = &em->getPartsPtr(0)->world;
        SndCall(8, no, pos, em->id, 0, em);
        em->motion.se_no = 0;
    }
    em->updateOldPos();
    em->field_0x18c = 1.0f;
}

void cEm::move()
{
}

int cEm::initWork()
{
    be_flag = 0x21;
    field_0x156 = 0;
    return 1;
}

cDmgInfo::cDmgInfo()
{
    clear();
}

void cDmgInfo::set(u8 new_flag, u8 new_time, u8 new_kind, tagVec& new_pos, float x, YARARE_INFO* new_yarare)
{
    flag = new_flag | 1;
    time = new_time;
    kind = new_kind;
    pos = (Vec&)new_pos;
    field_0x10 = x;
    yarare = new_yarare;
    if (kind > 0x30) {
        kind = 2;
    }
}

void cDmgInfo::set(u8 new_flag, u8 new_time)
{
    flag = new_flag;
    time = new_time;
}

void cDmgInfo::clear()
{
    flag = 0;
    time = 0;
}

void cDmgInfo::move()
{
    if (*(volatile u8*)&time & 0x80) { /* FAKE: only a volatile access keeps the second load of time */
        return;
    }
    if (time & 0x7F) {
        time--;
        if (time == 0) {
            flag = 0;
        }
    }
}

int IsGanado(int id)
{
    if (id == 0x4B || id == 0x4E) {
        return false;
    }
    if (id >= 0x40 && id < 0x50) {
        return true;
    }
    if (id < 0x10) {
        return false;
    }
    return id < 0x21;
}
