#include "model.h"
#include "light_area.h"
#include "eeregs.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "ps2_dealtim2.h"
#include "ps2mtx.h"
#include "player.h"
#include "vu0math.h"
#include "vu0model.h"
#include "vu0ps2mtx.h"

cPtr<cModInfoMgr> cModel::mm = { &ModInfoMgr };
cPartsMgr* cModel::pm = &PartsMgr;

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

inline void SetMatrix(Mtx m, const Vec &x, const Vec &y, const Vec &z, const Vec &trans)
{
    m[0][0] = x.x;
    m[0][1] = x.y;
    m[0][2] = x.z;
    m[0][3] = 0.0f;
    m[1][0] = y.x;
    m[1][1] = y.y;
    m[1][2] = y.z;
    m[1][3] = 0.0f;
    m[2][0] = z.x;
    m[2][1] = z.y;
    m[2][2] = z.z;
    m[2][3] = 0.0f;
    m[3][0] = trans.x;
    m[3][1] = trans.y;
    m[3][2] = trans.z;
    m[3][3] = 1.0f;
}

void cModel::matBlend(float ratio, u32 marked)
{
    for (cParts* p = parts; p; p = p->next_parts) {
        if (p->field_0x114 & 0x3000000) {
            continue;
        }
        if (marked && !(p->field_0x114 & 0x80000000)) {
            continue;
        }
        if (ratio == 1.0f) {
            RotMatrix(p->field_0x50, p->ang);
            TransMatrix(p->field_0x50, p->pos);
            ScaleMatrix(p->field_0x50, p->sca);
            continue;
        }
        bool same_sca = (p->sca.x == p->field_0x230.x && p->sca.y == p->field_0x230.y && p->sca.z == p->field_0x230.z);
        bool same_pos = (p->pos.x == p->field_0x210.x && p->pos.y == p->field_0x210.y && p->pos.z == p->field_0x210.z);
        bool same_ang = (p->ang.x == p->field_0x220.x && p->ang.y == p->field_0x220.y && p->ang.z == p->field_0x220.z);
        if (same_sca && same_pos && same_ang) {
            continue;
        }
        Mtx m;
        Quaternion now, old, q;
        Vec scale;
        if (!same_sca) {
            Vec x, y, z, trans;
            f32 inv;
            f32 (*mtx)[4] = p->field_0x50;
            x.x = p->field_0x50[0][0];
            x.y = p->field_0x50[0][1];
            x.z = p->field_0x50[0][2];
            scale.x = PSVECMag(&x);
            y.x = p->field_0x50[1][0];
            y.y = p->field_0x50[1][1];
            y.z = p->field_0x50[1][2];
            scale.y = PSVECMag(&y);
            z.x = p->field_0x50[2][0];
            z.y = p->field_0x50[2][1];
            z.z = p->field_0x50[2][2];
            scale.z = PSVECMag(&z);
            trans.x = p->field_0x50[3][0];
            trans.y = p->field_0x50[3][1];
            trans.z = p->field_0x50[3][2];
            if (scale.x != 0.0f && scale.y != 0.0f && scale.z != 0.0f) {
                if (scale.x != 1.0f) {
                    inv = 1.0f / scale.x;
                    PSVECScale(&x, &x, inv);
                }
                if (scale.y != 1.0f) {
                    inv = 1.0f / scale.y;
                    PSVECScale(&y, &y, inv);
                }
                if (scale.z != 1.0f) {
                    inv = 1.0f / scale.z;
                    PSVECScale(&z, &z, inv);
                }
                SetMatrix(mtx, x, y, z, trans);
            }
            PSVECScale(&scale, &scale, 1.0f - ratio);
            PSVECScale(&p->sca, &p->sca, ratio);
            PSVECAdd(&p->sca, &scale, &p->sca);
        }
        if (!same_pos) {
            LerpVec(&p->pos, (Vec*)p->field_0x50[3], &p->pos, ratio);
        }
        if (!same_ang) {
            RotMatrix(m, p->ang);
            C_QUATMtx(&now, m);
            C_QUATMtx(&old, p->field_0x50);
            C_QUATSlerp(&now, &old, &q, 1.0f - ratio);
            PSMTXQuat(p->field_0x50, &q);
        } else {
            RotMatrix(p->field_0x50, p->ang);
        }
        TransMatrix(p->field_0x50, p->pos);
        ScaleMatrix(p->field_0x50, p->sca);
    }
}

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

