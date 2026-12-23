/* An arm of em3f, or what it throws with it. */
#include "obj41.h"
#include "at_check.h"
#include "atari.h"
#include "em3f.h"
#include "em_atck.h"
#include "em_hit.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "sub.h"
#include "vu0math.h"


static void Obj41_Normal(cObj41* obj);
static void Obj41_Attack(cObj41* obj);
static void Obj41_MatUpdate(cObj41* obj);
static void Obj41_DmgCk(cObj41* obj);
static int Obj41_AtkCk(cObj41* obj, u32 parts_no);
static void Obj41_HitCtrl(cObj41* obj);
static void Obj41_DispCtrl(cObj41* obj);
static void Obj41_PosSet(cObj41* obj);
static void Obj41_PlDamage(cPlayer* pl);
static void Obj41_SeClear(cObj41* obj);
static int Obj41_SeSet(cObj41* obj, u8 no, float frame, u8 flag);
static void Obj41_SeMove(cObj41* obj);

/* r_no[1]: what it does */
enum { OBJ41_NORMAL, OBJ41_ATTACK };

static void (*Obj41_move_tbl[])(cObj41*) = {
    Obj41_Normal,
    Obj41_Attack,
};

static ATK_INFO Obj41_atk[] = {
    { 400.0f, 8, 600, 0, 0 },
    { 400.0f, 8, 700, 0, 0 },
    { 300.0f, 8, 500, 0, 0 },
    { 300.0f, 8, 500, 0, 0 },
    { 400.0f, 8, 650, 0, 0 },
};

static int pl_se_no;

cObj41* SetObj41(cEm* em, u32 type)
{
    if (em == NULL) {
        return NULL;
    }
    if (em->parts == NULL) {
        return NULL;
    }
    cObj41* obj = (cObj41*)ObjMgr.createBack(cObjMgr::ID_OBJ41);
    if (obj == NULL) {
        return NULL;
    }
    OBJ41_WORK* wk = &obj->wk;
    u32 model;
    u32 tpl;
    if (type == 0) {
        model = DataAdr(em->motion_data, 12);
        tpl = DataAdr(em->motion_data, 6);
    } else {
        model = DataAdr(em->motion_data, 13);
        tpl = DataAdr(em->motion_data, 7);
    }
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 2);
    obj->atari_info.off();
    wk->hit[0] = wk->hit[1] = wk->hit[2] = wk->hit[3] = wk->hit[4] = NULL;
    if (type == 0) {
        Vec pos;
        Vec ang;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        wk->hit[0] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang, 1);
        if (wk->hit[0]) {
            wk->hit[0]->setParent((cEm*)obj, 2, 1);
            YarareInit(wk->hit[0], 0.0f, 0.0f, 0.0f, 100.0f, 400.0f, 0, 2);
        }
        wk->hit[1] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang, 1);
        if (wk->hit[1]) {
            wk->hit[1]->setParent((cEm*)obj, 4, 1);
            YarareInit(wk->hit[1], 0.0f, 0.0f, 0.0f, 75.0f, 300.0f, 0, 2);
        }
        wk->hit[2] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang, 1);
        if (wk->hit[2]) {
            wk->hit[2]->setParent((cEm*)obj, 6, 1);
            YarareInit(wk->hit[2], 0.0f, 0.0f, 0.0f, 75.0f, 300.0f, 0, 2);
        }
        wk->hit[3] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang, 1);
        if (wk->hit[3]) {
            wk->hit[3]->setParent((cEm*)obj, 8, 1);
            YarareInit(wk->hit[3], 0.0f, 0.0f, 0.0f, 50.0f, 150.0f, 0, 2);
        }
        wk->hit[4] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang, 1);
        if (wk->hit[4]) {
            wk->hit[4]->setParent((cEm*)obj, 11, 1);
            YarareInit(wk->hit[4], 0.0f, 0.0f, 0.0f, 50.0f, 150.0f, 0, 2);
        }
    }
    obj->pos.x = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.z = 0.0f;
    obj->ang.x = 0.0f;
    obj->ang.y = 0.0f;
    obj->ang.z = 0.0f;
    obj->sca.x = 1.0f;
    obj->sca.y = 1.0f;
    obj->sca.z = 1.0f;
    obj->old_pos = obj->pos;
    obj->type = type;
    wk->em = em;
    if (type == 0) {
        wk->parts_no = 36;
        MotSetObj41(1, obj, DataAdr(em->motion_data, 80), 0);
    } else {
        wk->parts_no = -1;
        MotSetObj41(1, obj, DataAdr(em->motion_data, 96), 0);
    }
    wk->motion_set = 0;
    Obj41_MatUpdate(obj);
    if (em->be_flag & BE_NO_SUSPEND) {
        obj->setNoSuspend(1);
    } else {
        obj->setNoSuspend(0);
    }
    Obj41_SeClear(obj);
    return obj;
}

