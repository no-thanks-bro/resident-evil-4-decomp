#include "em_barred.h"
#include "EtcModel.h"
#include "atari.h"
#include "em_atck.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

static void checkDamage(cEmBarred* em);
static void r1_stand(cEmBarred* em);
static void r1_open(cEmBarred* em);
static void r1_close(cEmBarred* em);
static void r1_broken(cEmBarred* em);
static void setEat(cEmBarred* em);
static int isNear(cEmBarred* em);
static int isUnder(cEmBarred* em);

/* r_no[1]: what it does */
enum { R1_STAND, R1_OPEN, R1_CLOSE, R1_BROKEN };

static void (*barred_r1_tbl[4])(cEmBarred*) = { r1_stand, r1_open, r1_close, r1_broken };

/* Its size, by the type. */
static inline void initAtari(cEmBarred* em)
{
    switch (em->type) {
    case 1:
    case 5:
    case 6:
    default:
        em->atari_info.init(0.0f, 1200.0f, 0.0f, 800.0f, 120.0f, 120.0f, 1200.0f, 0, 2, 0);
        break;
    case 8:
        em->atari_info.init(0.0f, 1300.0f, 0.0f, 850.0f, 120.0f, 120.0f, 1300.0f, 0, 2, 0);
        break;
    case 9:
        em->atari_info.init(0.0f, 1550.0f, 0.0f, 750.0f, 120.0f, 120.0f, 1550.0f, 0, 2, 0);
        break;
    case 2:
        em->atari_info.init(0.0f, 1300.0f, 0.0f, 800.0f, 120.0f, 120.0f, 1300.0f, 0, 2, 0);
        break;
    case 3:
        em->atari_info.init(0.0f, 2400.0f, 0.0f, 4150.0f, 230.0f, 230.0f, 2400.0f, 0, 2, 0);
        break;
    case 4:
        em->atari_info.init(0.0f, 1500.0f, 0.0f, 1500.0f, 230.0f, 230.0f, 1500.0f, 0, 2, 0);
        break;
    case 7:
        em->atari_info.init(0.0f, 1750.0f, 0.0f, 1950.0f, 230.0f, 230.0f, 1750.0f, 0, 2, 0);
        break;
    }
}

