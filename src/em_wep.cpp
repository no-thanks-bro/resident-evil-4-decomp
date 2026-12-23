#include "new.h"
#include "em_wep.h"
#include "act_btn.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "ctrl12.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "obj01.h"
#include "pad.h"
#include "pen_cloth.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sce_at.h"
#include "sub.h"
#include "vu0math.h"
#include "include_asm.h"

/* The weapon falls as three points that keep their distances. */
struct EM_WEP_POINT {
    Vec pos;                         /* 0x00 */
    Vec old_pos;                     /* 0x10 */
    Vec speed;                       /* 0x20 */
    float length;                    /* 0x30: to the next point */
    u32 hit;                         /* 0x34 */
};

static void checkDamage(cEmWep* em);
static void r0_init(cEmWep* em);
static void r0_move(cEmWep* em);
static void r1_wait(cEmWep* em);
static void r1_vanish(cEmWep* em);
static void r1_lost(cEmWep* em);
static void r1_parent(cEmWep* em);
static void r1_fall(cEmWep* em);
static void r1_throw(cEmWep* em);
static void r1_throwScythe(cEmWep* em);
static void r1_shot(cEmWep* em);
static void r1_shotArrow(cEmWep* em);
static void r1_rocket(cEmWep* em);
static void bombRocket(cEmWep* em);
static void bombArrow(cEmWep* em);
static void r1_bombThrow(cEmWep* em);
static void r1_flashThrow(cEmWep* em);
static void r1_grenadeThrow(cEmWep* em);
static void pushAvoid(cEmWep* em);
static void plAvoidGrenade(cPlayer* pl);
static void plDamageFront(cPlayer* pl);
static void plDamageSide(cPlayer* pl);
static void setAvoidCamera(cEmWep* em);
static void plHeadBreak();

static void (*wep_r0_tbl[4])(cEmWep*) = { r0_init, r0_move };
static void (*wep_r1_tbl[13])(cEmWep*) = {
    r1_wait, r1_vanish, r1_lost, r1_parent, r1_fall, r1_throw, r1_shot,
    r1_shotArrow, r1_rocket, r1_bombThrow, r1_throwScythe, r1_flashThrow, r1_grenadeThrow,
};
static ATK_INFO default_atk = { 200.0f, 8, 400, 0, 10 };

/* What hangs on the weapon */
static u8 cloth_parts_no[10] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
static u8 cloth_parent_no[10] = { 0xFF, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
static u8 cloth_child_no[10] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 0xFF };
static float cloth_limit_ang[10] = { 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f };
CLOTH_AT emWepAt[3] = {
    { 0, 4, 4, 1.0f, 200.0f },
    { 0, 3, 3, 0.5f, 250.0f },
    { 0, 2, 2, 1.0f, 250.0f },
};

cEmWep* SetWeapon(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 type)
{
    cEmWep* em = (cEmWep*)EmMgr.createBack(0x52);
    if (em == NULL) {
        return NULL;
    }
    EM_WEP_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *pos;
    }
    if (ang) {
        em->ang = *ang;
    }
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return NULL;
    }
    em->field_0x11d = type;
    em->atari_info.init(0.0f, 0.0f, 0.0f, 150.0f, 150.0f, 150.0f, 300.0f, 1, 0x2000, 10);
    em->hp = 0;
    em->max_hp = 1000;
    if (em->field_0x11d == 1) {
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 0x20);
    } else {
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 2);
    }
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus((EM_STATUS)0xB);
    em->be_flag &= ~0x1000000;
    em->atari_info.setPriority((cAtariInfo::PRIORITY)3);
    em->atari_info.off();
    em->be_flag &= ~0x10;
    wk->flag = 0;
    wk->drop_timer = 0;
    wk->in_water = 0;
    wk->at_no = -1;
    wk->parent = NULL;
    wk->owner = NULL;
    wk->atk = NULL;
    wk->fall_type = 0;
    wk->se_fall[0] = 0xFF;
    wk->se_fall[1] = 0xFF;
    wk->se_fall[2] = 0;
    wk->se_fall_end = 0;
    wk->se_hit[0] = 0xFF;
    wk->se_hit[1] = 0xFF;
    wk->se_hit[2] = 0;
    wk->se_hit_wall[0] = 0xFF;
    wk->se_hit_wall[1] = 0xFF;
    wk->se_hit_wall[2] = 0;
    wk->se_damage[0] = 0xFF;
    wk->se_damage[1] = 0xFF;
    wk->se_damage[2] = 0;
    wk->se_throw[0] = 0xFF;
    wk->se_throw[1] = 0xFF;
    wk->se_throw[2] = 0;
    wk->se_throw_time = 4;
    wk->se_always_timer = 0;
    wk->se_id = 0;
    wk->gravity = 20.0f;
    wk->eff_fall[0] = 0xFF;
    wk->eff_fall[1] = 0xFF;
    wk->eff_damage[0] = 0xFF;
    wk->eff_damage[1] = 0xFF;
    wk->eff_hit[0] = 0xFF;
    wk->eff_hit[1] = 0xFF;
    wk->eff_water[0] = 0xFF;
    wk->eff_water[1] = 0xFF;
    wk->eff_always[0] = 0xFF;
    wk->eff_always[1] = 0xFF;
    wk->eff_parts = 0xFF;
    wk->eff_time = 0;
    wk->eff_timer = 0;
    wk->eff_pos.x = 0.0f;
    wk->eff_pos.y = 0.0f;
    wk->eff_pos.z = 0.0f;
    wk->avoid_motion = NULL;
    wk->front_motion = NULL;
    wk->side_motion = NULL;
    wk->avoid_seq = NULL;
    wk->esp_no = 50;
    em->setRno(1, 0, 0, 0);
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
    r0_move(em);
    return em;
}

void cEmWep::beginEvent(u32)
{
    if (wk.parent == NULL && field_0x11d == 0) {
        EmMgr.destroy(this);
    }
}

static void checkDamage(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec pos;
    Mtx mat;
    Vec speed;
    Vec ang;
    float dir_y;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == 0x14 || em->dmg_info.kind == 0x16 || em->dmg_info.kind == 0x17
        || em->dmg_info.kind == 0x2A || em->dmg_info.kind == 0xE || em->dmg_info.kind == 0x19
        || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
        return;
    }
    em->setStatus((EM_STATUS)1);
    em->hp = 0;
    switch (em->r_no[1]) {
    default:
        dir_y = GetXZAngle(&em->pos, &em->dmg_info.pos);
        PSMTXRotRad(mat, 'y', dir_y);
        speed.x = fRand1_1() * 200.0f;
        speed.y = fRand0_1() * 50.0f + 50.0f;
        speed.z = fRand0_1() * 100.0f + -250.0f;
        PSMTXMultVecSR(mat, &speed, &speed);
        em->setFall(0, &speed, 20.0f);
        if (wk->se_damage[0] != 0xFF) {
            SndCall(wk->se_damage[0], wk->se_damage[1], &em->pos, wk->se_damage[2], 0, em);
        }
        if (wk->eff_damage[0] != 0xFF && wk->eff_damage[1] != 0xFF) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff_damage[0], wk->eff_damage[1], 0, 0, NULL, NULL);
        }
        STA_ON(STATUS_FLAG_2E);
        GameAddPoint(LVADD_9);
        break;
    case 7:
        STA_ON(STATUS_FLAG_2E);
        GameAddPoint(LVADD_9);
        bombArrow(em);
        break;
    case 8:
        STA_ON(STATUS_FLAG_2E);
        GameAddPoint(LVADD_9);
        bombRocket(em);
        break;
    case 9: {
        STA_ON(STATUS_FLAG_2E);
        GameAddPoint(LVADD_9);
        CAMERA* camera = &pG->camera;
        ang.x = 0.0f;
        ang.y = GetXZAngle(&em->pos, &camera->pos);
        ang.z = 0.0f;
        EstSet(NULL, 0xFFFFFFFF, &em->pos, &ang, 0x10, 0x42, 0, 0, NULL, NULL);
        if (wk->owner) {
            SndCall(8, 0x96, &em->pos, wk->owner->id, 0, em);
        }
        STA_ON(STATUS_FLAG_08);
        pos = em->pos;
        pos.y += 800.0f;
        PlWepHitCheck2(NULL, &pos, &pos, 0x13, 3, 5000.0f);
        STA_ON(STATUS_FLAG_22);
        pG->sound_pos = em->pos;
        pG->sound_kind = 1;
        em->setLost();
        break;
    }
    case 12:
        STA_ON(STATUS_FLAG_2E);
        GameAddPoint(LVADD_9);
        EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, (u32)0, 0xD, 0, 0, NULL, NULL);
        EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, (u32)0, 0x1A, 0, 0, NULL, NULL);
        SndCall(1, 0x14, &em->pos, 0, 0, em);
        STA_ON(STATUS_FLAG_08);
        pos = em->pos;
        pos.y += 800.0f;
        PlWepHitCheck2(NULL, &pos, &pos, 0x13, 3, 5000.0f);
        STA_ON(STATUS_FLAG_22);
        pG->sound_pos = em->pos;
        pG->sound_kind = 1;
        em->setLost();
        break;
    case 0:
    case 2:
        if (wk->eff_damage[0] != 0xFF && wk->eff_damage[1] != 0xFF) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &em->ang, wk->eff_damage[0], wk->eff_damage[1], 0, 0, NULL, NULL);
        }
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        if (wk->se_damage[0] != 0xFF) {
            SndCall(wk->se_damage[0], wk->se_damage[1], &em->pos, wk->se_damage[2], 0, em);
        }
        if (wk->at_no != -1) {
            SceAtDestroy(wk->at_no);
            wk->at_no = -1;
        }
        break;
    }
}

