#include "new.h"
#include "obj16.h"
#include "ctrl12.h"
#include "eff_sys.h"
#include "em.h"
#include "em_atck.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"

static void Obj16_Wait(cObj16* obj);
static void Obj16_Normal(cObj16* obj);
static void Obj16_Atk(cObj16* obj);
static void Obj16_Critical(cObj16* obj);
static void Obj16_Damage(cObj16* obj);
static void Obj16_LostJpn(cObj16* obj);
static void Obj16_MatCalc(cObj16* obj);
static int Obj16_AtkCk(cObj16* obj, u32 kind, int parts_no);
static void Obj16_PlKill(cObj16* obj);
static void Obj16_NeckMove(cObj16* obj);
static void Obj16_PlDamage(cPlayer* pl);

static void (*Obj16_move_tbl[])(cObj16*) = {
    Obj16_Wait,
    Obj16_Normal,
    Obj16_Atk,
    Obj16_Critical,
    Obj16_Damage,
    Obj16_LostJpn,
};

/* Its hits, by kind: the two blows, the touch, the bite that kills */
static ATK_INFO Obj16_atk_tbl[] = {
    { 500.0f, 8, 800, 0, 10 },
    { 500.0f, 8, 800, 0, 10 },
    { 500.0f, 8, 500, 0, 10 },
    { 800.0f, 8, 9999, 0, 10 },
};

/* How small it becomes in Japan */
static f32 Obj16_jpn_scale2 = 0.8f;
static f32 Obj16_jpn_scale = 0.5f;

/* An effect that hangs on it */
#define OBJ16_EST(file, no, flag, id) EstSet(obj, -1, NULL, NULL, file, no, flag, id, obj, NULL)

/* The voice of its enemy */
#define EM_SE(no) SndCall(8, no, &wk->em->pos, wk->em->id, 0, NULL)

#define EFF_DELETE(id)                      \
    EffectEspDelete(0, id, obj, NULL);      \
    EffectEspgenDelete(0, id, obj);         \
    EffectEfmDelete(0, id, obj)

cObj* SetObj16(u32 model, u32 tpl, cEm* em, cEm* parent, u32 parts_no, u32 type, tagVec* pos, tagVec* ang)
{
    cObj16* obj;
    OBJ16_WORK* wk;

    if (em == NULL) {
        return NULL;
    }
    if (em->parts == NULL) {
        return NULL;
    }
    if (parent == NULL) {
        return NULL;
    }
    if (parent->parts == NULL) {
        return NULL;
    }
    obj = (cObj16*)ObjMgr.createBack(cObjMgr::ID_OBJ16);
    if (obj == NULL) {
        return NULL;
    }
    wk = &obj->wk;
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->atari_info.off();
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 2);
    obj->field_0x11d = type;
    if (pos) {
        obj->pos = *pos;
    } else {
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
    }
    if (ang) {
        obj->ang = *ang;
    } else {
        obj->ang.x = 0.0f;
        obj->ang.y = 0.0f;
        obj->ang.z = 0.0f;
    }
    obj->old_pos = obj->pos;
    obj->sca.x = 0.0f;
    obj->sca.y = 0.0f;
    obj->sca.z = 0.0f;
    wk->scale.x = 1.0f;
    wk->scale.y = 1.0f;
    wk->scale.z = 1.0f;
    wk->ctrl = GetCtrlCtrl12();
    wk->eff_id = 0x3D;
    wk->eff_id2 = 0x3E;
    wk->em = em;
    wk->parent = parent;
    wk->parts_no = parts_no;
    wk->voice_wait = 60;
    wk->voice = 0;
    wk->lost_wait = 150;
    wk->die_eff_wait = 0;
    wk->eff_wait = (Rnd() & 3) + 9;
    wk->field_0x72 = 0;
    wk->motion[0] = NULL;
    wk->motion[1] = NULL;
    wk->motion[2] = NULL;
    wk->motion[4] = NULL;
    wk->motion[5] = NULL;
    wk->motion[6] = NULL;
    wk->motion[7] = NULL;
    wk->motion[8] = NULL;
    wk->motion[9] = NULL;
    wk->motion[10] = NULL;
    wk->pl_motion = NULL;
    wk->pl_seq = NULL;
    wk->motion[3] = NULL;
    wk->field_0x6c = 0;
    wk->field_0x73 = 0;
    wk->field_0x74 = 0;
    wk->neck_ang = 0.0f;
    wk->open = 0;
    wk->atk_hit = 0;
    wk->field_0x76 = 60;
    Obj16_MatCalc(obj);
    wk->field_0x28 = 0;
    obj->setRno(1, 0, 0, 0);
    if (obj->field_0x11d == 3 || obj->field_0x11d == 13) {
        obj->motion.state |= 0x80000;
    }
    if (em->be_flag & 0x800) {
        obj->setNoSuspend(1);
    } else {
        obj->setNoSuspend(0);
    }
    return obj;
}