cEmBarred* SetEmBarred(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 no, u8 type)
{
    u16* flg = GetEtcFlgPtr(no, pG->room_no);
    cEmBarred* em = (cEmBarred*)EmMgr.create(EM_ID_BARRED);
    if (em == NULL) {
        return NULL;
    }
    EM_BARRED_WORK* wk = &em->wk;
    wk->no = no;
    em->type = type;
    if (type == 6) {
        em->ot_kind = 1;
    }
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return NULL;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 3000.0f, 3000.0f, 3000.0f }, 0x10);
    initAtari(em);
    em->atari_info.offSca();
    em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    em->setNoSuspend(1);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    switch (em->type) {
    case 1:
    case 5:
    default:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 800.0f, 2400.0f, 140.0f, 0, 0x41);
        em->max_hp = em->hp = 1000;
        break;
    case 8:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 850.0f, 2600.0f, 140.0f, 0, 0x41);
        em->max_hp = em->hp = 1000;
        break;
    case 9:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 750.0f, 3100.0f, 140.0f, 0, 0x41);
        em->max_hp = em->hp = 1000;
        break;
    case 6:
        YarareInitCube(em, 0.0f, 260.0f, 0.0f, 490.0f, 1880.0f, 140.0f, 0, 0x41);
        YarareAddCube(em, &wk->yarare[0], -490.0f, 0.0f, 0.0f, 80.0f, 2400.0f, 140.0f, 0, 0x41);
        YarareAddCube(em, &wk->yarare[1], 490.0f, 0.0f, 0.0f, 80.0f, 2400.0f, 140.0f, 0, 0x41);
        YarareAddCube(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 650.0f, 260.0f, 140.0f, 0, 0x41);
        YarareAddCube(em, &wk->yarare[3], 0.0f, 2040.0f, 0.0f, 650.0f, 260.0f, 140.0f, 0, 0x41);
        em->max_hp = em->hp = 1000;
        break;
    case 2:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 800.0f, 2700.0f, 120.0f, 0, 0x41);
        em->max_hp = em->hp = 1000;
        break;
    case 3:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 4150.0f, 4800.0f, 250.0f, 0, 0x41);
        em->max_hp = em->hp = 1000;
        break;
    case 4:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 1650.0f, 3150.0f, 250.0f, 0, 0x41);
        em->max_hp = em->hp = 1000;
        break;
    case 0:
    case 7:
        em->max_hp = em->hp = 1000;
        break;
    }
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
    wk->base = em->pos;
    switch (em->type) {
    case 0:
    case 1:
    case 5:
    case 6:
    default:
        wk->height = 2300.0f;
        break;
    case 8:
        wk->height = 2600.0f;
        break;
    case 9:
        wk->height = 3100.0f;
        break;
    case 2:
        wk->height = 2600.0f;
        break;
    case 3:
        wk->height = 3800.0f;
        break;
    case 4:
        wk->height = 3000.0f;
        break;
    case 7:
        wk->height = 3500.0f;
        break;
    }
    switch (em->type) {
    case 8:
        wk->width = 875.0f;
        break;
    case 9:
        wk->width = 875.0f;
        break;
    case 2:
        wk->width = 750.0f;
        break;
    case 3:
        wk->width = 4150.0f;
        break;
    case 4:
        wk->width = 1500.0f;
        break;
    case 7:
        wk->width = 2000.0f;
        break;
    case 0:
    case 1:
    case 5:
    case 6:
    default:
        wk->width = 675.0f;
        break;
    }
    wk->eat = NULL;
    for (u32 i = 0; i < 4; i++) {
        wk->frame_eat[i] = NULL;
    }
    wk->eff = 0xFF;
    if (flg && *flg & 2) {
        cParts* parts = em->getPartsPtr(1);
        em->yarare.flag &= ~1;
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
    }
    wk->lock = 0;
    wk->status = 1;
    wk->open = 1;
    wk->pair = NULL;
    if (em->type == 5 || em->type == 6 || em->type == 8 || em->type == 9) {
        wk->status = 2;
        wk->open = 0;
    }
    em->setRno(1, R1_STAND, 0, 0);
    if (flg && *flg & 1) {
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        em->atari_info.off();
        em->clearStatus(EM_STATUS_5);
        em->setRno(1, R1_BROKEN, 0, 0);
    }
    setEat(em);
    return em;
}

static void checkDamage(cEmBarred* em)
{
    EM_BARRED_WORK* wk = &em->wk;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    int near = 0;
    if (yarare->dist2 < 36000000.0f) {
        near = 1;
    }
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
    }
    /* the plate of the one with a frame falls off */
    if (em->type == 6 && yarare == &em->yarare && wk->eff != 0xFF) {
        Vec ang;
        float y = ABSF(Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI));
        if (y < PI / 2) {
            y = em->ang.y;
        } else {
            y = em->ang.y + PI;
        }
        y = LIMIT_ANGLE(y);
        ang.x = 0.0f;
        ang.y = y;
        ang.z = 0.0f;
        cParts* parts = em->getPartsPtr(1);
        EstSet(NULL, -1, &em->pos, &ang, wk->eff, 3, 0, 0, NULL, NULL);
        yarare->flag &= ~1;
        parts->sca.x = 0.0f;
        parts->sca.y = 0.0f;
        parts->sca.z = 0.0f;
        SndCall(6, 0x3B, &em->pos, 0, 0, em);
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 2;
        }
        return;
    }
    switch (em->dmg_info.kind) {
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
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 0, 0, 0, 0);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (wk->eff != 0xFF) {
            if (near) {
                EmDmBloodSet2(em, wk->eff, 1, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, wk->eff, 0, 0, 0, 0);
            }
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_ADA_HK_SNIPER:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
        if (wk->eff != 0xFF) {
            EmDmBloodSet2(em, wk->eff, 0, 0, 0, 0);
        }
        break;
    }
}

void cEmBarred::move()
{
    checkDamage(this);
    barred_r1_tbl[r_no[1]](this);
    atari_info.move();
    setEat(this);
}

void cEmBarred::setOpen(u8 mode)
{
    EM_BARRED_WORK* p = &wk;

    if (p->status == 1) {
        return;
    }
    if (r_no[1] == R1_OPEN || r_no[1] == R1_BROKEN) {
        return;
    }
    p->status = 0;
    p->open = 1;
    setRno(1, R1_OPEN, 0, mode);
}

