#include "new.h"
#include "em_item.h"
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
#include "rnd.h"
#include "vu0math.h"
#include "include_asm.h"

static void checkDamage(cEmItem* em);
static void r0_init(cEmItem* em);
static void r0_move(cEmItem* em);
static void r1_stand(cEmItem* em);
static void r1_hang(cEmItem* em);
static void r1_parent(cEmItem* em);
static void r1_fall(cEmItem* em);
static void r1_broken(cEmItem* em);
static void initYarare(cEmItem* em);
static void rotate(cEmItem* em);

static void (*item_r0_tbl[4])(cEmItem*) = { r0_init, r0_move };
static void (*item_r1_tbl[])(cEmItem*) = { r1_stand, r1_hang, r1_parent, r1_fall, r1_broken };

cEmItem* SetEmItem(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 no)
{
    cEmItem* em = (cEmItem*)EmMgr.create(0x5C);
    if (em == NULL) {
        return NULL;
    }
    EM_ITEM_WORK* wk = &em->wk;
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
    em->be_flag |= 0x4000;
    em->field_0x11d = type;
    EtcSetAddAmb(em, (ETC_AMB_KIND)4);
    wk->eff = 0xFF;
    switch (em->field_0x11d) {
    case 0:
    default:
        wk->w = 200.0f;
        wk->h = 300.0f;
        wk->d = 200.0f;
        break;
    case 1:
        wk->w = 100.0f;
        wk->h = 200.0f;
        wk->d = 10.0f;
        break;
    }
    em->atari_info.init(0.0f, 0.0f, 0.0f, 700.0f, 400.0f, 500.0f, 500.0f, 0, 2, 0);
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->atari_info.flag &= ~0x300;
    initYarare(em);
    em->max_hp = em->hp = 1000;
    if (em->field_0x11d != 1) {
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x20);
    } else {
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x20);
    }
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus((EM_STATUS)1);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~0x10;
    wk->flag = 0;
    wk->rot_type = 0;
    wk->status = 0;
    wk->rot_x = fRand1_1() * PI;
    wk->rot_y = fRand1_1() * PI;
    wk->rot_z = fRand1_1() * PI;
    wk->speed_x = fRand0_1() * RAD(1.0f) + RAD(3.0f);
    wk->speed_y = fRand0_1() * RAD(2.0f) + RAD(5.0f);
    wk->speed_z = fRand0_1() * RAD(1.0f) + RAD(3.0f);
    if (Rnd() & 1) {
        wk->speed_x = -wk->speed_x;
    }
    if (Rnd() & 1) {
        wk->speed_y = -wk->speed_y;
    }
    if (Rnd() & 1) {
        wk->speed_z = -wk->speed_z;
    }
    wk->max_x = RAD(10.0f);
    wk->max_y = RAD(30.0f);
    wk->max_z = RAD(10.0f);
    if (em->field_0x11d == 1) {
        wk->no = no;
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg && *flg & 1) {
            em->hp = 0;
        }
    }
    if (em->hp <= 0) {
        em->setRno(1, 4, 0, 0);
    } else if (em->field_0x11d != 1) {
        em->setRno(1, 0, 0, 0);
    } else {
        em->setRno(1, 1, 0, 0);
    }
    return em;
}

static void checkDamage(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;
    Vec hit;
    Vec ang;

    if (em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, &hit)) {
        case 1:
        case 4:
        case 5:
        case 7:
            switch (em->field_0x11d) {
            case 0:
            default:
                em->hp = 0;
                em->setRno(1, 3, 0, 0);
                break;
            case 1:
                em->hp = 0;
                em->setRno(1, 4, 0, 0);
                EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff, 0, 0, 0, em, NULL);
                break;
            }
            return;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == 0x14 || em->dmg_info.kind == 0x16 || em->dmg_info.kind == 0x17
        || em->dmg_info.kind == 0x2A || em->dmg_info.kind == 0xE || em->dmg_info.kind == 0x19
        || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
        return;
    }
    wk->status = 3;
    switch (em->field_0x11d) {
    case 0:
    default:
        em->hp = 0;
        if (!EmGetDmPos(em, &hit, &ang)) {
            ang.x = 0.0f;
            ang.y = 0.0f;
            ang.z = 0.0f;
        }
        EstSet(NULL, 0xFFFFFFFF, &em->getPartsPtr(0)->world, &ang, 0u, 0x57, 0, 0, NULL, NULL);
        em->setRno(1, 3, 0, 0);
        break;
    case 1:
        em->hp = 0;
        em->setRno(1, 4, 0, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff, 0, 0, 0, em, NULL);
        break;
    }
    if (em->field_0x11d == 1) {
        SndCall(6, 0x2E, &em->pos, 0, 0, em);
    }
    pG->pl_pos.x = em->field_0x10[3][0];
    pG->pl_pos.y = em->field_0x10[3][1];
    pG->pl_pos.z = em->field_0x10[3][2];
}