void cObj16::move()
{
    cObj16* obj = this;
    OBJ16_WORK* wk = &obj->wk;

    if (wk->em && !wk->em->isAlive()) {
        EFF_DELETE(wk->eff_id);
        EFF_DELETE(wk->eff_id2);
        ObjMgr.destroy(obj);
        return;
    }
    if (wk->parent && !wk->parent->isAlive()) {
        EFF_DELETE(wk->eff_id);
        EFF_DELETE(wk->eff_id2);
        ObjMgr.destroy(obj);
        return;
    }
    if (wk->atk_wait) {
        wk->atk_wait--;
    }
    switch (obj->field_0x11d) {
    case 8:
    case 9:
    case 10:
    case 17:
        break;
    default:
        if (wk->flag & 1) {
            if (wk->lost_wait) {
                wk->lost_wait--;
            }
        }
        break;
    }
    if (wk->em) {
        int live;

        switch (obj->field_0x11d) {
        case 6:
        case 8:
        case 9:
        case 10:
        case 17:
            break;
        default:
            if (!(wk->flag & 1)) {
                if (wk->em->hp > 0) {
                    wk->lost_wait = 90;
                }
            }
            break;
        }
        live = wk->lost_wait != 0;
        switch (obj->field_0x11d) {
        case 6:
        case 8:
        case 9:
        case 10:
        case 17:
            break;
        default:
            if (!(wk->flag & 1)) {
                if (wk->em->hp > 0) {
                    live = 1;
                }
            }
            break;
        }
        if (live) {
            if (isEffJpn() && wk->flag & 2) {
                obj->sca.x *= 0.9f;
                if (obj->field_0x11d == 2) {
                    if (obj->sca.x < Obj16_jpn_scale2) {
                        obj->sca.x = Obj16_jpn_scale2;
                    }
                } else {
                    if (obj->sca.x < Obj16_jpn_scale) {
                        obj->sca.x = Obj16_jpn_scale;
                    }
                }
                obj->sca.y = obj->sca.z = obj->sca.x;
            } else {
                obj->sca.x = obj->sca.x * 0.9f + wk->scale.x * 0.1f;
                obj->sca.y = obj->sca.y * 0.9f + wk->scale.y * 0.1f;
                obj->sca.z = obj->sca.z * 0.9f + wk->scale.z * 0.1f;
            }
        } else {
            obj->sca.x *= 0.9f;
            obj->sca.y = obj->sca.z = obj->sca.x;
            obj->field_0x188 *= 0.85f;
            if (obj->field_0x188 <= 0.01f) {
                obj->field_0x188 = 0.0f;
                EFF_DELETE(wk->eff_id);
                EFF_DELETE(wk->eff_id2);
                ObjMgr.destroy(obj);
                return;
            }
        }
    }
    if (wk->field_0x76) {
        wk->field_0x76--;
    }
    if (wk->parent) {
        if (obj->field_0x11d == 1) {
            if (((cObj16*)wk->parent)->wk.open) {
                wk->scale.x = 0.5f;
                wk->scale.y = 0.5f;
                wk->scale.z = 0.5f;
            } else {
                wk->scale.x = 1.0f;
                wk->scale.y = 1.0f;
                wk->scale.z = 1.0f;
            }
        }
    }
    wk->atk_enable = 0;
    Obj16_move_tbl[obj->r_no[1]](obj);
    if (wk->em) {
        switch (obj->field_0x11d) {
        case 2:
        case 3:
            if (wk->em->hp > 0) {
                if (wk->voice_wait) {
                    wk->voice_wait--;
                } else {
                    wk->voice_wait = 29;
                    wk->voice = EM_SE(0x13);
                }
            } else {
                SndStop(wk->voice, 0);
            }
            break;
        }
    }
    if (wk->em) {
        switch (obj->field_0x11d) {
        case 2:
        case 3:
            if (wk->die_eff_wait && --wk->die_eff_wait == 0) {
                wk->die_eff_wait = 2;
                if (obj->be_flag & 0x800) {
                    OBJ16_EST(0x10, 0x2E, 1, 0);
                } else {
                    OBJ16_EST(0x10, 0x2E, 0, 0);
                }
            }
            break;
        case 11:
        case 13:
            if (wk->die_eff_wait && --wk->die_eff_wait == 0) {
                wk->die_eff_wait = 2;
                if (obj->be_flag & 0x800) {
                    OBJ16_EST(0x31, 0x16, 1, 0);
                } else {
                    OBJ16_EST(0x31, 0x16, 0, 0);
                }
            }
            break;
        }
    }
    switch (obj->field_0x11d) {
    case 1:
        if (wk->eff_wait && --wk->eff_wait == 0) {
            wk->eff_wait = (Rnd() & 3) + 15;
            if (obj->be_flag & 0x800) {
                OBJ16_EST(0x10, 0x4, 1, 0);
            } else {
                OBJ16_EST(0x10, 0x4, 0, 0);
            }
        }
        break;
    case 12:
        if (wk->eff_wait && --wk->eff_wait == 0) {
            wk->eff_wait = (Rnd() & 3) + 15;
            if (obj->be_flag & 0x800) {
                OBJ16_EST(0x31, 0x10, 1, 0);
            } else {
                OBJ16_EST(0x31, 0x10, 0, 0);
            }
        }
        break;
    case 2:
        if (wk->open) {
            if (wk->eff_wait && --wk->eff_wait == 0) {
                wk->eff_wait = 3;
                OBJ16_EST(0x10, 0x52, 0, 0);
            }
        }
        break;
    case 13:
        if (wk->open) {
            if (wk->eff_wait && --wk->eff_wait == 0) {
                wk->eff_wait = 3;
                OBJ16_EST(0x31, 0x18, 0, 0);
            }
        }
        break;
    case 5:
        if (wk->eff_wait && --wk->eff_wait == 0) {
            wk->eff_wait = (Rnd() & 3) + 15;
            if (obj->be_flag & 0x800) {
                OBJ16_EST(0x1A, 0xE, 1, 0);
            } else {
                OBJ16_EST(0x1A, 0xE, 0, 0);
            }
        }
        break;
    case 6:
        if (wk->eff_wait && --wk->eff_wait == 0) {
            wk->eff_wait = (Rnd() & 3) + 9;
            if (obj->be_flag & 0x800) {
                OBJ16_EST(0x1A, 0xF, 1, 0);
            } else {
                OBJ16_EST(0x1A, 0xF, 0, 0);
            }
        }
        break;
    }
    if (wk->em) {
        if (wk->em->be_flag & 0x800) {
            obj->setNoSuspend(1);
        } else {
            obj->setNoSuspend(0);
        }
    }
    if (STA_CK(STATUS_FLAG_25)) {
        obj->light_info.flag = 4;
        obj->field_0x156 = 0;
    } else {
        obj->light_info.flag = 2;
        obj->field_0x156 = 1;
    }
}

