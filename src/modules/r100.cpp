/* Room 100: the road where the game begins: the car with the two policemen, the house with the first villager, the
   bridge */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "datactrl.h"
#include "em.h"
#include "em10.h"
#include "em_door.h"
#include "em_set.h"
#include "em_window.h"
#include "est.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "sscrn.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R100_SAVE_FLAG {
    RSF_MAN_MET = 3,
    RSF_HOUSE_LEFT = 4,              /* and somebody outside may have seen the player */
    RSF_BRIDGE_BROKEN = 10,          /* the man is dead, the car and the truck have fallen */
    RSF_HOUSE_SOUND_OFF = 12,
    RSF_STARTED = 13,
    RSF_BRIDGE_SEEN = 14,
    RSF_MOVIE_DONE = 15
};

/* What holds until the player leaves. */
enum R100_ROOM_FLAG {
    RMF_HOUSE_DOOR_CLOSE = 0,
    RMF_RADIO_END = 2
};

struct R100_WORK {
    TexRenderMng* tex_render;        /* 0x00 */
    cEm* man;                        /* 0x04: the man in the first house */
    cEm* em[7];                      /* 0x08: come after him; the first one only when the game is hard */
    u8 field_0x24[0x4];              /* 0x24 */
    cObj* car;                       /* 0x28: of the police */
    cObj* truck;                     /* 0x2C */
    cObj* police0;                   /* 0x30: the two at the car */
    cObj* police1;                   /* 0x34 */
    cObj* tree;                      /* 0x38 */
    u8 field_0x3c[0x44];             /* 0x3C */
    int talk_time;                   /* 0x80: until the two stand still again */
    u32 talk_snd;                    /* 0x84 */
};

/* Gives an enemy the data file of his kind. */
#define ReadEmData(em, id)                                     \
    do {                                                       \
        cEm* p = (em);                                         \
        p->motion_data = (u32*)EmReadSearch(id, NULL, 0);      \
    } while (0)

static TEXBLEND_TBL tex_blend;
static R100_WORK* pWork;

static Vec voice_pos = { -78589.0f, 860.0f, -36700.0f };

static const AtEffInfo eff_info0 = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};
static const AtEffInfo eff_info1 = {
    0, 0xD6, 0, 1, 0xF, 0, 0xB, 0, 0xC, 1, 0xE, 1, 0xE, 0, 0x36, 0, 0x27
};
static const AtEffInfo eff_info2 = {
    2, 0xD6, 0, 0xD6, 0, 0xD6, 0, 0xD6, 0, 0xD6, 0, 0xD6, 0, 0xD6, 0, 0xD6, 0
};

static void lockMes();
static void setEnemies();
static void bridgeTask(int arg);
static void startTask();
static void doorTask();
static void windowTask();
static void movieTask();
static void musicTask();
static void houseTask();
static void manDeadTask(cEm* em);
static void setCarFallen();
static void setLateEnemies();
static void doorMes();
static void carMes();
static void manMes();
static void policeTask0();
static void policeTask1();
static void cliffMes();
static void policeTask2();
static void setTexBlend();
void Evt_R100S40_Func(Event* evt, u32 no);
void Evt_R100S20_Func(Event* evt, u32 no);
void Evt_R100S03_Func(Event* evt, u32 no);
static void radioStrTask();
static void radioTask();
static void volumeUp();
static void volumeReset();

static void lockMes()
{
    SceMesSet(0x15, 0, 1, 100, mesBottom());
    SceExit();
}

