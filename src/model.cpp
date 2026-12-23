/* The class of everything that has a model with parts. */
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

cModInfoMgr* cModel::mm = &ModInfoMgr;
cPartsMgr* cModel::pm = &PartsMgr;

static _GXColor default_color = { 0xFF, 0xFF, 0xFF, 0xFF };

cPartsMgr PartsMgr;
cModInfoMgr ModInfoMgr;

cModel::cModel()
{
    parts = NULL;
    alpha_ref = 0xFF;
    r_no[0] = 0;
    r_no[1] = 0;
    r_no[2] = 0;
    r_no[3] = 0;
    id = 0;
    type = 0;
    parts_num = 0;
    move_speed.x = 0.0f;
    move_speed.y = 0.0f;
    move_speed.z = 0.0f;
    old_pos.x = 0.0f;
    old_pos.y = 0.0f;
    old_pos.z = 0.0f;
    wall_normal.x = 0.0f;
    wall_normal.y = 0.0f;
    wall_normal.z = 0.0f;
    floor_normal = NULL;
    color_scale = 0;
    model_type = 0;
    ot_kind = 0;
    field_0x158 = 0;
    shadow_fade = 0;
    field_0x15d = 0;
    overlay_kind = 0;
    field_0x15f = 0;
    fix_parts = 0;
    fix_pos.x = 0.0f;
    fix_pos.y = 0.0f;
    fix_pos.z = 0.0f;
    field_0x180_b[0] = 0;
    field_0x180_b[1] = 0;
    field_0x180_b[2] = 0;
    field_0x180_b[3] = 0;
    field_0x184 = 0;
    alpha = 0.0f;
    model_info = NULL;
    field_0x194 = 0;
    memset(&motion, 0, sizeof(MOTION_INFO));
    motion.seq_speed = 1.0f;
    ot_no = 0xFFFF;
    blend_motion = NULL;
    parts_tbl = 0;
    field_0x390 = 0;
    field_0x394 = 0;
    no_sca_fix = 0;
    motion.attach_camera = NULL;
}

