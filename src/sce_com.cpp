#include "sce_com.h"
#include "act_btn.h"
#include "angle.h"
#include "cam_ctrl.h"
#include "card.h"
#include "cdataswap.h"
#include "cockpit.h"
#include "debug.h"
#include "dmg.h"
#include "dvd.h"
#include "em.h"
#include "em_cloth.h"
#include "em_set.h"
#include "est.h"
#include "event.h"
#include "eye_of_ada.h"
#include "fade.h"
#include "flag_rsf.h"
#include "game.h"
#include "global.h"
#include "id_sys.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "obj.h"
#include "option.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sce_at.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "sub.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/sce_com.cpp"

/* The line of a message at the bottom of the picture */
#define mesBottom() (336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->height - 1)

#define ITEM_EVENT_MAX 16
#define ITEM_EVENT_ITEM_MAX 8

/* Something that happens when the player looks at a place, and the items that can be taken after it */
struct ITEM_EVENT {
    u8 flag_no;                      /* 0x00: its flag in the memory of the room */
    s16 at_no;                       /* 0x02 */
    s16 cut_no;                      /* 0x04: the camera, -1 = none */
    s16 item_no[ITEM_EVENT_ITEM_MAX]; /* 0x06 */
    void (*func)(void*);             /* 0x18 */
    void* arg;                       /* 0x1C */
};

/* What the screens between two chapters and behind a mission change, and their files */
static u32 chapter_stop_flag;
static u32 chapter_disp_flag;
static char chapter_file[0x20];
static u32 mission_stop_flag;
static u32 mission_disp_flag;
static char mission_file[0x20];

ITEM_EVENT* ItemEventTbl[ITEM_EVENT_MAX];
static CAMERA camera;

/* A task that the player can not cancel while an event runs */
static inline void lockTask()
{
    if (SceSys.checkCTaskRange() == 1 && SceSys.task_attr == 0) {
        SceSys.task_attr = SceCTask()->task->attr;
        SceCTask()->task->attr |= 2;
    }
}

static inline void setTaskAttr(SCE_TASK* task, u8 attr)
{
    task->task->attr = attr;
}

static inline void unlockTask()
{
    if (SceSys.checkCTaskRange() == 1 && SceSys.task_attr != 0) {
        setTaskAttr(SceCTask(), SceSys.task_attr);
    }
    SceSys.task_attr = 0;
}

static inline void dispId(bool on)
{
    Cckpt.lifeMeterDisp(on);
    IdSys.dispSw(ID_LIFE_METER, on);
    IdSys.dispSw(ID_WEAPON, on);
    IdSys.dispSw(ID_LASER, on);
}

/* keep: the enemies and things go on as they are */
void SceEventStart(bool keep)
{
    if (SceSys.event_cnt) {
        SceSys.event_cnt++;
        return;
    }
    SceSys.event_cnt++;
    lockTask();
    SceSys.event_system_flag = pG->system_flag[0];
    if (!keep) {
        EmMgr.beginEvent(0);
        ObjMgr.beginEvent(0);
        SceSys.mgr_event = 1;
        EffectEventDelete();
        DmgMgr.beginEvent(0);
        SceKill(7);
    } else if (SceSys.ladder_task) {
        SceKill((SCE_TASK*)SceSys.ladder_task);
    }
    PlEndCamera();
    LightMgr.beginEvent();
    STA_ON(STATUS_FLAG_13);
    STA_ON(STATUS_FLAG_23);
    KeyStop(0x540EFCF1000);
    VibSetClear();
    if (STA_CK(STATUS_FLAG_15)) {
        CamCtrl.LowerBinocular();
    }
    dispId(false);
    SceSys.event_dmg_info = pPL->dmg_info;
    pPL->dmg_info.set(0, 0x80);
    SYS_ON(SYSTEM_FLAG_14);
    SPF_ON(STOP_FLAG_17);
    SPF_ON(STOP_FLAG_09);
    SndBlkStop(2);
}

void SceEventEnd(u32 no)
{
    if (--SceSys.event_cnt != 0) {
        return;
    }
    if (SceSys.mgr_event == 1) {
        SceSys.mgr_event = 0;
        EmMgr.endEvent(no);
        ObjMgr.endEvent(0);
        CamCtrl.Comeback(0);
        CamCtrl.clearAttachCamera();
        pPL->dmg_info.clear();
    } else {
        pPL->dmg_info = SceSys.event_dmg_info;
    }
    LightMgr.endEvent();
    STA_OFF(STATUS_FLAG_67);
    STA_OFF(STATUS_FLAG_13);
    STA_OFF(STATUS_FLAG_23);
    SPF_OFF(STOP_FLAG_00);
    if (!STA_CK(STATUS_FLAG_73)) {
        SYS_OFF(SYSTEM_FLAG_15);
    }
    dispId(true);
    SPF_OFF(STOP_FLAG_17);
    SPF_OFF(STOP_FLAG_09);
    if (Flg_ck((u32*)&SceSys.event_system_flag, SYSTEM_FLAG_14)) {
        SYS_ON(SYSTEM_FLAG_14);
    } else {
        SYS_OFF(SYSTEM_FLAG_14);
    }
    unlockTask();
    SubScreenWait(10);
}