void R100Init()
{
    SYS_OFF(SYSTEM_FLAG_15);
    pWork = (R100_WORK*)mem_calloc(sizeof(R100_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(0x12, NULL, 0);
    EmReadSearch(0x2A, NULL, 0);
    EmReadSearch(0x21, NULL, 0);
    {
        Vec pos = { 45442.0f, -430.0f, -8800.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        MODULE_DAT* mod = SearchEmModule(0x12);
        if (mod) {
            cEm em;
            cEm* p = &em;
            em.motion_data = mod->data;
            pWork->tree = SetObjSmd(DataAdr(pG->room_data, 47), DataAdr(pG->room_data, 48), pos, ang, 0x10, true);
            pWork->tree->be_flag |= BE_NO_CLIP;
            cObj* obj = SetObjSmd(DataAdr(pG->room_data, 49), (u32)EmMotion(p, 597), pos, ang, 0x10, true);
            obj->be_flag |= BE_NO_CLIP;
            SetSstDispFlag(0x12, 1);
        }
    }
    SmdGetObjPtr(0x37)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x38)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x23)->be_flag |= BE_TRANS;
    SmdGetObjPtr(0x44)->be_flag |= BE_TRANS;
    setTexBlend();
    SceAtSetEnable(1, false);
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        EM_LIST list;

        list.id = 0x12;
        list.type = 0;
        list.set_no = 0x13;
        list.em_flag = 0x21000020;
        list.pos_x = -7763;
        list.pos_y = 86;
        list.pos_z = -3650;
        list.ang_x = 0;
        list.ang_y = 0x2000;
        list.ang_z = 0;
        list.hp = 500;
        list.guard_r = 10;
        list.character = 0;
        pWork->man = EmSetEvent(&list);
        cEm em;
        ReadEmData(&em, 0x12);
        EvtMgr.SetBin("em/pl07/pl0700a.bin", DataAdr(pG->room_data, 36), 0, 2);
        EvtMgr.SetBin("em/pl07/pl0700.bin", DataAdr(pG->room_data, 34), 0, 2);
        EvtMgr.SetBin("em/pl07/pl0700.tpl", DataAdr(pG->room_data, 35), 0, 2);
        EvtMgr.SetBin("obj/objmodel/obm2a00.bin", DataAdr(pG->room_data, 27), 0, 2);
        EvtMgr.SetBin("obj/objmodel/obm2a00.tpl", DataAdr(pG->room_data, 28), 0, 2);
    }
    EvtMgr.SetFunc("evt_r100s03_func", (u32)Evt_R100S03_Func);
    EvtMgr.SetFunc("evt_r100s20_func", (u32)Evt_R100S20_Func);
    EvtMgr.SetFunc("evt_r100s40_func", (u32)Evt_R100S40_Func);
    Vec pos;
    Vec ang;
    cObj* obj;
    pos.x = -102497.0f;
    pos.y = -687.0f;
    pos.z = 1953.0f;
    ang.x = 0.0f;
    ang.y = 0.8123286f;
    ang.z = 0.0f;
    pWork->car = obj = SetObjSmd(DataAdr(pG->room_data, 27), DataAdr(pG->room_data, 28), pos, ang, 0x10, true);
    if (!obj) {
        return;
    }
    pWork->car->be_flag |= BE_FOOT_SHADOW;
    pWork->car->parts[10].ang.x = RAD(25.0f);
    pWork->car->parts[11].sca.x = 0.0f;
    pWork->car->parts[11].sca.y = 0.0f;
    pWork->car->parts[11].sca.z = 0.0f;
    pWork->car->parts[13].sca.x = 0.0f;
    pWork->car->parts[13].sca.y = 0.0f;
    pWork->car->parts[13].sca.z = 0.0f;
    pWork->car->parts[15].sca.x = 0.0f;
    pWork->car->parts[15].sca.y = 0.0f;
    pWork->car->parts[15].sca.z = 0.0f;
    pWork->car->partsMatCalc();
    obj->setNoSuspend(0);
    pos.x = -60821.0f;
    pos.y = -55.0f;
    pos.z = -17230.0f;
    ang.x = 0.0f;
    ang.y = -1.5009831f;
    ang.z = 0.0f;
    pWork->truck = obj = SetObjSmd(DataAdr(pG->room_data, 29), DataAdr(pG->room_data, 30), pos, ang, 0x10, true);
    if (!obj) {
        return;
    }
    pWork->truck->be_flag |= BE_FOOT_SHADOW;
    obj->setNoSuspend(0);
    if (RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        setCarFallen();
        setLateEnemies();
        SceAtSetEnable(1, true);
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)bridgeTask, NULL, 1);
    } else {
        SetSstDispFlag(0x11, 0);
        pos.x = -102497.0f;
        pos.y = -687.0f;
        pos.z = 1953.0f;
        ang.x = 0.0f;
        ang.y = 0.8123286f;
        ang.z = 0.0f;
        pWork->police0 = obj = SetObjSmd(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), pos, ang, 0x10, true);
        if (!obj) {
            return;
        }
        cModelInfo* info;
        info = ModInfoMgr.create(DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38));
        if (info) {
            obj->addModel(info);
        }
        pWork->police0->ot_kind = 4;
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 41), NULL, 0, 5, 0);
        obj->setNoSuspend(0);
        pWork->police1 = obj = SetObjSmd(DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 35), pos, ang, 0x10, true);
        if (!obj) {
            return;
        }
        info = ModInfoMgr.create(DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40));
        if (info) {
            obj->addModel(info);
        }
        pWork->police1->ot_kind = 4;
        MotionSetCore(obj, &obj->motion, (void*)DataAdr(pG->room_data, 42), NULL, 0, 5, 0);
        obj->setNoSuspend(0);
    }
    SceAtSetEnable(10, false);
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        if (pWork->man && pWork->man != errEm) {
            SceExecLinkEmDead(pWork->man, 20, (void*)manDeadTask, pWork->man, 0);
        }
    } else {
        setEnemies();
    }
    if (!RSF_CK(pG->room_no, RSF_MAN_MET)) {
        SceAtSetEnable(10, true);
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)houseTask, NULL, 2);
    } else {
        cEm* em = pWork->man;
        if (em && em != errEm) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x10;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            em->em_flag |= 1;
        }
    }
    SceExec(SCE_TASK_ANY, (void*)windowTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)musicTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0x15, SCE_LEVEL_ANY, 0, (void*)movieTask, NULL, 1);
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)carMes, NULL, 1);
    SceAtDataSet_exec(0x19, SCE_LEVEL_ANY, 0, (void*)policeTask0, NULL, 1);
    SceAtDataSet_exec(0x1A, SCE_LEVEL_ANY, 0, (void*)policeTask1, NULL, 1);
    SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)doorMes, NULL, 1);
    SceAtSetEnable(11, false);
    SceAtDataSet_exec(0x1B, SCE_LEVEL_ANY, 0, (void*)policeTask2, NULL, 1);
    if (RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        SceAtSetEnable(12, false);
        SceAtSetEnable(0x19, false);
        SceAtSetEnable(0x1A, false);
        SceAtDataSet_exec(0x18, SCE_LEVEL_ANY, 0, (void*)cliffMes, NULL, 1);
        SceAtSetEnable(0x1C, true);
        SceAtSetEnable(0x1E, false);
    } else {
        SceAtSetEnable(0x1C, false);
        SceAtSetEnable(0x1E, true);
    }
    if (!RSF_CK(pG->room_no, RSF_STARTED)) {
        RSF_ON(pG->room_no, RSF_STARTED);
        SeAtSetOnOff(2, 0);
        SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)2, &eff_info0);
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)4, &eff_info1);
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)5, &eff_info2);
    SceAtDataSet_exec(0x16, SCE_LEVEL_ANY, 0, (void*)radioTask, NULL, 1);
    SceAtDataSet_exec(0x22, SCE_LEVEL_ANY, 0, (void*)volumeUp, NULL, 1);
    SceAtDataSet_exec(0x23, SCE_LEVEL_ANY, 0, (void*)volumeReset, NULL, 1);
    if (SCF_CK(SCENARIO_FLAG_5A)) {
        SceAtSetEnable(1, false);
    }
}

