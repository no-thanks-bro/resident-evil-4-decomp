#include "model.h"
#include "include_asm.h"
#include "light_area.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "ps2_dealtim2.h"
#include "ps2mtx.h"
#include "player.h"
#include "vu0math.h"
#include "vu0model.h"

cPtr<cModInfoMgr> cModel::mm = { &ModInfoMgr };
cPtr<cPartsMgr> cModel::pm = { &PartsMgr };

static _GXColor default_color = { 0xFF, 0xFF, 0xFF, 0xFF };

cPartsMgr PartsMgr;
cModInfoMgr ModInfoMgr;

cModel::cModel()
{
    parts = NULL;
    field_0x11f = 0xFF;
    r_no[0] = 0;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
    id = 0;
    field_0x11d = 0;
    parts_num = 0;
    field_0x120.x = 0.0f;
    field_0x120.y = 0.0f;
    field_0x120.z = 0.0f;
    old_pos.x = 0.0f;
    old_pos.y = 0.0f;
    old_pos.z = 0.0f;
    field_0x140.x = 0.0f;
    field_0x140.y = 0.0f;
    field_0x140.z = 0.0f;
    field_0x150 = NULL;
    field_0x155 = 0;
    field_0x156 = 0;
    field_0x157 = 0;
    field_0x158 = 0;
    field_0x15c_b[0] = 0;
    field_0x15c_b[1] = 0;
    field_0x15c_b[2] = 0;
    field_0x15c_b[3] = 0;
    field_0x164 = 0;
    field_0x170.x = 0.0f;
    field_0x170.y = 0.0f;
    field_0x170.z = 0.0f;
    field_0x180_b[0] = 0;
    field_0x180_b[1] = 0;
    field_0x180_b[2] = 0;
    field_0x180_b[3] = 0;
    field_0x184 = 0;
    field_0x188 = 0.0f;
    model_info = NULL;
    field_0x194 = 0;
    memset(&motion, 0, sizeof(MOTION_INFO));
    motion.field_0xd8 = 1.0f;
    field_0x3ac = 0xFFFF;
    field_0x310 = NULL;
    field_0x314 = 0;
    field_0x390 = 0;
    field_0x394 = 0;
    field_0x3b4 = 0;
    motion.field_0xe4 = NULL;
}

static void setPlayerParts(cModel* model)
{
    for (u32 i = 0x22; i < 0x40; i++) {
        cParts* p = model->getPartsPtr(i);
        if (p) {
            p->field_0x114 |= 0x2;
        }
    }
}

cModelInfo* cModel::modelInit(u32 bin, u32 tpl)
{
    if (bin == 0) {
        return NULL;
    }
    if (tpl == 0) {
        return NULL;
    }
    if (model_info) {
        releaseModelInfo();
    }
    cModelInfo* info = mm->create(bin, tpl);
    if (info == NULL) {
        return NULL;
    }
    addModel(info);
    if (initJoint((cModelData*)bin) != true) {
        releaseModelInfo();
        return NULL;
    }
    field_0x18c = field_0x188 = 1.0f;
    be_flag |= 0x6;
    field_0x155 = 0;
    field_0x15c_b[1] = 0;
    if (field_0x156 == 0) {
        be_flag |= 0x10;
    }
    field_0x194 = 0;
    field_0x158 = 0;
    if (this == pPL) {
        setPlayerParts(this);
    }
    return info;
}

bool cModel::initJoint(cModelData* data)
{
    releaseJoint();
    parts_num = data->parts_num;
    if (parts_num == 0) {
        return true;
    }
    if (!makePartsList(0)) {
        parts_num = 0;
        parts = NULL;
        return false;
    }
    setPartsParent();
    setPartsOffset(data);
    setJointInfo(data);
    return true;
}

void cModel::releaseJoint()
{
    if (parts) {
        releasePartsList(0);
    }
}

