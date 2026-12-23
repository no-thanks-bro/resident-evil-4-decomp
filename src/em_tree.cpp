#include "new.h"
#include "em_tree.h"
#include "at_check.h"
#include "atari.h"
#include "em_atck.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

/* The tree falls as three points that keep their distances. */
struct EM_TREE_POINT {
    Vec pos;                         /* 0x00 */
    Vec old_pos;                     /* 0x10 */
    Vec speed;                       /* 0x20 */
    float length;                    /* 0x30: to the next point */
    u32 hit;                         /* 0x34 */
};

static void checkDamage(cEmTree* em);
static void r0_init(cEmTree* em);
static void r0_move(cEmTree* em);
static void r1_stand(cEmTree* em);
static void r1_ground(cEmTree* em);
static void r1_lost(cEmTree* em);
static void r1_parent(cEmTree* em);
static void r1_fall(cEmTree* em);
static void r1_throw(cEmTree* em);
static void r1_shoot(cEmTree* em);

static void (*tree_r0_tbl[4])(cEmTree*) = { r0_init, r0_move };
static void (*tree_r1_tbl[8])(cEmTree*) = { r1_stand, r1_ground, r1_lost, r1_parent, r1_fall, r1_throw, r1_shoot };

int SetTree(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cEmTree* em = (cEmTree*)EmMgr.createBack(0x59);
    if (em == NULL) {
        return 0;
    }
    EM_TREE_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *(Vec*)pos;
    }
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return 0;
    }
    YarareInit(em, 0.0f, 0.0f, 0.0f, 250.0f, 10000.0f, 1, 1);
    em->atari_info.init(0.0f, 5000.0f, 0.0f, 200.0f, 200.0f, 200.0f, 5000.0f, 0, 2, 0);
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 20000.0f, 20000.0f, 20000.0f }, 0x10);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus((EM_STATUS)1);
    em->setStatus((EM_STATUS)0xB);
    em->be_flag &= ~0x1000000;
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->atari_info.offSca();
    em->be_flag &= ~0x10;
    wk->flag = 0;
    wk->fall_timer = 0;
    wk->parent = NULL;
    wk->field_0x20 = 0;
    wk->atk = NULL;
    wk->caught = 0;
    wk->ground_se_bank = 0xFF;
    wk->ground_se_no = 0xFF;
    wk->ground_se_id = 0;
    wk->se_done = 0;
    wk->hit_se_bank = 0xFF;
    wk->hit_se_no = 0xFF;
    wk->hit_se_id = 0;
    wk->wall_se_bank = 0xFF;
    wk->wall_se_no = 0xFF;
    wk->wall_se_id = 0;
    wk->field_0x78 = 0xFF;
    wk->field_0x79 = 0xFF;
    wk->field_0x7a = 0;
    wk->fly_se_bank = 0xFF;
    wk->fly_se_no = 0xFF;
    wk->fly_se_id = 0;
    wk->fly_se_time = 4;
    wk->fly_snd = 0;
    wk->ground_est_id = 0xFF;
    wk->ground_est_no = 0xFF;
    wk->field_0x86 = 0xFF;
    wk->field_0x87 = 0xFF;
    wk->blood_id = 0xFF;
    wk->blood_no = 0xFF;
    em->motion.data = NULL;
    wk->esp_no = 0x32;
    em->setRno(1, 0, 0, 0);
    r0_move(em);
    return (int)em;
}

void cEmTree::beginEvent(u32) {}

static void checkDamage(cEmTree* em)
{
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == 0x10) {
        em->dmg_info.time = 0x11;
    }
    EmDmBloodSet2(em, 1, 0xC, 0, 0, 0);
}

void cEmTree::move()
{
    EM_TREE_WORK* p = &wk;

    motion.state &= ~0x40000000;
    checkDamage(this);
    tree_r0_tbl[r_no[0]](this);
    if (isAlive()) {
        atari_info.move();
        if (p->parent) {
            field_0x188 = p->parent->field_0x188;
            field_0x18c = p->parent->field_0x18c;
            if (p->parent->be_flag & 2) {
                be_flag |= 2;
            } else {
                be_flag &= ~2;
            }
        }
        if (p->flag & 2) {
            be_flag &= ~2;
        }
    }
}

static void r0_init(cEmTree* em)
{
    em->setRno(1, 0, 0, 0);
}

static void r0_move(cEmTree* em)
{
    tree_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmTree* em)
{
    if (em->motion.data) {
        MotionMove(em, NULL);
    } else {
        RotMatrix(em->field_0x10, em->ang);
        TransMatrix(em->field_0x10, em->pos);
        ScaleMatrix(em->field_0x10, em->sca);
        em->partsMatCalc();
    }
    em->partsWorldCalc();
}