void R100Main()
{
    if (!RSF_CK(pG->room_no, 0) && SceAtHitCheck(6)) {
        RSF_ON(pG->room_no, 0);
    }
    if (!RSF_CK(pG->room_no, 1) && (SceAtHitCheck(7) || SceAtHitCheck(8))) {
        RSF_ON(pG->room_no, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_HOUSE_SOUND_OFF) && RSF_CK(pG->room_no, RSF_MAN_MET) && !SceAtHitCheck(13) && !STA_CK(STATUS_FLAG_13)) {
        RSF_ON(pG->room_no, RSF_HOUSE_SOUND_OFF);
        SndStrReq(1, 4, 4, 400, 0, 0.0f);
        SndStrReq(1, 5, 4, 400, 0, 0.0f);
        SndStrReq(1, 6, 4, 400, 0, 0.0f);
    }
    /* The player can talk to the two at the car. */
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        if (pWork->talk_time) {
            pWork->talk_time--;
            if (pWork->talk_time == 0) {
                MotionSetCore(pWork->police0, &pWork->police0->motion, (void*)DataAdr(pG->room_data, 41), NULL, 10, 5, 0);
                MotionSetCore(pWork->police1, &pWork->police1->motion, (void*)DataAdr(pG->room_data, 42), NULL, 10, 5, 0);
            }
        } else if (STA_CK(STATUS_FLAG_40) && (Key.trg & 0x80) && pWork->police0 && pWork->police1) {
            if (Flg_ck(pG->loop_flag, 1)) {
                MotionSetCore(pWork->police0, &pWork->police0->motion, (void*)DataAdr(pG->room_data, 51), NULL, 10, 5, 0);
                pWork->talk_snd = SndCall(6, 6, &pWork->police0->pos, 0, 0, NULL);
                cMes.MesSet(0x34, 100, mesBottom() - 8, 0x52, 0, 0, 4);
            } else {
                MotionSetCore(pWork->police1, &pWork->police1->motion, (void*)DataAdr(pG->room_data, 52), NULL, 10, 5, 0);
                pWork->talk_snd = SndCall(6, 5, &pWork->police0->pos, 0, 0, NULL);
                cMes.MesSet(0x33, 100, mesBottom() - 8, 0x52, 0, 0, 4);
            }
            pWork->talk_time = (u32)MotionGetMaxFrame(&pWork->police0->motion);
        }
    }
}