void cEmItem::move()
{
    checkDamage(this);
    be_flag &= ~0x4000;
    item_r0_tbl[r_no[0]](this);
}

static void r0_init(cEmItem* em)
{
    if (em->field_0x11d != 1) {
        em->setRno(1, 0, 0, 0);
    } else {
        em->setRno(1, 1, 0, 0);
    }
}

static void r0_move(cEmItem* em)
{
    item_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmItem* em)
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

static void r1_hang(cEmItem* em)
{
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
    rotate(em);
}

static void r1_parent(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;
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
    rotate(em);
}

static void r1_fall(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;
    float floor;

    switch (em->r_no[2]) {
    case 0:
        em->pos.x = em->field_0x10[3][0];
        em->pos.y = em->field_0x10[3][1];
        em->pos.z = em->field_0x10[3][2];
        Matrix2AxisAngle(em->field_0x10, em->ang);
        wk->speed.x = 0.0f;
        wk->speed.y = -10.0f;
        wk->speed.z = 0.0f;
        em->r_no[2]++;
    case 1:
        wk->speed.y -= 10.0f;
        floor = EatMgr.getFloor(&em->pos, NULL, 0.0f, 100000.0f, 0);
        PSVECAdd(&em->pos, &wk->speed, &em->pos);
        if (em->pos.y < floor) {
            em->pos.y = floor;
            wk->status = 1;
            em->r_no[2]++;
        }
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        em->partsMatCalc();
        em->partsWorldCalc();
        break;
    case 2:
        em->be_flag |= 0x4000;
        break;
    }
}

static void r1_broken(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;
    u16* flg;

    switch (em->r_no[2]) {
    case 0:
        wk->status = 2;
        em->hp = 0;
        em->be_flag &= ~2;
        flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        em->r_no[2]++;
    case 1:
        em->be_flag |= 0x4000;
        break;
    }
}

static void initYarare(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;

    switch (em->field_0x11d) {
    case 0:
    default:
        YarareInitCube(em, 0.0f, -(wk->h * 0.5f), 0.0f, wk->w * 0.5f + 50.0f, wk->h, wk->d * 0.5f + 50.0f, 0, 1);
        break;
    case 1:
        YarareInitCube(em, 0.0f, -1000.0f, 0.0f, wk->w * 0.5f + 50.0f, wk->h, wk->d * 0.5f + 50.0f, 1, 1);
        break;
    }
}

void cEmItem::setEff(u8 no)
{
    wk.eff = no;
}

int cEmItem::ckStatus()
{
    return wk.status;
}

void cEmItem::setParent(cEm* parent, u32 parts, u32 scale)
{
    EM_ITEM_WORK* p = &wk;

    p->parent = parent;
    p->parent_parts = parts;
    p->parent_scale = scale;
    setRno(1, 2, 0, 0);
    atari_info.flag &= ~0x200;
}

void cEmItem::setRotType(u8 type)
{
    wk.rot_type = type;
}

/* Turns the first part: 1 = it swings, 2 = it keeps its own direction. */
static void rotate(cEmItem* em)
{
    EM_ITEM_WORK* wk = &em->wk;
    cParts* parts;
    Mtx mat;

    switch (wk->rot_type) {
    case 1:
        parts = em->getPartsPtr(0);
        PSMTXRotRad(mat, 'x', SINF(wk->rot_x) * wk->max_x);
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x10);
        TransMatrix(parts->field_0x10, parts->world);
        PSMTXRotRad(mat, 'z', SINF(wk->rot_z) * wk->max_z);
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x10);
        TransMatrix(parts->field_0x10, parts->world);
        PSMTXRotRad(mat, 'y', SINF(wk->rot_y) * wk->max_y);
        PSMTXConcat(parts->field_0x10, mat, parts->field_0x10);
        TransMatrix(parts->field_0x10, parts->world);
        wk->rot_x += wk->speed_x;
        wk->rot_x = LIMIT_ANGLE(wk->rot_x);
        wk->rot_y += wk->speed_y;
        wk->rot_y = LIMIT_ANGLE(wk->rot_y);
        wk->rot_z += wk->speed_z;
        wk->rot_z = LIMIT_ANGLE(wk->rot_z);
        break;
    case 2:
        parts = em->getPartsPtr(0);
        RotMatrix(parts->field_0x10, em->ang);
        TransMatrix(parts->field_0x10, parts->world);
        break;
    }
}
