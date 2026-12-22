#include "obj18.h"
#include "em.h"
#include "em_cloth.h"
#include "event.h"
#include "global.h"
#include "include_asm.h"
#include "math.h"
#include "motion.h"
#include "obj1d.h"
#include "pl_sub.h"
#include "ps2mtx.h"
#include "vu0math.h"

static void Obj18_ParentMove(cObj18* obj);

static CLOTH_INFO em_cloth1;
static CLOTH_INFO em_cloth2;
static CLOTH_INFO em33_cloth1;
static CLOTH_INFO em33_cloth2;
static CLOTH_INFO em33_cloth3;
static CLOTH_INFO em33_cloth4;
static CLOTH_INFO leon_cloth1;
static CLOTH_INFO leon_cloth2;
static CLOTH_INFO leon_cloth3;
static CLOTH_INFO girl_cloth1;
static CLOTH_INFO girl_cloth2;
static CLOTH_INFO girl_cloth3;
static CLOTH_INFO luis_cloth;

cObj* SetObj18(u32 model, u32 tpl, tagVec* pos, tagVec* ang, OBJ18_TYPE type)
{
    cObj18* obj = (cObj18*)ObjMgr.createBack(0x18);

    if (obj == NULL) {
        return NULL;
    }
    OBJ18_WORK* wk = &obj->wk;
    memset(wk, 0, sizeof(OBJ18_WORK));
    if (!obj->modelInit(model, tpl)) {
        ObjMgr.destroy(obj);
        return NULL;
    }
    obj->atari_info.off();

    /* The lights that reach it. */
    u8 light = 4;
    if (type == OBJ18_TYPE_LEON) {
        if (pG->field_0x7eea == 0) {
            light = 0x01;
        } else {
            light = 0x40;
        }
    }
    if (type == OBJ18_TYPE_GIRL) {
        if (pG->field_0x7eea == 1) {
            light = 0x01;
        } else {
            light = 0x40;
        }
    }
    if (type == OBJ18_TYPE_ADA) {
        if (pG->field_0x7eea == 2) {
            light = 0x01;
        } else {
            light = 0x40;
        }
    }
    if (type == OBJ18_TYPE_17) {
        if (pG->field_0x7eea == 2) {
            light = 0x01;
        } else {
            light = 0x40;
        }
    }
    if (type == OBJ18_TYPE_LUIS) {
        light = 0x40;
    }
    if (type == OBJ18_TYPE_05) {
        light = 0x40;
    }
    if (type == OBJ18_TYPE_06) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_07) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_EM34) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_12) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_EM2B) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_EM33) {
        light = 0x20;
    }
    if (type == OBJ18_TYPE_EM33_2) {
        light = 0x04;
    }
    if (type == OBJ18_TYPE_EM33_SHORT) {
        light = 0x20;
    }
    if (type == OBJ18_TYPE_EM33_2_SHORT) {
        light = 0x04;
    }
    if (type == OBJ18_TYPE_EM37) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_18) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_EM30) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_0C) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_0D) {
        light = 0x02;
    }
    if (type == OBJ18_TYPE_00) {
        light = 0x04;
    }
    if (type == OBJ18_TYPE_0E) {
        light = 0x04;
    }
    if (type == OBJ18_TYPE_0F) {
        light = 0x10;
    }
    if (type == OBJ18_TYPE_10) {
        light = 0x01;
    }
    if (type == OBJ18_TYPE_11) {
        light = 0x08;
    }
    wk->type = type;

    Vec size;
    Vec offset;
    cModelInfo* info = obj->model_info;
    cBoundingBox* box = &info->bounding_box;
    size.x = box->field_0x10.x;
    size.y = box->field_0x10.y;
    size.z = box->field_0x10.z;
    PSVECSubtract(&info->bounding_box.field_0x00, &obj->parts->pos, &offset);
    obj->light_info.init2(2, 1, &offset, &size, light);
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
    wk->oya = NULL;
    wk->parts_no = 0;
    wk->ratio = 1.0f;
    wk->ratio_speed = 0.0f;
    wk->field_0x90 = 0;

    u32 bin;
    u32 bin_tpl;
    switch (wk->type) {
    case OBJ18_TYPE_LEON:
        if (pG->field_0x7eea == 0) {
            PlClothSetLeon((cEm*)obj, &leon_cloth1, &leon_cloth2, &leon_cloth3);
        }
        break;
    case OBJ18_TYPE_GIRL:
        PlClothSetGirl((cEm*)obj, &girl_cloth1, &girl_cloth2, &girl_cloth3, 1);
        break;
    case OBJ18_TYPE_ADA:
        if (pG->field_0x7eed == 0) {
            if (EvtMgr.GetBin(&bin, "em/pl02/pl020f.bin", 0) && EvtMgr.GetBin(&bin_tpl, "em/pl02/pl020a.tpl", 0)) {
                if (wk->chain) {
                    wk->chain->setNoSuspend(1);
                    wk->chain->light_info.field_0x78 = obj->light_info.field_0x78;
                }
            }
        }
        break;
    case OBJ18_TYPE_LUIS:
        PlClothSetLuis((cEm*)obj, &luis_cloth);
        break;
    case OBJ18_TYPE_EM34:
        Em34ClothSet2((cEm*)obj, &em_cloth2);
        Em34ClothSet1((cEm*)obj, &em_cloth1);
        break;
    case OBJ18_TYPE_EM37:
        Em37HairSet((cEm*)obj, &em_cloth1);
        Em37CoatSet((cEm*)obj, &em_cloth2);
        break;
    case OBJ18_TYPE_EM30:
        Em30ClothSet1((cEm*)obj, &em_cloth1);
        Em30ClothSet2((cEm*)obj, &em_cloth2);
        break;
    case OBJ18_TYPE_EM33:
        Em33ClothSet((cEm*)obj, &em33_cloth1, 0);
        Em33ClothSet2((cEm*)obj, &em33_cloth2, 0);
        break;
    case OBJ18_TYPE_EM33_SHORT:
        Em33ClothSet((cEm*)obj, &em33_cloth1, 1);
        Em33ClothSet2((cEm*)obj, &em33_cloth2, 1);
        break;
    case OBJ18_TYPE_EM33_2:
        Em33ClothSet((cEm*)obj, &em33_cloth3, 0);
        Em33ClothSet2((cEm*)obj, &em33_cloth4, 0);
        break;
    case OBJ18_TYPE_EM33_2_SHORT:
        Em33ClothSet((cEm*)obj, &em33_cloth3, 1);
        Em33ClothSet2((cEm*)obj, &em33_cloth4, 1);
        break;
    case OBJ18_TYPE_EM2B:
        if (!EvtMgr.GetBin(&bin, "obj/objmodel/obm0700.bin", 0)) {
            return NULL;
        }
        if (!EvtMgr.GetBin(&bin_tpl, "obj/objmodel/obm0700.tpl", 0)) {
            return NULL;
        }
        wk->chain = Em2bShortRopeSet((cEm*)obj, &em_cloth1, bin, bin_tpl);
        if (wk->chain) {
            wk->chain->setNoSuspend(1);
        }
        break;
    }
    return obj;
}

