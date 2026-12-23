#include "new.h"
#include "em_mine.h"
#include "at_check.h"
#include "atari.h"
#include "em_atck.h"
#include "espgen42.h"
#include "est.h"
#include "flag.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "obj_wep.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

/* The mine falls as three points that keep their distances. */
struct EM_MINE_POINT {
    Vec pos;                         /* 0x00 */
    Vec old_pos;                     /* 0x10 */
    Vec speed;                       /* 0x20 */
    float length;                    /* 0x30: to the next point */
    u32 hit;                         /* 0x34 */
};

static void checkDamage(cEmMine* em);
static void r0_init(cEmMine* em);
static void r0_move(cEmMine* em);
static void r1_fly(cEmMine* em);
static void r1_flyArrow(cEmMine* em);
static void setWallEffect(cEmMine* em);
static void searchTarget(cEmMine* em, u32 all);
static void homing(cEmMine* em);
static void r1_stick(cEmMine* em);
static void r1_water(cEmMine* em);
static void r1_parent(cEmMine* em);
static void r1_bombWait(cEmMine* em);
static void r1_bomb(cEmMine* em);
static void r1_bombWaitArrow(cEmMine* em);
static void r1_bombArrow(cEmMine* em);
static void r1_fall(cEmMine* em);
static void r1_lost(cEmMine* em);
static int checkHitEm(cEmMine* em);

/* r_no[0]: what it does */
enum { R0_INIT, R0_MOVE };

static void (*mine_r0_tbl[4])(cEmMine*) = { r0_init, r0_move };
/* r_no[1]: what it does */
enum {
    R1_FLY,
    R1_FLY_ARROW,
    R1_STICK,
    R1_WATER,
    R1_PARENT,
    R1_BOMB_WAIT,
    R1_BOMB,
    R1_FALL,
    R1_LOST,
    R1_BOMB_WAIT_ARROW,
    R1_BOMB_ARROW
};

static void (*mine_r1_tbl[12])(cEmMine*) = {
    r1_fly, r1_flyArrow, r1_stick, r1_water, r1_parent, r1_bombWait,
    r1_bomb, r1_fall, r1_lost, r1_bombWaitArrow, r1_bombArrow,
};

cEmMine* SetMine(u32 model, u32 tpl, tagVec* pos, tagVec* speed, u8 type)
{
    cEmMine* em = (cEmMine*)EmMgr.createBack(EM_ID_MINE);
    if (em == NULL) {
        return NULL;
    }
    EM_MINE_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *(Vec*)pos;
    }
    em->old_pos = em->pos;
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return NULL;
    }
    wk->level = pG->power_level;
    em->type = type;
    if (type == cEmMine::TYPE_NORMAL && wk->level >= 3) {
        em->type = cEmMine::TYPE_HOMING;
    }
    YarareInit(em, 0.0f, 0.0f, -100.0f, 300.0f, 10.0f, 1, 1);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 150.0f, 150.0f, 150.0f, 300.0f, 1, 0x2000, 10);
    em->hp = 1;
    em->max_hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 4);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->be_flag &= ~0x1000000;
    em->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    em->atari_info.off();
    em->be_flag &= ~BE_FOOT_SHADOW;
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    wk->flag = 0;
    wk->normal.x = 0.0f;
    wk->normal.y = 1.0f;
    wk->normal.z = 0.0f;
    wk->hit_wall = 0;
    wk->parent = NULL;
    wk->target = NULL;
    wk->straight_timer = 3;
    wk->esp_no = 0x46;
    wk->est_id = 0;
    wk->est_no = 0x36;
    wk->se_type = 1;
    wk->se_no = 0x14;
    Vec v;
    if (speed) {
        v = *(Vec*)speed;
        if (em->type == cEmMine::TYPE_HOMING) {
            PSVECScale(&v, &v, 0.5f);
        }
    } else {
        v.x = fRand1_1() * 10.0f + 20.0f;
        v.y = fRand1_1() * 10.0f + 75.0f;
        v.z = fRand1_1() * 10.0f + 350.0f;
    }
    wk->speed.x = v.x;
    wk->speed.y = v.y;
    wk->speed.z = v.z;
    em->ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
    em->ang.y = Vu0Atan2f(v.x, v.z);
    em->ang.z = 0.0f;
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    em->partsWorldCalc();
    if (em->type == cEmMine::TYPE_HOMING) {
        cEm* target = pPL->wep->obj->target_em;
        if (target) {
            wk->target = target;
            switch (wk->target->id) {
            default:
                if (IsGanado(wk->target->id) != 1 || wk->target->type != 6) {
                    break;
                }
            case 0x18:
            case 0x21:
            case 0x24:
            case 0x26:
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2A:
            case 0x2E:
            case 0x3B:
            case 0x3D:
                wk->target = NULL;
                break;
            }
        } else {
            searchTarget(em, 1);
        }
    }
    if (type == cEmMine::TYPE_ARROW || type == cEmMine::TYPE_BOMB_ARROW) {
        em->hp = 0;
        em->setRno(1, R1_FLY_ARROW, 0, 0);
    } else {
        em->setRno(1, R1_FLY, 0, 0);
    }
    r0_move(em);
    return em;
}