static void setPlayerParts(cModel* model)
{
    for (u32 i = 0x22; i < 0x40; i++) {
        cParts* p = model->getPartsPtr(i);
        if (p) {
            p->flag |= 0x2;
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
    alpha2 = alpha = 1.0f;
    be_flag |= BE_TRANS | BE_MODEL;
    color_scale = 0;
    field_0x15d = 0;
    if (model_type == 0) {
        be_flag |= BE_FOOT_SHADOW;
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
    PSMTXTrans(mat, 0.0f, 0.0f, 0.0f);
    for (p = parts; p; p = p->next_parts) {
        PSMTXIdentity(p->offset_mat);
        PSVECScale(&p->pos, (Vec*)p->offset_mat[3], -1.0f);
        p->offset_mat[3][3] = 1.0f;
        if (p->parent != this) {
            PSMTXConcat(((cParts*)p->parent)->offset_mat, p->offset_mat, p->offset_mat);
        }
    }
    PSMTXTrans(mat, pos.x, pos.y, pos.z);
    partsMatCalc();
    partsWorldCalc();
    for (p = parts; p; p = p->next_parts) {
        p->old_world = p->world;
        p->older_world = p->world;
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
        RotMatrix(p->local_mat, p->ang);
        TransMatrix(p->local_mat, p->pos);
        ScaleMatrix(p->local_mat, p->sca);
        PSMTXCopy(p->local_mat, p->mat);
    }
}

void cModel::matBlend(float ratio, u32 marked)
{
    for (cParts* p = parts; p; p = p->next_parts) {
        if (p->flag & 0x3000000) {
            continue;
        }
        if (marked && !(p->flag & 0x80000000)) {
            continue;
        }
        if (ratio == 1.0f) {
            RotMatrix(p->local_mat, p->ang);
            TransMatrix(p->local_mat, p->pos);
            ScaleMatrix(p->local_mat, p->sca);
            continue;
        }
        bool same_sca = (p->sca.x == p->save_sca.x && p->sca.y == p->save_sca.y && p->sca.z == p->save_sca.z);
        bool same_pos = (p->pos.x == p->save_pos.x && p->pos.y == p->save_pos.y && p->pos.z == p->save_pos.z);
        bool same_ang = (p->ang.x == p->save_ang.x && p->ang.y == p->save_ang.y && p->ang.z == p->save_ang.z);
        if (same_sca && same_pos && same_ang) {
            continue;
        }
        Mtx m;
        Quaternion now, old, q;
        Vec scale;
        if (!same_sca) {
            Vec x, y, z, trans;
            float inv;
            float (*mtx)[4] = p->local_mat;
            x.x = p->local_mat[0][0];
            x.y = p->local_mat[0][1];
            x.z = p->local_mat[0][2];
            scale.x = PSVECMag(&x);
            y.x = p->local_mat[1][0];
            y.y = p->local_mat[1][1];
            y.z = p->local_mat[1][2];
            scale.y = PSVECMag(&y);
            z.x = p->local_mat[2][0];
            z.y = p->local_mat[2][1];
            z.z = p->local_mat[2][2];
            scale.z = PSVECMag(&z);
            trans.x = p->local_mat[3][0];
            trans.y = p->local_mat[3][1];
            trans.z = p->local_mat[3][2];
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
            LerpVec(&p->pos, (Vec*)p->local_mat[3], &p->pos, ratio);
        }
        if (!same_ang) {
            RotMatrix(m, p->ang);
            C_QUATMtx(&now, m);
            C_QUATMtx(&old, p->local_mat);
            C_QUATSlerp(&now, &old, &q, 1.0f - ratio);
            PSMTXQuat(p->local_mat, &q);
        } else {
            RotMatrix(p->local_mat, p->ang);
        }
        TransMatrix(p->local_mat, p->pos);
        ScaleMatrix(p->local_mat, p->sca);
    }
}

inline bool cModel::isTrans() const
{
    return (be_flag & BE_TRANS) && be_flag;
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
    if (be_flag & BE_PARTS_ARRAY) {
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
inline void PartsSin(float x)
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

inline void PartsCos(float x)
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

inline void RotPartsX(Mtx m, float rad)
{
    PartsCos(rad);
    PartsSin(rad);
    TurnAxesYZ(m);
}

inline void RotPartsZ(Mtx m, float rad)
{
    PartsCos(rad);
    PartsSin(rad);
    TurnAxesXY(m);
}

void cModel::partsWorldCalc()
{
    world_sca = sca;
    for (cParts* p = parts; p; p = p->next_parts) {
        cCoord* coord = p->parent;
        if (p->flag & 0x2) {
            continue;
        }
        LoadPartsMatrix(coord->mat, p->local_mat, coord->world_sca, p->sca, p->world);
        if (no_sca_fix == 0
            && !(coord->world_sca.x == coord->world_sca.y && coord->world_sca.y == coord->world_sca.z)) {
            Vec inverse;
            inverse.x = (coord->world_sca.x == 0.0f) ? 0.0f : 1.0f / coord->world_sca.x;
            inverse.y = (coord->world_sca.y == 0.0f) ? 0.0f : 1.0f / coord->world_sca.y;
            inverse.z = (coord->world_sca.z == 0.0f) ? 0.0f : 1.0f / coord->world_sca.z;
            ConcatPartsMatrixScale(p->mat, inverse);
        } else {
            ConcatPartsMatrix(p->mat);
        }
        if (p->flag & 0x40000000) {
            p->flag &= ~0x40000000;
            RotPartsX(p->mat, p->add_ang.x);
            RotPartsZ(p->mat, p->add_ang.z);
            PSMTXRotRad(*(Mtx*)SCRATCH_PAD, 'y', p->add_ang.y);
            RotPartsMatrix(*(Mtx*)SCRATCH_PAD);
        }
        StorePartsMatrix(p->mat, p->world, p->world_sca);
    }
    motion.calc_pos = pos;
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
        ShiftVec(p->older_world, p->old_world, p->world);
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
            p->old_world = p->world;
            p->mat[3][0] += d.x;
            p->mat[3][1] += d.y;
            p->mat[3][2] += d.z;
        }
        mat[3][0] = pos.x;
        mat[3][1] = pos.y;
        mat[3][2] = pos.z;
        mat[3][3] = 1.0f;
    }
    light_info.updateMatrix(this);
    atari_info.old_flag |= 1;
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
        fix_parts = 0;
        return;
    }
    fix_pos = getPartsPtr(no)->world;
    fix_parts = no + 1;
}

void cModel::partsFixAdjust()
{
    Vec d;

    if (fix_parts) {
        cParts* p = getPartsPtr(fix_parts - 1);
        d.x = p->world.x - fix_pos.x;
        d.z = p->world.z - fix_pos.z;
        pos.x -= d.x;
        pos.z -= d.z;
        PartsWorldPosCalc(this);
        fix_parts = 0;
    }
}

void cModel::push()
{
    if (isAlive()) {
        be_flag &= ~(BE_TRANS | BE_MOVE);
        releasePartsList(0);
        releaseModelInfo();
    }
}

cModelInfo::cModelInfo()
{
    color = default_color;
    PSMTXIdentity(field_0xf0);
    be_flag |= INFO_BE_TRANS;
    alpha = 1.0f;
}

void cModelInfo::init(u32 bin, u32 tpl)
{
    model_data = (cModelData*)bin;
    tex_palette = (TEXPalette*)tpl;
    PS2TEX::Assign((TEXPalette*)tpl);
    material = (MODEL_MATERIAL*)(bin + model_data->material_offset);
    weight = bin + model_data->weight_offset;
    material_num = model_data->material_num;
    weight_num = model_data->weight_num;
    if (model_data->shape_offset) {
        shape_data = bin + model_data->shape_offset;
        be_flag |= INFO_BE_SHAPE;
    }
    alpha_type = 0;
    getBoundingBox(model_data, &bounding_box);
}

void cModelInfo::addTplAddr(u32 addr)
{
    tpl_addr = addr;
    tex_num = *(s32*)(addr + 4);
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
    MODEL_MATERIAL* m = material;
    u32 n = model_data->material_num;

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
        p->be_flag |= BE_PARTS_ARRAY;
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
    if (data->version == 0x20030818) {
        if (data->mix_table_offset) {
            mix_table = (cModelData*)((u32)data + data->mix_table_offset);
        } else {
            mix_table = NULL;
        }
        if (data->parts_tbl_offset) {
            parts_tbl = data->parts_tbl_offset + 4;
        } else {
            parts_tbl = 0;
        }
    } else {
        mix_table = NULL;
        parts_tbl = 0;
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
    RotMatrix(local_mat, ang);
    TransMatrix(local_mat, pos);
    ScaleMatrix(local_mat, sca);
    PSMTXCopy(local_mat, mat);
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
    cBoundingBox* src = (cBoundingBox*)((u32)data + data->bounding_box_offset);

    box->center.x = src->center.x;
    box->center.y = src->center.y;
    box->center.z = src->center.z;
    box->size.x = src->size.x;
    box->size.y = src->size.y;
    box->size.z = src->size.z;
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
            p->be_flag |= INFO_BE_TRANS;
        } else {
            p->be_flag &= ~INFO_BE_TRANS;
        }
    }
}
