#include "esp_efm.h"
#include "TexRender.h"
#include "atari.h"
#include "eff_sys.h"
#include "em.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "est.h"
#include "light_area.h"
#include "math.h"
#include "model.h"
#include "motion.h"
#include "new.h"
#include "obj.h"
#include "obj04.h"
#include "obj05.h"
#include "obj09.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "scr_smd.h"
#include "vu0math.h"

#define ANG_RATE (3.14f / 180.0f) /* the angles of an effect file are in degrees */
#define SIZE_RATE 0.005f

/* The kinds of effects that are a model: a whole one, one that breaks into its parts, a box that falls,
   a copy of a model of the room */
enum { EFM_MODEL, EFM_BREAK, EFM_BOX, EFM_ROOM, EFM_NUM };

u8 EfmIdTbl[EFM_NUM] = { cObjMgr::ID_OBJ04, cObjMgr::ID_OBJ05, cObjMgr::ID_OBJ09, cObjMgr::ID_OBJ04 };

static cObj* Efm04Set(cObj*, cEspSeqTbl*, cEffectCore*, u32*, cModel*, Mtx*, u32, float, tagVec*);
static cObj* Efm05Set(cObj*, cEspSeqTbl*, cEffectCore*, u32*, cModel*, Mtx*, u32, float);
static cObj* Efm09Set(cObj*, cEspSeqTbl*, cEffectCore*, u32*, cModel*, Mtx*, u32, float);
static void EfmSetTexRender(cObj* obj, u32 no);

int GetEfmMoveIdMax() { return EFM_NUM; }

int GetEfmMoveId(u8 no)
{
    if (no >= (u32)GetEfmMoveIdMax()) {
        no = 0;
    }
    return EfmIdTbl[no];
}

static TEXBLEND_TBL efm_blend_tbl;
/* What EfmDeleteSub looks for; 0 = any */
u16 g_Core_flg;
u8 g_Core_kind;
void* g_Core_pEm;

void EfmDelete(u16 flag, u8 kind, void* owner)
{
    g_Core_flg = flag;
    g_Core_kind = kind;
    g_Core_pEm = owner;
    ObjMgr.forEachSlot(EfmDeleteSub);
}

#define EFM_DELETE(obj, core)                                                                \
    if ((g_Core_flg == 0 || ((core)->field_0x00 & ~0x700) == g_Core_flg) &&                 \
        (g_Core_kind == 0 || (core)->field_0x02 == g_Core_kind) &&                          \
        (g_Core_pEm == NULL || (core)->owner == g_Core_pEm)) {                              \
        ObjMgr.destroy(obj);                                                                \
    }

void EfmDeleteSub(cObj* obj)
{
    if (obj->id == cObjMgr::ID_OBJ04) {
        cEffectCore* core = &((cObj04*)obj)->wk.core;
        EFM_DELETE(obj, core);
    }
    if (obj->id == cObjMgr::ID_OBJ05) {
        cEffectCore* core = &((cObj05*)obj)->wk.core;
        EFM_DELETE(obj, core);
    }
    if (obj->id == cObjMgr::ID_OBJ09) {
        cEffectCore* core = &((cObj09*)obj)->wk.core;
        EFM_DELETE(obj, core);
    }
}

static void EfmDeleteEventSub(cObj* obj);

void EfmDeleteEvent()
{
    ObjMgr.forEachSlot(EfmDeleteEventSub);
}

static void EfmDeleteEventSub(cObj* obj)
{
    if (obj->id == cObjMgr::ID_OBJ04) {
        cEffectCore* core = &((cObj04*)obj)->wk.core;
        if (!(core->field_0x00 & 1) && !(core->field_0x00 & 0x800)) {
            ObjMgr.destroy(obj);
        }
    }
    if (obj->id == cObjMgr::ID_OBJ05) {
        cEffectCore* core = &((cObj05*)obj)->wk.core;
        if (!(core->field_0x00 & 1) && !(core->field_0x00 & 0x800)) {
            ObjMgr.destroy(obj);
        }
    }
    if (obj->id == cObjMgr::ID_OBJ09) {
        cEffectCore* core = &((cObj09*)obj)->wk.core;
        if (!(core->field_0x00 & 1) && !(core->field_0x00 & 0x800)) {
            ObjMgr.destroy(obj);
        }
    }
}