void cEmMine::beginEvent(u32)
{
    EmMgr.destroy(this);
}

static void checkDamage(cEmMine* em)
{
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == WEP_KICK || em->dmg_info.kind == WEP_GRE_FIRE || em->dmg_info.kind == WEP_GRE_LIGHT
        || em->dmg_info.kind == WEP_KLAUSER_GRE_LIGHT || em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN
        || em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    em->setStatus(EM_STATUS_1);
    em->hp = 0;
    em->setBomb();
}

void cEmMine::move()
{
    checkDamage(this);
    mine_r0_tbl[r_no[0]](this);
}

static void r0_init(cEmMine* em)
{
    em->setRno(1, R1_LOST, 0, 0);
}

static void r0_move(cEmMine* em)
{
    mine_r1_tbl[em->r_no[1]](em);
}

static void r1_fly(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec d;
    Vec cross;
    AtEffInfo* info;

    switch (em->r_no[2]) {
    case 0:
        EstSet(em, -1, NULL, NULL, 0, 0x38, 0, wk->esp_no, em, NULL);
        wk->life_timer = 210;
        em->r_no[2]++;
    case 1:
        if (wk->life_timer) {
            wk->life_timer--;
        } else {
            em->setBomb();
            return;
        }
        break;
    }
    if (em->type == cEmMine::TYPE_HOMING) {
        if (wk->straight_timer) {
            wk->straight_timer--;
        } else {
            searchTarget(em, 0);
            homing(em);
        }
    }
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (checkHitEm(em)) {
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        return;
    }
    wk->hit_wall = 0;
    u32 attr = EatMgr.hitCheck(em->old_pos, em->pos, &cross, &wk->normal, 0, 0x404000);
    if (attr) {
        float water;
        if (attr & 0x40) {
            em->setBomb();
            return;
        }
        wk->hit_wall = 1;
        em->pos = cross;
        info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)EatGetEffectType(attr));
        if (info) {
            if (info->flag & 1) {
                if (info->splash_file != 0xD6 || info->splash_no != 1) {
                    EstSet(NULL, -1, &em->pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
                }
            }
            wk->est_id = info->mine_file;
            wk->est_no = info->mine_no;
            if (info->flag & 1) {
                wk->se_type = 1;
                wk->se_no = 0x17;
                wk->hit_wall = 0;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                em->r_no[0] = R0_MOVE;
                em->r_no[1] = R1_WATER;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                wk->se_type = 1;
                wk->se_no = 0x14;
                SndCall(2, 0x14, &em->pos, 0, 0, em);
                em->r_no[0] = R0_MOVE;
                em->r_no[1] = R1_STICK;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
        } else if (GetWaterHeight(em->pos, &water) && em->pos.y <= water) {
            em->pos.y = water;
            wk->hit_wall = 0;
            info = EatMgr.getEffInfo(EAT_EFFECT_TYPE_WATER);
            if (info) {
                if (info->splash_file != 0xD6 || info->splash_no != 1) {
                    EstSet(NULL, -1, &em->pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
                }
                wk->est_id = info->mine_file;
                wk->est_no = info->mine_no;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
            } else {
                EstSet(NULL, -1, &em->pos, NULL, (u32)0, 0x3A, 0, 0, NULL, NULL);
                wk->est_id = 0;
                wk->est_no = 0x39;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
                wk->est_no = 0x39;
                wk->est_id = 0;
            }
            wk->se_type = 1;
            wk->se_no = 0x17;
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            em->r_no[0] = R0_MOVE;
            em->r_no[1] = R1_WATER;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            wk->est_id = 0;
            wk->est_no = 0x36;
            wk->se_type = 1;
            wk->se_no = 0x14;
            em->r_no[0] = R0_MOVE;
            em->r_no[1] = R1_STICK;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            SndCall(2, 0x14, &em->pos, 0, 0, em);
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
        }
    } else {
        float water;
        if (GetWaterHeight(em->pos, &water) && em->pos.y <= water) {
            em->pos.y = water;
            info = EatMgr.getEffInfo(EAT_EFFECT_TYPE_WATER);
            if (info) {
                if (info->splash_file != 0xD6 || info->splash_no != 1) {
                    EstSet(NULL, -1, &em->pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
                }
                wk->est_id = info->mine_file;
                wk->est_no = info->mine_no;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
            } else {
                EstSet(NULL, -1, &em->pos, NULL, (u32)0, 0x3A, 0, 0, NULL, NULL);
                wk->est_id = 0;
                wk->est_no = 0x39;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
                wk->est_no = 0x39;
                wk->est_id = 0;
            }
            wk->se_type = 1;
            wk->se_no = 0x17;
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            em->r_no[0] = R0_MOVE;
            em->r_no[1] = R1_WATER;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            PSVECSubtract(&em->pos, &em->old_pos, &d);
            em->ang.x = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
            em->ang.y = Vu0Atan2f(d.x, d.z);
            em->ang.z = 0.0f;
            RotMatrix(em->mat, em->ang);
            TransMatrix(em->mat, em->pos);
            em->partsWorldCalc();
        }
    }
}

static void r1_flyArrow(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec d;
    Vec cross;
    AtEffInfo* info;

    switch (em->r_no[2]) {
    case 0:
        EstSet(em, -1, NULL, NULL, 0, 0x4C, 0, wk->esp_no, em, NULL);
        wk->life_timer = 210;
        em->r_no[2]++;
    case 1:
        if (wk->life_timer) {
            wk->life_timer--;
        } else {
            if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                em->setLost();
            } else {
                em->setLost();
            }
            return;
        }
        break;
    }
    PSVECAdd(&em->pos, &wk->speed, &em->pos);
    if (checkHitEm(em)) {
        if (em->type == cEmMine::TYPE_BOMB_ARROW) {
            em->setBomb();
        }
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        return;
    }
    wk->hit_wall = 0;
    u32 attr = EatMgr.hitCheck(em->old_pos, em->pos, &cross, &wk->normal, 0, 0x404000);
    if (attr) {
        float water;
        if (attr & 0x40) {
            if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                em->setBomb();
            } else {
                em->setFall();
            }
            return;
        }
        wk->hit_wall = 1;
        em->pos = cross;
        info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)EatGetEffectType(attr));
        if (info) {
            if (info->flag & 1) {
                EstSet(NULL, -1, &em->pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
            }
            wk->est_id = info->mine_file;
            wk->est_no = info->mine_no;
            if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                wk->wall_effect |= 1;
                wk->est_id = info->rocket_file;
                wk->est_no = info->rocket_no;
            }
            if (info->flag & 1) {
                wk->se_type = 1;
                wk->se_no = 0x17;
                wk->hit_wall = 0;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                EffectEspDelete(0, wk->esp_no, em, NULL);
                EffectEspgenDelete(0, wk->esp_no, em);
                EffectEfmDelete(0, wk->esp_no, em);
                if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                    em->setBomb();
                } else {
                    em->setLost();
                }
            } else {
                wk->se_type = 1;
                wk->se_no = 0x14;
                SndCall(1, 0x50, &em->pos, 0, 0, em);
                if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                    em->setBomb();
                } else {
                    em->r_no[0] = R0_MOVE;
                    em->r_no[1] = R1_STICK;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
        } else if (GetWaterHeight(em->pos, &water) && em->pos.y <= water) {
            em->pos.y = water;
            info = EatMgr.getEffInfo(EAT_EFFECT_TYPE_WATER);
            if (info) {
                EstSet(NULL, -1, &em->pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
                wk->est_id = info->mine_file;
                wk->est_no = info->mine_no;
                if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                    wk->wall_effect |= 1;
                    wk->est_id = info->rocket_file;
                    wk->est_no = info->rocket_no;
                }
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
            } else {
                EstSet(NULL, -1, &em->pos, NULL, (u32)0, 0x3A, 0, 0, NULL, NULL);
                wk->est_id = 0;
                wk->est_no = 0x39;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
                wk->est_no = 0x39;
                wk->est_id = 0;
            }
            wk->se_type = 1;
            wk->se_no = 0x17;
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                em->setBomb();
            } else {
                em->setLost();
            }
        } else {
            wk->est_id = 0;
            wk->est_no = 0x36;
            wk->se_type = 1;
            wk->se_no = 0x14;
            if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                em->setBomb();
            } else {
                em->r_no[0] = R0_MOVE;
                em->r_no[1] = R1_STICK;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            SndCall(1, 0x50, &em->pos, 0, 0, em);
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
        }
    } else {
        float water;
        if (GetWaterHeight(em->pos, &water) && em->pos.y <= water) {
            em->pos.y = water;
            info = EatMgr.getEffInfo(EAT_EFFECT_TYPE_WATER);
            if (info) {
                EstSet(NULL, -1, &em->pos, NULL, info->splash_file, info->splash_no, 0, 0, NULL, NULL);
                wk->est_id = info->mine_file;
                wk->est_no = info->mine_no;
                if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                    wk->wall_effect |= 1;
                    wk->est_id = info->rocket_file;
                    wk->est_no = info->rocket_no;
                }
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
            } else {
                EstSet(NULL, -1, &em->pos, NULL, (u32)0, 0x3A, 0, 0, NULL, NULL);
                wk->est_id = 0;
                wk->est_no = 0x39;
                SndCall(5, 0x24, &em->pos, 0, 0, em);
                AddWaterPower(em->pos, 0.5f);
                wk->est_no = 0x39;
                wk->est_id = 0;
            }
            wk->se_type = 1;
            wk->se_no = 0x17;
            EffectEspDelete(0, wk->esp_no, em, NULL);
            EffectEspgenDelete(0, wk->esp_no, em);
            EffectEfmDelete(0, wk->esp_no, em);
            if (em->type == cEmMine::TYPE_BOMB_ARROW) {
                em->setBomb();
            } else {
                em->setLost();
            }
        } else {
            PSVECSubtract(&em->pos, &em->old_pos, &d);
            em->ang.x = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
            em->ang.y = Vu0Atan2f(d.x, d.z);
            em->ang.z = 0.0f;
            RotMatrix(em->mat, em->ang);
            TransMatrix(em->mat, em->pos);
            em->partsWorldCalc();
        }
    }
}

