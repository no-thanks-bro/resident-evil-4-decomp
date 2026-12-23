#include "new.h"
#include "em_shield.h"
#include "at_check.h"
#include "atari.h"
#include "em_atck.h"
#include "est.h"
#include "math.h"
#include "motion.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

/* While it falls the shield is three points that keep their distances from each other. */
struct EM_SHIELD_POINT {
    Vec pos;                         /* 0x00 */
    Vec old_pos;                     /* 0x10 */
    Vec speed;                       /* 0x20 */
    float length;                    /* 0x30: to the next point */
    u32 hit;                         /* 0x34 */
};

static void checkDamage(cEmShield* em);
static void r0_init(cEmShield* em);
static void r0_move(cEmShield* em);
static void r1_stand(cEmShield* em);
static void r1_ground(cEmShield* em);
static void r1_lost(cEmShield* em);
static void r1_parent(cEmShield* em);
static void r1_fall(cEmShield* em);

/* r_no[0]: what it does */
enum { R0_INIT, R0_MOVE };

static void (*shield_r0_tbl[4])(cEmShield*) = { r0_init, r0_move };
/* r_no[1]: what it does */
enum { R1_STAND, R1_GROUND, R1_LOST, R1_PARENT, R1_FALL };

static void (*shield_r1_tbl[6])(cEmShield*) = { r1_stand, r1_ground, r1_lost, r1_parent, r1_fall };

cEmShield* SetShield(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cEmShield* em = (cEmShield*)EmMgr.createBack(EM_ID_SHIELD);
    if (em == NULL) {
        return NULL;
    }
    EM_SHIELD_WORK* wk = &em->wk;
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
    YarareInitCube(em, 0.0f, -50.0f, -100.0f, 200.0f, 100.0f, 300.0f, 0, 0);
    YarareAddCube(em, &wk->yarare[0], 0.0f, 0.0f, -70.0f, 100.0f, 90.0f, 300.0f, 2, 1);
    YarareAddCube(em, &wk->yarare[1], 0.0f, 0.0f, 100.0f, 150.0f, 90.0f, 300.0f, 3, 1);
    YarareAddCube(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 100.0f, 90.0f, 300.0f, 4, 1);
    YarareAddCube(em, &wk->yarare[3], 0.0f, 0.0f, 0.0f, 100.0f, 90.0f, 300.0f, 5, 1);
    YarareAddCube(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 150.0f, 90.0f, 200.0f, 6, 1);
    YarareAddCube(em, &wk->yarare[5], 0.0f, 0.0f, -75.0f, 100.0f, 90.0f, 300.0f, 7, 1);
    YarareAddCube(em, &wk->yarare[6], 0.0f, 0.0f, 0.0f, 150.0f, 90.0f, 250.0f, 8, 1);
    YarareAddCube(em, &wk->yarare[7], 0.0f, 0.0f, 0.0f, 150.0f, 90.0f, 250.0f, 9, 1);
    YarareAddCube(em, &wk->yarare[8], -50.0f, 0.0f, 0.0f, 150.0f, 90.0f, 250.0f, 10, 1);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 150.0f, 150.0f, 150.0f, 300.0f, 1, 0x2000, 10);
    em->max_hp = em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    em->be_flag &= ~0x1000000;
    em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    em->atari_info.off();
    em->be_flag &= ~BE_FOOT_SHADOW;
    wk->flag = 0;
    wk->fall_timer = 0;
    wk->in_water = 0;
    wk->at_no = -1;
    wk->break_num = 0;
    wk->parent = NULL;
    wk->old_parent = NULL;
    wk->field_0xc0 = 0;
    wk->life = (u8)(Rnd() % 3) + 2;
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
    wk->damage_se_bank = 0xFF;
    wk->damage_se_no = 0xFF;
    wk->damage_se_id = 0;
    wk->fly_se_bank = 0xFF;
    wk->fly_se_no = 0xFF;
    wk->fly_se_id = 0;
    wk->fly_se_time = 4;
    wk->fly_snd = 0;
    wk->gravity = 20.0f;
    wk->ground_est_id = 0xFF;
    wk->ground_est_no = 0xFF;
    wk->damage_est_id = 0xFF;
    wk->damage_est_no = 0xFF;
    wk->hit_est_id = 0xFF;
    wk->hit_est_no = 0xFF;
    wk->water_est_id = 0xFF;
    wk->water_est_no = 0xFF;
    wk->est_id = 0xFF;
    wk->est_no = 0xFF;
    wk->est_parts = 0xFF;
    wk->est_time = 0;
    wk->est_timer = 0;
    wk->est_pos.x = 0.0f;
    wk->est_pos.y = 0.0f;
    wk->est_pos.z = 0.0f;
    wk->esp_no = 0x32;
    em->setRno(1, R1_STAND, 0, 0);
    r0_move(em);
    return em;
}

