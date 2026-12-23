#include "game.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "TexSys.h"
#include "act_btn.h"
#include "at_eff_info.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "cloth.h"
#include "cockpit.h"
#include "cons.h"
#include "ctrl.h"
#include "datactrl.h"
#include "dmg.h"
#include "dvd.h"
#include "eff_sys.h"
#include "em.h"
#include "em_set.h"
#include "eprintf.h"
#include "esp_array.h"
#include "esp_call.h"
#include "espgen.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "filter.h"
#include "filter09.h"
#include "flr_at.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "item_model.h"
#include "libc.h"
#include "light.h"
#include "light01.h"
#include "light02.h"
#include "light03.h"
#include "light04.h"
#include "light05.h"
#include "light06.h"
#include "light07.h"
#include "light08.h"
#include "light10.h"
#include "light_area.h"
#include "main_mem.h"
#include "main_sub.h"
#include "merchant.h"
#include "mes.h"
#include "model.h"
#include "obj.h"
#include "option.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2gx.h"
#include "ps2otw.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "sscrn.h"
#include "stage.h"
#include "view.h"
#include "include_asm.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/game.cpp"

/* The steps of the game, GLOBAL_WORK::r_no */
enum {
    GAME_INIT, GAME_STAGE_INIT, GAME_ROOM_INIT, GAME_MAIN, GAME_ROOM_JUMP, GAME_ENDING, GAME_OPTION
};

/* The memory that takes another use with SYSTEM_FLAG_0A */
enum { EVENT_HEAP = 0x710800, EVENT_HEAP_SIZE = 0x1D0000 };

/* The scene of the player's death */
struct DIEDEMO_WORK {
    int wait; /* frames before the picture comes */
    int type; /* 0x4: 0 = the usual one, 1 = without the partner, 2 = the partner is dead */
};

/* What the end of the game leaves for the next round */
struct SAVE_POINT {
    s16 num[4];
};
struct FLAG_COPY {
    u32 flag[8];
} __attribute__((aligned(16)));

static void gameInit();
static void pointInit();
static void stageInit();
void roomInit();
static void gameMain();
static void clearInit();
static void ending();
static void option();
static void checkDie();
static void diedemo(void* arg);
static void roomJump();
static void workInit();

/* by LIT_TYPE */
static void (*light_move[])(cLight*) = {
    Light00_Move, Light01_Move, Light02_Move, Light03_Move, Light04_Move, Light05_Move,
    Light06_Move, Light07_Move, Light08_Move, Light00_Move, Light00_Move, Light00_Move,
    Light00_Move, Light00_Move, Light00_Move, Light00_Move, Light10_Move, NULL
};

static void (*game_func[])() = { gameInit, stageInit, roomInit, gameMain, roomJump, ending, option };

static u32 slow_rate = 3;
static int slow_reset = 1;
static float slow_speed = 0.6f;
static int continue_yes = 1;

static u32 ending_tpl;
static u32 stop_flag_old;
SAVE_DATA_HEAD* pSaveData;
cGameSave GameSave;
GAME_SYSTEM Game;
u8 pl_type_old;
static DIEDEMO_WORK diedemo_work;

static const AtEffInfo eat_eff_water = {
    1, 0, 0x3A, 0, 0x15, 0, 0x19, 0, 0xA, 0, 0x14, 0, 0x14, 0, 0x39, 0, 0x15
};
static const AtEffInfo eat_eff_blood = {
    0, 0xD6, 0, 0, 0xD, 0, 0xB, 0, 0xC, 0, 0x1F, 0, 0x1F, 0, 0x36, 0, 0xD
};
static const PlEffRoom pl_eff_room = { 1, 0x21, 1, 0x22, 1, 0x23, 1, 0x21, 1, 0x22, 1, 0x23 };

/* With STATUS_FLAG_64 most things only move in every third frame. */
inline bool isMoveFrame()
{
    if (STA_CK(STATUS_FLAG_64)) {
        return pG->field_0x8240[0] % slow_rate == 0;
    }
    return true;
}

inline bool isNotEasy() { return pSys->field_0x08 != 1; }

inline void setRank(int unit) { pG->rank = pG->point / unit; }

/* The doors that are open from the start */
void DoorFlagInit()
{
    Flg_on(pG->door_flag, 0x1E);
    Flg_on(pG->door_flag, 0x20);
    Flg_on(pG->door_flag, 0x22);
    Flg_on(pG->door_flag, 0x23);
    Flg_on(pG->door_flag, 0x25);
    Flg_on(pG->door_flag, 0x2C);
    Flg_on(pG->door_flag, 0x2D);
    Flg_on(pG->door_flag, 0x2E);
    Flg_on(pG->door_flag, 0x31);
    Flg_on(pG->door_flag, 0x34);
    Flg_on(pG->door_flag, 0x36);
    Flg_on(pG->door_flag, 0x3C);
    Flg_on(pG->door_flag, 0x41);
    Flg_on(pG->door_flag, 0x42);
    Flg_on(pG->door_flag, 0x46);
    Flg_on(pG->door_flag, 0x4B);
    Flg_on(pG->door_flag, 0x50);
    Flg_on(pG->door_flag, 0x51);
    Flg_on(pG->door_flag, 0x52);
    Flg_on(pG->door_flag, 0x39);
    Flg_on(pG->door_flag, 0x4D);
    Flg_on(pG->door_flag, 0x56);
    Flg_on(pG->door_flag, 0x57);
    Flg_on(pG->door_flag, 0x58);
    Flg_on(pG->door_flag, 0x61);
    Flg_on(pG->door_flag, 0x69);
    Flg_on(pG->door_flag, 0x6A);
    Flg_on(pG->door_flag, 0x6C);
    Flg_on(pG->door_flag, 0x71);
    Flg_on(pG->door_flag, 0x74);
    Flg_on(pG->door_flag, 0x78);
    Flg_on(pG->door_flag, 0x7A);
    Flg_on(pG->door_flag, 0x7B);
    Flg_on(pG->door_flag, 0x7D);
    Flg_on(pG->door_flag, 0x7F);
    Flg_on(pG->door_flag, 0x80);
}