void cEmBarred::setClose(u8 mode)
{
    EM_BARRED_WORK* p = &wk;

    if (p->status == 2) {
        return;
    }
    if (r_no[1] == R1_CLOSE) {
        return;
    }
    if (r_no[1] == R1_BROKEN) {
        return;
    }
    p->status = 0;
    p->open = 0;
    setRno(1, R1_CLOSE, 0, mode);
}

void cEmBarred::setOpened()
{
    EM_BARRED_WORK* p = &wk;

    if (r_no[1] == R1_BROKEN) {
        return;
    }
    p->status = 1;
    p->open = 1;
    pos.y = p->base.y + 2500.0f;
    SndStop(p->se, 0);
    setRno(1, R1_STAND, 0, 0);
}

void cEmBarred::setClosed()
{
    EM_BARRED_WORK* p = &wk;

    if (r_no[1] == R1_BROKEN) {
        return;
    }
    p->status = 2;
    p->open = 0;
    pos = wk.base;
    SndStop(p->se, 0);
    setRno(1, R1_STAND, 0, 0);
}

void cEmBarred::setLockMode(u8 mode)
{
    wk.lock = mode;
}

int cEmBarred::ckStatus()
{
    return wk.status;
}

bool cEmBarred::ckOpen()
{
    return wk.open != 0;
}

static void r1_stand(cEmBarred* em)
{
    EM_BARRED_WORK* wk = &em->wk;

    em->matUpdate();
    if (em->r_no[2] == 0) {
        wk->timer = 0;
        em->r_no[2]++;
    }
    if (em->type == 5 || em->type == 6 || em->type == 8 || em->type == 9) {
        if (isNear(em)) {
            wk->timer = 0;
            if (wk->status != 1 && wk->lock == 0) {
                wk->status = 0;
                wk->open = 1;
                em->setRno(1, R1_OPEN, 0, 0);
                if (wk->pair) {
                    wk->pair->setOpen(1);
                }
            }
        } else if (!(wk->flag & 1)) {
            wk->timer++;
            if (wk->status == 1 && wk->timer > 30 && wk->lock == 0) {
                wk->status = 0;
                wk->open = 0;
                em->setRno(1, R1_CLOSE, 0, 0);
                if (wk->pair) {
                    wk->pair->setClose(1);
                }
            }
        }
    }
}

static void r1_open(cEmBarred* em)
{
    EM_BARRED_WORK* wk = &em->wk;
    Vec v;

    wk->status = 0;
    wk->open = 1;
    switch (em->r_no[2]) {
    case 0:
        SndStop(wk->se, 0);
        if (em->r_no[3] == 0) {
            switch (em->type) {
            case 8:
            case 9:
                wk->se = SndCall(6, 0xF, &em->pos, 0, 0, em);
                break;
            case 5:
            case 6:
                wk->se = SndCall(6, 0xF, &em->pos, 0, 0, em);
                break;
            default:
                wk->se = SndCall(6, 0x24, &em->pos, 0, 0, em);
                break;
            }
        }
        em->r_no[2]++;
    case 1:
        switch (em->type) {
        default:
            if (em->type == 4) {
                em->pos.y += 50.0f;
            } else {
                em->pos.y += 100.0f;
            }
            if (em->pos.y > wk->base.y + wk->height) {
                em->pos.y = wk->base.y + wk->height;
                em->r_no[2]++;
            }
            break;
        case 5:
        case 6:
            v.x = 100.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            PSMTXMultVecSR(em->mat, &v, &v);
            PSVECAdd(&em->pos, &v, &em->pos);
            if (SQ_DIST(&em->pos, &wk->base) > 1690000.0f) {
                wk->status = 1;
                em->setRno(1, R1_STAND, 0, 0);
            }
            break;
        case 8:
            v.x = 100.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            PSMTXMultVecSR(em->mat, &v, &v);
            PSVECAdd(&em->pos, &v, &em->pos);
            if (SQ_DIST(&em->pos, &wk->base) > 2890000.0f) {
                wk->status = 1;
                em->setRno(1, R1_STAND, 0, 0);
            }
            break;
        case 9:
            v.x = 100.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            PSMTXMultVecSR(em->mat, &v, &v);
            PSVECAdd(&em->pos, &v, &em->pos);
            if (SQ_DIST(&em->pos, &wk->base) > 2890000.0f) {
                wk->status = 1;
                em->setRno(1, R1_STAND, 0, 0);
            }
            break;
        }
        break;
    case 2:
        if (em->r_no[3] == 0) {
            SndStop(wk->se, 0);
            wk->se = SndCall(6, 0x25, &em->pos, 0, 0, em);
        }
        wk->timer = 5;
        em->r_no[2]++;
    case 3:
        em->pos.x = wk->base.x + fRand1_1() * 20.0f;
        em->pos.y = wk->base.y + wk->height + fRand0_1() * 20.0f;
        em->pos.z = wk->base.z + fRand1_1() * 20.0f;
        if (wk->timer) {
            wk->timer--;
        } else {
            em->pos = wk->base;
            em->pos.y = wk->base.y + wk->height;
            wk->status = 1;
            em->setRno(1, R1_STAND, 0, 0);
        }
        break;
    }
    em->matUpdate();
}

