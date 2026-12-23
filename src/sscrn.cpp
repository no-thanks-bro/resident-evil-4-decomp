#include "fade_white.h"
#include "noname.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "cockpit.h"
#include "datactrl.h"
#include "dvd.h"
#include "em.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "map_obj.h"
#include "math.h"
#include "mercenaries.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2os.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2vif1.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "ss_term.h"
#include "sscrn.h"
#include "ssprim.h"
#include "view.h"

#define ID_R22C_RELOAD ((ID_CLASS)0x2C)      /* of the shooting range */

#define SOURCE_FILE "D:/ps2/Bio4/Prog/sscrn.cpp"
#define SS_DATA_ADR 0xDF0800  /* the pictures of the screens */
#define SS_PRIM_ADR 0xC3F800  /* the primitives of the screens */

int data_read = 0;
int data_read_exec = 0;
int data_read_cancel = 0;

/* The numbers of the files, by language. */
u32 ss_cmmn_dat[] = { 0x8EC, 0x56B, 0x56B, 0x695, 0x63A, 0x5C6, 0x6F0, 0x56B, 0x56B };
u32 ss_pzzl_dat[] = { 0x8F0, 0x56F, 0x56F, 0x699, 0x63E, 0x5CA, 0x6F4, 0x56F, 0x56F };
u32 omk_pzzl_dat[] = { 0x8E3, 0x562, 0x562, 0x68C, 0x631, 0x5BD, 0x6E7, 0x562, 0x562 };

SUB_SCREEN SubScreenWk;
IDSystem IdSub;
IDSystem IdNum;
SsPrim ssPrim;
int g_r22c_disp;
int g_r22c_time;
ID_UNIT* g_p_num[64];

int subscreenMapNo();
u16 subscreenRoomNo(u16);
void subscreenClose();

int SscrnDataSize() { return sizeof(SSCRN_SAVE_DATA); }

void SscrnDataSave(SSCRN_SAVE_DATA* data)
{
    *data = SubScreenWk.save;
}

void SscrnDataLoad(SSCRN_SAVE_DATA* data)
{
    SubScreenWk.save = *data;
}

void SubScreenAramRead(u8 wait)
{
    SUB_SCREEN* wk = &SubScreenWk;
    u32 mram_size;
    u32 aram_size;
    u32 sync = wait == 0;
    int id;

    wk->data_size = 0;
    data_read_cancel = 0;
    id = DvdRead(ss_cmmn_dat[pSys->language], SS_DATA_ADR, 0, 0, 0, sync, SOURCE_FILE, 0xE8);
    wk->cmmn_ofs = wk->data_size;
    while (Dvd.ReadCheck(id, &mram_size, &aram_size, NULL) != 1) {
        TaskSleep(1);
        if (data_read_cancel || TaskStatus(3)) {
            Dvd.ReadCancel(id, 0x40);
            data_read_exec = 0;
            data_read_cancel = 0;
            TaskExit();
        }
    }
    wk->data_size += (mram_size + 0x1F) & ~0x1F;

    switch (pG->pl_type) {
    case 0:
    case 1:
        id = DvdRead(ss_pzzl_dat[pSys->language], wk->data_size + SS_DATA_ADR, 0, 0, 0, sync,
            SOURCE_FILE, 0x116);
        break;
    default:
        id = DvdRead(omk_pzzl_dat[pSys->language], wk->data_size + SS_DATA_ADR, 0, 0, 0, sync,
            SOURCE_FILE, 0x119);
        break;
    }
    wk->pzzl_ofs = wk->data_size;
    while (Dvd.ReadCheck(id, &mram_size, &aram_size, NULL) != 1) {
        TaskSleep(1);
        if (data_read_cancel || TaskStatus(3)) {
            Dvd.ReadCancel(id, 0x40);
            data_read_exec = 0;
            data_read_cancel = 0;
            TaskExit();
        }
    }
    wk->data_size += (mram_size + 0x1F) & ~0x1F;
    data_read = 0;
    data_read_exec = 0;
}