void GameTask()
{
    u32 hour;
    u32 min;
    u32 sec;

    pG->r_no = GAME_INIT;
    pG->field_0x19 = 0;
    pG->field_0x1a = 0;
    pG->field_0x1b = 0;
    while (1) {
        GetGameTime(&hour, &min, &sec);
        eprintf(20, 16, 7, 0, "%d:%02d:%02d %08X", hour, min, sec, Joy[0].on);
        game_func[pG->r_no]();
        TaskSleep(1);
    }
}

static void gameInit()
{
    ClothInit();
    _GXColor color = (_GXColor){ 0, 0, 0, 0 };
    GXSetCopyClear(color, 0xFFFFFF);
    if (pG->field_0x7ec5 == 6) {
        SYS_ON(SYSTEM_FLAG_1A);
    } else {
        SYS_OFF(SYSTEM_FLAG_1A);
    }
    if (SYS_CK(SYSTEM_FLAG_01) || pG->field_0x7eea == 4) {
        Game.field_0x18 = (u32)mem_alloc(0x70000, NULL, 0, true, 13, 16);
    }
    if (pG->field_0x7ec9 == 0) {
        if (pG->field_0x7ec5 == 0) {
            pG->field_0x7ec5 = 3;
        }
    } else {
        if (pG->field_0x7ec5 == 0) {
            pG->field_0x7ec5 = 5;
        }
    }
    cMes.gameInit();
    SubScreenGameInit();
    Cckpt.gameInit();
    LightMgr.init(light_move);
    LightMgr.initPath(DataAdr(pG->field_0x50, 15));
    ScenarioInit();
    if (SYS_CK(SYSTEM_FLAG_12)) {
        ItemMgr.gameInit();
        SceAtInitSaveItem();
    }
    SYS_OFF(SYSTEM_FLAG_09);
    MerchantGameInit();
    PlayerInit();
    pG->sub_life = 600;
    pG->field_0x78 = 1.0f;
    InitGameTime();
    pG->field_0xb38c[0] = 4000;
    pG->field_0xb38c[1] = 4000;
    pG->field_0xb38c[2] = 4000;
    pG->field_0xb38c[3] = 4000;
    if (SYS_CK(SYSTEM_FLAG_17)) {
        pl_type_old = 0xFF;
        GameLoad();
    }
    nextRoomBgmCheck(pG->room_no);
    if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01) || SYS_CK(SYSTEM_FLAG_13)) {
        pG->field_0x7ec5 = 5;
    }
    pointInit();
    systemVISetBlack(0);
    pG->r_no = GAME_STAGE_INIT;
}

static void pointInit()
{
    if (SYS_CK(SYSTEM_FLAG_12) || pG->field_0xb3b0 == 3) {
        GamePointInit(0);
        DoorFlagInit();
    }
}

static void stageInit()
{
    if (pG->field_0x7ec5 >= 4) {
        pG->field_0x7ec9 = 1;
    } else {
        pG->field_0x7ec9 = 0;
    }
    if (pSys->field_0x08 == 0) {
        if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01) || SYS_CK(SYSTEM_FLAG_13)) {
            pG->field_0x7ec9 = 0;
        }
    }
    if (pG->field_0x7ec5 == 6) {
        pG->field_0x14 |= 0x80000000;
    }
    if (SYS_CK(SYSTEM_FLAG_0C) || SYS_CK(SYSTEM_FLAG_17)) {
        SYS_ON(SYSTEM_FLAG_18);
    } else {
        SYS_OFF(SYSTEM_FLAG_18);
    }
    if ((Flg_ck(pSys->field_0x04, 0) || Flg_ck(pSys->field_0x04, 12)) && !SYS_CK(SYSTEM_FLAG_00)
        && !SYS_CK(SYSTEM_FLAG_01) && !SYS_CK(SYSTEM_FLAG_13) && pG->room_no == 0x120
        && (SYS_CK(SYSTEM_FLAG_12) || pG->field_0xb3b0 == 3)) {
        DPF_OFF(DISP_FLAG_14);
        cMes.setLayout(0, MessageControl::LAYOUT_TYPE_0);
        if (Flg_ck(pSys->field_0x04, 12)) {
            cMes.MesSet(0xB6, 100, 336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->height - 1, 1, 0, 0, 4);
        } else {
            cMes.MesSet(0xA5, 100, 336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->height - 1, 1, 0, 0, 4);
        }
        int sel;
        while ((sel = cMes.getMes(0)->result) == 0) {
            TaskSleep(1);
        }
        SndCall(0, 4, NULL, 0, 0, NULL);
        if (Flg_ck(pSys->field_0x04, 12)) {
            switch (sel) {
            case 1:
            default:
                pG->field_0x7eed = 1;
                break;
            case 2:
                pG->field_0x7eed = 2;
                break;
            case 3:
                pG->field_0x7eed = 0;
                break;
            }
            pG->field_0x14 |= 0x40000000;
            pG->field_0x14 |= 0x20000000;
        } else {
            switch (sel) {
            case 1:
            default:
                pG->field_0x7eed = 1;
                break;
            case 2:
                pG->field_0x7eed = 0;
                break;
            }
            pG->field_0x14 |= 0x40000000;
        }
        PlSetCostume();
        TaskSleep(1);
    }
    SetGameTime();
    if (!STA_CK(STATUS_FLAG_60) && !SYS_CK(SYSTEM_FLAG_17)) {
        GameSave.save(pSaveData, -1);
    }
    StageSet();
    pG->r_no = GAME_ROOM_INIT;
}