static void r1_close(cEmBarred* em)
{
    EM_BARRED_WORK* wk = &em->wk;
    Vec d;

    wk->status = 0;
    wk->open = 0;
    switch (em->r_no[2]) {
    case 0:
        if (em->type == 4) {
            wk->speed = -10.0f;
        } else {
            wk->speed = -50.0f;
        }
        SndStop(wk->se, 0);
        if (em->r_no[3] == 0) {
            switch (em->type) {
            case 8:
            case 9:
                wk->se = SndCall(6, 0xF, &em->pos, 0, 0, em);
                break;
            case 5:
            case 6:
                wk->se = SndCall(6, 0xF, &em->pos, 0, 0, em);
                break;
            default:
                wk->se = SndCall(6, 0x24, &em->pos, 0, 0, em);
                break;
            }
        }
        em->r_no[2]++;
    case 1:
        switch (em->type) {
        default:
            em->pos.y += wk->speed;
            em->pos.y += wk->speed;
            if (em->type == 4) {
                wk->speed -= 10.0f;
            } else {
                wk->speed -= 15.0f;
            }
            if (em->pos.y < wk->base.y) {
                em->pos.y = wk->base.y;
                em->r_no[2]++;
            }
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            PSVECSubtract(&wk->base, &em->pos, &d);
            if (d.x * d.x + d.y * d.y + d.z * d.z <= 10000.0f) {
                em->pos = wk->base;
                em->r_no[2]++;
            } else {
                VECNormalize(&d, &d);
                PSVECScale(&d, &d, 100.0f);
                PSVECAdd(&em->pos, &d, &em->pos);
            }
            break;
        }
        if (isUnder(em)) {
            wk->status = 0;
            wk->open = 1;
            em->setRno(1, R1_OPEN, 0, 0);
            if (wk->pair) {
                wk->pair->setOpen(1);
            }
        }
        break;
    case 2:
        switch (em->type) {
        default:
            if (em->r_no[3] == 0) {
                SndStop(wk->se, 0);
                wk->se = SndCall(6, 0x27, &em->pos, 0, 0, em);
            }
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            break;
        }
        switch (em->type) {
        default:
            if (wk->eff != 0xFF) {
                EstSet(em, -1, NULL, NULL, wk->eff, 2, 0, 0, em, NULL);
            }
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            break;
        }
        wk->timer = 5;
        em->r_no[2]++;
    case 3:
        em->pos.x = wk->base.x + fRand1_1() * 20.0f;
        em->pos.y = wk->base.y + fRand0_1() * 20.0f;
        em->pos.z = wk->base.z + fRand1_1() * 20.0f;
        if (wk->timer) {
            wk->timer--;
        } else {
            em->pos = wk->base;
            wk->status = 2;
            em->setRno(1, R1_STAND, 0, 0);
        }
        break;
    }
    em->matUpdate();
    if (wk->lock == 0) {
        if (em->type == 5 || em->type == 6 || em->type == 8 || em->type == 9) {
            if (isNear(em) && wk->status != 1) {
                wk->status = 0;
                wk->open = 1;
                em->setRno(1, R1_OPEN, 0, 0);
                if (wk->pair) {
                    wk->pair->setOpen(1);
                }
            }
        }
    }
}

static void r1_broken(cEmBarred* em)
{
    EM_BARRED_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        em->clearStatus(EM_STATUS_5);
        em->atari_info.off();
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        em->r_no[2]++;
    }
}