void SubScreenDllRead()
{
    SUB_SCREEN* wk = &SubScreenWk;
    u32 mram_size;
    u32 aram_size;
    int id = DvdRead(0x174, 0, 0, 0, 0, 9, SOURCE_FILE, 0x177);

    Dvd.ReadCheck(id, &mram_size, &aram_size, &wk->dll);
    DLL_Link((OSModuleHeader*)wk->dll, (void*)wk->dll);
}

/* The folder of the language in the path of the data. */
void sscrnSetLanguage(SUB_SCREEN* wk, u8 language)
{
    char* p = strchr(wk->path, '/') + 1;

    switch (language) {
    case 0:
        strncpy(p, "jpn", 3);
        break;
    case 1:
        strncpy(p, "eng", 3);
        break;
    case 2:
        strncpy(p, "eng", 3);
        break;
    case 3:
        strncpy(p, "ger", 3);
        break;
    case 4:
        strncpy(p, "fra", 3);
        break;
    case 5:
        strncpy(p, "esp", 3);
        break;
    case 6:
        strncpy(p, "ita", 3);
        break;
    default:
        strncpy(p, "jpn", 3);
        break;
    }
}

void sscrnDataFilename(SUB_SCREEN* wk, const char* name)
{
    strcpy(strrchr(wk->path, '/') + 1, name);
}

void SubScreenGameInit()
{
    SUB_SCREEN* wk = &SubScreenWk;

    strcpy(wk->path, "SS/___/");
    sscrnSetLanguage(wk, pSys->language);
    wk->field_0x248 = 0;
    SubScreenAramRead(0);
    SubScreenDllRead();
    wk->new_case_size = 0;
    wk->case_size = 0;
    wk->save.mark_hidden = 0;
    memset(pG->field_0xb344, 0, 0x44);
    pG->ope_mdt_no = 0x18;
    SubScreenRoomInit();
}

void SubScreenRoomInit()
{
    SUB_SCREEN* wk = &SubScreenWk;

    wk->open_flag = 0;
    wk->attr = 0;
    wk->exit_flag = 0;
    wk->wait_time = 0;
    if (ItemMgr.search(ITEM_ATTACHE_CASE_S)) {
        wk->case_size = 0;
    }
    if (ItemMgr.search(ITEM_ATTACHE_CASE_M)) {
        wk->case_size = 1;
    }
    if (ItemMgr.search(ITEM_ATTACHE_CASE_L)) {
        wk->case_size = 2;
    }
    if (ItemMgr.search(ITEM_ATTACHE_CASE_XL)) {
        wk->case_size = 3;
    }
    wk->new_case_size = wk->case_size;
    if (pG->pl_type == 1) {
        wk->new_case_size = 0;
        wk->case_size = 0;
    }
    STA_ON(STATUS_FLAG_06);
    STA_OFF(STATUS_FLAG_0D);
    STA_OFF(STATUS_FLAG_45);
    MapMgr.roomInit();
}

void SubScreenWait(int time)
{
    SubScreenWk.wait_time = time;
}

void SubScreenWait2(int time)
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (wk->wait_time < time) {
        wk->wait_time = time;
    }
}

/* Looks every frame whether a screen is to be opened. */
void SubScreenCall()
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (pG->pl_life <= 0) {
        return;
    }
    if (pSUB && pSUB->id == 3 && pG->sub_life <= 0) {
        return;
    }
    if (!STA_CK(STATUS_FLAG_06)) {
        return;
    }
    if (pPL->subScrCheck() == 1) {
        if (--wk->wait_time > 0) {
            return;
        }
        wk->wait_time = 0;
        if (Key.trg & 0x100000) {
            SubScreenOpen(SS_OPEN_CASE, SS_ATTR_NONE);
        } else if ((Key.trg & 0x200000) && !STA_CK(STATUS_FLAG_4A)) {
            SubScreenOpen(SS_OPEN_MAP, SS_ATTR_NONE);
        }
    }
    if (wk->open_flag) {
        STA_OFF(STATUS_FLAG_06);
        if (!TaskExec(1, (void*)SubScreenExec, NULL)) {
            subscreenClose();
            STA_ON(STATUS_FLAG_06);
        }
    }
}