/* FAKE: roomInit makes these copies by its calls, in this order */
template bool cManager<cModelInfo>::roomInit();
template bool cManager<cModelInfo>::arrayFree();
template bool cManager<cModelInfo>::arrayAlloc(u32);
template bool cManager<cParts>::roomInit();
template bool cManager<cParts>::arrayFree();
template bool cManager<cParts>::arrayAlloc(u32);
template bool cManager<cEm>::roomInit();
template bool cManager<cObj>::roomInit();
template bool cManager<cObj>::arrayFree();
template bool cManager<cObj>::arrayAlloc(u32);
template bool cManager<cCtrl>::roomInit();
template bool cManager<cCtrl>::arrayFree();
template bool cManager<cCtrl>::arrayAlloc(u32);
template bool cManager<cLight>::arrayFree();
template bool cManager<cLight>::arrayAlloc(u32);
template bool cManager<cDmg>::roomInit();
template bool cManager<cDmg>::arrayFree();
template bool cManager<cDmg>::arrayAlloc(u32);
template bool cManager<cSat>::roomInit();
template bool cManager<cSat>::arrayFree();
template bool cManager<cSat>::arrayAlloc(u32);
template bool cManager<Event>::roomInit();
template bool cManager<Event>::arrayFree();
template bool cManager<Event>::arrayAlloc(u32);
template cEm* cManager<cEm>::create(u32, u32);

INCLUDE_ASM(roomInit__Fv);

static void gameMain()
{
    STA_OFF(STATUS_FLAG_43);
    UpdateNearClipDist();
    GameAddPoint(LVADD_0);
    pG->field_0x7e80.x = 0.0f;
    pG->field_0x7e80.y = 0.0f;
    pG->field_0x7e80.z = 0.0f;
    checkDie();
    SceAtCheck();
    ActBtn.move();
    if (!SPF_CK(STOP_FLAG_08)) {
        ScenarioMove();
    }
    if (STA_CK(STATUS_FLAG_64)) {
        pPL->setSlow(slow_speed);
        slow_reset = 1;
    } else {
        if (slow_reset == 1) {
            pPL->setSlow(1.0f);
        }
        slow_reset = 0;
    }
    if (isMoveFrame()) {
        EmMgr.move();
        EmListWaitDelete();
        STA_OFF(STATUS_FLAG_22);
    }
    if (!SPF_CK(STOP_FLAG_03) && pPL->be_flag & 0x20 && (!STA_CK(STATUS_FLAG_23) || pPL->be_flag & 0x800)) {
        pPL->move();
    }
    if (isMoveFrame()) {
        if (!SPF_CK(STOP_FLAG_05)) {
            ObjMgr.move();
            ScrMgr.move();
        }
        if (!SPF_CK(STOP_FLAG_06)) {
            CtrlMgr.move();
        }
    }
    CameraMove();
    if (isMoveFrame()) {
        if (!SPF_CK(STOP_FLAG_04)) {
            EffAreaUpdate();
            EffClearToolState();
            EspgenMove();
            EspMove();
            EspGenLoopMove();
            EffCallToolStateCallBack();
        }
        if (!SPF_CK(STOP_FLAG_07)) {
            LightMgr.move();
        }
        DmgMgr.move();
        SatMgr.dieCheck();
        EatMgr.dieCheck();
    }
    LightAreaUpdate();
    Cckpt.move();
    SubScreenCall();
    if (Key.trg & 0x2000 && OptionOpenCheck() == 1) {
        Game.r_no_old = *(u32*)&pG->r_no;
        pG->r_no = GAME_OPTION;
        pG->field_0x19 = 0;
        pG->field_0x1a = 0;
        pG->field_0x1b = 0;
    }
    if (SYS_CK(SYSTEM_FLAG_1C) || pG->field_0xb3b8 == 0) {
        DBG_OFF(DEBUG_FLAG_72);
    }
}

