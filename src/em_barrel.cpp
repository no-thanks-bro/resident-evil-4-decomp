#include "new.h"
#include "em_barrel.h"
#include "EtcModel.h"
#include "at_check.h"
#include "atari.h"
#include "dmg.h"
#include "em_atck.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "pad.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

static void checkDamage(cEmBarrel* em);
static void checkDamageR227(cEmBarrel* em);
static void breakBarrel(cEmBarrel* em, int type);
static void r0_init(cEmBarrel* em);
static void r0_move(cEmBarrel* em);
static void r1_stand(cEmBarrel* em);
static void r1_broken(cEmBarrel* em);
static void r1_roll(cEmBarrel* em);
static int getFirstPoint(cEmBarrel* em);
static int moveToPoint(cEmBarrel* em);
static void explode(cEmBarrel* em);
static void explodeR227(cEmBarrel* em);
static void setAt(cEmBarrel* em);
static int hitPlayer(cEmBarrel* em);
static void hitGanado(cEmBarrel* em);

static void (*barrel_r0_tbl[4])(cEmBarrel*) = { r0_init, r0_move };
static void (*barrel_r1_tbl[3])(cEmBarrel*) = { r1_stand, r1_broken, r1_roll };

cEmBarrel* SetBarrel(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type, u8 no)
{
    cEmBarrel* em = (cEmBarrel*)EmMgr.create(0x58);
    if (em == NULL) {
        return NULL;
    }
    EM_BARREL_WORK* wk = &em->wk;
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
    switch (em->field_0x11d) {
    case 0:
        EtcSetAddAmb(em, (ETC_AMB_KIND)0xA);
        break;
    case 1:
    default:
        EtcSetAddAmb(em, (ETC_AMB_KIND)1);
        break;
    case 2:
        EtcSetAddAmb(em, (ETC_AMB_KIND)1);
        break;
    }
    wk->eff = 0xFF;
    em->atari_info.init(0.0f, 750.0f, 0.0f, 300.0f, 300.0f, 300.0f, 750.0f, 1, 0x2000, 10);
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->atari_info.offSca();
    if (em->field_0x11d != 1) {
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 330.0f, 1250.0f, 330.0f, 0, 1);
    } else {
        YarareInit(em, 0.0f, 0.0f, 0.0f, 700.0f, 1250.0f, 1, 3);
    }
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 0x10);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus((EM_STATUS)1);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~0x10;
    wk->flag = 0;
    wk->no = no;
    wk->snd = 0;
    wk->hit_timer = 0;
    u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
    if (flg && *flg & 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->clearStatus((EM_STATUS)5);
        em->setRno(1, 1, 0, 0);
    } else {
        em->setStatus((EM_STATUS)5);
        em->setRno(1, 0, 0, 0);
    }
    setAt(em);
    return em;
}

/* The barrel that rolls down the way in room 0x227 */
int SetR227Barrel(tagVec* pos, tagVec* ang)
{
    if (pG->room_no != 0x227) {
        return 0;
    }
    cEmBarrel* em = (cEmBarrel*)EmMgr.create(0x58);
    if (em == NULL) {
        return 0;
    }
    EM_BARREL_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *(Vec*)pos;
    }
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    if (!em->modelInit(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33))) {
        EmMgr.destroy(em);
        return 0;
    }
    em->field_0x11d = 1;
    wk->eff = 0xFF;
    wk->esp_no = 0x48;
    em->atari_info.init(0.0f, 750.0f, 0.0f, 300.0f, 300.0f, 300.0f, 750.0f, 1, 0x2000, 10);
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->atari_info.offSca();
    YarareInit(em, -350.0f, 0.0f, 0.0f, 700.0f, 1250.0f, 1, 3);
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 4000.0f, 4000.0f, 4000.0f }, 0x10);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus((EM_STATUS)1);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~0x10;
    wk->flag = 0;
    em->r_no[0] = 1;
    em->r_no[1] = 2;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return (int)em;
}

static void checkDamage(cEmBarrel* em)
{
    Vec pos;

    if (em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, &pos)) {
        case 1:
        case 4:
        case 5:
        case 7:
            breakBarrel(em, 2);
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
    switch (em->dmg_info.kind) {
    case 0xB:
    case 0xC:
    case 0x1B:
    case 0x1D:
    case 0x27:
        em->dmg_info.time = 0;
        break;
    }
    em->hp = 0;
    switch (em->dmg_info.kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0x10:
    case 0x11:
    case 0x14:
    case 0x15:
    case 0x1B:
    case 0x1D:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x2B:
        breakBarrel(em, 0);
        break;
    case 7:
    case 8:
    case 0x21:
        if (em->dmg_info.field_0x10 > 36000000.0f) {
            breakBarrel(em, 0);
        } else {
            breakBarrel(em, 1);
        }
        break;
    case 5:
    case 6:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x12:
    case 0x13:
    case 0x29:
    case 0x2C:
    case 0x2D:
    default:
        breakBarrel(em, 2);
        break;
    }
}