int DelObj18(cObj* obj)
{
    if (obj == NULL) {
        return 0;
    }
    if (((cObj18*)obj)->wk.chain) {
        ObjMgr.destroy(((cObj18*)obj)->wk.chain);
    }
    return 1;
}

void cObj18::move()
{
    OBJ18_WORK* w = &wk;

    if (motion.data) {
        MotionMove(this, NULL);
        partsWorldCalc();
    } else {
        RotMatrix(field_0x50, ang);
        TransMatrix(field_0x50, pos);
        ScaleMatrix(field_0x50, sca);
        PSMTXCopy(field_0x50, field_0x10);
    }
    if (w->oya && !w->oya->isAlive()) {
        w->oya = NULL;
    }
    Obj18_ParentMove(this);
    if (field_0x318 == NULL) {
        partsMatCalc();
        partsWorldCalc();
    }
    if (pG->field_0x7eed == 1 && w->type == OBJ18_TYPE_GIRL) {
        w->flag &= ~0x40;
    }
    if (w->flag & 0x40) {
        return;
    }
    switch (w->type) {
    case OBJ18_TYPE_LEON:
        if (pG->field_0x7eea == 0) {
            PlClothMoveLeon((cEm*)this, &leon_cloth1, &leon_cloth2, &leon_cloth3);
        }
        break;
    case OBJ18_TYPE_GIRL:
        PlClothMoveGirl((cEm*)this, &girl_cloth1, &girl_cloth2, &girl_cloth3);
        break;
    case OBJ18_TYPE_LUIS:
        PlClothMoveLuis((cEm*)this, &luis_cloth);
        break;
    case OBJ18_TYPE_EM34:
        Em34ClothMove1((cEm*)this, &em_cloth1);
        Em34ClothMove2((cEm*)this, &em_cloth2);
        Em34ClothReset((cEm*)this);
        break;
    case OBJ18_TYPE_EM37:
        Em37HairMove((cEm*)this, &em_cloth1);
        Em37CoatMove((cEm*)this, &em_cloth2);
        Em37ClothReset((cEm*)this);
        break;
    case OBJ18_TYPE_EM30:
        Em30ClothMove1((cEm*)this, &em_cloth1);
        Em30ClothMove2((cEm*)this, &em_cloth2);
        Em30ClothReset((cEm*)this);
        break;
    case OBJ18_TYPE_EM33:
        Em33ClothMove((cEm*)this, &em33_cloth1);
        Em33ClothMove2((cEm*)this, &em33_cloth2);
        Em33ClothReset((cEm*)this);
        break;
    case OBJ18_TYPE_EM33_SHORT:
        Em33ClothMove((cEm*)this, &em33_cloth1);
        Em33ClothMove2((cEm*)this, &em33_cloth2);
        Em33ClothReset((cEm*)this);
        break;
    case OBJ18_TYPE_EM33_2:
        Em33ClothMove((cEm*)this, &em33_cloth3);
        Em33ClothMove2((cEm*)this, &em33_cloth4);
        Em33ClothReset((cEm*)this);
        break;
    case OBJ18_TYPE_EM33_2_SHORT:
        Em33ClothMove((cEm*)this, &em33_cloth3);
        Em33ClothMove2((cEm*)this, &em33_cloth4);
        Em33ClothReset((cEm*)this);
        break;
    }
}