void cEmWep::move()
{
    cEmWep* em = this;
    EM_WEP_WORK* wk = &this->wk;
    Vec v;

    checkDamage(this);
    wep_r0_tbl[r_no[0]](this);
    if (!isAlive()) {
        return;
    }
    moveCloth();
    if (wk->parent) {
        field_0x188 = wk->parent->field_0x188;
        field_0x18c = wk->parent->field_0x18c;
        if (wk->parent->be_flag & 2) {
            em->setTrans(true);
        } else {
            em->setTrans(false);
        }
    }
    if (wk->flag & EM_WEP_FLAG_NO_TRANS) {
        em->setTrans(false);
    }
    if (em->be_flag & 2) {
        if (wk->eff_always[0] != 0xFF && wk->eff_always[1] != 0xFF && wk->eff_timer) {
            wk->eff_timer--;
            if (wk->eff_timer == 0) {
                PSMTXMultVec(em->getPartsPtr(wk->eff_parts)->field_0x10, &wk->eff_pos, &v);
                EstSet(NULL, 0xFFFFFFFF, &v, NULL, wk->eff_always[0], wk->eff_always[1], 0, 0, NULL, NULL);
                wk->eff_timer = wk->eff_time;
            }
        }
        if (wk->se_always_timer) {
            wk->se_always_timer--;
            if (wk->se_always_timer == 0) {
                cParts* parts = getPartsPtr(0);
                wk->se_always_timer = wk->se_always_time;
                SndCall(wk->se_always[0], wk->se_always[1], &parts->world, wk->se_always[2], 0, this);
            }
        }
    }
    if (wk->parent && !wk->parent->isAlive()) {
        EmMgr.destroy(this);
    }
}

static void r0_init(cEmWep* em)
{
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

static void r0_move(cEmWep* em)
{
    wep_r1_tbl[em->r_no[1]](em);
}

static void r1_wait(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 3;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        }
        if (em->motion.data) {
            MotionMove(em, NULL);
        } else {
            if (em->field_0x11d != 1 || wk->timer) {
                RotMatrix(em->field_0x10, em->ang);
                TransMatrix(em->field_0x10, em->pos);
                ScaleMatrix(em->field_0x10, em->sca);
            }
            em->partsMatCalc();
        }
        break;
    }
    em->partsWorldCalc();
    if (em->field_0x11d == 1 && !(em->be_flag & 2)) {
        em->hp = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* It fades, and is gone at once when it is behind the camera. */
static void r1_vanish(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec scr;

    switch (em->r_no[2]) {
    case 0:
        em->setStatus((EM_STATUS)1);
        if (pG->room_no == 0x30F || pG->room_no == 0x334) {
            wk->timer = 1;
        } else {
            wk->timer = 90;
        }
        em->r_no[2]++;
    case 1:
        if (wk->timer == 0) {
            em->field_0x188 -= 0.1f;
            if (em->field_0x188 <= 0.0f) {
                em->field_0x188 = 0.0f;
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        } else {
            wk->timer--;
        }
        GetScreenPos(em->pos, &scr);
        if (scr.z > 1.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void r1_lost(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->be_flag &= ~2;
        em->be_flag &= ~0x20;
        em->hp = 0;
        em->setStatus((EM_STATUS)1);
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        em->r_no[2]++;
        EmMgr.destroy(em);
        break;
    }
}

static void r1_parent(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;

    em->setParentMatCalc(0);
    if (wk->drop_timer) {
        wk->drop_timer--;
        if (wk->drop_timer == 0) {
            em->setFall(0, NULL, 20.0f);
        }
    }
}

static void r1_fall(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec base[4][3] = {
        { { 0.0f, 0.0f, 600.0f }, { 0.0f, 0.0f, -600.0f }, { 300.0f, 0.0f, 0.0f } },
        { { 0.0f, 0.0f, 1500.0f }, { 0.0f, 0.0f, 0.0f }, { 300.0f, 0.0f, 1300.0f } },
        { { -140.0f, 60.0f, 140.0f }, { -140.0f, 60.0f, -140.0f }, { 200.0f, 60.0f, 0.0f } },
        { { -140.0f, 30.0f, 140.0f }, { -140.0f, 30.0f, -140.0f }, { 200.0f, 30.0f, 0.0f } },
    };
    EM_WEP_POINT point[3];
    EM_WEP_POINT* p;
    EM_WEP_POINT* next;
    Vec x;
    Vec y;
    Vec z;
    Vec d;
    u32 i;
    u32 j;
    float length;

    em->hp = 0;
    em->setStatus((EM_STATUS)1);
    float ground = EatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + 50.0f;
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.x = wk->fall_speed[i].x;
        p->speed.y = wk->fall_speed[i].y;
        p->speed.z = wk->fall_speed[i].z;
    }
    for (i = 0; i < 3; i++) {
        p = &point[i];
        PSMTXMultVec(em->field_0x10, &base[wk->fall_type][i], &p->pos);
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
            if (wk->se_fall_end == 0 && p->speed.y < -50.0f) {
                wk->se_fall_end = 1;
                if (wk->se_fall[0] != 0xFF && wk->in_water == 0) {
                    SndCall(wk->se_fall[0], wk->se_fall[1], &em->pos, wk->se_fall[2], 0, em);
                }
                if (wk->eff_fall[0] != 0xFF && wk->eff_fall[1] != 0xFF) {
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, wk->eff_fall[0], wk->eff_fall[1], 0, 0, em, NULL);
                }
            }
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            switch (wk->fall_type) {
            default:
                p->speed.x *= fRand0_1() * 0.2f + 0.5f;
                p->speed.y *= -(fRand0_1() * 0.2f + 0.5f);
                p->speed.z *= fRand0_1() * 0.2f + 0.5f;
                break;
            case 2:
            case 3:
                p->speed.x *= fRand0_1() * 0.2f + 0.4f;
                p->speed.y *= -(fRand0_1() * 0.1f + 0.3f);
                p->speed.z *= fRand0_1() * 0.2f + 0.4f;
                break;
            }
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
        wk->fall_speed[i].x = p->speed.x;
        wk->fall_speed[i].y = p->speed.y;
        wk->fall_speed[i].z = p->speed.z;
    }

    PSVECSubtract(&point[0].pos, &point[1].pos, &z);
    PSVECSubtract(&point[2].pos, &point[1].pos, &x);
    PSVECCrossProduct(&z, &x, &y);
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
    PSVECScale(&base[wk->fall_type][0], &d, -1.0f);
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
        em->r_no[0] = 1;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
    if (wk->flag & EM_WEP_FLAG_CLOTH) {
        em->partsMatCalc();
    }
    em->partsWorldCalc();
    if (wk->in_water == 0) {
        if (CheckInWater(em, 0)) {
            if (wk->eff_water[0] != 0xFF && wk->eff_water[1] != 0xFF) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, wk->eff_water[0], wk->eff_water[1], 0, 0, NULL, NULL);
            }
            SndCall(6, 0x17, &em->pos, 0, 0, em);
            wk->in_water = 1;
        }
    }
}

