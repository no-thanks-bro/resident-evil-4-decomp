/* The objects of a room from its file, and what lets them move. */
#include "scr_smd.h"
#include "global.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "motion.h"
#include "new.h"
#include "obj.h"
#include "ps2_dealtim2.h"
#include "vu0math.h"

enum {
    SMD_GROUP_NUM = 250,
    SMD_GROUP_NO = 0xFE, /* belongs to no group */
    SMD_GROUP_OFF = 0xFF /* no object */
};

static cSmd* pSmd;
static cSmd* pSmdCommon;
static cSmxData* pSmx;
static cObj** pGroupObj;
static cObj** pObj;
static int objNum;

static int setupObj(int no);
static int setObj(cObjScr* obj, SMD_WORK* wk);
static void setSmx(cObjScr* obj, int group);
static void setSmxData(cObjScr* obj, SMX_DATA* data);

u32 DmyZeroTpl[] = { 0x0020AF30, 0, 0x0C, 0 };

int SmdInit(cSmd* smd, cSmxData* smx, cSmd* common)
{
    if (smd == NULL) {
        pSmd = NULL;
        return 0;
    }
    pSmd = smd;
    pSmx = smx;
    pSmdCommon = common;
    pGroupObj = (cObj**)mem_alloc(SMD_GROUP_NUM * sizeof(cObj*), NULL, 0, true, 13, 16);
    objNum = pSmd->getWorkNum();
    pObj = (cObj**)mem_alloc(objNum * sizeof(cObj*), NULL, 0, true, 13, 16);
    SmdClear(0);
    return objNum;
}

void SmdClear(int mode)
{
    switch (mode) {
    case 0:
        memset(pGroupObj, 0, SMD_GROUP_NUM * sizeof(cObj*));
        memset(pObj, 0, objNum * sizeof(cObj*));
        break;
    case 1:
        for (int i = 0; i < SMD_GROUP_NUM; i++) {
            if (pGroupObj[i]) {
                if (pGroupObj[i]->smd_no != -1) {
                    pGroupObj[i] = NULL;
                }
            }
        }
        break;
    }
}

static void initObj(cObj* obj)
{
    obj->setNoSuspend(1);
    obj->model_type = 2;
    obj->ot_kind = 3;
    obj->type = 0;
    obj->smd_no = -2;
}

void SmdSetup(int no)
{
    if (pSmd) {
        setupObj(no);
    }
}

static int setupObj(int no)
{
    SMD_WORK* wk = pSmd->getWorkPtr(0);

    for (int i = 0; i < pSmd->num; i++, wk++) {
        if (wk->group == SMD_GROUP_OFF) {
            continue;
        }
        cObjScr* obj = (cObjScr*)ScrMgr.createBack(cObjMgr::ID_SCR);
        if (obj == NULL) {
            continue;
        }
        initObj(obj);
        if (pGroupObj[wk->group] == NULL && wk->group != SMD_GROUP_NO) {
            pGroupObj[wk->group] = obj;
        }
        pObj[i] = obj;
        if (obj->smd_no != -2 && obj->smd_no != no) {
            continue;
        }
        obj->smd_no = no;
        if (!setObj(obj, wk)) {
            return -1;
        }
        if (pSmx) {
            if (wk->group != SMD_GROUP_NO) {
                setSmx(obj, wk->group);
            }
        }
        if (obj->type == 0) {
            obj->be_flag &= ~BE_MOVE;
        }
        obj->matUpdate();
    }
    return 0;
}