/* Sine and cosine of an angle go into the registers, for the rotation behind them. */
inline void PartsSin(f32 x)
{
    if (x > PI / 2) {
        x -= (s32)(x / (2 * PI)) * (2 * PI);
        if (x > PI * 3 / 2) {
            x -= 2 * PI;
        }
        if (x > PI / 2) {
            x = PI - x;
        }
    } else if (x < -PI / 2) {
        x -= (s32)(x / (2 * PI)) * (2 * PI);
        if (x < -PI * 3 / 2) {
            x += 2 * PI;
        }
        if (x < -PI / 2) {
            x = -PI - x;
        }
    }
    const tagVec c = { 2.60190291e-06f, -0.00019807418f, 0.00833302457f, -0.166666552f };
    SetPartsSin(x, c);
}

inline void PartsCos(f32 x)
{
    bool minus = false;

    MAKE_ABS(x);
    if (x > 2 * PI) {
        x -= (s32)(x / (2 * PI)) * (2 * PI);
    }
    if (x > PI) {
        x = 2 * PI - x;
    }
    if (x > PI / 2) {
        x = PI - x;
        minus = true;
    }
    const tagVec c = { 2.48015876e-05f, -0.00138888892f, 0.0416666679f, -0.5f };
    x = PartsCosSeries(x, c);
    if (minus) {
        x = -x;
    }
    SetPartsCos(x);
}

inline void RotPartsX(Mtx m, f32 rad)
{
    PartsCos(rad);
    PartsSin(rad);
    TurnAxesYZ(m);
}

inline void RotPartsZ(Mtx m, f32 rad)
{
    PartsCos(rad);
    PartsSin(rad);
    TurnAxesXY(m);
}

void cModel::partsWorldCalc()
{
    field_0xf0 = sca;
    for (cParts* p = parts; p; p = p->next_parts) {
        cCoord* coord = p->parent;
        if (p->field_0x114 & 0x2) {
            continue;
        }
        LoadPartsMatrix(coord->field_0x10, p->field_0x50, coord->field_0xf0, p->sca, p->world);
        if (field_0x3b4 == 0
            && !(coord->field_0xf0.x == coord->field_0xf0.y && coord->field_0xf0.y == coord->field_0xf0.z)) {
            Vec inverse;
            inverse.x = (coord->field_0xf0.x == 0.0f) ? 0.0f : 1.0f / coord->field_0xf0.x;
            inverse.y = (coord->field_0xf0.y == 0.0f) ? 0.0f : 1.0f / coord->field_0xf0.y;
            inverse.z = (coord->field_0xf0.z == 0.0f) ? 0.0f : 1.0f / coord->field_0xf0.z;
            ConcatPartsMatrixScale(p->field_0x10, inverse);
        } else {
            ConcatPartsMatrix(p->field_0x10);
        }
        if (p->field_0x114 & 0x40000000) {
            p->field_0x114 &= ~0x40000000;
            RotPartsX(p->field_0x10, p->field_0x1b0.x);
            RotPartsZ(p->field_0x10, p->field_0x1b0.z);
            PSMTXRotRad(*(Mtx*)SCRATCH_PAD, 'y', p->field_0x1b0.y);
            RotPartsMatrix(*(Mtx*)SCRATCH_PAD);
        }
        StorePartsMatrix(p->field_0x10, p->world, p->field_0xf0);
    }
    motion.field_0x70 = pos;
}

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
        shape_data = bin + model_data->field_0x20;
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
