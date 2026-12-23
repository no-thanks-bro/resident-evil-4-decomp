/* The bell that swings on its frame when it is hit. */
#include "new.h"
#include "obj14.h"
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "em_atck.h"
#include "em_hit.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "motion.h"
#include "pen_cloth.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "vu0math.h"

static void Bell_Normal(cObjBell* obj);
static void Bell_Break(cObjBell* obj);
static void Bell_MatCalc(cObjBell* obj);
static void Bell_Damage(cObjBell* obj);
static void Bell_ClothInit(cObjBell* obj);
static void Bell_ClothMove(cObjBell* obj);

/* r_no[1]: what it does */
enum { BELL_NORMAL, BELL_BREAK };

static void (*Bell_move_tbl[])(cObjBell*) = {
    Bell_Normal,
    Bell_Break,
};

/* The bell and its clapper swing on the frame. */
static u8 Bell_parts[] = { 1, 2 };
static u8 Bell_parent[] = { 0xFF, 1 };
static u8 Bell_child[] = { 2, 0xFF };
static float Bell_limit[] = { 0.7853982f, 0.43633232f };

cObjBell* SetObjBell(u32 model, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObjBell* obj = (cObjBell*)ObjMgr.create(cObjMgr::ID_BELL);

    if (obj == NULL) {
        return NULL;
    }
    OBJ_BELL_WORK* wk = &obj->wk;
    if (pos) {
        obj->pos = *pos;
    } else {
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
    }
    obj->old_pos = obj->pos;
    if (ang) {
        obj->ang = *ang;
    } else {
        obj->ang.x = 0.0f;
        obj->ang.y = 0.0f;
        obj->ang.z = 0.0f;
    }
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    Bell_ClothInit(obj);
    obj->atari_info.off();
    obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x10);
    wk->ring_time = 0;

    Vec hit_pos;
    Vec hit_ang;
    hit_pos.x = 0.0f;
    hit_pos.y = 0.0f;
    hit_pos.z = 0.0f;
    hit_ang.x = 0.0f;
    hit_ang.y = 0.0f;
    hit_ang.z = 0.0f;
    u32* data = pG->core_data;
    u32 hit_model = data[8];
    u32 hit_tpl = data[9];
    wk->hit = SetEmHit(hit_model + (u32)data, hit_tpl + (u32)data, &hit_pos, &hit_ang, 1);
    if (wk->hit) {
        wk->hit->setParent((cEm*)obj, 1, 0);
        YarareInit(wk->hit, 0.0f, -650.0f, 0.0f, 300.0f, 50.0f, 1, 1);
    }
    obj->setRno(1, BELL_NORMAL, 0, 0);
    return obj;
}

void cObjBell::move()
{
    Bell_Damage(this);
    Bell_move_tbl[r_no[1]](this);
    Bell_ClothMove(this);
}

static void Bell_Normal(cObjBell* obj)
{
    OBJ_BELL_WORK* wk = &obj->wk;

    Bell_MatCalc(obj);
    if (wk->ring_time) {
        Vec pos;
        wk->ring_time--;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 250.0f;
        PSMTXMultVec(obj->mat, &pos, &pos);
        pos.y = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
        STA_ON(STATUS_FLAG_22);
        pG->sound_pos = pos;
        pG->sound_kind = 2;
    }
}

static void Bell_Break(cObjBell* obj)
{
    OBJ_BELL_WORK* wk = &obj->wk;

    if (obj->r_no[2] == 0) {
        obj->be_flag &= ~BE_TRANS;
        if (wk->hit) {
            wk->hit->hp = 0;
        }
        EstSet(NULL, -1, &obj->pos, &obj->ang, 1, 7, 0, 0, NULL, NULL);
        obj->r_no[2]++;
    }
    Bell_MatCalc(obj);
}

