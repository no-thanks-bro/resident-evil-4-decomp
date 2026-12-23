#include "event.h"
#include "noname.h"
#include "new.h"
#include "text_value.h"
#include "fade_white.h"
#include "angle.h"
#include "cam_ctrl.h"
#include "ctrl.h"
#include "data_swap.h"
#include "datactrl.h"
#include "dvd.h"
#include "eff_sys.h"
#include "em_set.h"
#include "est.h"
#include "fade.h"
#include "light.h"
#include "filter01.h"
#include "game.h"
#include "global.h"
#include "foot_shadow.h"
#include "hermite.h"
#include "libc.h"
#include "main_mem.h"
#include "mes.h"
#include "motion.h"
#include "pad.h"
#include "obj18.h"
#include "obj1d.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "shape.h"
#include "ss_term.h"
#include "sscrn.h"
#include "vu0math.h"

/* The text is not in the finished game, what is printed is still worked out. */
#define EVT_LOG(value) ((void)(value))

#define EVD_ID 0x6E657665            /* "even" */

/* Several event files in one. */
struct EVS_HEAD {
    int num;                         /* 0x0 */
    u32 list;                        /* 0x4: offset */
};

struct EVS_DATA {
    u32 evd;                         /* 0x0: offset */
    u32 size;                        /* 0x4 */
};

struct Event::DatFog {
    u32 start[0x101];                /* 0x000: a curve */
    u32 end[0x101];                  /* 0x404 */
};

struct Event::DatFocus {
    u32 curve[2][0x101];             /* 0x000 */
    float param[2];                  /* 0x808 */
};

struct MTX_COPY {
    Mtx m;
} __attribute__((aligned(16)));

EventMgr EvtMgr;

Event::Event(u32 no)
{
    id = no;
}

Event::~Event()
{
    id = 0;
}

int Event::init(const char* evt_name, u32 adr)
{
    evd = (EVD_HEAD*)adr;
    packet = (EVT_PACKET*)(evd->packet + (u32)evd);
    if (!mod.init(0x60)) {
        return 0;
    }
    cModel** list = EspEvModList;
    for (u32 i = 0; i < 0x80; i++) {
        cModel** p = &list[i];
        *p = NULL;
    }
    field_0x0c = 0;
    end_state = 0;
    end_wait = 0;
    field_0x0f = 0;
    old_packet = NULL;
    oya = NULL;
    total_frame = 0;
    frame = 0;
    cut = 0;
    om = NULL;
    esp_mod_num = 0;
    fog = NULL;
    focus = NULL;
    wait = 0;
    next_str = 0;
    next_cut = 0;
    for (u32 i = 0; i < 2; i++) {
        str_no[i] = 0;
    }
    mes_time = 0;
    for (int i = 0; i < 2; i++) {
        setStrId(i, -1);
        setStrNo(i, -1);
    }
    EvtMgr.GetFunc((u32*)&func, evt_name);
    strcpy(name, evt_name);
    if (!CalMaxTotalFrame(&max_cut, &max_total_frame)) {
        return 0;
    }
    return CalMaxFrame(&max_frame, cut) != 0;
}

int Event::Run()
{
    MesClear();
    if (SYS_CK(SYSTEM_FLAG_15) && (cut != 0 || frame != 0) && STA_CK(STATUS_FLAG_05)) {
        SYS_OFF(SYSTEM_FLAG_15);
    }
    while (IsExePacket()) {
        ChkCutZero();
        if (!ExePacket()) {
            return 0;
        }
        CalNextPacket();
    }
    if (FlgCkStatus(EVT_STATUS_21) && total_frame == max_total_frame - 30) {
        FadeOut(2, 28);
        wait = 15;
        DPF_OFF(DISP_FLAG_14);
        cMes.DeleteAll();
    }
    if (FlgCkStatus(EVT_STATUS_22) && !FlgCkStatus(EVT_STATUS_23)
        && (total_frame == max_total_frame - 30 || total_frame == max_total_frame)) {
        SetDiedemoExec();
        wait = 15;
        DPF_OFF(DISP_FLAG_14);
        cMes.DeleteAll();
    }
    FogMove(this, fog);
    FocusMove(this, focus);
    ExeFunc((EvtFuncType)EVT_FUNC_MOVE, 0);
    ControlTransFlag();
    ExecActBtn();
    CalNextFrame();
    return 1;
}

void Event::EspSetModelPtr(cModel* model)
{
    cModel** list = EspEvModList;

    if (esp_mod_num < 0x80) {
        list[esp_mod_num] = model;
    }
    esp_mod_num++;
}

/* The rest of the event at once, behind a black picture. */
int Event::RunEvtCancel(u32 keep_movie)
{
    if (FlgCkStatus(EVT_STATUS_03) && cancel_cut <= cut) {
        return 1;
    }
    FlgOnStatus(EVT_STATUS_05);
    STA_ON(STATUS_FLAG_67);
    cMes.DeleteAll();
    FadeOut(1, 1);
    TaskSleep(2);
    FlgOnStatus(EVT_STATUS_04);
    while (!FlgCkStatus(EVT_STATUS_08) && (!FlgCkStatus(EVT_STATUS_03) || cancel_cut > cut)) {
        if (!Run()) {
            return 0;
        }
        int now = cut;
        if (now < max_cut - 1) {
            continue;
        }
        if (!SPF_CK(STOP_FLAG_03) && (pPL->be_flag & BE_MOVE) && (!STA_CK(STATUS_FLAG_23) || (pPL->be_flag & BE_NO_SUSPEND))) {
            pPL->move();
        }
        if (om) {
            om->move();
        }
    }
    FlgOffStatus(EVT_STATUS_04);
    cMes.DeleteAll();
    mes_time = 0;
    DPF_OFF(DISP_FLAG_14);
    EvtMgr.EvtSndStrStop(name, 1, EventMgr::EvtTsfFlag_1);
    if (!keep_movie) {
        Sofdec.PlayCancel();
    }
    ExeFunc((EvtFuncType)EVT_FUNC_CANCEL, 0);
    if (FlgCkStatus(EVT_STATUS_03)) {
        FadeKill(FADE_NO_2);
        FadeIn(1, 10);
    }
    return 1;
}

void Event::CancelSet()
{
    FlgOnStatus(EVT_STATUS_17);
    status[0] &= ~0x4000000;
    status[0] &= ~0x10000000;
    status[0] &= ~0x2000000;
}

void Event::CancelNoSet()
{
    FlgOnStatus(EVT_STATUS_06);
}

inline void SetModelMove(cModel* model, bool on)
{
    if (!on) {
        model->setMove(false);
    } else {
        model->setMove(true);
    }
}

inline void SetModelTrans(cModel* model, bool on)
{
    if (!on) {
        model->setTrans(false);
    } else {
        model->setTrans(true);
    }
}

/* Shows the models that have a motion in this cut and hides the others. */
void Event::ControlTransFlag()
{
    cModel* model;
    cModel* parent;
    u8 kind;
    int num = mod.GetNumDat();

    if (wait) {
        return;
    }
    for (int i = 0; i < num; i++) {
        if (!mod.GetDatWkNo((u32*)&model, &kind, i)) {
            continue;
        }
        if (pG->sub_costume == 1) {
            if (mod.ChkDatWkNoName(i, "evmd100") == 1) {
                model->setMove(false);
                model->setTrans(false);
                continue;
            }
            if (mod.ChkDatWkNoName(i, "evm8200") == 1) {
                model->setMove(false);
                model->setTrans(false);
                continue;
            }
            if (mod.ChkDatWkNoName(i, "evm7100") == 1) {
                model->setMove(false);
                model->setTrans(false);
                continue;
            }
        }
        switch (kind) {
        case 0:
        case 1:
        case 2:
            if (model == NULL) {
                break;
            }
            int state = MotionGetState(model);
            if (Obj18CmfGet((cObj*)model) & 0x4000000) {
                break;
            }
            if (model->model_type == 2) {
                return;
            }
            if (Flg_ck(status, EVT_STATUS_11) || Flg_ck(status, EVT_STATUS_09)) {
                if (cut >= max_cut || (cut == max_cut - 1 && frame >= 2)) {
                    break;
                }
            }
            if (state == -1 || (state & MOTION_STATE_END)) {
                model->setMove(false);
                model->setTrans(false);
            } else {
                model->setMove(true);
                model->setTrans(true);
            }
            if (model->model_type == 1 && model->id == 0x18) {
                OBJ18_WORK* wk = &((cObj18*)model)->wk;
                if (wk->type == OBJ18_TYPE_ADA && wk->chain && !Flg_ck(((cObj18*)model)->wk.flag2, 5)) {
                    SetModelMove(wk->chain, model->isMove());
                    SetModelTrans(wk->chain, model->isTrans());
                }
                if (obj18GetOya(&parent, (cObj*)model) == 1) {
                    SetModelMove(model, parent->isMove());
                    SetModelTrans(model, parent->isTrans());
                }
            }
            break;
        }
    }
}

