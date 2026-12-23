#include "est.h"
#include "area.h"
#include "at_eff_info.h"
#include "atari.h"
#include "eff_sys.h"
#include "em.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_efm.h"
#include "espgen.h"
#include "espgen10.h"
#include "espgen43.h"
#include "flr_at.h"
#include "global.h"
#include "math.h"
#include "new.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "vu0math.h"

#define ESP_SIZE 0x1D0
#define SST_NUM 32

enum {
    EST_COMMON = 0,
    EST_ROOM = 1,       /* the effects of the room */
    EST_SST = 0xD4,
    EST_NONE = 0xD6
};

struct EST_TABLE {
    u32 num;
    u32 ofs[1];
};

static void EspDeleteEvent();

/* The rooms at the lake */
#define IS_LAKE_ROOM(no) ((no) == 0x10A || (no) == 0x10B || (no) == 0x11A || (no) == 0x11B)

/* Starts the effects "no" of the file "file", at a part of a model or at a place. */
void EstSet(cModel* model, u32 parts, tagVec* pos, tagVec* ang, u32 file, u8 no, u16 flag, u8 kind, void* owner, ESPSEQ_CONTROL* control)
{
    EstSet(model, parts, pos, ang, EspGetEstAddr(file, no, 0), flag, kind, owner, file, control);
}

void EstSet(cModel* model, u32 parts, tagVec* pos, tagVec* ang, cEspSeqHead* head, u16 flag, u8 kind, void* owner, u32 file, ESPSEQ_CONTROL* control)
{
    cEspgen* gen;

    if (head == NULL || head->num == 0) {
        return;
    }
    if (STA_CK(STATUS_FLAG_4C)) {
        flag |= 0x2000;
    }
    if (STA_CK(STATUS_FLAG_46)) {
        flag |= 1;
    }
    if (!PullEspEspgen(&gen, flag, kind, EspgenGetCallNo(), owner, file, 1)) {
        return;
    }
    EspgenIncCallNo();
    gen->id = 0x10;

    ESPGEN10_WORK* wk = (ESPGEN10_WORK*)&gen->field_0x20;
    wk->head = head;
    wk->model = model;
    if (model) {
        wk->model_no = model->field_0x114;
    } else {
        wk->model_no = 0;
    }
    wk->time = 0;
    wk->field_0x0e = 0;
    if (parts == 0xFFFFFFFF) {
        wk->parts_no = head->parts_no;
    } else {
        wk->parts_no = parts;
    }
    if (pos == NULL) {
        wk->pos.x = head->pos[0];
        wk->pos.y = head->pos[1];
        wk->pos.z = head->pos[2];
    } else {
        wk->flag |= 2;
        wk->pos = *pos;
    }
    if (ang == NULL) {
        wk->ang.x = head->ang[0];
        wk->ang.y = head->ang[1];
        wk->ang.z = head->ang[2];
        PSVECScale(&wk->ang, &wk->ang, 3.14f / 180.0f);
    } else {
        wk->ang = *ang;
    }
    wk->seed = Rnd() | Rnd() << 8 | Rnd() << 16;
    if (control) {
        wk->pControl = &wk->control;
        wk->control = *control;
    } else {
        wk->pControl = NULL;
    }
}

/* Starts the effects "no" of all areas that the player stands in. */
void AreaSstSet(u8 no)
{
    cEspSystem* sys = g_pEspSys;

    if (sys->sst_area == NULL) {
        return;
    }
    Vec pos = pPL->pos;
    u32 areas = 0;

    pos.y += 100.0f;
    SST_AREA* area = sys->sst_area->area;
    for (u32 i = 0; i < sys->sst_area->num; i++, area++) {
        if (AreaHitCheck(&area->hit, &pos) == 1) {
            areas |= 1 << area->no;
        }
    }
    for (u32 i = 0; i < 32; i++) {
        if (areas & (1 << i)) {
            SstSet(EST_ROOM, i, (ESP_CORE_KIND)(i + 12), no, no, 0);
        }
    }
}

int GetSstDispFlag(u8 no)
{
    cEspSystem* sys = g_pEspSys;

    if (no >= SST_NUM) {
        return 0;
    }
    if (sys->sst_disp_flag & (1 << no)) {
        return 1;
    }
    return 0;
}