/* The hit models that stop shots and enemies. */
static void setEat(cEmBarred* em)
{
    EM_BARRED_WORK* wk = &em->wk;
    float w;
    float h;
    float d;
    u32 flag;
    Vec p[4];

    if (em->hp <= 0) {
        em->atari_info.off();
        if (wk->eat) {
            wk->eat->flag &= ~4;
        }
        if (wk->frame_eat[0]) {
            wk->frame_eat[0]->flag &= ~4;
        }
        if (wk->frame_eat[1]) {
            wk->frame_eat[1]->flag &= ~4;
        }
        if (wk->frame_eat[2]) {
            wk->frame_eat[2]->flag &= ~4;
        }
        if (wk->frame_eat[3]) {
            wk->frame_eat[3]->flag &= ~4;
        }
        return;
    }
    flag = 0;
    switch (em->type) {
    case 1:
    case 5:
    default:
        w = 675.0f;
        d = 60.0f;
        h = 2350.0f;
        break;
    case 6:
        w = 675.0f;
        d = 60.0f;
        h = 2350.0f;
        break;
    case 8:
    case 9:
        w = 875.0f;
        d = 60.0f;
        h = 2650.0f;
        break;
    case 2:
        w = 750.0f;
        d = 60.0f;
        h = 2600.0f;
        break;
    case 3:
        w = 4150.0f;
        d = 125.0f;
        h = 4800.0f;
        break;
    case 4:
        w = 1500.0f;
        d = 125.0f;
        h = 3000.0f;
        break;
    case 7:
        w = 2000.0f;
        d = 115.0f;
        h = 3500.0f;
        flag = 0x404000;
        break;
    case 0:
        w = 675.0f;
        d = 60.0f;
        h = 2350.0f;
        flag = 0x404000;
        break;
    }
    if (wk->eat == NULL) {
        float y = 0.0f;
        float height = h;
        if (em->type == 6) {
            y = 260.0f;
            height = h - 260.0f;
        }
        p[0].x = -w;
        p[0].y = y;
        p[0].z = -d;
        p[1].x = w;
        p[1].y = y;
        p[1].z = -d;
        p[2].x = w;
        p[2].y = y;
        p[2].z = d;
        p[3].x = -w;
        p[3].y = y;
        p[3].z = d;
        wk->eat = EatMgr.create(&em->pos, &em->ang, p, height, flag, 0);
    } else {
        wk->eat->flag |= 4;
        wk->eat->setCoord(em->pos, em->ang);
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg && *flg & 2) {
            wk->eat->flag &= ~4;
        }
    }
    if (em->type == 6) {
        if (wk->frame_eat[0] == NULL) {
            p[0].x = -w;
            p[0].y = 0.0f;
            p[0].z = -d;
            p[1].x = -w + 160.0f;
            p[1].y = 0.0f;
            p[1].z = -d;
            p[2].x = -w + 160.0f;
            p[2].y = 0.0f;
            p[2].z = d;
            p[3].x = -w;
            p[3].y = 0.0f;
            p[3].z = d;
            wk->frame_eat[0] = EatMgr.create(&em->pos, &em->ang, p, h, flag, 0);
        } else {
            wk->frame_eat[0]->flag |= 4;
            wk->frame_eat[0]->setCoord(em->pos, em->ang);
        }
        if (wk->frame_eat[1] == NULL) {
            p[0].x = w - 160.0f;
            p[0].y = 0.0f;
            p[0].z = -d;
            p[1].x = w;
            p[1].y = 0.0f;
            p[1].z = -d;
            p[2].x = w;
            p[2].y = 0.0f;
            p[2].z = d;
            p[3].x = w - 160.0f;
            p[3].y = 0.0f;
            p[3].z = d;
            wk->frame_eat[1] = EatMgr.create(&em->pos, &em->ang, p, h, flag, 0);
        } else {
            wk->frame_eat[1]->flag |= 4;
            wk->frame_eat[1]->setCoord(em->pos, em->ang);
        }
        if (wk->frame_eat[2] == NULL) {
            p[0].x = -w;
            p[0].y = 0.0f;
            p[0].z = -d;
            p[1].x = w;
            p[1].y = 0.0f;
            p[1].z = -d;
            p[2].x = w;
            p[2].y = 0.0f;
            p[2].z = d;
            p[3].x = -w;
            p[3].y = 0.0f;
            p[3].z = d;
            wk->frame_eat[2] = EatMgr.create(&em->pos, &em->ang, p, 260.0f, flag, 0);
        } else {
            wk->frame_eat[2]->flag |= 4;
            wk->frame_eat[2]->setCoord(em->pos, em->ang);
        }
        if (wk->frame_eat[3] == NULL) {
            p[0].x = -w;
            p[0].y = h - 260.0f;
            p[0].z = -d;
            p[1].x = w;
            p[1].y = h - 260.0f;
            p[1].z = -d;
            p[2].x = w;
            p[2].y = h - 260.0f;
            p[2].z = d;
            p[3].x = -w;
            p[3].y = h - 260.0f;
            p[3].z = d;
            wk->frame_eat[3] = EatMgr.create(&em->pos, &em->ang, p, 260.0f, flag, 0);
        } else {
            wk->frame_eat[3]->flag |= 4;
            wk->frame_eat[3]->setCoord(em->pos, em->ang);
        }
    }
}