void GameLoad()
{
    GameSave.load(pSaveData);
    STA_OFF(STATUS_FLAG_74);
    pG->field_0x7ef0 = 1;
    SYS_ON(SYSTEM_FLAG_17);
    SYS_OFF(SYSTEM_FLAG_0C);
    SYS_OFF(SYSTEM_FLAG_19);
    if (pG->field_0x7ec5 == 6) {
        SYS_ON(SYSTEM_FLAG_1A);
    } else {
        SYS_OFF(SYSTEM_FLAG_1A);
    }
    pG->next_room_no = pG->room_no;
    pG->field_0x22 = pG->field_0x7ed0;
}

/* no_count: the player did not die, it is only started again */
void GameContinue(bool no_count)
{
    u16 cnt = pG->continue_cnt;
    u16 cnt_all = pG->continue_cnt_all;
    u16 cnt_room = pG->field_0x7ec6;
    u32 time = pG->game_time;

    GameSave.load(pSaveData);
    STA_OFF(STATUS_FLAG_74);
    if (pG->field_0xb3b0 == -1) {
        SYS_ON(SYSTEM_FLAG_0C);
    } else {
        SYS_ON(SYSTEM_FLAG_17);
    }
    if (!no_count) {
        pG->field_0x7ec6 = cnt_room + 1;
        pG->continue_cnt = cnt + 1;
        pG->continue_cnt_all = cnt_all + 1;
        if (pG->field_0x7ec6 > 999) {
            pG->field_0x7ec6 = 999;
        }
        if (pG->continue_cnt > 999) {
            pG->continue_cnt = 999;
        }
        if (pG->continue_cnt_all > 999) {
            pG->continue_cnt_all = 999;
        }
    }
    pG->game_time = time;
    PlSetCostume();
    pG->next_pos = pG->start_pos;
    pG->next_ang = pG->start_ang;
    pG->next_room_no = pG->room_no;
    pG->field_0x22 = pG->field_0x7ed0;
    pG->r_no = GAME_ROOM_JUMP;
    pG->field_0x19 = 0;
    pG->field_0x1a = 0;
    pG->field_0x1b = 0;
    ItemMgr.roomInit();
}

/* A new round after the end of the game: only a few things stay. */
static void clearInit()
{
    u16 field_0x7ebc = pG->field_0x7ebc;
    s32 money = pG->money;
    u8 field_0x7ec9 = pG->field_0x7ec9;
    u8 level = pG->field_0x7ec5;
    s32 no = pG->field_0xb3b0;
    SAVE_POINT point = *(SAVE_POINT*)pG->field_0xb38c;
    Vec pos; /* not used */
    u8 pl[0x70];
    memcpy(pl, &pG->pl_life, sizeof(pl));
    FLAG_COPY scenario = *(FLAG_COPY*)pG->scenario_flag;

    memset(pG->field_0x7eb0, 0, sizeof(SAVE_GLOBAL));
    *(SAVE_POINT*)pG->field_0xb38c = point;
    memcpy(&pG->pl_life, pl, sizeof(pl));
    if (Flg_ck(scenario.flag, SCENARIO_FLAG_3C)) {
        SCF_ON(SCENARIO_FLAG_3C);
    }
    if (Flg_ck(scenario.flag, SCENARIO_FLAG_3D)) {
        SCF_ON(SCENARIO_FLAG_3D);
    }
    if (Flg_ck(scenario.flag, SCENARIO_FLAG_3E)) {
        SCF_ON(SCENARIO_FLAG_3E);
    }
    if (Flg_ck(scenario.flag, SCENARIO_FLAG_3F)) {
        SCF_ON(SCENARIO_FLAG_3F);
    }
    pG->field_0x7ebc = field_0x7ebc;
    pG->money = money;
    pG->field_0x7ec9 = field_0x7ec9;
    pG->field_0x7ec5 = level;
    pG->field_0xb3b0 = no;
    pG->pl_life = pG->pl_life_max;
    pG->sub_life = pG->sub_life_max;
    InitGameTime();
    pointInit();
}

int cGameSave::load(SAVE_DATA_HEAD* head)
{
    if (head->base == 0) {
        return 0;
    }
    checkAddr(head);
    ClearOldWepId();
    *(SAVE_GLOBAL*)pG->field_0x7eb0 = *head->global;
    if (pG->stage == 5) {
        SYS_ON(SYSTEM_FLAG_13);
    } else {
        SYS_OFF(SYSTEM_FLAG_13);
    }
    if (pG->field_0x7ec5 == 6) {
        SYS_ON(SYSTEM_FLAG_1A);
    } else {
        SYS_OFF(SYSTEM_FLAG_1A);
    }
    if (pG->field_0xb3b0 == 3) {
        clearInit();
        RoomData.clear(head->room);
        SndBgmTblInit();
        MerchantDataLoad(head->merchant);
        ItemMgr.load(head->item);
        ItemMgr.dumpType(7);
        if (SYS_CK(SYSTEM_FLAG_13)) {
            pG->room_no = 0x500;
            pG->field_0x7ed1 = 0;
            pG->field_0x7ed0 = 0;
            pG->start_pos.x = 26161.0f;
            pG->start_pos.y = 1111.0f;
            pG->start_pos.z = 1115.0f;
            pG->start_ang = -1.82f;
            pG->field_0x7ebf = 20;
        } else {
            pG->room_no = 0x120;
        }
    } else {
        RoomData.load(head->room);
        SscrnDataLoad(head->sscrn);
        MerchantDataLoad(head->merchant);
        ItemMgr.load(head->item);
    }
    PlSetCostume();
    return 1;
}