/* How far the story is, for the map. */
int subscreenMapNo()
{
    if (SCF_CK(SCENARIO_FLAG_2F)) {
        return 3;
    }
    if (SCF_CK(SCENARIO_FLAG_28)) {
        return 2;
    }
    if (SCF_CK(SCENARIO_FLAG_1D)) {
        return 1;
    }
    return 0;
}

/* The rooms that are there twice, by day and by night, have one map. */
u16 subscreenRoomNo(u16 no)
{
    switch (no) {
    case 0x111:
    case 0x112:
    case 0x113:
    case 0x118:
    case 0x119:
    case 0x11A:
    case 0x11B:
        return no - 0x10;
    }
    return no;
}

int SubScreenOpen(SS_OPEN_FLAG open, SS_ATTR_FLAG attr)
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (STA_CK(STATUS_FLAG_45)) {
        return 0;
    }
    STA_ON(STATUS_FLAG_45);
    wk->open_flag = open;
    wk->attr = attr;
    wk->exit_flag = 0;
    wk->is_got = 0;
    if (attr & 1) {
        SceEventStart(false);
    } else {
        if (STA_CK(STATUS_FLAG_2A)) {
            wk->attr |= SS_ATTR_IN_EVENT;
        }
        wk->old_stop_flag = pG->stop_flag[0];
        Flg_set(pG->stop_flag, 0xFFFFFFFF);
        KeyStop(0x540EFCF1000);
        SPF_OFF(STOP_FLAG_19);
    }
    return 1;
}

/* The game goes on. */
void subscreenClose()
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (wk->attr & SS_ATTR_EVENT) {
        SceEventEnd(0);
        wk->attr = 0;
    } else {
        pG->stop_flag[0] = wk->old_stop_flag;
        wk->attr = 0;
    }
    wk->open_flag = 0;
    STA_OFF(STATUS_FLAG_45);
}

int subscreenOpenSndCk()
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (wk->open_flag & SS_OPEN_TERM) {
        return 0;
    }
    if (wk->open_flag & SS_OPEN_FILE) {
        switch (wk->get_id) {
        case 0x106:
        case 0x107:
        case 0x108:
        case 0x109:
        case 0x10A:
            return 0;
        }
    }
    return 1;
}