static void setEnemies()
{
    if (pG->level >= 4) {
        pWork->em[0] = EmSetFromList2(3, 1);
    }
    pWork->em[1] = EmSetFromList2(4, 1);
    pWork->em[2] = EmSetFromList2(5, 1);
    pWork->em[3] = EmSetFromList2(0x12, 1);
    pWork->em[4] = EmSetFromList2(0x13, 1);
    pWork->em[5] = EmSetFromList2(0x26, 1);
    pWork->em[6] = EmSetFromList2(0x27, 1);
}

/* Looks down where the bridge was. */
static void bridgeTask(int arg)
{
    if (RSF_CK(pG->room_no, RSF_BRIDGE_SEEN)) {
        pWork->car->setNoSuspend(1);
        pWork->truck->setNoSuspend(1);
        SceEventStart(false);
        CamCtrl.CutCall(9);
        SceMesSet(0x28, 0x20, 1, 100, mesBottom());
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    } else {
        RSF_ON(pG->room_no, RSF_BRIDGE_SEEN);
        Vec pos = pPL->pos;
        SceEventStart(false);
        if (SndStrStatusCk(1, 10, 0x10)) {
            SndStrReq(1, 10, 8, 0, 0, 0.0f);
            do {
                if (!SndStrStatusCk(1, 10, 0x10)) {
                    break;
                }
                SceSleep(1);
            } while (1);
        }
        SndRoomStrStop(3);
        pWork->car->setNoSuspend(1);
        pWork->truck->setNoSuspend(1);
        EvtMgr.EvtReadExec("event/evd/r100s30.evd", 0, 0);
        SceEventEnd(0);
        pPL->setPos(pos);
    }
    SceExit();
}