/* Is it time for the next packet? */
int Event::IsExePacket()
{
    if (!Flg_ck(status, EVT_STATUS_08)) {
        if ((packet->cut == cut && packet->frame <= frame) || packet->cut < cut) {
            return 1;
        }
    }
    return 0;
}

static int (*ExePacketTbl[])(Event*) = {
    Event::ExePacket_BeginEvt, Event::ExePacket_SetPl, Event::ExePacket_SetEm, Event::ExePacket_SetOm,
    Event::ExePacket_SetParts, Event::ExePacket_SetList, Event::ExePacket_Cam, Event::ExePacket_CamPos,
    Event::ExePacket_CamDammy, Event::ExePacket_Pos, Event::ExePacket_PosPl, Event::ExePacket_Mot,
    Event::ExePacket_Shp, Event::ExePacket_Esp, Event::ExePacket_Lit, Event::ExePacket_Str,
    Event::ExePacket_Se, Event::ExePacket_Mes, Event::ExePacket_Func, Event::ExePacket_ParentOn,
    Event::ExePacket_ParentOff, Event::ExePacket_EndPl, Event::ExePacket_EndEm, Event::ExePacket_EndOm,
    Event::ExePacket_EndParts, Event::ExePacket_EndList, Event::ExePacket_EndEvt, Event::ExePacket_EndPac,
    Event::ExePacket_SetEff, Event::ExePacket_Fade, Event::ExePacket_Fog, Event::ExePacket_Focus,
    Event::ExePacket_SetMdt,
};

int Event::ExePacket()
{
    int kind = packet->kind;

    if (kind >= EVT_PACKET_MAX) {
        return 0;
    }
    return ExePacketTbl[kind](this) != 0;
}

int Event::ExePacket_BeginEvt(Event* event)
{
    return 1;
}

int Event::ExePacket_SetPl(Event* event)
{
    EVT_PACKET* p = event->packet;

    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    if (event->SetMod(p->name[0], (u32)pPL, 0, 0, 2, NULL)) {
        event->EspSetModelPtr(pPL);
    }
    return 1;
}

int Event::ExePacket_SetEm(Event* event)
{
    return 1;
}

int Event::ExePacket_SetOm(Event* const event)
{
    u32 bin;
    u32 tpl;
    EVT_PACKET* p = event->packet;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };

    if (!EvtMgr.GetBin(&bin, p->om.bin, 0)) {
        return 1;
    }
    if (!EvtMgr.GetBin(&tpl, p->om.tpl, 0)) {
        return 1;
    }
    struct {
        char name[0x10];
        int len;
        int type;
    } tbl[] = {
        { "pl00", 4, OBJ18_TYPE_LEON }, { "pl01", 4, OBJ18_TYPE_GIRL }, { "evm90", 5, OBJ18_TYPE_GIRL },
        { "evm72", 5, OBJ18_TYPE_10 }, { "pl02", 4, OBJ18_TYPE_ADA }, { "pl04", 4, OBJ18_TYPE_LUIS },
        { "pl0c", 4, OBJ18_TYPE_ADA }, { "pl03", 4, OBJ18_TYPE_ADA }, { "em10", 4, OBJ18_TYPE_06 },
        { "em11", 4, OBJ18_TYPE_06 }, { "em12", 4, OBJ18_TYPE_06 }, { "em13", 4, OBJ18_TYPE_06 },
        { "em14", 4, OBJ18_TYPE_06 }, { "em15", 4, OBJ18_TYPE_06 }, { "em16", 4, OBJ18_TYPE_06 },
        { "em17", 4, OBJ18_TYPE_06 }, { "em18", 4, OBJ18_TYPE_07 }, { "evm54", 5, OBJ18_TYPE_07 },
        { "em19", 4, OBJ18_TYPE_06 }, { "em1a", 4, OBJ18_TYPE_06 }, { "em1b", 4, OBJ18_TYPE_06 },
        { "em1c", 4, OBJ18_TYPE_06 }, { "em1d", 4, OBJ18_TYPE_06 }, { "em1e", 4, OBJ18_TYPE_06 },
        { "em1h", 4, OBJ18_TYPE_06 }, { "evm50", 5, OBJ18_TYPE_06 }, { "em1g", 4, OBJ18_TYPE_06 },
        { "em1f", 4, OBJ18_TYPE_06 }, { "em2b", 4, OBJ18_TYPE_EM2B }, { "em34", 4, OBJ18_TYPE_EM34 },
        { "evm35", 5, OBJ18_TYPE_12 }, { "em37", 4, OBJ18_TYPE_EM37 }, { "em30", 4, OBJ18_TYPE_EM30 },
        { "em3300a", 7, OBJ18_TYPE_EM33_2 }, { "em3300", 6, OBJ18_TYPE_EM33 }, { "evm51", 5, OBJ18_TYPE_EM33_SHORT },
        { "evm52", 5, OBJ18_TYPE_EM33_2_SHORT }, { "evm53", 5, OBJ18_TYPE_EM33_SHORT }, { "evm82", 5, OBJ18_TYPE_17 },
        { "em39", 4, OBJ18_TYPE_18 }, { "pl", 2, OBJ18_TYPE_05 }, { "em", 2, OBJ18_TYPE_0C },
        { "evm", 3, OBJ18_TYPE_00 }, { "ev", 2, OBJ18_TYPE_0D }, { "obm", 3, OBJ18_TYPE_00 },
        { "et", 2, OBJ18_TYPE_0E }, { "scr", 3, OBJ18_TYPE_0F }, { "wep", 3, OBJ18_TYPE_10 },
        { "eff", 3, OBJ18_TYPE_11 },
    };
    int type = OBJ18_TYPE_00;
    int num = sizeof(tbl) / sizeof(tbl[0]);
    for (int i = 0; i < num; i++) {
        if (strncmp(p->om.name, tbl[i].name, tbl[i].len) == 0) {
            type = tbl[i].type;
            break;
        }
    }
    cObj* obj = SetObj18(bin, tpl, &pos, &ang, (OBJ18_TYPE)type);
    if (obj == NULL) {
        return 1;
    }
    ((cObj18*)obj)->wk.name = p->id_name;
    obj->atari_info.off();
    switch (type) {
    case OBJ18_TYPE_LEON:
    case OBJ18_TYPE_GIRL:
    case OBJ18_TYPE_ADA:
    case OBJ18_TYPE_LUIS:
    case OBJ18_TYPE_07:
    case OBJ18_TYPE_EM34:
    case OBJ18_TYPE_EM37:
    case OBJ18_TYPE_EM30:
    case OBJ18_TYPE_EM2B:
    case OBJ18_TYPE_10:
    case OBJ18_TYPE_12:
    case OBJ18_TYPE_EM33:
    case OBJ18_TYPE_EM33_2:
    case OBJ18_TYPE_EM33_SHORT:
    case OBJ18_TYPE_EM33_2_SHORT:
    case OBJ18_TYPE_18:
        obj->be_flag |= BE_FOOT_SHADOW | 0x4000000;
        obj->be_flag |= 0x1000000;
        break;
    }
    switch (type) {
    case OBJ18_TYPE_LEON:
    case OBJ18_TYPE_GIRL:
    case OBJ18_TYPE_ADA:
    case OBJ18_TYPE_LUIS:
    case OBJ18_TYPE_18:
        obj->be_flag |= BE_FOOT_SHADOW;
        obj->foot_shadow = &pl_fs_tbl;
        break;
    case OBJ18_TYPE_06:
        obj->be_flag |= BE_FOOT_SHADOW;
        obj->foot_shadow = &Em10_fs_tbl;
        break;
    case OBJ18_TYPE_EM33:
    case OBJ18_TYPE_EM33_2:
    case OBJ18_TYPE_EM33_SHORT:
    case OBJ18_TYPE_EM33_2_SHORT:
        obj->be_flag |= BE_FOOT_SHADOW;
        obj->foot_shadow = &Em2c_fs_tbl;
        break;
    }
    obj->be_flag |= BE_NO_CLIP | 0x2000000;
    obj->setNoSuspend(1);
    obj->setTrans(false);
    Obj18CmfSet(obj, p->flag[0]);
    if (strcmp(p->om.name, "pl0000") == 0) {
        event->om = obj;
    }
    if (event->SetMod(p->om.name, (u32)obj, 2, 0, 2, NULL)) {
        event->EspSetModelPtr(obj);
    }
    return 1;
}