/* The explosion looks different at a wall and far from the camera. */
static void setWallEffect(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;

    if (wk->wall_effect & 1) {
        return;
    }
    if (em->type != cEmMine::TYPE_BOMB_ARROW) {
        return;
    }
    if (wk->hit_wall) {
        if (wk->normal.y > 0.98f) {
            cParts* parts = em->getPartsPtr(0);
            CAMERA* camera = &pG->camera;
            if (SquareDistance(&camera->pos, &parts->world) < 4000000.0f) {
                wk->est_id = 0;
                wk->est_no = 0x70;
            } else {
                wk->est_id = 0;
                wk->est_no = 0x71;
            }
        } else {
            Vec v;
            PSVECScale(&wk->normal, &v, 500.0f);
            PSVECAdd(&em->pos, &v, &em->pos);
            TransMatrix(em->mat, em->pos);
            wk->est_id = 0;
            wk->est_no = 0x72;
        }
    } else {
        wk->est_id = 0;
        wk->est_no = 0x72;
    }
}

/* The enemy that is nearest to the direction of the flight. */
static void searchTarget(cEmMine* em, u32 all)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec dir;
    Vec d;

    if (wk->target) {
        if (wk->target->hp > 0) {
            return;
        }
        wk->target = NULL;
    }
    VECNormalize(&wk->speed, &dir);
    float best = 0.0f;
    if (all) {
        best = -0.7f;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* target = EmMgr.fastAt(i);
        if (!target->isAlive()) {
            continue;
        }
        if (target->hp <= 0) {
            continue;
        }
        if (target->id < 0x10) {
            continue;
        }
        if (target->id >= EM_ID_OBJ) {
            continue;
        }
        if (!(target->be_flag & BE_TRANS)) {
            continue;
        }
        switch (target->id) {
        case 0x18:
        case 0x21:
        case 0x24:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x2E:
        case 0x3B:
        case 0x3D:
        case 0x3E:
            continue;
        }
        if (IsGanado(target->id) == 1 && target->type == 6) {
            continue;
        }
        if (all == 0 && SquareDistance(&em->pos, &target->pos) > 225000000.0f) {
            continue;
        }
        cParts* parts = target->getPartsPtr(0);
        PSVECSubtract(&parts->world, &em->pos, &d);
        if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
            wk->target = target;
            break;
        }
        VECNormalize(&d, &d);
        float dot = PSVECDotProduct(&dir, &d);
        if (dot < 0.0f) {
            continue;
        }
        if (dot < best) {
            continue;
        }
        if (EatMgr.hitCheck(em->pos, parts->world, NULL, NULL, 0, 0x404000)) {
            continue;
        }
        wk->target = target;
        best = dot;
    }
}