void EfmArrayClear()
{
    g_Core_flg = 0;
    g_Core_kind = 0;
    g_Core_pEm = NULL;
    ObjMgr.forEach(EfmDeleteSub);
}

/* Makes the model of one line of an effect file. */
int EfmSeqSet(cEspSeqTbl* tbl, cEffectCore* core, u32* seed, cModel* model, Mtx* mtx, u32 no, float rate, tagVec* ofs)
{
    cObj* obj = NULL;
    if (!(core->field_0x00 & 0x1000) && tbl->model_no) {
        model = SmdGetObjPtr(tbl->model_no - 1);
        if (model == NULL) {
            return 0;
        }
    }
    u32 kind = 0xFF;
    switch (tbl->id) {
    case 0xFF:
        kind = EFM_MODEL;
        break;
    case 0xFE:
        kind = EFM_BREAK;
        break;
    case 0xFD:
        kind = EFM_BOX;
        break;
    case 0xFC:
        kind = EFM_ROOM;
        break;
    default:
        return 0;
    }
    if (kind >= (u32)GetEfmMoveIdMax()) {
        return 0;
    }

    u32 adr;
    u32 tpl;
    if (kind == EFM_ROOM) {
        cObj* room = SmdGetGroupObjPtr(tbl->tex_id);
        if (room == NULL) {
            return 0;
        }
        adr = (u32)room->model_info->model_data;
        tpl = (u32)room->model_info->tex_palette;
    } else if (!EspGetEfmAddr(tbl->tex_id, &adr, &tpl)) {
        return 0;
    }

    switch (kind) {
    case EFM_MODEL:
    case EFM_ROOM:
        obj = ObjMgr.createBack(cObjMgr::ID_OBJ04);
        if (obj) {
            if (!obj->modelInit(adr, tpl)) {
                ObjMgr.destroy(obj);
                return 0;
            }
            if (kind == EFM_ROOM) {
                obj->field_0x156 = 2;
            } else if (core->field_0x00 & 0x400) {
                obj->field_0x156 = 7;
            }
            obj->atari_info.off();
            u8 type = 0x10;
            if (tbl->flag & 0x80) {
                type = 4;
            }
            if (tbl->flag & 0x20000) {
                type = 8;
            }
            if (kind == EFM_ROOM) {
                Vec size;
                Vec pos;
                cBoundingBox* box = &obj->model_info->bounding_box;
                size.x = box->size.x;
                size.y = box->size.y;
                size.z = box->size.z;
                PSVECSubtract(&box->center, &obj->parts->pos, &pos);
                obj->light_info.init2(2, 1, &pos, &size, type);
                obj->field_0x11f = 0x80;
            } else {
                obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, type);
            }
            obj->id = GetEfmMoveId(kind);
            obj = Efm04Set(obj, tbl, core, seed, model, mtx, no, rate, ofs);
            if (obj && core->field_0x00 & 1) {
                obj->setNoSuspend(1);
            }
        }
        break;
    case EFM_BREAK:
        obj = ObjMgr.createBack(cObjMgr::ID_OBJ05);
        if (obj) {
            if (!obj->modelInit(adr, tpl)) {
                ObjMgr.destroy(obj);
                return 0;
            }
            obj->atari_info.off();
            u8 type = 0x10;
            if (tbl->flag & 0x80) {
                type = 4;
            }
            if (tbl->flag & 0x20000) {
                type = 8;
            }
            obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, type);
            obj->id = GetEfmMoveId(EFM_BREAK);
            obj = Efm05Set(obj, tbl, core, seed, model, mtx, no, rate);
            if (obj && core->field_0x00 & 1) {
                obj->setNoSuspend(1);
            }
        }
        break;
    case EFM_BOX:
        obj = ObjMgr.createBack(cObjMgr::ID_OBJ09);
        if (obj) {
            if (!obj->modelInit(adr, tpl)) {
                ObjMgr.destroy(obj);
                return 0;
            }
            obj->atari_info.off();
            obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x10);
            obj->id = GetEfmMoveId(EFM_BOX);
            obj = Efm09Set(obj, tbl, core, seed, model, mtx, no, rate);
            if (obj && core->field_0x00 & 1) {
                obj->setNoSuspend(1);
            }
        }
        break;
    }

    cModel* owner = (cModel*)core->owner;
    if (owner && obj) {
        if (owner->be_flag & 1 && owner->be_flag & 8) {
            obj->setAddColor(owner->field_0x161, owner->field_0x162, owner->field_0x163);
        }
    }
    return (int)obj;
}

