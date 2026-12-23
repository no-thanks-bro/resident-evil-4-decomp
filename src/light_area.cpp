#include "light_area.h"
#include "area.h"
#include "em.h"
#include "global.h"
#include "math.h"
#include "model.h"
#include "obj_rocket.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "sub.h"
#include "vu0math.h"

enum { LIGHT_AREA_NONE = 0xFF };

enum { TARGET_PLAYER, TARGET_EM, TARGET_SUB };

/* An area in which the models are lit by lights of their own. */
struct LIGHT_AREA {
    u8 field_0x00[2];
    u8 light_pl;        /* 0x02 */
    u8 light_em;        /* 0x03 */
    AREA_HIT_DATA area; /* 0x04 */
    u8 field_0x34[4];
    s8 ratio;           /* 0x38: in percent */
    u8 light_sub;       /* 0x39 */
    u8 field_0x3a[0x9e];
};

struct LIGHT_AREA_FILE {
    u32 num;
    u8 field_0x04[0xc];
    LIGHT_AREA area[1]; /* 0x10 */
};

static LIGHT_AREA_FILE* Light_area_file;

static void checkArea(cEm* em, int target);

void LightAreaInit()
{
    Light_area_file = NULL;
}

int LightAreaDataLoad(u32 file)
{
    Light_area_file = (LIGHT_AREA_FILE*)file;
    return 1;
}

void LightAreaUpdate()
{
    if (!Light_area_file) {
        return;
    }
    if (!Light_area_file->num) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->isAlive() == true && em->state.isLit() == true) {
            int target;
            if (em == pPL) {
                target = TARGET_PLAYER;
            } else {
                target = em == pSUB ? TARGET_SUB : TARGET_EM;
            }
            checkArea(em, target);
        }
    }
}

/* Which lights a model gets and how strongly: those of the area it stands in, the change comes little by little */
static void checkArea(cEm* em, int target)
{
    static float speed = 0.3f;
    LIGHT_AREA_FILE* file = Light_area_file;
    tagVec pos = em->pos;
    pos.y += 100.0f;
    LIGHT_AREA* area = file->area;

    if (!em->state.isScale()) {
        em->state.setScale(1.0f);
    }
    float ratio = 0.0f;
    int hit = 0;
    for (u32 i = 0; i < file->num; i++, area++) {
        if (target == TARGET_PLAYER && area->light_pl == LIGHT_AREA_NONE) {
            continue;
        }
        if (target == TARGET_EM && area->light_em == LIGHT_AREA_NONE) {
            continue;
        }
        if (target == TARGET_SUB && area->light_sub == LIGHT_AREA_NONE) {
            continue;
        }
        if (AreaHitCheck(&area->area, &pos) == 1) {
            hit = 1;
            ratio = area->ratio / 100.0f;
            if (target == TARGET_PLAYER) {
                em->state.setLight(area->light_pl);
            } else if (target == TARGET_EM) {
                em->state.setLight(area->light_em);
            } else if (target == TARGET_SUB) {
                em->state.setLight(area->light_sub);
            }
            break;
        }
    }
    float now = em->state.getScale();
    if (hit == 1) {
        now += (ratio - now) * speed;
        em->state.setScaleOn(true);
    } else {
        now += (1.0f - now) * speed;
        if (ABSF(1.0f - now) < 0.05f) {
            em->state.setScaleOn(false);
        }
    }
    em->state.setScale(now);

    if (em == pPL) {
        cPlayer* pl = (cPlayer*)em;
        if (pl->wep->obj) {
            pl->wep->obj->state.SetLightIgnore(1);
            pl->wep->obj->state.setScale(now);
            pl->wep->obj->state.setLight(em->state.getLight());
            if (em->state.isScale()) {
                pl->wep->obj->state.setScaleOn(true);
            } else {
                pl->wep->obj->state.setScaleOn(false);
            }
            cObjLauncher* wep = (cObjLauncher*)pl->wep->obj;
            if (wep->id == 0x23 && wep->rocket) {
                wep->rocket->state.SetLightIgnore(1);
                wep->rocket->state.setScale(now);
                wep->rocket->state.setLight(pl->state.getLight());
                if (em->state.isScale()) {
                    wep->rocket->state.setScaleOn(true);
                } else {
                    wep->rocket->state.setScaleOn(false);
                }
            }
        }
    }
}

cLightInfo::cLightInfo()
{
    for (int i = 0; i < 4; i++) {
        light[i] = 0;
    }
    flag = 0;
    type = 0;
    parts = 0;
    field_0x7b = 0;
    mask = 0;
    ofs.x = ofs.y = ofs.z = 0.0f;
    size.x = size.y = size.z = 0.0f;
}

int cLightInfo::init2(u8 light_type, short parts_no, tagVec* light_ofs, tagVec* light_size, u8 light_flag)
{
    for (int i = 0; i < 4; i++) {
        light[i] = 0;
    }
    type = light_type;
    flag = light_flag;
    parts = parts_no;
    mask = 0xFFFFFFFF;
    *(tagVec*)&ofs = *light_ofs;
    *(tagVec*)&size = *light_size;
    switch (type & 3) {
    case 0:
        radius = size.x + size.y;
        break;
    default:
        radius = size.x;
        break;
    case 2:
        radius = SQRTF(size.x * size.x + size.y * size.y + size.z * size.z);
        break;
    }
    return 1;
}

void cLightInfo::updateMatrix(cModel* model)
{
    Vec pos;
    Mtx m;

    pos.x = ofs.x * model->sca.x;
    pos.y = ofs.y * model->sca.y;
    pos.z = ofs.z * model->sca.z;
    RotVector(&pos, &model->ang, &pos);
    if (parts == 0) {
        PSVECAdd(&pos, &model->pos, &pos);
    } else {
        if (!model->parts) {
            return;
        }
        PSVECAdd(&pos, &model->getPartsPtr(parts - 1)->world, &pos);
    }
    RotMatrix(m, model->ang);
    TransMatrix(m, pos);
    PSMTXInverse(m, inv);
}

int cLightInfo::getPos(cModel* model, tagVec& pos)
{
    if (parts > 0) {
        cModel* p = (cModel*)model->getPartsPtr(parts - 1);
        if (!IsValidAdr(p)) {
            p = model;
        }
        model = p;
        PSMTXMultVecSR(model->mat, &ofs, (Vec*)&pos);
        PSVECAdd((Vec*)&pos, &model->world, (Vec*)&pos);
    } else {
        PSMTXMultVecSR(model->mat, &ofs, (Vec*)&pos);
        PSVECAdd((Vec*)&pos, &model->pos, (Vec*)&pos);
    }
    return (int)model;
}

int cLightPath::setPath(u8* path, u8 path_flag)
{
    top = path;
    now = path;
    flag = path_flag;
    return 1;
}

inline void getPathValue(const u8* now, u32& value)
{
    value = *now;
}

/* The next value of the list. Above 200 it is over: flag 0x1 = stay there, else from the top; 0x2 = bright and dark exchanged */
int cLightPath::movePath()
{
    u32 value;

    getPathValue(now, value);
    if (value > 200) {
        if (flag & 1) {
            getPathValue(now, value);
            goto end;
        }
        now = top;
        getPathValue(now, value);
    }
    if (flag & 2) {
        value = (u8)(200 - value);
    }
    now++;
end:
    return value;
}