void cObj41::move()
{
    OBJ41_WORK* w = &wk;

    if (type == 0) {
        w->pos = getPartsPtr(14)->world;
    }
    if (r_no[0]) {
        Obj41_DmgCk(this);
    }
    Obj41_move_tbl[r_no[1]](this);
    Obj41_HitCtrl(this);
    Obj41_DispCtrl(this);
    if (r_no[0]) {
        Obj41_SeMove(this);
    }
    w->time += 1.0f;
}

static void Obj41_Normal(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;
    EM3F_WORK* em_wk = &((cEm3f*)wk->em)->wk;

    if (obj->motion.data) {
        if (wk->motion_set) {
            wk->motion_set = 0;
        } else {
            if (MotionMove(obj, NULL)) {
                wk->est_on = 0;
            }
            if (wk->est_on) {
                EstSet(obj, -1, NULL, NULL, em_wk->est_id, 0x1E, 0, 0, obj, NULL);
            }
        }
    }
    Obj41_MatUpdate(obj);
}

/* Is it at the frames of its motion that hit? */
inline bool Obj41_IsAtk(OBJ41_WORK* wk)
{
    return wk->atk_start <= wk->time && wk->time < wk->atk_end;
}

static void Obj41_Attack(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;
    cEm3f* em = (cEm3f*)wk->em;
    EM3F_WORK* em_wk = &em->wk;

    if (obj->motion.data) {
        if (wk->motion_set) {
            wk->motion_set = 0;
        } else {
            if (MotionMove(obj, NULL)) {
                wk->est_on = 0;
                obj->setRno(1, OBJ41_NORMAL, 0, 0);
                Obj41_MatUpdate(obj);
                return;
            }
            if (wk->est_on) {
                EstSet(obj, -1, NULL, NULL, em_wk->est_id, 0x1E, 0, 0, obj, NULL);
            }
        }
    }
    Obj41_MatUpdate(obj);
    if (Obj41_IsAtk(wk)) {
        Obj41_AtkCk(obj, 1);
        Obj41_AtkCk(obj, 2);
        if (!(em->wk.flag & 0x8000000)) {
            Obj41_AtkCk(obj, 3);
            Obj41_AtkCk(obj, 4);
            Obj41_AtkCk(obj, 5);
            Obj41_AtkCk(obj, 6);
            Obj41_AtkCk(obj, 7);
            Obj41_AtkCk(obj, 8);
            Obj41_AtkCk(obj, 10);
            Obj41_AtkCk(obj, 12);
            Obj41_AtkCk(obj, 14);
        }
    }
    Obj41_PosSet(obj);
}

