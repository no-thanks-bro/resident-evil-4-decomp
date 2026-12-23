#include "filter.h"
#include "light.h"
#include "EtcModel.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "filter00.h"
#include "filter0c.h"
#include "global.h"
#include "light01.h"
#include "light07.h"
#include "light08.h"
#include "main.h"
#include "math.h"
#include "model.h"
#include "obj.h"
#include "pen_cloth.h"
#include "player.h"
#include "ps2_dealtim2.h"
#include "ps2gx.h"
#include "ps2vif1.h"
#include "scr_smd.h"
#include "sub.h"
#include "trans_light.h"
#include "view.h"

const float cLightMgr::FarDistance = 100000.0f;

/* The colors of a cut that has none of its own */
static inline void resetTune(cLightMgr* mgr)
{
    mgr->tune[0].r = 200;
    mgr->tune[0].g = 192;
    mgr->tune[0].b = 240;
    mgr->tune[0].a = 128;
    mgr->tune[1].r = 0;
    mgr->tune[1].g = 0;
    mgr->tune[1].b = 0;
    mgr->tune[1].a = 128;
    mgr->tune[2].r = 200;
    mgr->tune[2].g = 192;
    mgr->tune[2].b = 240;
    mgr->tune[2].a = 128;
}

cLightMgr LightMgr;

/* While the screen with the items is open */
static u32 save_num;
static cLight* save_active;

/* The fog that hokanMove goes to */
static LIGHT_FOG next_fog;

static void light_move(cLight* light);
static bool check_hit(cModel* model, cLight* light);
static bool check_capsule(cModel* model, cLight* light);
static bool check_sphere(cModel* model, cLight* light);
static bool check_box(cModel* model, cLight* light);

/* Does a light reach a model? By the shape of cLightInfo */
static bool (*check_func[4])(cModel*, cLight*) = { check_capsule, check_sphere, check_box, check_sphere };

cLightMgr::cLightMgr() : cManager<cLight>(0x130, 0)
{
}

void cLightMgr::log(char* format, ...)
{
}

/* func: what a light does, by cLight::id */
void cLightMgr::init(void (**func)(cLight*))
{
    cManager<cLight>::init(func);
    lit = NULL;
    memset(&env, 0, sizeof(env));
    array = NULL;
    num = 0;
    field_0xf0 = 0;
    path = NULL;
    field_0xdc = 1.0f;
    memset(kind_flag, 0xFF, sizeof(kind_flag));
}

int cLightMgr::roomInit(u32 lit0, u32 lit1, u32 lit2)
{
    cManager<cLight>::roomInit();
    room_lit = (cLit*)lit0;
    ((cLit*)lit0)->versionUp();
    room_lit1 = (cLit*)lit1;
    ((cLit*)lit1)->versionUp();
    room_lit2 = (cLit*)lit2;
    lit = (cLit*)lit1;
    array = NULL;
    num = 0;
    field_0xf0 = 0;
    field_0xdc = 1.0f;
    resetTune(this);
    memset(kind_flag, 0xFF, sizeof(kind_flag));
    return 1;
}

int cLightMgr::construct(cLight* light, u32 id)
{
    switch (id) {
    default:
        new (light) cLight;
        break;
    case 1:
        new (light) cLight01;
        break;
    case 2:
        new (light) cLight02;
        break;
    case 6:
        new (light) cLight06;
        break;
    case 7:
        new (light) cLight07;
        break;
    case 8:
        new (light) cLight08;
        break;
    }
    return 1;
}

cLight* cLightMgr::create(const cLightWork* work)
{
    cLight* light = create((u32)work->id);

    if (light == NULL || !light->isAlive()) {
        return NULL;
    }
    *light = *work;
    light->move();
    return light;
}

cLight* cLightMgr::createBack(const cLightWork* work)
{
    cLight* light = cManager<cLight>::createBack(work->id);

    if (light != NULL) {
        *light = *work;
        light->move();
        return light;
    }
    return NULL;
}

/* One light of a cut; no = -1: all of them, -2: only its environment, -3: both */
cLight* cLightMgr::create(u32 lit, int cut, int no, u8 flag)
{
    cLight* light;
    cLightEnv* env = ((cLit*)lit)->getCut(cut);

    if (env == NULL) {
        return NULL;
    }
    if (no >= 0) {
        if (no >= env->light_num) {
            return NULL;
        }
        cLightWork* work = env->getLightWork(no);
        if (work == NULL) {
            return NULL;
        }
        light = create(work);
        if (light == NULL) {
            return NULL;
        }
        light->be_flag = flag | BE_ALIVE | LIGHT_BE_TRANS;
    } else {
        if (no == -1 || no == -3) {
            loadLit(env->getLightWork(no), env->light_num);
        }
        light = NULL;
    }
    if (no == -3 || no == -2) {
        setEnv(env, -1);
    }
    return light;
}