static void Bell_MatCalc(cObjBell* obj)
{
    RotMatrix(obj->local_mat, obj->ang);
    TransMatrix(obj->local_mat, obj->pos);
    ScaleMatrix(obj->local_mat, obj->sca);
    PSMTXCopy(obj->local_mat, obj->mat);
    if (obj->motion.data == NULL) {
        obj->partsMatCalc();
    }
    obj->partsWorldCalc();
}

/* A shot makes it ring and swing. */
static void Bell_Damage(cObjBell* obj)
{
    OBJ_BELL_WORK* wk = &obj->wk;
    Vec pos;
    Vec normal;
    Vec dir;
    float power;

    if (wk->hit == NULL) {
        return;
    }
    u32 weapon = wk->hit->ckDmgWeapon();
    if (weapon == WEP_NONE) {
        return;
    }
    switch (weapon) {
    default:
        if (pG->room_no != 4) {
            EmDmBloodSet2(wk->hit, 1, 5, 0, 0, 0);
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (pG->room_no != 4) {
            EmDmBloodSet2(wk->hit, 1, 6, 0, 0, 0);
        }
        break;
    }
    SndCall(6, 0xE, &obj->pos, 0, 0, NULL);
    wk->ring_time = 90;
    switch (weapon) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MINE:
    case WEP_VP70:
    case WEP_ADA_RUGER:
    case WEP_WESKER_RUGER:
        power = 50.0f;
        break;
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_EGG:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
    case WEP_ADA_MACHINEGUN:
        power = 30.0f;
        break;
    case WEP_KLAUSER_BLADE:
    default:
        power = 100.0f;
        break;
    }
    if (!EmGetDmPos(wk->hit, &pos, &normal)) {
        pos = wk->hit->dmg_info.pos;
    }
    PSVECSubtract(&obj->pos, &pos, &dir);
    dir.y = 0.0f;
    if (dir.x == 0.0f && dir.z == 0.0f) {
        dir.z = 1.0f;
    }
    VECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, power);
    cParts* parts = obj->getPartsPtr(1);
    PSVECAdd(&parts->field_0x1e0, &dir, &parts->field_0x1e0);
    parts = obj->getPartsPtr(2);
    PSVECScale(&dir, &dir, 0.8f);
    PSVECAdd(&parts->field_0x1e0, &dir, &parts->field_0x1e0);
}

void cObjBell::setBreak()
{
    setRno(1, BELL_BREAK, 0, 0);
}

int cObjBell::ckBreakEnable()
{
    if (r_no[0] == 1 && r_no[1] == BELL_NORMAL) {
        return 1;
    }
    return 0;
}

int cObjBell::ckBreak()
{
    if (r_no[0] == 1 && r_no[1] == BELL_BREAK) {
        return 1;
    }
    return 0;
}

static void Bell_ClothInit(cObjBell* obj)
{
    OBJ_BELL_WORK* wk = &obj->wk;

    wk->cloth.num = 2;
    wk->cloth.parts_no = Bell_parts;
    wk->cloth.left = 0;
    wk->cloth.right = 0;
    wk->cloth.left2 = 0;
    wk->cloth.right2 = 0;
    wk->cloth.parent_no = Bell_parent;
    wk->cloth.child_no = Bell_child;
    wk->cloth.limit_ang = Bell_limit;
    wk->cloth.wind_phase = 0;
    wk->cloth.wind_rate = 0;
    wk->cloth.gravity_tbl = 0;
    wk->cloth.resist_tbl = 0;
    wk->cloth.at = 0;
    wk->cloth.at_num = 0;
    wk->cloth.at_em = 0;
    wk->cloth.gravity = 15.0f;
    wk->cloth.resist = 1.0f;
    wk->cloth.repeat = 0;
    wk->cloth.wind_ang = 0.0f;
    wk->cloth.spring = 0.0f;
    wk->cloth.move_rate = 0.0f;
    wk->cloth.flag = 0x100;
    wk->cloth.parts = 0;
    PenClothSet((cEm*)obj, &wk->cloth, 100.0f);
}

static void Bell_ClothMove(cObjBell* obj)
{
    PenClothMove3((cEm*)obj, &obj->wk.cloth, false);
}