void SceUpCutStart()
{
    lockTask();
    if (SceSys.up_cut == 0) {
        SceSys.up_cut_stop_flag = pG->stop_flag[0];
        SceSys.up_cut = 1;
    }
    KeyStop(0x540EFCF1000);
    VibSetClear();
    DPF_ON(DISP_FLAG_01);
    DPF_ON(DISP_FLAG_02);
    pPL->atari_info.offSca();
    STA_ON(STATUS_FLAG_23);
    Flg_set(pG->stop_flag, 0xFFFFFFFF);
    SPF_OFF(STOP_FLAG_01);
    SPF_OFF(STOP_FLAG_0F);
    SPF_OFF(STOP_FLAG_02);
    SPF_OFF(STOP_FLAG_04);
    SPF_OFF(STOP_FLAG_05);
    SPF_OFF(STOP_FLAG_08);
    SPF_OFF(STOP_FLAG_14);
    SPF_OFF(STOP_FLAG_07);
    SPF_OFF(STOP_FLAG_19);
    dispId(false);
    SndBlkStop(2);
}

void SceUpCutEnd()
{
    SPF_OFF(STOP_FLAG_00);
    DPF_OFF(DISP_FLAG_01);
    DPF_OFF(DISP_FLAG_02);
    pPL->atari_info.onSca();
    STA_OFF(STATUS_FLAG_23);
    if (SceSys.up_cut == 1) {
        pG->stop_flag[0] = SceSys.up_cut_stop_flag;
        SceSys.up_cut = 0;
    }
    unlockTask();
    dispId(true);
    SubScreenWait(10);
}

int SceCheckEventStart()
{
    return pPL->checkEvent() == 1;
}

void SceSetRoomExitFunc(void* func, void* arg)
{
    SceSys.jump_func = (void (*)(void*))func;
    SceSys.jump_arg = arg;
}

void SetFree(SAVE_FREE_WORK no, u32 value)
{
    if (no < 64) {
        pG->free_work[no] = value;
    }
}

int GetFree(SAVE_FREE_WORK no)
{
    if (no < 64) {
        return pG->free_work[no];
    }
    return 0;
}

void SceMesSet(u32 mes_no, u32 flag, s8 sel, int x, int y)
{
    u32 attr;
    u32 color;

    /* FAKE: the second flag taken in both branches */
    if (flag & 1) {
        attr = 0x1001;
        color = flag & 2;
    } else {
        attr = 0x1002;
        color = flag & 2;
    }
    if (flag & 0x20) {
        attr |= 0x10;
    }
    if (flag & 0x40) {
        attr |= 0x1000000;
    }
    if (flag & 0x80) {
        attr |= 0x40;
    }
    if (flag & 0x100) {
        attr |= 0x800000;
    }
    if (flag & 0x200) {
        attr |= 0x100000;
    }
    if (color) {
        attr |= 0x2000000;
    }
    cMes.MesSet(mes_no, x, y, attr, 0, 0, 4);
    cMes.mes[0].sel_no = sel - 1;
    Cckpt.lifeMeterDisp(false);
    if (!(flag & 0x10)) {
        SceMesWait();
    }
}

/* cut_no, se_no: -1 = none */
void SceMesCamSndSet(int mes_no, int cut_no, int se_no, UP_CUT_ATTR attr)
{
    if (cut_no != -1) {
        CamCtrl.CutCall(cut_no);
    }
    if (se_no != -1) {
        SndCall(6, se_no, NULL, 0, 0, NULL);
    }
    SceMesSet(mes_no, cut_no != -1 ? 0x20 : 0, 1, 100, mesBottom());
}

void SceUpCut(int mes_no, int cut_no, int se_no, UP_CUT_ATTR attr)
{
    SCE_AT_DATA_MES mes;

    if (attr & UP_CUT_ATTR_ROOM_MES) {
        mes.room_mes = 1;
    } else {
        mes.room_mes = 0;
    }
    if (attr & UP_CUT_ATTR_SE_BANK) {
        mes.se_bank = 1;
    } else {
        mes.se_bank = 0;
    }
    mes.mes_no = mes_no;
    mes.cut_no = cut_no + 1;
    mes.se_no = se_no + 1;
    mes.flag = attr;
    SceAtSetMes(&mes);
    SceMesWait();
}

/* Waits until the player has answered the question */
s8 SceMesGetSelection()
{
    s8 sel;

    while ((sel = cMes.getMes(0)->result) == 0) {
        SceSleep(1);
    }
    return sel;
}

void SceMesWait()
{
    while (cMes.mes[0].flag & 1) {
        SceSleep(1);
    }
}

void SceSndCallThunder()
{
    SndCall(6, 0x1D, NULL, 0, 0, NULL);
}

int SceCheckEmAlive(cEm* em)
{
    if (em == NULL) {
        return 0;
    }
    if (!em->isAlive()) {
        return 0;
    }
    return em->checkStatus(EM_STATUS_5) != 0;
}

/* The enemies of the kinds from id to id_end, -1 = only id */
int SceCountEmAlive(int id, int id_end)
{
    int count = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (id_end == -1) {
            id_end = id;
        }
        if (em->id >= id && em->id <= id_end) {
            if (SceCheckEmAlive(em) == 1) {
                count++;
            }
        }
    }
    return count;
}

u32 SceCountEmAliveGanado()
{
    int count = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (IsGanado(em->id) == 1) {
            if (SceCheckEmAlive(em) == 1) {
                count++;
            }
        }
    }
    return count;
}

void SceDestroyEm(int id, int id_end)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (id_end == -1) {
            id_end = id;
        }
        if (em->id >= id && em->id <= id_end) {
            if (em->isAlive() == true) {
                EM_LIST* list = GetListPtrFromEm(em);
                if (list) {
                    list->flag &= ~1;
                }
                EmMgr.destroy(em);
            }
        }
    }
}