static cObj* Efm04Set(cObj* obj, cEspSeqTbl* tbl, cEffectCore* core, u32* seed, cModel* model, Mtx* mtx, u32 no, float rate, tagVec* ofs)
{
    OBJ04_WORK* w = &((cObj04*)obj)->wk;
    obj->be_flag |= 0x4000;
    w->core = *core;
    w->parts_no = tbl->parts_no;
    w->flag = tbl->flag;
    obj->pos.x = tbl->pos.x;
    obj->pos.y = tbl->pos.y;
    obj->pos.z = tbl->pos.z;
    obj->pos.x += tbl->pos_rand.x * fRandSeed1_1(seed);
    obj->pos.y += tbl->pos_rand.y * fRandSeed1_1(seed);
    obj->pos.z += tbl->pos_rand.z * fRandSeed1_1(seed);
    obj->field_0x120.x = tbl->speed.x;
    obj->field_0x120.y = tbl->speed.y;
    obj->field_0x120.z = tbl->speed.z;
    obj->field_0x120.x += tbl->speed_rand.x * fRandSeed1_1(seed);
    obj->field_0x120.y += tbl->speed_rand.y * fRandSeed1_1(seed);
    obj->field_0x120.z += tbl->speed_rand.z * fRandSeed1_1(seed);
    w->speed_rate = tbl->speed_rate;
    w->accel.x = tbl->accel.x;
    w->accel.y = tbl->accel.y;
    w->accel.z = tbl->accel.z;
    w->accel.x += tbl->accel_rand.x * fRandSeed1_1(seed);
    w->accel.y += tbl->accel_rand.y * fRandSeed1_1(seed);
    w->accel.z += tbl->accel_rand.z * fRandSeed1_1(seed);
    obj->ang.x = tbl->ang.x;
    obj->ang.y = tbl->ang.y;
    obj->ang.z = tbl->ang.z;
    obj->ang.x += tbl->ang_rand.x * fRandSeed1_1(seed);
    obj->ang.y += tbl->ang_rand.y * fRandSeed1_1(seed);
    obj->ang.z += tbl->ang_rand.z * fRandSeed1_1(seed);
    PSVECScale(&obj->ang, &obj->ang, ANG_RATE);
    w->ang_speed.x = tbl->ang_speed.x;
    w->ang_speed.y = tbl->ang_speed.y;
    w->ang_speed.z = tbl->ang_speed.z;
    w->ang_speed.x += tbl->ang_speed_rand.x * fRandSeed1_1(seed);
    w->ang_speed.y += tbl->ang_speed_rand.y * fRandSeed1_1(seed);
    w->ang_speed.z += tbl->ang_speed_rand.z * fRandSeed1_1(seed);
    PSVECScale(&w->ang_speed, &w->ang_speed, ANG_RATE);
    w->width = tbl->width * SIZE_RATE;
    w->height = tbl->height * SIZE_RATE;
    w->scale = 1.0f;
    float rand = tbl->size_rand * fRandSeed1_1(seed) * SIZE_RATE;
    w->width += rand;
    w->height += rand;
    w->scale_speed = tbl->scale_speed;
    w->scale_rate = tbl->scale_rate;
    w->start_color.r = tbl->color.r;
    w->start_color.g = tbl->color.g;
    w->start_color.b = tbl->color.b;
    w->start_color.a = tbl->color.a;
    w->r = tbl->color.r;
    w->g = tbl->color.g;
    w->b = tbl->color.b;
    w->a = tbl->color.a;
    w->r_rate = tbl->r_rate;
    w->g_rate = tbl->g_rate;
    w->b_rate = tbl->b_rate;
    w->a_rate = tbl->a_rate;
    if (tbl->flag & 0x400000) {
        obj->field_0x157 = 2;
    } else if (w->a < 250.0f) {
        obj->field_0x157 = 8;
    } else {
        obj->field_0x157 = 0;
    }
    w->fade_in_time = tbl->fade_in_time;
    w->keep_time = tbl->keep_time;
    w->move_start = tbl->move_start;
    w->scale_start = tbl->scale_start;
    w->life = tbl->life;
    w->time = tbl->time;
    w->parent_time = tbl->parent_time;
    obj->model_info->color.r = (u8)w->r;
    obj->model_info->color.g = (u8)w->g;
    obj->model_info->color.b = (u8)w->b;
    obj->model_info->color.a = 0xFF;
    if (w->fade_in_time == 0) {
        obj->field_0x188 = w->a * (1.0f / 255.0f);
    } else {
        obj->field_0x188 = 0.0f;
    }
    obj->model_info->field_0x34 = tbl->blend;
    obj->sca.y = w->height * w->scale;
    obj->sca.z = obj->sca.x = w->width * w->scale;
    w->floor_height = tbl->prm_int[2];
    if (tbl->prm_int[0]) {
        u8 add = tbl->prm_int[0];
        obj->setAddColor(add, add, add);
    }
    if (tbl->prm_int[1]) {
        EfmSetTexRender(obj, tbl->prm_int[1] - 1);
    }
    w->rate.x = tbl->prm_vec[1].x;
    w->rate.y = tbl->prm_vec[1].y;
    w->rate.z = tbl->prm_vec[1].z;
    PSVECScale(&w->rate, &w->rate, 0.1f);
    if (!(w->flag & 0x40)) {
        obj->light_info.mask = 0;
        obj->be_flag |= 0x20000;
    }
    if (w->flag & 0x200000) {
        obj->field_0x154 = 1;
    }
    switch (w->parts_no) {
    case 0xFF:
        w->parent = pEffParentWorld;
        Efm04RotMatrix(obj, mtx);
        break;
    case 0xFD:
    case 0xFC:
    case 0xFB:
    case 0xFA:
    case 0xF9:
    case 0xF8:
        w->parent = pEffParentWorld;
        break;
    case 0xFE:
        w->parent = pEffParentWorld;
        break;
    default:
        if (model && w->parts_no < model->parts_num) {
            if (w->flag & 0x20) {
                cParts* parts = model->getPartsPtr(w->parts_no);
                Vec d;
                Mtx mat;
                RotMatrix(mat, model->ang);
                PSMTXMultVecSR(mat, &obj->pos, &d);
                mat[3][0] = parts->field_0x10[3][0] + d.x;
                mat[3][1] = parts->field_0x10[3][1] + d.y;
                mat[3][2] = parts->field_0x10[3][2] + d.z;
                w->parent = pEffParentWorld;
                Efm04RotMatrix(obj, &mat);
            } else {
                w->model = model;
                w->model_no = model->field_0x114;
                w->parent = model->getPartsPtr(w->parts_no);
                if (ofs) {
                    PSVECAdd(&obj->pos, (Vec*)ofs, &obj->pos);
                }
            }
        } else {
            ObjMgr.destroy(obj);
            return NULL;
        }
        break;
    }
    if (w->flag & 0x4) {
        EstSet(obj, 0xFFFFFFFF, NULL, NULL, tbl->prm_sub[0], tbl->prm_sub[1], 0, 0, obj, NULL);
    }
    if (w->flag & 0x8) {
        u32 motion;
        w->motion_no = tbl->prm_sub[2];
        if (EspGetEfmMotAddr(tbl->tex_id, w->motion_no, &motion)) {
            switch (tbl->prm_sub[3]) {
            case 0:
                MotionSetCore(obj, &obj->motion, (void*)motion, NULL, 0, 0, 0);
                break;
            case 1:
                MotionSetCore(obj, &obj->motion, (void*)motion, NULL, 0, 4, 0);
                break;
            }
        } else {
            w->flag |= 0x8;
        }
    }
    obj->move();
    return obj;
}