static void r1_throw(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec d;
    Mtx mat;
    Vec axis;
    Vec dir;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->se_throw_time;
            if (wk->se_throw[0] != 0xFF && wk->se_throw[1] != 0xFF && wk->in_water == 0) {
                wk->se_id = SndCall(wk->se_throw[0], wk->se_throw[1], &em->pos, wk->se_throw[2], 0, em);
            }
        }
        break;
    }
    wk->speed.y -= wk->gravity;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (EatMgr.hitCheck(em->old_pos, em->pos, NULL, NULL, 0, 0)) {
        em->setFall(0, NULL, 20.0f);
        if (wk->se_hit_wall[0] != 0xFF && wk->se_hit_wall[1] != 0xFF && wk->in_water == 0) {
            SndCall(wk->se_hit_wall[0], wk->se_hit_wall[1], &em->pos, wk->se_hit_wall[2], 0, em);
        }
        SndStop(wk->se_id, 0);
    } else if (wk->atk) {
        int hit = EmAtkHitCk(wk->atk, &em->pos, &em->old_pos, 0);
        if (hit) {
            cCtrl* ctrl;
            if (hit & 1) {
                VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
                QuakeExec(0, 0, 5, 22.0f, 2);
            }
            if (wk->se_hit[0] != 0xFF && wk->se_hit[1] != 0xFF) {
                SndCall(wk->se_hit[0], wk->se_hit[1], &em->pos, wk->se_hit[2], 0, em);
            }
            SndStop(wk->se_id, 0);
            if (wk->eff_hit[0] != 0xFF && wk->eff_hit[1] != 0xFF) {
                EmPlBloodSet2(em, &em->pos, 1, wk->eff_hit[0], wk->eff_hit[1]);
            } else {
                EmPlBloodSet2(em, &em->pos, 1, 0xFF, 0xFF);
            }
            em->setFall(0, NULL, 20.0f);
            ctrl = GetCtrlCtrl12();
            Ctrl12Set(ctrl, (CTRL12_ID)6, 30);
            Ctrl12Set(ctrl, (CTRL12_ID)8, 120);
        }
    }
    PSVECSubtract(&em->pos, &em->old_pos, &d);
    float dir_y = Vu0Atan2f(d.x, d.z);
    PSMTXRotRad(mat, 'y', dir_y);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(mat, &dir, &dir);
    if (dir.x == 0.0f) {
        dir.y = 0.0f;
    }
    VECNormalize(&dir, &dir);
    float ang = acosf(PSVECDotProduct(&axis, &dir));
    if (ang > 0.01f && ang < PI - 0.01f) {
        PSVECCrossProduct(&axis, &dir, &axis);
        PSMTXRotAxisRad(mat, &axis, RAD(36.0f));
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    if (wk->in_water == 0) {
        if (CheckInWater(em, 0)) {
            if (wk->eff_water[0] != 0xFF && wk->eff_water[1] != 0xFF) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, wk->eff_water[0], wk->eff_water[1], 0, 0, NULL, NULL);
            }
            SndCall(6, 0x17, &em->pos, 0, 0, em);
            wk->in_water = 1;
        }
    }
}

static void r1_throwScythe(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec d;
    Mtx mat;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->se_throw_time;
            if (wk->se_throw[0] != 0xFF && wk->se_throw[1] != 0xFF && wk->in_water == 0) {
                wk->se_id = SndCall(wk->se_throw[0], wk->se_throw[1], &em->pos, wk->se_throw[2], 0, em);
            }
        }
        break;
    }
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (EatMgr.hitCheck(em->old_pos, em->pos, NULL, NULL, 0, 0)) {
        em->setFall(0, NULL, 20.0f);
        if (wk->se_hit_wall[0] != 0xFF && wk->se_hit_wall[1] != 0xFF && wk->in_water == 0) {
            SndCall(wk->se_hit_wall[0], wk->se_hit_wall[1], &em->pos, wk->se_hit_wall[2], 0, em);
        }
        SndStop(wk->se_id, 0);
    } else if (wk->atk) {
        int hit = EmAtkHitCk(wk->atk, &em->pos, &em->old_pos, 0);
        if (hit) {
            cCtrl* ctrl;
            if (hit & 1) {
                VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
                QuakeExec(0, 0, 5, 22.0f, 2);
            }
            if (wk->se_hit[0] != 0xFF && wk->se_hit[1] != 0xFF) {
                SndCall(wk->se_hit[0], wk->se_hit[1], &em->pos, wk->se_hit[2], 0, em);
            }
            SndStop(wk->se_id, 0);
            EmPlBloodSet2(em, &em->pos, 1, 0x10, 7);
            if (pG->pl_life <= 0) {
                plHeadBreak();
            }
            ctrl = GetCtrlCtrl12();
            Ctrl12Set(ctrl, (CTRL12_ID)6, 30);
            Ctrl12Set(ctrl, (CTRL12_ID)8, 120);
        }
    }
    PSVECSubtract(&em->pos, &em->old_pos, &d);
    float dir_y = Vu0Atan2f(d.x, d.z);
    PSMTXRotRad(mat, 'y', dir_y);
    PSMTXRotRad(mat, 'y', -RAD(36.0f));
    PSMTXConcat(em->field_0x10, mat, em->field_0x10);
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    if (wk->in_water == 0) {
        if (CheckInWater(em, 0)) {
            if (wk->eff_water[0] != 0xFF && wk->eff_water[1] != 0xFF) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, wk->eff_water[0], wk->eff_water[1], 0, 0, NULL, NULL);
            }
            SndCall(6, 0x17, &em->pos, 0, 0, em);
            wk->in_water = 1;
        }
    }
}

static void r1_shot(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec cross;
    Vec hit_pos;
    Vec hit_dir;
    Mtx mat;
    YARARE_INFO* yarare;
    cCtrl* ctrl;

    switch (em->r_no[2]) {
    case 0:
        PSVECSubtract(&em->pos, &wk->speed, &em->old_pos);
        wk->timer = 0;
        wk->count = 90;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->se_throw_time;
            if (wk->se_throw[0] != 0xFF && wk->se_throw[1] != 0xFF && wk->in_water == 0) {
                wk->se_id = SndCall(wk->se_throw[0], wk->se_throw[1], &em->pos, wk->se_throw[2], 0, em);
            }
        }
        if (wk->count) {
            wk->count--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        break;
    case 2:
        wk->drop_timer = 60;
        wk->owner = NULL;
        em->hp = 0;
        em->setStatus((EM_STATUS)1);
        em->r_no[2]++;
    case 3:
        em->partsWorldCalc();
        if (wk->drop_timer) {
            wk->drop_timer--;
        } else {
            em->setFall(0, NULL, 20.0f);
            SndStop(wk->se_id, 0);
        }
        return;
    }
    wk->speed.y -= 0.0f;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (emWepShotHitVaseCk(&em->old_pos, &em->pos)) {
        em->setFall(0, NULL, 20.0f);
        return;
    }
    if (emWepShotHitWindowCk(&em->old_pos, &em->pos)) {
        em->setFall(0, NULL, 20.0f);
        return;
    }
    if (EatMgr.hitCheck(em->old_pos, em->pos, &cross, NULL, 0, 0x404000)) {
        if (wk->se_hit_wall[0] != 0xFF && wk->se_hit_wall[1] != 0xFF && wk->in_water == 0) {
            SndCall(wk->se_hit_wall[0], wk->se_hit_wall[1], &em->pos, wk->se_hit_wall[2], 0, em);
        }
        em->hp = 0;
        SndStop(wk->se_id, 0);
        em->pos = cross;
        TransMatrix(em->field_0x10, em->pos);
        em->partsWorldCalc();
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        em->r_no[2] = 2;
        return;
    }
    if (wk->atk) {
        yarare = EmAtkLineHitCk(&em->old_pos, &em->pos, &hit_pos, &hit_dir, NULL);
        if (yarare) {
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            if (wk->se_hit[0] != 0xFF && wk->se_hit[1] != 0xFF) {
                SndCall(wk->se_hit[0], wk->se_hit[1], &em->pos, wk->se_hit[2], 0, em);
            }
            SndStop(wk->se_id, 0);
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (wk->eff_hit[0] != 0xFF && wk->eff_hit[1] != 0xFF) {
                EmPlBloodSet2(em, &em->pos, 1, wk->eff_hit[0], wk->eff_hit[1]);
            } else {
                EmPlBloodSet2(em, &em->pos, 1, 0xFF, 0xFF);
            }
            EmAtkSetDamagePL(yarare, wk->atk, &em->old_pos, &em->pos);
            if (!(yarare->field_0x2c & 0x4000)) {
                em->setFall(0, NULL, 20.0f);
                return;
            }
            u32 parts_no = yarare->field_0x2e ? yarare->field_0x2e - 1 : 0;
            PSMTXInverse(pPL->getPartsPtr(parts_no)->field_0x10, mat);
            PSMTXMultVec(mat, &yarare->field_0x10, &em->pos);
            float len = SQRTF(em->pos.x * em->pos.x + em->pos.z * em->pos.z);
            em->ang.x = -Vu0Atan2f(-em->pos.y, len);
            em->ang.y = Vu0Atan2f(-em->pos.x, -em->pos.z);
            em->ang.z = 0.0f;
            if (pG->pl_life <= 0) {
                wk->drop_timer = 0;
            } else {
                wk->drop_timer = 30;
            }
            em->setParent(pPL, parts_no, 0);
            em->hp = 0;
            r1_parent(em);
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            ctrl = GetCtrlCtrl12();
            Ctrl12Set(ctrl, (CTRL12_ID)6, 30);
            Ctrl12Set(ctrl, (CTRL12_ID)8, 120);
            return;
        }
        yarare = EmAtkLineHitCkSub(&em->old_pos, &em->pos, &hit_pos, &hit_dir);
        if (yarare) {
            if (wk->se_hit[0] != 0xFF && wk->se_hit[1] != 0xFF) {
                SndCall(wk->se_hit[0], wk->se_hit[1], &em->pos, wk->se_hit[2], 0, em);
            }
            SndStop(wk->se_id, 0);
            if (wk->eff_hit[0] != 0xFF && wk->eff_hit[1] != 0xFF) {
                EmSubBloodSet(em, &em->pos, 1, wk->eff_hit[0], wk->eff_hit[1]);
            } else {
                EmSubBloodSet(em, &em->pos, 1, 0xFF, 0xFF);
            }
            EmAtkSetDamageSub(yarare, wk->atk, &em->old_pos, &em->pos);
            if (!(yarare->field_0x2c & 0x4000)) {
                em->setFall(0, NULL, 20.0f);
                return;
            }
            u32 parts_no = yarare->field_0x2e ? yarare->field_0x2e - 1 : 0;
            PSMTXInverse(pSUB->getPartsPtr(parts_no)->field_0x10, mat);
            PSMTXMultVec(mat, &yarare->field_0x10, &em->pos);
            float len = SQRTF(em->pos.x * em->pos.x + em->pos.z * em->pos.z);
            em->ang.x = -Vu0Atan2f(-em->pos.y, len);
            em->ang.y = Vu0Atan2f(-em->pos.x, -em->pos.z);
            em->ang.z = 0.0f;
            if (pG->sub_life <= 0) {
                wk->drop_timer = 0;
            } else {
                wk->drop_timer = 30;
            }
            em->setParent(pSUB, parts_no, 0);
            em->hp = 0;
            r1_parent(em);
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            return;
        }
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    if (wk->in_water == 0) {
        if (CheckInWater(em, 0)) {
            if (wk->eff_water[0] != 0xFF && wk->eff_water[1] != 0xFF) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, wk->eff_water[0], wk->eff_water[1], 0, 0, NULL, NULL);
            }
            SndCall(6, 0x17, &em->pos, 0, 0, em);
            wk->in_water = 1;
        }
    }
}