int cGameSave::save(SAVE_DATA_HEAD* head, int no)
{
    if (head->base == 0) {
        return 0;
    }
    checkAddr(head);
    if (pG->r_no == GAME_MAIN) {
        pG->start_pos = pPL->pos;
        pG->start_ang = pPL->ang.y;
    }
    pG->field_0xb3b0 = no;
    *head->global = *(SAVE_GLOBAL*)pG->field_0x7eb0;
    RoomData.save(head->room);
    SscrnDataSave(head->sscrn);
    MerchantDataSave(head->merchant);
    ItemMgr.save(head->item);
    return 1;
}

/* The block may have been moved since its addresses were set. */
void cGameSave::checkAddr(SAVE_DATA_HEAD* head)
{
    if (head->base && head->base != (u32)head) {
        calcOffset(head, head->base);
        calcAddr(head);
    }
}

void cGameSave::calcOffset(SAVE_DATA_HEAD* head, u32 base)
{
    if (head->base) {
        if (base == 0) {
            base = (u32)head;
        }
        u32 adr;
        head->base = 0;
        adr = (u32)head->global;
        head->global = (SAVE_GLOBAL*)(adr - base);
        adr = (u32)head->room;
        head->room = (ROOM_SAVE_HEAD*)(adr - base);
        adr = (u32)head->sscrn;
        head->sscrn = (SSCRN_SAVE_DATA*)(adr - base);
        adr = (u32)head->merchant;
        head->merchant = (MERCHANT_DATA*)(adr - base);
        adr = (u32)head->item;
        head->item = (_ITEM_SAVE_DATA*)(adr - base);
    }
}

void cGameSave::calcAddr(SAVE_DATA_HEAD* head)
{
    if (head->base == 0) {
        u32 offset;
        head->base = (u32)head;
        offset = (u32)head->global;
        head->global = (SAVE_GLOBAL*)((u32)head + offset);
        offset = (u32)head->room;
        head->room = (ROOM_SAVE_HEAD*)((u32)head + offset);
        offset = (u32)head->sscrn;
        head->sscrn = (SSCRN_SAVE_DATA*)((u32)head + offset);
        offset = (u32)head->merchant;
        head->merchant = (MERCHANT_DATA*)((u32)head + offset);
        offset = (u32)head->item;
        head->item = (_ITEM_SAVE_DATA*)((u32)head + offset);
    }
}

inline u32 align32(u32 size) { return (size + 0x1F) & ~0x1F; }

SAVE_DATA_HEAD* cGameSave::alloc()
{
    u32 room_size = align32(RoomData.save_num * sizeof(ROOM_SAVE) + sizeof(ROOM_SAVE_HEAD));
    u32 sscrn_size = align32(SscrnDataSize());
    u32 merchant_size = align32(MerchantDataSize());
    u32 item_size = align32(ItemMgr.saveDataSize());
    u32 global = align32(sizeof(SAVE_DATA_HEAD));
    u32 room = global + align32(sizeof(SAVE_GLOBAL));
    u32 sscrn = room + room_size;
    u32 merchant = sscrn + sscrn_size;
    u32 item = merchant + merchant_size;
    u32 size = item + item_size;
    SAVE_DATA_HEAD* head = (SAVE_DATA_HEAD*)mem_calloc(size, NULL, 0, true, 13, 16);

    head->global = (SAVE_GLOBAL*)global;
    head->room = (ROOM_SAVE_HEAD*)room;
    head->sscrn = (SSCRN_SAVE_DATA*)sscrn;
    head->merchant = (MERCHANT_DATA*)merchant;
    head->item = (_ITEM_SAVE_DATA*)item;
    head->size = size;
    head->base = 0;
    calcAddr(head);
    return head;
}

static void ending()
{
    switch (pG->field_0x19) {
    case 0: {
        workInit();
        pG->disp_flag[0] = 0xFFFFFFFF;
        int id = DvdReadN("Etc/Ending.tpl", 0, 0, 0, 0, 5, SOURCE_FILE, 1954);
        Dvd.ReadCheck(id, NULL, NULL, &ending_tpl);
        FadeIn(0, 30);
        pG->field_0x19++;
        break;
    }
    case 1:
        DrawTpl(ending_tpl, 0, 0, 512, 448);
        if (Key.trg & 0x80000000) {
            SYS_ON(SYSTEM_FLAG_05);
        }
        break;
    }
}

static void option()
{
    switch (pG->field_0x19) {
    case 0:
        SetGameTime();
        DC.active = false;
        stop_flag_old = pG->stop_flag[0];
        pl_type_old = pG->field_0x7eea;
        pG->stop_flag[0] = 0xFFFFFFFF;
        SPF_OFF(STOP_FLAG_00);
        SPF_OFF(STOP_FLAG_19);
        OptScrn.init(0);
        SndSePauseAll(1);
        pG->field_0x19++;
    case 1:
        if (OptScrn.move()) {
            InitGameTime();
            pG->field_0x19++;
        }
        break;
    case 2:
        pG->stop_flag[0] = stop_flag_old;
        OptScrn.quit();
        SndSePauseAll(0);
        DC.active = true;
        *(u32*)&pG->r_no = Game.r_no_old;
        break;
    }
}