void SceInitItemEvent()
{
    for (u32 i = 0; i < ITEM_EVENT_MAX; i++) {
        ItemEventTbl[i] = NULL;
    }
}

static void itemEventTask(ITEM_EVENT* event)
{
    u32 i;

    SceAtSetEnable(event->at_no, false);
    for (i = 0; i < ITEM_EVENT_ITEM_MAX; i++) {
        if (event->item_no[i] >= 0) {
            SceAtSetEnable(event->item_no[i], true);
            cModel* model = SceAtItemModelPtr(event->item_no[i]);
            if (model) {
                model->setNoSuspend(1);
            }
        }
    }
    RSF_ON(pG->room_no, event->flag_no);
    SceUpCutStart();
    if (event->cut_no >= 0) {
        CamCtrl.CutCall(event->cut_no);
        event->func(event->arg);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSleep(15);
        CamCtrl.Comeback(0);
    } else {
        event->func(event->arg);
    }
    SceUpCutEnd();
    for (i = 0; i < ITEM_EVENT_MAX; i++) {
        if (ItemEventTbl[i] && ItemEventTbl[i]->at_no == event->at_no) {
            ItemEventTbl[i] = NULL;
        }
    }
    delete event;
    SceExit();
}

/* func: what happens; func_after: called instead when it has already happened */
void SceSetItemEvent(int at_no, int item_no, u32 flag_no, int cut_no, void* func, void* func_after, void* arg, bool show)
{
    u32 i;

    if (RSF_CK(pG->room_no, flag_no)) {
        SceAtSetEnable(at_no, false);
        if (item_no >= 0 && SceAtItemFlgCk(item_no) == 0) {
            SceAtSetEnable(item_no, true);
        }
        SceExec(SCE_TASK_ANY, func_after, arg, 0, SCE_PRIORITY_2, NULL);
        return;
    }
    if (item_no >= 0) {
        if (!show) {
            SceAtSetEnable(item_no, false);
        } else {
            SceAtSetEnable(item_no, true);
            cModel* model = SceAtItemModelPtr(item_no);
            SceAtSetEnable(item_no, false);
            if (model) {
                model->be_flag |= BE_TRANS;
            }
        }
    }
    for (i = 0; i < ITEM_EVENT_MAX; i++) {
        ITEM_EVENT* event = ItemEventTbl[i];
        if (event && event->at_no == at_no) {
            for (u32 j = 0; j < ITEM_EVENT_ITEM_MAX; j++) {
                if (event->item_no[j] < 0) {
                    event->item_no[j] = item_no;
                    break;
                }
            }
            return;
        }
    }
    for (i = 0; i < ITEM_EVENT_MAX; i++) {
        if (ItemEventTbl[i] == NULL) {
            break;
        }
    }
    if (i == ITEM_EVENT_MAX) {
        return;
    }
    if (SceAtPtr(at_no)) {
        SceAtPtr(at_no)->hit_type = 8;
        SceAtPtr(at_no)->act_type = ACTION_TYPE_OPEN;
        SceAtPtr(at_no)->priority = 5;
    }
    ITEM_EVENT* event = new ITEM_EVENT;
    for (u32 j = 0; j < ITEM_EVENT_ITEM_MAX; j++) {
        event->item_no[j] = -1;
    }
    ItemEventTbl[i] = event;
    event->at_no = at_no;
    event->item_no[0] = item_no;
    event->cut_no = cut_no;
    event->func = (void (*)(void*))func;
    event->arg = arg;
    event->flag_no = flag_no;
    SceAtDataSet_exec(at_no, SCE_LEVEL_ANY, 0, (void*)itemEventTask, event, 1);
}

void getChapterSection(CHAPTER_NO no, int& chapter, int& section)
{
    switch (no) {
    case CHAPTER_1_2:
        chapter = 1;
        section = 2;
        break;
    case CHAPTER_1_3:
        chapter = 1;
        section = 3;
        break;
    case CHAPTER_2_1:
        chapter = 2;
        section = 1;
        break;
    case CHAPTER_2_2:
        chapter = 2;
        section = 2;
        break;
    case CHAPTER_2_3:
        chapter = 2;
        section = 3;
        break;
    case CHAPTER_3_1:
        chapter = 3;
        section = 1;
        break;
    case CHAPTER_3_2:
        chapter = 3;
        section = 2;
        break;
    case CHAPTER_3_3:
        chapter = 3;
        section = 3;
        break;
    case CHAPTER_3_4:
        chapter = 3;
        section = 4;
        break;
    case CHAPTER_4_1:
        chapter = 4;
        section = 1;
        break;
    case CHAPTER_4_2:
        chapter = 4;
        section = 2;
        break;
    case CHAPTER_4_3:
        chapter = 4;
        section = 3;
        break;
    case CHAPTER_4_4:
        chapter = 4;
        section = 4;
        break;
    case CHAPTER_5_1:
        chapter = 5;
        section = 1;
        break;
    case CHAPTER_5_2:
        chapter = 5;
        section = 2;
        break;
    case CHAPTER_5_3:
        chapter = 5;
        section = 3;
        break;
    case CHAPTER_5_4:
        chapter = 5;
        section = 4;
        break;
    case CHAPTER_6_1:
        chapter = 6;
        section = 1;
        break;
    case CHAPTER_ADA_1:
        chapter = 7;
        section = 1;
        break;
    case CHAPTER_ADA_2:
        chapter = 7;
        section = 2;
        break;
    case CHAPTER_ADA_3:
        chapter = 7;
        section = 3;
        break;
    case CHAPTER_ADA_4:
        chapter = 7;
        section = 4;
        break;
    case CHAPTER_ADA_5:
        chapter = 7;
        section = 5;
        break;
    case CHAPTER_1_1:
    case 19:
    default:
        chapter = 1;
        section = 1;
        break;
    }
}