void cModel::setPartsOffset(cModelData* data)
{
    JOINT_DATA* joint = (JOINT_DATA*)((u32)data + data->joint_offset);
    cParts* p = parts;

    for (u32 i = 0; i < parts_num; i++) {
        p->pos.x = joint->x;
        p->pos.y = joint->y;
        p->pos.z = joint->z;
        joint++;
        p = p->next_parts;
    }
    PSMTXTrans(field_0x10, 0.0f, 0.0f, 0.0f);
    for (p = parts; p; p = p->next_parts) {
        PSMTXIdentity(p->field_0x120);
        PSVECScale(&p->pos, (Vec*)p->field_0x120[3], -1.0f);
        p->field_0x120[3][3] = 1.0f;
        if (p->parent != this) {
            PSMTXConcat(((cParts*)p->parent)->field_0x120, p->field_0x120, p->field_0x120);
        }
    }
    PSMTXTrans(field_0x10, pos.x, pos.y, pos.z);
    partsMatCalc();
    partsWorldCalc();
    for (p = parts; p; p = p->next_parts) {
        p->field_0xa0 = p->world;
        p->field_0xb0 = p->world;
    }
}

void cModel::setPartsParent()
{
    cModelData* data = model_info->model_data;
    JOINT_DATA* joint = (JOINT_DATA*)((u32)data + data->joint_offset);
    cParts* p = parts;

    for (u32 i = 0; i < parts_num; i++) {
        u8 no = joint->parent;
        if (no >= 0xFF) {
            p->parent = this;
        } else {
            p->parent = getPartsPtr(no);
        }
        p = p->next_parts;
        joint++;
    }
}

void cModel::partsMatCalc()
{
    for (cParts* p = parts; p; p = p->next_parts) {
        RotMatrix(p->field_0x50, p->ang);
        TransMatrix(p->field_0x50, p->pos);
        ScaleMatrix(p->field_0x50, p->sca);
        PSMTXCopy(p->field_0x50, p->field_0x10);
    }
}

INCLUDE_ASM(matBlend__6cModelfUi);

inline bool cModel::isTrans() const
{
    return (be_flag & 0x2) && be_flag;
}

/* The model itself for a negative number */
inline cParts* cModel::getPartsPtr(int no) const
{
    cParts* p = parts;

    if (no < 0) {
        return (cParts*)this;
    }
    if (p == NULL) {
        return NULL;
    }
    if (be_flag & 0x2000) {
        p += no;
    } else {
        while (no--) {
            p = p->next_parts;
        }
    }
    return p;
}

void cModel::zeroPartsPosInit(tagVec& pos, tagVec& ang)
{
    setPos(pos);
    setAng(ang);
    MotionClear(this, 0);
    matUpdate();
}

INCLUDE_ASM(partsWorldCalc__6cModel);

void cModel::setParent(cCoord* coord, tagVec& pos, tagVec& ang)
{
    cParts* p = parts;

    p->parent = coord;
    p->pos = pos;
    p->ang = ang;
}

void cModel::setParent(cModel* model, u32 no, tagVec& pos, tagVec& ang)
{
    setParent(model->getPartsPtr(no), pos, ang);
}

void cModel::updateOldPos()
{
    old_pos = pos;
    for (cParts* p = parts; p; p = p->next_parts) {
        ShiftVec(p->field_0xb0, p->field_0xa0, p->world);
    }
}

void cModel::setPos(const tagVec& v)
{
    Vec d;

    PSVECSubtract((Vec*)&v, &pos, &d);
    cParts* p = parts;
    if (PSVECMag(&d) != 0.0f) {
        PSVECAdd(&pos, &d, &pos);
        PSVECAdd(&old_pos, &d, &old_pos);
        for (; p; p = p->next_parts) {
            PSVECAdd(&p->world, &d, &p->world);
            p->field_0xa0 = p->world;
            p->field_0x10[3][0] += d.x;
            p->field_0x10[3][1] += d.y;
            p->field_0x10[3][2] += d.z;
        }
        field_0x10[3][0] = pos.x;
        field_0x10[3][1] = pos.y;
        field_0x10[3][2] = pos.z;
        field_0x10[3][3] = 1.0f;
    }
    light_info.updateMatrix(this);
    atari_info.field_0x2a |= 1;
}

void cModel::setAng(const tagVec& v)
{
    ang = v;
    matUpdate();
}

void cModel::setSca(const tagVec& v)
{
    sca = v;
    matUpdate();
}

void cModel::addModel(cModelInfo* info)
{
    if (model_info == NULL) {
        model_info = info;
        return;
    }
    cModelInfo* p = model_info;
    while (p->next_info) {
        p = p->next_info;
    }
    p->next_info = info;
}

/* Remembers where a part is now; partsFixAdjust() moves the model so that it is there again. */
void cModel::partsFixMemory(u32 no)
{
    if (parts == NULL) {
        field_0x164 = 0;
        return;
    }
    field_0x170 = getPartsPtr(no)->world;
    field_0x164 = no + 1;
}