void DiedemoExec(int wait, u32 type)
{
    if (STA_CK(STATUS_FLAG_0B)) {
        return;
    }
    diedemo_work.type = type;
    diedemo_work.wait = wait;
    if (pG->room_no == 0x206) {
        if (pSUB || pSUB2) {
            if (pG->sub_life <= 0) {
                SndBlkStop(6);
            }
        }
    }
    pPL->dmg_info.set(pPL->dmg_info.flag, 0x80);
    if (pSUB) {
        pSUB->dmg_info.set(pSUB->dmg_info.flag, 0x80);
    }
    STA_ON(STATUS_FLAG_0B);
    KeyStop(0x540EFCF1000);
    SPF_ON(STOP_FLAG_09);
    SPF_ON(STOP_FLAG_17);
    IdSys.kill(0xFF, (ID_CLASS)0x20);
    Cckpt.stopCountDown();
    PlEndCamera();
    cMes.DeleteAll();
    TaskKill(1);
    TaskExec(1, (void*)diedemo, &diedemo_work);
}

static void checkDie()
{
    if (pSUB || pSUB2) {
        if (pG->sub_life <= 0) {
            DiedemoExec(90, 0);
        }
    }
    if (pG->pl_life <= 0) {
        if (SYS_CK(SYSTEM_FLAG_00)) {
            DiedemoExec(90, 2);
        } else {
            DiedemoExec(90, 0);
        }
    }
}

static void diedemo(void* arg)
{
    DIEDEMO_WORK* wk = (DIEDEMO_WORK*)arg;
    u32 step = 0;
    int wait = 0;
    int frame = 0;
    int cnt = 0;

    while (1) {
        switch (step) {
        case 0:
            if (frame >= wk->wait) {
                step = 1;
            }
            break;
        case 1: {
            IdTexDataLoad(DataAdr(pG->field_0x54, 4), (TEX_OWNER)10);
            IdSys.kill(0xFF, (ID_CLASS)0x21);
            int type = wk->type;
            if (type == 0) {
                type = 1;
                if (pSUB) {
                    if (pG->pl_life) {
                        type = 2;
                    }
                }
            }
            switch (type) {
            case 1:
                IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->field_0x54, 5), 0xFF, (ID_CLASS)0x2D, 13, 6, 0);
                break;
            case 2:
                IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->field_0x54, 7), 0xFF, (ID_CLASS)0x2D, 13, 6, 0);
                break;
            }
            if (STA_CK(STATUS_FLAG_67)) {
                IdSys.unitPtr(0, (ID_CLASS)0x2D)->field_0x00 |= 8;
                FadeIn(2, 1);
            } else {
                IdSys.unitPtr(0, (ID_CLASS)0x2D)->field_0x00 &= ~8;
            }
            SndAllFadeOutDead();
            SndStrReq(0, 0, 0x80000003, 0, 0, 0.0f);
            step = 2;
        }
        case 2:
            if (frame >= wk->wait + 270 || Key.trg & 0x80000000) {
                SndSeStopDoor();
                IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->field_0x54, 6), 0xFF, (ID_CLASS)0x2E, 13, 5, 0);
                IdSys.beMove(IdSys.unitPtr(0x30, (ID_CLASS)0x2E), false);
                IdSys.beMove(IdSys.unitPtr(0x40, (ID_CLASS)0x2E), false);
                IdSys.unitPtr(0, (ID_CLASS)0x2E)->field_0x00 |= 8;
                IdSys.unitPtr(1, (ID_CLASS)0x2E)->field_0x00 &= ~8;
                pG->stop_flag[0] = 0xFFFFFFFF;
                SPF_OFF(STOP_FLAG_19);
                continue_yes = 1;
                cnt = 0;
                step = 3;
            }
            break;
        case 3:
            cnt++;
            if (cnt >= 15) {
                step = 4;
            }
            break;
        case 4:
            if (Key.trg & 0x80000000) {
                if (continue_yes) {
                    step = 6;
                } else {
                    cMes.MesSet(0xA2, 100, 336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->height - 1, 0x51, 0, 0, 4);
                    cMes.getMes(0)->sel_no = 1;
                    step = 5;
                }
            } else {
                int old = continue_yes;
                if (Key.trg & 0x8000000) {
                    continue_yes = 1;
                }
                if (Key.trg & 0x4000000) {
                    continue_yes = 0;
                }
                if (old != continue_yes) {
                    IdSys.unitPtr(0, (ID_CLASS)0x2E)->field_0xaa = 0;
                    IdSys.unitPtr(1, (ID_CLASS)0x2E)->field_0xaa = 0;
                    SndCall(0, 6, NULL, 0, 0, NULL);
                }
                if (continue_yes) {
                    IdSys.unitPtr(0, (ID_CLASS)0x2E)->field_0x00 |= 8;
                    IdSys.unitPtr(1, (ID_CLASS)0x2E)->field_0x00 &= ~8;
                } else {
                    IdSys.unitPtr(0, (ID_CLASS)0x2E)->field_0x00 &= ~8;
                    IdSys.unitPtr(1, (ID_CLASS)0x2E)->field_0x00 |= 8;
                }
            }
            break;
        case 5: {
            int sel = cMes.mes[0].result;
            if (sel == 0) {
                break;
            }
            cMes.Delete(0);
            if (sel == 1) {
                continue_yes = 0;
            } else {
                continue_yes = 1;
            }
        }
        case 6: {
            u8 no;
            if (continue_yes) {
                wait = 177;
                no = 0x40;
                SndCall(0, 8, NULL, 0, 0, NULL);
            } else {
                wait = 120;
                no = 0x30;
                SndCall(0, 5, NULL, 0, 0, NULL);
            }
            IdSys.beMove(IdSys.unitPtr(no, (ID_CLASS)0x2E), true);
            DPF_ON(DISP_FLAG_01);
            DPF_ON(DISP_FLAG_03);
            step = 7;
            break;
        }
        case 7:
            wait--;
            if (wait <= 0) {
                CamCtrl.endScope();
                step = 8;
            }
            break;
        case 8:
            if (continue_yes) {
                pl_type_old = pG->field_0x7eea;
                GameContinue(false);
                GameAddPoint(LVADD_1);
            } else {
                SYS_ON(SYSTEM_FLAG_05);
            }
            TaskExit();
            break;
        }
        frame++;
        TaskSleep(1);
    }
}