void SetSstDispFlag(u8 no, int on)
{
    cEspSystem* sys = g_pEspSys;

    if (no >= SST_NUM) {
        return;
    }
    if (on == 1) {
        if (!GetSstDispFlag(no)) {
            sys->sst_disp_flag |= 1 << no;
            AreaSstSet(no);
        } else {
            sys->sst_disp_flag |= 1 << no;
        }
    } else {
        sys->sst_disp_flag &= ~(1 << no);
    }
}

void SetSstAddAreaFlag(u32 flag)
{
    g_pEspSys->sst_add_area_flag = flag;
}

/* Starts the effects "from" to "to" of an area, as far as they are switched on. */
void SstSet(u32 file, u16 area, ESP_CORE_KIND kind, u8 from, u8 to, int loop)
{
    cEspSystem* sys = g_pEspSys;

    if (file >= 215) {
        return;
    }
    ESP_FILE* est = &sys->est_file[file];
    if (est->tex_no == EST_NONE) {
        return;
    }
    SST_TABLE* sst = (SST_TABLE*)est->sub;
    for (u32 i = 0; i < sst->num; i++) {
        if (sst->line[i].no < from || sst->line[i].no > to) {
            continue;
        }
        if (sst->line[i].area != area) {
            continue;
        }
        if (GetSstDispFlag(sst->line[i].no)) {
            EST_TABLE* table = (EST_TABLE*)est->adr;
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, (cEspSeqHead*)((u32)table + table->ofs[i]), 0x4001, kind, NULL, EST_SST, NULL);
        }
    }
    if (loop) {
        EspGenSetMoveLoop(200);
        EspGenLoopMove();
    }
}

void EffectEspDelete(u16 flag, u8 kind, void* owner, cModel* model)
{
    EspDelete(flag, kind, owner, model);
}

void EffectEspgenDelete(u16 flag, u8 kind, void* owner)
{
    EspgenDelete(flag, kind, owner);
}

void EffectEfmDelete(u16 flag, u8 kind, void* owner)
{
    EfmDelete(flag, kind, owner);
}

void EffectDeleteAll()
{
    STA_OFF(STATUS_FLAG_3A);
    EspArrayClear();
    EspgenArrayClear();
    EfmArrayClear();
}

void EffectEventDelete()
{
    EspDeleteEvent();
    EspgenDeleteEvent();
    EfmDeleteEvent();
}

/* Removes all sprites that fit what is given; 0 = any. */
void EspDelete(u16 flag, u8 kind, void* owner, cModel* model)
{
    cEspSystem* sys = g_pEspSys;

    for (u32 i = 0; i < sys->esp_num; i++) {
        cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
        if ((esp->be_flag & 1) == 0) {
            continue;
        }
        if (flag && (esp->core.field_0x00 & ~0x700) != flag) {
            continue;
        }
        if (kind && esp->core.field_0x02 != kind) {
            continue;
        }
        if (owner && esp->core.owner != owner) {
            continue;
        }
        if (model && (esp->model != model || esp->model_no != model->field_0x114)) {
            continue;
        }
        PushEsp(esp);
    }
}

static void EspDeleteEvent()
{
    cEspSystem* sys = g_pEspSys;

    for (u32 i = 0; i < sys->esp_num; i++) {
        cEsp* esp = (cEsp*)(sys->esp_array + i * ESP_SIZE);
        if ((esp->be_flag & 1) == 0) {
            continue;
        }
        if (!(esp->core.field_0x00 & 1) && !(esp->core.field_0x00 & 0x800)) {
            PushEsp(esp);
        }
    }
}

void EspSetWaterBomb(tagVec& pos)
{
    if (IS_LAKE_ROOM(pG->room_no)) {
        EstSet(NULL, 0xFFFFFFFF, &pos, NULL, EST_ROOM, 0x2F, 0, 0, NULL, NULL);
    } else {
        EstSet(NULL, 0xFFFFFFFF, &pos, NULL, EST_COMMON, 0x15, 0, 0, NULL, NULL);
    }
}

void EspSetWaterHitmark(tagVec& pos)
{
    if (pG->field_0x7ee2 == 0x2E || (pG->stage == 3 && pG->room == 0x11) || (pG->stage == 2 && pG->room == 0x24)) {
        return;
    }
    if (IS_LAKE_ROOM(pG->room_no)) {
        EstSet(NULL, 0xFFFFFFFF, &pos, NULL, EST_ROOM, 0x20, 0, 0, NULL, NULL);
    } else {
        EstSet(NULL, 0xFFFFFFFF, &pos, NULL, EST_COMMON, 0x14, 0, 0, NULL, NULL);
    }
}

