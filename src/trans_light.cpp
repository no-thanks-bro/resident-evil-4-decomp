#include "new.h"
#include "vector_at.h"
#include "fade_white.h"
#include "trans_light.h"
#include "global.h"
#include "libc.h"
#include "light.h"
#include "model.h"
#include "ps2gx.h"
#include "ps2vif1.h"
#include "sub.h"
#include "vu0math.h"

static const _GXColor black = { 0, 0, 0, 0 };
static const _GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };

_GXLightObj lightObjBlack;

u8 gxCsScale[4] = { 2, 2, 2, 2 };

/* The model whose lights are set */
static Vec model_pos;
static u32 model_flag; /* 1 = a light ends at its range */
static float model_radius;
static u8 model_type;

static void light_point(cLight* light, _GXLightObj* obj);
static void light_linear(cLight* light, _GXLightObj* obj);
static void light_square(cLight* light, _GXLightObj* obj);
static void light_spot(cLight* light, _GXLightObj* obj);
static void light_attn(cLight* light, _GXLightObj* obj);
static void light_parallel(cLight* light, _GXLightObj* obj);
static void light_spot_square(cLight* light, _GXLightObj* obj);
static void light_ambient(cLight* light, _GXColor* ambient);
static void set_color(_GXLightObj* obj, cLight* light, cModel* model);
static void set_ambient(_GXColor* ambient);

/* By the kind of the light */
static void (*light_func[16])(cLight*, _GXLightObj*) = {
    light_point, light_linear, light_square, light_spot, light_attn, light_parallel, light_spot_square, light_point,
    light_point, light_point, light_point, light_point, light_point, light_point, light_point, light_point,
};

#define MAX(a, b) ((b) > (a) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(x, low, high) ((x) < (low) ? (low) : (high) < (x) ? (high) : (x))

