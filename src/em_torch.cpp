/* A torch or a lamp: on a wall, in a hand, or fallen and burning. */
#include "new.h"
#include "em_torch.h"
#include "EtcModel.h"
#include "at_check.h"
#include "atari.h"
#include "dmg.h"
#include "em_atck.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "vu0math.h"

static void checkDamage(cEmTorch* em);
static void breakTorch(cEmTorch* em, u32 type);
static void r0_init(cEmTorch* em);
static void r0_move(cEmTorch* em);
static void r1_stand(cEmTorch* em);
static void r1_parent(cEmTorch* em);
static void r1_broken(cEmTorch* em);
static void r1_fall(cEmTorch* em);
static void initYarare(cEmTorch* em);

static void (*torch_r0_tbl[4])(cEmTorch*) = { r0_init, r0_move };
/* r_no[1]: what it does */
enum { R1_STAND, R1_PARENT, R1_BROKEN, R1_FALL };

static void (*torch_r1_tbl[4])(cEmTorch*) = { r1_stand, r1_parent, r1_broken, r1_fall };

cEmTorch* SetTorch(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 no)
{
    cEmTorch* em = (cEmTorch*)EmMgr.create(EM_ID_TORCH);
    if (em == NULL) {
        return NULL;
    }
    EM_TORCH_WORK* wk = &em->wk;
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
        EtcSetAddAmb(em, ETC_AMB_KIND_TORCH);
        break;
    case 5:
        EtcSetAddAmb(em, ETC_AMB_KIND_TORCH_5);
        break;
    }
    wk->eff = 0xFF;
    switch (em->type) {
    case 0:
    default:
        wk->w = 300.0f;
        wk->h = 300.0f;
        wk->d = 450.0f;
        break;
    case 4:
        wk->w = 250.0f;
        wk->h = 500.0f;
        wk->d = 250.0f;
        break;
    case 2:
        wk->w = 300.0f;
        wk->h = 300.0f;
        wk->d = 300.0f;
        break;
    case 3:
        wk->w = 300.0f;
        wk->h = 600.0f;
        wk->d = 300.0f;
        break;
    case 1:
        wk->w = 250.0f;
        wk->h = 700.0f;
        wk->d = 250.0f;
        break;
    case 5:
        wk->w = 400.0f;
        wk->h = 600.0f;
        wk->d = 400.0f;
        break;
    }
    em->atari_info.init(0.0f, 0.0f, 0.0f, 700.0f, 400.0f, 500.0f, 500.0f, 0, 2, 0);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    em->atari_info.off();
    initYarare(em);
    em->max_hp = em->hp;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 1000.0f }, 0x10);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~BE_FOOT_SHADOW;
    switch (em->type) {
    case 0:
    default:
        em->hp = 1000;
        break;
    case 1:
        em->hp = 1;
        break;
    case 2:
        em->hp = 1;
        break;
    case 3:
        em->hp = 1;
        break;
    case 4:
        em->hp = 1;
        break;
    case 5:
        em->hp = 1;
        break;
    }
    wk->flag = 0;
    wk->eff_id = 50;
    wk->no = no;
    u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
    if (flg && *flg & 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->setRno(1, R1_BROKEN, 0, 0);
    } else {
        em->setRno(1, R1_STAND, 0, 0);
    }
    return em;
}

static void checkDamage(cEmTorch* em)
{
    EM_TORCH_WORK* wk = &em->wk;
    int damage;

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
        damage = 999;
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (em->pl_dist > 36000000.0f) {
            damage = 999;
        } else {
            damage = 9999;
        }
        break;
    case WEP_KLAUSER_BLADE:
    default:
        damage = 9999;
        break;
    }
    LifeDownSet(em, damage, 0);
    if (em->type == 5) {
        EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 1, 0, 0, NULL, NULL);
    }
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
            breakTorch(em, 0);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (em->dmg_info.dist2 > 36000000.0f) {
                breakTorch(em, 0);
            } else {
                breakTorch(em, 1);
            }
            break;
        case WEP_KLAUSER_BLADE:
        default:
            breakTorch(em, 2);
            break;
        }
    } else {
        if (em->type == 0) {
            SndCall(1, 0x3F, &em->pos, 0, 0, em);
        }
        if (wk->eff != 0xFF) {
            EstSet(em, -1, NULL, NULL, wk->eff, 1, 0, 0, em, NULL);
        }
    }
}