static void homing(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    cEm* target = wk->target;
    Vec v;
    Mtx mat;
    Vec dir;
    Vec d;
    Vec center;
    Vec ang;

    if (target == NULL) {
        return;
    }
    if (!(target->be_flag & BE_TRANS)) {
        wk->target = NULL;
        return;
    }
    if (target->hp <= 0) {
        wk->target = NULL;
        return;
    }
    cParts* parts = target->getPartsPtr(0);
    if (EatMgr.hitCheck(em->pos, parts->world, NULL, NULL, 0, 0x404000)) {
        wk->target = NULL;
        return;
    }
    if (SquareDistance(&parts->world, &em->pos) < 10000.0f) {
        return;
    }
    VECNormalize(&wk->speed, &dir);
    ang.x = -Vu0Atan2f(SQRTF(v.x * v.x + v.z * v.z), v.y);
    ang.y = Vu0Atan2f(v.x, v.z);
    ang.z = 0.0f;
    RotMatrix(mat, ang);
    TransMatrix(mat, em->pos);
    PSMTXInverse(mat, mat);
    PSMTXMultVec(mat, &parts->world, &v);
    center.x = 3000.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    float dist = SquareDistance(&v, &center);
    if (dist < 8410000.0f) {
        wk->target = NULL;
        return;
    }
    center.x = -3000.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    dist = SquareDistance(&v, &center);
    if (dist < 8410000.0f) {
        wk->target = NULL;
        return;
    }
    PSVECSubtract(&parts->world, &em->pos, &d);
    VECNormalize(&d, &d);
    float rad = acosf(PSVECDotProduct(&dir, &d));
    if (rad < RAD(0.1f)) {
        return;
    }
    if (rad > RAD(145.0f)) {
        return;
    }
    rad = Muku2(0.0f, rad, PI / 8);
    PSVECCrossProduct(&dir, &d, &v);
    PSMTXRotAxisRad(mat, &v, rad);
    PSMTXMultVecSR(mat, &wk->speed, &wk->speed);
}

