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
#include "include_asm.h"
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

    wk->field_0x234 = 0;
    data_read_cancel = 0;
    id = DvdRead(ss_cmmn_dat[pSys->field_0x08], SS_DATA_ADR, 0, 0, 0, sync, SOURCE_FILE, 0xE8);
    wk->field_0x240 = wk->field_0x234;
    while (Dvd.ReadCheck(id, &mram_size, &aram_size, NULL) != 1) {
        TaskSleep(1);
        if (data_read_cancel || TaskStatus(3)) {
            Dvd.ReadCancel(id, 0x40);
            data_read_exec = 0;
            data_read_cancel = 0;
            TaskExit();
        }
    }
    wk->field_0x234 += (mram_size + 0x1F) & ~0x1F;

    switch (pG->field_0x7eea) {
    case 0:
    case 1:
        id = DvdRead(ss_pzzl_dat[pSys->field_0x08], wk->field_0x234 + SS_DATA_ADR, 0, 0, 0, sync,
            SOURCE_FILE, 0x116);
        break;
    default:
        id = DvdRead(omk_pzzl_dat[pSys->field_0x08], wk->field_0x234 + SS_DATA_ADR, 0, 0, 0, sync,
            SOURCE_FILE, 0x119);
        break;
    }
    wk->field_0x244 = wk->field_0x234;
    while (Dvd.ReadCheck(id, &mram_size, &aram_size, NULL) != 1) {
        TaskSleep(1);
        if (data_read_cancel || TaskStatus(3)) {
            Dvd.ReadCancel(id, 0x40);
            data_read_exec = 0;
            data_read_cancel = 0;
            TaskExit();
        }
    }
    wk->field_0x234 += (mram_size + 0x1F) & ~0x1F;
    data_read = 0;
    data_read_exec = 0;
}

void SubScreenDllRead()
{
    SUB_SCREEN* wk = &SubScreenWk;
    u32 mram_size;
    u32 aram_size;
    int id = DvdRead(0x174, 0, 0, 0, 0, 9, SOURCE_FILE, 0x177);

    Dvd.ReadCheck(id, &mram_size, &aram_size, &wk->field_0x3dc);
    DLL_Link((OSModuleHeader*)wk->field_0x3dc, (void*)wk->field_0x3dc);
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
    sscrnSetLanguage(wk, pSys->field_0x08);
    wk->field_0x248 = 0;
    SubScreenAramRead(0);
    SubScreenDllRead();
    wk->field_0x32f = 0;
    wk->field_0x32e = 0;
    wk->save.field_0x00 = 0;
    memset(pG->field_0xb344, 0, 0x44);
    pG->ope_mdt_no = 0x18;
    SubScreenRoomInit();
}

void SubScreenRoomInit()
{
    SUB_SCREEN* wk = &SubScreenWk;

    wk->field_0x2c = 0;
    wk->field_0x30 = 0;
    wk->field_0x34 = 0;
    wk->field_0x3c = 0;
    if (ItemMgr.search(0x7C)) {
        wk->field_0x32e = 0;
    }
    if (ItemMgr.search(0x7D)) {
        wk->field_0x32e = 1;
    }
    if (ItemMgr.search(0x7E)) {
        wk->field_0x32e = 2;
    }
    if (ItemMgr.search(0x7F)) {
        wk->field_0x32e = 3;
    }
    wk->field_0x32f = wk->field_0x32e;
    if (pG->field_0x7eea == 1) {
        wk->field_0x32f = 0;
        wk->field_0x32e = 0;
    }
    STA_ON(STATUS_FLAG_06);
    STA_OFF(STATUS_FLAG_0D);
    STA_OFF(STATUS_FLAG_45);
    MapMgr.roomInit();
}

void SubScreenWait(int time)
{
    SubScreenWk.field_0x3c = time;
}