cLight* cLightMgr::createBack(u32 lit, int cut, int no, u8 flag)
{
    cLight* light;
    cLightEnv* env = ((cLit*)lit)->getCut(cut);

    if (env == NULL) {
        return NULL;
    }
    if (no >= 0) {
        cLightWork* work = env->getLightWork(no);
        if (!IsValidAdr(work)) {
            return NULL;
        }
        light = createBack(work);
        if (!IsValidAdr(light)) {
            return NULL;
        }
        light->be_flag = flag | BE_ALIVE | LIGHT_BE_TRANS;
    } else {
        if (no == -1 || no == -3) {
            loadLit(env->getLightWork(no), env->light_num);
        }
        light = NULL;
    }
    if (no == -3 || no == -2) {
        setEnv(env, -1);
    }
    return light;
}

cLight* cLightMgr::create(LIT_TYPE type, int cut, int no, u8 flag)
{
    cLit* p;

    switch (type) {
    case LIT_TYPE_0:
        p = room_lit;
        break;
    case LIT_TYPE_1:
        p = room_lit1;
        break;
    case LIT_TYPE_2:
        p = room_lit2;
        break;
    default:
        p = room_lit;
        break;
    }
    return create((u32)p, cut, no, flag);
}

cLight* cLightMgr::createBack(LIT_TYPE type, int cut, int no, u8 flag)
{
    cLit* p;

    switch (type) {
    case LIT_TYPE_0:
        p = room_lit;
        break;
    case LIT_TYPE_1:
        p = room_lit1;
        break;
    case LIT_TYPE_2:
        p = room_lit2;
        break;
    default:
        p = room_lit;
        break;
    }
    return createBack((u32)p, cut, no, flag);
}

int cLightMgr::onKind(u8 no)
{
    kind_flag[no >> 5] |= 1 << (no & 31);
    return 1;
}

int cLightMgr::offKind(u8 no)
{
    kind_flag[no >> 5] &= ~(1 << (no & 31));
    return 1;
}

bool cLightMgr::checkKind(u8 no)
{
    return (kind_flag[no >> 5] & (1 << (no & 31))) != 0;
}

cLight* cLightMgr::getKindLight(u8 no)
{
    for (cLight* p = LightMgr.getActiveWork(); p != NULL; p = LightMgr.getNext(p)) {
        if (p->kind == no) {
            return p;
        }
    }
    return NULL;
}

/* 0 = the one of the room */
int cLightMgr::roomLitSet(u32 no)
{
    if (no == 0) {
        no = (u32)room_lit1;
    }
    lit = (cLit*)no;
    return 1;
}

bool cLightMgr::roomLitCheck()
{
    return lit == room_lit1;
}

int cLightMgr::move()
{
    hokanMove();
    dieCheck();
    STA_ON(STATUS_FLAG_36);
    forEach(light_move);
    return 1;
}

/* Moves the fog step by step to the one of the new cut. */
void cLightMgr::hokanMove()
{
    if (hokan_time == 0) {
        return;
    }
    hokan_time--;
    LIGHT_FOG* fog = &env.fog;
    fog->start = (fog->start * hokan_time + next_fog.start) / (hokan_time + 1);
    fog->end = (fog->end * hokan_time + next_fog.end) / (hokan_time + 1);
    fog->color.r = ((float)fog->color.r * hokan_time + next_fog.color.r) / (hokan_time + 1);
    fog->color.g = ((float)fog->color.g * hokan_time + next_fog.color.g) / (hokan_time + 1);
    fog->color.b = ((float)fog->color.b * hokan_time + next_fog.color.b) / (hokan_time + 1);
    fog->color.a = ((float)fog->color.a * hokan_time + next_fog.color.a) / (hokan_time + 1);
    GXSetFog((_GXFogType)env.fog.type, fog->start, fog->end, ZNEAR, ZFAR, env.fog.color);
    PS2SkyFogSet((_GXFogType)env.sky_fog_type, env.sky_fog_color);
    if (env.fog.type == GX_FOG_NONE) {
        View.setFarPlane(ZFAR);
    } else {
        View.setFarPlane(fog->end * (1.0f - env.far_rate) + 1.0f);
    }
}