void LightSetInit()
{
    GXInitLightColor(&lightObjBlack, black);
    GXInitLightPos(&lightObjBlack, 0.0f, 0.0f, 0.0f);
    GXInitLightDir(&lightObjBlack, 0.0f, 0.0f, 1.0f);
    GXInitLightAttn(&lightObjBlack, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
}

/* All that has no light of its own is white.
   GUESS: the game removed this function; known is only the colour. */
void LightSetWhite(u32 chan)
{
    GXSetChanAmbColor(chan, white);
}

/* Sets the lights that fall on a model, and the colour that it has without them. */
void LightSetModel(cModel* model)
{
    _GXLightObj obj[4];
    _GXColor ambient;
    Vec pos;
    cModelInfo* info = model->model_info;
    cModelData* data = info->model_data;
    int num = 4;
    cLight** light = (cLight**)model->light_info.light;
    int cnt = 0;

    if (model->be_flag & 0x8000) {
        num = 0;
    }
    if (model->light_info.type & 0x4) {
        LightDisable();
        return;
    }
    model_pos = model->parts->world;
    model_radius = model->light_info.size.x > model->light_info.size.y ? model->light_info.size.x : model->light_info.size.y;
    if ((model->light_info.type & 0x3) == 2) {
        model_flag = 0;
    } else {
        model_flag = 1;
    }
    model_type = model->field_0x156;
    u32 mask = 0;
    ambient.r = 0;
    ambient.g = 0;
    ambient.b = 0;
    ambient.a = 0;
    if (model->field_0x156 != 2) {
        for (int i = 0; i < num; i++) {
            cLight* p = light[i];
            if (p == NULL) {
                continue;
            }
            if (p->field_0x0d == 7) {
                light_ambient(p, &ambient);
            } else {
                u32 id = 1 << cnt;
                pos = p->field_0x90;
                PSMTXMultVec(pG->camera.view, &pos, &pos);
                mask |= id;
                GXInitLightPos(&obj[cnt], pos.x, pos.y, pos.z);
                set_color(&obj[cnt], p, model);
                Vec dir = { 0.0f, 0.0f, 1.0f, 1.0f };
                GXInitLightDir(&obj[cnt], dir.x, dir.y, dir.z);
                light_func[p->field_0x0d](p, &obj[cnt]);
                GXLoadLightObjImm(&obj[cnt], id);
                cnt++;
            }
        }
        if (mask == 0) {
            GXLoadLightObjImm(&lightObjBlack, 1);
            mask = 1;
        }
    }
    GXSetNumChans(1);
    if (data->field_0x24 & 0x40000000) {
        GXSetChanCtrl(0, 1, 1, 0, mask, 2, 1);
        GXSetChanCtrl(2, 0, 1, 1, 0, 2, 2);
        GXSetChanMatColor(4, info->color);
        return;
    }
    GXSetChanCtrl(0, 1, 0, 0, mask, 2, 1);
    GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
    if (model->light_info.flag & 0x10) {
        ambient.r = MAX(ambient.r, LightMgr.getEnvPtr()->ambient_scr.r);
        ambient.g = MAX(ambient.g, LightMgr.getEnvPtr()->ambient_scr.g);
        ambient.b = MAX(ambient.b, LightMgr.getEnvPtr()->ambient_scr.b);
    } else if (model->light_info.flag & 0x8) {
        ambient.r = MAX(ambient.r, LightMgr.getEnvPtr()->ambient_em.r);
        ambient.g = MAX(ambient.g, LightMgr.getEnvPtr()->ambient_em.g);
        ambient.b = MAX(ambient.b, LightMgr.getEnvPtr()->ambient_em.b);
    } else {
        ambient.r = MAX(ambient.r, LightMgr.getEnvPtr()->ambient.r);
        ambient.g = MAX(ambient.g, LightMgr.getEnvPtr()->ambient.g);
        ambient.b = MAX(ambient.b, LightMgr.getEnvPtr()->ambient.b);
    }
    if (model->be_flag & 0x8) {
        u32 add = model->field_0x161;
        u32 r = ambient.r + add;
        u32 g = ambient.g + add;
        u32 b = ambient.b + add;
        ambient.r = r < 0x100 ? r : 0xFF;
        ambient.g = g < 0x100 ? g : 0xFF;
        ambient.b = b < 0x100 ? b : 0xFF;
    }
    set_ambient(&ambient);
    GXSetChanMatColor(4, info->color);
}

static void light_point(cLight* light, _GXLightObj* obj)
{
    Vec pos = light->getPos();
    float dist = GetDistance3(&model_pos, &pos);
    float range = light->field_0x10 + model_radius;
    float a0;

    if (dist < range - light->point.fade || !(model_flag & 1) || light->field_0x10 == 0.0f) {
        a0 = light->field_0x18;
    } else if (dist < range) {
        a0 = light->field_0x18 * (range - dist) / light->point.fade;
    } else {
        a0 = 0.0f;
    }
    GXInitLightAttn(obj, a0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
}

static void light_linear(cLight* light, _GXLightObj* obj)
{
    Vec pos = light->getPos();
    float a0;

    if (light->field_0x10 != 0.0f) {
        a0 = light->field_0x10 - GetDistance3(&model_pos, &pos);
        a0 = light->field_0x18 * a0 / light->field_0x10;
    } else {
        a0 = light->field_0x18;
    }
    GXInitLightAttn(obj, a0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
}

static void light_square(cLight* light, _GXLightObj* obj)
{
    Vec pos = light->getPos();
    float dist = GetDistance3(&model_pos, &pos);
    float range = light->field_0x10 + model_radius;
    float a0;
    float k2;

    if (dist < range - light->point.fade || !(model_flag & 1) || light->field_0x10 == 0.0f) {
        a0 = light->field_0x18;
    } else if (dist < range) {
        a0 = light->field_0x18 * (range - dist) / light->point.fade;
    } else {
        a0 = 0.001f;
    }
    k2 = 0.0f;
    if (light->field_0x10 != k2) { /* FAKE: k2 for the plain 0.0f, only then is the zero loaded once more below */
        k2 = (light->field_0x18 - 0.1f) / 0.1f / (light->field_0x10 * light->field_0x10);
    }
    GXInitLightAttn(obj, a0, 0.0f, 0.0f, 1.0f, 0.0f, k2);
}

static void light_spot(cLight* light, _GXLightObj* obj)
{
    LIGHT_SPOT* spot = &light->spot;
    Vec dir;
    Vec normal;
    Vec pos = light->getPos();

    light->getNormal(&spot->normal, &normal);
    PSMTXMultVecSR(pG->camera.view, &normal, &dir);
    GXInitLightDir(obj, dir.x, dir.y, dir.z);

    float dist = GetDistance3(&model_pos, &pos);
    float range = light->field_0x10 + model_radius;
    float bright;
    if (dist < range - spot->fade || !(model_flag & 1) || light->field_0x10 == 0.0f) {
        bright = light->field_0x18;
    } else if (dist < range) {
        bright = light->field_0x18 * (range - dist) / spot->fade;
    } else {
        bright = 0.001f;
    }
    GXInitLightSpot(obj, spot->cutoff, 2);
    GXInitLightDistAttn(obj, 5000.0f, bright, 2);
}

static void light_attn(cLight* light, _GXLightObj* obj)
{
    LIGHT_ATTN* attn = &light->attn;
    Vec dir;
    Vec normal;

    light->getNormal(&attn->normal, &normal);
    PSMTXMultVecSR(pG->camera.view, &normal, &dir);
    GXInitLightDir(obj, dir.x, dir.y, dir.z);
    GXInitLightAttn(obj, attn->a0, attn->a1, attn->a2, attn->k0, attn->k1, attn->k2);
}

static void light_parallel(cLight* light, _GXLightObj* obj)
{
    LIGHT_PARALLEL* parallel = &light->parallel;
    Vec dir;

    if (parallel->flag & 1) {
        Mtx inv;
        PSMTXInverse(pG->camera.view, inv);
        Vec src = (Vec){ parallel->dir.x, -parallel->dir.y, parallel->dir.z, 1.0f };
        PSMTXMultVecSR(inv, &src, &dir);
    } else {
        dir = light->normal;
    }
    if ((u32)(PS2VIF1::current_type - 8) < 4 || (STA_CK(STATUS_FLAG_19) && model_type == 6)) {
        PSMTXMultVecSR(pG->camera.view, &dir, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            PSVECNormalize(&dir, &dir);
        }
    } else {
        PSVECAdd(&model_pos, &dir, &dir);
        PSMTXMultVec(pG->camera.view, &dir, &dir);
    }
    GXInitLightPos(obj, dir.x, dir.y, dir.z);

    Vec pos = light->getPos();
    float dist = GetDistance3(&model_pos, &pos);
    float range = light->field_0x10 + model_radius;
    float a0;
    if (dist < range - parallel->fade || !(model_flag & 1) || light->field_0x10 == 0.0f) {
        a0 = light->field_0x18;
    } else if (dist < range) {
        a0 = light->field_0x18 * (range - dist) / parallel->fade;
    } else {
        a0 = 0.001f;
    }
    GXInitLightAttn(obj, a0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
}

static void light_spot_square(cLight* light, _GXLightObj* obj)
{
    LIGHT_SPOT* spot = &light->spot;
    Vec dir;
    Vec normal;
    Vec pos = light->getPos();

    light->getNormal(&spot->normal, &normal);
    PSMTXMultVecSR(pG->camera.view, &normal, &dir);
    GXInitLightDir(obj, dir.x, dir.y, dir.z);

    float dist = GetDistance3(&model_pos, &pos);
    float range = light->field_0x10 + model_radius;
    float bright;
    float k2;
    if (dist < range - spot->fade || !(model_flag & 1) || light->field_0x10 == 0.0f) {
        bright = light->field_0x18;
    } else if (dist < range) {
        bright = light->field_0x18 * (range - dist) / spot->fade;
    } else {
        bright = 0.001f;
    }
    GXInitLightSpot(obj, spot->cutoff, 2);
    if (light->field_0x10 == 0.0f) {
        k2 = 0.0f;
    } else {
        k2 = (light->field_0x18 - 0.1f) / 0.1f / (light->field_0x10 * light->field_0x10) / bright;
    }
    GXInitLightAttnK(obj, 1.0f / bright, 0.0f, k2);
}

/* A light without a direction: it only makes the colour lighter that the model has without lights. */
static void light_ambient(cLight* light, _GXColor* ambient)
{
    _GXColor color;

    if (light->field_0x0f != 0xFF && (light->field_0x0f & 0x8)) {
        return;
    }
    Vec pos = light->getPos();
    float dist = GetDistance3(&model_pos, &pos);
    float range = light->field_0x10 + model_radius;
    if (dist < range - light->point.fade || !(model_flag & 1) || light->field_0x10 == 0.0f) {
        color = light->color;
    } else if (dist < range) {
        dist = (range - dist) / light->point.fade;
        color.r = (int)(dist * light->color.r);
        color.g = (int)(dist * light->color.g);
        color.b = (int)(dist * light->color.b);
    } else {
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0;
    }
    ambient->r = MAX(color.r, ambient->r);
    ambient->g = MAX(color.g, ambient->g);
    ambient->b = MAX(color.b, ambient->b);
}

/* The colour of a light, which a model may change for one light. */
static void set_color(_GXLightObj* obj, cLight* light, cModel* model)
{
    Vec v;
    _GXColor color;

    v.x = light->color.r;
    v.y = light->color.g;
    v.z = light->color.b;
    v.x = v.x * light->color.a / 128.0f;
    v.y = v.y * light->color.a / 128.0f;
    v.z = v.z * light->color.a / 128.0f;
    if (model != NULL) {
        cModelState* state = &model->state;
        if (state->isLit() == true && state->isScale() == true && state->field_0x08 == light->parent) {
            v.x *= state->field_0x0c;
            v.y *= state->field_0x0c;
            v.z *= state->field_0x0c;
        }
    }
    v.x = CLAMP(v.x, 0.0f, 255.0f);
    v.y = CLAMP(v.y, 0.0f, 255.0f);
    v.z = CLAMP(v.z, 0.0f, 255.0f);
    color.r = (int)v.x;
    color.g = (int)v.y;
    color.b = (int)v.z;
    color.a = 0x80;
    GXInitLightColor(obj, color);
}

static void set_ambient(_GXColor* ambient)
{
    ambient->a = 0xFF;
    GXSetChanAmbColor(4, *ambient);
}

/* No light at all */
void LightDisable()
{
    _GXColor color;

    GXLoadLightObjImm(&lightObjBlack, 1);
    GXSetNumChans(1);
    GXSetChanCtrl(0, 1, 0, 0, 1, 2, 1);
    GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
    memset(&color, 0, sizeof(color));
    color.a = 0xFF;
    GXSetChanMatColor(4, color);
    GXSetChanAmbColor(4, color);
}