static u32 chapterEndBuf = 0x20000;
static u32 missionEndBuf = 0x20000;

/* The task of the screen between two chapters */
void SceChapterEnd()
{
    cDataSwap swap;
    int i;
    int chapter;
    int section;
    u32 size;
    u32* data;

    pG->chapter = SceSys.chapter_no + 1;
    if (EvtMgr.IsAliveEvt(EvtMgr.name, NULL, EventMgr::ALIVE_EVT_ALL)) {
        Event* event;
        EvtMgr.GetEvt(EvtMgr.name, &event);
        EvtMgr.DelEvt(event, false);
    }
    chapter_disp_flag = pG->disp_flag[0];
    Flg_set(pG->disp_flag, 0xFFFFFFFF);
    DPF_OFF(DISP_FLAG_12);
    DPF_OFF(DISP_FLAG_14);
    DPF_OFF(DISP_FLAG_0F);
    chapter_stop_flag = pG->stop_flag[0];
    Flg_set(pG->stop_flag, 0xFFFFFFFF);
    SPF_OFF(STOP_FLAG_08);
    SPF_OFF(STOP_FLAG_19);
    SceSleep(2);

    chapter = 0;
    section = 0;
    getChapterSection((CHAPTER_NO)SceSys.chapter_no, chapter, section);
    if (SceSys.chapter_no == 17) {
        sprintf(chapter_file, "SS/___/chap06.dat");
    } else if (SceSys.chapter_no == 13) {
        sprintf(chapter_file, "SS/___/chap07.dat");
    } else {
        sprintf(chapter_file, "SS/___/chap%02d.dat", chapter);
    }
    setLangExt3(chapter_file + 3);
    Dvd.FileExistCheck(chapter_file, &size);
    size += sizeof(ChapterEnd);
    size += chapterEndBuf;
    swap.SwapOut((u32)pG->room_data, size, 0);
    ChapterEnd* end = new ChapterEnd;
    Dvd.ReadCheck(DvdReadN(chapter_file, 0, 0, 0, 0, 5, SOURCE_FILE, 1058), NULL, NULL, (u32*)&data);
    end->init(data, (CHAPTER_NO)SceSys.chapter_no);
    end->move();
    FadeKillAll();
    FadeIn(0, 10);
    for (i = 0; i < 90; i++) {
        if (Key.trg & 0x20000000) {
            end->skip(90);
            break;
        }
        SceSleep(1);
    }
    SceMesSet(0x8F, 1, 1, 100, mesBottom() + 4);

    u32 room_no = 0;
    u32 part = 0;
    Vec pos;
    Vec ang;
    if (SceSys.chapter_at_no >= 0) {
        pos = pPL->pos;
        ang = pPL->ang;
        room_no = pG->room_no;
        part = pG->part;
        if (SceAtPtr(SceSys.chapter_at_no)->type == 1) {
            pPL->pos.x = SceAtPtr(SceSys.chapter_at_no)->door.pos.x;
            pPL->pos.y = SceAtPtr(SceSys.chapter_at_no)->door.pos.y;
            pPL->pos.z = SceAtPtr(SceSys.chapter_at_no)->door.pos.z;
            pPL->ang.y = SceAtPtr(SceSys.chapter_at_no)->door.pos.w;
            pG->room_no_old = pG->room_no;
            pG->part_old = pG->part;
            pG->stage = SceAtPtr(SceSys.chapter_at_no)->door.room[0];
            pG->room = SceAtPtr(SceSys.chapter_at_no)->door.room[1];
            pG->part = SceAtPtr(SceSys.chapter_at_no)->door.part;
            pG->field_0x7ed1 = 0;
            pG->continue_cnt_room = 0;
        }
    }
    pG->continue_cnt = 0;
    pG->kill_cnt = 0;
    pG->hit_cnt = 0;
    pG->shot_cnt = 0;
    GameSave.save(pSaveData, 2);
    int sel = SceMesGetSelection();
    if (sel == 1) {
        SndCall(0, 4, NULL, 0, 0, NULL);
    } else {
        SndCall(0, 5, NULL, 0, 0, NULL);
    }
    FadeOut(0, 5);
    SceSleep(5);
    end->quit();
    delete end;
    swap.SwapIn();
    if (sel == 1) {
        CardSave(0, 10);
        SceSleep(1);
    }
    pG->disp_flag[0] = chapter_disp_flag;
    pG->stop_flag[0] = chapter_stop_flag;
    FadeOut(0, 0);
    FadeKill(FADE_NO_2);
    if (SceSys.chapter_at_no >= 0) {
        pPL->pos = pos;
        pPL->ang = ang;
        pG->room_no = room_no;
        pG->part = part;
        if (SceAtPtr(SceSys.chapter_at_no)) {
            SceAtPtr(SceSys.chapter_at_no)->door.eff_type = 2;
            SceAtExecute(SceSys.chapter_at_no);
        }
    } else {
        SndRoomBgmStartCheck(1);
        SndRoomStrStartCheck();
        SndSePauseAll(0);
        FadeIn(0, 10);
        SceSys.chapter_end = 0;
    }
    SceExit();
}