static void r1_stick(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) {
            em->hp = 0;
        } else {
            em->hp = 1;
        }
        wk->life_timer = 90;
        wk->timer = 1;
        wk->flash_time = 17;
        em->r_no[2]++;
        break;
    case 1:
        if (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) {
        } else if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                wk->timer = wk->flash_time;
                wk->flash_time--;
                if (wk->flash_time < 5) {
                    wk->flash_time = 5;
                }
                EstSet(em, -1, NULL, NULL, 0, 0x37, 0, 0, em, NULL);
                Vec v;
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = -250.0f;
                PSMTXMultVec(em->mat, &v, &v);
                SndCall(1, 5, &v, 0, 0, em);
            }
        }
        if (wk->life_timer) {
            wk->life_timer--;
        } else {
            if (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) {
                em->setFall();
            } else {
                em->setBomb();
            }
            return;
        }
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

static void r1_water(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) {
            em->hp = 0;
        } else {
            em->hp = 1;
        }
        wk->life_timer = 90;
        em->be_flag &= ~BE_TRANS;
        em->r_no[2]++;
        break;
    case 1:
        if (wk->life_timer == 0) {
            em->setBomb();
            return;
        }
        wk->life_timer--;
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* It sticks to a part of its parent. */
static void r1_parent(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    cEm* parent = wk->parent;

    if (!parent->isAlive()) {
        wk->parent = NULL;
        parent = NULL;
    }
    if (parent == NULL) {
        em->setLost();
    }
    switch (em->r_no[2]) {
    case 0:
        if (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) {
            em->hp = 0;
        } else {
            em->hp = 1;
        }
        wk->life_timer = 90;
        wk->timer = 1;
        wk->flash_time = 17;
        em->r_no[2]++;
        break;
    case 1:
        if (wk->timer && em->type != cEmMine::TYPE_ARROW && em->type != cEmMine::TYPE_BOMB_ARROW) {
            wk->timer--;
            if (wk->timer == 0) {
                wk->timer = wk->flash_time;
                wk->flash_time--;
                if (wk->flash_time < 5) {
                    wk->flash_time = 5;
                }
                EstSet(em, -1, NULL, NULL, 0, 0x37, 0, 0, em, NULL);
                Vec v;
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = -250.0f;
                PSMTXMultVec(em->mat, &v, &v);
                SndCall(1, 5, &v, 0, 0, em);
            }
        }
        if (!(parent->be_flag & BE_TRANS)) {
            wk->life_timer = 0;
        }
        if (wk->life_timer) {
            wk->life_timer--;
        } else {
            if (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) {
                em->setFall();
            } else {
                em->setBomb();
            }
            return;
        }
        break;
    }
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    if (parent && parent->parts) {
        Mtx mat;
        PSMTXConcat(parent->getPartsPtr(wk->parent_parts)->mat, em->mat, mat);
        MtxNormalize(mat)
        PSMTXCopy(mat, em->mat);
    }
    em->partsMatCalc();
    em->partsWorldCalc();
    if (parent && parent->hp <= 0) {
        if (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) {
            if (wk->life_timer > 30) {
                wk->life_timer = 30;
            }
        } else {
            em->setBomb();
        }
    }
}

