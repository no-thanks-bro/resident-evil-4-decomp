#include "light.h"
#include "EtcModel.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "filter00.h"
#include "filter0c.h"
#include "global.h"
#include "include_asm.h"
#include "light01.h"
#include "light07.h"
#include "light08.h"
#include "main.h"
#include "math.h"
#include "model.h"
#include "obj.h"
#include "pen_cloth.h"
#include "ps2_dealtim2.h"
#include "ps2gx.h"
#include "scr_smd.h"
#include "sub.h"
#include "view.h"

cLightMgr LightMgr;

/* While the screen with the items is open */
static u32 save_num;
static cLight* save_active;

void light_move(cLight* light);
static bool check_hit(cModel* model, cLight* light);
bool check_capsule(cModel* model, cLight* light);
static bool check_sphere(cModel* model, cLight* light);
bool check_box(cModel* model, cLight* light);

/* Does a light reach a model? By the shape of cLightInfo */
static bool (*check_func[4])(cModel*, cLight*) = { check_capsule, check_sphere, check_box, check_sphere };

cLightMgr::cLightMgr() : cManager<cLight>(0x130, 0)
{
}

void cLightMgr::log(char* format, ...)
{
}

/* func: what a light does, by cLight::field_0x0e */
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
    field_0xcc = (cLit*)lit1;
    ((cLit*)lit1)->versionUp();
    field_0xd0 = (cLit*)lit2;
    lit = (cLit*)lit1;
    array = NULL;
    num = 0;
    field_0xf0 = 0;
    field_0xdc = 1.0f;
    resetTune();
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
    cLight* light = create((u32)work->field_0x02);

    if (light == NULL || !light->isAlive()) {
        return NULL;
    }
    *light = *work;
    light->move();
    return light;
}

cLight* cLightMgr::createBack(const cLightWork* work)
{
    cLight* light = cManager<cLight>::createBack(work->field_0x02);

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
        light->be_flag = flag | 0x3;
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
        light->be_flag = flag | 0x3;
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
        p = field_0xcc;
        break;
    case LIT_TYPE_2:
        p = field_0xd0;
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
        p = field_0xcc;
        break;
    case LIT_TYPE_2:
        p = field_0xd0;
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
        if (p->field_0x31 == no) {
            return p;
        }
    }
    return NULL;
}

/* 0 = the one of the room */
int cLightMgr::roomLitSet(u32 no)
{
    if (no == 0) {
        no = (u32)field_0xcc;
    }
    lit = (cLit*)no;
    return 1;
}

bool cLightMgr::roomLitCheck()
{
    return lit == field_0xcc;
}

int cLightMgr::move()
{
    hokanMove();
    dieCheck();
    STA_ON(STATUS_FLAG_36);
    forEach(light_move);
    return 1;
}

INCLUDE_ASM(hokanMove__9cLightMgr);

INCLUDE_ASM(light_move__FP6cLight);

cLightEnv* cLightMgr::getEnvPtr()
{
    return &env;
}

void Light00_Move(cLight* light)
{
    light->color = light->base_color;
}

INCLUDE_ASM(setModel2__9cLightMgrP6cModel);

