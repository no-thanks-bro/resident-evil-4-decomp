/* A lever that opens and closes a door of bars. */
#include "em_switch.h"
#include "EtcModel.h"
#include "at_check.h"
#include "act_btn.h"
#include "em_atck.h"
#include "em_barred.h"
#include "em_barrel.h"
#include "global.h"
#include "math.h"
#include "player.h"
#include "ps2snd.h"
#include "sub.h"
#include "vu0math.h"

static void checkDamage(cEmSwitch* em);
static void r1_stand(cEmSwitch* em);
static void r1_open(cEmSwitch* em);
static void r1_close(cEmSwitch* em);
static void checkAction(cEmSwitch* em);
void openAct(cEmSwitch* em);
void closeAct(cEmSwitch* em);

/* r_no[1]: what it does */
enum { R1_STAND, R1_OPEN, R1_CLOSE };

static void (*switch_r1_tbl[3])(cEmSwitch*) = { r1_stand, r1_open, r1_close };

static void checkDamage(cEmSwitch* em)
{
    EM_SWITCH_WORK* wk = &em->wk;
    int near;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    near = 0;
    if (em->dmg_info.yarare->dist2 < 36000000.0f) {
        near = 1;
    }
    if (em->dmg_info.kind == WEP_KICK || em->dmg_info.kind == WEP_GRE_FIRE || em->dmg_info.kind == WEP_GRE_LIGHT
        || em->dmg_info.kind == WEP_KLAUSER_GRE_LIGHT || em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN
        || em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
    }
    switch (em->dmg_info.kind) {
    case WEP_LAUNCHER:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_BLADE:
        return;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            EmDmBloodSet2(em, 0x66, 1, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x66, 0, 0, 0, 0);
        }
        break;
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
        EmDmBloodSet2(em, 0x66, 0, 0, 0, 0);
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_GOVERNMENT:
        EmDmBloodSet2(em, 0x66, 0, 0, 0, 0);
        break;
    }
    if (wk->shoot) {
        if (em->ckOpen()) {
            em->setClose();
        } else {
            em->setOpen();
        }
    }
}

cEmSwitch* SetEmSwitch(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 no)
{
    u16* flg = GetEtcFlgPtr(no, pG->room_no);
    if (flg && *flg & 1) {
        return NULL;
    }
    cEmSwitch* em = (cEmSwitch*)EmMgr.createBack(EM_ID_SWITCH);
    if (em == NULL) {
        return NULL;
    }
    EM_SWITCH_WORK* wk = &em->wk;
    wk->no = no;
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return em;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 0x10);
    em->atari_info.init(0.0f, 0.0f, -700.0f, 350.0f, 700.0f, 700.0f, 2000.0f);
    em->atari_info.flag &= ~0x300;
    em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    YarareInitCube(em, 0.0f, -300.0f, 0.0f, 250.0f, 600.0f, 200.0f, 0, 1);
    em->hp = 0;
    em->max_hp = 1000;
    if (pos) {
        em->pos = *(Vec*)pos;
    } else {
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
    }
    em->old_pos = em->pos;
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    wk->status = 1;
    wk->open = 1;
    wk->barred = NULL;
    wk->barred2 = NULL;
    wk->connect = NULL;
    wk->mode = 0;
    wk->shoot = 1;
    wk->barrel = 0;
    wk->barrel_time = 0;
    wk->dist = 1500.0f;
    em->setActButton(true);
    em->setRno(1, R1_STAND, 0, 0);
    return em;
}

void cEmSwitch::move()
{
    EM_SWITCH_WORK* p = &wk;

    if (p->barrel_time) {
        p->barrel_time--;
    }
    checkDamage(this);
    switch_r1_tbl[r_no[1]](this);
}

static void r1_stand(cEmSwitch* em)
{
    em->matUpdate();
    checkAction(em);
}

static void r1_open(cEmSwitch* em)
{
    EM_SWITCH_WORK* wk = &em->wk;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        SndCall(6, 0x23, &em->pos, 0, 0, em);
        em->r_no[2]++;
    case 1:
        parts = em->getPartsPtr(1);
        parts->ang.x -= RAD(10.0f);
        if (parts->ang.x < 0.0f) {
            parts->ang.x = 0.0f;
            if (wk->barred) {
                wk->barred->setOpen(0);
            }
            if (wk->barred2) {
                wk->barred2->setOpen(0);
            }
            wk->status = 1;
            if (wk->mode == 2) {
                wk->status = 0;
                wk->open = 0;
                em->setRno(1, R1_CLOSE, 0, 0);
            } else {
                em->setRno(1, R1_STAND, 0, 0);
            }
        }
        break;
    }
    em->matUpdate();
}