static void r1_bombWait(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec v;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 4;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->pos.x = em->mat[3][0];
            em->pos.y = em->mat[3][1];
            em->pos.z = em->mat[3][2];
            em->hp = 0;
            if (wk->hit_wall) {
                PSVECScale(&wk->normal, &v, 1000.0f);
                PSVECAdd(&em->pos, &v, &em->pos);
                TransMatrix(em->mat, em->pos);
            }
            wk->hit_wall = 0;
            em->setBomb();
        }
        break;
    }
}

static void r1_bomb(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec v;
    float r;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        wk->timer = 2;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->hp = 0;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -250.0f;
            PSMTXMultVec(em->mat, &v, &v);
            switch (wk->level) {
            case 0:
                r = 2000.0f;
                break;
            case 1:
                r = 4000.0f;
                break;
            default:
                r = 6000.0f;
                break;
            }
            PlWepHitCheck2(NULL, &v, &v, WEP_HAND_GRE, 0, r);
            em->setLost();
        }
        break;
    }
}

static void r1_bombWaitArrow(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec v;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 4;
        em->r_no[2]++;
    case 1:
        em->pos.x = em->mat[3][0];
        em->pos.y = em->mat[3][1];
        em->pos.z = em->mat[3][2];
        em->hp = 0;
        if (wk->hit_wall) {
            PSVECScale(&wk->normal, &v, 1000.0f);
            PSVECAdd(&em->pos, &v, &em->pos);
            TransMatrix(em->mat, em->pos);
        }
        wk->hit_wall = 0;
        em->setBomb();
        break;
    }
}