/* An arrow with a bomb: it explodes a while after it has hit something. */
static void r1_shotArrow(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec hit_pos;
    Vec hit_dir;
    YARARE_INFO* yarare;

    switch (em->r_no[2]) {
    case 0:
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 7, 0x800, wk->esp_no, em, NULL);
        wk->timer = 0;
        wk->count = 90;
        wk->hit_timer = 3;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->se_throw_time;
            if (wk->se_throw[0] != 0xFF && wk->se_throw[1] != 0xFF && wk->in_water == 0) {
                wk->se_id = SndCall(wk->se_throw[0], wk->se_throw[1], &em->pos, wk->se_throw[2], 0, em);
            }
        }
        if (wk->count) {
            wk->count--;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        break;
    case 2:
        wk->owner = NULL;
        em->setStatus((EM_STATUS)1);
        wk->bomb_timer = 63;
        wk->count = 15;
        wk->timer = 0;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2F, 8, 0x800, wk->esp_no, em, NULL);
        em->r_no[2]++;
    case 3:
        em->partsWorldCalc();
        if (wk->bomb_timer == 0) {
            bombArrow(em);
            return;
        }
        wk->bomb_timer--;
        if (wk->timer) {
            wk->timer--;
            return;
        }
        wk->timer = wk->count;
        if (wk->count >= 4) {
            wk->count -= 2;
        }
        SndCall(8, 0x14, &em->pos, 0x39, 0, em);
        return;
    }
    wk->speed.y -= 0.0f;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (wk->hit_timer) {
        wk->hit_timer--;
    } else if (EatMgr.hitCheck(em->old_pos, em->pos, &hit_pos, NULL, 0, 0x404000)) {
        if (wk->se_hit_wall[0] != 0xFF && wk->se_hit_wall[1] != 0xFF && wk->in_water == 0) {
            SndCall(wk->se_hit_wall[0], wk->se_hit_wall[1], &em->pos, wk->se_hit_wall[2], 0, em);
        }
        SndStop(wk->se_id, 0);
        em->pos = hit_pos;
        TransMatrix(em->field_0x10, em->pos);
        em->partsWorldCalc();
        em->r_no[2] = 2;
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        return;
    }
    if (wk->atk) {
        yarare = EmAtkLineHitCk(&em->old_pos, &em->pos, &hit_pos, &hit_dir, NULL);
        if (yarare) {
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            if (wk->se_hit[0] != 0xFF && wk->se_hit[1] != 0xFF) {
                SndCall(wk->se_hit[0], wk->se_hit[1], &em->pos, wk->se_hit[2], 0, em);
            }
            SndStop(wk->se_id, 0);
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (wk->eff_hit[0] != 0xFF && wk->eff_hit[1] != 0xFF) {
                EmPlBloodSet2(em, &em->pos, 1, wk->eff_hit[0], wk->eff_hit[1]);
            } else {
                EmPlBloodSet2(em, &em->pos, 1, 0xFF, 0xFF);
            }
            EmAtkSetDamagePL(yarare, wk->atk, &em->old_pos, &em->pos);
            bombArrow(em);
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            return;
        }
        yarare = EmAtkLineHitCkSub(&em->old_pos, &em->pos, &hit_pos, &hit_dir);
        if (yarare) {
            if (wk->se_hit[0] != 0xFF && wk->se_hit[1] != 0xFF) {
                SndCall(wk->se_hit[0], wk->se_hit[1], &em->pos, wk->se_hit[2], 0, em);
            }
            SndStop(wk->se_id, 0);
            if (wk->eff_hit[0] != 0xFF && wk->eff_hit[1] != 0xFF) {
                EmPlBloodSet2(em, &em->pos, 1, wk->eff_hit[0], wk->eff_hit[1]);
            } else {
                EmPlBloodSet2(em, &em->pos, 1, 0xFF, 0xFF);
            }
            EmAtkSetDamageSub(yarare, wk->atk, &em->old_pos, &em->pos);
            bombArrow(em);
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            return;
        }
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    if (wk->in_water == 0) {
        if (CheckInWater(em, 0)) {
            if (wk->eff_water[0] != 0xFF && wk->eff_water[1] != 0xFF) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, wk->eff_water[0], wk->eff_water[1], 0, 0, NULL, NULL);
            }
            SndCall(6, 0x17, &em->pos, 0, 0, em);
            wk->in_water = 1;
        }
    }
}

static void r1_rocket(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec d;
    Mtx mat;
    Vec cross;
    cParts* parts;
    float dist;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        wk->count = 500;
        wk->hit_timer = 2;
        wk->rocket_ang = 0.0f;
        wk->rocket_ang_speed = 0.0f;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = wk->se_throw_time;
            if (wk->se_throw[0] != 0xFF && wk->se_throw[1] != 0xFF && wk->in_water == 0) {
                wk->se_id = SndCall(wk->se_throw[0], wk->se_throw[1], &em->pos, wk->se_throw[2], 0, em);
            }
        }
        wk->rocket_ang_speed += 3.0f;
        if (wk->rocket_ang_speed > 30.0f) {
            wk->rocket_ang_speed = 30.0f;
        }
        if (wk->count == 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        wk->count--;
        break;
    }
    wk->speed.y -= 0.0f;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (wk->hit_timer) {
        wk->hit_timer--;
    } else if (EatMgr.hitCheck(em->old_pos, em->pos, &cross, NULL, 0, 0x4000)) {
        bombRocket(em);
        return;
    }
    parts = pPL->getPartsPtr(2);
    dist = SQ_DIST(&em->pos, &parts->world);
    if (dist < 250000.0f) {
        bombRocket(em);
        return;
    }
    if (pSUB) {
        parts = pSUB->getPartsPtr(2);
        dist = SQ_DIST(&em->pos, &parts->world);
        if (dist < 250000.0f) {
            bombRocket(em);
            return;
        }
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
}