void OyaSetObj18(cObj* obj, cEm* oya, u32 parts_no)
{
    if (obj && obj->field_0x156 == 1 && obj->id == 0x18) {
        OBJ18_WORK* wk = &((cObj18*)obj)->wk;
        wk->oya = oya;
        wk->parts_no = parts_no;
        wk->flag &= ~0x8;
        wk->flag &= ~0x1;
        wk->flag &= ~0x2;
    }
}

int obj18GetOya(cModel** oya, cObj* obj)
{
    OBJ18_WORK* wk = &((cObj18*)obj)->wk;

    *oya = NULL;
    if (wk->oya == NULL) {
        return 0;
    }
    cModel* model = wk->oya;
    if (model->parts == NULL) {
        return 0;
    }
    *oya = model;
    return 1;
}

static void Obj18_ParentMove(cObj18* obj)
{
    OBJ18_WORK* wk = &obj->wk;
    Mtx mat;
    Vec x;
    Vec y;
    Vec z;

    if (wk->oya == NULL || wk->oya->parts == NULL) {
        return;
    }
    cParts* parts = wk->oya->getPartsPtr(wk->parts_no);
    PSMTXConcat(parts->field_0x10, obj->field_0x10, mat);
    x.x = mat[0][0];
    x.y = mat[0][1];
    x.z = mat[0][2];
    y.x = mat[1][0];
    y.y = mat[1][1];
    y.z = mat[1][2];
    z.x = mat[2][0];
    z.y = mat[2][1];
    z.z = mat[2][2];
    VECNormalize(&x, &x);
    VECNormalize(&y, &y);
    VECNormalize(&z, &z);
    mat[0][0] = x.x;
    mat[0][1] = x.y;
    mat[0][2] = x.z;
    mat[1][0] = y.x;
    mat[1][1] = y.y;
    mat[1][2] = y.z;
    mat[2][0] = z.x;
    mat[2][1] = z.y;
    mat[2][2] = z.z;
    if (wk->ratio < 1.0f) {
        wk->ratio += wk->ratio_speed;
        if (wk->ratio >= 1.0f) {
            wk->ratio = 1.0f;
            wk->flag &= ~8;
        }
    }
    if (wk->flag & 8) {
        Vec pos;
        Quaternion q1;
        Quaternion q2;
        Quaternion q;
        pos.x = mat[3][0] * wk->ratio + (1.0f - wk->ratio) * wk->mat[3][0];
        pos.y = mat[3][1] * wk->ratio + (1.0f - wk->ratio) * wk->mat[3][1];
        pos.z = mat[3][2] * wk->ratio + (1.0f - wk->ratio) * wk->mat[3][2];
        C_QUATMtx(&q1, mat);
        C_QUATMtx(&q2, wk->mat);
        C_QUATSlerp(&q1, &q2, &q, wk->ratio);
        PSMTXQuat(obj->field_0x10, &q);
        TransMatrix(obj->field_0x10, pos);
        PSMTXCopy(obj->field_0x10, wk->mat);
    } else {
        PSMTXCopy(mat, obj->field_0x10);
    }
    if (wk->oya && (wk->oya->light_info.field_0x78 & 2)) {
        obj->light_info.field_0x78 &= ~0x10;
        obj->light_info.field_0x78 |= 0x02;
    }
}

void Obj18CmfSet(cObj* obj, u32 cmf)
{
    if (obj && obj->field_0x156 == 1 && obj->id == 0x18) {
        ((cObj18*)obj)->wk.cmf = cmf;
    }
}

u32 Obj18CmfGet(cObj* obj)
{
    if (obj == NULL) {
        return 0;
    }
    if (obj->field_0x156 != 1 || obj->id != 0x18) {
        return 0;
    }
    return ((cObj18*)obj)->wk.cmf;
}

INCLUDE_DATA