/* The game begins. */
static void startTask()
{
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(1);
    SmdGetObjPtr(0x44)->be_flag &= ~BE_TRANS;
    STA_ON(STATUS_FLAG_34);
    DPF_ON(DISP_FLAG_0E);
    bool skip = SYS_CK(SYSTEM_FLAG_19) != 0;
    if (!SYS_CK(SYSTEM_FLAG_19) && !SCF_CK(SCENARIO_FLAG_3B)) {
        EvtMgr.EvtReadExec("event/evd/r100s40.evd", 0, 0);
    } else {
        SYS_OFF(SYSTEM_FLAG_15);
    }
    SmdGetObjPtr(0x44)->be_flag |= BE_TRANS;
    STA_OFF(STATUS_FLAG_34);
    pPL->setPos(-99685.0f, -484.0f, -1343.0f);
    pPL->setAng(0.0f, 2.246f, 0.0f);
    SceEventEnd(0);
    DPF_OFF(DISP_FLAG_0E);
    if (!skip && !SCF_CK(SCENARIO_FLAG_3B)) {
        OpeSetOpenTerm((OpeMdtNo)0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    OpeSetMdtNo((OpeMdtNo)0);
    SeAtSetOnOff(2, 1);
    SndBgmTblSet(0x100, 1);
    SndRoomBgmStart(0, 0);
    SndRoomBgmStart(1, 0);
    SceExit();
}

/* The door of the house: open until the man was met, then closed until somebody outside has seen the player. */
static void doorTask()
{
    cEmDoor* door;

    if (!getRoomEtcDoor(2, &door, 1)) {
        SceExit();
    }
    while (!RSF_CK(pG->room_no, RSF_MAN_MET)) {
        door->setOpenLock(0);
        SceSleep(1);
    }
    int close = 0;
    RMF_OFF(RMF_HOUSE_DOOR_CLOSE);
    while (!RSF_CK(pG->room_no, RSF_HOUSE_LEFT)) {
        if (RMF_CK(RMF_HOUSE_DOOR_CLOSE)) {
            close = 1;
        }
        if (close == 1) {
            if (Flg_ck(pG->loop_flag, 0)) {
                SndCall(6, 0x28, &door->pos, 0, 0, NULL);
            }
            break;
        }
        if (RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
            cEm* em0 = pWork->em[0];
            cEm* em1 = pWork->em[1];
            cEm* em2 = pWork->em[2];
            if (pG->level >= 4 && em0 != errEm) {
                if (((cEm10*)em0)->ckFindPL() == 1) {
                    close = 1;
                }
            }
            if (em1 != errEm) {
                if (((cEm10*)em1)->ckFindPL() == 1) {
                    close = 1;
                }
            }
            if (em2 != errEm) {
                if (((cEm10*)em2)->ckFindPL() == 1) {
                    close = 1;
                }
            }
        }
        door->setOpenLock(0);
        SceSleep(1);
    }
    int time = 0;
    while (!RSF_CK(pG->room_no, RSF_HOUSE_LEFT)) {
        door->setCloseLock();
        SceSleep(1);
        time++;
        if (time == 20) {
            SceAtSetEnable(11, true);
        }
    }
    SceAtSetEnable(11, false);
    door->setNormal();
    SceExit();
}

/* The windows of the house, and whether the player has left it. */
static void windowTask()
{
    cEmWindow* window0;
    cEmWindow* window1;

    if (!getRoomEtcWindow(0, &window0, 1)) {
        SceExit();
    }
    if (!getRoomEtcWindow(1, &window1, 1)) {
        SceExit();
    }
    while (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        window0->SetEnableFence(false, (cEmWindow::EnableFenceFlag)0);
        window1->SetEnableFence(false, (cEmWindow::EnableFenceFlag)0);
        SceSleep(1);
    }
    window0->SetEnableFence(true, (cEmWindow::EnableFenceFlag)0);
    window1->SetEnableFence(true, (cEmWindow::EnableFenceFlag)0);
    while (!RSF_CK(pG->room_no, RSF_HOUSE_LEFT)) {
        if (!Flg_ck(pG->loop_flag, 0)) {
            RSF_ON(pG->room_no, RSF_HOUSE_LEFT);
            if (pG->level >= 4 && pWork->em[0] != errEm) {
                pWork->em[0]->em_flag |= 0x80;
            }
            if (pWork->em[1] != errEm) {
                pWork->em[1]->em_flag |= 0x80;
            }
            if (pWork->em[2] != errEm) {
                pWork->em[2]->em_flag |= 0x80;
            }
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void movieTask()
{
    SceAtSetEnable(0x15, false);
    if (!RSF_CK(pG->room_no, RSF_MOVIE_DONE)) {
        RSF_ON(pG->room_no, RSF_MOVIE_DONE);
        SceEventStart(false);
        pPL->setPos(-80540.0f, -8.0f, -12073.0f);
        pPL->setAng(0.0f, 2.99f, 0.0f);
        Sofdec.Initialize("movie/r100c00.sfd", 0);
        SceEventEnd(0);
        SndRoomBgmMuteAll(false, 0);
    }
    SceExit();
}

/* The noise of the man in the house, later the music while somebody near has seen the player. */
static void musicTask()
{
    float near_dist = 900000000.0f;
    int play = 0;
    int start = 1;
    int hold = 0;
    int time = (u8)(Rnd() % 45) + 60;

    while (!RSF_CK(pG->room_no, RSF_MAN_MET)) {
        if (Flg_ck(pG->loop_flag, 0)) {
            time--;
            if (time <= 0) {
                time = (u8)(Rnd() % 30) * 5 + 180;
                SndCall(6, 0, &voice_pos, 0, 0, NULL);
            }
        }
        SceSleep(1);
    }
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        start = 0;
        hold = 1;
        while (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
            SceSleep(1);
        }
    }
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
            cEm* em0 = pWork->em[0];
            cEm* em1 = pWork->em[1];
            cEm* em2 = pWork->em[2];
            cEm* em3 = pWork->em[3];
            cEm* em4 = pWork->em[4];
            cEm* em5 = pWork->em[5];
            cEm* em6 = pWork->em[6];
            int find = 0;
            if (pG->level >= 4 && em0 != errEm && ((cEm10*)em0)->ckFindPL() == 1 && em0->pl_dist < near_dist) {
                find = 1;
            }
            if (em1 != errEm && ((cEm10*)em1)->ckFindPL() == 1 && em1->pl_dist < near_dist) {
                find = 1;
            }
            if (em2 != errEm && ((cEm10*)em2)->ckFindPL() == 1 && em2->pl_dist < near_dist) {
                find = 1;
            }
            if (em3 != errEm && ((cEm10*)em3)->ckFindPL() == 1 && em3->pl_dist < near_dist) {
                find = 1;
            }
            if (em4 != errEm && ((cEm10*)em4)->ckFindPL() == 1 && em4->pl_dist < near_dist) {
                find = 1;
            }
            if (em5 != errEm && ((cEm10*)em5)->ckFindPL() == 1 && em5->pl_dist < near_dist) {
                find = 1;
            }
            if (em6 != errEm && ((cEm10*)em6)->ckFindPL() == 1 && em6->pl_dist < near_dist) {
                find = 1;
            }
            if (RSF_CK(pG->room_no, RSF_HOUSE_LEFT)) {
                start = 1;
            }
            if (start == 0) {
                if (find) {
                    start = 1;
                }
            }
            if (start == 1) {
                if (!find) {
                    hold = 0;
                }
            }
            if (find == 1 || hold == 1) {
                SndRoomStrStart(1, 0, true);
                play = 1;
            } else if (play == 1) {
                play = 0;
                SndRoomStrStop(3);
                SceSleep(150);
            }
        }
        SceSleep(1);
    }
}

/* The player meets the man in the house. */
static void houseTask()
{
    SceEventStart(false);
    SceAtSetEnable(10, false);
    RSF_ON(pG->room_no, RSF_MAN_MET);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(2);
    EvtMgr.EvtReadExec("event/evd/r100s03.evd", 0, 0);
    STA_OFF(STATUS_FLAG_73);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(2);
    cEm* em = pWork->man;
    if (em && em != errEm) {
        Vec pos;
        Vec ang;

        em->em_flag |= 1;
        pos.x = -79116.0f;
        pos.y = 860.0f;
        pos.z = -38890.0f;
        em->setPos(pos);
        ang.x = 0.0f;
        ang.y = -1.39f;
        ang.z = 0.0f;
        em->setAng(ang);
        pos.x = -82910.0f;
        pos.y = 860.0f;
        pos.z = -38480.0f;
        pPL->setPos(pos);
        ang.x = 0.0f;
        ang.y = 1.75f;
        ang.z = 0.0f;
        pPL->setAng(ang);
    }
    pPL->cCoord::matUpdate();
    SceSleep(1);
    SYS_OFF(SYSTEM_FLAG_15);
    SceEventEnd(0);
    SceExit();
}

/* The man is dead: the car and the truck have fallen from the bridge, others come. */
static void manDeadTask(cEm* em)
{
    if (em && em != errEm) {
        em->setNoSuspend(0);
    }
    while (em->checkStatus(EM_STATUS_5)) {
        SceSleep(1);
    }
    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    SceEventStart(false);
    SndRoomStrStop(0);
    DC.setAramSort(false);
    setEnemies();
    EvtMgr.EvtReadExec("event/evd/r100s20.evd", 0, 0);
    STA_OFF(STATUS_FLAG_73);
    SYS_ON(SYSTEM_FLAG_15);
    if (pG->level >= 4 && pWork->em[0] != errEm) {
        pWork->em[0]->setNoSuspend(0);
    }
    pWork->em[1]->setNoSuspend(0);
    pWork->em[2]->setNoSuspend(0);
    pWork->em[1]->em_flag |= 1;
    pWork->em[2]->em_flag |= 1;
    EM_LIST* list;
    list = &pG->em_list[4];
    list->set_no = 0;
    list = &pG->em_list[5];
    list->set_no = 0;
    setCarFallen();
    SceSleep(1);
    setLateEnemies();
    Vec area[4];
    area[0].x = 750.0f;
    area[0].y = 0.0f;
    area[0].z = -750.0f;
    area[1].x = 750.0f;
    area[1].y = 0.0f;
    area[1].z = 750.0f;
    area[2].x = -750.0f;
    area[2].y = 0.0f;
    area[2].z = 750.0f;
    area[3].x = -750.0f;
    area[3].y = 0.0f;
    area[3].z = -750.0f;
    SceAtCreateExecAt(em, area, 1000.0f, 1, 8, 1, 1, area[0].y, area[0].y, 1, SCE_LEVEL_ANY, (void*)manMes, NULL, 2);
    SceAtSetEnable(1, true);
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)bridgeTask, NULL, 1);
    SetSstDispFlag(0x11, 1);
    SceAtSetEnable(12, false);
    SceAtSetEnable(0x19, false);
    SceAtSetEnable(0x1A, false);
    SceAtDataSet_exec(0x18, SCE_LEVEL_ANY, 0, (void*)cliffMes, NULL, 1);
    SceAtSetEnable(0x1C, true);
    SceAtSetEnable(0x1E, false);
    RSF_ON(pG->room_no, RSF_BRIDGE_BROKEN);
    SCF_ON(SCENARIO_FLAG_11);
    SYS_OFF(SYSTEM_FLAG_15);
    DC.setAramSort(true);
    SceEventEnd(0);
    OpeSetOpenTerm((OpeMdtNo)1, 0, -81500.0f, 860.0f, -38900.0f, 1.6f);
    SceExit();
}

