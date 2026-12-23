/* Effects that the game calls by their purpose: steps, water, sounds of the room, the line of the laser. */
#include "esp_call.h"
#include "TexRender.h"
#include "area.h"
#include "atari.h"
#include "coord.h"
#include "eff_sys.h"
#include "em.h"
#include "esp.h"
#include "esp00.h"
#include "esp01.h"
#include "esp02.h"
#include "esp03.h"
#include "esp04.h"
#include "esp05.h"
#include "esp06.h"
#include "esp07.h"
#include "esp08.h"
#include "esp09.h"
#include "esp0a.h"
#include "esp0b.h"
#include "esp0c.h"
#include "esp0d.h"
#include "esp0e.h"
#include "esp0f.h"
#include "esp10.h"
#include "esp11.h"
#include "esp12.h"
#include "esp13.h"
#include "esp14.h"
#include "esp15.h"
#include "esp16.h"
#include "esp17.h"
#include "esp18.h"
#include "esp19.h"
#include "esp1a.h"
#include "esp1b.h"
#include "esp3f.h"
#include "esp40.h"
#include "esp41.h"
#include "esp42.h"
#include "esp43.h"
#include "esp44.h"
#include "esp45.h"
#include "esp46.h"
#include "esp47.h"
#include "esp48.h"
#include "esp49.h"
#include "esp4a.h"
#include "esp4b.h"
#include "esp4c.h"
#include "esp4d.h"
#include "esp4e.h"
#include "esp4f.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "vu0math.h"

#define SE_FUNC_NUM 8

static TEXBLEND_TBL em2d_blend_tbl[4];
void (*pSeFunc[SE_FUNC_NUM])(tagVec*);
TexRenderMng* g_pMgr;

/* Every kind of effect: what makes it and what draws it */
void EffSetId()
{
    EspFuncTblSet(0x00, Esp00_Create, EspCommonTrans);
    EspFuncTblSet(0x01, Esp01_Create, Esp01_Trans);
    EspFuncTblSet(0x02, Esp02_Create, Esp02_Trans);
    EspFuncTblSet(0x03, Esp03_Create, Esp03_Trans);
    EspFuncTblSet(0x04, Esp04_Create, Esp04_Trans);
    EspFuncTblSet(0x05, Esp05_Create, EspCommonTrans);
    EspFuncTblSet(0x06, Esp06_Create, EspCommonTrans);
    EspFuncTblSet(0x07, Esp07_Create, EspCommonTrans);
    EspFuncTblSet(0x08, Esp08_Create, Esp08_Trans);
    EspFuncTblSet(0x09, Esp09_Create, Esp09_Trans);
    EspFuncTblSet(0x0A, Esp0a_Create, Esp0a_Trans);
    EspFuncTblSet(0x0B, Esp0b_Create, Esp0b_Trans);
    EspFuncTblSet(0x0C, Esp0c_Create, Esp0c_Trans);
    EspFuncTblSet(0x0D, Esp0d_Create, EspCommonTrans);
    EspFuncTblSet(0x0E, Esp0e_Create, Esp0e_Trans);
    EspFuncTblSet(0x0F, Esp0f_Create, Esp0f_Trans);
    EspFuncTblSet(0x10, Esp10_Create, EspCommonTrans);
    EspFuncTblSet(0x11, Esp11_Create, Esp11_Trans);
    EspFuncTblSet(0x12, Esp12_Create, Esp12_Trans);
    EspFuncTblSet(0x13, Esp13_Create, EspCommonTrans);
    EspFuncTblSet(0x14, Esp14_Create, EspCommonTrans);
    EspFuncTblSet(0x15, Esp15_Create, EspCommonTrans);
    EspFuncTblSet(0x16, Esp16_Create, Esp16_Trans);
    EspFuncTblSet(0x17, Esp17_Create, EspCommonTrans);
    EspFuncTblSet(0x18, Esp18_Create, Esp18_Trans);
    EspFuncTblSet(0x19, Esp19_Create, Esp19_Trans);
    EspFuncTblSet(0x1A, Esp1a_Create, EspCommonTrans);
    EspFuncTblSet(0x1B, Esp1b_Create, EspCommonTrans);
    EspFuncTblSet(0x3F, Esp3f_Create, NULL);
    EspFuncTblSet(0x40, Esp40_Create, EspCommonTrans);
    EspFuncTblSet(0x41, Esp41_Create, EspCommonTrans);
    EspFuncTblSet(0x42, Esp42_Create, EspCommonTrans);
    EspFuncTblSet(0x43, Esp43_Create, EspCommonTrans);
    EspFuncTblSet(0x44, Esp44_Create, EspCommonTrans);
    EspFuncTblSet(0x45, Esp45_Create, Esp45_Trans);
    EspFuncTblSet(0x46, Esp46_Create, Esp46_Trans);
    EspFuncTblSet(0x47, Esp47_Create, Esp47_Trans);
    EspFuncTblSet(0x48, Esp48_Create, EspCommonTrans);
    EspFuncTblSet(0x49, Esp49_Create, EspCommonTrans);
    EspFuncTblSet(0x4A, Esp4a_Create, Esp4a_Trans);
    EspFuncTblSet(0x4B, Esp4b_Create, EspCommonTrans);
    EspFuncTblSet(0x4C, Esp4c_Create, Esp4c_Trans);
    EspFuncTblSet(0x4D, Esp4d_Create, Esp4d_Trans);
    EspFuncTblSet(0x4E, Esp4e_Create, Esp4e_Trans);
    EspFuncTblSet(0x4F, Esp4f_Create, EspCommonTrans);
}

