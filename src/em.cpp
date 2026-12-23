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
        switch (pG->pl_type) {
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
        em->motion_data = EmReadSearch(id, NULL, 0);
        if (em->motion_data == NULL) {
            return 0;
        }
        EmInitFunc(em);
        break;
    case EM_ID_OBJ:
        em = new (em) cEmObj;
        break;
    case EM_ID_DOOR:
        em = new (em) cEmDoor;
        break;
    case EM_ID_WEP:
        em = new (em) cEmWep;
        break;
    case EM_ID_BOX:
        em = new (em) cEmBox;
        break;
    case EM_ID_RACK:
        em = new (em) cEmRack;
        break;
    case EM_ID_WINDOW:
        em = new (em) cEmWindow;
        break;
    case EM_ID_TORCH:
        em = new (em) cEmTorch;
        break;
    case EM_ID_BARREL:
        em = new (em) cEmBarrel;
        break;
    case EM_ID_TREE:
        em = new (em) cEmTree;
        break;
    case EM_ID_ROCK:
        em = new (em) cEmRock;
        break;
    case EM_ID_SWITCH:
        em = new (em) cEmSwitch;
        break;
    case EM_ID_ITEM:
        em = new (em) cEmItem;
        break;
    case EM_ID_HIT:
        em = new (em) cEmHit;
        break;
    case EM_ID_BARRED:
        em = new (em) cEmBarred;
        break;
    case EM_ID_MINE:
        em = new (em) cEmMine;
        break;
    case EM_ID_SHIELD:
        em = new (em) cEmShield;
        break;
    case EM_ID_BAR:
        em = new (em) cEmBar;
        break;
    case 0xFF:
        em = new (em) cEm;
        break;
    default:
        em->motion_data = EmReadSearch(id, NULL, 0);
        if (em->motion_data == NULL) {
            return 0;
        }
        EmInitFunc(em);
        break;
    }
    if (IsGanado(em->id) == true) {
        em->id = 0x10;
    }
    em->serial_no = serial_no;
    serial_no++;
    em->list_no = 0xFF;
    em->id = id;
    em->org_motion_data = em->motion_data;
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
    item_id = item;
    item_num = num;
    item_flag_no = flag;
    item_room_flag_no = a;
    item_eff_type = b;
}

void cEm::setNoItem()
{
    item_id = 0xFFFF;
    item_num = 0;
    item_flag_no = 0;
    item_room_flag_no = 0;
    item_eff_type = 0;
}

static void moveEm(cEm* em)
{
    if (!em->isAlive()) {
        EmMgr.destroy(em);
        return;
    }
    if (STA_CK(STATUS_FLAG_23) && !(em->be_flag & BE_NO_SUSPEND)) {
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
    em->sub_dist = 1e16f;
    em->dmg_info.move();
    em->move();
    if (!em->isAlive()) {
        return;
    }
    em->be_flag &= ~BE_RIDE;
    ShapeMove(em->model_info);
    if (em->motion.se_no) {
        u32 no = em->motion.se_no - 1;
        Vec* pos = &em->getPartsPtr(0)->world;
        SndCall(8, no, pos, em->id, 0, em);
        em->motion.se_no = 0;
    }
    em->updateOldPos();
    em->alpha2 = 1.0f;
}

void cEm::move()
{
}

int cEm::initWork()
{
    be_flag = BE_ALIVE | BE_MOVE;
    model_type = 0;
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
    dist2 = x;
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