void MotSetObj41(u32 no, cObj* obj, u32 motion, u8 est)
{
    if (obj == NULL) {
        return;
    }
    OBJ41_WORK* wk = &((cObj41*)obj)->wk;
    EM3F_WORK* em_wk = &((cEm3f*)wk->em)->wk;
    obj->pos.x = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.z = 0.0f;
    obj->old_pos = obj->pos;
    if (obj->type == 1 && (wk->motion_no == 25 || wk->motion_no == 26)) {
        EffectEspDelete(0, em_wk->est_del_id, obj, NULL);
        EffectEspgenDelete(0, em_wk->est_del_id, obj);
        EffectEfmDelete(0, em_wk->est_del_id, obj);
    }
    MotionSetCore(obj, &obj->motion, (void*)motion, NULL, 0, 0, 0);
    wk->motion_no = no;
    wk->time = 0.0f;
    wk->motion_set = 1;
    if (est) {
        wk->est_on = 1;
    } else {
        wk->est_on = 0;
    }
    switch (no) {
    case 11:
        wk->atk_start = 42.0f;
        wk->atk_end = 54.0f;
        wk->atk_no = 0;
        obj->setRno(1, 1, 0, 0);
        break;
    case 12:
        wk->atk_start = 68.0f;
        wk->atk_end = 74.0f;
        wk->atk_no = 1;
        obj->setRno(1, 1, 0, 0);
        break;
    case 13:
        if (em_wk->arm_ground == 0) {
            obj->setRno(1, 0, 0, 0);
            break;
        }
        wk->atk_start = 0.0f;
        wk->atk_end = 30.0f;
        wk->atk_no = 1;
        obj->setRno(1, 1, 0, 0);
        Obj41_SeClear((cObj41*)obj);
        Obj41_SeSet((cObj41*)obj, 0x21, 0.0f, 1);
        Obj41_SeSet((cObj41*)obj, 0x26, 22.0f, 1);
        EstSet(obj, -1, NULL, NULL, em_wk->est_id, 0x2D, 0, 0, obj, NULL);
        break;
    case 14:
        wk->atk_start = 12.0f;
        wk->atk_end = 30.0f;
        wk->atk_no = 1;
        obj->setRno(1, 1, 0, 0);
        break;
    case 15:
        wk->atk_start = 16.0f;
        wk->atk_end = 30.0f;
        wk->atk_no = 1;
        obj->setRno(1, 1, 0, 0);
        break;
    case 18:
        wk->atk_start = 22.0f;
        wk->atk_end = 32.0f;
        wk->atk_no = 2;
        obj->setRno(1, 1, 0, 0);
        break;
    case 19:
        wk->atk_start = 21.0f;
        wk->atk_end = 28.0f;
        wk->atk_no = 3;
        obj->setRno(1, 1, 0, 0);
        break;
    case 23:
        wk->atk_start = 25.0f;
        wk->atk_end = 37.0f;
        wk->atk_no = 4;
        obj->setRno(1, 1, 0, 0);
        break;
    case 24:
        obj->r_no[0] = 1;
        obj->r_no[1] = 0;
        obj->r_no[2] = 0;
        obj->r_no[3] = 0;
        if (obj->type == 1) {
            EstSet(obj, -1, NULL, NULL, em_wk->est_id, 0x2F, 0, em_wk->est_del_id, obj, NULL);
        }
        break;
    case 25:
        obj->r_no[0] = 1;
        obj->r_no[1] = 0;
        obj->r_no[2] = 0;
        obj->r_no[3] = 0;
        if (obj->type == 1) {
            EstSet(obj, -1, NULL, NULL, em_wk->est_id, 0x30, 0, em_wk->est_del_id, obj, NULL);
        }
        break;
    case 26:
        obj->r_no[0] = 1;
        obj->r_no[1] = 0;
        obj->r_no[2] = 0;
        obj->r_no[3] = 0;
        if (obj->type == 1) {
            EstSet(obj, -1, NULL, NULL, em_wk->est_id, 0x31, 0, em_wk->est_del_id, obj, NULL);
        }
        break;
    default:
        obj->setRno(1, 0, 0, 0);
        Obj41_SeClear((cObj41*)obj);
        break;
    }
}