static void bombRocket(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    CAMERA* camera = &pG->camera;
    Vec ang;
    Vec pos;

    SndStop(wk->se_id, 0);
    EffectEspDelete(0, wk->esp_no, em, NULL);
    EffectEspgenDelete(0, wk->esp_no, em);
    EffectEfmDelete(0, wk->esp_no, em);
    cParts* parts = em->getPartsPtr(0);
    float dist = SQ_DIST(&camera->pos, &parts->world);
    ang.x = 0.0f;
    ang.y = GetXZAngle(&parts->world, &camera->pos);
    ang.z = 0.0f;
    if (dist < 16000000.0f) {
        EstSet(NULL, 0xFFFFFFFF, &em->pos, &ang, 0x10, 0x48, 0, 0, NULL, NULL);
    } else {
        EstSet(NULL, 0xFFFFFFFF, &em->pos, &ang, 0x10, 0x41, 0, 0, NULL, NULL);
    }
    em->hp = 0;
    if (wk->owner) {
        SndCall(8, 0x96, &em->pos, wk->owner->id, 0, em);
    }
    STA_ON(STATUS_FLAG_08);
    pos = em->old_pos;
    pos.y += 1200.0f;
    PlWepHitCheck2(NULL, &pos, &pos, 0x13, 3, 5000.0f);
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = em->old_pos;
    pG->sound_kind = 1;
    em->setLost();
}

static void bombArrow(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec pos;

    SndStop(wk->se_id, 0);
    EffectEspDelete(0, wk->esp_no, em, NULL);
    EffectEspgenDelete(0, wk->esp_no, em);
    EffectEfmDelete(0, wk->esp_no, em);
    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, (u32)0, 0xD, 0, 0, NULL, NULL);
    EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, (u32)0, 0x1A, 0, 0, NULL, NULL);
    em->hp = 0;
    SndCall(8, 0x15, &em->pos, 0x39, 0, em);
    STA_ON(STATUS_FLAG_08);
    pos = em->pos;
    pos.y += 1200.0f;
    PlWepHitCheck2(NULL, &pos, &pos, 0x13, 3, 5000.0f);
    STA_ON(STATUS_FLAG_22);
    pG->sound_pos = em->pos;
    pG->sound_kind = 1;
    em->setLost();
}

static void r1_bombThrow(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec d;
    Vec normal;
    Vec axis;
    Vec dir;
    Mtx mat;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        wk->count = 0;
        wk->bounce_se = 1;
        em->r_no[2]++;
    case 1:
        if (wk->count % 6 == 0) {
            if (wk->owner) {
                SndCall(8, 0x95, &em->pos, wk->owner->id, 0, em);
            }
        }
        wk->count++;
        break;
    }
    if (wk->bomb_timer) {
        wk->bomb_timer--;
    }
    if (wk->bomb_timer == 0) {
        CAMERA* camera = &pG->camera;
        cParts* parts = em->getPartsPtr(0);
        float dist = SQ_DIST(&camera->pos, &parts->world);
        axis.x = 0.0f;
        axis.y = GetXZAngle(&parts->world, &camera->pos);
        axis.z = 0.0f;
        if (dist < 16000000.0f) {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &axis, 0x10, 0x48, 0, 0, NULL, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &em->pos, &axis, 0x10, 0x41, 0, 0, NULL, NULL);
        }
        em->hp = 0;
        if (wk->owner) {
            SndCall(8, 0x96, &em->pos, wk->owner->id, 0, em);
        }
        STA_ON(STATUS_FLAG_08);
        dir = em->pos;
        dir.y += 1200.0f;
        PlWepHitCheck2(NULL, &dir, &dir, 0x13, 3, 5000.0f);
        STA_ON(STATUS_FLAG_22);
        pG->sound_pos = em->pos;
        pG->sound_kind = 1;
        em->setLost();
        return;
    }
    wk->speed.y -= 15.0f;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    EatMgr.adjust(&normal, &em->old_pos, &em->pos, 100.0f, 0x2001, 0x4000);
    if (normal.x != 0.0f || normal.y != 0.0f || normal.z != 0.0f) {
        float len = RootSumSquare3(&wk->speed);
        C_VECReflect(&wk->speed, &normal, &d);
        PSVECScale(&d, &wk->speed, len * 0.5f);
        if (wk->bounce_se) {
            wk->bounce_se = 0;
            SndCall(5, 6, &em->pos, 0, 0, em);
        }
        if (wk->se_hit_wall[0] != 0xFF && wk->se_hit_wall[1] != 0xFF && wk->in_water == 0) {
            SndCall(wk->se_hit_wall[0], wk->se_hit_wall[1], &em->pos, wk->se_hit_wall[2], 0, em);
        }
        SndStop(wk->se_id, 0);
    }
    PSVECSubtract(&em->pos, &em->old_pos, &d);
    float dir_y = Vu0Atan2f(d.x, d.z);
    PSMTXRotRad(mat, 'y', dir_y);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(mat, &dir, &dir);
    if (dir.x == 0.0f) {
        dir.y = 0.0f;
    }
    VECNormalize(&dir, &dir);
    float ang = acosf(PSVECDotProduct(&axis, &dir));
    if (ang > 0.01f && ang < PI - 0.01f) {
        float len = SQRTF(wk->speed.x * wk->speed.x + wk->speed.y * wk->speed.y + wk->speed.z * wk->speed.z);
        if (len > 200.0f) {
            len = 200.0f;
        }
        float rate = len * 0.005f;
        float rad = RAD(36.0f);
        PSVECCrossProduct(&axis, &dir, &axis);
        PSMTXRotAxisRad(mat, &axis, rate * rad);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
    if (wk->in_water == 0) {
        if (CheckInWater(em, 0)) {
            if (wk->eff_water[0] != 0xFF && wk->eff_water[1] != 0xFF) {
                EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, wk->eff_water[0], wk->eff_water[1], 0, 0, NULL, NULL);
            }
            SndCall(6, 0x17, &em->pos, 0, 0, em);
            wk->in_water = 1;
            em->setFall(0, NULL, 20.0f);
        }
    }
}

static void r1_flashThrow(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec d;
    Vec normal;
    Mtx mat;
    Vec axis;
    Vec dir;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        wk->timer = 0;
        wk->count = 0;
        wk->bounce_se = 1;
        em->r_no[2]++;
    case 1:
        wk->count++;
        break;
    }
    if (wk->bomb_timer) {
        wk->bomb_timer--;
    }
    if (wk->bomb_timer == 0) {
        EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, 0x2F, 5, 0, 0, NULL, NULL);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2F, 6, 0, 0, NULL, NULL);
        SndCall(1, 0x13, &em->pos, 0, 0, NULL);
        if (pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
            PlSetDamage(9, 0, 0);
        }
        em->setLost();
        return;
    }
    wk->speed.y -= 15.0f;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    EatMgr.adjust(&normal, &em->old_pos, &em->pos, 100.0f, 0x2001, 0x4000);
    if (normal.x != 0.0f || normal.y != 0.0f || normal.z != 0.0f) {
        float len = RootSumSquare3(&wk->speed);
        C_VECReflect(&wk->speed, &normal, &d);
        PSVECScale(&d, &wk->speed, len * 0.5f);
        if (wk->bounce_se) {
            wk->bounce_se = 0;
            SndCall(5, 6, &em->pos, 0, 0, em);
        }
        if (wk->se_hit_wall[0] != 0xFF && wk->se_hit_wall[1] != 0xFF && wk->in_water == 0) {
            SndCall(wk->se_hit_wall[0], wk->se_hit_wall[1], &em->pos, wk->se_hit_wall[2], 0, em);
        }
        SndStop(wk->se_id, 0);
    }
    PSVECSubtract(&em->pos, &em->old_pos, &d);
    float dir_y = Vu0Atan2f(d.x, d.z);
    PSMTXRotRad(mat, 'y', dir_y);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(mat, &dir, &dir);
    if (dir.x == 0.0f) {
        dir.y = 0.0f;
    }
    VECNormalize(&dir, &dir);
    float ang = acosf(PSVECDotProduct(&axis, &dir));
    if (ang > 0.01f && ang < PI - 0.01f) {
        float len = SQRTF(wk->speed.x * wk->speed.x + wk->speed.y * wk->speed.y + wk->speed.z * wk->speed.z);
        if (len > 200.0f) {
            len = 200.0f;
        }
        float rate = len * 0.005f;
        float rad = RAD(36.0f);
        PSVECCrossProduct(&axis, &dir, &axis);
        PSMTXRotAxisRad(mat, &axis, rate * rad);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
}