static void roomJump()
{
    SndSeStopDoor();
    SYS_ON(SYSTEM_FLAG_07);
    pG->stop_flag[0] = 0xFFFFFFFF;
    KeyStop(0x540EFCF1000);
    TaskSleep(1);
    if (!SYS_CK(SYSTEM_FLAG_0C) && !SYS_CK(SYSTEM_FLAG_17)) {
        DoorSeCall(0);
    }
    nextRoomBgmPreCheck(pG->next_room_no);
    if (DBG_CK(DEBUG_FLAG_40)) {
        FadeOut(0, 0);
        TaskSleep(1);
    } else if (SYS_CK(SYSTEM_FLAG_0C) || SYS_CK(SYSTEM_FLAG_17)) {
        FadeOut(0, 0);
    } else {
        if (SYS_CK(SYSTEM_FLAG_15)) {
            SYS_OFF(SYSTEM_FLAG_15);
            SceSys.field_0x75 = 2;
        }
        switch (SceSys.field_0x75) {
        case 0:
        default:
            Filter09GetEFB();
            Filter09SetbUse(1, 1);
            FadeOut(0, 120);
            break;
        case 1:
            FadeOut(0, 15);
            while (Fade[0].flag & FADE_ON) {
                TaskSleep(1);
            }
            break;
        case 2:
            FadeOut(0, 0);
            break;
        }
    }
    if (!SYS_CK(SYSTEM_FLAG_0C) && !SYS_CK(SYSTEM_FLAG_17)) {
        if (SceSys.jump_func2) {
            SceSys.jump_func2(SceSys.jump_arg2);
            SceSys.jump_func2 = NULL;
        }
        if (SceSys.jump_func) {
            SceSys.jump_func(SceSys.jump_arg);
            SceSys.jump_func = NULL;
        }
    }
    EmReadInit();
    TaskSleep(1);
    pG->disp_flag[0] = 0xFFFFFFFF;
    TaskSleep(2);
    SYS_ON(SYSTEM_FLAG_0B);
    TaskSleep(2);
    DC.initDataUnit();
    Dvd.ReadCancelAll();
    Aram.DmaCancelAll();
    OTW::OtReset();
    SndNextRoomInit();
    pG->start_pos = pG->next_pos;
    pG->start_ang = pG->next_ang;
    pG->room_no = pG->next_room_no;
    pG->field_0x7ed0 = pG->field_0x22;
    if (!DBG_CK(DEBUG_FLAG_40) && !SYS_CK(SYSTEM_FLAG_0C)) {
        pG->field_0x7ed1 = 0;
    }
    pG->r_no = GAME_STAGE_INIT;
    pG->field_0x19 = 0;
    pG->field_0x1a = 0;
    pG->field_0x1b = 0;
    if (SYS_CK(SYSTEM_FLAG_17)) {
        if (pl_type_old != 0xFF && pG->field_0x7eea != pl_type_old) {
            SubScreenAramRead(0);
        }
    }
}

/* Clears what belongs to one room. With SYSTEM_FLAG_0A a part of the memory is kept in the sound memory meanwhile. */
static void workInit()
{
    if (SYS_CK(SYSTEM_FLAG_0A)) {
        MemReplaceHeap(3, 4);
        MemorySwap((void*)EVENT_HEAP, (void*)ARAM_FREE_BASE, EVENT_HEAP_SIZE);
        memset((void*)EVENT_HEAP, 0, EVENT_HEAP_SIZE);
        MemCreateHeap(10, (void*)EVENT_HEAP, (void*)(EVENT_HEAP + EVENT_HEAP_SIZE));
        MemSetCurrentHeap(10);
    } else {
        if (SYS_CK(SYSTEM_FLAG_09)) {
            MemDestroyHeap(10);
            MemorySwap((void*)EVENT_HEAP, (void*)ARAM_FREE_BASE, EVENT_HEAP_SIZE);
        } else {
            MemReplaceHeap(3, 4);
        }
        MemSetCurrentHeap(4);
    }
    memset(pG->field_0x1c0, 0, 0x7CB4);
    pG->debug_flag[0] = 0;
    pG->debug_flag[1] = 0;
    pG->status_flag[0] = 0;
    pG->status_flag[1] = 0;
    pG->status_flag[2] = 0;
    if (DBG_CK(DEBUG_FLAG_6F)) {
        DBG_ON(DEBUG_FLAG_00);
        SPF_ON(STOP_FLAG_08);
        SPF_ON(STOP_FLAG_02);
    }
}