static void light_move(cLight* light)
{
    if (light->parent_model != NULL && !light->parent_model->isAlive()) {
        if (light->isAlive()) {
            LightMgr.cManager<cLight>::destroy(light);
        }
        return;
    }
    if (light->be_flag & LIGHT_BE_TRANS) {
        light->calcPos(&light->pos, &light->world_pos);
    }
    light->hitAdjust();
    light->move();
    if (light->parent_kind == 3) {
        cEm* em;
        if (getRoomEtcOnLight(light->parent_no, &em, 0) == 1 && em->hp <= 0) {
            light->be_flag &= ~LIGHT_BE_TRANS;
        }
    }
}

cLightEnv* cLightMgr::getEnvPtr()
{
    return &env;
}

void Light00_Move(cLight* light)
{
    light->color = light->base_color;
}

/* Does the light belong to this model? */
inline bool LightIsFor(cLight* light, const cModel* model)
{
    if (model->model_type == 5) {
        if (light->mask == 0xFF) {
            return true;
        }
        return false;
    }
    if (light->mask == 0xFF) {
        return false;
    }
    if (light->mask & model->light_info.flag) {
        return true;
    }
    if (!(model->light_info.flag & 0x41) && light->isParent(model)) {
        return true;
    }
    return false;
}

/* Is it a light for the program that the vector unit runs now? */
inline bool LightIsDrawn(cLight* light)
{
    if (PS2VIF1::current_type != MPGTYPE_NORMAL && (light->type == 3 || light->type == 6)) {
        return false;
    }
    if ((PS2VIF1::current_type == MPGTYPE_PARA2 || PS2VIF1::current_type == MPGTYPE_PARA1 || PS2VIF1::current_type == MPGTYPE_PARA2S
            || PS2VIF1::current_type == MPGTYPE_PARA1S || PS2VIF1::current_type == MPGTYPE_SPECULAR_PARA1S
            || PS2VIF1::current_type == MPGTYPE_SPECULAR_PARA2S)
        && light->type == 2) {
        return false;
    }
    return true;
}

/* The lights that reach a model, four at most. */
void cLightMgr::setModel2(cModel* model)
{
    int cnt = 0;
    float power[4];

    memset(model->light_info.light, 0, sizeof(model->light_info.light));
    for (u32 i = 0; i < num; i++) {
        cLight* light = fastAt(i);

        if ((light->be_flag & (BE_ALIVE | LIGHT_BE_TRANS)) != (BE_ALIVE | LIGHT_BE_TRANS)) {
            continue;
        }
        if (!LightIsFor(light, model)) {
            continue;
        }
        if (!LightIsDrawn(light)) {
            continue;
        }
        if (light->id == 4) {
            continue;
        }
        if (!checkKind(light->kind)) {
            continue;
        }
        if (model->id == 2 && (*(u8*)&((cPlayer*)model)->work6 & 0x1) && (light->field_0x32 & 0x4)) {
            continue;
        }
        if (i < 32 && !((1 << i) & model->light_info.mask) && !STA_CK(STATUS_FLAG_27) && !STA_CK(STATUS_FLAG_25)) {
            continue;
        }
        if (light->color.r == 0 && light->color.g == 0 && light->color.b == 0) {
            continue;
        }
        if (!check_hit(model, light)) {
            continue;
        }
        cModel* parent = light->parent_model;
        if (STA_CK(STATUS_FLAG_23) && parent != NULL && !(parent->be_flag & BE_NO_SUSPEND)) {
            continue;
        }
        if (cnt < 4) {
            model->light_info.light[cnt] = (s32)light;
            power[cnt] = light->field_0x33;
            cnt++;
        } else {
            break;
        }
        /* FAKE: an empty loop; without it the compiler shares the jumps to the end of the loop in another way */
        do {
        } while (0);
    }
}

/* The lights that reach a cloth: up to 4 */
void cLightMgr::setCloth(cModel* model, u32)
{
    int cnt = 0;

    for (u32 i = 0; i < num; i++) {
        cLight* light = fastAt(i);
        if ((light->be_flag & (BE_ALIVE | LIGHT_BE_TRANS)) != (BE_ALIVE | LIGHT_BE_TRANS)) {
            continue;
        }
        if (light->id == 4) {
            continue;
        }
        if (!(light->mask & 0x10)) {
            continue;
        }
        if (light->color.r == 0 && light->color.g == 0 && light->color.b == 0) {
            continue;
        }
        if (check_hit(model, light)) {
            if (cnt >= 4) {
                break;
            }
            model->light_info.light[cnt++] = (s32)light;
        }
    }
}