void cModel::partsFixAdjust()
{
    Vec d;

    if (field_0x164) {
        cParts* p = getPartsPtr(field_0x164 - 1);
        d.x = p->world.x - field_0x170.x;
        d.z = p->world.z - field_0x170.z;
        pos.x -= d.x;
        pos.z -= d.z;
        PartsWorldPosCalc(this);
        field_0x164 = 0;
    }
}

void cModel::push()
{
    if (isAlive()) {
        be_flag &= ~0x22;
        releasePartsList(0);
        releaseModelInfo();
    }
}

cModelInfo::cModelInfo()
{
    color = default_color;
    PSMTXIdentity(field_0xf0);
    be_flag |= 0x8;
    field_0x44 = 1.0f;
}

void cModelInfo::init(u32 bin, u32 tpl)
{
    model_data = (cModelData*)bin;
    tex_palette = (TEXPalette*)tpl;
    PS2TEX::Assign((TEXPalette*)tpl);
    field_0x20 = (MODEL_MATERIAL*)(bin + model_data->field_0x0c);
    field_0x2c = bin + model_data->field_0x10;
    field_0x28 = model_data->field_0x0a;
    field_0x30 = model_data->field_0x14;
    if (model_data->field_0x20) {
        field_0x24 = bin + model_data->field_0x20;
        be_flag |= 0x2;
    }
    field_0x34 = 0;
    getBoundingBox(model_data, &bounding_box);
}

void cModelInfo::addTplAddr(u32 addr)
{
    tpl_addr = addr;
    field_0x48 = *(s32*)(addr + 4);
}

void cModelInfo::setTexBlendTbl(TEXBLEND_TBL* tbl)
{
    blend_flag |= 0x4;
    blend_tbl = tbl;
}

void cModelInfo::setBlendRatio(u16 ratio)
{
    blend_ratio = ratio;
    if (ratio == 0) {
        blend_flag &= ~0x4;
    } else {
        blend_flag |= 0x4;
    }
}

void cModelInfo::setBlendType(TEXANM_BLND_TYPE type)
{
    blend_type = type;
}

void cModelInfo::setSpecular(u8 r, u8 g, u8 b)
{
    MODEL_MATERIAL* m = field_0x20;
    u32 n = model_data->field_0x0a;

    for (u32 i = 0; i < n; i++, m++) {
        m->specular_r = r;
        m->specular_g = g;
        m->specular_b = b;
    }
}

int cModel::deleteModelData(cModelData* data)
{
    cModelInfo* prev = NULL;
    cModelInfo* p = model_info;

    if (p->model_data == data) {
        model_info = p->next_info;
        mm->destroy(p);
        return 1;
    }
    while (p) {
        if (p->model_data == data) {
            prev->next_info = p->next_info;
            mm->destroy(p);
            return 1;
        }
        prev = p;
        p = p->next_info;
    }
    return 0;
}

int cModel::deleteModelInfo(cModelInfo* info)
{
    cModelInfo* prev = NULL;
    cModelInfo* p = model_info;

    if (p == info) {
        model_info = p->next_info;
        mm->destroy(p);
        return 1;
    }
    while (p) {
        if (p == info) {
            prev->next_info = p->next_info;
            mm->destroy(p);
            return 1;
        }
        prev = p;
        p = p->next_info;
    }
    return 0;
}

int cModel::swapModelInfo(cModelData* data, cModelInfo* info)
{
    cModelInfo* prev = NULL;
    cModelInfo* p = model_info;

    if (p->model_data == data) {
        model_info = p->next_info;
        mm->destroy(p);
        addModel(info);
        return 1;
    }
    while (p) {
        if (p->model_data == data) {
            prev->next_info = info;
            info->next_info = p->next_info;
            mm->destroy(p);
            return 1;
        }
        prev = p;
        p = p->next_info;
    }
    return 0;
}

void cModel::releaseModelInfo()
{
    cModelInfo* p = model_info;

    while (p) {
        cModelInfo* info = p;
        p = p->next_info;
        mm->destroy(info);
    }
    model_info = NULL;
}

bool cModel::makePartsList(u8 num)
{
    if (num == 0) {
        num = parts_num;
    }
    cParts* p = (cParts*)this;
    p->next_parts = pm->createSequential(num);
    if (p->next_parts) {
        p->be_flag |= 0x2000;
    } else {
        for (u32 i = 0; i < num; i++) {
            cParts* next = pm->create();
            if (next == NULL) {
                releasePartsList(0);
                return false;
            }
            p->next_parts = next;
            p = next;
        }
    }
    return true;
}