int Event::ExePacket_SetParts(Event* event)
{
    EVT_PACKET* p = event->packet;

    switch (pG->sub_costume) {
    case 0:
    default:
        switch (pG->pl_costume) {
        case 1:
        case 2:
            if (strcmp(p->parts.name, "ev000e") == 0 || strcmp(p->parts.name, "ev001e") == 0) {
                return ExePacket_SetPartsSub(event, p->parts.name, "em/pl00/pl000e.bin", "em/pl00/pl000a.tpl", p->parts.oya);
            }
            break;
        }
        break;
    case 1:
        if (strcmp(p->parts.name, "ev000e") == 0) {
            return ExePacket_SetPartsSub(event, p->parts.name, "em/pl00/pl000e.bin", "em/pl00/pl000a.tpl", p->parts.oya);
        }
        if (strcmp(p->parts.name, "ev0104") == 0 || strcmp(p->parts.name, "ev0105") == 0) {
            return ExePacket_SetPartsSub(event, p->parts.name, p->parts.bin, "event/model/ev0100/ev0100.tpl", p->parts.oya);
        }
        break;
    }
    return ExePacket_SetPartsSub(event, p->parts.name, p->parts.bin, p->parts.tpl, p->parts.oya);
}

/* Puts one more model onto a model of the event. */
int Event::ExePacket_SetPartsSub(Event* event, char* name, char* bin_name, char* tpl_name, char* oya_name)
{
    u32 bin;
    u32 tpl;
    cModel* model;

    if (!EvtMgr.GetBin(&bin, bin_name, 0)) {
        return 1;
    }
    if (!EvtMgr.GetBin(&tpl, tpl_name, 0)) {
        return 1;
    }
    if (!event->GetMod((u32*)&model, oya_name, NULL, NULL)) {
        return 1;
    }
    if (strcmp(name, "ev0002") == 0 || strcmp(name, "ev0102") == 0 || strcmp(name, "ev0202") == 0
        || strcmp(name, "ev3002") == 0 || strcmp(name, "ev0402") == 0) {
        model->setPartsOffset((cModelData*)bin);
    }
    cModelInfo* info = ModInfoMgr.create(bin, tpl);
    if (info == NULL) {
        return 1;
    }
    model->addModel(info);
    if (!event->SetMod(name, (u32)info, 3, 0, 2, NULL)) {
        return 1;
    }
    return 1;
}

int Event::ExePacket_SetList(Event* event)
{
    return 1;
}

int Event::ExePacket_SetEff(Event* event)
{
    u32 adr;
    EVT_PACKET* p = event->packet;

    if (event->no != -1 && event->no < 2) {
        if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
            if (EspDataLoad(adr, event->no + 0xC8, ESP_DATALOAD_FLG_0)) {
                event->FlgOnStatus(EVT_STATUS_13);
            }
        }
    }
    return 1;
}

int Event::ExePacket_SetMdt(Event* event)
{
    u32 adr;
    EVT_PACKET* p = event->packet;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        MesData.adr[1] = adr;
        MesData.single[1] = 0;
        event->FlgOnStatus(EVT_STATUS_18);
    }
    return 1;
}

int Event::ExePacket_Cam(Event* event)
{
    u32 adr;
    EVT_PACKET* p = event->packet;
    int start = 0;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        if (event->FlgCkStatus(EVT_STATUS_04)) {
            start = event->max_frame - 1;
        }
        CamCtrl.MotionSet(adr, start, 0);
        pPL->be_flag |= BE_CLOTH_RESET;
        event->fog = NULL;
        event->focus = NULL;
        event->MotClear();
        if (!event->FlgCkStatus(EVT_STATUS_04)) {
            EventCutEffDelete();
            EventCutEstSet(event->no + 0xC8, event->cut);
        }
    }
    return 1;
}

int Event::ExePacket_CamPos(Event* event)
{
    return 1;
}

int Event::ExePacket_CamDammy(Event* event)
{
    return 1;
}

int Event::ExePacket_Pos(Event* event)
{
    Vec pos;
    Vec ang;
    cModel* model;
    cModel* parent;
    EVT_PACKET* p = event->packet;

    if (strcmp(p->pos.name, "cam0000") != 0) {
        if (!event->GetMod((u32*)&model, p->pos.name, NULL, NULL)) {
            return 1;
        }
    }
    pos.x = p->pos.pos[0];
    pos.y = p->pos.pos[1];
    pos.z = p->pos.pos[2];
    ang.x = p->pos.ang[0] * ANGLE_180 / 180.0f;
    ang.y = p->pos.ang[1] * ANGLE_180 / 180.0f;
    ang.z = p->pos.ang[2] * ANGLE_180 / 180.0f;
    if (strcmp(p->pos.oya, "") != 0) {
        if (strcmp(p->pos.oya, "oya0000") == 0) {
            if (event->oya == NULL) {
                return 1;
            }
            parent = event->oya;
        } else if (!event->GetMod((u32*)&parent, p->pos.oya, NULL, NULL)) {
            return 1;
        }
    }
    if (Flg_ck(p->flag, 0)) {
        PSMTXMultVec(parent->mat, &pos, &pos);
        ang.x += parent->ang.x;
        ang.y += parent->ang.y;
        ang.z += parent->ang.z;
    }
    if (Flg_ck(p->flag, 1)) {
        if (model->model_type == 1 && model->id == 0x18) {
            OyaSetObj18((cObj*)model, (cEm*)parent, p->pos.parts_no);
            model->light_info.type = 1;
        }
    }
    if (strcmp(p->pos.name, "cam0000") == 0) {
        RotMatrix(event->cam_mat, ang);
        TransMatrix(event->cam_mat, pos);
        CamCtrl.setMotionBaseMatPtr(&event->cam_mat);
    } else {
        model->setPos(pos);
        model->setAng(ang);
    }
    return 1;
}

int Event::ExePacket_PosPl(Event* event)
{
    return 1;
}

int Event::ExePacket_Mot(Event* event)
{
    cModel* model;
    u32 adr;
    EVT_PACKET* p = event->packet;
    int start = 0;

    if (event->FlgCkStatus(EVT_STATUS_04)) {
        start = event->max_frame - 1;
    }
    if (!event->GetMod((u32*)&model, p->name[0], NULL, NULL)) {
        return 1;
    }
    if (!EvtMgr.GetBin(&adr, p->name[1], 0)) {
        return 1;
    }
    if (*(u16*)adr == 0) {
        return 1;
    }
    MotionClear(model, 1);
    MotionSetCore(model, &model->motion, (void*)adr, NULL, 0, 1, start);
    if (model->model_type == 0 && model->id == 0) {
        model->be_flag |= BE_CLOTH_RESET;
    }
    ClrShape(model);
    if (model->model_type == 1 && model->id == 0x18) {
        OBJ18_WORK* wk = &((cObj18*)model)->wk;
        if (wk->type == OBJ18_TYPE_LEON || wk->type == OBJ18_TYPE_GIRL || wk->type == OBJ18_TYPE_ADA
            || wk->type == OBJ18_TYPE_LUIS || wk->type == OBJ18_TYPE_07 || wk->type == OBJ18_TYPE_EM34
            || wk->type == OBJ18_TYPE_EM37 || wk->type == OBJ18_TYPE_EM30 || wk->type == OBJ18_TYPE_EM33
            || wk->type == OBJ18_TYPE_EM33_2 || wk->type == OBJ18_TYPE_EM33_SHORT
            || wk->type == OBJ18_TYPE_EM33_2_SHORT || wk->type == OBJ18_TYPE_EM2B) {
            model->be_flag |= BE_CLOTH_RESET;
        }
        if (wk->type == OBJ18_TYPE_ADA && wk->chain) {
            wk->chain->be_flag |= BE_CLOTH_RESET;
        }
    }
    return 1;
}

int Event::ExePacket_Shp(Event* event)
{
    u8 kind;
    cModel* model;
    u32 adr;
    EVT_PACKET* p = event->packet;
    int start = 0;

    if (event->FlgCkStatus(EVT_STATUS_04)) {
        start = event->max_frame - 1;
    }
    if (event->GetMod((u32*)&model, p->name[0], &kind, NULL)) {
        cModelInfo* info;
        if (kind == 2) {
            info = model->model_info;
        } else {
            info = (cModelInfo*)model;
        }
        if (EvtMgr.GetBin(&adr, p->name[1], 0)) {
            ShapeSet(info, start, adr, 2);
        }
    }
    return 1;
}

int Event::ExePacket_Esp(Event* event)
{
    Vec pos;
    Vec ang;
    cModel* model;
    EVT_PACKET* p = event->packet;

    if (strcmp(p->esp.name, "") != 0) {
        if (!event->GetMod((u32*)&model, p->esp.name, NULL, NULL)) {
            return 1;
        }
    } else {
        model = NULL;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    if (Flg_ck(p->flag, 0)) {
        if (event->oya == NULL) {
            return 1;
        }
        PSMTXMultVec(event->oya->mat, &pos, &pos);
        ang.x += event->oya->ang.x;
        ang.y += event->oya->ang.y;
        ang.z += event->oya->ang.z;
    }
    if (p->esp.kind == 0) {
        EstSet(model, 0xFFFFFFFF, &pos, &ang, 1, p->esp.no, 1, 0, NULL, NULL);
    }
    if (p->esp.kind == 5) {
        if (event->no == -1 || event->no >= 2) {
            return 1;
        }
        int owner = event->no + 0x37;
        EstSet(model, 0xFFFFFFFF, &pos, &ang, event->no + 0xC8, p->esp.no, 1, owner, NULL, NULL);
    }
    if (p->esp.kind == 6) {
        EstSet(model, 0xFFFFFFFF, &pos, &ang, 0x58, p->esp.no, 1, 0, NULL, NULL);
    }
    return 1;
}

int Event::ExePacket_Lit(Event* event)
{
    u32 adr;
    EVT_PACKET* p = event->packet;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        LightMgr.roomLitSet(adr);
        LightMgr.update(0, -1);
    }
    return 1;
}