void cLightMgr::setEsp(ESP_LIGHT_ENV* esp, u32 mask)
{
    esp->num = 0;
    for (u32 i = 0; i < num; i++) {
        cLight* light = fastAt(i);
        if ((light->be_flag & (BE_ALIVE | LIGHT_BE_TRANS)) != (BE_ALIVE | LIGHT_BE_TRANS)) {
            continue;
        }
        if (!(light->mask & mask)) {
            continue;
        }
        if (esp->num == 8) {
            return;
        }
        esp->light[esp->num] = light;
        esp->num++;
    }
}

static bool check_hit(cModel* model, cLight* light)
{
    return check_func[model->light_info.type & 0x3](model, light);
}

static bool check_sphere(cModel* model, cLight* light)
{
    cLightInfo* info = &model->light_info;
    Vec center;

    info->getPos(model, center);
    Vec pos = light->world_pos;
    if (GetDistance3(&center, &pos) < info->size.x + light->range || light->range == 0.0f) {
        return true;
    }
    return false;
}

/* A line up and down from the middle: the light reaches one of its ends. */
static bool check_capsule(cModel* model, cLight* light)
{
    static const Vec up = { 0.0f, 1.0f, 0.0f };
    cLightInfo* info = &model->light_info;
    Vec center;
    Vec end;
    cCoord* coord = (cCoord*)info->getPos(model, center);
    Vec pos = light->getPos();
    float range = light->range;

    if (range == 0.0f) {
        return true;
    }
    PSVECScale(&up, &end, -info->size.y);
    PSMTXMultVecSR(coord->mat, &end, &end);
    PSVECAdd(&center, &end, &end);
    if (GetDistance3(&end, &pos) < info->size.x + range) {
        return true;
    }
    PSVECScale(&up, &end, info->size.y);
    PSMTXMultVecSR(coord->mat, &end, &end);
    PSVECAdd(&center, &end, &end);
    if (GetDistance3(&end, &pos) < info->size.x + range) {
        return true;
    }
    return false;
}

static bool check_box(cModel* model, cLight* light)
{
    if (light->range == 0.0f) {
        return true;
    }
    Vec pos = light->world_pos;
    PSMTXMultVec(model->light_info.inv, &pos, &pos);
    Vec* size = &model->light_info.size;
    float range = light->range;
    if (pG->room_no == 0x20E) {
        range += 2000.0f;
    }
    float x = size->x * model->sca.x;
    float y = size->y * model->sca.y;
    float z = size->z * model->sca.z;
    if (x < pos.x - range || pos.x + range < -x) {
        return false;
    }
    if (z < pos.z - range || pos.z + range < -z) {
        return false;
    }
    if (y < pos.y - range || pos.y + range < -y) {
        return false;
    }
    return true;
}

/* Sets the lights and the environment of a cut. */
int cLightMgr::update(int no, s8 time)
{
    if (STA_CK(STATUS_FLAG_49)) {
        no = cut_no;
    } else {
        cut_no = no;
    }
    if (STA_CK(STATUS_FLAG_25)) {
        return 0;
    }
    deleteScr();
    registCut(lit->getCut(lit->getSafeCutNo(no)), time);
    if (!STA_CK(STATUS_FLAG_4C)) {
        move();
    }
    return 1;
}

int cLightMgr::setThermo()
{
    deleteScr();
    registCut(getCutAddr(LIT_TYPE_0, 11), 0);
    return 1;
}

int cLightMgr::registCut(cLightEnv* cut, s8 time)
{
    setEnv(cut, time);
    loadLit(cut->getLightWork(0), cut->light_num);
    return 1;
}

cLightWork* cLightEnv::getLightWork(u32 no)
{
    if (light_num != 0) {
        return (cLightWork*)(this + 1) + no;
    }
    return NULL;
}

cLightEnv* cLightMgr::getCutAddr(LIT_TYPE type, int cut)
{
    cLit* p;

    switch (type) {
    case LIT_TYPE_0:
        p = room_lit;
        break;
    case LIT_TYPE_1:
        p = room_lit1;
        break;
    case LIT_TYPE_2:
        p = room_lit2;
        break;
    default:
        p = room_lit;
        break;
    }
    return p->getCut(cut);
}