static void Obj16_Wait(cObj16* obj)
{
    if (obj->motion.data) {
        MotionMove(obj, NULL);
    }
    Obj16_MatCalc(obj);
}

static void Obj16_Normal(cObj16* obj)
{
    OBJ16_WORK* wk = &obj->wk;
    int atk = 0;

    wk->atk_enable = 1;
    wk->atk_hit = 0;
    switch (obj->r_no[2]) {
    case 0:
        if (wk->open) {
            MotionSetCore(obj, &obj->motion, wk->motion[2], NULL, 3, 4, Rnd() % 15);
        } else {
            if (Rnd() & 1) {
                MotionSetCore(obj, &obj->motion, wk->motion[0], NULL, 3, 4, 0);
            } else {
                MotionSetCore(obj, &obj->motion, wk->motion[1], NULL, 3, 4, 0);
            }
        }
        wk->timer = Rnd() % 5 + 15;
        obj->r_no[2]++;
    case 1:
        if (MotionMove(obj, NULL)) {
            if (obj->field_0x11d == 4) {
                break;
            }
            if (obj->field_0x11d == 3 || obj->field_0x11d == 13) {
                obj->r_no[2] = 0;
                break;
            }
            if (obj->field_0x11d == 2 || obj->field_0x11d == 11 || obj->field_0x11d == 14) {
                cParts* parts = obj->getPartsPtr(0);
                f32 dist = SquareDistance(&parts->world, &pPL->pos);

                if (wk->open) {
                    if ((Rnd() & 3) == 0 && dist > 7000.0f * 7000.0f) {
                        obj->r_no[2] = 2;
                        break;
                    }
                } else {
                    if ((Rnd() & 3) == 0 || dist < 5000.0f * 5000.0f) {
                        obj->r_no[2] = 4;
                        break;
                    }
                }
            } else {
                if ((Rnd() & 3) == 0) {
                    obj->r_no[2] = 0;
                    break;
                }
            }
        }
        if (obj->field_0x11d == 2 && wk->open) {
            atk = 1;
            if (wk->timer) {
                wk->timer--;
            } else {
                wk->timer = Rnd() % 5 + 15;
                EM_SE(0x10);
            }
        }
        if (obj->field_0x11d == 11 && wk->open) {
            atk = 1;
            if (wk->timer) {
                wk->timer--;
            } else {
                wk->timer = Rnd() % 5 + 15;
                EM_SE(0x21);
            }
        }
        break;
    case 2:
        MotionSetCore(obj, &obj->motion, wk->motion[10], NULL, 3, 0, 0);
        if (obj->field_0x11d == 2) {
            OBJ16_EST(0x10, 0x53, 0, 0);
            EFF_DELETE(wk->eff_id2);
        }
        if (obj->field_0x11d == 11) {
            OBJ16_EST(0x31, 0x19, 0, 0);
            EFF_DELETE(wk->eff_id2);
        }
        wk->timer = 36;
        obj->r_no[2]++;
    case 3:
        if (wk->timer && --wk->timer == 0) {
            wk->open = 0;
        }
        if (MotionMove(obj, NULL)) {
            wk->open = 0;
            obj->r_no[2] = 0;
        }
        break;
    case 4:
        MotionSetCore(obj, &obj->motion, wk->motion[9], NULL, 3, 0, 0);
        if (obj->field_0x11d == 2) {
            OBJ16_EST(0x10, 0xA, 0, 0);
            OBJ16_EST(0x10, 0x51, 0, wk->eff_id2);
            wk->eff_wait = 3;
        }
        if (obj->field_0x11d == 11) {
            OBJ16_EST(0x31, 0xC, 0, 0);
            OBJ16_EST(0x31, 0x17, 0, wk->eff_id2);
            wk->eff_wait = 3;
        }
        wk->timer = 20;
        obj->r_no[2]++;
    case 5:
        if (wk->timer && --wk->timer == 0) {
            wk->open = 1;
        }
        if (MotionMove(obj, NULL)) {
            obj->r_no[2] = 0;
        }
        break;
    }
    Obj16_MatCalc(obj);
    if (atk) {
        Obj16_AtkCk(obj, 2, 0x10);
        Obj16_AtkCk(obj, 2, 0x11);
        Obj16_AtkCk(obj, 2, 0x12);
        Obj16_AtkCk(obj, 2, 0x13);
        Obj16_AtkCk(obj, 2, 0x14);
        Obj16_AtkCk(obj, 2, 0x15);
    }
}