static cObj* Efm05Set(cObj* obj, cEspSeqTbl* tbl, cEffectCore* core, u32* seed, cModel* model, Mtx* mtx, u32 no, float rate)
{
    OBJ05_WORK* w = &((cObj05*)obj)->wk;
    w->core = *core;
    w->flag = tbl->flag;
    w->seed = *seed;
    obj->pos.x = tbl->pos.x;
    obj->pos.y = tbl->pos.y;
    obj->pos.z = tbl->pos.z;
    obj->pos.x += tbl->pos_rand.x * fRandSeed1_1(seed);
    obj->pos.y += tbl->pos_rand.y * fRandSeed1_1(seed);
    obj->pos.z += tbl->pos_rand.z * fRandSeed1_1(seed);
    obj->ang.x = tbl->ang.x;
    obj->ang.y = tbl->ang.y;
    obj->ang.z = tbl->ang.z;
    obj->ang.x += tbl->ang_rand.x * fRandSeed1_1(seed);
    obj->ang.y += tbl->ang_rand.y * fRandSeed1_1(seed);
    obj->ang.z += tbl->ang_rand.z * fRandSeed1_1(seed);
    PSVECScale(&obj->ang, &obj->ang, ANG_RATE);
    if (w->flag & 0x10) {
        if (model) {
            Vec ang;
            Matrix2AxisAngle(model->parts->field_0x10, ang);
            PSVECAdd(&obj->ang, &ang, &obj->ang);
        }
    }
    if (w->flag & 0x200000) {
        obj->field_0x154 = 1;
    }
    w->ang_speed.x = tbl->ang_speed.x;
    w->ang_speed.y = tbl->ang_speed.y;
    w->ang_speed.z = tbl->ang_speed.z;
    w->ang_speed.x += tbl->ang_speed_rand.x * fRandSeed1_1(seed);
    w->ang_speed.y += tbl->ang_speed_rand.y * fRandSeed1_1(seed);
    w->ang_speed.z += tbl->ang_speed_rand.z * fRandSeed1_1(seed);
    PSVECScale(&w->ang_speed, &w->ang_speed, ANG_RATE);
    w->width = tbl->width * SIZE_RATE;
    w->height = tbl->height * SIZE_RATE;
    w->scale = 1.0f;
    float rand = tbl->size_rand * fRandSeed1_1(seed);
    w->width += rand;
    w->height += rand;
    w->scale_speed = tbl->scale_speed;
    w->scale_rate = tbl->scale_rate;
    w->start_color.r = tbl->color.r;
    w->start_color.g = tbl->color.g;
    w->start_color.b = tbl->color.b;
    w->start_color.a = tbl->color.a;
    w->r = tbl->color.r;
    w->g = tbl->color.g;
    w->b = tbl->color.b;
    w->a = tbl->color.a;
    w->r_rate = tbl->r_rate;
    w->g_rate = tbl->g_rate;
    w->b_rate = tbl->b_rate;
    w->a_rate = tbl->a_rate;
    if (tbl->flag & 0x400000) {
        obj->field_0x157 = 2;
    } else if (w->a < 250.0f) {
        obj->field_0x157 = 1;
    } else {
        obj->field_0x157 = 0;
    }
    w->fade_in_time = tbl->fade_in_time;
    w->keep_time = tbl->keep_time;
    w->field_0x5c = tbl->move_start;
    w->scale_start = tbl->scale_start;
    w->life = tbl->life;
    w->time = tbl->time;
    obj->model_info->color.r = (u8)w->r;
    obj->model_info->color.g = (u8)w->g;
    obj->model_info->color.b = (u8)w->b;
    obj->model_info->color.a = 0xFF;
    if (w->fade_in_time == 0) {
        obj->field_0x188 = w->a * (1.0f / 255.0f);
    } else {
        obj->field_0x188 = 0.0f;
    }
    obj->model_info->field_0x34 = tbl->blend;
    if (!(w->flag & 0x40)) {
        obj->light_info.mask = 0;
        obj->be_flag |= 0x20000;
    }
    w->center.x = tbl->prm_vec[0].x;
    w->center.y = tbl->prm_vec[0].y;
    w->center.z = tbl->prm_vec[0].z;
    w->center.x += tbl->prm_vec[2].x * fRandSeed1_1(seed);
    w->center.y += tbl->prm_vec[2].y * fRandSeed1_1(seed);
    w->center.z += tbl->prm_vec[2].z * fRandSeed1_1(seed);
    w->rate.x = tbl->prm_vec[1].x;
    w->rate.y = tbl->prm_vec[1].y;
    w->rate.z = tbl->prm_vec[1].z;
    PSVECScale(&w->rate, &w->rate, 0.1f);
    w->power = tbl->prm[0];
    w->spread = tbl->prm[1];
    w->random = tbl->prm[2];
    w->rot = tbl->prm[3];
    w->gravity = tbl->prm_int[0] * -0.1f;
    w->speed_rate = 1.0f - tbl->prm_int[1] * 0.001f;
    w->floor_height = tbl->prm_int[2];
    switch (tbl->parts_no) {
    case 0xFF:
        Efm05RotMatrix(obj, mtx);
        break;
    case 0xFD:
    case 0xFC:
    case 0xFB:
    case 0xFA:
    case 0xF9:
    case 0xF8:
        Efm05RotMatrix(obj, mtx);
        break;
    case 0xFE:
        break;
    default:
        if (model && tbl->parts_no < model->parts_num) {
            if (w->flag & 0x20) {
                cParts* parts = model->getPartsPtr(tbl->parts_no);
                Vec d;
                Mtx mat;
                RotMatrix(mat, model->ang);
                PSMTXMultVecSR(mat, &obj->pos, &d);
                mat[3][0] = parts->field_0x10[3][0];
                mat[3][1] = parts->field_0x10[3][1];
                mat[3][2] = parts->field_0x10[3][2];
                Efm05RotMatrix(obj, &mat);
            } else {
                Efm05RotMatrix(obj, &model->getPartsPtr(tbl->parts_no)->field_0x10);
            }
        } else {
            ObjMgr.destroy(obj);
            return NULL;
        }
        break;
    }
    cParts* parts = obj->parts;
    for (u32 i = 0; i < obj->parts_num; i++) {
        parts->brk.state = 0;
        parts = parts->next_parts;
    }
    obj->matUpdate();
    if (w->flag & 0x4) {
        EstSet(obj, 0xFFFFFFFF, NULL, NULL, tbl->prm_sub[0], tbl->prm_sub[1], 0, 0, obj, NULL);
    }
    if (tbl->prm_sub[2]) {
        EfmSetTexRender(obj, tbl->prm_sub[2] - 1);
    }
    obj->be_flag |= 0x1000;
    obj->move();
    return obj;
}