int cLit::getSafeCutNo(int no)
{
    if (no < 0 || no >= cut_num || !IsValidAdr(getCut(no))) {
        no = 0;
    }
    return no;
}

void cLightMgr::setFogStart(float start)
{
    env.fog.start = start;
}

void cLightMgr::setFogEnd(float end)
{
    env.fog.end = end;
}

void cLightMgr::setFog()
{
    LIGHT_FOG* fog = &env.fog;

    if (DPF_CK(DISP_FLAG_11) || STA_CK(STATUS_FLAG_25)) {
        _GXColor black;
        black.r = black.g = black.b = black.a = 0;
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, ZNEAR, ZFAR, black);
    } else {
        GXSetFog((_GXFogType)env.fog.type, fog->start, fog->end, ZNEAR, ZFAR, env.fog.color);
        PS2SkyFogSet((_GXFogType)env.sky_fog_type, env.sky_fog_color);
        if (env.fog.type == GX_FOG_NONE) {
            View.setFarPlane(ZFAR);
        } else {
            View.setFarPlane(fog->end * (1.0f - env.far_rate) + 1.0f);
        }
    }
}

inline void set_blur(u8 alpha, u8 type, s8 power, s8 contrast0, s8 contrast1, s8 contrast2)
{
    Filter00SetAlpha(alpha);
    Filter00SetPower(power);
    Filter00SetType(type);
    Filter00SetContrast(contrast0, contrast1, contrast2);
}

void cLightMgr::setBlur()
{
    set_blur(env.blur_alpha, env.blur_type, env.blur_power, env.contrast[0], env.contrast[1], env.contrast[2]);
}

/* Removes the lights that belong to the cut. */
void cLightMgr::deleteScr()
{
    for (u32 i = 0; i < num; i++) {
        cLight* light = fastAt(i);
        if (light->checkScr()) {
            destroy(light);
        }
    }
}

void cLightMgr::offScr(u32 mask)
{
    for (u32 i = 0; i < num; i++) {
        cLight* light = fastAt(i);
        if (light->checkScr()) {
            light->mask &= ~mask;
        }
    }
}

/* time: how many frames the fog takes to change, below 0: what the cut says */
int cLightMgr::setEnv(cLightEnv* cut, s8 time)
{
    next_fog = cut->fog;
    if (time < 0) {
        hokan_time = cut->hokan_time;
    } else {
        hokan_time = time;
    }
    if (hokan_time != 0) {
        float start = env.fog.start;
        float end = env.fog.end;
        _GXColor color = env.fog.color;
        env = *cut;
        env.fog.start = start;
        env.fog.end = end;
        env.fog.color = color;
    } else {
        env = *cut;
    }
    setFog();
    setBlur();
    setMipmap(cut);
    setTune(cut);
    cut->wind.set();
    if (pG->room_no == 0x20E) {
        PS2VIF1::VIF1Vu1SetMpg(MPGTYPE_R20EORG, MPGSETTING_SET);
    } else {
        PS2VIF1::VIF1Vu1SetMpg((MPGTYPE)cut->mpg_type, MPGSETTING_SET);
    }
    gxCsScale[0] = cut->cs_scale[0];
    gxCsScale[1] = cut->cs_scale[1];
    return 1;
}

void cLightMgr::setTune(cLightEnv* cut)
{
    if (cut->flag & 0x1) {
        tune[0] = cut->tune[0];
        tune[1] = cut->tune[1];
        tune[2] = cut->tune[2];
    } else {
        resetTune(this);
    }
}

int cLightMgr::setMipmap(cLightEnv* cut)
{
    PS2TEX::lod_pow = cut->lod_pow;
    if (cut->lod_num > 2) {
        PS2TEX::lod_num = 2;
    } else {
        PS2TEX::lod_num = cut->lod_num;
    }
    switch (cut->lod_type) {
    case 0:
    default:
        PS2TEX::lod_type = 3;
        break;
    case 1:
        PS2TEX::lod_type = 4;
        break;
    case 2:
        PS2TEX::lod_type = 5;
        break;
    }
    PS2TEX::lod_bias = -(float)(log10((double)cut->lod_dist / ZNEAR) / log10(2.0)) * ZNEAR;
    return 0;
}

int cLightMgr::loadLit(cLightWork* work, u32 light_num)
{
    for (u32 i = 0; i < light_num; i++, work++) {
        cLight* light = create(work);
        if (!IsValidAdr(light)) {
            continue;
        }
        if (light->be_flag & LIGHT_BE_TRANS) {
            light->calcParent();
            light->calcPos(&light->pos, &light->world_pos);
        }
        light->parent = i;
    }
    return 1;
}