int Event::ExePacket_Fog(Event* event)
{
    u32 adr;
    EVT_PACKET* p = event->packet;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        event->fog = (DatFog*)adr;
    }
    return 1;
}

int Event::ExePacket_Focus(Event* event)
{
    u32 adr;
    EVT_PACKET* p = event->packet;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        event->focus = (DatFocus*)adr;
    }
    return 1;
}

int Event::ExePacket_Str(Event* event)
{
    char evt_name[0x20];
    EVT_PACKET* p = event->packet;

    strcpy(evt_name, event->name);
    int ch = p->no[0];
    int str = p->no[1];
    if (event->next_str) {
        str = event->next_str;
        event->next_str = 0;
    }
    if (ch == 0) {
        EvtMgr.EvtSndStrPlay(evt_name, 0, str, EventMgr::EvtTsfFlag_0, 0.0f);
    } else if (!Flg_ck(p->flag, 2)) {
        EvtMgr.EvtSndStrPlay(evt_name, ch, str, EventMgr::EvtTsfFlag_1, 0.0f);
    } else {
        EvtMgr.EvtSndStrPlay(evt_name, ch, str, EventMgr::EvtTsfFlag_0, 0.0f);
    }
    return 1;
}

int Event::ExePacket_Se(Event* event)
{
    EVT_PACKET* p = event->packet;

    SndCall(p->no[0], p->no[1], &pPL->pos, 0, 0, NULL);
    return 1;
}

int Event::ExePacket_Fade(Event* event)
{
    EVT_PACKET* p = event->packet;

    if (p->fade.mode == 0) {
        FadeIn(2, p->fade.time);
    } else {
        FadeOut(2, p->fade.time);
    }
    return 1;
}

int Event::ExePacket_Mes(Event* event)
{
    EVT_PACKET* p = event->packet;
    Message* mes = cMes.getMes(0);

    event->MesSet(p->no[0], p->no[1], 100, 336 - mes->getLineSpace() - mes->getHeight() - 1);
    return 1;
}

int Event::ExePacket_Func(Event* event)
{
    EVT_PACKET* p = event->packet;

    if (event->func) {
        event->func[p->no[0]](event, p->no[1]);
    }
    return 1;
}

int Event::ExePacket_ParentOn(Event* event)
{
    return 1;
}

int Event::ExePacket_ParentOff(Event* event)
{
    return 1;
}

int Event::ExePacket_EndPl(Event* event)
{
    return 1;
}

int Event::ExePacket_EndEm(Event* event)
{
    return 1;
}

int Event::ExePacket_EndOm(Event* event)
{
    return 1;
}

int Event::ExePacket_EndParts(Event* event)
{
    return 1;
}

int Event::ExePacket_EndList(Event* event)
{
    return 1;
}

int Event::ExePacket_EndEvt(Event* event)
{
    return 1;
}

int Event::ExePacket_EndPac(Event* event)
{
    return 1;
}

void Event::ExeBeginEvt(Event* event, u32)
{
    if (event->FlgCkStatus(EVT_STATUS_24)) {
        SceEventStart(true);
    } else {
        SceEventStart(false);
    }
    STA_ON(STATUS_FLAG_4C);
    STA_ON(STATUS_FLAG_4F);
    STA_OFF(STATUS_FLAG_67);
    CamCtrl.clearAttachCamera();
    ExeFunc((EvtFuncType)EVT_FUNC_BEGIN, 0);
    if (pG->pl_type == 0) {
        EvtMgr.SetBin("em/pl00/pl000a.bin", DataAdr(pG->pl_data, 4), 0, 2);
        EvtMgr.SetBin("em/pl00/pl000a.tpl", DataAdr(pG->pl_data, 5), 0, 2);
        EvtMgr.SetBin("em/pl00/pl000d.bin", DataAdr(pG->pl_data, 9), 0, 2);
        EvtMgr.SetBin("em/pl00/pl000b.tpl", DataAdr(pG->pl_data, 7), 0, 2);
        EvtMgr.SetBin("em/pl00/pl000e.bin", DataAdr(pG->pl_data, 10), 0, 2);
        EvtMgr.SetBin("em/pl00/pl000l.bin", DataAdr(pG->pl_data, 16), 0, 2);
        EvtMgr.SetBin("etc/core/dummy.bin", DataAdr(pG->core_data, 8), 0, 2);
        EvtMgr.SetBin("etc/core/dummy.tpl", DataAdr(pG->core_data, 9), 0, 2);
    }
    cMes.DeleteAll();
    SYS_ON(SYSTEM_FLAG_15);
    if (event->evd->field_0x34 >= 0) {
        SndEventInit();
    }
}