/* It lies on the ground for a time and fades out. */
static void r1_ground(cEmTree* em)
{
    EM_TREE_WORK* wk = &em->wk;
    Vec screen;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 90;
        em->r_no[2]++;
    case 1:
        if (wk->timer == 0) {
            em->field_0x188 -= 0.1f;
            if (em->field_0x188 <= 0.0f) {
                em->field_0x188 = 0.0f;
                em->setRno(1, 2, 0, 0);
                break;
            }
        } else {
            wk->timer--;
        }
        GetScreenPos(em->pos, &screen);
        if (screen.z > 1.0f) {
            em->setRno(1, 2, 0, 0);
        }
        break;
    }
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void r1_lost(cEmTree* em)
{
    EM_TREE_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        em->atari_info.flag &= ~0x200;
        em->be_flag &= ~2;
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            EmMgr.destroy(em);
        }
        break;
    }
}

/* It moves with a part of its parent. */
static void r1_parent(cEmTree* em)
{
    EM_TREE_WORK* wk = &em->wk;
    cEm* parent = wk->parent;
    Mtx mat;

    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    if (parent && parent->parts) {
        PSMTXConcat(parent->getPartsPtr(wk->parent_parts)->field_0x10, em->field_0x10, mat);
        if (!(em->wk.flag & 1)) {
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
    if (wk->fall_timer) {
        wk->fall_timer--;
        if (wk->fall_timer == 0) {
            em->setFall();
        }
    }
}

static void r1_fall(cEmTree* em)
{
    EM_TREE_WORK* wk = &em->wk;
    Vec base[3] = {
        { 0.0f, 7000.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 500.0f, 3500.0f, 0.0f },
    };
    EM_TREE_POINT point[3];
    EM_TREE_POINT* p;
    EM_TREE_POINT* next;
    Vec x;
    Vec y;
    Vec z;
    Vec d;
    u32 i;
    u32 j;
    float length;

    em->hp = 0;
    float ground = EatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + 300.0f;
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.x = wk->speed[i].x;
        p->speed.y = wk->speed[i].y;
        p->speed.z = wk->speed[i].z;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        PSMTXMultVec(em->field_0x10, &base[i], &p->pos);
        p->old_pos = p->pos;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        if (i == 2) {
            next = &point[0];
        } else {
            next = &point[i + 1];
        }
        p->length = GetDistance3(&p->pos, &next->pos);
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.y -= 20.0f;
        PSVECAdd(&p->pos, &p->speed, &p->pos);
        p->hit = 0;
    }
    for (j = 0; j < 30; j++) {
        for (i = 0; i < 3; i++) {
            p = &point[i];
            if (i == 2) {
                next = &point[0];
            } else {
                next = &point[i + 1];
            }
            PSVECSubtract(&next->pos, &p->pos, &d);
            length = PSVECMag(&d);
            float move = (p->length - length) * 0.5f;
            PSVECScale(&d, &d, 1.0f / length * move);
            PSVECAdd(&next->pos, &d, &next->pos);
            PSVECSubtract(&p->pos, &d, &p->pos);
            if (p->pos.y < ground) {
                p->pos.y = ground;
                p->hit = 1;
            }
            if (next->pos.y < ground) {
                next->pos.y = ground;
                next->hit = 1;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        if (i == 2) {
            next = &point[0];
        } else {
            next = &point[i + 1];
        }
        if (p->hit) {
            if (wk->se_done == 0 && p->speed.y < -50.0f) {
                wk->se_done = 1;
                if (wk->ground_se_bank != 0xFF) {
                    SndCall(wk->ground_se_bank, wk->ground_se_no, &em->pos, wk->ground_se_id, 0, em);
                }
                if (wk->ground_est_id != 0xFF && wk->ground_est_no != 0xFF) {
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->ground_est_id, wk->ground_est_no, 0, 0, em, NULL);
                    em->be_flag &= ~2;
                    em->r_no[0] = 1;
                    em->r_no[1] = 2;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
            }
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            p->speed.x *= fRand0_1() * 0.2f + 0.5f;
            p->speed.y *= -(fRand0_1() * 0.2f + 0.5f);
            p->speed.z *= fRand0_1() * 0.2f + 0.5f;
            if (p->speed.y <= 20.0f && p->speed.y > 0.0f) {
                p->speed.y = 0.0f;
            }
        } else {
            PSVECSubtract(&p->pos, &p->old_pos, &p->speed);
        }
        PSVECScale(&p->speed, &p->speed, 0.999f);
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        wk->speed[i].x = p->speed.x;
        wk->speed[i].y = p->speed.y;
        wk->speed[i].z = p->speed.z;
    }

    PSVECSubtract(&point[0].pos, &point[1].pos, &y);
    PSVECSubtract(&point[2].pos, &point[1].pos, &x);
    PSVECCrossProduct(&x, &y, &z);
    PSVECCrossProduct(&y, &z, &x);
    VECNormalize(&x, &x);
    VECNormalize(&y, &y);
    VECNormalize(&z, &z);
    em->field_0x10[0][0] = x.x;
    em->field_0x10[0][1] = x.y;
    em->field_0x10[0][2] = x.z;
    em->field_0x10[1][0] = y.x;
    em->field_0x10[1][1] = y.y;
    em->field_0x10[1][2] = y.z;
    em->field_0x10[2][0] = z.x;
    em->field_0x10[2][1] = z.y;
    em->field_0x10[2][2] = z.z;
    PSVECScale(&base[0], &d, -1.0f);
    TransMatrix(em->field_0x10, point[0].pos);
    PSMTXMultVec(em->field_0x10, &d, &d);
    TransMatrix(em->field_0x10, d);
    em->pos = d;
    length = point[0].speed.x * point[0].speed.x + point[0].speed.y * point[0].speed.y + point[0].speed.z * point[0].speed.z +
             point[1].speed.x * point[1].speed.x + point[1].speed.y * point[1].speed.y + point[1].speed.z * point[1].speed.z +
             point[2].speed.x * point[2].speed.x + point[2].speed.y * point[2].speed.y + point[2].speed.z * point[2].speed.z;
    if (length < 25.0f) {
        em->pos.x = em->field_0x10[3][0];
        em->pos.y = em->field_0x10[3][1];
        em->pos.z = em->field_0x10[3][2];
        Matrix2AxisAngle(em->field_0x10, em->ang);
        em->setRno(1, 1, 0, 0);
    }
    em->partsWorldCalc();
}

/* It turns over and over on its way. */
static void r1_throw(cEmTree* em)
{
    EM_TREE_WORK* wk = &em->wk;
    Vec dir;
    Mtx mat;
    Vec axis;
    Vec front;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->fly_se_time;
            if (wk->fly_se_bank != 0xFF && wk->fly_se_no != 0xFF) {
                wk->fly_snd = SndCall(wk->fly_se_bank, wk->fly_se_no, &em->pos, wk->fly_se_id, 0, em);
            }
        }
        break;
    }
    wk->move.y -= 15.0f;
    PSVECAdd(&em->pos, &wk->move, &em->pos);
    if (EatMgr.hitCheck(em->old_pos, em->pos, NULL, NULL, 0, 0)) {
        em->setFall();
        if (wk->wall_se_bank != 0xFF && wk->wall_se_no != 0xFF) {
            SndCall(wk->wall_se_bank, wk->wall_se_no, &em->pos, wk->wall_se_id, 0, em);
        }
        SndStop(wk->fly_snd, 0);
    } else {
        if (wk->atk && EmAtkHitCk(wk->atk, &em->pos, &em->old_pos, 1)) {
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            if (wk->hit_se_bank != 0xFF && wk->hit_se_no != 0xFF) {
                SndCall(wk->hit_se_bank, wk->hit_se_no, &em->pos, wk->hit_se_id, 0, em);
            }
            SndStop(wk->fly_snd, 0);
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (wk->blood_id != 0xFF && wk->blood_no != 0xFF) {
                EmPlBloodSet2(em, &em->pos, 1, wk->blood_id, wk->blood_no);
            } else {
                EmPlBloodSet2(em, &em->pos, 1, 0xFF, 0xFF);
            }
            em->setFall();
        }
    }
    PSVECSubtract(&em->pos, &em->old_pos, &dir);
    float ang = Vu0Atan2f(dir.x, dir.z);
    PSMTXRotRad(mat, 'y', ang);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 1.0f;
    PSMTXMultVecSR(mat, &front, &front);
    if (front.x == 0.0f) {
        front.y = 0.0f;
    }
    VECNormalize(&front, &front);
    ang = acosf(PSVECDotProduct(&axis, &front));
    if (ang > 0.01f && ang < PI - 0.01f) {
        PSVECCrossProduct(&axis, &front, &axis);
        PSMTXRotAxisRad(mat, &axis, PI / 5);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
}

/* It flies like an arrow and sticks in what it hits. */
static void r1_shoot(cEmTree* em)
{
    EM_TREE_WORK* wk = &em->wk;
    Vec hit;
    Vec cross;
    Vec normal;
    Mtx mat;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        wk->life = 90;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->fly_se_time;
            if (wk->fly_se_bank != 0xFF && wk->fly_se_no != 0xFF) {
                wk->fly_snd = SndCall(wk->fly_se_bank, wk->fly_se_no, &em->pos, wk->fly_se_id, 0, em);
            }
        }
        if (wk->life) {
            wk->life--;
        } else {
            em->setRno(1, 2, 0, 0);
            return;
        }
        break;
    case 2:
        wk->field_0x20 = 0;
        wk->timer = 60;
        em->hp = 0;
        em->r_no[2]++;
    case 3:
        em->partsWorldCalc();
        if (wk->timer) {
            wk->timer--;
        } else {
            em->setFall();
            SndStop(wk->fly_snd, 0);
        }
        return;
    }
    wk->move.y -= 0.0f;
    PSVECAdd(&em->pos, &wk->move, &em->pos);
    if (EatMgr.hitCheck(em->old_pos, em->pos, &hit, NULL, 0, 0)) {
        if (wk->wall_se_bank != 0xFF && wk->wall_se_no != 0xFF) {
            SndCall(wk->wall_se_bank, wk->wall_se_no, &em->pos, wk->wall_se_id, 0, em);
        }
        SndStop(wk->fly_snd, 0);
        em->pos = hit;
        TransMatrix(em->field_0x10, em->pos);
        em->partsWorldCalc();
        em->r_no[2] = 2;
        return;
    }
    if (wk->atk) {
        YARARE_INFO* yarare = EmAtkLineHitCk(&em->old_pos, &em->pos, &cross, &normal, NULL);
        if (yarare) {
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            if (wk->hit_se_bank != 0xFF && wk->hit_se_no != 0xFF) {
                SndCall(wk->hit_se_bank, wk->hit_se_no, &em->pos, wk->hit_se_id, 0, em);
            }
            SndStop(wk->fly_snd, 0);
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (wk->blood_id != 0xFF && wk->blood_no != 0xFF) {
                EmPlBloodSet2(em, &em->pos, 1, wk->blood_id, wk->blood_no);
            } else {
                EmPlBloodSet2(em, &em->pos, 1, 0xFF, 0xFF);
            }
            EmAtkSetDamagePL(yarare, wk->atk, &em->old_pos, &em->pos);
            if (!(yarare->field_0x2c & 0x4000)) {
                em->setFall();
                return;
            } else {
                int no = yarare->field_0x2e ? yarare->field_0x2e - 1 : 0;
                PSMTXInverse(pPL->getPartsPtr(no)->field_0x10, mat);
                PSMTXMultVec(mat, &yarare->field_0x10, &em->pos);
                float len = SQRTF(em->pos.x * em->pos.x + em->pos.z * em->pos.z);
                em->ang.x = -Vu0Atan2f(-em->pos.y, len);
                em->ang.y = Vu0Atan2f(-em->pos.x, -em->pos.z);
                em->ang.z = 0.0f;
                if (pG->pl_life <= 0) {
                    wk->fall_timer = 0;
                } else {
                    wk->fall_timer = 30;
                }
                em->setParent((cEm*)pPL, no, 0);
                r1_parent(em);
                return;
            }
        }
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
}

void cEmTree::setParent(cEm* em, u32 parts_no, u32 scale)
{
    EM_TREE_WORK* p = &wk;

    p->parent = em;
    p->parent_parts = parts_no;
    if (scale) {
        p->flag |= 1;
    } else {
        p->flag &= ~1;
    }
    setRno(1, 3, 0, 0);
    atari_info.flag &= ~0x200;
}

void cEmTree::clearParent()
{
    wk.parent = NULL;
    setRno(1, 0, 0, 0);
}

void cEmTree::setFall()
{
    EM_TREE_WORK* p = &wk;

    motion.data = NULL;
    for (u32 i = 0; i < 3; i++) {
        p->speed[i].x = fRand1_1() * 10.0f;
        p->speed[i].y = fRand1_1() * 10.0f + 50.0f;
        p->speed[i].z = fRand1_1() * 10.0f;
    }
    p->parent = NULL;
    p->field_0x20 = 0;
    hp = 0;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    Matrix2AxisAngle(field_0x10, ang);
    cParts* parts = getPartsPtr(0);
    parts->ang.x = 0.0f;
    parts->ang.y = 0.0f;
    parts->ang.z = 0.0f;
    RotMatrix(parts->field_0x50, parts->ang);
    TransMatrix(parts->field_0x50, parts->pos);
    setRno(1, 4, 0, 0);
}

int cEmTree::ckCatch()
{
    return wk.caught ? 0 : 1;
}

void cEmTree::setCatch()
{
    wk.caught = 1;
}

void cEmTree::setLost()
{
    be_flag &= ~2;
    hp = 0;
    atari_info.flag &= ~0x200;
    setRno(1, 2, 0, 0);
}