/* The task of the screens: it stops the game, sets the memory up and starts the module of the screens. */
void SubScreenExec()
{
    int step = 0;
    int wait = 0;
    SUB_SCREEN* wk = &SubScreenWk;
    u8 wep_no;
    u8 wep_type;

    for (;;) {
        switch (step) {
        case 0:
            while (!DvdQueueIsEmpty()) {
                TaskSleep(1);
            }
            if (data_read) {
                SubScreenAramRead(0);
            }
            SndSubScreenInit();
            wk->voice_id = 0;
            if (subscreenOpenSndCk()) {
                SndCall(0, 2, NULL, 0, 0, NULL);
            }
            wk->pl_fade_out = 0;
            wk->pl_fade_time = 0;
            if (pSUB && pSUB->id == 3) {
                wk->sub_healing = SubCharCheckHealing();
            } else {
                wk->sub_healing = 0;
            }
            STA_ON(STATUS_FLAG_0D);
            STA_OFF(STATUS_FLAG_17);
            SPF_ON(STOP_FLAG_17);
            SPF_OFF(STOP_FLAG_04);
            wk->pl_mat = pPL->mat;
            if (pSUB) {
                wk->sub_mat = pSUB->mat;
            }
            wk->camera = pG->camera;
            wk->map_no = subscreenMapNo();
            wk->room_no = subscreenRoomNo(pG->room_no);
            FadeOut(0, 3);
            step++;
        case 1:
            if (Fade[0].flag & 1) {
                break;
            }
            step++;
        case 2:
            g_r22c_disp = 0;
            if (pG->room_no == 0x22C && IdSys.setCk(ID_R22C_RELOAD)) {
                ID_UNIT* unit = IdSys.unitPtr(0, ID_R22C_RELOAD);

                g_r22c_disp = 1;
                g_r22c_time = unit->path_frame;
                IdTexRelease(TEX_OWNER_6);
                IdSys.kill(0xFF, ID_R22C_RELOAD);
            }
            wep_no = WeaponId2WeaponNo(ItemMgr.weapon_id);
            pG->wep_no = wep_no;
            wep_type = WeaponId2WeaponType(ItemMgr.weapon_id);
            pG->wep_type = wep_type;
            if (STA_CK(STATUS_FLAG_19)) {
                CamCtrl.saveScopeParam();
                CamCtrl.endScope();
                wk->scope = 1;
                if (STA_CK(STATUS_FLAG_25)) {
                    wk->scope = 2;
                    STA_OFF(STATUS_FLAG_25);
                }
            } else {
                wk->scope = 0;
            }
            if (STA_CK(STATUS_FLAG_15)) {
                CamCtrl.GetBinocularIDAddr(wk->binocular_id0, wk->binocular_id1);
                CamCtrl.LowerBinocular();
                wk->binocular = 1;
            } else {
                wk->binocular = 0;
            }
            if (ItemMgr.num(ITEM_TACTICAL_VEST)) {
                wk->is_costume = 1;
            } else {
                wk->is_costume = 0;
            }
            wk->is_reload = 0;
            if (itemType(ItemMgr.weapon_id) == ITEM_TYPE_GRENADE) {
                if (pG->pl_type != 1) {
                    wk->is_reload = 1;
                }
            }
            wk->pl_mot_reset = 0;
            wk->sub_mot_reset = 0;
            wk->old_disp_flag = pG->disp_flag[0];
            Flg_set(pG->disp_flag, 0xFFFFFFFF);
            DPF_OFF(DISP_FLAG_0F);
            DPF_OFF(DISP_FLAG_12);
            DPF_OFF(DISP_FLAG_14);
            DPF_OFF(DISP_FLAG_05);
            STA_ON(STATUS_FLAG_3E);
            wait = 0;
            step++;
            break;
        case 3:
            if (wait++ > 0) {
                step++;
            }
            break;
        case 4:
            if (SYS_CK(SYSTEM_FLAG_01)) {
                IdTexRelease(TEX_OWNER_6);
            }
            if (wk->open_flag == SS_OPEN_TERM) {
                PS2VIF1::VIF1Vu1SetMpg(MPGTYPE_PARA2S, MPGSETTING_KEEP);
                STA_ON(STATUS_FLAG_09);
            } else {
                PS2VIF1::VIF1Vu1SetMpg(MPGTYPE_SSCRN, MPGSETTING_KEEP);
            }
            Cckpt.saveCountDown();
            systemVISetBlack(1);
            systemVISetBlack(0);
            DPF_ON(DISP_FLAG_15);
            FadeKill(FADE_NO_1);
            switch (wk->open_flag) {
            case 0x02:
            case 0x10:
            case 0x20:
            case 0x40:
            case 0x80:
                break;
            default:
                FadeIn(0, 3);
                break;
            }
            wk->field_0x226 = STA_CK(STATUS_FLAG_23); /* always 0: the bit does not fit into the byte */
            STA_OFF(STATUS_FLAG_23);
            TaskSuspend(0);
            wk->data_adr = SS_DATA_ADR;
            DC.active = false;
            if (wk->open_flag & SS_OPEN_SHOP) {
                wk->heap_ofs = wk->data_size + 0x50000;
            } else if (wk->open_flag & SS_OPEN_TERM) {
                wk->heap_ofs = wk->pzzl_ofs;
            } else {
                wk->heap_ofs = wk->pzzl_ofs + 0xE8000;
            }
            if (wk->open_flag & 0x30) {
                MemCreateHeap(12, (void*)(wk->data_adr + wk->heap_ofs), (void*)(wk->data_adr + 0x1A8000));
            } else {
                MemCreateHeap(12, (void*)(wk->data_adr + wk->heap_ofs), (void*)(wk->data_adr + 0x182000));
            }
            MemSetCurrentHeap(12);
            if (wk->field_0x248 >= 0) {
                wk->field_0x248 = wk->field_0x23c + wk->data_adr;
                wk->cmmn_data = (u32*)(wk->cmmn_ofs + wk->data_adr);
                wk->read_buff = (u32*)(wk->pzzl_ofs + wk->data_adr);
            }
            cMes.DeleteAll();
            if (isJapanese()) {
                cMes.setupFont(28, 28, (u8*)DataAdr(wk->cmmn_data, 4), 3);
            }
            cMes.setLayout(1, MessageControl::LAYOUT_TYPE_SUB_SCREEN);
            cMes.setLayout(7, MessageControl::LAYOUT_TYPE_SUB_SCREEN);
            if (wk->open_flag == SS_OPEN_TERM) {
                IdSub.gameInit(0x80);
            } else {
                IdSub.gameInit(0x200);
            }
            IdTexDataLoad(DataAdr(wk->cmmn_data, 6), TEX_OWNER_SS_COMMON);
            if (wk->open_flag == SS_OPEN_TERM) {
                IdNum.gameInit(0);
            } else {
                IdNum.gameInit(0x1B2);
            }
            ssPrim.init(0x10000);
            if (wk->open_flag != SS_OPEN_TERM) {
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 7), 0xFF, ID_SS_MONEY, 13, 7, 0);
                if (!(wk->open_flag & SS_OPEN_SHOP)) {
                    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 11), 0xFF, ID_SS_MENU, 8, 0, 0);
                }
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 17), 0xFF, ID_SS_MARK, 13, 9, 0);
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 9), 0xFF, ID_SS_CASE, 3, 3, 0);
            }
            switch (wk->open_flag) {
            case 0x02:
                IdSys.dispSw(ID_LIFE_METER, false);
                IdSys.dispSw(ID_WEAPON, false);
            case 0x04:
            case 0x40:
            case 0x80:
                IdSys.dispSw(ID_LIFE_METER, true);
                IdSys.dispSw(ID_WEAPON, true);
                IdSub.dispSw(ID_SS_MENU, false);
                break;
            case 0x10:
                IdSub.dispSw(ID_SS_CASE, true);
                IdSub.dispSw(ID_SS_MONEY, true);
                break;
            case 0x20:
                break;
            default:
                IdSys.dispSw(ID_LIFE_METER, true);
                IdSys.dispSw(ID_WEAPON, true);
                IdSub.dispSw(ID_SS_MENU, true);
                break;
            }
            switch (wk->open_flag) {
            case 0x04:
            case 0x40:
            case 0x80:
                IdSys.dispSw(ID_LASER, true);
                break;
            case 0x02:
                IdSys.dispSw(ID_LASER, false);
                break;
            }
            Cckpt.life_meter.fix(0);
            if (wk->open_flag != SS_OPEN_TERM) {
                wk->examine_buff = 0xBE0800;
            }
            if (wk->open_flag == SS_OPEN_MAP) {
                wk->screen_no = wk->menu_cursor = 2;
            } else {
                wk->screen_no = wk->menu_cursor = 1;
            }
            wk->is_run = 1;
            wk->model_off = 0;
            wk->exit_func = NULL;
            LightMgr.inSscrn();
            LightMgr.create(cLightMgr::LIT_TYPE_0, 9, -2, 0);
            for (int i = 0; i < 8; i++) {
                wk->light[i] = NULL;
            }
            step++;
        case 5:
            SPF_OFF(STOP_FLAG_00);
            TaskChain((void*)((OSModuleHeader*)wk->dll)->prolog, NULL);
            break;
        }
        TaskSleep(1);
    }
}

