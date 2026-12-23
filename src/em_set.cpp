#include "new.h"
#include "em_set.h"
#include "em.h"
#include "global.h"
#include "math.h"
#include "player.h"

cEm* errEm = NULL; /* what the functions return when there is no enemy */

/* Is the enemy of this line of the list dead? */
inline u32 CkEmDie(u32 no)
{
    if (pG->em_list_no >= 0) {
        return Flg_ck(pG->em_die_flag[pG->em_list_no], no);
    }
    return 0;
}

inline void SetEmDie(u32 no)
{
    if (pG->em_list_no >= 0) {
        Flg_on(pG->em_die_flag[pG->em_list_no], no);
    }
}

inline cEm* CreateEm(u32 id)
{
    if (id == 0xF || id == 0x25) {
        return EmMgr.createBack(id);
    }
    return EmMgr.create(id);
}

inline void SetEmData(cEm* em, EM_LIST* list)
{
    em->field_0x11d = list->type;
    em->field_0x4bd = list->field_0x03;
    em->field_0x4ac = list->field_0x04;
    em->field_0x4ca = list->field_0x0b;
    em->field_0x4a4 = list->field_0x1a * 1000.0f;
    em->max_hp = em->hp = list->hp;
    em->ang.x = list->ang_x * (PI / 16384.0f);
    em->ang.y = list->ang_y * (PI / 16384.0f);
    em->ang.z = list->ang_z * (PI / 16384.0f);
    em->pos.x = list->pos_x * 10.0f;
    em->pos.y = list->pos_y * 10.0f;
    em->pos.z = list->pos_z * 10.0f;
    em->old_pos = em->pos;
}

inline void SetListFlag(EM_LIST* list)
{
    list->flag |= 2;
    if (list->flag & 4) {
        list->flag |= 8;
        list->flag &= ~4;
    } else if (!(list->flag & 8)) {
        list->flag |= 4;
    }
}

inline void SetPlDist(cEm* em)
{
    cPlayer* pl = pPL;
    float x = pl->pos.x - em->pos.x;
    float z = pl->pos.z - em->pos.z;

    em->pl_dist = x * x + z * z;
    em->field_0x49c = 1.0e16f;
}

/* Is no enemy of this line in the room? */
static int ckListNo(u32 no)
{
    if (no == 0xFF) {
        return 1;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.at(i);
        if (em->isAlive() && em->list_no == (u8)no) {
            return 0;
        }
    }
    return 1;
}

void EmSetFromList()
{
    for (u32 i = 0; i < 256; i++) {
        EM_LIST* list = &pG->em_list[i];
        if (!(list->flag & 1)) {
            continue;
        }
        if (list->flag & 2) {
            continue;
        }
        if (CkEmDie(i)) {
            continue;
        }
        if (pG->stage != list->room_no >> 8 || pG->room != (list->room_no & 0xFF)) {
            continue;
        }
        if (!ckListNo(i)) {
            continue;
        }
        if (list->id == 0) {
            continue;
        }
        cEm* em = CreateEm(list->id);
        if (em == NULL) {
            continue;
        }
        SetEmData(em, list);
        em->list_no = i;
        SetListFlag(list);
        SetPlDist(em);
        em->move();
    }
}

cEm* EmSetFromList2(u32 no, u32 ck_die)
{
    EM_LIST* list = &pG->em_list[no];

    if (pG->stage != list->room_no >> 8 || pG->room != (list->room_no & 0xFF)) {
        return errEm;
    }
    if (list->flag & 2) {
        return errEm;
    }
    if (list->id == 0) {
        return errEm;
    }
    if (ck_die && CkEmDie(no)) {
        return errEm;
    }
    if (!ckListNo(no)) {
        return errEm;
    }
    cEm* em = CreateEm(list->id);
    if (em == NULL) {
        return errEm;
    }
    SetEmData(em, list);
    em->list_no = no;
    SetListFlag(list);
    SetPlDist(em);
    em->move();
    return em;
}

cEm* EmSetEvent(EM_LIST* list)
{
    cEm* em = CreateEm(list->id);

    if (em == NULL) {
        return errEm;
    }
    SetEmData(em, list);
    em->list_no = 0xFF;
    list->flag = 7;
    SetPlDist(em);
    em->move();
    return em;
}

cEm* GetEmPtrFromList(u32 no)
{
    if (no == 0xFF) {
        return NULL;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.at(i);
        if (em->isAlive() && em->list_no == (u8)no) {
            return em;
        }
    }
    return NULL;
}

EM_LIST* GetListPtrFromEm(cEm* em)
{
    if (em->list_no == 0xFF) {
        return NULL;
    }
    return &pG->em_list[em->list_no];
}

int GetEmIdFromList(u32 no)
{
    if (no >= 0xFF) {
        return 0xFF;
    }
    return pG->em_list[no].id;
}

void EmListSetAlive(u32 no, bool alive)
{
    EM_LIST* list = &pG->em_list[no];

    if (pG->stage == list->room_no >> 8 && pG->room == (list->room_no & 0xFF)) {
        if (alive == true) {
            list->flag |= 1;
        } else {
            list->flag &= ~1;
        }
    }
}

int EmListIsAlive(u32 no)
{
    EM_LIST* list = &pG->em_list[no];

    return list->flag & 1;
}

void EmSetDie(cEm* em)
{
    em->motion.state &= ~0x2000000;
    if (!CkEmDie(em->list_no)) {
        SetEmDie(em->list_no);
    }
}

void EmSetDieCnt(cEm*)
{
    pG->kill_cnt++;
    pG->kill_cnt_all++;
    if (pG->kill_cnt >= 9999) {
        pG->kill_cnt = 9999;
    }
    if (pG->kill_cnt_all >= 9999) {
        pG->kill_cnt_all = 9999;
    }
}

void EmSetRoomInit()
{
    for (u32 i = 0; i < 256; i++) {
        EM_LIST* list = &pG->em_list[i];
        list->flag &= ~2;
    }
}

void EmListWaitDelete()
{
    if (pG->field_0x8240[0] % 30 == 0) {
        for (u32 i = 0; i < 256; i++) {
        }
    }
}