int cLightMgr::initPath(u32 data)
{
    path = (u32*)data;
    return 1;
}

u8* cLightMgr::getPathPtr(u16 no)
{
    u32 ofs = path[no + 1];

    if (ofs == 0) {
        return NULL;
    }
    return (u8*)path + ofs;
}

cLight::cLight()
{
    be_flag |= LIGHT_BE_TRANS;
    parent = 0xFFFF;
}

void cLight::move()
{
    ((void (**)(cLight*))LightMgr.func_tbl)[id](this);
}

cLight& cLight::operator=(const cLightWork& work_data)
{
    be_flag = work_data.be_flag;
    type = work_data.type;
    id = work_data.id;
    mask = work_data.mask;
    pos.x = work_data.pos_x;
    pos.y = work_data.pos_y;
    pos.z = work_data.pos_z;
    pos.w = 1.0f;
    range = work_data.range;
    base_color = work_data.color;
    bright = work_data.bright;
    parent_kind = work_data.parent_kind;
    kind = work_data.kind;
    field_0x32 = work_data.field_0x1e;
    field_0x33 = work_data.field_0x1f;
    parent_no = work_data.parent_no;
    hit_r = work_data.hit_r;
    field_0x3a = work_data.field_0x26;
    field_0x3c = work_data.field_0x28;
    setParent(work_data.parent_kind, work_data.parent_no);
    memcpy(&normal, &work_data.normal_x, 0x24);
    memcpy(work, work_data.field_0x50, sizeof(work));
    switch (type) {
    case 3:
    case 6:
        spot.normal.x = work_data.normal_x;
        spot.normal.y = work_data.normal_y;
        spot.normal.z = work_data.normal_z;
        spot.normal.w = 1.0f;
        spot.cutoff = *(float*)&work_data.field_0x38;
        spot.fade = work_data.fade;
        break;
    case 5:
        parallel.dir.x = work_data.normal_x;
        parallel.dir.y = work_data.normal_y;
        parallel.dir.z = work_data.normal_z;
        parallel.dir.w = 1.0f;
        parallel.flag = work_data.field_0x38;
        parallel.fade = work_data.fade;
        break;
    }
    return *this;
}

bool cLight::checkScr()
{
    return isAlive() ? ckFlag(LIGHT_BE_SCR) : false;
}

int cLight::setParent(u8 kind, u32 no)
{
    parent_kind = kind;
    parent_no = no;
    calcParent();
    return 1;
}

/* Hangs the light on a model: an enemy, a part of the room or an object. */
bool cLight::setParent(cModel* model)
{
    u32 i;
    u32 cnt;

    if (!IsValidAdr(model)) {
        return false;
    }
    cnt = EmMgr.getArrayNum();
    for (i = 0; i < cnt; i++) {
        if (EmMgr.fastAt(i) == model) {
            setParent(1, (parent_no & 0xFFFF0000) | model->id);
            return true;
        }
    }
    for (i = 0; i < 250; i++) {
        if (SmdGetGroupObjPtr2(i) == model) {
            setParent(2, (parent_no & 0xFFFF0000) | i);
            return true;
        }
    }
    cnt = ObjMgr.getArrayNum();
    for (i = 0; i < cnt; i++) {
        if (ObjMgr.fastAt(i) == model) {
            setParent(4, (parent_no & 0xFFFF0000) | i);
            return true;
        }
    }
    return false;
}

/* Looks for the model that the light hangs on. */
cModel* cLight::calcParent()
{
    switch (parent_kind) {
    case 1:
        parent_model = EmMgr.getEmPtr((u8)parent_no, NULL);
        break;
    case 2:
        parent_model = SmdGetGroupObjPtr((u16)parent_no);
        break;
    case 3:
        if (getRoomEtcOnLight((u16)parent_no, (cEm**)&parent_model, 0)) {
            break;
        }
    case 0:
        parent_model = NULL;
        break;
    case 4:
        parent_model = ObjMgr.fastAt((u16)parent_no);
        break;
    }
    return parent_model;
}

/* The part that the light hangs on */
cParts* cLight::getCoord()
{
    cModel* model = parent_model;
    int no = parent_no >> 16;

    if (model == NULL) {
        return NULL;
    }
    if (!model->isAlive()) {
        return NULL;
    }
    if (no >= model->parts_num) {
        return NULL;
    }
    return model->getPartsPtr(no);
}