static float box_mass_rate = 1.0f;
static float box_inertia_rate = 2.0f;

/* A box that falls and turns like a solid body */
static cObj* Efm09Set(cObj* obj, cEspSeqTbl* tbl, cEffectCore* core, u32* seed, cModel* model, Mtx* mtx, u32 no, float rate)
{
    OBJ09_WORK* w = &((cObj09*)obj)->wk;
    obj->be_flag |= 0x10;
    w->core = *core;
    w->pos.x = tbl->pos.x;
    w->pos.y = tbl->pos.y;
    w->pos.z = tbl->pos.z;
    w->pos.x += tbl->pos_rand.x * fRandSeed1_1(seed);
    w->pos.y += tbl->pos_rand.y * fRandSeed1_1(seed);
    w->pos.z += tbl->pos_rand.z * fRandSeed1_1(seed);
    w->pos.y += 0.0001f;
    w->old_pos.x = w->pos.x;
    w->old_pos.y = w->pos.y;
    w->old_pos.z = w->pos.z;
    w->momentum.x = tbl->speed.x;
    w->momentum.y = tbl->speed.y;
    w->momentum.z = tbl->speed.z;
    w->momentum.x += tbl->speed_rand.x * fRandSeed1_1(seed);
    w->momentum.y += tbl->speed_rand.y * fRandSeed1_1(seed);
    w->momentum.z += tbl->speed_rand.z * fRandSeed1_1(seed);
    PSMTXIdentity(w->mat);
    w->field_0xa0.x = 0.0f;
    w->field_0xa0.y = 0.0f;
    w->field_0xa0.z = 0.0f;
    w->ang_speed.x = tbl->ang_speed.x;
    w->ang_speed.y = tbl->ang_speed.y;
    w->ang_speed.z = tbl->ang_speed.z;
    w->ang_speed.x += tbl->ang_speed_rand.x * fRandSeed1_1(seed);
    w->ang_speed.y += tbl->ang_speed_rand.y * fRandSeed1_1(seed);
    w->ang_speed.z += tbl->ang_speed_rand.z * fRandSeed1_1(seed);
    w->size.x = tbl->prm_vec[0].x * 100.0f + 250.0f;
    w->size.y = tbl->prm_vec[0].y * 100.0f + 250.0f;
    w->size.z = tbl->prm_vec[0].z * 100.0f + 250.0f;
    w->mass = w->size.x * w->size.y * w->size.z / 1000000000.0f;
    w->mass *= box_mass_rate;
    PSVECScale(&w->momentum, &w->momentum, w->mass * 100.0f);
    w->inertia.x = box_inertia_rate * w->mass * (w->size.y * w->size.y + w->size.z * w->size.z) / 12.0f;
    w->inertia.y = box_inertia_rate * w->mass * (w->size.x * w->size.x + w->size.z * w->size.z) / 12.0f;
    w->inertia.z = box_inertia_rate * w->mass * (w->size.x * w->size.x + w->size.y * w->size.y) / 12.0f;
    obj->sca = w->size;
    PSVECScale(&obj->sca, &obj->sca, 0.01f);
    if (tbl->tex_id == 0x7C) {
        obj->sca.x *= 0.05f;
        obj->sca.y *= 0.05f;
        obj->sca.z *= 0.05f;
    }
    if (tbl->tex_id == 0x21) {
        obj->sca.x *= 0.5f;
        obj->sca.y *= 0.5f;
        obj->sca.z *= 0.5f;
    }
    obj->move();
    return obj;
}

