#define EVENT_CPP
#include "event.h"
#include "ctrl.h"
#include "data_swap.h"
#include "datactrl.h"
#include "dvd.h"
#include "eff_sys.h"
#include "em_set.h"
#include "est.h"
#include "fade.h"
#include "filter01.h"
#include "game.h"
#include "global.h"
#include "hermite.h"
#include "include_asm.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "motion.h"
#include "pad.h"
#include "new.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "sce_sys.h"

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

EventMgr EvtMgr;

Event::Event(u32 no)
{
    id = no;
}

Event::~Event()
{
    id = 0;
}

INCLUDE_ASM(init__5EventPCcUi);

INCLUDE_ASM(Run__5Event);

void Event::EspSetModelPtr(cModel* model)
{
    cModel** list = EspEvModList;

    if (esp_mod_num < 0x80) {
        list[esp_mod_num] = model;
    }
    esp_mod_num++;
}

INCLUDE_ASM(RunEvtCancel__5EventUi);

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

INCLUDE_ASM(ControlTransFlag__5Event);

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

INCLUDE_ASM(ExePacket__5Event);

int Event::ExePacket_BeginEvt(Event* event)
{
    return 1;
}

int Event::ExePacket_SetPl(Event* event)
{
    EVT_PACKET* p = packet;

    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    if (SetMod(p->name[0], (u32)pPL, 0, 0, 2, NULL)) {
        EspSetModelPtr(pPL);
    }
    return 1;
}

int Event::ExePacket_SetEm(Event* event)
{
    return 1;
}

INCLUDE_ASM(ExePacket_SetOm__5EventP5Event);

INCLUDE_ASM(ExePacket_SetParts__5EventP5Event);

INCLUDE_ASM(ExePacket_SetPartsSub__5EventP5EventPcN32);

int Event::ExePacket_SetList(Event* event)
{
    return 1;
}

int Event::ExePacket_SetEff(Event* event)
{
    u32 adr;
    EVT_PACKET* p = packet;

    if (no != -1 && no < 2) {
        if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
            if (EspDataLoad(adr, no + 0xC8, ESP_DATALOAD_FLG_0)) {
                FlgOnStatus(EVT_STATUS_13);
            }
        }
    }
    return 1;
}

int Event::ExePacket_SetMdt(Event* event)
{
    u32 adr;
    EVT_PACKET* p = packet;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        MesData.adr[1] = adr;
        MesData.field_0x18[1] = 0;
        FlgOnStatus(EVT_STATUS_18);
    }
    return 1;
}

INCLUDE_ASM(ExePacket_Cam__5EventP5Event);

int Event::ExePacket_CamPos(Event* event)
{
    return 1;
}

int Event::ExePacket_CamDammy(Event* event)
{
    return 1;
}

INCLUDE_ASM(ExePacket_Pos__5EventP5Event);

int Event::ExePacket_PosPl(Event* event)
{
    return 1;
}

INCLUDE_ASM(ExePacket_Mot__5EventP5Event);

INCLUDE_ASM(ExePacket_Shp__5EventP5Event);

INCLUDE_ASM(ExePacket_Esp__5EventP5Event);

int Event::ExePacket_Lit(Event* event)
{
    u32 adr;
    EVT_PACKET* p = packet;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        LightMgr.roomLitSet(adr);
        LightMgr.update(0, -1);
    }
    return 1;
}

int Event::ExePacket_Fog(Event* event)
{
    u32 adr;
    EVT_PACKET* p = packet;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        fog = (DatFog*)adr;
    }
    return 1;
}

int Event::ExePacket_Focus(Event* event)
{
    u32 adr;
    EVT_PACKET* p = packet;

    if (EvtMgr.GetBin(&adr, p->name[0], 0)) {
        focus = (DatFocus*)adr;
    }
    return 1;
}

INCLUDE_ASM(ExePacket_Str__5EventP5Event);

int Event::ExePacket_Se(Event* event)
{
    EVT_PACKET* p = packet;

    SndCall(p->no[0], p->no[1], &pPL->pos, 0, 0, NULL);
    return 1;
}

INCLUDE_ASM(ExePacket_Fade__5EventP5Event);

INCLUDE_ASM(ExePacket_Mes__5EventP5Event);

int Event::ExePacket_Func(Event* event)
{
    EVT_PACKET* p = packet;

    if (func) {
        func[p->no[0]](this, p->no[1]);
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

INCLUDE_ASM(ExeBeginEvt__5EventP5EventUi);

INCLUDE_ASM(ExeEndEvt__5EventP5EventUi);

INCLUDE_ASM(ExeFunc__5EventQ25Event11EvtFuncTypeUi);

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
        ExeFunc((EvtFuncType)1, 0);
    }
}

INCLUDE_ASM(CalMaxCut__5EventPi);

INCLUDE_ASM(CalMaxFrame__5EventPii);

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
        FadeKill((FADE_NO)2);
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

INCLUDE_ASM(ExecActBtn__5Event);

INCLUDE_ASM(MesSet__5Eventiiii);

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

INCLUDE_ASM(MotClear__5Event);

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

INCLUDE_ASM(construct__8EventMgrP5EventUi);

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

const char* EventMgr::NameChange(const char* name)
{
    if (strlen(name) >= sizeof(change_name)) {
        return name;
    }
    strcpy(change_name, name);
    return change_name;
}

INCLUDE_ASM(EvtReadSub__8EventMgrPCcQ28EventMgr15EvtReadLoadTypeUcPUiQ28EventMgr16EvtReadBlockTypeUi);

INCLUDE_ASM(EvtReadExec__8EventMgrPCcUcUi);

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
        unit->setCommand((DATA_COMMAND)3, NULL, 0);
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

INCLUDE_ASM(SetEvt__8EventMgrUiPP5Event);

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
        FadeKill((FADE_NO)2);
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

INCLUDE_ASM(EvtSndStrStop__8EventMgrPCciQ28EventMgr10EvtTsfFlag);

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

INCLUDE_ASM(GetZeroPartsWorldPos__8EventMgrP6cModelP6tagVecT2);

INCLUDE_ASM(EvtPosSet__8EventMgrffff);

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