void SubScreenWait2(int time)
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (wk->field_0x3c < time) {
        wk->field_0x3c = time;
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
        if (--wk->field_0x3c > 0) {
            return;
        }
        wk->field_0x3c = 0;
        if (Key.trg & 0x100000) {
            SubScreenOpen((SS_OPEN_FLAG)1, SS_ATTR_FLAG_0);
        } else if ((Key.trg & 0x200000) && !STA_CK(STATUS_FLAG_4A)) {
            SubScreenOpen((SS_OPEN_FLAG)2, SS_ATTR_FLAG_0);
        }
    }
    if (wk->field_0x2c) {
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
    wk->field_0x2c = open;
    wk->field_0x30 = attr;
    wk->field_0x34 = 0;
    wk->field_0x40 = 0;
    if (attr & 1) {
        SceEventStart(false);
    } else {
        if (STA_CK(STATUS_FLAG_2A)) {
            wk->field_0x30 |= 2;
        }
        wk->field_0x50 = pG->stop_flag[0];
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

    if (wk->field_0x30 & 1) {
        SceEventEnd(0);
        wk->field_0x30 = 0;
    } else {
        pG->stop_flag[0] = wk->field_0x50;
        wk->field_0x30 = 0;
    }
    wk->field_0x2c = 0;
    STA_OFF(STATUS_FLAG_45);
}

int subscreenOpenSndCk()
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (wk->field_0x2c & 0x20) {
        return 0;
    }
    if (wk->field_0x2c & 0x40) {
        switch (wk->field_0x37a) {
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
            wk->field_0x2d9 = 0;
            wk->field_0x2da = 0;
            if (pSUB && pSUB->id == 3) {
                wk->field_0x22c = SubCharCheckHealing();
            } else {
                wk->field_0x22c = 0;
            }
            STA_ON(STATUS_FLAG_0D);
            STA_OFF(STATUS_FLAG_17);
            SPF_ON(STOP_FLAG_17);
            SPF_OFF(STOP_FLAG_04);
            wk->field_0x1a0 = pPL->field_0x10;
            if (pSUB) {
                wk->field_0x1e0 = pSUB->field_0x10;
            }
            wk->camera = pG->camera;
            wk->field_0x220 = subscreenMapNo();
            wk->field_0x222 = subscreenRoomNo(pG->room_no);
            FadeOut(0, 3);
            step++;
        case 1:
            if (Fade[0].flag & 1) {
                break;
            }
            step++;
        case 2:
            g_r22c_disp = 0;
            if (pG->room_no == 0x22C && IdSys.setCk((ID_CLASS)0x2C)) {
                ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)0x2C);

                g_r22c_disp = 1;
                g_r22c_time = unit->field_0xa6;
                IdTexRelease((TEX_OWNER)6);
                IdSys.kill(0xFF, (ID_CLASS)0x2C);
            }
            wep_no = WeaponId2WeaponNo(ItemMgr.weapon_id);
            pG->field_0x7ee2 = wep_no;
            wep_type = WeaponId2WeaponType(ItemMgr.weapon_id);
            pG->field_0x7ee3 = wep_type;
            if (STA_CK(STATUS_FLAG_19)) {
                CamCtrl.saveScopeParam();
                CamCtrl.endScope();
                wk->field_0x224 = 1;
                if (STA_CK(STATUS_FLAG_25)) {
                    wk->field_0x224 = 2;
                    STA_OFF(STATUS_FLAG_25);
                }
            } else {
                wk->field_0x224 = 0;
            }
            if (STA_CK(STATUS_FLAG_15)) {
                CamCtrl.GetBinocularIDAddr(wk->field_0x284, wk->field_0x288);
                CamCtrl.LowerBinocular();
                wk->field_0x225 = 1;
            } else {
                wk->field_0x225 = 0;
            }
            if (ItemMgr.num(0xFE)) {
                wk->field_0x228 = 1;
            } else {
                wk->field_0x228 = 0;
            }
            wk->field_0x227 = 0;
            if (itemType(ItemMgr.weapon_id) == 3) {
                if (pG->field_0x7eea != 1) {
                    wk->field_0x227 = 1;
                }
            }
            wk->field_0x3e4 = 0;
            wk->field_0x3e8 = 0;
            wk->field_0x54 = pG->disp_flag[0];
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
                IdTexRelease((TEX_OWNER)6);
            }
            if (wk->field_0x2c == 0x20) {
                PS2VIF1::VIF1Vu1SetMpg((MPGTYPE)8, (MPGSETTING)1);
                STA_ON(STATUS_FLAG_09);
            } else {
                PS2VIF1::VIF1Vu1SetMpg((MPGTYPE)13, (MPGSETTING)1);
            }
            Cckpt.saveCountDown();
            systemVISetBlack(1);
            systemVISetBlack(0);
            DPF_ON(DISP_FLAG_15);
            FadeKill((FADE_NO)1);
            switch (wk->field_0x2c) {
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
            wk->field_0x230 = SS_DATA_ADR;
            DC.active = false;
            if (wk->field_0x2c & 0x10) {
                wk->field_0x238 = wk->field_0x234 + 0x50000;
            } else if (wk->field_0x2c & 0x20) {
                wk->field_0x238 = wk->field_0x244;
            } else {
                wk->field_0x238 = wk->field_0x244 + 0xE8000;
            }
            if (wk->field_0x2c & 0x30) {
                MemCreateHeap(12, (void*)(wk->field_0x230 + wk->field_0x238), (void*)(wk->field_0x230 + 0x1A8000));
            } else {
                MemCreateHeap(12, (void*)(wk->field_0x230 + wk->field_0x238), (void*)(wk->field_0x230 + 0x182000));
            }
            MemSetCurrentHeap(12);
            if (wk->field_0x248 >= 0) {
                wk->field_0x248 = wk->field_0x23c + wk->field_0x230;
                wk->field_0x24c = (u32*)(wk->field_0x240 + wk->field_0x230);
                wk->field_0x250 = (u32*)(wk->field_0x244 + wk->field_0x230);
            }
            cMes.DeleteAll();
            if (isJapanese()) {
                cMes.setupFont(28, 28, (u8*)DataAdr(wk->field_0x24c, 4), 3);
            }
            cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)2);
            cMes.setLayout(7, (MessageControl::LAYOUT_TYPE)2);
            if (wk->field_0x2c == 0x20) {
                IdSub.gameInit(0x80);
            } else {
                IdSub.gameInit(0x200);
            }
            IdTexDataLoad(DataAdr(wk->field_0x24c, 6), (TEX_OWNER)8);
            if (wk->field_0x2c == 0x20) {
                IdNum.gameInit(0);
            } else {
                IdNum.gameInit(0x1B2);
            }
            ssPrim.init(0x10000);
            if (wk->field_0x2c != 0x20) {
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 7), 0xFF, (ID_CLASS)2, 13, 7, 0);
                if (!(wk->field_0x2c & 0x10)) {
                    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 11), 0xFF, (ID_CLASS)0, 8, 0, 0);
                }
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 17), 0xFF, (ID_CLASS)4, 13, 9, 0);
                IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 9), 0xFF, (ID_CLASS)1, 3, 3, 0);
            }
            switch (wk->field_0x2c) {
            case 0x02:
                IdSys.dispSw((ID_CLASS)0x21, false);
                IdSys.dispSw((ID_CLASS)0x32, false);
            case 0x04:
            case 0x40:
            case 0x80:
                IdSys.dispSw((ID_CLASS)0x21, true);
                IdSys.dispSw((ID_CLASS)0x32, true);
                IdSub.dispSw((ID_CLASS)0, false);
                break;
            case 0x10:
                IdSub.dispSw((ID_CLASS)1, true);
                IdSub.dispSw((ID_CLASS)2, true);
                break;
            case 0x20:
                break;
            default:
                IdSys.dispSw((ID_CLASS)0x21, true);
                IdSys.dispSw((ID_CLASS)0x32, true);
                IdSub.dispSw((ID_CLASS)0, true);
                break;
            }
            switch (wk->field_0x2c) {
            case 0x04:
            case 0x40:
            case 0x80:
                IdSys.dispSw((ID_CLASS)0x34, true);
                break;
            case 0x02:
                IdSys.dispSw((ID_CLASS)0x34, false);
                break;
            }
            Cckpt.life_meter.fix(0);
            if (wk->field_0x2c != 0x20) {
                wk->field_0x2ac = 0xBE0800;
            }
            if (wk->field_0x2c == 2) {
                wk->field_0x2d4 = wk->field_0x2d5 = 2;
            } else {
                wk->field_0x2d4 = wk->field_0x2d5 = 1;
            }
            wk->field_0x28 = 1;
            wk->field_0x44 = 0;
            wk->exit_func = NULL;
            LightMgr.inSscrn();
            LightMgr.create(cLightMgr::LIT_TYPE_0, 9, -2, 0);
            for (int i = 0; i < 8; i++) {
                wk->light[i] = NULL;
            }
            step++;
        case 5:
            SPF_OFF(STOP_FLAG_00);
            TaskChain((void*)((OSModuleHeader*)wk->field_0x3dc)->prolog, NULL);
            break;
        }
        TaskSleep(1);
    }
}