static int setObj(cObjScr* obj, SMD_WORK* wk)
{
    u32 bin;
    u32 tpl;

    obj->be_flag |= BE_MODEL;
    obj->be_flag &= ~BE_MOVE;
    obj->flag = wk->flag;
    if (pSmd->version < 0x20) {
        if (wk->mot_no == 0) {
            wk->mot_no = 0xFF;
        }
    }
    if (wk->bin_no == 0xFF) {
        wk->bin_no = 0;
    }
    if (wk->tpl_no == 0xFF) {
        wk->tpl_no = 0;
    }
    if (wk->flag & 0x10) {
        bin = pSmdCommon->getBinPtr(wk->bin_no);
        obj->be_flag |= 0x80000;
    } else {
        bin = pSmd->getBinPtr(wk->bin_no);
    }
    if (wk->flag & 0x10) {
        tpl = (u32)DmyZeroTpl;
    } else {
        tpl = pSmd->getTplPtr(wk->tpl_no);
    }
    if (!obj->modelInit(bin, tpl)) {
        ScrMgr.destroy(obj);
        return 0;
    }
    if (pSmdCommon) {
        u32* table = (u32*)((u32)pSmdCommon + pSmdCommon->tpl_ofs);
        TEXPalette* palette = (TEXPalette*)((u32)table + table[0]);
        if (obj->model_info->tex_palette->num == 0) {
            PS2TEX::Assign(palette);
            obj->model_info->tex_palette = palette;
        } else {
            PS2TEX::Assign(palette);
            obj->model_info->addTplAddr((u32)palette);
        }
    }
    if (wk->mot_no != 0xFF) {
        u32 mot;
        if (wk->flag & 0x40) {
            mot = pSmdCommon->getMotPtr(wk->mot_no);
        } else {
            mot = pSmd->getMotPtr(wk->mot_no);
        }
        if (mot) {
            MotionSetCore(obj, &obj->motion, (void*)mot, NULL, 0, 5, 0);
        }
    }
    obj->pos = wk->pos;
    obj->ang = wk->ang;
    obj->sca = wk->sca;

    cBoundingBox* box = &obj->model_info->bounding_box;
    Vec size;
    size.x = box->size.x;
    size.y = box->size.y;
    size.z = box->size.z;
    obj->light_info.init2(2, 1, &box->center, &size, 0x10);
    obj->matUpdate();
    obj->light_info.updateMatrix(obj);
    return 1;
}

void SmxSetFlag(cObj* obj, u32 flag)
{
    if (flag & 0x1) {
        obj->be_flag |= BE_FOOT_SHADOW;
    }
    if (flag & 0x4) {
        obj->be_flag |= 0x2000000;
    } else {
        obj->be_flag &= ~0x2000000;
    }
    if (flag & 0x8) {
        obj->alpha_ref = 0x80;
    }
    if (flag & 0x10) {
        obj->be_flag |= BE_NO_LIGHT;
    }
    if (flag & 0x20) {
        ((cObjScr*)obj)->flag |= 1;
    }
    if (flag & 0x40) {
        obj->z_mask = 1;
    }
    if (flag & 0x80) {
        obj->model_type = 5;
    }
}

static void setSmx(cObjScr* obj, int group)
{
    SMX_DATA* data = pSmx->data;

    for (int i = 0; i < pSmx->num; i++, data++) {
        if (data->group == group) {
            setSmxData(obj, data);
            return;
        }
    }
}

static void setSmxData(cObjScr* obj, SMX_DATA* data)
{
    if (data->group >= SMD_GROUP_NUM || !IsValidAdr(obj) || !obj->isAlive()) {
        return;
    }
    obj->type = data->type;
    obj->light_info.mask = data->light_mask;
    obj->ot_kind = data->ot_kind;
    SmxSetFlag(obj, data->flag);
    obj->field_0x15d = data->field_0x03;

    cModelInfo* info = obj->model_info;
    if (info) {
        info->color = data->color;
        if (info->color.r == 0 && info->color.g == 0 && info->color.b == 0) {
            info->color.r = 0xFF;
            info->color.g = 0xFF;
            info->color.b = 0xFF;
        }
        info->color2 = data->work.color;
        if (info->color2.r == 0 && info->color2.g == 0 && info->color2.b == 0) {
            info->color2.a = 0;
        } else {
            info->color2.a = 0xFF;
        }
        info->alpha_type = info->color.a;
        info->color.a = 0xFF;
        info->tex_speed_u = data->field_0x88;
        info->tex_speed_v = data->field_0x8c;
        if (info->tex_speed_u > 2.0f) {
            info->tex_speed_u = 0.0f;
        }
        if (info->tex_speed_v > 2.0f) {
            info->tex_speed_v = 0.0f;
        }
        if (data->field_0x88 != 0.0f || data->field_0x8c != 0.0f) {
            info->blend_flag |= 1;
        }
    }
    obj->work = data->work;
    if (obj->type) {
        obj->be_flag |= BE_MOVE;
    }
}

/* For the tools: the name of a way to move.
   GUESS: the game removed this function; known are only the names. */