void SubScreenReleaseDll()
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (wk->dll) {
        DLL_Unlink((OSModuleHeader*)wk->dll);
        Mem_free((void*)wk->dll);
        wk->dll = 0;
        wk->field_0x248 = 0;
    }
}

void SubScreenExitCore(SUB_SCREEN* wk)
{
    if (STA_CK(STATUS_FLAG_0D)) {
        ssPrim.quit();
        MapMgr.roomInit();
        MemDestroyHeap(12);
        MemSignalHeap(4);
        MemSetCurrentHeap(4);
        DC.active = true;
        cModel::mm = &ModInfoMgr;
        cModel::pm = &PartsMgr;
        STA_OFF(STATUS_FLAG_0D);
    }
}

/* The number and the type of the weapon in the hand. */
static inline int equipNo()
{
    return WeaponId2WeaponNo(ItemMgr.weapon_id);
}

static inline int equipType()
{
    return WeaponId2WeaponType(ItemMgr.weapon_id);
}

/* The task that closes the screens: the game gets its memory and its data back. */
void SubScreenExit()
{
    int step = 0;
    int wait = 0;
    SUB_SCREEN* wk = &SubScreenWk;
    int wep_no = WEP_NONE;
    int wep_type = 0;
    int wep_level = 0;

    for (;;) {
        switch (step) {
        case 0:
            if (!(wk->exit_flag & 8)) {
                SndCall(0, 3, NULL, 0, 0, NULL);
            }
            cMes.Delete(0);
            wep_no = equipNo();
            wep_type = equipType();
            wep_level = ItemMgr.equip ? ItemMgr.equip->bulletType() : 0;
            wait = 0;
            step++;
            break;
        case 1:
            if (wait++ > 0) {
                step++;
            }
            break;
        case 2: {
            int id;

            SubScreenExitCore(wk);
            switch (pG->pl_type) {
            case 0:
            case 1:
                id = DvdRead(ss_pzzl_dat[pSys->language], wk->pzzl_ofs + SS_DATA_ADR, 0, 0, 0, 1,
                    SOURCE_FILE, 0x585);
                break;
            default:
                id = DvdRead(omk_pzzl_dat[pSys->language], wk->pzzl_ofs + SS_DATA_ADR, 0, 0, 0, 1,
                    SOURCE_FILE, 0x589);
                break;
            }
            Dvd.ReadCheck(id, NULL, NULL, NULL);
            DPF_OFF(DISP_FLAG_15);
            wait = 0;
            step++;
            break;
        }
        case 3:
            if (wait++ > 0) {
                step++;
            }
            break;
        case 4: {
            PS2VIF1::VIF1Vu1SetMpg(MPGTYPE_SSCRN, MPGSETTING_BACK);
            STA_OFF(STATUS_FLAG_09);
            int ashley = 1; /* FAKE: a variable, the number is loaded before pG */
            if (pG->pl_type != ashley) {
                bool change = false;

                if (pG->wep_no != wep_no || pG->wep_type != wep_type || pG->bullet_type != wep_level) {
                    change = true;
                }
                if (pG->wep_no == WEP_ADA_BOW && ItemMgr.num(ITEM_BOWGUN_BOLTS) == 0) {
                    change = true;
                }
                if (change) {
                    if (wk->attr & SS_ATTR_IN_EVENT) {
                        ItemMgr.arm(NULL);
                        wep_no = equipNo();
                        wep_type = equipType();
                        wep_level = 0;
                    }

                    cPlayer* pl = pPL;

                    SndBlkStop(2);
                    pl->weaponRelease();
                    pl->weaponLoad(wep_no, wep_type);
                    pG->bullet_type = wep_level;
                    pl->weaponInit();
                    wk->scope = 0;
                    wk->is_reload = 0;
                }
            }
            do {
                TaskSleep(1);
            } while (!DvdQueueIsEmpty());

            bool costume = false;

            if (pG->pl_type == 0) {
                if (ItemMgr.num(ITEM_TACTICAL_VEST)) {
                    if (wk->is_costume == 0) {
                        costume = true;
                    }
                } else {
                    if (wk->is_costume == 1) {
                        costume = true;
                    }
                }
            }
            if (costume) {
                PlSetCostume();
                PlChangeData();
            }
            if (wk->pl_mot_reset) {
                PlMotionReset();
            }
            if (wk->sub_mot_reset) {
                SubCharMotionReset();
            }
            systemVISetBlack(1);
            systemVISetBlack(0);
            pG->camera = wk->camera;
            View.move();
            pG->disp_flag[0] = wk->old_disp_flag;
            if (!wk->binocular) {
                SPF_OFF(STOP_FLAG_00);
            }
            STA_OFF(STATUS_FLAG_3E);
            if (wk->field_0x226) {
                STA_ON(STATUS_FLAG_23);
            }
            for (u32 i = 0; i < 10; i++) {
                if (pPL->wep->obj) {
                    pPL->wep->obj->move();
                }
            }
            IdSys.dispSw(ID_LIFE_METER, true);
            IdSys.dispSw(ID_WEAPON, true);
            IdSys.dispSw(ID_LASER, true);
            Cckpt.life_meter.fix(0);
            if (wk->scope) {
                CamCtrl.startScope(NULL, NULL);
                CamCtrl.loadScopeParam();
            }
            if (wk->binocular) {
                Vec pos = { -38027.0f, 1891.0f, 11114.0f };
                Vec target = { -3573.0f, 2400.0f, 2113.0f };

                CamCtrl.HoldBinocular(wk->binocular_id0, wk->binocular_id1, &pos, &target);
                CamCtrl.SetBinocularRange(-0.05992f, 0.2645f, -0.2532f, 0.14943f);
            }
            if (wk->is_reload && ItemMgr.bulletNumCurrent()) {
                PlReloadBullet();
            }
            cMes.roomInit();
            if (SYS_CK(SYSTEM_FLAG_01)) {
                mercId.set();
            }
            Cckpt.loadCountDown();
            FadeSet(0, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, 6, 0, 0x80000002);
            TaskSignal(0);
            SndSubScreenExit();
            STA_ON(STATUS_FLAG_06);
            STA_ON(STATUS_FLAG_17);
            STA_OFF(STATUS_FLAG_45);
            LightMgr.outSscrn(wk->scope == 2 ? 2 : CamCtrl.area_no != -1);
            if (wk->attr & SS_ATTR_EVENT) {
                SceEventEnd(0);
                wk->open_flag = 0;
            } else {
                pG->stop_flag[0] = wk->old_stop_flag;
                wk->open_flag = 0;
            }
            wk->attr = 0;
            if (isJapanese()) {
                cMes.setupFont(28, 28, (u8*)pG->stage_font, 2);
            }
        }
        case 5:
            TaskExit();
            return;
        }
        TaskSleep(1);
    }
}