/* Is somebody so near that it opens by itself? */
static int isNear(cEmBarred* em)
{
    EM_BARRED_WORK* wk = &em->wk;

    switch (em->type) {
    case 5:
    case 6:
    case 8:
    case 9:
        break;
    default:
        return 0;
    }
    if (wk->lock) {
        return 0;
    }
    float range = 6250000.0f;
    if (wk->status == 1) {
        range = 12250000.0f;
    }
    if (SQ_DIST(&wk->base, &pPL->pos) < range) {
        return 1;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);
        if (!other->isAlive() || other->id >= EM_ID_OBJ || other->hp <= 0 || other == em) {
            continue;
        }
        if (SQ_DIST(&wk->base, &other->pos) < range) {
            return 1;
        }
    }
    return 0;
}

void cEmBarred::setEff(u8 no)
{
    wk.eff = no;
}

void cEmBarred::setBreak(tagVec* from)
{
    EM_BARRED_WORK* p = &wk;

    if (hp <= 0) {
        return;
    }
    Vec v;
    float y = ABSF(Muku(&pos, from, ang.y, PI));
    if (y < PI / 2) {
        y = ang.y;
    } else {
        y = ang.y + PI;
    }
    y = LIMIT_ANGLE(y);
    v.x = 0.0f;
    v.y = y;
    v.z = 0.0f;
    EstSet(NULL, -1, &pos, &v, p->eff, 3, 0, 0, NULL, NULL);
    atari_info.off();
    hp = 0;
    setRno(1, R1_BROKEN, 0, 0);
}

void cEmBarred::setNoClose()
{
    wk.flag |= 1;
}

void cEmBarred::setDouble(cEmBarred* other)
{
    EM_BARRED_WORK* p = &wk;

    if (other) {
        p->pair = other;
        other->wk.pair = this;
    }
}

void cEmBarred::setUnderCk()
{
    wk.flag |= 2;
}

/* Is somebody under it who would be hit? */
static int isUnder(cEmBarred* em)
{
    EM_BARRED_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;

    if (!(wk->flag & 2)) {
        return 0;
    }
    switch (em->type) {
    default:
        break;
    case 5:
    case 6:
    case 8:
    case 9:
        return 0;
    }
    if (em->pos.y - wk->base.y > 2200.0f) {
        return 0;
    }
    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, wk->base);
    PSMTXInverse(mat, mat);
    PSMTXMultVec(mat, &pPL->pos, &v);
    if (v.x > -wk->width && v.x < wk->width && v.y > -100.0f && v.y < 100.0f && v.z > -200.0f && v.z < 200.0f) {
        return 1;
    }
    if (pSUB) {
        PSMTXMultVec(mat, &pSUB->pos, &v);
        if (v.x > -wk->width && v.x < wk->width && v.y > -100.0f && v.y < 100.0f && v.z > -200.0f && v.z < 2100.0f) {
            return 1;
        }
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);
        if (!other->isAlive() || other->id >= EM_ID_OBJ || other->hp <= 0 || other == em || !(other->be_flag & BE_TRANS)) {
            continue;
        }
        PSMTXMultVec(mat, &other->pos, &v);
        if (v.x > -wk->width && v.x < wk->width && v.y > -100.0f && v.y < 100.0f && v.z > -200.0f && v.z < 200.0f) {
            return 1;
        }
    }
    return 0;
}