void EspCallSeType(u8 type, tagVec* pos)
{
    if (EspGenGetMoveLoop()) {
        return;
    }
    switch (type) {
    case 0:
        break;
    case 1:
        SndCall(6, 0x2F, pos, 0, 0, NULL);
        break;
    case 2:
        SndCall(6, 0xD, pos, 0, 0, NULL);
        break;
    }
}

/* The splash or the dust of a foot; what it is depends on the ground. */
void EspFootCall(ESP_FOOT_TYPE type, u8 ground, tagVec* pos)
{
    cPlayer* pl = pPL;
    Vec p;
    float floor;
    switch (type) {
    case ESP_FOOT_TYPE_0:
        switch (ground) {
        case 0:
            break;
        case 1:
            EstSet(NULL, 0xFFFFFFFF, pos, NULL, EST_COMMON, 4, 0, 0, NULL, NULL);
            break;
        case 2:
            EstSet(NULL, 0xFFFFFFFF, pos, NULL, EST_COMMON, 0x16, 0, 0, NULL, NULL);
            break;
        case 3:
            EstSet(NULL, 0xFFFFFFFF, pos, NULL, EST_COMMON, 4, 0, 0, NULL, NULL);
            break;
        case 4:
            floor = EatMgr.getFloor(&pl->pos, NULL, 600.0f, 100000.0f, 0);
            p.x = pl->pos.x;
            p.y = floor;
            p.z = pl->pos.z;
            EstSet(NULL, 0xFFFFFFFF, &p, NULL, pl->room_eff->foot0_file, pl->room_eff->foot0_no, 0, 0, NULL, NULL);
            break;
        }
        break;
    case ESP_FOOT_TYPE_1:
        switch (ground) {
        case 0:
            break;
        case 2:
            EstSet(NULL, 0xFFFFFFFF, pos, NULL, EST_COMMON, 0x17, 0, 0, NULL, NULL);
            break;
        case 1:
        case 3:
            EstSet(NULL, 0xFFFFFFFF, pos, NULL, EST_COMMON, 5, 0, 0, NULL, NULL);
            break;
        case 4:
            floor = EatMgr.getFloor(&pl->pos, NULL, 600.0f, 100000.0f, 0);
            p.x = pl->pos.x;
            p.y = floor;
            p.z = pl->pos.z;
            EstSet(NULL, 0xFFFFFFFF, &p, NULL, pl->room_eff->foot1_file, pl->room_eff->foot1_no, 0, 0, NULL, NULL);
            break;
        }
        break;
    }
}

/* Waves around the player, when the foot is under water */
int EspPlWaterCall(ESP_FOOT_TYPE, tagVec* pos)
{
    int ret = 0;
    float height;
    if (GetWaterHeight(*pos, &height) && pos->y < height - 90.0f) {
        ret = 1;
        AddWaterPower(pPL->pos, 0.25f);
        tagVec p = *pos;
        p.y = height;
    }
    return ret;
}

void EffCrearRoomSeFunc()
{
    for (u32 i = 0; i < SE_FUNC_NUM; i++) {
        pSeFunc[i] = NULL;
    }
}

void EffSetRoomSeFunc(void (*func)(tagVec*), u32 no)
{
    if (no < SE_FUNC_NUM) {
        pSeFunc[no] = func;
    }
}

void EffCallRoomSeFunc(u32 no, tagVec* pos)
{
    if (no < SE_FUNC_NUM) {
        if (pSeFunc[no]) {
            pSeFunc[no](pos);
        }
    }
}