static void checkDamageR227(cEmBarrel* em)
{
    Vec pos;
    int near;
    int damage;

    if (em->hp > 0) {
        switch (DmgMgr.hitCheck(&em->pos, &pos)) {
        case 1:
        case 4:
        case 5:
        case 7:
            breakBarrel(em, 2);
            return;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    near = 0;
    if (em->dmg_info.yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    if (em->dmg_info.kind == 0x14 || em->dmg_info.kind == 0x16 || em->dmg_info.kind == 0x17
        || em->dmg_info.kind == 0x2A || em->dmg_info.kind == 0xE || em->dmg_info.kind == 0x19
        || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
        return;
    }
    em->dmg_info.time = 1;
    switch (em->dmg_info.kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x11:
    case 0x26:
    case 0x2B:
        damage = 500;
        break;
    case 0xB:
    case 0xC:
    case 0x1B:
    case 0x1D:
    case 0x27:
        damage = 400;
        break;
    case 9:
    case 0xA:
    case 0x10:
    case 0x14:
    case 0x15:
    case 0x28:
        damage = 1000;
        break;
    case 7:
    case 8:
    case 0x21:
        damage = near ? 9999 : 500;
        break;
    case 5:
    case 6:
    case 0xD:
    case 0xF:
    case 0x12:
    case 0x13:
    case 0x29:
    case 0x2C:
    case 0x2D:
    default:
        damage = 9999;
        break;
    case 0xE:
        damage = 0;
        break;
    }
    LifeDownSet(em, damage, 0);
    if (em->hp <= 0) {
        switch (em->dmg_info.kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0x10:
        case 0x11:
        case 0x14:
        case 0x15:
        case 0x1B:
        case 0x1D:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x2B:
            breakBarrel(em, 0);
            break;
        case 7:
        case 8:
        case 0x21:
            if (em->dmg_info.field_0x10 > 36000000.0f) {
                breakBarrel(em, 0);
            } else {
                breakBarrel(em, 1);
            }
            break;
        case 5:
        case 6:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x12:
        case 0x13:
        case 0x29:
        case 0x2C:
        case 0x2D:
        default:
            breakBarrel(em, 2);
            break;
        }
    } else {
        EmDmBloodSet2(em, 1, 2, 0, 0, 0);
    }
}

/* type: how it was hit, 1 = from near, 2 = by an explosion */
static void breakBarrel(cEmBarrel* em, int)
{
    EM_BARREL_WORK* wk = &em->wk;

    em->hp = 0;
    em->be_flag &= ~2;
    SndStop(wk->snd, 0);
    if (em->field_0x11d != 1) {
        if (wk->eff != 0xFF) {
            explode(em);
        }
    } else {
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        if (wk->burn) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 5, 0, 0, NULL, NULL);
            explodeR227(em);
            SndCall(6, 3, &em->pos, 0, 0, em);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 1, 6, 0, 0, NULL, NULL);
            SndCall(6, 3, &em->pos, 0, 0, em);
        }
    }
    em->setRno(1, 1, 0, 0);
}

void cEmBarrel::move()
{
    EM_BARREL_WORK* p = &wk;

    if (field_0x11d != 1) {
        checkDamage(this);
    } else {
        checkDamageR227(this);
    }
    be_flag &= ~0x4000;
    barrel_r0_tbl[r_no[0]](this);
    if (isAlive()) {
        atari_info.move();
        setAt(this);
        if (p->hit_timer) {
            p->hit_timer--;
            if (p->hit_timer == 0) {
                PlWepHitCheck2(NULL, &p->hit_pos, &p->hit_pos, 0x13, 3, p->hit_range);
                pG->status_flag[0] |= 0x800000;
            }
        }
    }
}

static void r0_init(cEmBarrel* em)
{
    em->setRno(1, 0, 0, 0);
}

static void r0_move(cEmBarrel* em)
{
    barrel_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmBarrel* em)
{
    EM_BARREL_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        em->partsMatCalc();
        em->partsWorldCalc();
        wk->timer = 30;
        em->r_no[2]++;
    }
    em->be_flag |= 0x4000;
}

static void r1_broken(cEmBarrel* em)
{
    EM_BARREL_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 0 || em->field_0x11d == 2) {
            u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
            if (flg) {
                *flg |= 1;
            }
        }
        em->hp = 0;
        em->be_flag &= ~2;
        em->atari_info.flag &= ~0x200;
        em->clearStatus((EM_STATUS)5);
        wk->timer = 10;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else if (em->field_0x11d == 1) {
            EmMgr.destroy(em);
        }
        break;
    }
}