/* The car and the truck lie in the river, the bridge is broken. */
static void setCarFallen()
{
    Vec pos;
    Vec ang;

    pos.x = -120225.0f;
    pos.y = -14319.0f;
    pos.z = -2131.0f;
    ang.x = -0.15936601f;
    ang.y = 0.89320713f;
    ang.z = 3.466608f;
    pWork->car->setPos(pos);
    pWork->car->setAng(ang);
    pWork->car->parts[11].sca.x = 0.0f;
    pWork->car->parts[11].sca.y = 0.0f;
    pWork->car->parts[11].sca.z = 0.0f;
    pWork->car->parts[12].sca.x = 0.0f;
    pWork->car->parts[12].sca.y = 0.0f;
    pWork->car->parts[12].sca.z = 0.0f;
    pWork->car->parts[13].sca.x = 0.0f;
    pWork->car->parts[13].sca.y = 0.0f;
    pWork->car->parts[13].sca.z = 0.0f;
    pWork->car->parts[14].sca.x = 0.0f;
    pWork->car->parts[14].sca.y = 0.0f;
    pWork->car->parts[14].sca.z = 0.0f;
    pWork->car->parts[16].sca.x = 0.0f;
    pWork->car->parts[16].sca.y = 0.0f;
    pWork->car->parts[16].sca.z = 0.0f;
    pWork->car->parts[15].sca.x = 1.0f;
    pWork->car->parts[15].sca.y = 1.0f;
    pWork->car->parts[15].sca.z = 1.0f;
    pWork->car->partsMatCalc();
    pos.x = -120022.0f;
    pos.y = -14319.272f;
    pos.z = 5740.0f;
    ang.x = 5.049744f;
    ang.y = 0.09086184f;
    ang.z = -1.1017915f;
    pWork->truck->setPos(pos);
    pWork->truck->setAng(ang);
    SceAtSetEnable(4, false);
    SceAtSetEnable(0x26, false);
    SceAtSetEnable(0x27, false);
    SceAtSetEnable(5, false);
    SceAtSetEnable(0x25, false);
    SmdGetObjPtr(0x23)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x44)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x37)->be_flag |= BE_TRANS;
    SmdGetObjPtr(0x38)->be_flag |= BE_TRANS;
    if (pWork->police0) {
        pWork->police0->be_flag &= ~BE_TRANS;
    }
    if (pWork->police1) {
        pWork->police1->be_flag &= ~BE_TRANS;
    }
}