/* A blow; r_no[3]: from which side */
static void Obj16_Atk(cObj16* obj)
{
    OBJ16_WORK* wk = &obj->wk;
    int atk;

    if (obj->r_no[2] == 0 && wk->open) {
        obj->r_no[2] = 2;
    }
    wk->atk_hit = 0;
    atk = 0;
    switch (obj->r_no[2]) {
    case 0:
        MotionSetCore(obj, &obj->motion, wk->motion[9], NULL, 10, 0, 0);
        if (obj->field_0x11d == 2) {
            OBJ16_EST(0x10, 0xA, 0, 0);
            OBJ16_EST(0x10, 0x51, 0, wk->eff_id2);
            wk->eff_wait = 3;
        }
        if (obj->field_0x11d == 11) {
            OBJ16_EST(0x31, 0xC, 0, 0);
            OBJ16_EST(0x31, 0x17, 0, wk->eff_id2);
            wk->eff_wait = 3;
        }
        obj->r_no[2]++;
    case 1:
        if (MotionMove(obj, NULL)) {
            wk->open = 1;
            obj->r_no[2]++;
        }
        break;
    case 2:
        if ((Rnd() & 1) || obj->r_no[3]) {
            MotionSetCore(obj, &obj->motion, wk->motion[3], NULL, 10, 0, 0);
            wk->timer = 34;
            wk->timer2 = 8;
            obj->r_no[3] = 0;
            if (obj->field_0x11d == 2) {
                OBJ16_EST(0x10, 0x6C, 0, 0);
            }
            if (obj->field_0x11d == 11) {
                OBJ16_EST(0x31, 0x1C, 0, 0);
            }
        } else {
            MotionSetCore(obj, &obj->motion, wk->motion[4], NULL, 3, 0, 0);
            wk->timer = 28;
            wk->timer2 = 6;
            obj->r_no[3] = 1;
            if (obj->field_0x11d == 2) {
                OBJ16_EST(0x10, 0x6F, 0, 0);
            }
            if (obj->field_0x11d == 11) {
                OBJ16_EST(0x31, 0x1F, 0, 0);
            }
        }
        if (obj->field_0x11d == 2) {
            EM_SE(0x9);
        }
        if (obj->field_0x11d == 11) {
            EM_SE(0x1E);
        }
        obj->r_no[2]++;
    case 3:
        if (MotionMove(obj, NULL)) {
            obj->setRno(1, 1, 0, 0);
        } else {
            if (wk->timer) {
                if (--wk->timer == 0) {
                    if (obj->field_0x11d == 2) {
                        EM_SE(0xA);
                    }
                    if (obj->field_0x11d == 11) {
                        EM_SE(0x1F);
                    }
                }
            } else if (wk->timer2) {
                wk->timer2--;
                atk = 1;
            }
            if (obj->motion.field_0xd4 > 44.7f && obj->motion.field_0xd4 < 45.3f) {
                if (obj->field_0x11d == 2) {
                    EM_SE(0xF);
                }
                if (obj->field_0x11d == 11) {
                    EM_SE(0x20);
                }
            }
        }
        break;
    }
    Obj16_MatCalc(obj);
    if (atk) {
        int kind = obj->r_no[3] != 0;

        Obj16_AtkCk(obj, kind, 0x10);
        Obj16_AtkCk(obj, kind, 0x11);
        Obj16_AtkCk(obj, kind, 0x12);
        Obj16_AtkCk(obj, kind, 0x13);
        Obj16_AtkCk(obj, kind, 0x14);
        Obj16_AtkCk(obj, kind, 0x15);
    }
}