/* at_no: the door that the player goes through after it, -1 = none */
void SceSetChapterEnd(CHAPTER_NO no, int at_no)
{
    FadeOut(0, 0);
    SndRoomStrStop(1);
    SndRoomBgmStop(0, 0);
    SndRoomBgmStop(1, 0);
    SndSePauseAll(1);
    SceEventStart(false);
    SPF_OFF(STOP_FLAG_08);
    SceSys.chapter_end = 1;
    SceSys.chapter_no = no;
    SceSys.chapter_at_no = at_no;
    SetGameTime();
    SceExec(7, (void*)SceChapterEnd, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(1);
    SceEventEnd(0);
}

static inline float dist(const Vec* a, const Vec* b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return SQRTF(x * x + y * y + z * z);
}

/* Holds the camera at a place of its own, until CamCtrl gives it up. */
void SceCamMove(tagVec* pos, tagVec* target, float fovy)
{
    camera.pos = *pos;
    camera.target = *target;
    camera.fovy = fovy;
    camera.up.x = 0.0f;
    camera.up.y = -1.0f;
    camera.up.z = 0.0f;
    camera.distance = dist(&camera.pos, &camera.target);
    CameraSetOrientationUp(&camera);
    CamCtrl.extra = &camera;
}

/* opened: it was opened before, no movement; obj_no, obj_no2, item_at: -1 = none */
void OpenBoxMain(OpenBoxType type, bool opened, short se_no, int obj_no, int obj_no2, int item_at)
{
    cModel* obj = NULL;
    cModel* obj2 = NULL;
    cModel* item = NULL;
    float speed = 0.0f;
    int i;

    if (obj_no != -1) {
        obj = SmdGetObjPtr(obj_no);
    }
    if (obj_no2 != -1) {
        obj2 = SmdGetObjPtr(obj_no2);
    }
    if (item_at != -1) {
        item = SceAtItemModelPtr(item_at);
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
    }
    if (obj2) {
        obj2->be_flag |= BE_MOVE;
    }
    if (!opened) {
        switch (type) {
        case OPEN_BOX_FALL_TILT:
            for (i = 0; i < 2; i++) {
                SceSleep(1);
            }
            for (i = 0; i < 2; i++) {
                if (obj) {
                    obj->parts->ang.z += -2.0f * DEG_TO_RAD;
                }
                SceSleep(1);
            }
            for (i = 0; i < 3; i++) {
                SceSleep(1);
            }
            break;
        case OPEN_BOX_FALL:
            for (i = 0; i < 5; i++) {
                SceSleep(1);
            }
            break;
        }
        if (se_no != -1) {
            SndCall(6, se_no, NULL, 0, 0, NULL);
        }
        for (i = 0; i < 30; i++) {
            switch (type) {
            case OPEN_BOX_DOORS:
                if (obj) {
                    obj->ang.y += -110.0f * DEG_TO_RAD / 30.0f;
                }
                if (obj2) {
                    obj2->ang.y += 110.0f * DEG_TO_RAD / 30.0f;
                }
                break;
            case OPEN_BOX_DOORS_WIDE:
                if (obj) {
                    obj->ang.y += -160.0f * DEG_TO_RAD / 30.0f;
                }
                if (obj2) {
                    obj2->ang.y += 160.0f * DEG_TO_RAD / 30.0f;
                }
                break;
            case OPEN_BOX_DOOR_Y_MINUS:
            case OPEN_BOX_DOOR_Y_MINUS_2:
                if (obj) {
                    obj->ang.y += -110.0f * DEG_TO_RAD / 30.0f;
                }
                break;
            case OPEN_BOX_DOOR_Y_PLUS:
            case OPEN_BOX_DOOR_Y_PLUS_2:
                if (obj) {
                    obj->ang.y += 110.0f * DEG_TO_RAD / 30.0f;
                }
                break;
            case OPEN_BOX_DOOR_WIDE_Y_MINUS:
                if (obj) {
                    obj->ang.y += -160.0f * DEG_TO_RAD / 30.0f;
                }
                break;
            case OPEN_BOX_DOOR_WIDE_Y_PLUS:
                if (obj) {
                    obj->ang.y += 160.0f * DEG_TO_RAD / 30.0f;
                }
                break;
            case OPEN_BOX_LID_X_PLUS:
                if (obj) {
                    obj->ang.x += 1.7f / 30.0f;
                }
                break;
            case OPEN_BOX_LID_X_MINUS:
                if (obj) {
                    obj->ang.x += -1.7f / 30.0f;
                }
                break;
            case OPEN_BOX_LID_Z_PLUS:
                if (obj) {
                    obj->ang.z += 1.7f / 30.0f;
                }
                break;
            case OPEN_BOX_LID_Z_MINUS:
                if (obj) {
                    obj->ang.z += -1.7f / 30.0f;
                }
                break;
            case OPEN_BOX_PARTS_X_PLUS:
                if (obj) {
                    obj->parts->ang.x += 1.7f / 30.0f;
                }
                break;
            case OPEN_BOX_PARTS_X_MINUS:
                if (obj) {
                    obj->parts->ang.x += -1.7f / 30.0f;
                }
                break;
            case OPEN_BOX_PARTS_Z_PLUS:
                if (obj) {
                    obj->parts->ang.z += 1.7f / 30.0f;
                }
                break;
            case OPEN_BOX_PARTS_Z_MINUS:
                if (obj) {
                    obj->parts->ang.z += -1.7f / 30.0f;
                }
                break;
            case OPEN_BOX_LID90_X_PLUS:
                if (obj) {
                    obj->ang.x += PI_1_2 / 30.0f;
                }
                break;
            case OPEN_BOX_LID90_X_MINUS:
                if (obj) {
                    obj->ang.x += -PI_1_2 / 30.0f;
                }
                break;
            case OPEN_BOX_LID90_Z_PLUS:
                if (obj) {
                    obj->ang.z += PI_1_2 / 30.0f;
                }
                break;
            case OPEN_BOX_LID90_Z_MINUS:
                if (obj) {
                    obj->ang.z += -PI_1_2 / 30.0f;
                }
                break;
            case OPEN_BOX_SLIDE_X_PLUS:
                if (obj) {
                    obj->pos.x += 500.0f / 30.0f;
                }
                if (item) {
                    item->pos.x += 500.0f / 30.0f;
                }
                break;
            case OPEN_BOX_SLIDE_X_MINUS:
                if (obj) {
                    obj->pos.x += -500.0f / 30.0f;
                }
                if (item) {
                    item->pos.x += -500.0f / 30.0f;
                }
                break;
            case OPEN_BOX_SLIDE_Z_PLUS:
                if (obj) {
                    obj->pos.z += 500.0f / 30.0f;
                }
                if (item) {
                    item->pos.z += 500.0f / 30.0f;
                }
                break;
            case OPEN_BOX_SLIDE_Z_MINUS:
                if (obj) {
                    obj->pos.z += -500.0f / 30.0f;
                }
                if (item) {
                    item->pos.z += -500.0f / 30.0f;
                }
                break;
            case OPEN_BOX_FALL_TILT:
                speed -= 10.0f;
                if (obj) {
                    obj->pos.y += speed;
                    obj->parts->ang.z += -DEG_TO_RAD;
                }
                break;
            case OPEN_BOX_FALL:
                speed -= 10.0f;
                if (obj) {
                    obj->pos.y += speed;
                }
                break;
            }
            SceSleep(1);
        }
    } else {
        switch (type) {
        case OPEN_BOX_DOORS:
            if (obj) {
                obj->ang.y += -110.0f * DEG_TO_RAD;
            }
            if (obj2) {
                obj2->ang.y += 110.0f * DEG_TO_RAD;
            }
            break;
        case OPEN_BOX_DOORS_WIDE:
            if (obj) {
                obj->ang.y += -160.0f * DEG_TO_RAD;
            }
            if (obj2) {
                obj2->ang.y += 160.0f * DEG_TO_RAD;
            }
            break;
        case OPEN_BOX_DOOR_Y_MINUS:
        case OPEN_BOX_DOOR_Y_MINUS_2:
            if (obj) {
                obj->ang.y += -110.0f * DEG_TO_RAD;
            }
            break;
        case OPEN_BOX_DOOR_Y_PLUS:
        case OPEN_BOX_DOOR_Y_PLUS_2:
            if (obj) {
                obj->ang.y += 110.0f * DEG_TO_RAD;
            }
            break;
        case OPEN_BOX_DOOR_WIDE_Y_MINUS:
            if (obj) {
                obj->ang.y += -160.0f * DEG_TO_RAD;
            }
            break;
        case OPEN_BOX_DOOR_WIDE_Y_PLUS:
            if (obj) {
                obj->ang.y += 160.0f * DEG_TO_RAD;
            }
            break;
        case OPEN_BOX_LID_X_PLUS:
            if (obj) {
                obj->ang.x += 1.7f;
            }
            break;
        case OPEN_BOX_LID_X_MINUS:
            if (obj) {
                obj->ang.x += -1.7f;
            }
            break;
        case OPEN_BOX_LID_Z_PLUS:
            if (obj) {
                obj->ang.z += 1.7f;
            }
            break;
        case OPEN_BOX_LID_Z_MINUS:
            if (obj) {
                obj->ang.z += -1.7f;
            }
            break;
        case OPEN_BOX_PARTS_X_PLUS:
            if (obj) {
                obj->parts->ang.x += 1.7f;
            }
            break;
        case OPEN_BOX_PARTS_X_MINUS:
            if (obj) {
                obj->parts->ang.x += -1.7f;
            }
            break;
        case OPEN_BOX_PARTS_Z_PLUS:
            if (obj) {
                obj->parts->ang.z += 1.7f;
            }
            break;
        case OPEN_BOX_PARTS_Z_MINUS:
            if (obj) {
                obj->parts->ang.z += -1.7f;
            }
            break;
        case OPEN_BOX_LID90_X_PLUS:
            if (obj) {
                obj->ang.x += PI_1_2;
            }
            break;
        case OPEN_BOX_LID90_X_MINUS:
            if (obj) {
                obj->ang.x += -PI_1_2;
            }
            break;
        case OPEN_BOX_LID90_Z_PLUS:
            if (obj) {
                obj->ang.z += PI_1_2;
            }
            break;
        case OPEN_BOX_LID90_Z_MINUS:
            if (obj) {
                obj->ang.z += -PI_1_2;
            }
            break;
        case OPEN_BOX_SLIDE_X_PLUS:
            if (obj) {
                obj->pos.x += 500.0f;
            }
            if (item) {
                item->pos.x += 500.0f;
            }
            break;
        case OPEN_BOX_SLIDE_X_MINUS:
            if (obj) {
                obj->pos.x += -500.0f;
            }
            if (item) {
                item->pos.x += -500.0f;
            }
            break;
        case OPEN_BOX_SLIDE_Z_PLUS:
            if (obj) {
                obj->pos.z += 500.0f;
            }
            if (item) {
                item->pos.z += 500.0f;
            }
            break;
        case OPEN_BOX_SLIDE_Z_MINUS:
            if (obj) {
                obj->pos.z += -500.0f;
            }
            if (item) {
                item->pos.z += -500.0f;
            }
            break;
        }
    }
}

/* Moves with the player on it, and into another room or out of one */
void SceElevator(ElevatorParam* param)
{
    cPlayer* pl = pPL;
    cObj* obj = SmdGetObjPtr(param->obj_no);
    float speed;
    int i;

    if (obj == NULL) {
        return;
    }
    bool fade = false;
    float speed_max = 100.0f;
    float accel = 2.0f;
    float speed_min = 10.0f;
    float dist = CalcStopDist(speed_max, accel);
    float start = dist + 4000.0f;
    SceEventStart(false);
    STA_ON(STATUS_FLAG_4E);
    CLOTH_INFO* cloth = &leonJacket;
    if (cloth) {
        cloth->flag |= 0x100;
    }
    obj->setNoSuspend(1);
    obj->setPos(param->pos);
    pPL->setNoSuspend(1);
    pPL->beginEvent(0);
    pPL->setPos(param->pl_pos);
    pPL->setAng(param->pl_ang);
    pPL->be_flag &= ~BE_FOOT_SHADOW;
    CamCtrl.Comeback(0);
    if (param->cut_no != -1) {
        CamCtrl.CutCall(param->cut_no);
    }
    if (param->type == 1 || param->type == 3) {
        SndCall(6, param->se_move, &obj->pos, 0, 0, NULL);
        speed = accel;
        for (i = 0; i < 10; i++) {
            obj->setPos(param->pos);
            pPL->setPos(param->pl_pos);
            obj->setPos(obj->pos.x, obj->pos.y + fRand1_1() * 10.0f, obj->pos.z);
            pPL->setPos(pPL->pos.x, pPL->pos.y + fRand1_1() * 10.0f, pPL->pos.z);
            SceSleep(1);
        }
        obj->setPos(param->pos);
        pPL->setPos(param->pl_pos);
        for (;; speed += accel, SceSleep(1)) {
            if (speed > speed_max) {
                speed = speed_max;
            }
            float add;
            if (param->type == 1) {
                add = -speed;
            } else {
                add = speed;
            }
            obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
            pPL->setPos(pPL->pos.x, pPL->pos.y + add, pPL->pos.z);
            if (!fade) {
                if (speed >= speed_max) {
                    FadeOut(2, 30);
                    fade = true;
                }
            } else if (!FadeCheck(2)) {
                break;
            }
        }
        STA_OFF(STATUS_FLAG_4E);
        SceAtExecRoomJump(param->next_room, param->next_pos, param->next_ang, 0, DOOR_EFF_FADE);
    }
    if (param->type == 0 || param->type == 2) {
        STA_OFF(STATUS_FLAG_23);
        speed = speed_max;
        float add = start;
        if (param->type == 0) {
            add = -add;
        }
        obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
        pPL->setPos(pl->pos.x, pPL->pos.y + add, pl->pos.z);
        CamCtrl.Comeback(0);
        FadeIn(2, 30);
        int se = SndCall(6, param->se_move, &obj->pos, 0, 0, NULL);
        for (;; SceSleep(1)) {
            if (__builtin_fabsf(param->pos.y - obj->pos.y) < dist) {
                speed -= accel;
                if (speed < speed_min) {
                    speed = speed_min;
                }
            }
            float add = speed;
            if (param->type != 0) {
                add = -add;
            }
            obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
            pPL->setPos(pPL->pos.x, pPL->pos.y + add, pPL->pos.z);
            Vec move = { 0.0f, add, 0.0f };
            pG->camera_move = move;
            bool end = false;
            if (param->type == 0 && obj->pos.y >= param->pos.y) {
                end = true;
            }
            if (param->type == 2 && obj->pos.y <= param->pos.y) {
                end = true;
            }
            if (end) {
                break;
            }
        }
        if (se) {
            SndStop(se, 0);
        }
        SndCall(6, param->se_stop, &obj->pos, 0, 0, NULL);
        obj->setPos(param->pos);
        pPL->setPos(param->pl_pos);
        pPL->setAng(param->pl_ang);
        /* FAKE: the loop in a do-while */
        do {
            for (i = 0; i < 10; i++) {
                obj->setPos(param->pos);
                pPL->setPos(param->pl_pos);
                obj->setPos(obj->pos.x, obj->pos.y + fRand1_1() * 10.0f, obj->pos.z);
                pPL->setPos(pPL->pos.x, pPL->pos.y + fRand1_1() * 10.0f, pPL->pos.z);
                SceSleep(1);
            }
        } while (0);
        obj->setPos(param->pos);
        pPL->setPos(param->pl_pos);
    }
    STA_OFF(STATUS_FLAG_4E);
    if (cloth) {
        cloth->flag &= ~0x100;
    }
    pPL->be_flag |= BE_FOOT_SHADOW;
    SceEventEnd(0);
    SceExit();
}

int DebugTrg(u32)
{
    return 0;
}

void MovieStartWait()
{
    while (!STA_CK(STATUS_FLAG_05)) {
        SceSleep(1);
    }
}

static void setFullLife()
{
    pG->pl_life = pG->pl_life_max;
}

/* The same as SceChapterEnd for the missions of Ada, with a report of hers */
void SceMissionEnd()
{
    cDataSwap swap;
    int i;
    u32 size;
    u32* data;

    pG->chapter = SceSys.chapter_no + 1;
    if (EvtMgr.IsAliveEvt(EvtMgr.name, NULL, EventMgr::ALIVE_EVT_ALL)) {
        Event* event;
        EvtMgr.GetEvt(EvtMgr.name, &event);
        EvtMgr.DelEvt(event, false);
    }
    mission_disp_flag = pG->disp_flag[0];
    Flg_set(pG->disp_flag, 0xFFFFFFFF);
    DPF_OFF(DISP_FLAG_12);
    DPF_OFF(DISP_FLAG_14);
    DPF_OFF(DISP_FLAG_0F);
    mission_stop_flag = pG->stop_flag[0];
    Flg_set(pG->stop_flag, 0xFFFFFFFF);
    SPF_OFF(STOP_FLAG_08);
    SPF_OFF(STOP_FLAG_19);
    SceSleep(2);

    sprintf(mission_file, "SS/___/ada_c%02d.dat", SceSys.chapter_no - 19);
    setLangExt3(mission_file + 3);
    Dvd.FileExistCheck(mission_file, &size);
    size += sizeof(IDAdaMissionEnd);
    size += missionEndBuf;
    swap.SwapOut((u32)pG->room_data, size, 0);
    IDAdaMissionEnd* end = new IDAdaMissionEnd;
    Dvd.ReadCheck(DvdReadN(mission_file, 0, 0, 0, 0, 5, SOURCE_FILE, 2013), NULL, NULL, (u32*)&data);
    end->init(data);
    end->move();
    FadeKillAll();
    FadeIn(0, 10);
    for (i = 0; i < 90; i++) {
        if (Key.trg & 0x20000000) {
            end->skip(90);
            break;
        }
        SceSleep(1);
    }
    while (!(Key.trg & 0x80001000)) {
        SceSleep(1);
    }
    FadeOut(0, 10);
    while (FadeCheck(0)) {
        SceSleep(1);
    }
    SceSleep(2);
    end->quit();
    delete end;
    swap.SwapIn();
    Mem_free(data);

    AdasReport* report = new AdasReport;
    int report_no = SceSys.chapter_no - 20;
    report->read();
    report->room_init(1);
    report->setReportNo(report_no);
    FadeKillAll();
    while (1) {
        SubScreenWait(5);
        if (report->move() == 0) {
            break;
        }
        SceSleep(1);
    }
    if (!Flg_ck(pSys->extra_flag, 15)) {
        pSys->extra_new_flag |= 0x400000;
    }
    Flg_on(pSys->extra_flag, 15);
    while (FadeCheck(0)) {
        SceSleep(1);
    }
    FadeOut(0, 0);
    SceSleep(2);
    report->dump();
    SceMesSet(0x8F, 1, 1, 100, mesBottom() + 4);

    u32 room_no = 0;
    u32 part = 0;
    Vec pos;
    Vec ang;
    if (SceSys.chapter_at_no >= 0) {
        pos = pPL->pos;
        ang = pPL->ang;
        room_no = pG->room_no;
        part = pG->part;
        if (SceAtPtr(SceSys.chapter_at_no)->type == 1) {
            pPL->pos.x = SceAtPtr(SceSys.chapter_at_no)->door.pos.x;
            pPL->pos.y = SceAtPtr(SceSys.chapter_at_no)->door.pos.y;
            pPL->pos.z = SceAtPtr(SceSys.chapter_at_no)->door.pos.z;
            pPL->ang.y = SceAtPtr(SceSys.chapter_at_no)->door.pos.w;
            pG->room_no_old = pG->room_no;
            pG->part_old = pG->part;
            pG->stage = SceAtPtr(SceSys.chapter_at_no)->door.room[0];
            pG->room = SceAtPtr(SceSys.chapter_at_no)->door.room[1];
            pG->part = SceAtPtr(SceSys.chapter_at_no)->door.part;
            pG->field_0x7ed1 = 0;
            pG->continue_cnt_room = 0;
        }
    }
    pG->continue_cnt = 0;
    pG->kill_cnt = 0;
    pG->hit_cnt = 0;
    pG->shot_cnt = 0;
    setFullLife();
    GameSave.save(pSaveData, 2);
    int sel = SceMesGetSelection();
    if (sel == 1) {
        SndCall(0, 4, NULL, 0, 0, NULL);
    } else {
        SndCall(0, 5, NULL, 0, 0, NULL);
    }
    if (sel == 1) {
        CardSave(0, 10);
        SceSleep(1);
    }
    pG->disp_flag[0] = mission_disp_flag;
    pG->stop_flag[0] = mission_stop_flag;
    FadeOut(0, 0);
    FadeKill(FADE_NO_2);
    if (SceSys.chapter_at_no >= 0) {
        pPL->pos = pos;
        pPL->ang = ang;
        pG->room_no = room_no;
        pG->part = part;
        if (SceAtPtr(SceSys.chapter_at_no)) {
            SceAtPtr(SceSys.chapter_at_no)->door.eff_type = 2;
            SceAtExecute(SceSys.chapter_at_no);
        }
    } else {
        SndRoomBgmStartCheck(1);
        SndRoomStrStartCheck();
        SndSePauseAll(0);
        FadeIn(0, 10);
        SceSys.chapter_end = 0;
    }
    SceExit();
}

void SceSetMissionEnd(CHAPTER_NO no, int at_no)
{
    FadeOut(0, 0);
    SndRoomStrStop(1);
    SndRoomBgmStop(0, 0);
    SndRoomBgmStop(1, 0);
    if (SceSys.chapter_at_no >= 0) {
        SndSeStopDoor();
    } else {
        SndSePauseAll(1);
    }
    SceEventStart(false);
    SPF_OFF(STOP_FLAG_08);
    SceSys.chapter_end = 1;
    SceSys.chapter_no = no;
    SceSys.chapter_at_no = at_no;
    SetGameTime();
    SceExec(7, (void*)SceMissionEnd, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(1);
    SceEventEnd(0);
}