static void Obj41_MatUpdate(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;
    cEm* em = wk->em;
    EM3F_WORK* em_wk = &((cEm3f*)em)->wk;

    if (obj->type == 0) {
        if (wk->motion_no == 13 && em_wk->arm_ground) {
            PSMTXIdentity(obj->mat);
            TransMatrix(obj->mat, obj->pos);
            obj->motion.state |= 0x40000000;
        } else if (em) {
            cParts* parts = em->getPartsPtr(wk->parts_no);
            RotMatrix(obj->mat, obj->ang);
            TransMatrix(obj->mat, obj->pos);
            ScaleMatrix(obj->mat, obj->sca);
            PSMTXConcat(parts->mat, obj->mat, obj->mat);
            obj->motion.state |= 0x40000000;
        } else {
            RotMatrix(obj->local_mat, obj->ang);
            TransMatrix(obj->local_mat, obj->pos);
            ScaleMatrix(obj->local_mat, obj->sca);
            PSMTXCopy(obj->local_mat, obj->mat);
        }
    } else {
        PSMTXIdentity(obj->mat);
        RotMatrix(obj->mat, em->ang);
        ScaleMatrix(obj->mat, em->sca);
        TransMatrix(obj->mat, em->pos);
        obj->motion.state |= 0x40000000;
    }
    if (obj->motion.data == NULL) {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

static void Obj41_DmgCk(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;
    cEm* em = wk->em;
    EM3F_WORK* em_wk = &((cEm3f*)em)->wk;
    u32 eff[2];

    if (obj->type != 0) {
        return;
    }
    if (em == NULL || em->hp <= 0) {
        return;
    }
    int damage = 0;
    for (int i = 0; i < 5; i++) {
        if (wk->hit[i] == NULL) {
            continue;
        }
        float dist = SQRTF(wk->hit[i]->dmg_info.dist2);
        int near = 0;
        u32 dmg = wk->hit[i]->ckDmgWeapon();
        if (dist < 4000.0f) {
            near = 1;
        }
        eff[0] = eff[1] = 0xFFFFFFFF;
        switch (dmg) {
        case WEP_NONE:
            break;
        case WEP_KNIFE:
            eff[0] = 9;
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_MACHINEGUN:
            eff[0] = 6;
            eff[1] = 7;
            damage = 1;
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                eff[0] = 5;
            } else {
                eff[0] = 4;
            }
            damage = 1;
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            eff[0] = 5;
            damage = 1;
            break;
        default:
            eff[0] = 4;
            damage = 1;
            break;
        }
        if (eff[0] != 0xFFFFFFFF) {
            EmDmBloodSet2(wk->hit[i], em_wk->est_id, eff[0], 0, 0, 0);
        }
        if (eff[1] != 0xFFFFFFFF) {
            EmDmBloodSet2(wk->hit[i], em_wk->est_id, eff[1], 0, 0, 0);
        }
    }
    if ((em_wk->flag & 0x10000000) && damage == 1) {
        em_wk->obj_damage = 1;
    }
}

/* Does this part of it hit the player? */
static int Obj41_AtkCk(cObj41* obj, u32 parts_no)
{
    OBJ41_WORK* wk = &obj->wk;
    cEm* em = wk->em;
    EM3F_WORK* em_wk = &((cEm3f*)em)->wk;
    int hit;

    if (em == NULL) {
        return 0;
    }
    if (em->hp <= 0) {
        return 0;
    }
    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    if (em_wk->pl_hit) {
        return 0;
    }
    ATK_INFO atk = Obj41_atk[wk->atk_no];
    cParts* parts = obj->getPartsPtr(parts_no);
    int strong = 0;
    if (!(wk->motion_no == 13 || wk->motion_no == 14 || wk->motion_no == 15) && em_wk->dist_kind < 2) {
        atk.damage = (u16)(atk.damage * 1.25f);
        strong = 1;
    }
    Vec* pos = &parts->world;
    if (EmAtkHitCk(&atk, pos, pos, 0) & 1) {
        hit = 1;
        u32* data = pG->core_data;
        u32 vib = data[7];
        VibSetData(vib + (u32)data, 7, 1);
        QuakeExec(0, 0, 5, 20.0f, 2);
        EmPlBloodSet2((cEm*)obj, pos, 1, 0xFF, 0xFF);
        if (em_wk->pl_hit == 0) {
            em_wk->pl_hit = 1;
            EstSet(em, -1, NULL, NULL, em_wk->est_id, 0x2C, 0, 0, em, NULL);
            SndCall(8, 0x22, pos, em->id, 0, em);
        }
        if (strong && pG->pl_life > 0) {
            SetPlDamage(em, Obj41_PlDamage);
        }
    } else {
        hit = 0;
    }
    return hit;
}

int Obj41CatchCk(cObj41* obj)
{
    Vec pos;

    if (obj->wk.em == NULL) {
        return 0;
    }
    if (obj->wk.em->hp <= 0) {
        return 0;
    }
    if (pG->pl_life <= 0) {
        return 0;
    }
    if (pPL->dmg_info.isDamage()) {
        return 0;
    }
    int hit = 0;
    float range = 350.0f;
    cParts* parts;
    pos = pPL->pos;
    pos.y += 1500.0f;
    parts = obj->getPartsPtr(3);
    if (SquareDistance(&parts->world, &pos) < range * range) {
        hit = 1;
    }
    parts = obj->getPartsPtr(4);
    if (SquareDistance(&parts->world, &pos) < range * range) {
        hit = 1;
    }
    parts = obj->getPartsPtr(5);
    if (SquareDistance(&parts->world, &pos) < range * range) {
        hit = 1;
    }
    parts = obj->getPartsPtr(6);
    if (SquareDistance(&parts->world, &pos) < range * range) {
        hit = 1;
    }
    parts = obj->getPartsPtr(7);
    if (SquareDistance(&parts->world, &pos) < range * range) {
        hit = 1;
    }
    parts = obj->getPartsPtr(10);
    if (SquareDistance(&parts->world, &pos) < range * range) {
        hit = 1;
    }
    parts = obj->getPartsPtr(13);
    if (SquareDistance(&parts->world, &pos) < range * range) {
        hit = 1;
    }
    return hit;
}

static void Obj41_HitCtrl(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;
    cEm* em = wk->em;

    if (obj->type != 0 || em == NULL) {
        return;
    }
    int off = 0;
    if (em->hp <= 0) {
        off = 1;
    }
    if (((cEm3f*)em)->wk.flag & 0x10000000) {
        off = 1;
    }
    if (off) {
        for (int i = 0; i < 5; i++) {
            if (wk->hit[i]) {
                wk->hit[i]->yarare.flag |= 1;
            }
        }
    } else {
        for (int i = 0; i < 5; i++) {
            if (wk->hit[i]) {
                wk->hit[i]->yarare.flag &= ~1;
            }
        }
    }
}

static void Obj41_DispCtrl(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;

    if (obj->type == 0) {
        obj->be_flag |= BE_TRANS;
    } else if (wk->motion_no >= 24 && wk->motion_no <= 26) {
        obj->be_flag |= BE_TRANS;
    } else {
        obj->be_flag &= ~BE_TRANS;
    }
}

/* One motion begins under the player. */
static void Obj41_PosSet(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;
    EM3F_WORK* em_wk = &((cEm3f*)wk->em)->wk;

    if (wk->motion_no == 13 && em_wk->arm_ground && wk->time < 2.0f) {
        obj->pos.x = pPL->pos.x;
        obj->pos.z = pPL->pos.z;
        obj->pos.y = SatMgr.getFloor(&pPL->pos, NULL, 600.0f, 100000.0f, 0);
    }
}

/* The player after a hit. */
static void Obj41_PlDamage(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    cEm* em = pPL->catch_em;
    EM3F_WORK* em_wk = &((cEm3f*)em)->wk;

    switch (pl->r_no[2]) {
    case 0: {
        int back;
        pl->dmg_info.time = 10;
        PlSetDamageSe(0);
        int kind = 0;
        switch (em_wk->mode) {
        case 18:
        case 19:
            kind = 1;
            break;
        case 23:
            kind = 2;
            break;
        }
        float rad = ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI));
        if (kind == 0) {
            back = Rnd() & 1;
        } else if (rad < PI / 2) {
            pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
            back = kind != 2;
        } else {
            pPL->ang.y += Muku(&em->pos, &pPL->pos, pPL->ang.y, PI);
            back = kind == 2;
        }
        if (back) {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(pl->motion_data, 112), NULL, 5, 0x41, 0);
        } else {
            MotionSetCore(pl, &pl->motion, (void*)DataAdr(pl->motion_data, 112), NULL, 5, 1, 0);
        }
        em3fPlSEReset();
        pl->r_no[2]++;
    }
    case 1:
        if (MotionMove(pPL, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

void em3fPlSEReset()
{
    pl_se_no = 0;
}

/* The sounds of a motion of the player: their number, then frame, bank and number of each. */
int em3fPlSECtrl(u16* tbl)
{
    if (tbl[0] <= pl_se_no) {
        return 0;
    }
    tbl += pl_se_no * 3 + 1;
    if (pPL->motion.frame < tbl[0]) {
        return 0;
    }
    SndCall(tbl[1], tbl[2], &pPL->pos, 0, 0, NULL);
    pl_se_no++;
    return 1;
}

static void Obj41_SeClear(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;

    for (int i = 0; i < 8; i++) {
        wk->se_motion[i] = NULL;
        wk->se_frame[i] = 0.0f;
        wk->se_no[i] = 0;
        wk->se_done[i] = 0;
        wk->se_flag[i] = 0;
    }
    wk->se_num = 0;
}

static int Obj41_SeSet(cObj41* obj, u8 no, float frame, u8 flag)
{
    OBJ41_WORK* wk = &obj->wk;

    if (wk->se_num >= 8) {
        return 0;
    }
    u8 i = wk->se_num;
    obj->wk.se_motion[i] = obj->motion.data;
    obj->wk.se_no[i] = no;
    obj->wk.se_frame[i] = frame;
    obj->wk.se_done[i] = 0;
    obj->wk.se_flag[i] = flag;
    wk->se_num++;
    return 1;
}

static void Obj41_SeMove(cObj41* obj)
{
    OBJ41_WORK* wk = &obj->wk;
    cEm* em = wk->em;

    for (int i = 0; i < wk->se_num; i++) {
        if (wk->se_motion[i] == NULL || wk->se_motion[i] != obj->motion.data) {
            continue;
        }
        if (wk->se_done[i]) {
            if (wk->se_frame[i] > obj->motion.frame) {
                wk->se_done[i] = 0;
            } else {
                continue;
            }
        }
        if (wk->se_frame[i] <= obj->motion.frame) {
            Vec pos = em->pos;
            if (wk->se_flag[i] & 1) {
                pos = obj->pos;
            }
            SndCall(8, wk->se_no[i], &pos, em->id, 0, em);
            wk->se_done[i] = 1;
        }
    }
}