/* Shows a model as an effect, without an effect file. */
int SetEffModel(u32 adr, u32 tpl, tagVec* pos, tagVec* ang)
{
    cObj* obj = ObjMgr.createBack(cObjMgr::ID_OBJ04);
    if (obj) {
        if (!obj->modelInit(adr, tpl)) {
            ObjMgr.destroy(obj);
            return 0;
        }
        obj->atari_info.off();
        obj->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x10);
        obj->id = cObjMgr::ID_OBJ04;
        obj->setNoSuspend(1);

        OBJ04_WORK* w = &((cObj04*)obj)->wk;
        w->core.field_0x00 = 1;
        obj->be_flag |= 0x4000;
        w->parts_no = 0;
        w->flag = 0;
        obj->pos = *(Vec*)pos;
        w->speed_rate = 0.0f;
        obj->ang = *(Vec*)ang;
        w->width = 1.0f;
        w->height = 1.0f;
        w->scale = 1.0f;
        w->start_color.r = 0xFF;
        w->start_color.g = 0xFF;
        w->start_color.b = 0xFF;
        w->start_color.a = 0xFF;
        w->r = w->start_color.r;
        w->g = w->start_color.g;
        w->b = w->start_color.b;
        w->a = w->start_color.a;
        w->r_rate = 1.0f;
        w->g_rate = 1.0f;
        w->b_rate = 1.0f;
        w->a_rate = 1.0f;
        obj->field_0x157 = 1;
        obj->model_info->color.r = (u8)w->r;
        obj->model_info->color.g = (u8)w->g;
        obj->model_info->color.b = (u8)w->b;
        obj->model_info->color.a = 0xFF;
        if (w->fade_in_time == 0) {
            obj->field_0x188 = w->a * (1.0f / 255.0f);
        } else {
            obj->field_0x188 = 0.0f;
        }
        obj->sca.y = w->height * w->scale;
        obj->sca.z = obj->sca.x = w->width * w->scale;
        w->parent = pEffParentWorld;
        obj->move();
    }
    return (int)obj;
}

/* Lays a texture that the game draws itself over the model. */
static void EfmSetTexRender(cObj* obj, u32 no)
{
    TEXBLEND_TBL* tbl = &efm_blend_tbl;
    TexRenderMng* tex = GetTexRenderMgrAddr(no);
    if (tex->used) {
        tbl->field_0x00 = 1;
        tbl->field_0x04 = 0xF7;
        tbl->field_0x01 = 0;
        tbl->field_0x05 = tex->field_0x58;
        obj->model_info->setTexBlendTbl(tbl);
        obj->model_info->setBlendRatio(0xFF);
        obj->field_0x15c_b[2] = 1;
        obj->field_0x15c_b[3] = 0xF;
        obj->field_0x160 = 0xB4;
    }
}