/* Switches the effects of the areas on in which the player, or the camera, is. */
void EffAreaUpdate()
{
    cEspSystem* sys = g_pEspSys;
    if (STA_CK(STATUS_FLAG_34)) {
        STA_ON(STATUS_FLAG_26);
    } else {
        STA_OFF(STATUS_FLAG_26);
    }
    if (SPF_CK(STOP_FLAG_1A)) {
        return;
    }
    if (sys->sst_area == NULL) {
        return;
    }
    Vec pos;
    if (!STA_CK(STATUS_FLAG_4F)) {
        pos = pPL->pos;
        pos.y += 100.0f;
    } else {
        pos = pG->camera.pos;
    }
    u32 bits = 0;
    SST_AREA* area = sys->sst_area->area;
    for (u32 i = 0; i < sys->sst_area->num; i++, area++) {
        if (AreaHitCheck(&area->hit, &pos) == 1) {
            bits |= 1 << area->no;
            if (area->flag & 1) {
                STA_ON(STATUS_FLAG_26);
            }
        }
    }
    bits |= sys->sst_add_area_flag;
    for (u32 no = 0; no < 32; no++) {
        if (bits & (1 << no)) {
            EffSetAreaState(no, 1);
        } else {
            EffSetAreaState(no, 0);
        }
    }
}

/* Is it in an area that is inside a house? */
int EffAreaCheckInRoom(const tagVec& pos)
{
    cEspSystem* sys = g_pEspSys;
    SST_AREA* area = sys->sst_area->area;
    for (u32 i = 0; i < sys->sst_area->num; i++, area++) {
        if (AreaHitCheck(&area->hit, &pos) == 1 && area->flag & 1) {
            return 1;
        }
    }
    return 0;
}

int EffAreaCheckNo(const tagVec& pos, u32 no)
{
    cEspSystem* sys = g_pEspSys;
    SST_AREA* area = sys->sst_area->area;
    for (u32 i = 0; i < sys->sst_area->num; i++, area++) {
        if (no == area->no && AreaHitCheck(&area->hit, &pos) == 1) {
            return 1;
        }
    }
    return 0;
}

/* Lays a texture over the model in which an effect is drawn. */
void EffEm2d_setTexRender(cModel* model)
{
    TEXBLEND_TBL* tbl = em2d_blend_tbl;
    if (!STA_CK(STATUS_FLAG_3B)) {
        if (!GetTexRenderMgr(&g_pMgr)) {
            return;
        }
        STA_ON(STATUS_FLAG_3B);
        g_pMgr->height = g_pMgr->width = 64;
        tbl->num = 1;
        tbl->tex[0].no = 0xF7;
        tbl->field_0x01 = 0;
        tbl->tex[0].render_no = g_pMgr->no;
        g_pMgr->type = (RTX_REPTYPE)1;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x25, 0x1F, g_pMgr->est_flag | 0x801, 0, NULL, NULL);
    }
    model->model_info->setTexBlendTbl(tbl);
    model->model_info->setBlendRatio(0);
}

void EspDrawLaserLine(Vec pos, Vec end, float range)
{
    cEsp* esp;
    if (EspEstSetSelect(EST_COMMON, 3, 0, &esp, 0)) {
        ESP19_WORK* wk = &((cEsp19*)esp)->work;
        esp->pos = pos;
        wk->end = end;
        wk->range *= range;
        if (STA_CK(STATUS_FLAG_3F)) {
            esp->blend = 0;
            esp->a *= 0.8f;
        }
    }
}

/* A shot of the machine gun: flies from pos in the direction dir. */
void EspSetGatling(Vec pos, Vec dir)
{
    cEsp* esp;
    if (EspEstSetSelect(EST_COMMON, 0x52, 0, &esp, 0)) {
        esp->pos = pos;
        esp->speed = dir;
        VECNormalize(&esp->speed, &esp->speed);
        PSVECScale(&esp->speed, &esp->speed, 3000.0f);
        if (STA_CK(STATUS_FLAG_46)) {
            esp->core.flag |= 1;
        }
        esp->flag2 |= 0x40;
    }
}

/* The player is drawn earlier while he stands in water. */
void setPlWaterOtType()
{
    Vec* foot = &pPL->getPartsPtr(3)->world;
    float height;
    if (GetWaterHeight(pPL->pos, &height) && foot->y < height) {
        pPL->ot_kind = 0;
    } else {
        pPL->ot_kind = 7;
    }
}