/* The lights that reach a cloth: up to 4 */
void cLightMgr::setCloth(cModel* model, u32)
{
    int cnt = 0;

    for (u32 i = 0; i < num; i++) {
        cLight* light = fastAt(i);
        if ((light->be_flag & 0x3) != 0x3) {
            continue;
        }
        if (light->field_0x0e == 4) {
            continue;
        }
        if (!(light->field_0x0f & 0x10)) {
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
    esp->field_0x20 = 0;
    for (u32 i = 0; i < num; i++) {
        cLight* light = fastAt(i);
        if ((light->be_flag & 0x3) != 0x3) {
            continue;
        }
        if (!(light->field_0x0f & mask)) {
            continue;
        }
        if (esp->field_0x20 == 8) {
            return;
        }
        esp->field_0x00[esp->field_0x20] = light;
        esp->field_0x20++;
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
    Vec pos = light->field_0x90;
    if (GetDistance3(&center, &pos) < info->size.x + light->field_0x10 || light->field_0x10 == 0.0f) {
        return true;
    }
    return false;
}

INCLUDE_ASM(check_capsule__FP6cModelP6cLight);

INCLUDE_ASM(check_box__FP6cModelP6cLight);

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
        p = field_0xcc;
        break;
    case LIT_TYPE_2:
        p = field_0xd0;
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
            View.setFarPlane(fog->end * (1.0f - env.field_0x44) + 1.0f);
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
            light->field_0x0f &= ~mask;
        }
    }
}

INCLUDE_ASM(setEnv__9cLightMgrP9cLightEnvSc);

void cLightMgr::setTune(cLightEnv* cut)
{
    if (cut->flag & 0x1) {
        tune[0] = cut->tune[0];
        tune[1] = cut->tune[1];
        tune[2] = cut->tune[2];
    } else {
        resetTune();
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
        if (light->be_flag & 0x2) {
            light->calcParent();
            light->calcPos(&light->field_0x20, &light->field_0x90);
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
    be_flag |= 0x2;
    parent = 0xFFFF;
}

void cLight::move()
{
    ((void (**)(cLight*))LightMgr.field_0x14)[field_0x0e](this);
}

INCLUDE_ASM(__as__6cLightRC10cLightWork);

bool cLight::checkScr()
{
    return isAlive() ? ckFlag(0x4) : false;
}

int cLight::setParent(u8 kind, u32 no)
{
    field_0x30 = kind;
    parent_no = no;
    calcParent();
    return 1;
}

INCLUDE_ASM(setParent__6cLightP6cModel);

/* Looks for the model that the light hangs on. */
cModel* cLight::calcParent()
{
    switch (field_0x30) {
    case 1:
        field_0xa0 = EmMgr.getEmPtr((u8)parent_no, NULL);
        break;
    case 2:
        field_0xa0 = SmdGetGroupObjPtr((u16)parent_no);
        break;
    case 3:
        if (getRoomEtcOnLight((u16)parent_no, (cEm**)&field_0xa0, 0)) {
            break;
        }
    case 0:
        field_0xa0 = NULL;
        break;
    case 4:
        field_0xa0 = ObjMgr.fastAt((u16)parent_no);
        break;
    }
    return field_0xa0;
}

/* The part that the light hangs on */
cParts* cLight::getCoord()
{
    cModel* model = field_0xa0;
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
    return model == field_0xa0;
}

INCLUDE_ASM(calcPos__6cLightP6tagVecT1);

INCLUDE_ASM(getNormal__6cLightP6tagVecT1);

void cLight::setTrans(int on)
{
    if (on) {
        be_flag |= 0x2;
    } else {
        be_flag &= ~0x2;
    }
}

/* Keeps the light out of the walls. */
void cLight::hitAdjust()
{
    if (field_0x38 == 0.0f) {
        return;
    }
    Vec pos = field_0x90;
    Vec from;
    if (field_0xa0 != NULL) {
        from.x = field_0xa0->pos.x;
        from.y = pos.y;
        from.z = field_0xa0->pos.z;
    } else {
        from = pos;
    }
    if (SatMgr.polySphereCk(&from, &pos, field_0x38, 0x80, NULL, 0x8C2800) == 1) {
        field_0x90 = pos;
    }
}

void cLight::setSpotNormal(tagVec& dir)
{
    normal = *(Vec*)&dir;
}

void cLight::setSpotTarget(tagVec& target)
{
    Vec dir;

    PSVECSubtract((Vec*)&target, &field_0x20, &dir);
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
        light->field_0x31 = 0x7F;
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

INCLUDE_ASM(versionUp__4cLit);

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