static void r1_close(cEmSwitch* em)
{
    EM_SWITCH_WORK* wk = &em->wk;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        SndCall(6, 0x23, &em->pos, 0, 0, em);
        em->r_no[2]++;
    case 1:
        parts = em->getPartsPtr(1);
        parts->ang.x += RAD(10.0f);
        if (parts->ang.x > RAD(78.0f)) {
            parts->ang.x = RAD(78.0f);
            if (wk->barred) {
                wk->barred->setClose(0);
            }
            if (wk->barred2) {
                wk->barred2->setClose(0);
            }
            if (wk->barrel && wk->barrel_time == 0) {
                Vec pos;
                Vec ang;
                pos.x = -63.0f;
                pos.y = 20000.0f;
                pos.z = -11699.0f;
                ang.x = 0.0f;
                ang.y = RAD(78.75f);
                ang.z = 0.0f;
                SetR227Barrel(&pos, &ang);
                wk->barrel_time = 150;
            }
            wk->status = 2;
            if (wk->mode == 3) {
                wk->status = 0;
                wk->open = 1;
                em->setRno(1, R1_OPEN, 0, 0);
            } else {
                em->setRno(1, R1_STAND, 0, 0);
            }
        }
        break;
    }
    em->matUpdate();
}

int cEmSwitch::ckSwitch()
{
    return wk.status;
}

bool cEmSwitch::ckOpen()
{
    return wk.open != 0;
}

void cEmSwitch::setOpen()
{
    EM_SWITCH_WORK* p = &wk;

    if (p->status == 2) {
        p->status = 0;
        p->open = 1;
        setRno(1, R1_OPEN, 0, 0);
        if (p->connect) {
            p->connect->setOpen();
        }
    }
}

void cEmSwitch::setClose()
{
    EM_SWITCH_WORK* p = &wk;

    if (p->status == 1 && p->mode != 1) {
        p->status = 0;
        p->open = 0;
        setRno(1, R1_CLOSE, 0, 0);
        if (p->connect) {
            p->connect->setClose();
        }
    }
}

void cEmSwitch::setOpened()
{
    EM_SWITCH_WORK* p = &wk;

    getPartsPtr(1)->ang.x = 0.0f;
    p->status = 1;
    p->open = 1;
}

void cEmSwitch::setClosed()
{
    EM_SWITCH_WORK* p = &wk;

    getPartsPtr(1)->ang.x = RAD(78.0f);
    p->status = 2;
    p->open = 0;
}

void cEmSwitch::setBarred(cEmBarred* barred)
{
    EM_SWITCH_WORK* p = &wk;

    p->barred = barred;
    if (p->status == 1) {
        barred->setOpened();
    }
    if (p->status == 2) {
        barred->setClosed();
    }
}

void cEmSwitch::setBarred2nd(cEmBarred* barred)
{
    EM_SWITCH_WORK* p = &wk;

    p->barred2 = barred;
    if (p->status == 1) {
        barred->setOpened();
    }
    if (p->status == 2) {
        barred->setClosed();
    }
}

void cEmSwitch::setConnectSwitch(cEmSwitch* connect)
{
    EM_SWITCH_WORK* p = &wk;

    p->connect = connect;
    if (p->status == 1) {
        connect->setOpened();
    }
    if (p->status == 2) {
        connect->setClosed();
    }
}

void cEmSwitch::setActButton(bool on)
{
    wk.act_button = on;
}

/* The player stands in front of it and looks at it: the button is shown. */
static void checkAction(cEmSwitch* em)
{
    EM_SWITCH_WORK* wk = &em->wk;
    float x, z;

    if (wk->act_button == 0) {
        return;
    }
    if (wk->status == 0) {
        return;
    }
    x = em->pos.x - pPL->pos.x;
    z = em->pos.z - pPL->pos.z;
    if (x * x + z * z > wk->dist * wk->dist) {
        return;
    }
    if (ABSF(em->pos.y - (pPL->pos.y + 1000.0f)) > 1000.0f) {
        return;
    }
    if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > PI / 4) {
        return;
    }
    if (em->type != 1) {
        if (ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI)) > PI / 2) {
            return;
        }
    }
    if (wk->status == 2) {
        ActBtn.set(ACTION_TYPE_OPERATE, SCE_PRIORITY_5, (void*)openAct, em, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (wk->status == 1 && wk->mode != 1) {
        ActBtn.set(ACTION_TYPE_OPERATE, SCE_PRIORITY_5, (void*)closeAct, em, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    }
}

void openAct(cEmSwitch* em)
{
    em->setOpen();
}

void closeAct(cEmSwitch* em)
{
    em->setClose();
}

void cEmSwitch::setOpenOnly()
{
    wk.mode = 1;
}

void cEmSwitch::setAutoOpen()
{
    wk.mode = 3;
}

void cEmSwitch::setBarrel()
{
    wk.barrel = 1;
}

void cEmSwitch::setLongCk()
{
    wk.dist = 2000.0f;
}