/* Those on the way to the village */
static void setLateEnemies()
{
    EmSetFromList2(9, 1);
    EmSetFromList2(10, 1);
    EmSetFromList2(11, 1);
    EmSetFromList2(12, 1);
    EmSetFromList2(13, 1);
    EmSetFromList2(14, 1);
    EmSetFromList2(0x1D, 1);
    if (pG->clear_cnt == 0) {
        cEm* em;

        em = EmSetFromList2(6, 1);
        if (em != errEm) {
            ((cEm10*)em)->setEvtMotion(DataAdr(pG->room_data, 44), 0, 0, 0);
        }
        em = EmSetFromList2(7, 1);
        if (em != errEm) {
            ((cEm10*)em)->setEvtMotion(DataAdr(pG->room_data, 45), 0, 0, 0);
        }
        em = EmSetFromList2(8, 1);
        if (em != errEm) {
            ((cEm10*)em)->setEvtMotion(DataAdr(pG->room_data, 46), 0, 0, 0);
        }
    }
}

static void doorMes()
{
    SndCall(6, 0x29, NULL, 0, 0, NULL);
    SceMesSet(11, 0, 1, 100, mesBottom());
    SceExit();
}

static void carMes()
{
    SceMesSet(12, 0, 1, 100, mesBottom());
    SceExit();
}

/* Looks at the dead man. */
static void manMes()
{
    CamCtrl.StartLookDownEm(pWork->man);
    SceEventStart(true);
    pWork->man->setNoSuspend(1);
    SceMesSet(13, 0x20, 1, 100, mesBottom());
    SceEventEnd(0);
    CamCtrl.EndLookDownEm();
    SceExit();
}

static void policeTask0()
{
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        pWork->car->setNoSuspend(1);
        pWork->police0->setNoSuspend(1);
        pWork->police1->setNoSuspend(0);
        STA_ON(STATUS_FLAG_34);
        if (pWork->talk_snd != 0xFFFFFFFF) {
            SndStop(pWork->talk_snd, 0);
        }
        EvtMgr.EvtReadExec("event/evd/r100s41.evd", 0, 8);
        SndRoomBgmMuteAll(false, 0);
        pWork->police1->setNoSuspend(0);
        pWork->police0->setNoSuspend(0);
        pWork->car->setNoSuspend(0);
        pWork->truck->setNoSuspend(0);
        STA_OFF(STATUS_FLAG_34);
    }
    SceExit();
}