bool cLight::isParent(const cModel* model)
{
    return model == parent_model;
}

/* From the place on the parent into the world */
int cLight::calcPos(tagVec* src, tagVec* dst)
{
    if (!IsValidAdr(dst)) {
        return 0;
    }
    switch (parent_kind) {
    case 0:
    default:
        *(Vec*)dst = *(Vec*)src;
        break;
    case 1:
    case 2:
    case 4: {
        cParts* parts = getCoord();
        if (parts != NULL) {
            PSMTXMultVec(parts->mat, (Vec*)src, (Vec*)dst);
        } else if (!(parent_kind == 1 && parent_id == 3)) {
            setTrans(0);
        }
        break;
    }
    case 3: {
        cEm* em;
        int no = parent_no >> 16;
        if (!getRoomEtcOnLight(parent_no, &em, 0)) {
            em = NULL;
            break;
        }
        if (em != NULL && em->isAlive() && no < em->parts_num) {
            PSMTXMultVec(em->getPartsPtr(no)->mat, (Vec*)src, (Vec*)dst);
        }
        break;
    }
    }
    return 1;
}

/* A direction from the parent into the world */
int cLight::getNormal(tagVec* src, tagVec* dst)
{
    cModel* model;
    int no;

    if (!IsValidAdr(dst)) {
        return 0;
    }
    switch (parent_kind) {
    case 0:
    default:
        *(Vec*)dst = *(Vec*)src;
        break;
    case 1: {
        u32 parent = parent_no;
        no = parent >> 16;
        model = EmMgr.getEmPtr((u8)parent, NULL);
        if (!IsValidAdr(model) || !model->isAlive() || no >= model->parts_num) {
            *(Vec*)dst = *(Vec*)src;
            return 0;
        }
        PSMTXMultVecSR(model->getPartsPtr(no)->mat, (Vec*)src, (Vec*)dst);
        break;
    }
    case 2: {
        u32 parent = parent_no;
        no = parent >> 16;
        model = SmdGetGroupObjPtr((u16)parent);
        if (model->isAlive() && no < model->parts_num) {
            PSMTXMultVecSR(model->getPartsPtr(no)->mat, (Vec*)src, (Vec*)dst);
            if (dst->x == 0.0f && dst->y == 0.0f && dst->z == 0.0f) {
                dst->x = 0.001f;
            }
        }
        break;
    }
    case 3: {
        u32 parent = parent_no;
        no = parent >> 16;
        if (!getRoomEtcOnLight(parent, (cEm**)&model, 0)) {
            model = NULL;
            break;
        }
        if ((model->be_flag & BE_ALIVE) && no < model->parts_num) {
            PSMTXMultVecSR(model->getPartsPtr(no)->mat, (Vec*)src, (Vec*)dst);
        }
        break;
    }
    case 4: {
        u32 parent = parent_no;
        no = parent >> 16;
        model = ObjMgr.at((u16)parent);
        PSMTXMultVecSR(model->getPartsPtr(no)->mat, (Vec*)src, (Vec*)dst);
        break;
    }
    }
    return 1;
}

void cLight::setTrans(int on)
{
    if (on) {
        be_flag |= LIGHT_BE_TRANS;
    } else {
        be_flag &= ~LIGHT_BE_TRANS;
    }
}

/* Keeps the light out of the walls. */
void cLight::hitAdjust()
{
    if (hit_r == 0.0f) {
        return;
    }
    Vec pos = world_pos;
    Vec from;
    if (parent_model != NULL) {
        from.x = parent_model->pos.x;
        from.y = pos.y;
        from.z = parent_model->pos.z;
    } else {
        from = pos;
    }
    if (SatMgr.polySphereCk(&from, &pos, hit_r, 0x80, NULL, 0x8C2800) == 1) {
        world_pos = pos;
    }
}

void cLight::setSpotNormal(tagVec& dir)
{
    normal = *(Vec*)&dir;
}

void cLight::setSpotTarget(tagVec& target)
{
    Vec dir;

    PSVECSubtract((Vec*)&target, &pos, &dir);
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
        dir.x = dir.y = dir.z = 0.0f;
    } else {
        PSVECNormalize(&dir, &dir);
    }
    setSpotNormal(dir);
}

void cLightMgr::setItemLight()
{
    cLight* light = create(LIT_TYPE_0, 10, 0, 0);

    if (light != NULL) {
        light->kind = 0x7F;
    }
}

void cLightMgr::beginEvent()
{
    offKind(0x7F);
}