/* Is there a puddle at this place of the floor? */
int EspChkInPuddle(tagVec& pos, tagVec& normal)
{
    if (normal.y > 0.9f) {
        FLR_AT* at = FlrAtCheck(0, &pos, 1);
        if (at && at->field_0x44[1] == 1) {
            return 1;
        }
    }
    return 0;
}

/* The effect and the sound of a shot that hits a thing of the kind "type". */
void EspSetEatEffect(tagVec& pos, tagVec& normal, EAT_EFFECT_TYPE type, u8 wep)
{
    AtEffInfo* info = EatMgr.getEffInfo(type);
    tagVec ang;

    if (info && info->field_0x00 & 1) {
        ang.x = Vu0Atan2f(SQRTF(normal.x * normal.x + normal.z * normal.z), normal.y);
        ang.y = Vu0Atan2f(normal.x, normal.z);
        ang.z = 0.0f;
    } else {
        ang.x = -Vu0Atan2f(normal.y, SQRTF(normal.x * normal.x + normal.z * normal.z));
        ang.y = Vu0Atan2f(normal.x, normal.z);
        ang.z = 0.0f;
    }

    u32 file = EST_NONE;
    u32 no = 0;
    switch (type) {
    case 0:
        if (EspChkInPuddle(pos, normal) == 1) {
            EstSet(NULL, 0xFFFFFFFF, &pos, NULL, EST_COMMON, 0x11, 0, 0, NULL, NULL);
            SndCall(2, 12, &pos, 0, 0, NULL);
        } else {
            EstSet(NULL, 0xFFFFFFFF, &pos, &ang, EST_COMMON, 0x1F, 0, 0, NULL, NULL);
        }
        break;
    case 1:
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, EST_COMMON, 0x1F, 0, 0, NULL, NULL);
        EstSet(NULL, 0xFFFFFFFF, &pos, &ang, EST_COMMON, 0x20, 0, 0, NULL, NULL);
        break;
    case 2:
        if (info) {
            info->getWepEff(wep, file, no);
            if (file != EST_NONE && no != 1) {
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, file, no, 0, 0, NULL, NULL);
            }
            SndCall(2, 11, &pos, 0, 0, NULL);
        }
        break;
    case 3:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (info) {
            info->getWepEff(wep, file, no);
            if (file != EST_NONE && no != 1) {
                EstSet(NULL, 0xFFFFFFFF, &pos, &ang, file, no, 0, 0, NULL, NULL);
            }
        }
        if (info && info->field_0x00 & 1) {
            SndCall(2, 11, &pos, 0, 0, NULL);
        }
        break;
    }
}

/* The effects of a cut of an event have its number, written in hexadecimal digits. */
void EventCutEstSet(u32 file, u32 cut)
{
    u8 no = (cut / 10 << 4) + cut % 10;

    if (EspGetEstAddr(file, no, 1)) {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, file, no, 0x1001, 0, NULL, NULL);
    }
}

void EventCutEffDelete()
{
    EffectEspDelete(0x3001, 0, NULL, NULL);
    EffectEspgenDelete(0x3001, 0, NULL);
    EffectEfmDelete(0x3001, 0, NULL);
}

void EventAllEffDelete()
{
    EventCutEffDelete();
    EffectEspDelete(0x2001, 0, NULL, NULL);
    EffectEspgenDelete(0x2001, 0, NULL);
    EffectEfmDelete(0x2001, 0, NULL);
}

int ChkWaterEffectEnable(const tagVec& pos)
{
    if (STA_CK(STATUS_FLAG_35)) {
        if (!EffAreaCheckInRoom(pos)) {
            return 1;
        }
    }
    return 0;
}

void EstSetEm10WaterFall(cModel* model)
{
    if (EspGetEstAddr(EST_ROOM, 0x32, 1)) {
        EstSet(model, 0xFFFFFFFF, NULL, NULL, EST_ROOM, 0x32, 0, 0, model, NULL);
    } else {
        EstSet(model, 0xFFFFFFFF, NULL, NULL, 0x10, 0x8D, 0, 0, model, NULL);
    }
}