/* Remembers the first num units of the numbers. */
void numRetain(int num)
{
    for (int i = 0; i < num; i++) {
        g_p_num[i] = IdNum.unitPtr(0, (ID_CLASS)(i + 0x40));
    }
}

ID_UNIT* numParent(ID_CLASS id)
{
    return g_p_num[id - 0x40];
}

int OpeGetMdtNo()
{
    return pG->ope_mdt_no;
}

void OpeSetMdtNo(OpeMdtNo no)
{
    Flg_on(pG->ope_mdt_flag, no);
    pG->ope_mdt_no = no;
}

int OpeMdtSetInit()
{
    int no = SubScreenWk.ope_mdt_no;

    OpeSetMdtNo((OpeMdtNo)no);
    return no;
}

void OpeOwTypeSet(u8 type)
{
    pG->ope_ow_type = type;
    pG->ope_ow_flag[0] = 0;
}

/* The radio rings: the player takes it, then its screen opens. mode 1: without the movement. */
void OpeSetOpenTerm(OpeMdtNo no, u32 mode, float x, float y, float z, float ang)
{
    cPlayer* pl = pPL;
    SUB_SCREEN* wk = &SubScreenWk;

    wk->ope_cancel = 0;

    int snd_tbl[24] = {
        3, 3, 0x33, 3, 0x33, 3, 3, 0x33, 3, 0x33, 0x33, 3, 3, 3, 0x33, 3, 3, 3, 3, 0x33, 3, 3, 3, 3,
    };

    if (mode != 1) {
        while (pl->checkEvent() != 1) {
            SceSleep(1);
        }
    }
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    wk->ope_mdt_no = no;
    wk->ope_obj = NULL;
    OpeMdtSetInit();
    wk->ope_str_id = SndStrPlayBlock(1, snd_tbl[no], 0.0f);

    if (mode != 1) {
        pl->beginEvent(0);
        pl->setNoSuspend(1);
        pl->be_flag |= BE_CLOTH_RESET;
        PlSetEyeMode(1);
        if (x != 0.0f) {
            wk->ope_old_pos = pPL->pos;
            wk->ope_old_ang = pPL->ang;
            pPL->setPos(x, y, z);
            pPL->setAng(0.0f, ang, 0.0f);
        }
        MotionSetCore(pl, &pl->motion, (void*)PlData(121), 0, 0, 0x201, 0);
        SceSleep(1);
        SYS_OFF(SYSTEM_FLAG_15);
        for (int i = 0; i < 21; i++) {
            if (Key.trg & 0x20000000) {
                OpeSetOpenTermCancel();
                goto end;
            }
            SceSleep(1);
        }

        wk->ope_obj = ObjMgr.createBack(cObjMgr::ID_WEP);
        if (!wk->ope_obj->modelInit(PlData(119), PlData(120))) {
            ObjMgr.destroy(wk->ope_obj);
            return;
        }
        {
            Vec pos;
            Vec rot;

            pos.x = 111.0f;
            pos.y = -22.0f;
            pos.z = 66.0f;
            rot.x = RAD(-28.0f);
            rot.y = RAD(18.0f);
            rot.z = RAD(-42.0f);

            ((cObjWep*)wk->ope_obj)->parentSet(pl, 0x10, &pos, &rot);
        }
        wk->ope_obj->setNoSuspend(1);
        pl->setLeftHand(2);
        while (MotionGetState(pl) == 0) {
            if (Key.trg & 0x20000000) {
                OpeSetOpenTermCancel();
                goto end;
            }
            SceSleep(1);
        }
    } else {
        SYS_OFF(SYSTEM_FLAG_15);
        for (int i = 0; i < 60; i++) {
            SceSleep(1);
        }
        FadeOut(2, 10);
        while (FadeCheck(2) == 1) {
            SceSleep(1);
        }
        IdTexRelease(TEX_OWNER_7);
        IdSys.kill(0xFF, (ID_CLASS)0x28);
    }
    SubScreenOpen(SS_OPEN_TERM, SS_ATTR_NONE);
    SubScreenWait(0);
    SceSleep(1);
end:
    OpeSetOpenTermEnd();
    if (x != 0.0f) {
        pPL->setPos(wk->ope_old_pos);
        pPL->setAng(wk->ope_old_ang);
    }
    SYS_OFF(SYSTEM_FLAG_15);
    SceEventEnd(0);
}