void cLightMgr::endEvent()
{
    onKind(0x7F);
}

cLightEnv* cLit::getCut(u16 no)
{
    u32* ofs = cut;

    if (no >= cut_num || ofs[no] == 0) {
        return NULL;
    }
    return (cLightEnv*)((u32)this + ofs[no]);
}

/* Brings a file of an older version up to the newest one. */
int cLit::versionUp()
{
    u32 i;
    u32 j;
    cLightEnv* env;
    cLightWork* wk;

    if (version < 0x21) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                env->lod_pow = 0;
                env->lod_num = 5;
                env->lod_type = 0;
                env->lod_dist = 0.0f;
            }
        }
    }
    if (version < 0x23) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                for (j = 0; j < env->light_num; j++) {
                    wk = env->getLightWork(j);
                    if (wk->kind != 0) {
                        wk->kind = 0;
                    }
                }
            }
        }
    }
    if (version < 0x24) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                env->ambient_em = env->ambient_scr;
                env->ambient = env->ambient_em;
            }
        }
    }
    if (version < 0x25) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                for (j = 0; j < env->light_num; j++) {
                    wk = env->getLightWork(j);
                    if (wk->id == 1) {
                        wk->color = *(_GXColor*)&wk->field_0x50;
                    }
                }
            }
        }
    }
    if (version < 0x26) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                env->cs_scale[1] = 2;
                env->cs_scale[0] = 2;
            }
        }
    }
    if (version < 0x27) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                env->flag = 0;
                env->tune[0].r = 0;
                env->tune[0].g = 0;
                env->tune[0].b = 0;
                env->tune[0].a = 0;
                env->tune[1].r = 0;
                env->tune[1].g = 0;
                env->tune[1].b = 0;
                env->tune[1].a = 0;
                env->tune[2].r = 0;
                env->tune[2].g = 0;
                env->tune[2].b = 0;
                env->tune[2].a = 0;
            }
        }
    }
    if (version < 0x28) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                env->contrast[0] = 0;
                env->contrast[1] = 0;
                env->contrast[2] = 0;
            }
        }
    }
    if (version < 0x29) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                env->hokan_time = 0;
            }
        }
    }
    if (version < 0x2A) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                for (j = 0; j < env->light_num; j++) {
                    wk = env->getLightWork(j);
                    if (wk->mask & 0x1) {
                        wk->mask |= 0x40;
                    }
                }
            }
        }
    }
    if (version < 0x2B) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                for (j = 0; j < env->light_num; j++) {
                    wk = env->getLightWork(j);
                    wk->field_0x1f = 3;
                }
            }
        }
    }
    if (version < 0x2C) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                env->wind.ang = 0;
                env->wind.power = 0;
                env->wind.rate = 0;
            }
        }
    }
    if (version < 0x30) {
        for (i = 0; i < cut_num; i++) {
            if (IsValidAdr(env = getCut(i))) {
                env->mpg_type = 0;
            }
        }
    }
    int max = getMaxLight();
    if (max_light != max) {
        max_light = max;
    }
    version = 0x31;
    for (i = 0; i < cut_num; i++) {
        if (IsValidAdr(env = getCut(i))) {
            if (env->cs_scale[0] >= 6) {
                env->cs_scale[0] = 3;
            }
            if (env->cs_scale[1] >= 6) {
                env->cs_scale[1] = 3;
            }
        }
    }
    return 1;
}

int cLit::getMaxLight()
{
    u32 max = 0;

    for (u32 i = 0; i < cut_num; i++) {
        cLightEnv* env = getCut(i);
        if (env != NULL && max < env->light_num) {
            max = env->light_num;
        }
    }
    return max;
}

/* The screen with the items has lights of its own: the others are set aside. */
void cLightMgr::inSscrn()
{
    deleteScr();
    save_num = num;
    num = 10;
    save_active = active;
    offKind(0x7F);
}

void cLightMgr::outSscrn(u32 mode)
{
    num = save_num;
    active = save_active;
    switch (mode) {
    case 0:
    default:
        LightMgr.update(0, 0);
        break;
    case 1:
        LightMgr.update(CamCtrl.area_no, 0);
        break;
    case 2:
        STA_ON(STATUS_FLAG_25);
        LightMgr.setThermo();
        break;
    }
    LightMgr.onKind(0x7F);
}

void cPenWind::set()
{
    float x = ang * 3.1415927f / 127.0f;
    float y = power * 0.01f;
    float z = rate * 0.01f;

    PenWindSet(x, y, z);
}