static void policeTask1()
{
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        pWork->car->setNoSuspend(1);
        pWork->police1->setNoSuspend(1);
        pWork->police0->setNoSuspend(0);
        STA_ON(STATUS_FLAG_34);
        if (pWork->talk_snd != 0xFFFFFFFF) {
            SndStop(pWork->talk_snd, 0);
        }
        EvtMgr.EvtReadExec("event/evd/r100s43.evd", 0, 8);
        SndRoomBgmMuteAll(false, 0);
        pWork->police1->setNoSuspend(0);
        pWork->police0->setNoSuspend(0);
        pWork->car->setNoSuspend(0);
        pWork->truck->setNoSuspend(0);
        STA_OFF(STATUS_FLAG_34);
    }
    SceExit();
}

static void cliffMes()
{
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        SceMesSet(15, 0, 1, 100, mesBottom());
    } else if (!RSF_CK(pG->room_no, RSF_BRIDGE_SEEN)) {
        bridgeTask(0);
    } else {
        SceEventStart(false);
        CamCtrl.CutCall(8);
        SceMesSet(14, 0x20, 1, 100, mesBottom());
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    }
    SceExit();
}

static void policeTask2()
{
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_BROKEN)) {
        Vec pos;
        pos.x = -112251.0f;
        pos.y = -193.0f;
        pos.z = -4420.0f;
        pPL->setPos(pos);
        pWork->car->setNoSuspend(1);
        pWork->car->ot_kind = 1;
        pWork->police0->setNoSuspend(0);
        pWork->police1->setNoSuspend(0);
        STA_ON(STATUS_FLAG_34);
        EvtMgr.EvtReadExec("event/evd/r100s44.evd", 0, 8);
        SndRoomBgmMuteAll(false, 0);
        pWork->police1->setNoSuspend(0);
        pWork->police0->setNoSuspend(0);
        pWork->car->setNoSuspend(0);
        pWork->truck->setNoSuspend(0);
        STA_OFF(STATUS_FLAG_34);
    }
    SceExit();
}

/* The water of the river */
static void setTexBlend()
{
    TEXBLEND_TBL* tbl = &tex_blend;
    cObj* obj;

    if (GetTexRenderMgr(&pWork->tex_render)) {
        tbl->num = 1;
        tbl->field_0x01 = 0;
        tbl->tex[0].no = 0xF7;
        tbl->tex[0].render_no = pWork->tex_render->no;
        pWork->tex_render->type = (RTX_REPTYPE)1;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, pWork->tex_render->est_flag | 1, 0, NULL, NULL);
        TexRenderMng* render = pWork->tex_render;
        render->width = 64;
        render->height = 64;
    }
    obj = SmdGetObjPtr(0);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 30;
    obj->overlay_rate = 0x80;
    obj = SmdGetObjPtr(1);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 30;
    obj->overlay_rate = 0x80;
}

void Evt_R100S40_Func(Event* evt, u32 no)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
    case EVT_FUNC_MOVE:
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        SCF_ON(SCENARIO_FLAG_3B);
        break;
    }
}

void Evt_R100S20_Func(Event* evt, u32 no)
{
}

void Evt_R100S03_Func(Event* evt, u32 no)
{
}

static void radioStrTask()
{
    SndRoomStrVolSet(1, 200);
    u32 str = SndStrReq(0, 0x12, 3, 0, 0, 0.0f);
    SceSleep(1);
    while (SndStrStatusCk(str, 0x16) && !RMF_CK(RMF_RADIO_END)) {
        SceSleep(1);
    }
    SndStrReq(str, 8, 0, 0);
    SndRoomStrVolSet(45, 200);
    SceExit();
}

/* A close look, with a sound as long as it lasts. */
static void radioTask()
{
    RMF_OFF(RMF_RADIO_END);
    SceExec(SCE_TASK_ANY, (void*)radioStrTask, NULL, 2, SCE_PRIORITY_2, NULL);
    SceUpCut(0x2F, 11, -1, (UP_CUT_ATTR)0);
    RMF_ON(RMF_RADIO_END);
    SceExit();
}

static void volumeUp()
{
    SndRoomStrVolSet(45, 400);
    SceExit();
}

static void volumeReset()
{
    SndRoomStrVolReset(400);
    SceExit();
}