static void r1_grenadeThrow(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    Vec d;
    Vec normal;
    Vec axis;
    Mtx mat;
    Vec dir;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 0;
        wk->count = 0;
        wk->bounce_se = 1;
        wk->avoid = 0;
        em->r_no[2]++;
    case 1:
        wk->count++;
        break;
    }
    if (wk->bomb_timer) {
        wk->bomb_timer--;
    }
    if (wk->bomb_timer == 0) {
        EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, (u32)0, 0xD, 0, 0, NULL, NULL);
        EstSet(NULL, 0xFFFFFFFF, &em->pos, NULL, (u32)0, 0x1A, 0, 0, NULL, NULL);
        em->hp = 0;
        SndCall(1, 0x14, &em->pos, 0, 0, em);
        STA_ON(STATUS_FLAG_08);
        axis = em->pos;
        axis.y += 1200.0f;
        PlWepHitCheck2(NULL, &axis, &axis, 0x13, 3, 5000.0f);
        STA_ON(STATUS_FLAG_22);
        pG->sound_pos = em->pos;
        pG->sound_kind = 1;
        em->setLost();
        return;
    }
    if (wk->bomb_timer < 25 && em->pl_dist < 36000000.0f && wk->avoid == 0) {
        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)pushAvoid, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
    }
    wk->speed.y -= 15.0f;
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    EatMgr.adjust(&normal, &em->old_pos, &em->pos, 100.0f, 0x2001, 0x4000);
    if (normal.x != 0.0f || normal.y != 0.0f || normal.z != 0.0f) {
        float len = RootSumSquare3(&wk->speed);
        C_VECReflect(&wk->speed, &normal, &d);
        PSVECScale(&d, &wk->speed, len * 0.5f);
        if (wk->bounce_se) {
            wk->bounce_se = 0;
            SndCall(5, 6, &em->pos, 0, 0, em);
        }
        if (wk->se_hit_wall[0] != 0xFF && wk->se_hit_wall[1] != 0xFF && wk->in_water == 0) {
            SndCall(wk->se_hit_wall[0], wk->se_hit_wall[1], &em->pos, wk->se_hit_wall[2], 0, em);
        }
        SndStop(wk->se_id, 0);
    }
    PSVECSubtract(&em->pos, &em->old_pos, &d);
    float dir_y = Vu0Atan2f(d.x, d.z);
    PSMTXRotRad(mat, 'y', dir_y);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVecSR(mat, &dir, &dir);
    if (dir.x == 0.0f) {
        dir.y = 0.0f;
    }
    VECNormalize(&dir, &dir);
    float ang = acosf(PSVECDotProduct(&axis, &dir));
    if (ang > 0.01f && ang < PI - 0.01f) {
        float len = SQRTF(wk->speed.x * wk->speed.x + wk->speed.y * wk->speed.y + wk->speed.z * wk->speed.z);
        if (len > 200.0f) {
            len = 200.0f;
        }
        float rate = len * 0.005f;
        float rad = RAD(36.0f);
        PSVECCrossProduct(&axis, &dir, &axis);
        PSMTXRotAxisRad(mat, &axis, rate * rad);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
    em->partsWorldCalc();
}

/* The player has seen the grenade in time: what he does depends on where it is. */
static void pushAvoid(cEmWep* em)
{
    em->wk.avoid = 1;
    float ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    float abs_ang = ABSF(ang);
    if (abs_ang < RAD(45.0f)) {
        SetPlDamage(em, plDamageFront);
    } else if (abs_ang < RAD(135.0f)) {
        SetPlDamage(em, plDamageSide);
    } else if (ang > 0.0f) {
        SetPlDamage(em, plAvoidGrenade);
    } else {
        SetPlDamage(em, plAvoidGrenade);
        pPL->r_no[3] = 1;
        GameAddPoint(LVADD_9);
    }
}

static void plAvoidGrenade(cPlayer* pl)
{
    EM_WEP_WORK* wk = &((cEmWep*)pl->field_0x490)->wk;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        if (pl->r_no[3]) {
            MotionSetCore(pl, &pl->motion, wk->avoid_motion, wk->avoid_seq, 3, 0x41, 0);
        } else {
            MotionSetCore(pl, &pl->motion, wk->avoid_motion, wk->avoid_seq, 3, 1, 0);
        }
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->field_0x4d0 = 50;
        pl->field_0x4d4 = 15;
        pl->r_no[2]++;
    case 1:
        setAvoidCamera((cEmWep*)pl->field_0x490);
        if (pl->field_0x4d4) {
            if (wk->owner) {
                pl->ang.y += Muku(&pl->pos, &wk->owner->pos, pl->ang.y, PI / 16);
                pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            }
        }
        MotionMove(pl, NULL);
        if (pl->motion.field_0xd4 > 11.7f && pl->motion.field_0xd4 < 12.3f) {
            EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void plDamageFront(cPlayer* pl)
{
    EM_WEP_WORK* wk = &((cEmWep*)pl->field_0x490)->wk;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, wk->front_motion, NULL, 3, 1, 5);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->field_0x4d0 = 35;
        pl->field_0x4d4 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else if (Key.on & 0x1F) {
            pl->field_0x4d4 = 1;
        }
        if (pl->motion.field_0xd4 > 10.7f && pl->motion.field_0xd4 < 11.3f) {
            SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 21.7f && pl->motion.field_0xd4 < 22.3f) {
            SndCall(5, 0x14, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 36.7f && pl->motion.field_0xd4 < 37.3f) || (pl->motion.field_0xd4 > 49.7f && pl->motion.field_0xd4 < 50.3f)) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 37.7f && pl->motion.field_0xd4 < 38.3f) || (pl->motion.field_0xd4 > 50.7f && pl->motion.field_0xd4 < 51.3f)) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL) || pl->field_0x4d4) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void plDamageSide(cPlayer* pl)
{
    EM_WEP_WORK* wk = &((cEmWep*)pl->field_0x490)->wk;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, wk->side_motion, NULL, 3, 1, 5);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->field_0x4d0 = 35;
        pl->field_0x4d4 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else if (Key.on & 0x1F) {
            pl->field_0x4d4 = 1;
        }
        if (pl->motion.field_0xd4 > 21.7f && pl->motion.field_0xd4 < 22.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 34.7f && pl->motion.field_0xd4 < 35.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL) || pl->field_0x4d4) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void setAvoidCamera(cEmWep* em)
{
    EM_WEP_WORK* wk = &em->wk;
    CAMERA* camera = &pG->camera;
    Vec pos;
    Vec target;
    Vec cross;
    Vec d;

    wk->camera.fovy = camera->fovy;
    pos.x = -376.0f;
    pos.y = 575.0f;
    pos.z = -1831.0f;
    target.x = -244.0f;
    target.y = 809.0f;
    target.z = 52.6f;
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PSMTXMultVec(pPL->field_0x10, &target, &target);
    PosToPos(&camera->target, &target, &wk->camera.target, 1.0f);
    PosToPos(&camera->pos, &pos, &wk->camera.pos, 1.0f);
    if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &cross, NULL, 0x8000, 0)) {
        PSVECSubtract(&cross, &wk->camera.target, &d);
        float len = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z) - 250.0f;
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, len);
        PSVECAdd(&wk->camera.target, &d, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.extra = &wk->camera;
}