void GamePointInit(u32 type)
{
    switch (type) {
    case 0:
    default:
        switch (pG->field_0x7ec5) {
        case 1:
        case 5:
        default:
            if (isNotEasy()) {
                pG->point = 3500;
            } else {
                pG->point = 5500;
            }
            break;
        case 6:
            pG->point = 10999;
            break;
        case 3:
            pG->point = 4500;
            break;
        }
        break;
    case 1:
        if (isNotEasy()) {
            pG->point = 4500;
        } else {
            pG->point = 6500;
        }
        break;
    case 2:
        switch (pG->room_no) {
        case 0x400:
        case 0x401:
        default:
            pG->point = 5500;
            break;
        case 0x402:
            pG->point = 5500;
            break;
        case 0x403:
        case 0x404:
            pG->point = 4500;
            break;
        }
        break;
    }
    GameAddPoint(LVADD_0);
}

/* The better the player does, the harder the game becomes. */
void GameAddPoint(LVADD type)
{
    int add;

    switch (type) {
    case LVADD_0:
    default:
        add = 0;
        break;
    case LVADD_1:
        add = -1200;
        break;
    case LVADD_2:
        add = -400;
        break;
    case LVADD_3:
        add = -500;
        break;
    case LVADD_4:
        add = -5;
        break;
    case LVADD_6:
        add = -25;
        break;
    case LVADD_7:
        add = -50;
        break;
    case LVADD_5:
    case LVADD_8:
        add = -1;
        break;
    case LVADD_9:
    case LVADD_11:
        add = 50;
        break;
    case LVADD_12:
        add = 2;
        break;
    case LVADD_13:
        add = 75;
        break;
    case LVADD_10:
    case LVADD_14:
        add = 1;
        break;
    }

    float up[] = { 1.5f, 1.4f, 1.3f, 1.2f, 1.1f, 1.0f, 0.9f, 0.8f, 0.7f, 0.6f, 0.5f };
    float down[] = { 0.75f, 0.8f, 0.85f, 0.9f, 0.95f, 1.0f, 1.1f, 1.2f, 1.3f, 1.5f, 2.0f };

    if (type != LVADD_0) {
        if (type != LVADD_14) {
            int unit = 1000;
            u8 rank = pG->point / unit;
            if (rank > 10) {
                rank = 10;
            }
            float rate;
            if (add > 0) {
                rate = up[rank];
            } else {
                rate = down[rank];
            }
            if (pG->field_0x7ec5 == 3) {
                if (add > 0) {
                    rate *= 2.5f;
                } else {
                    rate *= 1.5f;
                }
            }
            if (add > 0) {
                add = (int)((add + 0.5f) * rate);
            } else {
                add = (int)((add - 0.5f) * rate);
            }
        }
        pG->point += add;
    }
    if (pG->point >= 11000) {
        pG->point = 10999;
    }
    if (pG->point < 0) {
        pG->point = 0;
    }
    if (SYS_CK(SYSTEM_FLAG_00)) {
        if (isNotEasy()) {
            pG->point = 4500;
            if (pG->room_no == 0x40E) {
                pG->point = 6500;
            }
        } else {
            pG->point = 6500;
        }
    }
    if (SYS_CK(SYSTEM_FLAG_1A)) {
        pG->point = 10999;
    }
    if (pG->field_0x04) {
        pG->point = 10999;
    }
    if (pG->field_0x7ec5 != 3) {
        if (pG->point < 1000) {
            pG->point = 1000;
        }
    }

    if (SYS_CK(SYSTEM_FLAG_01) || SYS_CK(SYSTEM_FLAG_00)) {
        switch (pG->room_no) {
        case 0x400:
        case 0x401:
            if (isNotEasy()) {
                pG->point = 5500;
            }
            break;
        case 0x402:
            pG->point = 5500;
            break;
        case 0x403:
        case 0x404:
            pG->point = 4500;
            break;
        }
        setRank(1000);
    } else {
        switch (pG->field_0x7ec5) {
        case 1:
        case 5:
        default:
            setRank(1000);
            break;
        case 6:
            pG->rank = 10;
            break;
        case 3:
            setRank(1834);
            break;
        }
    }
}

void GamePointBossReset()
{
    if (!SYS_CK(SYSTEM_FLAG_00) && !SYS_CK(SYSTEM_FLAG_01) && !SYS_CK(SYSTEM_FLAG_18) && pG->field_0x7ec5 != 3) {
        if (pG->point < 5500) {
            pG->point = 5500;
        }
        pSaveData->global->point = pG->point;
    }
}

void primInit()
{
    pG->field_0x7e00 = 0;
}

void primFree()
{
    Mem_free((void*)pG->field_0x7e00);
    pG->field_0x7e00 = 0;
}
