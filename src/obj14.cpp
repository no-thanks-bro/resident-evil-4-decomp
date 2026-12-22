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
    cObjBell* obj = (cObjBell*)ObjMgr.create(0x14);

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
    u32* data = pG->field_0x50;
    u32 hit_model = data[8];
    u32 hit_tpl = data[9];
    wk->hit = SetEmHit(hit_model + (u32)data, hit_tpl + (u32)data, &hit_pos, &hit_ang, 1);
    if (wk->hit) {
        wk->hit->setParent((cEm*)obj, 1, 0);
        YarareInit(wk->hit, 0.0f, -650.0f, 0.0f, 300.0f, 50.0f, 1, 1);
    }
    obj->setRno(1, 0, 0, 0);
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
        PSMTXMultVec(obj->field_0x10, &pos, &pos);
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
        obj->be_flag &= ~2;
        if (wk->hit) {
            wk->hit->field_0x4b0 = 0;
        }
        EstSet(NULL, -1, &obj->pos, &obj->ang, 1, 7, 0, 0, NULL, NULL);
        obj->r_no[2]++;
    }
    Bell_MatCalc(obj);
}

static void Bell_MatCalc(cObjBell* obj)
{
    RotMatrix(obj->field_0x50, obj->ang);
    TransMatrix(obj->field_0x50, obj->pos);
    ScaleMatrix(obj->field_0x50, obj->sca);
    PSMTXCopy(obj->field_0x50, obj->field_0x10);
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
    if (weapon == 0) {
        return;
    }
    switch (weapon) {
    default:
        if (pG->room_no != 4) {
            EmDmBloodSet2(wk->hit, 1, 5, 0, 0, 0);
        }
        break;
    case 7:
    case 8:
    case 0x21:
        if (pG->room_no != 4) {
            EmDmBloodSet2(wk->hit, 1, 6, 0, 0, 0);
        }
        break;
    }
    SndCall(6, 0xE, &obj->pos, 0, 0, NULL);
    wk->ring_time = 90;
    switch (weapon) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0xE:
    case 0x11:
    case 0x26:
    case 0x2B:
        power = 50.0f;
        break;
    case 0xB:
    case 0xC:
    case 0x19:
    case 0x1B:
    case 0x1D:
    case 0x1F:
    case 0x20:
    case 0x27:
        power = 30.0f;
        break;
    case 0x2D:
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
    setRno(1, 1, 0, 0);
}

int cObjBell::ckBreakEnable()
{
    if (r_no[0] == 1 && r_no[1] == 0) {
        return 1;
    }
    return 0;
}

int cObjBell::ckBreak()
{
    if (r_no[0] == 1 && r_no[1] == 1) {
        return 1;
    }
    return 0;
}

static void Bell_ClothInit(cObjBell* obj)
{
    OBJ_BELL_WORK* wk = &obj->wk;

    wk->cloth.field_0x00 = 2;
    wk->cloth.field_0x04 = Bell_parts;
    wk->cloth.field_0x08 = 0;
    wk->cloth.field_0x0c = 0;
    wk->cloth.field_0x10 = 0;
    wk->cloth.field_0x14 = 0;
    wk->cloth.field_0x18 = Bell_parent;
    wk->cloth.field_0x1c = Bell_child;
    wk->cloth.field_0x28 = Bell_limit;
    wk->cloth.field_0x2c = 0;
    wk->cloth.field_0x30 = 0;
    wk->cloth.field_0x20 = 0;
    wk->cloth.field_0x24 = 0;
    wk->cloth.field_0x34 = 0;
    wk->cloth.field_0x38 = 0;
    wk->cloth.field_0x58 = 0;
    wk->cloth.field_0x3c = 15.0f;
    wk->cloth.field_0x40 = 1.0f;
    wk->cloth.field_0x44 = 0;
    wk->cloth.field_0x48 = 0.0f;
    wk->cloth.field_0x4c = 0.0f;
    wk->cloth.field_0x50 = 0.0f;
    wk->cloth.field_0x5c = 0x100;
    wk->cloth.field_0x54 = 0;
    PenClothSet((cEm*)obj, &wk->cloth, 100.0f);
}

static void Bell_ClothMove(cObjBell* obj)
{
    PenClothMove3((cEm*)obj, &obj->wk.cloth, false);
}