static void r1_bombArrow(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec v;
    float r;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        wk->timer = 2;
        em->r_no[2]++;
    case 1:
        em->hp = 0;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -250.0f;
        PSMTXMultVec(em->mat, &v, &v);
        switch (wk->level) {
        case 0:
            r = 2000.0f;
            break;
        case 1:
            r = 4000.0f;
            break;
        default:
            r = 6000.0f;
            break;
        }
        if (em->type == cEmMine::TYPE_BOMB_ARROW) {
            r = 4000.0f;
        }
        PlWepHitCheck2(NULL, &v, &v, WEP_HAND_GRE, 0, r);
        em->setLost();
        break;
    }
}

static void r1_fall(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;
    Vec base[4] = {
        { 0.0f, 0.0f, 600.0f },
        { 0.0f, 0.0f, -600.0f },
        { 300.0f, 0.0f, 0.0f },
    };
    EM_MINE_POINT point[3];
    EM_MINE_POINT* p;
    EM_MINE_POINT* next;
    Vec x;
    Vec y;
    Vec z;
    Vec d;
    u32 i;
    u32 j;
    float length;

    em->hp = 0;
    em->setStatus(EM_STATUS_1);
    float ground = EatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) + 50.0f;
    for (i = 0; i < 3; i++) {
        p = &point[i];
        p->speed.x = wk->fall_speed[i].x;
        p->speed.y = wk->fall_speed[i].y;
        p->speed.z = wk->fall_speed[i].z;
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
        em->setLost();
    }
    em->partsWorldCalc();
    if (wk->in_water == 0) {
        if (CheckInWater(em, 0)) {
            SndCall(6, 0x17, &em->pos, 0, 0, em);
            wk->in_water = 1;
        }
    }
}

static void r1_lost(cEmMine* em)
{
    EM_MINE_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        EffectEspDelete(0, wk->esp_no, em, NULL);
        EffectEspgenDelete(0, wk->esp_no, em);
        EffectEfmDelete(0, wk->esp_no, em);
        em->r_no[2]++;
        EmMgr.destroy(em);
        break;
    }
}

void cEmMine::setParent(cEm* em, u32 parts_no)
{
    EM_MINE_WORK* p = &wk;

    p->parent = em;
    p->parent_parts = parts_no;
    setRno(1, R1_PARENT, 0, 0);
}

void cEmMine::setLost()
{
    be_flag &= ~BE_TRANS;
    hp = 0;
    setRno(1, R1_LOST, 0, 0);
}

void cEmMine::setBomb()
{
    EM_MINE_WORK* p = &wk;
    Vec v;

    hp = 0;
    if (type != TYPE_BOMB_ARROW && p->hit_wall) {
        setRno(1, R1_BOMB_WAIT, 0, 0);
        return;
    }
    setWallEffect(this);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = -250.0f;
    PSMTXMultVec(mat, &v, &v);
    pos.x = mat[3][0];
    pos.y = mat[3][1];
    pos.z = mat[3][2];
    EstSet(NULL, -1, &pos, NULL, p->est_id, p->est_no, 0, 0, NULL, NULL);
    if (type == TYPE_BOMB_ARROW && p->est_id == 0 && p->est_no == 0x15) {
        EstSet(NULL, -1, &pos, NULL, (u32)0, 0x28, 0, 0, NULL, NULL);
    }
    SndCall(p->se_type, p->se_no, &v, 0, 0, this);
    AddWaterPower(pos, 1.0f);
    EffectEspDelete(0, p->esp_no, this, NULL);
    EffectEspgenDelete(0, p->esp_no, this);
    EffectEfmDelete(0, p->esp_no, this);
    pG->status_flag[0] |= 0x800000;
    pG->status_flag[1] |= 0x20000000;
    pG->sound_pos = v;
    pG->sound_kind = 1;
    setLost();
    if (type == TYPE_BOMB_ARROW) {
        r_no[0] = R0_MOVE;
        r_no[1] = R1_BOMB_ARROW;
        r_no[2] = 0;
        r_no[3] = 0;
    } else {
        /* FAKE: the state in a variable of its own; written directly the two constants change places */
        u8 no = 6;
        setRno(1, no, 0, 0);
    }
}