void SubScreenReleaseDll()
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (wk->field_0x3dc) {
        DLL_Unlink((OSModuleHeader*)wk->field_0x3dc);
        Mem_free((void*)wk->field_0x3dc);
        wk->field_0x3dc = 0;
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
    int wep_no = 0;
    int wep_type = 0;
    int wep_level = 0;

    for (;;) {
        switch (step) {
        case 0:
            if (!(wk->field_0x34 & 8)) {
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
            switch (pG->field_0x7eea) {
            case 0:
            case 1:
                id = DvdRead(ss_pzzl_dat[pSys->field_0x08], wk->field_0x244 + SS_DATA_ADR, 0, 0, 0, 1,
                    SOURCE_FILE, 0x585);
                break;
            default:
                id = DvdRead(omk_pzzl_dat[pSys->field_0x08], wk->field_0x244 + SS_DATA_ADR, 0, 0, 0, 1,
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
            PS2VIF1::VIF1Vu1SetMpg((MPGTYPE)13, (MPGSETTING)2);
            STA_OFF(STATUS_FLAG_09);
            int ashley = 1; /* FAKE: a variable, the number is loaded before pG */
            if (pG->field_0x7eea != ashley) {
                bool change = false;

                if (pG->field_0x7ee2 != wep_no || pG->field_0x7ee3 != wep_type || pG->field_0x7ee4 != wep_level) {
                    change = true;
                }
                if (pG->field_0x7ee2 == 0x30 && ItemMgr.num(0x11) == 0) {
                    change = true;
                }
                if (change) {
                    if (wk->field_0x30 & 2) {
                        ItemMgr.arm(NULL);
                        wep_no = equipNo();
                        wep_type = equipType();
                        wep_level = 0;
                    }

                    cPlayer* pl = pPL;

                    SndBlkStop(2);
                    pl->weaponRelease();
                    pl->weaponLoad(wep_no, wep_type);
                    pG->field_0x7ee4 = wep_level;
                    pl->weaponInit();
                    wk->field_0x224 = 0;
                    wk->field_0x227 = 0;
                }
            }
            do {
                TaskSleep(1);
            } while (!DvdQueueIsEmpty());

            bool costume = false;

            if (pG->field_0x7eea == 0) {
                if (ItemMgr.num(0xFE)) {
                    if (wk->field_0x228 == 0) {
                        costume = true;
                    }
                } else {
                    if (wk->field_0x228 == 1) {
                        costume = true;
                    }
                }
            }
            if (costume) {
                PlSetCostume();
                PlChangeData();
            }
            if (wk->field_0x3e4) {
                PlMotionReset();
            }
            if (wk->field_0x3e8) {
                SubCharMotionReset();
            }
            systemVISetBlack(1);
            systemVISetBlack(0);
            pG->camera = wk->camera;
            View.move();
            pG->disp_flag[0] = wk->field_0x54;
            if (!wk->field_0x225) {
                SPF_OFF(STOP_FLAG_00);
            }
            STA_OFF(STATUS_FLAG_3E);
            if (wk->field_0x226) {
                STA_ON(STATUS_FLAG_23);
            }
            for (u32 i = 0; i < 10; i++) {
                if (pPL->field_0x958->field_0x34) {
                    pPL->field_0x958->field_0x34->move();
                }
            }
            IdSys.dispSw((ID_CLASS)0x21, true);
            IdSys.dispSw((ID_CLASS)0x32, true);
            IdSys.dispSw((ID_CLASS)0x34, true);
            Cckpt.life_meter.fix(0);
            if (wk->field_0x224) {
                CamCtrl.startScope(NULL, NULL);
                CamCtrl.loadScopeParam();
            }
            if (wk->field_0x225) {
                Vec pos = { -38027.0f, 1891.0f, 11114.0f };
                Vec target = { -3573.0f, 2400.0f, 2113.0f };

                CamCtrl.HoldBinocular(wk->field_0x284, wk->field_0x288, &pos, &target);
                CamCtrl.SetBinocularRange(-0.05992f, 0.2645f, -0.2532f, 0.14943f);
            }
            if (wk->field_0x227 && ItemMgr.bulletNumCurrent()) {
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
            LightMgr.outSscrn(wk->field_0x224 == 2 ? 2 : CamCtrl.area_no != -1);
            if (wk->field_0x30 & 1) {
                SceEventEnd(0);
                wk->field_0x2c = 0;
            } else {
                pG->stop_flag[0] = wk->field_0x50;
                wk->field_0x2c = 0;
            }
            wk->field_0x30 = 0;
            if (isJapanese()) {
                cMes.setupFont(28, 28, (u8*)pG->field_0x44, 2);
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
    Flg_on(pG->field_0xb34c, no);
    pG->ope_mdt_no = no;
}

int OpeMdtSetInit()
{
    int no = SubScreenWk.field_0x39c;

    OpeSetMdtNo((OpeMdtNo)no);
    return no;
}

void OpeOwTypeSet(u8 type)
{
    pG->field_0xb348 = type;
    pG->field_0xb358[0] = 0;
}

/* The radio rings: the player takes it, then its screen opens. mode 1: without the movement. */
void OpeSetOpenTerm(OpeMdtNo no, u32 mode, float x, float y, float z, float ang)
{
    cPlayer* pl = pPL;
    SUB_SCREEN* wk = &SubScreenWk;

    wk->field_0x3d0 = 0;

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
    wk->field_0x39c = no;
    wk->ope_obj = NULL;
    OpeMdtSetInit();
    wk->field_0x3a0 = SndStrPlayBlock(1, snd_tbl[no], 0.0f);

    if (mode != 1) {
        pl->beginEvent(0);
        pl->setNoSuspend(1);
        pl->be_flag |= 0x200000;
        PlSetEyeMode(1);
        if (x != 0.0f) {
            wk->field_0x3b0 = pPL->pos;
            wk->field_0x3c0 = pPL->ang;
            pPL->setPos(x, y, z);
            pPL->setAng(0.0f, ang, 0.0f);
        }
        MotionSetCore(pl, &pl->motion, (void*)PlData(121), 0, 0, 0x201, 0);
        SceSleep(1);
        SYS_OFF(SYSTEM_FLAG_15);
        for (int i = 0; i < 21; i++) {
            if (Key.trg & 0x20000000) {
                goto cancel;
            }
            SceSleep(1);
        }

        wk->ope_obj = ObjMgr.createBack(11);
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
                goto cancel;
            }
            SceSleep(1);
        }
        goto open;
    cancel:
        OpeSetOpenTermCancel();
        goto end;
    } else {
        SYS_OFF(SYSTEM_FLAG_15);
        for (int i = 0; i < 60; i++) {
            SceSleep(1);
        }
        FadeOut(2, 10);
        while (FadeCheck(2) == 1) {
            SceSleep(1);
        }
        IdTexRelease((TEX_OWNER)7);
        IdSys.kill(0xFF, (ID_CLASS)0x28);
    }
open:
    SubScreenOpen((SS_OPEN_FLAG)0x20, SS_ATTR_FLAG_0);
    SubScreenWait(0);
    SceSleep(1);
end:
    OpeSetOpenTermEnd();
    if (x != 0.0f) {
        pPL->setPos(wk->field_0x3b0);
        pPL->setAng(wk->field_0x3c0);
    }
    SYS_OFF(SYSTEM_FLAG_15);
    SceEventEnd(0);
}

void OpeSetOpenTermCancel()
{
    SubScreenWk.field_0x3d0 = 1;
}

/* The player puts the radio away. */
void OpeSetOpenTermEnd()
{
    SUB_SCREEN* wk = &SubScreenWk;
    cPlayer* pl = pPL;

    SndStrStopBlock(wk->field_0x3a0);
    if (wk->ope_obj) {
        ObjMgr.destroy(wk->ope_obj);
        pl->setLeftHand(99);
        wk->ope_obj = NULL;
    }
    PlSetEyeMode(0);
    FadeIn(0, 3);
    FadeKill((FADE_NO)2);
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
