/* A box or a vase that breaks, with an item in it. */
#include "new.h"
#include "em_box.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "at_check.h"
#include "atari.h"
#include "dmg.h"
#include "em_atck.h"
#include "esp_efm.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "mes.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "sce_at.h"
#include "sub.h"
#include "vu0math.h"

static void checkDamage(cEmBox* em);
static void breakBox(cEmBox* em, u32 type);
static void r0_init(cEmBox* em);
static void r0_move(cEmBox* em);
static void r1_stand(cEmBox* em);
static void r1_broken(cEmBox* em);
static void clearAt(cEmBox* em);
static void initYarare(cEmBox* em);
static void checkAction(cEmBox* em);
static int isBoxNear(cEmBox* em);
static void pushButton(cEmBox* em);
static void dropItem(cEmBox* em);

static void (*box_r0_tbl[4])(cEmBox*) = { r0_init, r0_move };
static void (*box_r1_tbl[2])(cEmBox*) = { r1_stand, r1_broken };

cEmBox* SetBox(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 no)
{
    cEmBox* em = (cEmBox*)EmMgr.create(EM_ID_BOX);
    if (em == NULL) {
        return NULL;
    }
    EM_BOX_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *(Vec*)pos;
    }
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return NULL;
    }
    em->type = type;
    switch (em->type) {
    default:
        EtcSetAddAmb(em, ETC_AMB_KIND_BOX);
        break;
    case 4:
        EtcSetAddAmb(em, ETC_AMB_KIND_BOX_4);
        break;
    case 6:
    case 7:
        EtcSetAddAmb(em, ETC_AMB_KIND_BOX_6);
        break;
    case 3:
    case 5:
        EtcSetAddAmb(em, ETC_AMB_KIND_BARREL);
        break;
    }
    wk->eff = 0xFF;
    switch (em->type) {
    case 0:
    default:
        em->setTarget(0, 0.0f, 150.0f, 0.0f);
        wk->w = 200.0f;
        wk->h = 350.0f;
        wk->d = 550.0f;
        break;
    case 1:
        em->setTarget(0, 0.0f, 300.0f, 0.0f);
        wk->w = 450.0f;
        wk->h = 600.0f;
        wk->d = 1000.0f;
        break;
    case 2:
        em->setTarget(0, 0.0f, 300.0f, 0.0f);
        wk->w = 200.0f;
        wk->h = 350.0f;
        wk->d = 550.0f;
        break;
    case 3:
        em->setTarget(0, 0.0f, 800.0f, 0.0f);
        wk->w = 660.0f;
        wk->h = 1250.0f;
        wk->d = 660.0f;
        break;
    case 4:
        em->setTarget(0, 0.0f, 0.0f, 0.0f);
        wk->w = 200.0f;
        wk->h = 350.0f;
        wk->d = 550.0f;
        break;
    case 5:
        em->setTarget(0, 0.0f, 300.0f, 0.0f);
        wk->w = 1200.0f;
        wk->h = 650.0f;
        wk->d = 600.0f;
        break;
    case 6:
        em->setTarget(0, 0.0f, 250.0f, 0.0f);
        wk->w = 250.0f;
        wk->h = 500.0f;
        wk->d = 250.0f;
        break;
    case 7:
        em->setTarget(0, 0.0f, 1000.0f, 0.0f);
        wk->w = 550.0f;
        wk->h = 1450.0f;
        wk->d = 550.0f;
        break;
    }
    wk->sat = NULL;
    wk->eat = NULL;
    em->type = type;
    switch (em->type) {
    default:
        em->atari_info.init(0.0f, 0.0f, 0.0f, 700.0f, 400.0f, 500.0f, 500.0f, 0, 2, 0);
        em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
        em->atari_info.off();
        break;
    case 3:
        em->atari_info.init(0.0f, 750.0f, 0.0f, 350.0f, 350.0f, 350.0f, 750.0f, 1, 0x2000, 10);
        em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
        em->atari_info.offSca();
        break;
    case 5:
    case 7:
        em->atari_info.init(0.0f, 750.0f, 0.0f, 300.0f, 300.0f, 300.0f, 750.0f, 1, 0x2000, 10);
        em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
        em->atari_info.offSca();
        break;
    }
    initYarare(em);
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x10);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~BE_FOOT_SHADOW;
    wk->flag = 0;
    wk->no = no;
    wk->item = 0xFFFFFFFF;
    wk->break_model = NULL;
    wk->break_tpl = NULL;
    wk->item_num = 0;
    u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
    if (flg && *flg & 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->setRno(1, 1, 0, 0);
        em->clearStatus(EM_STATUS_5);
    } else {
        em->setRno(1, 0, 0, 0);
        em->setStatus(EM_STATUS_5);
    }
    return em;
}

