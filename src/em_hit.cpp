#include "new.h"
#include "em_hit.h"
#include "EtcModel.h"
#include "at_check.h"
#include "math.h"
#include "motion.h"
#include "player.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"
#include "include_asm.h"

static void checkDamage(cEmHit* em);
static void r0_init(cEmHit* em);
static void r0_move(cEmHit* em);
static void r1_stand(cEmHit* em);
static void r1_parent(cEmHit* em);
static void r1_broken(cEmHit* em);
static void r1_beetle(cEmHit* em);
static void initYarare(cEmHit* em);

static void (*hit_r0_tbl[4])(cEmHit*) = { r0_init, r0_move };
static void (*hit_r1_tbl[4])(cEmHit*) = { r1_stand, r1_parent, r1_broken, r1_beetle };

cEmHit* SetEmHit(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type)
{
    cEmHit* em = (cEmHit*)EmMgr.create(0x5D);
    if (em == NULL) {
        return NULL;
    }
    EM_HIT_WORK* wk = &em->wk;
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
    em->field_0x11d = type;
    EtcSetAddAmb(em, (ETC_AMB_KIND)5);
    wk->eff = 0xFF;
    wk->w = 200.0f;
    wk->h = 200.0f;
    wk->d = 200.0f;
    em->atari_info.init(0.0f, 0.0f, 0.0f, 700.0f, 400.0f, 500.0f, 500.0f, 0, 2, 0);
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->atari_info.off();
    initYarare(em);
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x10);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus((EM_STATUS)1);
    em->setStatus((EM_STATUS)0xB);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~0x10;
    em->wk.flag = 0;
    wk->status = 0;
    wk->parent = NULL;
    wk->parent_parts = 0;
    wk->parent_scale = 0;
    em->setRno(1, 0, 0, 0);
    return em;
}

static void checkDamage(cEmHit* em)
{
    EM_HIT_WORK* wk = &em->wk;

    wk->status = 0;
    if (em->dmg_info.flag == 0) {
        em->dmg_info.kind = 0;
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == 0x14 || em->dmg_info.kind == 0x16 || em->dmg_info.kind == 0x17
        || em->dmg_info.kind == 0x2A || em->dmg_info.kind == 0xE || em->dmg_info.kind == 0x19
        || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == 0x10) {
        em->dmg_info.time = 0x11;
    }
    switch (em->field_0x11d) {
    case 0:
    default:
        em->hp = 0;
        wk->status = 1;
        em->setRno(1, 2, 0, 0);
        break;
    case 1:
    case 3:
        wk->status = 1;
        break;
    case 2:
        em->hp = 0;
        break;
    }
}

void cEmHit::move()
{
    wk.status = 0;
    checkDamage(this);
    be_flag &= ~0x4000;
    hit_r0_tbl[r_no[0]](this);
}

static void r0_init(cEmHit* em)
{
    em->setRno(1, 0, 0, 0);
}

static void r0_move(cEmHit* em)
{
    hit_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmHit* em)
{
    if (em->r_no[2] == 0) {
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        em->partsMatCalc();
        em->partsWorldCalc();
        em->r_no[2]++;
    }
    em->be_flag |= 0x4000;
}

/* Fixed to a part of another one. */
static void r1_parent(cEmHit* em)
{
    EM_HIT_WORK* wk = &em->wk;
    cEm* parent = wk->parent;
    Mtx mat;

    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    if (parent && parent->parts) {
        PSMTXConcat(parent->getPartsPtr(wk->parent_parts)->field_0x10, em->field_0x10, mat);
        if (wk->parent_scale == 0) {
            MtxNormalize(mat)
        }
        PSMTXCopy(mat, em->field_0x10);
    }
    if (em->motion.data) {
        em->motion.state |= 0x40000000;
        MotionMove(em, NULL);
    } else {
        em->partsMatCalc();
    }
    em->partsWorldCalc();
}

static void r1_broken(cEmHit* em)
{
    EM_HIT_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        em->be_flag &= ~2;
        wk->status = 1;
        em->r_no[2]++;
    case 1:
        em->be_flag |= 0x4000;
        break;
    }
}

/* A beetle: it flies away when the player shoots or comes near. */
static void r1_beetle(cEmHit* em)
{
    EM_HIT_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, wk->motion[0], NULL, 0, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (em->hp <= 0) {
            em->r_no[2]++;
        } else if (ABSF(Muku(&pPL->pos, &em->pos, em->ang.y, PI)) < PI / 6 && em->pl_dist < 2250000.0f) {
            em->hp = 0;
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, wk->motion[1], NULL, 0, 1, 0x1F);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, wk->motion[2], NULL, 3, 5, 0);
        wk->speed.x = 0.0f;
        wk->speed.y = 10.0f;
        wk->speed.z = 10.0f;
        PSMTXMultVecSR(em->field_0x10, &wk->speed, &wk->speed);
        wk->time = 300;
        em->r_no[2]++;
    case 5:
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        wk->speed.y = wk->speed.y * 0.9f + 4.0f;
        wk->speed.z = wk->speed.z * 0.9f + 4.0f;
        MotionMove(em, NULL);
        if (wk->time) {
            wk->time--;
            break;
        }
        em->field_0x188 -= 0.1f;
        if (em->field_0x188 <= 0.0f) {
            em->field_0x188 = 0.0f;
            em->be_flag &= ~2;
            em->r_no[2]++;
        }
        break;
    }
    em->partsWorldCalc();
}

static void initYarare(cEmHit* em)
{
    EM_HIT_WORK* wk = &em->wk;

    YarareInitCube(em, 0.0f, 0.0f, 0.0f, wk->w * 0.5f + 50.0f, wk->h, wk->d * 0.5f + 50.0f, 0, 1);
}

int cEmHit::ckStatus()
{
    return wk.status;
}

u8 cEmHit::ckDmgWeapon()
{
    if (wk.status == 0) {
        return 0;
    }
    return dmg_info.kind;
}

void cEmHit::clearDmgWeapon()
{
    wk.status = 0;
}

void cEmHit::setParent(cEm* parent, u32 parts, u32 scale)
{
    EM_HIT_WORK* p = &wk;

    p->parent = parent;
    p->parent_parts = parts;
    p->parent_scale = scale;
    setRno(1, 1, 0, 0);
    atari_info.off();
}

void cEmHit::setBeetle(u32 sit, u32 start, u32 fly)
{
    EM_HIT_WORK* p = &wk;

    p->motion[0] = (void*)sit;
    p->motion[1] = (void*)start;
    p->motion[2] = (void*)fly;
    if (sit && start && fly) {
        YarareInitCube(this, 0.0f, 0.0f, 0.0f, 50.0f, 100.0f, 100.0f, 1, 1);
        hp = 1;
        r_no[0] = 1;
        r_no[1] = 3;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}