void Event::ExeEndEvt(Event* event, u32 flag)
{
    while (STA_CK(STATUS_FLAG_05)) {
        TaskSleep(1);
    }
    if (!event->FlgCkStatus(EVT_STATUS_20)) {
        Vec pos = pPL->pos;
        Vec ang = pPL->ang;
        if (event->om) {
            EvtMgr.GetZeroPartsWorldPos(event->om, &pos, &ang);
            event->om = NULL;
        }
        pPL->zeroPartsPosInit(pos, ang);
    }
    if (!event->FlgCkStatus(EVT_STATUS_25)) {
        SubCharCtrl(SCC_MODE_WARP, 0);
    }
    int num = event->mod.GetNumDat();
    for (int i = 0; i < num; i++) {
        u8 kind;
        cModel* model;
        if (!event->mod.GetDatWkNo((u32*)&model, &kind, i)) {
            continue;
        }
        switch (kind) {
        case 0:
        {
            cPlayer* pl = pPL;
            if (flag & 0x10000000) {
                pl->endEvent0(1);
            } else {
                pl->endEvent0(0);
            }
            break;
        }
        case 2:
            OyaSetObj18((cObj*)model, NULL, 0);
            DelObj18((cObj*)model);
        case 3:
            ObjMgr.destroy((cObj*)model);
            break;
        case 5:
            MotionClear(model, 0);
            break;
        case 1:
        case 4:
            break;
        }
        event->mod.DelDatWkNo(i);
    }
    if (event->no != -1 && event->no < 2 && event->FlgCkStatus(EVT_STATUS_13)) {
        EspDataRelease(event->no + 0xC8, 1, 1);
    }
    EventAllEffDelete();
    if (!LightMgr.roomLitCheck()) {
        LightMgr.roomLitSet(0);
        LightMgr.update(0, -1);
    }
    if (CamCtrl.IsMotionSet() == true) {
        CamCtrl.setMotionBaseMatPtr(NULL);
        CamCtrl.Comeback(0);
    }
    DPF_OFF(DISP_FLAG_14);
    if (!STA_CK(STATUS_FLAG_71)) {
        cMes.roomInit();
        cMes.loadStageFont();
    }
    cMes.DeleteAll();
    ExeFunc((EvtFuncType)EVT_FUNC_END, 0);
    if (!event->FlgCkStatus(EVT_STATUS_20)) {
        PlMotionReset();
    }
    pPL->move();
    SYS_ON(SYSTEM_FLAG_19);
    SubScreenWait(15);
    if (event->evd->field_0x34 >= 0) {
        SndEventEnd();
    }
    STA_OFF(STATUS_FLAG_4C);
    STA_OFF(STATUS_FLAG_4F);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

/* Calls the function of the event, "evt_<name>_func". */
int Event::ExeFunc(EvtFuncType type, u32 arg)
{
    char func_name[0x30];
    char name1[0x10];
    char name2[0x10];
    u32 adr;

    if (FlgCkStatus(EVT_STATUS_14)) {
        return 1;
    }
    if (type == EVT_FUNC_MOVE && FlgCkStatus(EVT_STATUS_04)) {
        return 1;
    }
    func_no = type;
    strcpy(name1, evd->name[0]);
    strcpy(name2, evd->name[1]);
    /* FAKE: the loop, without it the addresses of name1 and name2 are kept in registers */
    do {
        strcpy(func_name, "evt_");
    } while (0);
    strcat(func_name, name1);
    strcat(func_name, name2);
    strcat(func_name, "_func");
    if (!EvtMgr.GetFunc(&adr, func_name)) {
        return 0;
    }
    if (adr) {
        ((void (*)(Event*, u32))adr)(this, arg);
    }
    return 1;
}

void Event::CalNextPacket()
{
    old_packet = packet;
    packet = (EVT_PACKET*)((u8*)packet + packet->size);
    if ((u32)packet >= (u32)evd + evd->packet + evd->packet_size) {
        FlgOnStatus(EVT_STATUS_08);
    }
}

void Event::CalNextFrame()
{
    if (next_cut) {
        frame = max_frame;
        cut = next_cut - 1;
        next_cut = 0;
    }
    frame++;
    total_frame++;
    if (frame >= max_frame) {
        frame = 0;
        cut++;
        CalMaxFrame(&max_frame, cut);
    }
}

void Event::ChkCutZero()
{
    if (old_packet && old_packet->cut < 0 && packet->cut == 0) {
        ExeFunc((EvtFuncType)EVT_FUNC_MOVE, 0);
    }
}

int Event::CalMaxCut(int* cut_num)
{
    if (cut_num == NULL) {
        return 0;
    }
    *cut_num = 0;
    int cuts = 0;
    EVT_PACKET* p = (EVT_PACKET*)(evd->packet + (u32)evd);
    while (p->kind != EVT_PACKET_END) {
        if (p->kind >= EVT_PACKET_MAX) {
            return 0;
        }
        if (p->kind == EVT_PACKET_CAM) {
            cuts++;
        }
        if (p->kind == EVT_PACKET_CAM_DAMMY) {
            cuts++;
        }
        p = (EVT_PACKET*)((u8*)p + p->size);
    }
    *cut_num = cuts;
    return 1;
}

int Event::CalMaxFrame(int* frame_num, int cut_no)
{
    u32 adr;

    if (frame_num == NULL) {
        return 0;
    }
    *frame_num = 0;
    int cuts = 0;
    EVT_PACKET* p = (EVT_PACKET*)(evd->packet + (u32)evd);
    while (p->kind != EVT_PACKET_END) {
        if (p->kind >= EVT_PACKET_MAX) {
            return 0;
        }
        if (p->kind == EVT_PACKET_CAM) {
            if (cut_no == cuts) {
                if (!EvtMgr.GetBin(&adr, p->name[0], 0)) {
                    return 0;
                }
                *frame_num = *(u16*)adr + 1;
                return 1;
            }
            cuts++;
        }
        if (p->kind == EVT_PACKET_CAM_DAMMY) {
            if (cut_no == cuts) {
                *frame_num = p->no[0];
                return 1;
            }
            cuts++;
        }
        p = (EVT_PACKET*)((u8*)p + p->size);
    }
    *frame_num = 0;
    return 1;
}

int Event::CalMaxTotalFrame(int* cut_num, int* total)
{
    int cuts;

    if (cut_num == NULL || total == NULL) {
        return 0;
    }
    *cut_num = 0;
    *total = 0;
    if (!CalMaxCut(&cuts)) {
        return 0;
    }
    int frames = 0;
    int sum = 0;
    for (int i = 0; i < cuts; i++) {
        if (!CalMaxFrame(&frames, i)) {
            return 0;
        }
        sum += frames;
    }
    *cut_num = cuts;
    *total = sum;
    return 1;
}

void Event::SetDiedemoExec()
{
    FlgOnStatus(EVT_STATUS_23);
    if (status[0] & 0x4000000) {
        FadeKill(FADE_NO_2);
        FadeIn(1, 10);
    }
    if (status[0] & 8) {
        DiedemoExec(0, 2);
    } else {
        DiedemoExec(0, 1);
    }
}

void Event::BeginActBtn(ACTION_TYPE type)
{
    memset(&act_btn, 0, sizeof(act_btn));
    act_btn.on = 1;
    act_btn.type = type;
}

void Event::EndActBtn()
{
    act_btn.on = 0;
}

int Event::GetActBtnCount()
{
    return act_btn.count;
}

void Event::ExecActBtn()
{
    if (act_btn.on == 1) {
        ActBtnInit();
        ActBtn.set(act_btn.type, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_A_2, ACTION_FUNC_TYPE_CALL, NULL);
        SPF_OFF(STOP_FLAG_17);
        if (Key.trg & 0x10000000000) {
            act_btn.count++;
        }
    }
}

void Event::MesSet(int mes, int time, int x, int y)
{
    if (!isEnglishUK() && !isEnglishUS()) {
        DPF_OFF(DISP_FLAG_14);
        if (mes == -1) {
            cMes.WaitEnd(0);
        } else {
            cMes.DeleteAll();
            if (FlgCkStatus(EVT_STATUS_18)) {
                SceMesSet(mes, 0xF2, 1, x, y);
            } else {
                SceMesSet(mes, 0xF0, 1, x, y);
            }
        }
    }
    mes_no = mes;
    mes_time = time;
}

void Event::MesClear()
{
    if (mes_time > 0) {
        mes_time--;
        if (mes_time <= 0) {
            mes_time = 0;
            Flg_on(&pG->disp_flag[0], 20);
        }
    }
}

void Event::FogMove(Event* event, DatFog* data)
{
    float value[2];

    int time = event->frame;
    if (data) {
        if (Hermite_1CurveCalc((HERMITE_1_PTR*)data->start, time, &value[0])) {
            LightMgr.setFogStart(value[0]);
        }
        if (Hermite_1CurveCalc((HERMITE_1_PTR*)data->end, time, &value[1])) {
            LightMgr.setFogEnd(value[1]);
        }
        LightMgr.setFog();
    }
}

void Event::FocusMove(Event* event, DatFocus* data)
{
    float value[2];

    int time = event->frame;
    if (data) {
        if (Hermite_1CurveCalc((HERMITE_1_PTR*)data->curve[0], time, &value[0])) {
            Filter01SetParam_CamZ(0, data->param[0], value[0], 1);
        }
        if (Hermite_1CurveCalc((HERMITE_1_PTR*)data->curve[1], time, &value[1])) {
            Filter01SetParam_CamZ(1, data->param[1], value[1], 1);
        }
    }
}

void Event::MotClear()
{
    u8 kind;
    cModel* model;
    int num = mod.GetNumDat();

    for (int i = 0; i < num; i++) {
        if (!mod.GetDatWkNo((u32*)&model, &kind, i)) {
            continue;
        }
        switch (kind) {
        case 0:
        case 1:
        case 2:
        case 5:
            if (Obj18CmfGet((cObj*)model) & 0x4000000) {
                break;
            }
            if (model->model_type == 2) {
                return;
            }
            MotionClear(model, 1);
            break;
        }
    }
}

void Event::ActBtnInit()
{
    Flg_off(&pG->stop_flag[0], 23);
    Flg_off(&pG->disp_flag[0], 20);
    if (!(status[0] & 0x20)) {
        FlgOnStatus(EVT_STATUS_26);
        MessageControl* mes = &cMes;
        for (int i = 0; i < 16; i++) {
            mes->Delete(i);
        }
    }
}

int Event::SetMod(const char* name, u32 model, u8 kind, u32 mem, u8 flag, int* no)
{
    int wk_no;

    if (no) {
        *no = 0;
    }
    if (!mod.SetDat(name, model, kind, mem, flag, &wk_no)) {
        return 0;
    }
    if (no) {
        *no = wk_no;
    }
    return 1;
}

int Event::GetMod(u32* model, const char* name, u8* kind, int* no)
{
    u32 dat;
    u8 dat_kind;
    int wk_no;

    if (model == NULL) {
        return 0;
    }
    *model = 0;
    if (kind) {
        *kind = 0;
    }
    if (no) {
        *no = 0;
    }
    if (!mod.GetDat(&dat, &dat_kind, name, &wk_no)) {
        return 0;
    }
    if (kind) {
        *kind = dat_kind;
    }
    if (no) {
        *no = wk_no;
    }
    *model = dat;
    return 1;
}

EventMgr::EventMgr() : cManager<Event>(sizeof(Event), MANAGER_MARK_200)
{
}

EventMgr::~EventMgr()
{
}

/* Puts a new event into its slot; it keeps the number of the slot. */
int EventMgr::construct(Event* event, u32 id)
{
    event = new (event) Event(id);
    if (event) {
        int i;
        for (i = 0; i < num; i++) {
            if (fastAt(i) == event) {
                event->no = i;
                return 1;
            }
        }
        /* FAKE: -1 goes through the counter and the return stands twice; `event->no = -1` takes another register */
        i = -1;
        event->no = i;
        return 1;
    }
    return 1;
}

int EventMgr::init()
{
    return 1;
}

int EventMgr::myRoomInit()
{
    if (!evd.init(0x20) || !bin.init(0x140) || !func.init(0x10) || !read.init(8)) {
        return 0;
    }
    memset(name, 0, 4);
    for (int i = 0; i < 0x20; i++) {
        field_0x8c[i] = 0;
    }
    ClearEmWindowFcv();
    return 1;
}

int EventMgr::DelAll()
{
    for (u32 i = 0; i < num; i++) {
        Event* event = fastAt(i);
        if (event->isAlive()) {
            DelEvt(event, false);
        }
    }
    return 1;
}

int EventMgr::Run()
{
    dieCheck();
    for (u32 i = 0; i < num; i++) {
        Event* event = fastAt(i);
        if (!event->isAlive() || event->FlgCkStatus(Event::EVT_STATUS_12) || event->FlgCkStatus(Event::EVT_STATUS_10)) {
            continue;
        }
        if (event->FlgCkStatus(Event::EVT_STATUS_07)) {
            event->FlgOffStatus(Event::EVT_STATUS_07);
            event->ExeBeginEvt(event, 0);
        }
        if (!event->FlgCkStatus(Event::EVT_STATUS_08)) {
            if (!event->Run()) {
                DelEvt(event, false);
                continue;
            }
            if (!event->FlgCkStatus(Event::EVT_STATUS_06) && !event->FlgCkStatus(Event::EVT_STATUS_05)
                && !event->FlgCkStatus(Event::EVT_STATUS_08) && !event->FlgCkStatus(Event::EVT_STATUS_23)) {
                if ((Key.trg & 0x20000000) || event->FlgCkStatus(Event::EVT_STATUS_17)
                    || ((pG->status_flag[2] & 0x200) && (Key.trg & 0x40000000))) {
                    event->RunEvtCancel(0);
                }
            }
            if (!event->FlgCkStatus(Event::EVT_STATUS_08)) {
                continue;
            }
        }
        if (event->wait) {
            event->wait--;
        } else if (event->FlgCkStatus(Event::EVT_STATUS_11)) {
            event->FlgOnStatus(Event::EVT_STATUS_12);
        } else if (event->FlgCkStatus(Event::EVT_STATUS_09)) {
            event->FlgOnStatus(Event::EVT_STATUS_10);
        } else {
            DelEvt(event, true);
        }
    }
    return 1;
}

int EventMgr::IsAliveEvt(const char* name, Event** out, AliveEvtType type)
{
    char evt_name[0x20];

    for (u32 i = 0; i < num; i++) {
        Event* event = fastAt(i);
        if (event->isAlive()) {
            if (type == ALIVE_EVT_ALL || !(event->status[0] & 0x80000)) {
                strcpy(evt_name, event->name);
                if (strcmp(evt_name, name) == 0) {
                    if (out) {
                        *out = event;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

int EventMgr::EvtReadMram(const char* name, u8 em_no, u32* out, EvtReadBlockType block, u32 size)
{
    return EvtReadSub(name, EvtReadLoadType_0, em_no, out, block, size);
}

/* Is the event one of these, and which?
   GUESS: the game removed this function; known is only the list of the names. */
int EvtNameCheck(const char* name, int* no)
{
    char list[37][32] = {
        "r105s10", "r117s00", "r117s10", "r11cs00", "r11cs10", "r11fs00", "r200s00", "r201s00",
        "r203s00", "r204s00", "r206s10", "r206s20", "r20bs00", "r212s00", "r213s00", "r214s00",
        "r215s00", "r215s01", "r22as00", "r300s00", "r304s00", "r30as00", "r30bs00", "r30cs00",
        "r310s00", "r316s00", "r317s05", "r325s00", "r329s00", "r330s00", "r331s00", "r331s10",
        "r332s00", "r332s10", "r332s20", "r333s00", "r333s10",
    };

    for (int i = 0; i < 37; i++) {
        if (strcmp(name, list[i]) == 0) {
            *no = i;
            return 1;
        }
    }
    return 0;
}

const char* EventMgr::NameChange(const char* name)
{
    if (strlen(name) >= sizeof(change_name)) {
        return name;
    }
    strcpy(change_name, name);
    return change_name;
}

int EventMgr::EvtReadSub(const char* name, EvtReadLoadType load, u8 em_no, u32* out, EvtReadBlockType block, u32 size)
{
    cDataUnit* unit = NULL;
    u32 no = 0;
    bool is_new = false;

    if (out) {
        *out = 0;
    }
    if (!GetRead((u32*)&unit, &no, name)) {
        const char* file = strstr(name, "evd/");
        if (file == NULL) {
            return 0;
        }
        unit = DC.setData(file);
        if (unit == NULL) {
            return 0;
        }
        if (!SetRead(name, &no, (u32)unit)) {
            return 0;
        }
        is_new = true;
    }
    if (no >= 8) {
        DelRead(name);
        return 0;
    }
    read_wk[no].em_no = em_no;
    read_wk[no].swap = 0;
    if (load == EvtReadLoadType_0) {
        u32 adr;
        if (em_no) {
            if (is_new == true) {
                u32 max;
                if (unit->size < size) {
                    max = size;
                } else {
                    max = unit->size;
                }
                adr = (u32)EmReadSearch(em_no, NULL, max);
                if (out) {
                    *out = adr;
                }
                unit->setCommand(DATA_COMMAND_LOAD_TO_ARAM, NULL, 1);
            }
            if (!unit->waitLoadOk()) {
                unit->setCommand(DATA_COMMAND_CLEAR, NULL, 0);
                DelRead(name);
                return 0;
            }
            EspEmDataSwapPush(em_no);
            MODULE_DAT* module = SearchEmModule(em_no);
            if (module == NULL || unit->size > module->data_size) {
                DelRead(name);
                return 0;
            }
            MemorySwap(module->data, (void*)unit->addr, unit->size);
            read_wk[no].swap = 1;
            adr = (u32)module->data;
        } else {
            unit->setCommand(DATA_COMMAND_LOAD_TO_MRAM, NULL, 1);
            if (!unit->waitUseOk()) {
                unit->setCommand(DATA_COMMAND_CLEAR, NULL, 0);
                DelRead(name);
                return 0;
            }
            adr = unit->addr;
        }
        if (out) {
            *out = adr;
        }
    } else {
        if (em_no) {
            u32 max;
            if (unit->size < size) {
                max = size;
            } else {
                max = unit->size;
            }
            u32 adr = (u32)EmReadSearch(em_no, NULL, max);
            if (out) {
                *out = adr;
            }
        }
        if (block == EvtReadBlockType_0) {
            unit->setCommand(DATA_COMMAND_LOAD_TO_ARAM, NULL, 0);
        } else {
            unit->setCommand(DATA_COMMAND_LOAD_TO_ARAM, NULL, 1);
        }
    }
    return 1;
}

/* Loads an event, runs it and comes back when it is over. */
int EventMgr::EvtReadExec(const char* name, u8 em_no, u32 flag)
{
    u32 adr;
    Event* event;
    int ret = 1;

    if (flag & 0x200) {
        while (SceCheckEventStart() != 1) {
            SceSleep(1);
        }
    }
    if (flag & 0x80) {
        SceEventStart(true);
    } else {
        SceEventStart(false);
    }
    STA_ON(STATUS_FLAG_4C);
    STA_ON(STATUS_FLAG_4F);
    STA_OFF(STATUS_FLAG_73);
    SYS_ON(SYSTEM_FLAG_15);
    if (em_no) {
        SceSleep(2);
    }
    if (EvtReadMram(name, em_no, &adr, EvtReadBlockType_0, 0)) {
        if (!STA_CK(STATUS_FLAG_71)) {
            int stage = name[11] - '0';
            if (stage < 0) {
                stage = 0;
            }
            if (stage > 5) {
                stage = 5;
            }
            if (stage == pG->stage) {
                stage = -1;
            }
            cMes.loadEventFont(stage);
            if (STA_CK(STATUS_FLAG_70)) {
                STA_ON(STATUS_FLAG_71);
            }
        }
        char movie[0x14] = "movie/";
        int i = 10;
        int j = 6;
        while (name[i] != '.') {
            movie[j] = name[i];
            i++;
            j++;
        }
        movie[j] = name[i];
        movie[j + 1] = 's';
        movie[j + 2] = 'f';
        movie[j + 3] = 'd';
        movie[j + 4] = '\0';
        if (flag & 0x2) {
            Sofdec.Initialize(movie, 0x1400);
        } else {
            Sofdec.Initialize(movie, 0x400);
        }
        MovieStartWait();
        if (EvtMgr.SetEvt(adr, &event)) {
            if (flag & 0x2) {
                event->FlgOnStatus(Event::EVT_STATUS_11);
                event->FlgOnStatus(Event::EVT_STATUS_22);
            }
            if (flag & 0x400) {
                event->FlgOnStatus(Event::EVT_STATUS_28);
            }
            if (flag & 0x40) {
                event->FlgOnStatus(Event::EVT_STATUS_11);
            }
            if (flag & 0x20) {
                event->FlgOnStatus(Event::EVT_STATUS_20);
            }
            if (flag & 0x10) {
                event->FlgOnStatus(Event::EVT_STATUS_21);
            }
            if (flag & 0x80) {
                event->FlgOnStatus(Event::EVT_STATUS_24);
            }
            if (flag & 0x100) {
                event->FlgOnStatus(Event::EVT_STATUS_25);
            }
        }
        if (flag & 0x4) {
            SceSleep(1);
            FadeIn(2, 30);
        }
        while (IsAliveEvt(EvtMgr.getName(), NULL, ALIVE_EVT_RUN)) {
            SceSleep(1);
        }
        Sofdec.DispReset();
        if (flag & 0x2) {
            STA_ON(STATUS_FLAG_73);
            return ret;
        }
        if (flag & 0x40) {
            STA_ON(STATUS_FLAG_73);
            return ret;
        }
        if (!(flag & 0x8)) {
            EvtFree(name);
        }
    } else {
        ret = 0;
    }
    STA_ON(STATUS_FLAG_73);
    STA_OFF(STATUS_FLAG_4C);
    STA_OFF(STATUS_FLAG_4F);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    return ret;
}

int EventMgr::EvtFree(const char* name)
{
    cDataUnit* unit = NULL;
    u32 no = 0;

    if (!GetRead((u32*)&unit, &no, name)) {
        return 0;
    }
    DelRead(name);
    if (no >= 8) {
        return 0;
    }
    u8 em_no = read_wk[no].em_no;
    if (unit) {
        unit->waitLoadOk();
        if (em_no) {
            if (read_wk[no].swap == 1) {
                MODULE_DAT* module = SearchEmModule(em_no);
                MemorySwap(module->data, (void*)unit->addr, unit->size);
                read_wk[no].swap = 0;
                EspEmDataSwapPop(em_no);
            }
        }
        unit->setCommand(DATA_COMMAND_CLEAR, NULL, 0);
    }
    return 1;
}

void EventMgr::DivEvent(bool on)
{
    if (on == true) {
        Flg_on(&pG->status_flag[3], 16);
        Flg_off(&pG->status_flag[3], 17);
    } else {
        Flg_off(&pG->status_flag[3], 16);
        Flg_off(&pG->status_flag[3], 17);
        cMes.roomInit();
        cMes.loadStageFont();
    }
}

int EventMgr::SetEvt(u32 adr, Event** out)
{
    Event* event;

    if (pG->stop_flag[0] & 0x400) {
        return 0;
    }
    if (out) {
        *out = NULL;
    }
    EVD_HEAD* head = (EVD_HEAD*)adr;
    if (head->id != EVD_ID || head->id2 != 't') {
        return 0;
    }
    char* evt_name = (char*)head;
    if (!EvtMgr.SetEvd(evt_name, adr, 0, 2)) {
        return 0;
    }
    if (!EvtMgr.SetEvt(evt_name, &event)) {
        return 0;
    }
    if (out) {
        *out = event;
    }
    return 1;
}

int EventMgr::SetEvt(const char* evt_name, Event** out)
{
    u32 adr;

    if (pG->stop_flag[0] & 0x400) {
        return 0;
    }
    if (out) {
        *out = NULL;
    }
    Event* event = create(0);
    if (event == NULL) {
        return 0;
    }
    if (!GetEvd(&adr, evt_name, 0) || !event->init(evt_name, adr)) {
        DelEvt(event, false);
        return 0;
    }
    event->FlgOnStatus(Event::EVT_STATUS_07);
    EvtMgr.setName(evt_name);
    if (out) {
        *out = event;
    }
    return 1;
}

int EventMgr::GetEvt(const char* name, Event** out)
{
    return IsAliveEvt(name, out, ALIVE_EVT_ALL);
}

/* Ends an event. wait: it is taken away at the next call. */
int EventMgr::DelEvt(Event* event, bool wait)
{
    char evt_name[0x20];
    bool cancel = Flg_ck(event->status, Event::EVT_STATUS_05) != 0;

    switch (event->end_state) {
    case 0:
        event->ExeEndEvt(event, 0);
        if (wait == true) {
            event->end_state++;
            event->end_wait = 0;
            return 1;
        }
        break;
    case 1:
        event->end_wait++;
        if (event->end_wait <= 0) {
            return 1;
        }
        break;
    }
    strcpy(evt_name, event->name);
    destroyNow(event);
    DelEvd(evt_name);
    strcpy(name, "");
    if (cancel) {
        FadeKill(FADE_NO_2);
        FadeIn(1, 10);
    }
    return 1;
}

bool EventMgr::SetBin(const char* name, u32 adr, u32 mem, s8 flag)
{
    return bin.SetDat(name, adr, 7, mem, flag, NULL) != 0;
}

int EventMgr::GetBin(u32* out, const char* name, int log)
{
    u32 dat;
    u8 kind;

    if (out == NULL) {
        return 0;
    }
    *out = 0;
    bin.GetDat(&dat, &kind, name, NULL);
    *out = dat;
    return 1;
}

bool EventMgr::DelBin(const char* name)
{
    return bin.DelDat(name) != 0;
}

int EventMgr::SetEvd(const char* name, u32 adr, u32 mem, s8 flag)
{
    EVD_HEAD* head = (EVD_HEAD*)adr;

    if (head->id != EVD_ID || head->id2 != 't') {
        return 0;
    }
    if (evd.ChkDat(name) == 1) {
        return 1;
    }
    if (!evd.SetDat(name, (u32)head, 8, mem, flag, NULL)) {
        return 0;
    }
    for (int i = 0; i < head->bin_num; i++) {
        u32 list = (u32)head + head->bin;
        EVD_BIN* file = (EVD_BIN*)(i * sizeof(EVD_BIN) + list);
        if (!SetBin(file->name, (u32)head + file->data, 0, flag)) {
            return 0;
        }
    }
    return 1;
}

int EventMgr::GetEvd(u32* out, const char* name, int log)
{
    u32 dat;
    u8 kind;

    if (out == NULL) {
        return 0;
    }
    *out = 0;
    evd.GetDat(&dat, &kind, name, NULL);
    *out = dat;
    return 1;
}

bool EventMgr::DelEvd(const char* name)
{
    EVD_HEAD* head;

    if (!GetEvd((u32*)&head, name, 1)) {
        return false;
    }
    for (int i = 0; i < head->bin_num; i++) {
        EVD_BIN* list = (EVD_BIN*)(head->bin + (u32)head);
        DelBin(list[i].name);
    }
    return evd.DelDat(name) != 0;
}

bool EventMgr::SetFunc(const char* name, u32 adr)
{
    return func.SetDat(name, adr, 0, 0, 0, NULL) != 0;
}

int EventMgr::GetFunc(u32* out, const char* name)
{
    u32 dat;
    u8 kind;

    if (out) {
        *out = 0;
        if (func.GetDat(&dat, &kind, name, NULL)) {
            *out = dat;
            return 1;
        }
    }
    return 0;
}

int EventMgr::SetRead(const char* name, u32* out, u32 adr)
{
    int no = 0;

    if (out) {
        *out = 0;
        if (read.SetDat(name, adr, 0, 0, 2, &no)) {
            *out = no;
            return 1;
        }
    }
    return 0;
}

int EventMgr::GetRead(u32* out, u32* no, const char* name)
{
    u32 dat;
    u8 kind;

    if (out == NULL || no == NULL) {
        return 0;
    }
    *out = 0;
    *no = 0;
    if (!read.GetDat(&dat, &kind, name, NULL)) {
        return 0;
    }
    *out = dat;
    if (!read.GetWkNo(&dat, name)) {
        return 0;
    }
    *no = dat;
    return 1;
}

bool EventMgr::DelRead(const char* name)
{
    return read.DelDat(name) != 0;
}

int EventMgr::SetEvs(u32 adr)
{
    EVS_HEAD* head = (EVS_HEAD*)adr;
    EVS_DATA* list = (EVS_DATA*)((u32)head + head->list);

    for (int i = 0; i < head->num; i++) {
        u32 evd = (u32)head + list[i].evd;
        if (!SetEvd((char*)evd, evd, 0, 0)) {
            return 0;
        }
    }
    return 1;
}

/* Ends a stream. flag: how to wait for the end, 0 = not at all, 1 = with TaskSleep, 2 = with SceSleep */
int EventMgr::EvtSndStrStop(const char* name, int ch, EvtTsfFlag flag)
{
    Event* event;

    if (GetEvt(name, &event) != 1) {
        return 0;
    }
    int no = event->str_no[ch];
    u32 id = event->str_id[ch];
    if (no == -1) {
        return 0;
    }
    if (id != 0xFFFFFFFF) {
        if (SndStrReq(id, 8, 0, 0) == 1) {
            do {
                if (flag == 0) {
                    break;
                }
                if (flag == 1) {
                    TaskSleep(1);
                }
                if (flag == 2) {
                    SceSleep(1);
                }
            } while (SndStrStatusCk(id, 0x10));
        }
    } else {
        if (SndStrReq(ch, no, 8, 0, 0, 0.0f) != 0xFFFFFFFF) {
            do {
                if (flag == 0) {
                    break;
                }
                if (flag == 1) {
                    TaskSleep(1);
                }
                if (flag == 2) {
                    SceSleep(1);
                }
            } while (SndStrStatusCk(ch, no, 0x10));
        }
    }
    event->setStrId(ch, -1);
    event->setStrNo(ch, -1);
    return 1;
}

void EventMgr::EvtSndStrPlay(const char* name, int ch, int no, EvtTsfFlag flag, float time)
{
    Event* event;

    if (GetEvt(name, &event) == 1) {
        int none = -1;
        if (no != none) {
            if (ch == 0) {
                SndRoomStrStart(1, no, true);
            }
            event->str_id[ch] = none;
            event->str_no[ch] = no;
        }
    }
}

/* Where a model stands on the ground, and where it looks. */
int EventMgr::GetZeroPartsWorldPos(cModel* model, tagVec* pos, tagVec* ang)
{
    cParts* parts = model->parts;

    if (parts == NULL) {
        return 0;
    }
    pos->x = parts->world.x;
    pos->y = parts->world.y;
    pos->z = parts->world.z;
    pos->y = SatMgr.getFloor(pos, NULL, 600.0f, 100000.0f, 0);
    if (parts->next_parts == NULL) {
        return 0;
    }
    Vec dir;
    Mtx mat;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    *(MTX_COPY*)mat = *(MTX_COPY*)parts->next_parts->mat;
    mat[0][3] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][3] = 0.0f;
    PSMTXMultVec(mat, &dir, &dir);
    float ang_y = LIMIT_ANGLE(Vu0Atan2f(dir.x, dir.z));
    ang->x = 0.0f;
    ang->y = ang_y;
    ang->z = 0.0f;
    return 1;
}

int EventMgr::EvtPosSet(float x, float y, float z, float ang_y)
{
    Vec pos;
    Vec ang;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    ang.x = 0.0f;
    ang.y = ang_y;
    ang.z = 0.0f;
    pPL->zeroPartsPosInit(pos, ang);
    return 1;
}

void EventMgr::ClearEmWindowFcv()
{
    em_window_fcv[0] = 0;
    em_window_fcv[1] = 0;
    em_window_fcv[2] = 0;
}

void EventMgr::SetEmWindowFcv(u32 a, u32 b, u32 c)
{
    em_window_fcv[0] = a;
    em_window_fcv[1] = b;
    em_window_fcv[2] = c;
}

void EventMgr::GetEmWindowFcv(u32* a, u32* b, u32* c)
{
    if (a) {
        *a = em_window_fcv[0];
    }
    if (b) {
        *b = em_window_fcv[1];
    }
    if (c) {
        *c = em_window_fcv[2];
    }
}

DatTbl::DatTbl()
{
    tbl = NULL;
}

DatTbl::~DatTbl()
{
    end();
}

int DatTbl::init(int max)
{
    num = max;
    if (num < 0) {
        num = 0;
    }
    tbl = (DAT_TBL_WK*)mem_alloc(num * sizeof(DAT_TBL_WK), NULL, 0, true, 13, 16);
    if (tbl == NULL) {
        return 0;
    }
    memset(tbl, 0, num * sizeof(DAT_TBL_WK));
    return 1;
}

int DatTbl::end()
{
    if (tbl == NULL) {
        return 0;
    }
    if (!DelAll(true)) {
        return 0;
    }
    Mem_free(tbl);
    tbl = NULL;
    return 1;
}

/* Puts data into the table. What is there already is only counted. */
int DatTbl::SetDat(const char* name, u32 dat, u8 kind, u32 mem, u8 flag, int* no)
{
    if (no) {
        *no = 0;
    }
    if (tbl == NULL) {
        return 0;
    }
    if (strlen(name) >= sizeof(tbl[0].name)) {
        EVT_LOG(strlen(name));
        return 0;
    }
    for (int i = 0; i < num; i++) {
        if ((tbl[i].flag & 1) && strcmp(tbl[i].name, name) == 0) {
            tbl[i].count++;
            return 1;
        }
    }
    for (int i = 0; i < num; i++) {
        if (!(tbl[i].flag & 1)) {
            memset(&tbl[i], 0, sizeof(DAT_TBL_WK));
            tbl[i].flag = flag | 1;
            strcpy(tbl[i].name, name);
            tbl[i].dat = dat;
            tbl[i].kind = kind;
            tbl[i].mem = mem;
            tbl[i].count = 1;
            if (no) {
                *no = i;
            }
            return 1;
        }
    }
    return 0;
}

int DatTbl::GetDat(u32* dat, u8* kind, const char* name, int* no)
{
    if (dat == NULL || kind == NULL) {
        return 0;
    }
    *dat = 0;
    *kind = 0;
    if (no) {
        *no = 0;
    }
    if (tbl == NULL) {
        return 0;
    }
    if (strlen(name) >= sizeof(tbl[0].name)) {
        EVT_LOG(strlen(name));
        return 0;
    }
    for (int i = 0; i < num; i++) {
        if ((tbl[i].flag & 1) && strcmp(tbl[i].name, name) == 0) {
            *dat = tbl[i].dat;
            *kind = tbl[i].kind;
            if (no) {
                *no = i;
            }
            return 1;
        }
    }
    return 0;
}

int DatTbl::ChkDat(const char* name)
{
    if (tbl == NULL) {
        return 0;
    }
    if (strlen(name) >= sizeof(tbl[0].name)) {
        EVT_LOG(strlen(name));
        return 0;
    }
    for (int i = 0; i < num; i++) {
        if ((tbl[i].flag & 1) && strcmp(tbl[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

int DatTbl::GetWkNo(u32* no, const char* name)
{
    if (no) {
        *no = 0;
    }
    if (tbl == NULL) {
        return 0;
    }
    if (strlen(name) >= sizeof(tbl[0].name)) {
        EVT_LOG(strlen(name));
        return 0;
    }
    for (int i = 0; i < num; i++) {
        if ((tbl[i].flag & 1) && strcmp(tbl[i].name, name) == 0) {
            *no = i;
            return 1;
        }
    }
    return 0;
}

int DatTbl::GetNumDat()
{
    return num;
}

int DatTbl::GetDatWkNo(u32* dat, u8* kind, int no)
{
    if (dat == NULL) {
        return 0;
    }
    *dat = 0;
    if (tbl == NULL || no >= num) {
        return 0;
    }
    if (tbl[no].flag & 1) {
        *dat = tbl[no].dat;
        *kind = tbl[no].kind;
        return 1;
    }
    return 0;
}

int DatTbl::ChkDatWkNoName(int no, const char* name)
{
    if (tbl == NULL) {
        return 0;
    }
    if (no < num && (tbl[no].flag & 1)) {
        if (strcmp(tbl[no].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

int DatTbl::DelDatWkNo(int no)
{
    if (tbl == NULL) {
        return 0;
    }
    if (no < num && (tbl[no].flag & 1)) {
        tbl[no].count--;
        if (tbl[no].count <= 0) {
            if (tbl[no].flag & 2) {
                if (tbl[no].mem) {
                    Debug_free((void*)tbl[no].mem);
                }
                memset(&tbl[no], 0, sizeof(DAT_TBL_WK));
            }
        }
        return 1;
    }
    return 0;
}

int DatTbl::DelDat(const char* name)
{
    if (tbl == NULL) {
        return 0;
    }
    if (strlen(name) >= sizeof(tbl[0].name)) {
        EVT_LOG(strlen(name));
        return 0;
    }
    for (int i = 0; i < num; i++) {
        if ((tbl[i].flag & 1) && strcmp(tbl[i].name, name) == 0) {
            tbl[i].count--;
            if (tbl[i].count <= 0) {
                if (tbl[i].flag & 2) {
                    if (tbl[i].mem) {
                        Debug_free((void*)tbl[i].mem);
                    }
                    memset(&tbl[i], 0, sizeof(DAT_TBL_WK));
                }
            }
            return 1;
        }
    }
    return 0;
}

int DatTbl::DelAll(bool own)
{
    if (tbl == NULL) {
        return 0;
    }
    for (int i = 0; i < num; i++) {
        if ((tbl[i].flag & 1) && ((tbl[i].flag & 2) || !own)) {
            if (tbl[i].mem) {
                Debug_free((void*)tbl[i].mem);
            }
            memset(&tbl[i], 0, sizeof(DAT_TBL_WK));
        }
    }
    return 1;
}

/* Plays a stream; comes back when it can start. */
u32 SndStrPlayBlock(int ch, int no, float time)
{
    u32 id = SndStrReq(ch, no, 1, 0, 0, time);

    if (id != 0xFFFFFFFF) {
        do {
            SceSleep(1);
        } while (SndStrStatusCk(id, 2) != 1);
        SndStrReq(id, 2, 0, 0);
    }
    return id;
}

void SndStrStopBlock(u32 id)
{
    SndStrReq(id, 8, 0, 0);
}