static void checkDamage(cEmBox* em)
{
    EM_BOX_WORK* wk = &em->wk;
    Vec pos;
    int damage;

    if (em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, &pos)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            breakBox(em, 0);
            return;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    switch (em->dmg_info.kind) {
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        em->dmg_info.time = 0;
        break;
    }
    switch (em->dmg_info.kind) {
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (em->pl_dist > 36000000.0f) {
            damage = 1000;
        } else {
            damage = 9999;
        }
        break;
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
    default:
        damage = 1000;
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
        damage = 9999;
        break;
    }
    LifeDownSet(em, damage, 0);
    if (em->hp <= 0) {
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KNIFE:
        case WEP_VP70:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_RUGER:
        case WEP_ADA_MACHINEGUN:
        case WEP_ADA_HK_SNIPER:
        case WEP_WESKER_RUGER:
        default:
            breakBox(em, 0);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (em->dmg_info.dist2 > 36000000.0f) {
                breakBox(em, 0);
            } else {
                breakBox(em, 1);
            }
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_LAUNCHER:
        case WEP_MINE:
        case WEP_MAGNUM:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            breakBox(em, 2);
            break;
        }
    }
    if (wk->eff != 0xFF && em->type != 4) {
        EmDmBloodSet2(em, wk->eff, 3, 0, 0, 0);
    }
}

/* type: how it was hit, 1 = from near, 2 = by an explosion */
static void breakBox(cEmBox* em, u32 type)
{
    EM_BOX_WORK* wk = &em->wk;

    em->hp = 0;
    em->be_flag &= ~BE_TRANS;
    if (wk->eff != 0xFF) {
        switch (em->type) {
        default:
            switch (type) {
            case 0:
            default:
                EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 0, 1, 0, em, NULL);
                if (wk->break_model == NULL && wk->break_tpl == NULL) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 4, 1, 0, em, NULL);
                }
                break;
            case 1:
                EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 1, 1, 0, em, NULL);
                if (wk->break_model == NULL && wk->break_tpl == NULL) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 4, 1, 0, em, NULL);
                }
                break;
            case 2:
                EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 2, 1, 0, em, NULL);
                if (wk->break_model == NULL && wk->break_tpl == NULL) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 4, 1, 0, em, NULL);
                }
                break;
            }
            break;
        case 5:
            switch (type) {
            case 0:
            default:
                EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 5, 1, 0, em, NULL);
                if (wk->break_model == NULL && wk->break_tpl == NULL) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 8, 1, 0, em, NULL);
                }
                break;
            case 1:
                EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 6, 1, 0, em, NULL);
                if (wk->break_model == NULL && wk->break_tpl == NULL) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 8, 1, 0, em, NULL);
                }
                break;
            case 2:
                EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 7, 1, 0, em, NULL);
                if (wk->break_model == NULL && wk->break_tpl == NULL) {
                    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 8, 1, 0, em, NULL);
                }
                break;
            }
            break;
        case 4:
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 0, 1, 0, em, NULL);
            break;
        }
    }
    if (wk->break_model && wk->break_tpl) {
        SetEffModel((u32)wk->break_model, (u32)wk->break_tpl, &em->pos, &em->ang);
    }
    switch (em->type) {
    default:
        SndCall(1, 0x1A, &em->pos, 0, 0, em);
        break;
    case 3:
    case 5:
        SndCall(1, 0x3C, &em->pos, 0, 0, em);
        break;
    case 4:
        SndCall(6, 0x34, &em->pos, 0, 0, em);
        break;
    case 6:
        SndCall(6, 0x5A, &em->pos, 0, 0, em);
        break;
    case 7:
        SndCall(6, 0x57, &em->pos, 0, 0, em);
        break;
    }
    clearAt(em);
    if (wk->item != 0xFFFFFFFF) {
        dropItem(em);
    }
    em->setRno(1, 1, 0, 0);
}

void cEmBox::move()
{
    checkDamage(this);
    be_flag &= ~0x4000;
    box_r0_tbl[r_no[0]](this);
    if (pG->room_no == 0x227) {
        EmAtCheck(this);
    }
    atari_info.move();
    checkAction(this);
}

static void r0_init(cEmBox* em)
{
    em->setRno(1, 0, 0, 0);
}

static void r0_move(cEmBox* em)
{
    box_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmBox* em)
{
    if (em->r_no[2] == 0) {
        RotMatrix(em->mat, em->ang);
        TransMatrix(em->mat, em->pos);
        ScaleMatrix(em->mat, em->sca);
        em->partsMatCalc();
        em->partsWorldCalc();
        em->r_no[2]++;
    }
    em->be_flag |= 0x4000;
}