/* It bites off a head. */
static void Obj16_Critical(cObj16* obj)
{
    OBJ16_WORK* wk = &obj->wk;
    int atk = 0;

    wk->atk_hit = 0;
    switch (obj->r_no[2]) {
    case 0:
        MotionSetCore(obj, &obj->motion, wk->motion[9], NULL, 3, 0, 0);
        if (obj->field_0x11d == 3) {
            OBJ16_EST(0x10, 0x5F, 0, 0);
            EM_SE(0x9);
        }
        if (obj->field_0x11d == 13) {
            OBJ16_EST(0x31, 0x1B, 0, 0);
            EM_SE(0x28);
        }
        wk->timer = 0;
        obj->r_no[2]++;
    case 1:
        if (MotionMove(obj, NULL)) {
            obj->r_no[2]++;
        }
        break;
    case 2: {
        Vec pos;
        Vec target;

        pos.x = obj->field_0x10[3][0];
        pos.y = obj->field_0x10[3][1];
        pos.z = obj->field_0x10[3][2];
        target = pPL->getPartsPtr(3)->world;
        if (pSUB && wk->parent) {
            f32 pl_dist = SQRTF(SquareDistance(&wk->parent->pos, &pPL->pos));
            f32 sub_dist = SQRTF(SquareDistance(&wk->parent->pos, &pSUB->pos));

            if (pl_dist > sub_dist + 3000.0f) {
                target = pSUB->getPartsPtr(3)->world;
            }
        }
        if (pos.y - target.y > 500.0f) {
            MotionSetCore(obj, &obj->motion, wk->motion[6], NULL, 0, 0, 0);
            wk->timer = 14;
        } else {
            f32 dist = (pos.x - target.x) * (pos.x - target.x) + (pos.z - target.z) * (pos.z - target.z);

            if (dist < 1200.0f * 1200.0f) {
                MotionSetCore(obj, &obj->motion, wk->motion[3], NULL, 0, 0, 0);
                wk->timer = 14;
            } else if (dist < 1800.0f * 1800.0f) {
                MotionSetCore(obj, &obj->motion, wk->motion[4], NULL, 0, 0, 0);
                wk->timer = 14;
            } else {
                MotionSetCore(obj, &obj->motion, wk->motion[5], NULL, 0, 0, 0);
                wk->timer = 14;
            }
        }
        if (obj->field_0x11d == 3) {
            OBJ16_EST(0x10, 0x5D, 0, 0);
            EM_SE(0xA);
        }
        if (obj->field_0x11d == 13) {
            OBJ16_EST(0x31, 0xB, 0, 0);
            EM_SE(0x29);
        }
        obj->r_no[2]++;
    }
    case 3:
        if (MotionMove(obj, NULL)) {
            obj->setRno(1, 1, 0, 0);
        } else {
            if (wk->timer) {
                wk->timer--;
                if (wk->timer == 0) {
                    atk = 1;
                }
            }
            if (obj->motion.field_0xd4 > 9.7f && obj->motion.field_0xd4 < 10.3f) {
                if (obj->field_0x11d == 3) {
                    EM_SE(0xAB);
                }
                if (obj->field_0x11d == 13) {
                    EM_SE(0x2B);
                }
            }
            if (obj->motion.field_0xd4 > 41.7f && obj->motion.field_0xd4 < 42.3f) {
                if (obj->field_0x11d == 3) {
                    EM_SE(0xF);
                }
                if (obj->field_0x11d == 13) {
                    EM_SE(0x2A);
                }
            }
        }
        break;
    }
    Obj16_MatCalc(obj);
    if (atk) {
        if (Obj16_AtkCk(obj, 3, 9)) {
            if (obj->field_0x11d == 3) {
                OBJ16_EST(0x10, 0x5E, 0, 0);
            }
            if (obj->field_0x11d == 13) {
                OBJ16_EST(0x31, 0xE, 0, 0);
            }
        }
    }
}

static void Obj16_Damage(cObj16* obj)
{
    OBJ16_WORK* wk = &obj->wk;

    switch (obj->r_no[2]) {
    case 0:
        if (wk->open) {
            MotionSetCore(obj, &obj->motion, wk->motion[8], NULL, 0, 0, 0);
        } else {
            MotionSetCore(obj, &obj->motion, wk->motion[7], NULL, 0, 0, 0);
        }
        if (obj->field_0x11d == 3 || obj->field_0x11d == 13) {
            wk->scale.x = 0.3f;
            wk->scale.y = 0.3f;
            wk->scale.z = 0.3f;
        }
        if (wk->em) {
            if (obj->field_0x11d == 2 || obj->field_0x11d == 3) {
                EM_SE(0x88);
            }
        }
        if (obj->field_0x11d == 3) {
            if (wk->parent) {
                EstSet(wk->parent, -1, NULL, NULL, 0x10, 0x86, 0, 0, wk->parent, NULL);
            }
        }
        wk->timer = 30;
        wk->timer2 = 0;
        obj->r_no[2]++;
    case 1:
        if (obj->field_0x11d == 3 || obj->field_0x11d == 13) {
            if (wk->timer && --wk->timer == 0) {
                wk->scale.x = 1.0f;
                wk->scale.y = 1.0f;
                wk->scale.z = 1.0f;
            }
        }
        if (obj->field_0x11d == 4 && wk->em) {
            if (wk->timer2) {
                wk->timer2--;
            } else {
                wk->timer2 = 29;
                wk->voice = EM_SE(0x13);
            }
        }
        if (MotionMove(obj, NULL)) {
            if (obj->field_0x11d == 4 && wk->em) {
                SndStop(wk->voice, 0);
            }
            if (wk->parent && wk->parent->hp > 0 && Rnd() % 10 >= 6 && obj->field_0x11d == 2) {
                obj->setRno(1, 2, 0, 0);
            } else {
                obj->setRno(1, 1, 0, 0);
            }
        }
        break;
    }
    Obj16_MatCalc(obj);
}