/* It rolls from point to point, at the end or at the player it bursts. */
static void r1_roll(cEmBarrel* em)
{
    EM_BARREL_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (!getFirstPoint(em)) {
            em->pos.x = em->field_0x10[3][0];
            em->pos.y = em->field_0x10[3][1];
            em->pos.z = em->field_0x10[3][2];
            Matrix2AxisAngle(em->field_0x10, em->ang);
            em->setRno(1, 1, 0, 0);
            return;
        }
        em->atari_info.off();
        wk->burn = 0;
        if (!(Rnd() & 3)) {
            wk->burn = 1;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 1, 4, 0, wk->esp_no, em, NULL);
        }
        wk->snd_timer = 0;
        wk->radius = 700.0f;
        wk->speed.x = 0.0f;
        wk->speed.y = 0.0f;
        wk->speed.z = 0.0f;
        em->r_no[2]++;
    case 1:
        if (moveToPoint(em)) {
            breakBarrel(em, 0);
            return;
        }
        break;
    }
    if (wk->burn) {
        if (wk->snd_timer) {
            wk->snd_timer--;
        } else {
            wk->snd = SndCall(6, 6, &em->pos, 0, 0, em);
            wk->snd_timer = 30;
        }
    }
    wk->speed.y -= 10.0f;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    float floor = EatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + wk->radius;
    if (em->pos.y < floor) {
        em->pos.y = floor;
        wk->speed.y *= -0.3f;
        if (wk->speed.y > 20.0f) {
            Vec pos = em->pos;
            pos.y -= wk->radius;
            EstSet(NULL, 0xFFFFFFFF, &pos, NULL, 1, 3, 0, 0, NULL, NULL);
            SndCall(6, 2, &em->pos, 0, 0, em);
        }
    }
    em->ang.y += Muku2(em->ang.y, GetXZAngle(&em->old_pos, &em->pos), PI / 256);
    em->ang.y = LIMIT_ANGLE(em->ang.y);
    float dist = SQRTF(SQ_DIST(&em->pos, &em->old_pos));
    if (dist > 500.0f) {
        dist = 500.0f;
    }
    float roll = dist * 0.002f * (PI / 10);
    cParts* parts = em->getPartsPtr(0);
    parts->ang.x += roll;
    parts->ang.x = LIMIT_ANGLE(parts->ang.x);
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    em->partsMatCalc();
    em->partsWorldCalc();
    if (hitPlayer(em)) {
        breakBarrel(em, 0);
        return;
    }
    hitGanado(em);
}

static int getFirstPoint(cEmBarrel* em)
{
    EM_BARREL_WORK* wk = &em->wk;
    EMI_POINT* point;
    int no;

    if (pG->emi == NULL) {
        return 0;
    }
    no = -1;
    for (int i = 0; i < pG->emi->num; i++) {
        point = &pG->emi->point[i];
        if (point->type == 6) {
            no = i;
            break;
        }
    }
    if (no == -1) {
        return 0;
    }
    wk->point_no = no;
    point = &pG->emi->point[no];
    wk->point = point;
    return 1;
}

/* Returns 1 when there is no further point. */
static int moveToPoint(cEmBarrel* em)
{
    EM_BARREL_WORK* wk = &em->wk;
    EMI_POINT* point;
    Vec dir;
    float len;

    if (pG->emi == NULL) {
        return 1;
    }
    point = wk->point;
    len = SQ_DIST_XZ(&point->pos, &em->pos);
    if (len < 250000.0f) {
        int no = -1;
        for (int i = wk->point_no + 1; i < pG->emi->num; i++) {
            point = &pG->emi->point[i];
            if (point->type == 6) {
                no = i;
                break;
            }
        }
        if (no == -1) {
            return 1;
        }
        wk->point_no = no;
        point = &pG->emi->point[no];
        wk->point = point;
    }
    PSVECSubtract(&point->pos, &em->pos, &dir);
    dir.y = 0.0f;
    if (dir.x == dir.y && dir.z == dir.y) {
        dir.z = dir.y;
        dir.x = dir.y;
    } else {
        PSVECNormalize(&dir, &dir);
    }
    len = SQRTF(wk->speed.x * wk->speed.x + wk->speed.z * wk->speed.z) + 1.0f;
    if (len < 50.0f) {
        len = 50.0f;
    }
    if (len > 150.0f) {
        len = 150.0f;
    }
    PSVECScale(&dir, &dir, len);
    wk->speed.x = dir.x;
    wk->speed.z = dir.z;
    return 0;
}

void cEmBarrel::setEff(u8 no)
{
    wk.eff = no;
}