void cEmMine::setFall()
{
    EM_MINE_WORK* p = &wk;

    motion.data = NULL;
    for (u32 i = 0; i < 3; i++) {
        p->fall_speed[i].x = fRand1_1() * 10.0f;
        p->fall_speed[i].y = fRand1_1() * 10.0f + 50.0f;
        p->fall_speed[i].z = fRand1_1() * 10.0f;
    }
    p->parent = NULL;
    p->old_parent = NULL;
    hp = 0;
    p->gravity = 15.0f;
    p->in_water = 0;
    pos.x = mat[3][0];
    pos.y = mat[3][1];
    pos.z = mat[3][2];
    Matrix2AxisAngle(mat, ang);
    setRno(1, R1_FALL, 0, 0);
}

/* 1: it has hit somebody on its way and sticks to him */
static int checkHitEm(cEmMine* em)
{
    tagTARGET_WK target;
    Vec a;
    Vec b;
    Mtx mat;
    Vec v;
    u32 num;
    u8 kind = (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) ? WEP_KLAUSER_BOW : WEP_MINE;

    if (GetWepTargetList2(&em->old_pos, &em->pos, &target, 1, &a, &b, num, kind, 0)) {
        cEm* parent = target.em;
        YARARE_INFO* yarare = target.yarare;
        cDmgInfo* dmg_info = &parent->dmg_info;
        if (em->type != cEmMine::TYPE_BOMB_ARROW) {
            dmg_info->set(0, 2, kind, em->old_pos, yarare->dist2, yarare);
        }
        u32 parts_no = 0;
        if (yarare->flag & 0x4000) {
            parts_no = yarare->parts_no ? yarare->parts_no - 1 : 0;
            PSMTXInverse(parent->getPartsPtr(parts_no)->mat, mat);
            PSMTXMultVec(mat, &yarare->hit_pos, &em->pos);
            VECNormalize(&em->pos, &v);
            PSVECScale(&v, &v, -50.0f);
            PSVECAdd(&em->pos, &v, &em->pos);
            switch (parent->id) {
            default: {
                float len = SQRTF(em->pos.x * em->pos.x + em->pos.z * em->pos.z);
                em->ang.x = -Vu0Atan2f(-em->pos.y, len);
                em->ang.y = Vu0Atan2f(-em->pos.x, -em->pos.z);
                em->ang.z = 0.0f;
                break;
            }
            case 0x3E:
            case 0x50:
            case 0x51:
            case 0x53:
            case 0x54:
            case 0x55:
            case 0x56:
            case 0x57:
            case 0x58:
            case 0x59:
            case 0x5A:
            case 0x5B:
            case 0x5C:
            case 0x5D:
            case 0x5E:
            case 0x60:
            case 0x61:
                Vec from;
                Vec to;
                from.x = 0.0f;
                from.y = 0.0f;
                from.z = 0.0f;
                to.x = 0.0f;
                to.y = 0.0f;
                to.z = 1.0f;
                PSMTXMultVec(em->mat, &from, &from);
                PSMTXMultVec(em->mat, &to, &to);
                PSMTXMultVec(mat, &from, &from);
                PSMTXMultVec(mat, &to, &to);
                PSVECSubtract(&to, &from, &v);
                em->ang.x = -Vu0Atan2f(v.y, SQRTF(v.x * v.x + v.z * v.z));
                em->ang.y = Vu0Atan2f(v.x, v.z);
                em->ang.z = 0.0f;
                break;
            }
        } else {
            em->pos.x = 0.0f;
            em->pos.y = 0.0f;
            em->pos.z = 0.0f;
            em->ang.x = 0.0f;
            em->ang.y = 0.0f;
            em->ang.z = 0.0f;
        }
        em->sca.x = 2.0f;
        em->sca.y = 2.0f;
        em->sca.z = 2.0f;
        switch (parent->id) {
        default:
            if (em->type == cEmMine::TYPE_ARROW || em->type == cEmMine::TYPE_BOMB_ARROW) {
                SndCall(1, 0x54, &em->pos, 0, 0, em);
            }
            break;
        case 0x2A:
        case 0x3E:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5A:
        case 0x5B:
        case 0x5C:
        case 0x5D:
        case 0x5E:
        case 0x5F:
        case 0x60:
        case 0x61:
            SndCall(1, 0x50, &em->pos, 0, 0, em);
            break;
        }
        em->setParent(parent, parts_no);
        r1_parent(em);
        return 1;
    }
    return 0;
}