const char* SmxGetTypeName(u8 type)
{
    switch (type) {
    case 0:
        return "NORMAL";
    case 1:
        return "ROTATE";
    case 2:
        return "SWING ROT";
    case 3:
        return "----";
    default:
        return "MIRROR";
    }
}

/* ... and the version of a file that they write.
   GUESS: the game removed this function; known is only the number. */
void SmxSetVersion(cSmxData* smx)
{
    static const u8 version = 0x10;

    memcpy(&smx->version, &version, sizeof(version));
}

cObj* SmdGetObjPtr(int no)
{
    if ((u32)no >= SMD_GROUP_NUM) {
        if (DBG_CK(DEBUG_FLAG_00)) {
            if (!DBG_CK(DEBUG_FLAG_06)) {
                return NULL;
            }
        }
        no = 0;
    }

    cObj* obj = pGroupObj[no];
    if (!IsValidAdr(obj)) {
        if (!DBG_CK(DEBUG_FLAG_00) || !DBG_CK(DEBUG_FLAG_06)) {
            return NULL;
        }
        return NULL;
    }
    return obj;
}

int SmdGetObjNum()
{
    return objNum;
}

SMD_WORK* cSmd::getWorkPtr(int no)
{
    if ((flag & 1) == 0) {
        return (SMD_WORK*)&table_num + no;
    }
    return (SMD_WORK*)(((u32)this + table_num * 4 + 0x23) & ~0xF);
}

u32 cSmd::getBinPtr(int no)
{
    u32* table = (u32*)((u32)this + bin_ofs);
    return (u32)table + table[no];
}

u32 cSmd::getTplPtr(int no)
{
    u32* table = (u32*)((u32)this + tpl_ofs);
    return (u32)table + table[no];
}

u32 cSmd::getMotPtr(int no)
{
    u32* table = (u32*)((u32)this + mot_ofs);
    return (u32)table + table[no];
}

u32 cSmd::getWorkNum()
{
    u32 n = num;

    if (flag & 1) {
        u32* p = &table_num;
        for (u32 i = 0; i < p[0]; i++) {
            n += p[i + 1];
        }
    }
    return n;
}

SMD_WORK* SmdGetWorkPtr(int group)
{
    for (u32 i = 0; i < pSmd->getWorkNum(); i++) {
        SMD_WORK* wk = pSmd->getWorkPtr(i);
        if (wk->group == group) {
            return wk;
        }
    }
    return NULL;
}

cObj* SmdGetGroupObjPtr(int group)
{
    return pGroupObj[group];
}

cObj* SmdGetGroupObjPtr2(int group)
{
    if ((u32)group >= SMD_GROUP_NUM) {
        return NULL;
    }
    return pGroupObj[group];
}

cObj* SmdGetGroupNext(cObj* obj)
{
    if ((((cObjScr*)obj)->flag & 4) == 0) {
        return NULL;
    }
    return ScrMgr.getPrevWork(obj);
}

void SmdSetTrans(int group, int on)
{
    cObj* obj = SmdGetGroupObjPtr(group);

    do {
        if (on == 1) {
            obj->be_flag |= BE_TRANS;
        } else {
            obj->be_flag &= ~BE_TRANS;
        }
        obj = SmdGetGroupNext(obj);
    } while (obj);
}

cObj* SetObjSmd(u32 bin, u32 tpl, const tagVec& pos, const tagVec& ang, u8 light, bool front)
{
    cObj* obj;

    if (front == true) {
        obj = ObjMgr.create(cObjMgr::ID_SCR);
    } else {
        obj = ObjMgr.createBack(cObjMgr::ID_SCR);
    }
    if (obj) {
        if (obj->modelInit(bin, tpl)) {
            obj->pos = pos;
            obj->ang = ang;
            obj->setNoSuspend(1);
            obj->smd_no = -1;
            obj->be_flag |= BE_MOVE;

            cBoundingBox* box = &obj->model_info->bounding_box;
            Vec size;
            Vec center;
            size.x = box->size.x;
            size.y = box->size.y;
            size.z = box->size.z;
            PSVECSubtract(&box->center, &obj->parts->pos, &center);
            obj->light_info.init2(2, 1, &center, &size, light);
            return obj;
        }
        ObjMgr.destroy(obj);
    }
    return NULL;
}