/* The picture shakes, the more the nearer it is. */
static inline void setQuake(cEmBarrel* em)
{
    CAMERA* cam = &pG->camera;
    cParts* parts = em->getPartsPtr(1);
    float dist = SQ_DIST(&parts->world, &cam->pos);

    if (dist < 400000000.0f) {
        float power = 10.0f;
        if (dist > 25000000.0f) {
            power = 8.0f;
        }
        if (dist > 100000000.0f) {
            power = 6.0f;
        }
        if (dist > 225000000.0f) {
            power = 4.0f;
        }
        QuakeExec(0, 0, 5, power, 2);
    }
}

static void explode(cEmBarrel* em)
{
    EM_BARREL_WORK* wk = &em->wk;

    em->hp = 0;
    em->be_flag &= ~2;
    switch (em->field_0x11d) {
    case 0:
    default:
        SndCall(6, 0x48, &em->pos, 0, 0, em);
        break;
    case 1:
        SndCall(6, 8, &em->pos, 0, 0, em);
        break;
    case 2:
        if (pG->room_no == 0x404) {
            SndCall(6, 0x53, &em->pos, 0, 0, em);
        } else {
            SndCall(6, 0x56, &em->pos, 0, 0, em);
        }
        break;
    }
    EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff, 0, 0, 0, NULL, NULL);
    Vec pos = em->pos;
    pos.y += 500.0f;
    wk->hit_timer = 2;
    wk->hit_pos = pos;
    wk->hit_range = 6000.0f;
    setQuake(em);
}

static void explodeR227(cEmBarrel* em)
{
    EM_BARREL_WORK* wk = &em->wk;

    em->hp = 0;
    em->be_flag &= ~2;
    switch (em->field_0x11d) {
    case 0:
    default:
        SndCall(6, 0x48, &em->pos, 0, 0, em);
        break;
    case 1:
        SndCall(6, 8, &em->pos, 0, 0, em);
        break;
    case 2:
        SndCall(6, 0x56, &em->pos, 0, 0, em);
        break;
    }
    Vec pos = em->pos;
    pos.y += 500.0f;
    wk->hit_timer = 2;
    wk->hit_pos = pos;
    wk->hit_range = 4000.0f;
    setQuake(em);
}

/* Its sides as a wall for shots. */
static void setAt(cEmBarrel* em)
{
    EM_BARREL_WORK* wk = &em->wk;
    Vec v[4];

    if (em->field_0x11d == 1) {
        return;
    }
    if (wk->eat) {
        wk->eat->flag &= ~4;
    }
    if (em->hp <= 0) {
        return;
    }
    if (wk->eat == NULL) {
        float w = 330.0f;
        v[0].x = -w;
        v[0].y = 0.0f;
        v[0].z = -w;
        v[1].x = w;
        v[1].y = 0.0f;
        v[1].z = -w;
        v[2].x = w;
        v[2].y = 0.0f;
        v[2].z = w;
        v[3].x = -w;
        v[3].y = 0.0f;
        v[3].z = w;
        wk->eat = EatMgr.create(&em->pos, &em->ang, v, 1250.0f, 0x400000, 0);
    } else {
        wk->eat->flag |= 4;
        wk->eat->setCoord(em->pos, em->ang);
    }
}

static int hitPlayer(cEmBarrel* em)
{
    Mtx mat;
    Vec v;

    if (pG->pl_life > 0) {
        if (pPL->dmg_info.isDamage()) {
            return 0;
        }
        PSMTXInverse(em->field_0x10, mat);
        PSMTXMultVec(mat, &pPL->pos, &v);
        if (v.x > 1250.0f || v.x < -1250.0f || v.y > 700.0f || v.y < -2500.0f || v.z > 700.0f || v.z < -700.0f) {
            return 0;
        }
        LifeDownSet(pPL, 600, 0);
        PlSetDamage(8, 0, 0);
        VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
        QuakeExec(0, 0, 5, 22.0f, 2);
        return 1;
    }
    return 0;
}

static void hitGanado(cEmBarrel* em)
{
    Mtx mat;
    Vec v;

    PSMTXInverse(em->field_0x10, mat);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);
        if (other->isAlive() && IsGanado(other->id) && other->hp > 0 && other != em) {
            PSMTXMultVec(mat, &other->pos, &v);
            if (v.x > 1250.0f || v.x < -1250.0f || v.y > 700.0f || v.y < -2500.0f || v.z > 700.0f || v.z < -700.0f) {
                continue;
            }
            other->hp = 0;
            other->dmg_info.pos = em->pos;
            other->r_no[0] = 2;
            other->r_no[1] = 4;
            other->r_no[2] = 0;
            other->r_no[3] = 0;
        }
    }
}