static void Obj16_LostJpn(cObj16* obj)
{
    OBJ16_WORK* wk = &obj->wk;

    switch (obj->r_no[2]) {
    case 0:
        if (Rnd() & 1) {
            MotionSetCore(obj, &obj->motion, wk->motion[0], NULL, 3, 4, 0);
        } else {
            MotionSetCore(obj, &obj->motion, wk->motion[1], NULL, 3, 4, 0);
        }
        obj->r_no[2]++;
    case 1:
        MotionMove(obj, NULL);
        break;
    }
    Obj16_MatCalc(obj);
}

void MotSetObj16(cObj* obj, u32 motion, u32 flag, u32 frame)
{
    if (obj) {
        MotionSetCore(obj, &obj->motion, (void*)motion, NULL, 10, flag, frame);
    }
}

/* Where it is: at the part of its parent. */
static void Obj16_MatCalc(cObj16* obj)
{
    OBJ16_WORK* wk = &obj->wk;

    if (wk->parent) {
        cParts* parts = wk->parent->getPartsPtr(wk->parts_no);
        RotMatrix(obj->field_0x10, obj->ang);
        TransMatrix(obj->field_0x10, obj->pos);
        ScaleMatrix(obj->field_0x10, obj->sca);
        PSMTXConcat(parts->field_0x10, obj->field_0x10, obj->field_0x10);
        obj->motion.state |= 0x40000000;
    } else {
        RotMatrix(obj->field_0x50, obj->ang);
        TransMatrix(obj->field_0x50, obj->pos);
        ScaleMatrix(obj->field_0x50, obj->sca);
        PSMTXCopy(obj->field_0x50, obj->field_0x10);
    }
    if (obj->motion.data == NULL) {
        obj->partsMatCalc();
    }
    Obj16_NeckMove(obj);
    obj->partsWorldCalc();
}

void cObj16::setScale(tagVec* scale)
{
    wk.scale = *scale;
}

void cObj16::setDieEff()
{
    wk.die_eff_wait = 3;
}

void cObj16::clearLostWait()
{
    wk.lost_wait = 0;
    wk.flag |= 1;
}