static void breakTorch(cEmTorch* em, u32 type)
{
    EM_TORCH_WORK* wk = &em->wk;

    em->hp = 0;
    if (wk->eff != 0xFF) {
        switch (em->type) {
        default:
            EffectEspDelete(1, wk->eff_id, em, NULL);
            EffectEspgenDelete(1, wk->eff_id, em);
            EffectEfmDelete(1, wk->eff_id, em);
            switch (type) {
            case 0:
            default:
                EstSet(em, -1, NULL, NULL, wk->eff, 2, 0, 0, em, NULL);
                break;
            case 1:
                EstSet(em, -1, NULL, NULL, wk->eff, 2, 0, 0, em, NULL);
                break;
            case 2:
                EstSet(em, -1, NULL, NULL, wk->eff, 3, 0, 0, em, NULL);
                break;
            }
            break;
        case 4:
        case 5:
            break;
        }
    }
    switch (em->type) {
    case 0:
        em->be_flag &= ~BE_TRANS;
        SndCall(1, 0x40, &em->pos, 0, 0, em);
        em->setRno(1, R1_BROKEN, 0, 0);
        break;
    case 2:
    case 3:
        SndCall(6, 0x12, &em->pos, 0, 0, em);
        break;
    case 1:
    case 4:
        em->be_flag &= ~BE_TRANS;
        SndCall(6, 0x2A, &em->pos, 0, 0, em);
        em->setRno(1, R1_BROKEN, 0, 0);
        break;
    case 5:
        em->setRno(1, R1_FALL, 0, 0);
        break;
    }
}

void cEmTorch::move()
{
    checkDamage(this);
    be_flag &= ~0x4000;
    torch_r0_tbl[r_no[0]](this);
}

static void r0_init(cEmTorch* em)
{
    em->setRno(1, R1_STAND, 0, 0);
}

static void r0_move(cEmTorch* em)
{
    torch_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmTorch* em)
{
    EM_TORCH_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        RotMatrix(em->mat, em->ang);
        TransMatrix(em->mat, em->pos);
        ScaleMatrix(em->mat, em->sca);
        em->partsMatCalc();
        em->partsWorldCalc();
        wk->time = 30;
        em->r_no[2]++;
    }
    em->be_flag |= 0x4000;
}

/* In the hand of somebody, or fixed to a part of another thing. */
static void r1_parent(cEmTorch* em)
{
    EM_TORCH_WORK* wk = &em->wk;
    cEm* parent = wk->parent;
    Mtx mat;

    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    if (parent && parent->parts) {
        PSMTXConcat(parent->getPartsPtr(wk->parent_parts)->mat, em->mat, mat);
        if (!(em->wk.flag & 1)) {
            MtxNormalize(mat)
        }
        PSMTXCopy(mat, em->mat);
    }
    if (em->motion.data) {
        em->motion.state |= 0x40000000;
        MotionMove(em, NULL);
    } else {
        em->partsMatCalc();
    }
    em->partsWorldCalc();
}

static void r1_broken(cEmTorch* em)
{
    EM_TORCH_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        wk->broken_time = 150;
        em->r_no[2]++;
    }
    em->be_flag |= 0x4000;
}

/* It falls to the floor and burns there. */
static void r1_fall(cEmTorch* em)
{
    EM_TORCH_WORK* wk = &em->wk;
    float floor;

    switch (em->r_no[2]) {
    case 0: {
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        SndCall(6, 0x2D, &em->pos, 0, 0, em);
        em->r_no[2]++;
    }
    case 1:
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        wk->speed.y -= 20.0f;
        floor = EatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            EffectEspDelete(1, wk->eff_id, em, NULL);
            EffectEspgenDelete(1, wk->eff_id, em);
            EffectEfmDelete(1, wk->eff_id, em);
            EstSet(NULL, -1, &em->pos, NULL, wk->eff, 2, 0, 0, NULL, NULL);
            SndCall(6, 0x58, &em->pos, 0, 0, em);
            DmgMgr.set(DMG_TYPE_FIRE_5, 0x4B, &em->pos, 2500.0f, 1500.0f);
            em->be_flag &= ~BE_TRANS;
            em->r_no[2]++;
            break;
        }
        RotMatrix(em->mat, em->ang);
        TransMatrix(em->mat, em->pos);
        ScaleMatrix(em->mat, em->sca);
        if (em->motion.data) {
            em->motion.state |= 0x40000000;
            MotionMove(em, NULL);
        } else {
            em->partsMatCalc();
        }
        em->partsWorldCalc();
    case 2:
        em->be_flag |= 0x4000;
        break;
    }
}

static void initYarare(cEmTorch* em)
{
    EM_TORCH_WORK* wk = &em->wk;

    switch (em->type) {
    case 0:
    default:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, wk->w * 0.5f + 50.0f, wk->h, wk->d * 0.5f + 50.0f, 0, 1);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        YarareInitCube(em, 0.0f, -wk->h - 100.0f, 0.0f, wk->w * 0.5f + 50.0f, wk->h, wk->d * 0.5f + 50.0f, 0, 1);
        break;
    }
}

void cEmTorch::setBreak()
{
    if (hp > 0) {
        breakTorch(this, 0);
    }
}

void cEmTorch::setDelete()
{
    setRno(1, R1_BROKEN, 0, 0);
}

void cEmTorch::setEff(u8 no)
{
    EM_TORCH_WORK* p = &wk;

    p->eff = no;
    if (hp > 0) {
        EstSet(this, -1, NULL, NULL, p->eff, 0, 1, p->eff_id, this, NULL);
    }
}

void cEmTorch::setParent(cEm* parent, u32 parts, u32 scale)
{
    EM_TORCH_WORK* p = &wk;

    p->parent = parent;
    p->parent_parts = parts;
    if (scale) {
        wk.flag |= 1;
    } else {
        wk.flag &= ~1;
    }
    setRno(1, R1_PARENT, 0, 0);
}