static void r1_broken(cEmBox* em)
{
    EM_BOX_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        em->clearStatus(EM_STATUS_5);
        wk->broken_time = 150;
        em->atari_info.off();
        em->r_no[2]++;
    }
    em->be_flag |= 0x4000;
}

static void clearAt(cEmBox* em)
{
    EM_BOX_WORK* wk = &em->wk;

    if (wk->sat) {
        wk->sat->flag &= ~4;
    }
    if (wk->eat) {
        wk->eat->flag &= ~4;
    }
}

static void initYarare(cEmBox* em)
{
    EM_BOX_WORK* wk = &em->wk;

    YarareInitCube(em, 0.0f, 0.0f, 0.0f, wk->w * 0.5f + 50.0f, wk->h, wk->d * 0.5f + 50.0f, 0, 1);
    YarareAddCube(em, wk->yarare, 0.0f, 0.0f, 0.0f, wk->w * 0.5f * 0.5f, wk->h * 0.8f, wk->d * 0.5f * 0.8f, 0, 1);
}

void cEmBox::setEff(u8 no)
{
    EM_BOX_WORK* p = &wk;

    p->eff = no;
    if (hp > 0) {
        return;
    }
    if (p->break_model == NULL && p->break_tpl == NULL && p->eff != 0xFF) {
        switch (type) {
        case 4:
            break;
        default:
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, p->eff, 4, 1, 0, this, NULL);
            break;
        case 5:
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, p->eff, 8, 1, 0, this, NULL);
            break;
        }
    }
    if (p->break_model && p->break_tpl) {
        SetEffModel((u32)p->break_model, (u32)p->break_tpl, &pos, &ang);
    }
}

void cEmBox::setItem(u32 item, u32 num, u16 a, u16 b, s8)
{
    EM_BOX_WORK* p = &wk;

    p->item = item;
    p->item_num = num;
    p->field_0x2a8 = a;
    p->field_0x2aa = b;
}

/* In some rooms the player can look at it. */
static void checkAction(cEmBox* em)
{
    EM_BOX_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    Vec from;
    Vec to;

    if (em->hp <= 0) {
        return;
    }
    if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > PI / 4) {
        return;
    }
    PSMTXInverse(em->mat, mat);
    PSMTXMultVec(mat, &pPL->pos, &v);
    if (v.x > wk->w + 1000.0f || v.x < -(wk->w + 1000.0f) || v.y > wk->h + 0.0f || v.y < -(wk->h + 2000.0f)
        || v.z > wk->d + 1000.0f || v.z < -(wk->d + 1000.0f)) {
        return;
    }
    from = em->pos;
    to = pPL->pos;
    from.y += 200.0f;
    to.y = from.y;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return;
    }
    if (pG->room_no == 0x100 || pG->room_no == 0x101 || pG->room_no == 0x103 || pG->room_no == 0x106) {
        ActBtn.set(ACTION_TYPE_CHECK, SCE_PRIORITY_5, (void*)pushButton, em, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    }
}

/* Is there another box or barrel beside it? */
static int isBoxNear(cEmBox* em)
{
    cEm* other;

    for (u32 i = 0; i < 64; i++) {
        if (getRoomEtc(i, ETCMODEL_BOX_11, (void**)&other, 0) == 1
            || getRoomEtc(i, ETCMODEL_BOX_1E, (void**)&other, 0) == 1) {
            if (em != other && other->hp > 0 && PSVECSquareDistance(&em->pos, &other->pos) < 2250000.0f) {
                return 1;
            }
        }
    }
    return 0;
}

static inline void setMes(u32 no)
{
    Message* mes = cMes.getMes(0);
    s8 height = mes->height;
    s8 space = mes->line_space;
    cMes.MesSet(no, 100, 336 - space - height - 1, 1, 0, 0, 4);
}

static void pushButton(cEmBox* em)
{
    switch (em->type) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 6:
    case 7:
    default:
        if (pG->pl_type == 2) {
            setMes(0xAD);
        } else {
            setMes(3);
        }
        break;
    case 3:
    case 5:
        if (isBoxNear(em) == 1) {
            if (pG->pl_type == 2) {
                setMes(0xAF);
            } else {
                setMes(5);
            }
        } else {
            if (pG->pl_type == 2) {
                setMes(0xAE);
            } else {
                setMes(4);
            }
        }
        break;
    }
}

static void dropItem(cEmBox* em)
{
    EM_BOX_WORK* wk = &em->wk;

    if (wk->item != 0xFFFFFFFF) {
        SceAtCreateItemAt(em->pos, wk->item, wk->item_num, -1, -1, NULL, -1);
    }
}

void cEmBox::setBreakModel(u32 model, u32 tpl)
{
    EM_BOX_WORK* p = &wk;

    p->break_model = (void*)model;
    p->break_tpl = (void*)tpl;
}