void cModel::setJointInfo(cModelData* data)
{
    if (data->field_0x18 == 0x20030818) {
        if (data->field_0x1c) {
            field_0x318 = (cModelData*)((u32)data + data->field_0x1c);
        } else {
            field_0x318 = NULL;
        }
        if (data->field_0x2c) {
            field_0x314 = data->field_0x2c + 4;
        } else {
            field_0x314 = 0;
        }
    } else {
        field_0x318 = NULL;
        field_0x314 = 0;
    }
}

void cModel::releasePartsList(u32 no)
{
    cParts* p = getPartsPtr(no);

    if ((u32)p < 0x100000 || (u32)p > 0x7FFFFFF) {
        return;
    }
    while (p) {
        cParts* q = p;
        p = p->next_parts;
        pm->destroy(q);
    }
    if (no == 0) {
        parts = NULL;
        parts_num = 0;
    } else {
        getPartsPtr(no - 1)->next_parts = NULL;
    }
}

void cModel::motionSet(u32 data, u8 a, u16 b, u16 c, u32 d)
{
    MotionSetCore(this, &motion, (void*)data, (void*)d, a, c, b);
}

int cModel::motionMove()
{
    return MotionMove(this, NULL);
}

void cModel::motionPause()
{
    MotionPause(this);
}

void cModel::matUpdate()
{
    RotMatrix(field_0x50, ang);
    TransMatrix(field_0x50, pos);
    ScaleMatrix(field_0x50, sca);
    PSMTXCopy(field_0x50, field_0x10);
    if (parts) {
        partsMatCalc();
        partsWorldCalc();
    }
    light_info.updateMatrix(this);
}

cParts::cParts()
{
}

void getBoundingBox(cModelData* data, cBoundingBox* box)
{
    cBoundingBox* src = (cBoundingBox*)((u32)data + data->field_0x28);

    box->field_0x00.x = src->field_0x00.x;
    box->field_0x00.y = src->field_0x00.y;
    box->field_0x00.z = src->field_0x00.z;
    box->field_0x10.x = src->field_0x10.x;
    box->field_0x10.y = src->field_0x10.y;
    box->field_0x10.z = src->field_0x10.z;
}

cPartsMgr::cPartsMgr() : cManager<cParts>(sizeof(cParts), 0)
{
}

void cPartsMgr::log(char* format, ...)
{
}

int cPartsMgr::construct(cParts* p, u32 id)
{
    new (p) cParts;
    return 1;
}

/* A row of parts that lie one behind the other */
cParts* cPartsMgr::createSequential(u32 count)
{
    for (u32 i = 0; i < num - 1 - count; i++) {
        if (at(i)->isEmpty()) {
            bool found = true;
            u32 j;
            for (j = 0; j < count; j++) {
                if (!at(i + j)->isEmpty()) {
                    found = false;
                }
            }
            if (found) {
                cParts* first = create(0, i);
                cParts* p = first;
                for (j = 1; j < count; j++) {
                    p->next_parts = create(0, i + j);
                    p = p->next_parts;
                }
                return first;
            }
        }
    }
    return NULL;
}

cModInfoMgr::cModInfoMgr() : cManager<cModelInfo>(sizeof(cModelInfo), 0)
{
}

void cModInfoMgr::log(char* format, ...)
{
}

int cModInfoMgr::construct(cModelInfo* p, u32 id)
{
    new (p) cModelInfo;
    return 1;
}

cModelInfo* cModInfoMgr::create(u32 bin, u32 tpl)
{
    cModelInfo* p = cManager<cModelInfo>::create();

    if (p) {
        p->init(bin, tpl);
    }
    return p;
}

cParts* GetPartsAddr(cParts* p, u32 no)
{
    while (no--) {
        p = p->next_parts;
    }
    return p;
}

cModelInfo* GetModelInfoAddr(cModelInfo* p, u32 no)
{
    while (no--) {
        p = p->next_info;
    }
    return p;
}

void ModelInfoSetTrans(cModel* model, u32 no, bool on)
{
    cModelInfo* p = GetModelInfoAddr(model->model_info, no);

    if (p) {
        if (on == true) {
            p->be_flag |= 0x8;
        } else {
            p->be_flag &= ~0x8;
        }
    }
}