void cObj16::clearLostJpn()
{
    wk.flag |= 2;
    r_no[0] = 1;
    r_no[1] = 5;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObj16::setLostWait(int wait)
{
    wk.lost_wait = wait;
    wk.flag |= 1;
}

void cObj16::setMotData(u32 mot0, u32 mot1, u32 mot2, u32 mot3, u32 mot4, u32 mot5, u32 mot6, u32 mot7, u32 mot8, u32 mot9, u32 mot10)
{
    OBJ16_WORK* w = &wk;

    w->motion[0] = (void*)mot0;
    w->motion[1] = (void*)mot1;
    w->motion[2] = (void*)mot2;
    w->motion[3] = (void*)mot3;
    w->motion[4] = (void*)mot4;
    w->motion[5] = (void*)mot5;
    w->motion[6] = (void*)mot6;
    w->motion[7] = (void*)mot7;
    w->motion[8] = (void*)mot8;
    w->motion[9] = (void*)mot9;
    w->motion[10] = (void*)mot10;
    if (field_0x11d == 3 || field_0x11d == 13) {
        MotionSetCore(this, &motion, (void*)mot2, NULL, 0, 4, 0);
    } else {
        MotionSetCore(this, &motion, (void*)mot0, NULL, 0, 4, 0);
    }
    w->field_0x6c = 0;
    if (field_0x11d == 3) {
        EstSet(this, -1, NULL, NULL, 0x10, 0x5C, 0, w->eff_id, this, NULL);
        EstSet(this, -1, NULL, NULL, 0x10, 0x70, 0, w->eff_id2, this, NULL);
    }
    if (field_0x11d == 13) {
        EstSet(this, -1, NULL, NULL, 0x31, 0x1A, 0, w->eff_id, this, NULL);
        EstSet(this, -1, NULL, NULL, 0x31, 0xF, 0, w->eff_id2, this, NULL);
    }
    setRno(1, 1, 1, 0);
}

void cObj16::setPlDmgMot(u32 mot, u32 seq)
{
    OBJ16_WORK* w = &wk;

    w->pl_motion = (void*)mot;
    w->pl_seq = (void*)seq;
}

void cObj16::setAtk(u8 side)
{
    wk.atk_hit = 0;
    r_no[0] = 1;
    r_no[1] = 2;
    r_no[2] = 0;
    r_no[3] = side;
}

void cObj16::setCritical()
{
    wk.atk_hit = 0;
    r_no[0] = 1;
    r_no[1] = 3;
    r_no[2] = 0;
    r_no[3] = 0;
}

void cObj16::setDamage()
{
    r_no[0] = 1;
    r_no[1] = 4;
    r_no[2] = 0;
    r_no[3] = 0;
}

int cObj16::ckAtkEnable()
{
    return wk.atk_enable != 0;
}

/* Does this part hit the player or the partner? kind: 0 and 1 a blow, 2 a touch, 3 the bite */
static int Obj16_AtkCk(cObj16* obj, u32 kind, int parts_no)
{
    OBJ16_WORK* wk = &obj->wk;
    cEm* parent = wk->parent;
    cParts* parts;
    int hit;

    if (parent == NULL) {
        return 0;
    }
    if (parent->hp <= 0) {
        return 0;
    }
    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    if (wk->atk_wait && kind == 2) {
        return 0;
    }
    parts = obj->getPartsPtr(parts_no);
    Vec pl_pos;
    ATK_INFO atk;
    Vec pos;
    pos = parts->world;
    if (kind == 3) {
        pos.y -= 500.0f;
    }
    pl_pos = pPL->pos;
    pl_pos.y += 1600.0f;
    if (parent->pos.y + 2500.0f < pos.y) {
        return 0;
    }
    atk = Obj16_atk_tbl[kind];
    hit = EmAtkHitCk(&atk, &parts->world, &parts->world, 0);
    if (hit & 1) {
        switch (kind) {
        case 0:
        default:
            if (obj->field_0x11d == 2) {
                EmPlBloodSet2((cEm*)obj, &parts->world, 1, 0x10, 0x6D);
            }
            Ctrl12Set(wk->ctrl, (CTRL12_ID)9, 30);
            if (obj->field_0x11d == 2 && wk->em) {
                EM_SE(0x3E);
            }
            if (obj->field_0x11d == 11 && wk->em) {
                EM_SE(0x12);
            }
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (wk->pl_motion && pG->pl_life > 0 && wk->parent) {
                if (obj->field_0x11d == 2) {
                    EstSet(pPL, -1, NULL, NULL, 0x10, 0x74, 0, 0, pPL, NULL);
                }
                if (obj->field_0x11d == 11) {
                    EstSet(pPL, -1, NULL, NULL, 0x31, 9, 0, 0, pPL, NULL);
                }
                PlSetFace(1);
                SetPlDamage((cEm*)obj, Obj16_PlDamage);
                if (ABSF(Muku(&pPL->pos, &wk->parent->pos, pPL->ang.y, PI)) < PI / 2.0f) {
                    pPL->ang.y += Muku(&pPL->pos, &wk->parent->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 0;
                } else {
                    pPL->ang.y += Muku(&wk->parent->pos, &pPL->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 1;
                }
            } else {
                if (obj->field_0x11d == 2) {
                    OBJ16_EST(0x10, 0x73, 0, 0);
                }
                if (obj->field_0x11d == 11) {
                    OBJ16_EST(0x31, 8, 0, 0);
                }
            }
            break;
        case 1:
            if (obj->field_0x11d == 2) {
                EmPlBloodSet2((cEm*)obj, &parts->world, 1, 0x10, 0x6E);
            }
            Ctrl12Set(wk->ctrl, (CTRL12_ID)9, 30);
            if (obj->field_0x11d == 2 && wk->em) {
                EM_SE(0x3E);
            }
            if (obj->field_0x11d == 11 && wk->em) {
                EM_SE(0x12);
            }
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (obj->field_0x11d == 2) {
                OBJ16_EST(0x10, 0x73, 0, 0);
            }
            break;
        case 2:
            wk->atk_wait = 90;
            if (obj->field_0x11d == 2) {
                EmPlBloodSet2((cEm*)obj, &parts->world, 1, 0x10, 0x72);
            }
            if (obj->field_0x11d == 11) {
                EmPlBloodSet2((cEm*)obj, &parts->world, 1, 0x31, 7);
            }
            Ctrl12Set(wk->ctrl, (CTRL12_ID)9, 30);
            if (obj->field_0x11d == 2 && wk->em) {
                EM_SE(0x3E);
            }
            if (obj->field_0x11d == 11 && wk->em) {
                EM_SE(0x12);
            }
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            QuakeExec(0, 0, 5, 22.0f, 2);
            if (obj->field_0x11d == 2) {
                OBJ16_EST(0x10, 0x73, 0, 0);
            }
            break;
        case 3:
            Obj16_PlKill(obj);
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
            QuakeExec(0, 0, 5, 22.0f, 2);
            break;
        }
        wk->atk_hit = 1;
    }
    if (hit & 2) {
        if (kind != 3) {
            Ctrl12Set(wk->ctrl, (CTRL12_ID)9, 30);
        } else if (pSUB->id & 3) {
            LifeDownSet(pSUB, 9999, 0);
        }
    }
    return 1;
}

/* The player has lost his head. */
static void Obj16_PlKill(cObj16* obj)
{
    OBJ16_WORK* wk = &obj->wk;

    pG->pl_life = 0;
    PlSetDamage(6, 0, 0);
    if (isEffJpn()) {
        PlSetDamageSe(13);
        if (wk->parent) {
            switch (wk->parent->id) {
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
            case 0x45:
            case 0x46:
            case 0x47:
            case 0x48:
            case 0x49:
            case 0x4A:
            case 0x4C:
            case 0x4D:
            case 0x4F:
                EstSet(pPL, -1, NULL, NULL, 0x10, 0x57, 0, 0, pPL, NULL);
                break;
            case 0x3C:
                EstSet(pPL, -1, NULL, NULL, 0x31, 0x28, 0, 0, pPL, NULL);
                break;
            }
        }
    } else {
        pPL->setHead(0);
        if (wk->parent) {
            switch (wk->parent->id) {
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
            case 0x45:
            case 0x46:
            case 0x47:
            case 0x48:
            case 0x49:
            case 0x4A:
            case 0x4C:
            case 0x4D:
            case 0x4F:
                EstSet(pPL, -1, NULL, NULL, 0x10, 0x45, 0, 0, pPL, NULL);
                break;
            case 0x3C:
                EstSet(pPL, -1, NULL, NULL, 0x31, 0x27, 0, 0, pPL, NULL);
                break;
            }
        }
        SndCall(1, 0x3E, &pPL->pos, 0, 0, NULL);
    }
}

/* Turns a part in addition to its motion. */
#define PARTS_TURN(parts, x_, y_, z_)     \
    (parts)->field_0x114 |= 0x40000000;   \
    (parts)->field_0x1b0.x = x_;          \
    (parts)->field_0x1b0.y = y_;          \
    (parts)->field_0x1b0.z = z_

/* It looks at the player, or at the partner when she is much nearer. */
static void Obj16_NeckMove(cObj16* obj)
{
    OBJ16_WORK* wk = &obj->wk;
    cEm* parent = wk->parent;
    cParts* parts;

    if (parent == NULL) {
        return;
    }
    switch (obj->field_0x11d) {
    case 2:
    case 3:
    case 11:
    case 13:
    case 14: {
        Vec pos;

        pos = pPL->pos;
        if (pSUB) {
            f32 pl_dist = SQRTF(SquareDistance(&parent->pos, &pPL->pos));
            f32 sub_dist = SQRTF(SquareDistance(&parent->pos, &pSUB->pos));

            if (pl_dist > sub_dist + 3000.0f) {
                pos = pSUB->pos;
            }
        }
        pos.y += 1600.0f;
        f32 ang = Muku(&parent->pos, &pos, parent->ang.y, PI / 2.0f);
        f32 half;
        wk->neck_ang = wk->neck_ang * 0.9f + ang * 0.1f;
        switch (obj->field_0x11d) {
        case 2:
        case 14: {
            half = wk->neck_ang * 0.5f;

            parts = obj->getPartsPtr(1);
            PARTS_TURN(parts, 0.0f, half, 0.0f);
            parts = obj->getPartsPtr(2);
            PARTS_TURN(parts, 0.0f, half, 0.0f);
            if (wk->parent) {
                Vec dir;

                parts = wk->parent->getPartsPtr(wk->parts_no);
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 1.0f;
                PSMTXMultVecSR(parts->field_0x10, &dir, &dir);
                if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                    dir.z = 1.0f;
                }
                NORMALIZE(dir);
                f32 tilt = asinf(dir.y);
                parts = obj->getPartsPtr(0);
                PARTS_TURN(parts, tilt, 0.0f, 0.0f);
            }
            break;
        }
        case 3:
        case 11:
        case 13: {
            half = wk->neck_ang * 0.5f;

            parts = obj->getPartsPtr(1);
            PARTS_TURN(parts, 0.0f, half, 0.0f);
            parts = obj->getPartsPtr(2);
            PARTS_TURN(parts, 0.0f, half, 0.0f);
            break;
        }
        }
        break;
    }
    }
}

void cObj16::setBurn()
{
    cModelInfo* info;

    for (info = model_info; info; info = info->next_info) {
        info->color.r = 0x20;
        info->color.g = 0x20;
        info->color.b = 0x20;
    }
}

int cObj16::ckAtkHit()
{
    return wk.atk_hit != 0;
}

/* The player falls; r_no[3]: he was hit from behind */
static void Obj16_PlDamage(cPlayer* pl)
{
    OBJ16_WORK* wk = &((cObj16*)pPL->field_0x490)->wk;

    if (pl->r_no[3] == 0) {
        pl->dmg_info.set(0, 2);
    }
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, wk->pl_motion, wk->pl_seq, 3, pl->r_no[3] ? 0x41 : 1, 0);
        PlSetDamageSe(0);
        if (pl->r_no[3]) {
            pl->dmg_info.set(0, 15);
        }
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            if (pl->r_no[3] == 0) {
                pl->dmg_info.set(0, 15);
            }
        }
        break;
    }
}