void cEmShield::beginEvent(u32)
{
    if (wk.parent == NULL) {
        EmMgr.destroy(this);
    }
}

static void checkDamage(cEmShield* em)
{
    EM_SHIELD_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    em->dmg_info.time = 1;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    cParts* parts = em->getPartsPtr(0);
    if (wk->parent) {
        SndCall(8, 0xAC, &parts->world, wk->parent->id, 0, em);
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
    default:
        if (yarare->parts_no != 0 && --wk->life <= 0) {
            wk->break_num++;
            wk->life = (u8)(Rnd() % 3) + 2;
            if (wk->break_num < 4) {
                parts = em->getPartsPtr(yarare->parts_no - 1);
                pos = parts->world;
                Matrix2AxisAngle(parts->mat, ang);
                if (yarare->parts_no == 5) {
                    EstSet(NULL, -1, &pos, &ang, 0x10, 0x63, 0, 0, NULL, NULL);
                } else {
                    EstSet(NULL, -1, &pos, &ang, 0x10, 0x61, 0, 0, NULL, NULL);
                }
                if (wk->parent) {
                    SndCall(8, 0xAD, &parts->world, wk->parent->id, 0, em);
                }
                parts->sca.x = 0.0f;
                parts->sca.y = 0.0f;
                parts->sca.z = 0.0f;
                yarare->flag &= ~1;
            } else {
                parts = em->getPartsPtr(0);
                pos = parts->world;
                Matrix2AxisAngle(parts->mat, ang);
                EstSet(NULL, -1, &pos, &ang, 0x10, 0x62, 0, 0, NULL, NULL);
                if (wk->parent) {
                    SndCall(8, 0xAE, &parts->world, wk->parent->id, 0, em);
                }
                em->hp = 0;
                em->r_no[0] = R0_MOVE;
                em->r_no[1] = R1_LOST;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else {
            EmDmBloodSet2(em, 0x10, 0x60, 0, 0, 0);
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MAGNUM:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_GOVERNMENT:
        if (yarare->parts_no != 0) {
            wk->break_num++;
            wk->life = (u8)(Rnd() % 3) + 2;
            if (wk->break_num >= 4) {
                parts = em->getPartsPtr(0);
                pos = parts->world;
                Matrix2AxisAngle(parts->mat, ang);
                EstSet(NULL, -1, &pos, &ang, 0x10, 0x62, 0, 0, NULL, NULL);
                if (wk->parent) {
                    SndCall(8, 0xAE, &parts->world, wk->parent->id, 0, em);
                }
                em->hp = 0;
                em->r_no[0] = R0_MOVE;
                em->r_no[1] = R1_LOST;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                cParts* parts = em->getPartsPtr(yarare->parts_no - 1);
                pos = parts->world;
                Matrix2AxisAngle(parts->mat, ang);
                if (yarare->parts_no == 5) {
                    EstSet(NULL, -1, &pos, &ang, 0x10, 0x63, 0, 0, NULL, NULL);
                } else {
                    EstSet(NULL, -1, &pos, &ang, 0x10, 0x61, 0, 0, NULL, NULL);
                }
                if (wk->parent) {
                    SndCall(8, 0xAD, &parts->world, wk->parent->id, 0, em);
                }
                parts->sca.x = 0.0f;
                parts->sca.y = 0.0f;
                parts->sca.z = 0.0f;
                yarare->flag &= ~1;
            }
        } else {
            EmDmBloodSet2(em, 0x10, 0x60, 0, 0, 0);
        }
        break;
    case WEP_LAUNCHER:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_SPEAR:
    case WEP_KLAUSER_BOW:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_BLADE:
        parts = em->getPartsPtr(0);
        pos = parts->world;
        Matrix2AxisAngle(parts->mat, ang);
        EstSet(NULL, -1, &pos, &ang, 0x10, 0x62, 0, 0, NULL, NULL);
        em->hp = 0;
        em->r_no[0] = R0_MOVE;
        em->r_no[1] = R1_LOST;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        if (wk->parent) {
            SndCall(8, 0xAE, &parts->world, wk->parent->id, 0, em);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (yarare->dist2 > 64000000.0f) {
            break;
        }
        if (wk->break_num >= 4 || yarare->dist2 < 12250000.0f) {
            parts = em->getPartsPtr(0);
            pos = parts->world;
            Matrix2AxisAngle(parts->mat, ang);
            EstSet(NULL, -1, &pos, &ang, 0x10, 0x62, 0, 0, NULL, NULL);
            em->hp = 0;
            em->r_no[0] = R0_MOVE;
            em->r_no[1] = R1_LOST;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            if (wk->parent) {
                SndCall(8, 0xAE, &parts->world, wk->parent->id, 0, em);
            }
        } else if (yarare->parts_no != 0) {
            cParts* parts = em->getPartsPtr(yarare->parts_no - 1);
            pos = parts->world;
            Matrix2AxisAngle(parts->mat, ang);
            if (yarare->parts_no == 5) {
                EstSet(NULL, -1, &pos, &ang, 0x10, 0x63, 0, 0, NULL, NULL);
            } else {
                EstSet(NULL, -1, &pos, &ang, 0x10, 0x61, 0, 0, NULL, NULL);
            }
            wk->life -= 3;
            if (wk->life <= 0) {
                wk->break_num++;
                parts->sca.x = 0.0f;
                parts->sca.y = 0.0f;
                parts->sca.z = 0.0f;
                yarare->flag &= ~1;
                wk->life = (u8)(Rnd() % 3) + 2;
                if (wk->parent) {
                    SndCall(8, 0xAD, &em->getPartsPtr(0)->world, wk->parent->id, 0, em);
                }
            }
        }
        break;
    }
}

void cEmShield::move()
{
    cEmShield* em = this;
    EM_SHIELD_WORK* w = &wk;

    checkDamage(this);
    shield_r0_tbl[r_no[0]](this);
    if (!isAlive()) {
        return;
    }
    if (w->parent) {
        alpha = w->parent->alpha;
        alpha2 = w->parent->alpha2;
        if (w->parent->be_flag & BE_TRANS) {
            em->be_flag |= BE_TRANS;
        } else {
            em->be_flag &= ~BE_TRANS;
        }
    }
    if (w->flag & 2) {
        em->be_flag &= ~BE_TRANS;
    }
    if ((em->be_flag & BE_TRANS) && w->est_id != 0xFF && w->est_no != 0xFF && w->est_timer != 0) {
        w->est_timer--;
        if (w->est_timer == 0) {
            Vec est_pos;
            PSMTXMultVec(em->getPartsPtr(w->est_parts)->mat, &w->est_pos, &est_pos);
            EstSet(NULL, -1, &est_pos, NULL, w->est_id, w->est_no, 0, 0, NULL, NULL);
            w->est_timer = w->est_time;
        }
    }
    if (w->parent && w->parent->hp <= 0) {
        hp = 0;
    }
    if (w->parent && !w->parent->isAlive()) {
        EmMgr.destroy(this);
    }
}

static void r0_init(cEmShield* em)
{
    em->setRno(1, R1_STAND, 0, 0);
}

static void r0_move(cEmShield* em)
{
    shield_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmShield* em)
{
    if (em->motion.data) {
        MotionMove(em, NULL);
    } else {
        RotMatrix(em->mat, em->ang);
        TransMatrix(em->mat, em->pos);
        ScaleMatrix(em->mat, em->sca);
        em->partsMatCalc();
    }
    em->partsWorldCalc();
}

/* It lies on the ground for a time and fades out. */
static void r1_ground(cEmShield* em)
{
    EM_SHIELD_WORK* wk = &em->wk;
    Vec screen;

    switch (em->r_no[2]) {
    case 0:
        em->setStatus(EM_STATUS_1);
        wk->timer = 90;
        em->r_no[2]++;
    case 1:
        if (wk->timer == 0) {
            em->alpha -= 0.1f;
            if (em->alpha <= 0.0f) {
                em->alpha = 0.0f;
                em->r_no[0] = R0_MOVE;
                em->r_no[1] = R1_LOST;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        } else {
            wk->timer--;
        }
        GetScreenPos(em->pos, &screen);
        if (screen.z > 1.0f) {
            em->r_no[0] = R0_MOVE;
            em->r_no[1] = R1_LOST;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void r1_lost(cEmShield* em)
{
    EM_SHIELD_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->be_flag &= ~BE_TRANS;
        em->be_flag &= ~BE_MOVE;
        em->hp = 0;
        em->setStatus(EM_STATUS_1);
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        em->r_no[2]++;
        EmMgr.destroy(em);
        break;
    }
}

/* It moves with a part of the enemy who holds it. */
static void r1_parent(cEmShield* em)
{
    EM_SHIELD_WORK* wk = &em->wk;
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
    if (wk->fall_timer) {
        wk->fall_timer--;
        if (wk->fall_timer == 0) {
            em->setFall(NULL, 20.0f);
        }
    }
}

/* Moves the three points, and lays the shield through them. */
static void r1_fall(cEmShield* em)
{
    EM_SHIELD_WORK* wk = &em->wk;
    Vec base[3] = {
        { -200.0f, 30.0f, 500.0f },
        { -200.0f, 30.0f, -800.0f },
        { 500.0f, 30.0f, 0.0f },
    };
    EM_SHIELD_POINT point[3];
    EM_SHIELD_POINT* p;
    EM_SHIELD_POINT* next;
    Vec x;
    Vec y;
    Vec z;
    Vec d;
    u32 i;
    u32 j;
    float length;

    em->hp = 0;
    em->setStatus(EM_STATUS_1);
    float ground = EatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + 80.0f;
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.x = wk->speed[i].x;
        p->speed.y = wk->speed[i].y;
        p->speed.z = wk->speed[i].z;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        PSMTXMultVec(em->mat, &base[i], &p->pos);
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
        p->speed.y -= wk->gravity;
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
                if (wk->in_water == 0 && wk->old_parent) {
                    SndCall(8, 0xAF, &em->getPartsPtr(0)->world, wk->old_parent->id, 0, em);
                }
                if (wk->ground_est_id != 0xFF && wk->ground_est_no != 0xFF) {
                    EstSet(em, -1, NULL, NULL, wk->ground_est_id, wk->ground_est_no, 0, 0, em, NULL);
                }
            }
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            p->speed.x *= fRand0_1() * 0.2f + 0.5f;
            p->speed.y *= -(fRand0_1() * 0.2f + 0.5f);
            p->speed.z *= fRand0_1() * 0.2f + 0.5f;
            if (p->speed.y <= wk->gravity && p->speed.y > 0.0f) {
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

    PSVECSubtract(&point[0].pos, &point[1].pos, &z);
    PSVECSubtract(&point[2].pos, &point[1].pos, &x);
    PSVECCrossProduct(&z, &x, &y);
    PSVECCrossProduct(&y, &z, &x);
    VECNormalize(&x, &x);
    VECNormalize(&y, &y);
    VECNormalize(&z, &z);
    em->mat[0][0] = x.x;
    em->mat[0][1] = x.y;
    em->mat[0][2] = x.z;
    em->mat[1][0] = y.x;
    em->mat[1][1] = y.y;
    em->mat[1][2] = y.z;
    em->mat[2][0] = z.x;
    em->mat[2][1] = z.y;
    em->mat[2][2] = z.z;
    PSVECScale(&base[0], &d, -1.0f);
    TransMatrix(em->mat, point[0].pos);
    PSMTXMultVec(em->mat, &d, &d);
    TransMatrix(em->mat, d);
    em->pos = d;
    length = point[0].speed.x * point[0].speed.x + point[0].speed.y * point[0].speed.y + point[0].speed.z * point[0].speed.z +
             point[1].speed.x * point[1].speed.x + point[1].speed.y * point[1].speed.y + point[1].speed.z * point[1].speed.z +
             point[2].speed.x * point[2].speed.x + point[2].speed.y * point[2].speed.y + point[2].speed.z * point[2].speed.z;
    if (length < 25.0f) {
        em->pos.x = em->mat[3][0];
        em->pos.y = em->mat[3][1];
        em->pos.z = em->mat[3][2];
        Matrix2AxisAngle(em->mat, em->ang);
        em->setRno(1, R1_GROUND, 0, 0);
    }
    em->partsWorldCalc();
    if (wk->in_water == 0) {
        cParts* parts = em->getPartsPtr(0);
        if (CheckInWater(em, 0)) {
            if (wk->water_est_id != 0xFF && wk->water_est_no != 0xFF) {
                EstSet(NULL, -1, &em->pos, NULL, wk->water_est_id, wk->water_est_no, 0, 0, NULL, NULL);
            }
            SndCall(6, 0x17, &parts->world, 0, 0, em);
            wk->in_water = 1;
        }
    }
}

void cEmShield::setParent(cEm* parent, u32 parts_no, u32 scale)
{
    EM_SHIELD_WORK* w = &wk;

    w->parent = parent;
    w->parent_parts = parts_no;
    if (scale) {
        w->flag |= 1;
    } else {
        w->flag &= ~1;
    }
    r_no[0] = R0_MOVE;
    r_no[1] = R1_PARENT;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmShield::setFall(tagVec* speed, float gravity)
{
    EM_SHIELD_WORK* w = &wk;
    Mtx mat;
    Vec v;

    motion.data = NULL;
    for (u32 i = 0; i < 3; i++) {
        if (speed) {
            switch (i) {
            case 0:
            default:
                w->speed[i].x = speed->x;
                w->speed[i].y = speed->y;
                w->speed[i].z = speed->z;
                break;
            case 1:
                PSMTXRotRad(mat, 'y', GetDirY(speed) + PI / 2);
                PSMTXMultVec(mat, speed, &v);
                w->speed[i].x = v.x;
                w->speed[i].y = v.y;
                w->speed[i].z = v.z;
                break;
            case 2:
                PSMTXRotRad(mat, 'y', GetDirY(speed) - PI / 2);
                PSMTXMultVec(mat, speed, &v);
                w->speed[i].x = v.x;
                w->speed[i].y = v.y;
                w->speed[i].z = v.z;
                break;
            }
        } else {
            w->speed[i].x = fRand1_1() * 20.0f;
            w->speed[i].y = fRand1_1() * 20.0f;
            w->speed[i].z = fRand1_1() * 20.0f;
        }
    }
    w->old_parent = w->parent;
    w->parent = NULL;
    hp = 0;
    w->gravity = gravity;
    pos.x = this->mat[3][0];
    pos.y = this->mat[3][1];
    pos.z = this->mat[3][2];
    Matrix2AxisAngle(this->mat, ang);
    r_no[0] = R0_MOVE;
    r_no[1] = R1_FALL;
    r_no[2] = 0;
    r_no[3] = 0;
}