void OpeSetOpenTermCancel()
{
    SubScreenWk.ope_cancel = 1;
}

/* The player puts the radio away. */
void OpeSetOpenTermEnd()
{
    SUB_SCREEN* wk = &SubScreenWk;
    cPlayer* pl = pPL;

    SndStrStopBlock(wk->ope_str_id);
    if (wk->ope_obj) {
        ObjMgr.destroy(wk->ope_obj);
        pl->setLeftHand(99);
        wk->ope_obj = NULL;
    }
    PlSetEyeMode(0);
    FadeIn(0, 3);
    FadeKill(FADE_NO_2);
    FadeIn(1, 10);
}

void SsPrim::init(int size)
{
    buff_size = size;
    top = (u8*)SS_PRIM_ADR;
    memset((void*)SS_PRIM_ADR, 0, size * 2);
    side = 0;
    setBuff();
}

void SsPrim::quit()
{
    top = NULL;
}

/* The other half of the buffer, for the next frame. */
void SsPrim::setBuff()
{
    side ^= 1;
    if (top) {
        ptr = top + side * buff_size;
    }
}

void* SsPrim::getBuff(int size)
{
    if (top + (side + 1) * buff_size < ptr + size) {
        return NULL;
    }

    u8* p = ptr;

    ptr = p + size;
    return p;
}