void cEmWep::setParent(cEm* parent, u32 parts_no, u32 keep_scale)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->parent = parent;
    wk->parent_parts = parts_no;
    if (keep_scale) {
        this->wk.flag |= EM_WEP_FLAG_KEEP_SCALE;
    } else {
        wk->flag &= ~EM_WEP_FLAG_KEEP_SCALE;
    }
    r_no[0] = 1;
    r_no[1] = 3;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setFall(u8 type, tagVec* speed, float gravity)
{
    EM_WEP_WORK* wk = &this->wk;
    Mtx mat;
    Vec v;

    motion.data = NULL;
    for (u32 i = 0; i < 3; i++) {
        if (speed) {
            switch (i) {
            case 0:
            default:
                wk->fall_speed[i].x = speed->x;
                wk->fall_speed[i].y = speed->y;
                wk->fall_speed[i].z = speed->z;
                break;
            case 1:
                PSMTXRotRad(mat, 'y', GetDirY(speed) + PI / 2);
                PSMTXMultVec(mat, speed, &v);
                wk->fall_speed[i].x = v.x;
                wk->fall_speed[i].y = v.y;
                wk->fall_speed[i].z = v.z;
                break;
            case 2:
                PSMTXRotRad(mat, 'y', GetDirY(speed) - PI / 2);
                PSMTXMultVec(mat, speed, &v);
                wk->fall_speed[i].x = v.x;
                wk->fall_speed[i].y = v.y;
                wk->fall_speed[i].z = v.z;
                break;
            }
        } else {
            wk->fall_speed[i].x = fRand1_1() * 10.0f;
            wk->fall_speed[i].y = fRand1_1() * 10.0f + 50.0f;
            wk->fall_speed[i].z = fRand1_1() * 10.0f;
        }
    }
    wk->fall_type = type;
    wk->parent = NULL;
    wk->owner = NULL;
    hp = 0;
    wk->gravity = gravity;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    Matrix2AxisAngle(field_0x10, ang);
    r_no[0] = 1;
    r_no[1] = 4;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setThrow(tagVec* speed, ATK_INFO* atk, float gravity)
{
    EM_WEP_WORK* wk = &this->wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (wk->parent) {
            PSMTXMultVecSR(wk->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    wk->gravity = gravity;
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    if (wk->parent) {
        wk->owner = wk->parent;
    }
    wk->parent = NULL;
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    if (atk) {
        wk->atk = atk;
    } else {
        wk->atk = &default_atk;
    }
    r_no[0] = 1;
    r_no[1] = 5;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setThrowScythe(tagVec* speed, ATK_INFO* atk)
{
    EM_WEP_WORK* wk = &this->wk;
    Vec v;

    if (speed) {
        v = *speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (wk->parent) {
            PSMTXMultVecSR(wk->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    wk->gravity = 15.0f;
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    old_pos = pos;
    if (wk->parent) {
        wk->owner = wk->parent;
    }
    wk->parent = NULL;
    hp = 1;
    setYarareCube(1800.0f, 1800.0f, 1800.0f, NULL);
    if (atk) {
        wk->atk = atk;
    } else {
        wk->atk = &default_atk;
    }
    r_no[0] = 1;
    r_no[1] = 10;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setShot(tagVec* speed, ATK_INFO* atk)
{
    EM_WEP_WORK* wk = &this->wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (wk->parent) {
            PSMTXMultVecSR(wk->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    wk->gravity = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    if (wk->parent) {
        wk->owner = wk->parent;
    }
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    if (atk) {
        wk->atk = atk;
    } else {
        wk->atk = &default_atk;
    }
    r_no[0] = 1;
    r_no[1] = 6;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setShotArrow(tagVec* speed, ATK_INFO* atk)
{
    EM_WEP_WORK* wk = &this->wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (wk->parent) {
            PSMTXMultVecSR(wk->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    wk->gravity = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    wk->owner = wk->parent;
    wk->parent = NULL;
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    if (atk) {
        wk->atk = atk;
    } else {
        wk->atk = &default_atk;
    }
    r_no[0] = 1;
    r_no[1] = 7;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setRocket(cEm* owner, tagVec* speed, ATK_INFO* atk)
{
    EM_WEP_WORK* wk = &this->wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (wk->parent) {
            PSMTXMultVecSR(wk->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    wk->gravity = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    wk->owner = owner;
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    if (atk) {
        wk->atk = atk;
    } else {
        wk->atk = &default_atk;
    }
    r_no[0] = 1;
    r_no[1] = 8;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setBombThrow(tagVec* speed, u32 time)
{
    EM_WEP_WORK* wk = &this->wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (wk->parent) {
            PSMTXMultVecSR(wk->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    wk->gravity = 15.0f;
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    if (wk->parent) {
        wk->owner = wk->parent;
    }
    wk->parent = NULL;
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    wk->bomb_timer = time;
    wk->atk = NULL;
    r_no[0] = 1;
    r_no[1] = 9;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setFlashThrow(tagVec* speed, u32 time)
{
    EM_WEP_WORK* wk = &this->wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (wk->parent) {
            PSMTXMultVecSR(wk->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    wk->gravity = 15.0f;
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    if (wk->parent) {
        wk->owner = wk->parent;
    }
    wk->parent = NULL;
    hp = 0;
    wk->bomb_timer = time;
    wk->atk = NULL;
    r_no[0] = 1;
    r_no[1] = 11;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setGrenadeThrow(tagVec* speed, u32 time, u32 avoid_motion, u32 avoid_seq, u32 front_motion, u32 side_motion)
{
    EM_WEP_WORK* wk = &this->wk;
    Vec v;
    Mtx mat;

    if (speed) {
        v = *speed;
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
        if (wk->parent) {
            PSMTXMultVecSR(wk->parent->field_0x10, &v, &v);
        } else {
            PSMTXMultVecSR(field_0x10, &v, &v);
        }
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    wk->gravity = 15.0f;
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    RotMatrix(field_0x10, ang);
    PSMTXRotRad(mat, 'z', PI / 2);
    PSMTXConcat(field_0x10, mat, field_0x10);
    TransMatrix(field_0x10, pos);
    old_pos = pos;
    if (wk->parent) {
        wk->owner = wk->parent;
    }
    wk->parent = NULL;
    hp = 1;
    setYarareCube(400.0f, 800.0f, 400.0f, NULL);
    wk->bomb_timer = time;
    wk->atk = NULL;
    wk->avoid_motion = (void*)avoid_motion;
    wk->avoid_seq = (void*)avoid_seq;
    wk->front_motion = (void*)front_motion;
    wk->side_motion = (void*)side_motion;
    r_no[0] = 1;
    r_no[1] = 12;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setSeFall(u8 file, u8 no, u8 kind)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->se_fall[0] = file;
    wk->se_fall[1] = no;
    wk->se_fall[2] = kind;
    wk->se_fall_end = 0;
}

void cEmWep::setSeDamage(u8 file, u8 no, u8 kind)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->se_damage[0] = file;
    wk->se_damage[1] = no;
    wk->se_damage[2] = kind;
}

void cEmWep::setSeHit(u8 file, u8 no, u8 kind)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->se_hit[0] = file;
    wk->se_hit[1] = no;
    wk->se_hit[2] = kind;
}

void cEmWep::setSeHitWall(u8 file, u8 no, u8 kind)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->se_hit_wall[0] = file;
    wk->se_hit_wall[1] = no;
    wk->se_hit_wall[2] = kind;
}

void cEmWep::setSeThrow(u8 file, u8 no, u8 kind, u8 time)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->se_throw[0] = file;
    wk->se_throw[1] = no;
    wk->se_throw[2] = kind;
    wk->se_throw_time = time;
}

void cEmWep::setSeAlways(u8 file, u8 no, u8 kind, u8 time)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->se_always[0] = file;
    wk->se_always[1] = no;
    wk->se_always[2] = kind;
    wk->se_always_timer = time;
    wk->se_always_time = time;
}

void cEmWep::setEffFall(u8 file, u8 no)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->eff_fall[0] = file;
    wk->eff_fall[1] = no;
}

void cEmWep::setEffDamage(u8 file, u8 no)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->eff_damage[0] = file;
    wk->eff_damage[1] = no;
}

void cEmWep::setEffHit(u8 file, u8 no)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->eff_hit[0] = file;
    wk->eff_hit[1] = no;
}

void cEmWep::setEffWater(u8 file, u8 no)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->eff_water[0] = file;
    wk->eff_water[1] = no;
}

void cEmWep::setEffAlways(u8 file, u8 no)
{
    EstSet(this, 0xFFFFFFFF, NULL, NULL, file, no, 0x800, wk.esp_no, this, NULL);
}

void cEmWep::setEffAlways2(u8 file, u8 no, u8 parts_no, tagVec* pos, short time)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->eff_always[0] = file;
    wk->eff_always[1] = no;
    wk->eff_parts = parts_no;
    wk->eff_time = time;
    wk->eff_timer = 1;
    wk->eff_pos = *pos;
}

void cEmWep::setYarare(float radius, float height, tagVec* pos)
{
    cEmWep* em = this;

    if (pos) {
        YarareInit(em, pos->x, pos->y, pos->z, radius, height, 0, 1);
    } else {
        YarareInit(em, 0.0f, 0.0f, 0.0f, radius, height, 0, 1);
    }
    em->hp = 1;
}

void cEmWep::setYarareCube(float x, float y, float z, tagVec* pos)
{
    cEmWep* em = this;

    if (pos) {
        YarareInitCube(em, pos->x, pos->y, pos->z, x, y, z, 0, 1);
    } else {
        YarareInitCube(em, 0.0f, -400.0f, 0.0f, x, y, z, 0, 1);
    }
    em->hp = 1;
}

void cEmWep::setTransMode(u32 on)
{
    EM_WEP_WORK* wk = &this->wk;

    if (on) {
        this->wk.flag &= ~EM_WEP_FLAG_NO_TRANS;
        be_flag |= 2;
    } else {
        wk->flag |= EM_WEP_FLAG_NO_TRANS;
    }
}

void cEmWep::setAtNo(int no)
{
    wk.at_no = no;
}

void cEmWep::setLost()
{
    be_flag &= ~2;
    hp = 0;
    r_no[0] = 1;
    r_no[1] = 2;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cEmWep::setWaitDrop()
{
    if (wk.drop_timer) {
        setFall(0, NULL, 20.0f);
    }
}

/* The player loses his head. */
static void plHeadBreak()
{
    Vec pos;
    Vec speed;
    cParts* parts;
    cObj* obj;
    u32 model;

    if (isEffJpn()) {
        PlSetDamageSe(0xD);
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0xA4, 0, 0, pPL, NULL);
        return;
    }
    pPL->setHead(0);
    parts = pPL->getPartsPtr(3);
    pos.x = 0.0f;
    pos.y = 68.0f;
    pos.z = 28.0f;
    speed.x = 0.0f;
    speed.y = 50.0f;
    speed.z = -25.0f;
    PSMTXMultVec(parts->field_0x10, &pos, &pos);
    PSMTXMultVecSR(pPL->field_0x10, &speed, &speed);
    if (pG->field_0x7eea == 2) {
        model = DataAdr(pG->field_0x58, 13);
    } else if (pG->field_0x7eed == 2 && pG->field_0x7eea == 0) {
        model = DataAdr(pG->field_0x58, 137);
    } else {
        model = DataAdr(pG->field_0x58, 7);
    }
    obj = SetObj01(DataAdr(pG->field_0x58, 12), model, &pos, &pPL->ang, &speed, 10.0f, 150.0f, 1000, 0x11);
    if (obj) {
        obj->light_info.flag = 1;
        Obj01SetEst(obj, 0xFFFFFFFF, 0xFFFFFFFF, 4, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    }
    EstSet(obj, 0xFFFFFFFF, NULL, NULL, 0x10, 0x46, 0, 0, obj, NULL);
    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x10, 0x45, 0, 0, pPL, NULL);
    SndCall(1, 0x3E, &pPL->pos, 0, 0, pPL);
}

/* A shot from the one point to the other hits a vase or a thing of its kind. */
int emWepShotHitVaseCk(tagVec* from, tagVec* to)
{
    Mtx mat;
    Vec cross;
    Vec hit_pos;
    Vec d;
    cEm* hit_em = NULL;
    YARARE_INFO* hit_yarare = NULL;

    if (!EatMgr.hitCheck(*from, *to, &cross, NULL, 0, 0x404000)) {
        cross = *to;
    }
    float dist = SQ_DIST(from, &cross);
    PSVECSubtract(to, from, &d);
    if (d.x == d.z) {
        PSMTXIdentity(mat);
    } else {
        float dir_y = Vu0Atan2f(d.x, d.z);
        PSMTXRotRad(mat, 'y', dir_y);
    }
    TransMatrix(mat, *from);
    PSMTXInverse(mat, mat);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (!em->isAlive()) {
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        if (em->id != 0x53) {
            continue;
        }
        switch (em->field_0x11d) {
        case 6:
        case 7:
            break;
        default:
            continue;
        }
        PSMTXMultVec(mat, &em->getPartsPtr(0)->world, &d);
        if (d.z < -10000.0f) {
            continue;
        }
        if (d.x > 10000.0f) {
            continue;
        }
        if (d.x < -10000.0f) {
            continue;
        }
        if (!Front_check(pPL, em, PI / 2)) {
            continue;
        }
        YARARE_INFO* yarare = emLineAtCk(em, from, to, dist, 0);
        if (yarare) {
            yarare->field_0x2c |= 0x4000;
            cross = hit_pos;
            hit_em = em;
            hit_yarare = yarare;
        }
    }
    if (hit_em) {
        hit_em->dmg_info.set(0, 10, 0x18, *from, hit_yarare->field_0x30, hit_yarare);
    }
    return hit_em != NULL;
}

/* The same for a window. */
int emWepShotHitWindowCk(tagVec* from, tagVec* to)
{
    Mtx mat;
    Vec cross;
    Vec hit_pos;
    Vec d;
    cEm* hit_em = NULL;
    YARARE_INFO* hit_yarare = NULL;

    if (!EatMgr.hitCheck(*from, *to, &cross, NULL, 0, 0x404000)) {
        cross = *to;
    }
    float dist = SQ_DIST(from, &cross);
    PSVECSubtract(to, from, &d);
    if (d.x == d.z) {
        PSMTXIdentity(mat);
    } else {
        float dir_y = Vu0Atan2f(d.x, d.z);
        PSMTXRotRad(mat, 'y', dir_y);
    }
    TransMatrix(mat, *from);
    PSMTXInverse(mat, mat);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (!em->isAlive()) {
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        if (em->id != 0x56) {
            continue;
        }
        PSMTXMultVec(mat, &em->getPartsPtr(0)->world, &d);
        if (d.z < -10000.0f) {
            continue;
        }
        if (d.x > 10000.0f) {
            continue;
        }
        if (d.x < -10000.0f) {
            continue;
        }
        if (!Front_check(pPL, em, PI / 2)) {
            continue;
        }
        YARARE_INFO* yarare = emLineAtCk(em, from, to, dist, 0);
        if (yarare) {
            yarare->field_0x2c |= 0x4000;
            cross = hit_pos;
            hit_em = em;
            hit_yarare = yarare;
        }
    }
    if (hit_em) {
        hit_em->dmg_info.set(0, 10, 0x18, *from, hit_yarare->field_0x30, hit_yarare);
    }
    return hit_em != NULL;
}

void cEmWep::setCloth(cEm* em)
{
    EM_WEP_WORK* wk = &this->wk;

    wk->cloth.num = 10;
    wk->cloth.parts_no = cloth_parts_no;
    wk->cloth.left = NULL;
    wk->cloth.right = NULL;
    wk->cloth.left2 = NULL;
    wk->cloth.right2 = NULL;
    wk->cloth.parent_no = cloth_parent_no;
    wk->cloth.child_no = cloth_child_no;
    wk->cloth.limit_ang = cloth_limit_ang;
    wk->cloth.wind_phase = NULL;
    wk->cloth.wind_rate = NULL;
    wk->cloth.gravity_tbl = NULL;
    wk->cloth.resist_tbl = NULL;
    wk->cloth.at = emWepAt;
    wk->cloth.at_num = 3;
    wk->cloth.at_em = em;
    wk->cloth.gravity = 25.0f;
    wk->cloth.resist = 0.6f;
    wk->cloth.repeat = 0;
    wk->cloth.wind_ang = 0.0f;
    wk->cloth.spring = 1.0f;
    wk->cloth.move_rate = 0.0f;
    wk->cloth.flag = 0;
    wk->cloth.parts = NULL;
    PenClothSet(this, &wk->cloth, 100.0f);
    wk->flag |= EM_WEP_FLAG_CLOTH;
}

void cEmWep::moveCloth()
{
    EM_WEP_WORK* wk = &this->wk;
    Mtx mat;

    if (!(wk->flag & EM_WEP_FLAG_CLOTH)) {
        return;
    }
    if (wk->cloth.at_em && !wk->cloth.at_em->isAlive()) {
        wk->cloth.at_em = NULL;
    }
    PenClothMove2(this, &wk->cloth);
    for (cParts* parts = getPartsPtr(1); parts; parts = parts->next_parts) {
        PSMTXInverse(parts->parent->field_0x10, mat);
        PSMTXConcat(mat, parts->field_0x10, parts->field_0x50);
    }
}

void cEmWep::setParentMatCalc(u32 mode)
{
    EM_WEP_WORK* wk = &this->wk;
    cEm* parent = wk->parent;
    Mtx mat;

    if (parent == NULL) {
        return;
    }
    RotMatrix(field_0x10, ang);
    TransMatrix(field_0x10, pos);
    ScaleMatrix(field_0x10, sca);
    if (parent->parts) {
        PSMTXConcat(parent->getPartsPtr(wk->parent_parts)->field_0x10, field_0x10, mat);
        if (!(wk->flag & EM_WEP_FLAG_KEEP_SCALE)) {
            MtxNormalize(mat)
        }
        PSMTXCopy(mat, field_0x10);
    }
    if (mode == 0) {
        if (motion.data) {
            motion.state |= 0x40000000;
            MotionMove(this, NULL);
        } else {
            partsMatCalc();
        }
    }
    partsWorldCalc();
}

INCLUDE_DATA
