#include "mercenaries.h"
#include "cam_ctrl.h"
#include "card.h"
#include "cdataswap.h"
#include "cockpit.h"
#include "dvd.h"
#include "fade_white.h"
#include "flag.h"
#include "game.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "include_asm.h"
#include "libc.h"
#include "main_mem.h"
#include "mes.h"
#include "motion.h"
#include "obj.h"
#include "option.h"
#include "pad.h"
#include "player.h"
#include "ps2snd.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/mercenaries.cpp"

enum {
    ID_MERC = 0x22,
    ID_MERC_RESULT = 0x28,
    ID_MERC_MES = 0x2C
};

/* MercSysWork::flag */
enum {
    MERC_FLAG_COMPLETE = 6,
    MERC_FLAG_COMBO_START,
    MERC_FLAG_COMBO_END,
    MERC_FLAG_BONUS_START,
    MERC_FLAG_BONUS_END,
    MERC_FLAG_ADD_POINT,
    MERC_FLAG_TIME_WARN,
    MERC_FLAG_ADD_TIME
};

/* The units of ID_MERC */
enum {
    UNIT_TIME = 0x00,
    UNIT_ADD_TIME = 0x10,
    UNIT_POINT = 0x20,
    UNIT_COMBO = 0x30,
    UNIT_BONUS = 0x40,
    UNIT_BONUS_POINT = 0x51,
    UNIT_ADD_POINT = 0x60
};

#define offsetof(type, member) ((u32)&((type*)0)->member)

#define SYS_FLAG_COMPLETE 2
#define STATUS_FLAG_END 0x100000
#define KEY_OK 0x80000000

#define MERCE_TYPE_NUM 10
#define COMBO_NUM 10
#define RANK_NUM 6
#define POINT_MAX 9999999

/* The flags that a good rank in each stage sets, here and in the save data. */
u32 mercSysGetFlag[MERC_STAGE_NUM] = { 2, 3, 4, 5 };
u32 extFlagTbl[MERC_STAGE_NUM] = { 4, 6, 5, 7 };

/* The points for each rank */
u32 RankTbl[MERC_STAGE_NUM][RANK_NUM] = {
    { 0, 1, 10000, 20000, 30000, 60000 },
    { 0, 1, 10000, 20000, 30000, 60000 },
    { 0, 1, 10000, 20000, 30000, 60000 },
    { 0, 1, 10000, 20000, 30000, 60000 },
};

static int start_min = 2;
static int start_sec = 0;
static int start_csec = 0;
static u32 bonus_point = 1000;
static int combo_time = 300;
static int combo_warn_time = 120;
static int bonus_warn_time = 120;
static u32 swap_margin = 0x20000;

/* The points for the first, second ... enemy of a combo */
static const u32 point_tbl[MERCE_TYPE_NUM][COMBO_NUM] = {
    { 300, 320, 350, 400, 500, 550, 600, 650, 700, 1000 },
    { 300, 320, 350, 400, 500, 550, 600, 650, 700, 1000 },
    { 5000, 5500, 6000, 6500, 7000, 7500, 8000, 8500, 9000, 9500 },
    { 300, 320, 350, 400, 500, 550, 600, 650, 700, 1000 },
    { 300, 320, 350, 400, 500, 550, 600, 650, 700, 1000 },
    { 7000, 7500, 8000, 8500, 9000, 9500, 10000, 10500, 11000, 11500 },
    { 300, 320, 350, 400, 500, 550, 600, 650, 700, 1000 },
    { 300, 320, 350, 400, 500, 550, 600, 650, 700, 1000 },
    { 10000, 10500, 11000, 11500, 12000, 12500, 13000, 13500, 14000, 14500 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
static const u32 base_point_tbl[MERCE_TYPE_NUM] = { 300, 300, 5000, 300, 300, 7000, 300, 300, 10000, 0 };

MercSysWork MercSysWk;
MercID mercId;

/* The height at which a message of one line stands. */
#define mesBottom() (336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->getHeight() - 1)

static inline void setMes(u32 mes, u32 attr)
{
    SceMesSet(mes, attr, 1, 100, mesBottom());
}

int MercSysInitStage()
{
    MercSysWork* work = &MercSysWk;

    if (work == NULL) {
        return 0;
    }
    memset(work, 0, sizeof(MercSysWork));
    return 1;
}

int MercSysInitRoom(MercSysInitWork* init)
{
    MercSysWork* work = &MercSysWk;

    if (work == NULL || init == NULL) {
        return 0;
    }
    memset(&work->point, 0, sizeof(MercSysWork) - offsetof(MercSysWork, point));
    GamePointInit(2);

    work->stage = 0;
    if (pG->room_no == 0x400) {
        work->stage = 0;
    } else if (pG->room_no == 0x402) {
        work->stage = 1;
    } else if (pG->room_no == 0x403) {
        work->stage = 2;
    } else if (pG->room_no == 0x404) {
        work->stage = 3;
    }

    work->player = 0;
    if (pG->pl_type == 0) {
        work->player = 0;
    }
    if (pG->pl_type == 2) {
        work->player = 1;
    }
    if (pG->pl_type == 4) {
        work->player = 2;
    }
    if (pG->pl_type == 3) {
        work->player = 3;
    }
    if (pG->pl_type == 5) {
        work->player = 4;
    }

    work->room.field_0x00 = init->field_0x20;
    work->room.camera_motion = init->camera_motion;
    work->room.field_0x08 = init->field_0x28;
    work->room.start_mes = init->start_mes;
    work->room.extra_mes = init->extra_mes;
    work->room.all_extra_mes = init->all_extra_mes;
    work->room.field_0x40 = init->field_0x60;
    work->room.player_mes[0] = init->player_mes[0];
    work->room.player_mes[1] = init->player_mes[1];
    work->room.player_mes[2] = init->player_mes[2];
    work->room.player_mes[3] = init->player_mes[3];
    work->room.player_mes[4] = init->player_mes[4];
    work->room.get_mes[0] = init->get_mes[0];
    work->room.get_mes[1] = init->get_mes[1];
    work->room.get_mes[2] = init->get_mes[2];
    work->room.get_mes[3] = init->get_mes[3];
    work->room.complete_mes = init->complete_mes;

    cObj* obj = SetObjSmd(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), init->pos, init->ang, 0x10, false);
    work->camera_obj = obj;
    if (obj) {
        obj->setNoSuspend(1);
        obj->be_flag |= BE_MOVE;
        if (obj->motion.attach_camera == NULL) {
            obj->motion.attach_camera = (ATTACH_CAMERA*)mem_calloc(0xD0, NULL, 0, true, 13, 16);
        }
    }
    pPL->setPos(init->pos);
    pPL->setAng(init->ang);
    pPL->matUpdate();
    CamCtrl.Comeback(0);
    SceExec(SCE_TASK_ANY, (void*)MercSysMoveMain, work, 4, SCE_PRIORITY_2, NULL);

    int str_no[MERC_PLAYER_NUM] = { 63, 64, 65, 66, 61 };
    work->str_id = SndStrReq(0, str_no[work->player], 0x80000003, 0, 0, 0.0f);
    Flg_off(work->flag, 0);
    mercId.init(0x60);
    return 1;
}

int MercSysMoveStart(MercSysWork* work)
{
    if (work == NULL) {
        return 0;
    }
    MERC_STEP* step = &work->start_step;
    cObj* obj = work->camera_obj;

    memset(step, 0, sizeof(MERC_STEP));
    SceSleep(2);
    SceEventStart(true);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    Cckpt.startCountDown(start_min, start_sec, start_csec);
    Cckpt.getCountDown()->frameOut();
    work->start_step.active = 1;
    while (step->active) {
        switch (step->r_no) {
        case 0:
            if (obj) {
                MotionSetCore(obj, &obj->motion, work->room.camera_motion, NULL, 0, 0x200, 0);
            }
            step->r_no++;
            break;
        case 1: {
            setMes(work->room.start_mes, 0x20);
            u32 ext_flag = extFlagTbl[work->stage];
            if (!Flg_ck(pSys->extra_flag, ext_flag)) {
                setMes(work->room.extra_mes, 0x20);
            } else {
                MercSysSaveWork save;

                MercSysGetSaveWork(&save);
                /* FAKE: the game reads the best results here and uses nothing of them. The code that did left no instructions;
                   what it counted is not known, this count is made up. */
                u8 cnt = 0;
                if (save.rank[work->player][work->stage] >= RANK_NUM - 1) {
                    cnt++;
                }
                if (save.best[work->stage].is_new) {
                    cnt++;
                }
                if (!Flg_ck(pSys->extra_flag, SYS_FLAG_COMPLETE)) {
                    setMes(work->room.all_extra_mes, 0x20);
                }
            }
            if (pG->pl_type == 4) {
                setMes(work->room.player_mes[4], 0x20);
            }
            step->r_no++;
            break;
        }
        case 2:
            MotionClear(obj, 0);
            ObjMgr.destroy(obj);
            CamCtrl.clearAttachCamera();
            CamCtrl.flag &= ~8;
            step->active = 0;
            break;
        }
        mercId.id_sys.move();
        mercId.id_sys.trans();
        SceSleep(1);
    }
    pPL->setNoSuspend(0);
    pPL->endEvent(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    return 1;
}

int MercSysMoveScore(MercSysWork* work)
{
    if (work == NULL) {
        return 0;
    }

    if (work->first_time > 0) {
        work->first_time--;
        if (work->first_time <= 0) {
            work->first_time = 0;
            work->combo = 0;
        }
    }

    /* The combo */
    if (Flg_ck(work->flag, MERC_FLAG_COMBO_START)) {
        Flg_off(work->flag, MERC_FLAG_COMBO_START);
        Flg_off(work->flag, MERC_FLAG_COMBO_END);
        IdSetTrans(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, true);
        IdSetAnmStart(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, true);
        IdSetColInit(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC);
        IdSetColLoop(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, false);
    }
    if (!Flg_ck(work->flag, MERC_FLAG_COMBO_END)) {
        if (work->combo_time > 0) {
            work->combo_time--;
            if (work->combo_time > combo_warn_time) {
                IdSetTrans(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, true);
                IdSetColInit(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC);
                IdSetColLoop(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, false);
            }
            if (work->combo_time == combo_warn_time) {
                IdSetTrans(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, true);
                IdSetColStart(&mercId.id_sys, UNIT_COMBO, 0x3F, (ID_CLASS)ID_MERC);
                IdSetColLoop(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, true);
            }
            if (work->combo_time == 0) {
                IdSetTrans(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, true);
                IdSetColStart(&mercId.id_sys, UNIT_COMBO, 0x3E, (ID_CLASS)ID_MERC);
                IdSetColLoop(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, false);
                Flg_on(work->flag, MERC_FLAG_COMBO_END);
            }
        }
    } else if (IdIsAnimEnd(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC)) {
        Flg_off(work->flag, MERC_FLAG_COMBO_END);
        work->combo = 0;
    }

    /* The bonus time */
    if (Flg_ck(work->flag, MERC_FLAG_BONUS_START)) {
        Flg_off(work->flag, MERC_FLAG_BONUS_START);
        Flg_off(work->flag, MERC_FLAG_BONUS_END);
        IdSetTrans(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, true);
        IdSetAnmStart(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, true);
        IdSetColInit(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC);
        IdSetColLoop(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, false);
    }
    if (!Flg_ck(work->flag, MERC_FLAG_BONUS_END)) {
        if (work->bonus_time > 0) {
            work->bonus_time--;
            if (work->bonus_time > bonus_warn_time) {
                IdSetTrans(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, true);
                IdSetColInit(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC);
                IdSetColLoop(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, false);
            }
            if (work->bonus_time == bonus_warn_time) {
                IdSetTrans(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, true);
                IdSetColStart(&mercId.id_sys, UNIT_BONUS, 0x3F, (ID_CLASS)ID_MERC);
                IdSetColLoop(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, true);
            }
            if (work->bonus_time <= 1) {
                IdSetTrans(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, true);
                IdSetColStart(&mercId.id_sys, UNIT_BONUS, 0x3E, (ID_CLASS)ID_MERC);
                IdSetColLoop(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, false);
                Flg_on(work->flag, MERC_FLAG_BONUS_END);
            }
        }
    } else if (IdIsAnimEnd(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC)) {
        Flg_off(work->flag, MERC_FLAG_BONUS_END);
        work->bonus_time = 0;
    }

    /* The points */
    if (!Flg_ck(work->flag, MERC_FLAG_ADD_POINT)) {
        if (work->add_point > 0 && work->combo == 0 && work->bonus_time == 0) {
            IdSetTrans(&mercId.id_sys, UNIT_ADD_POINT, (ID_CLASS)ID_MERC, true);
            IdSetAnmStart(&mercId.id_sys, UNIT_ADD_POINT, (ID_CLASS)ID_MERC, true);
            IdSetNum(&mercId.id_sys, UNIT_ADD_POINT + 1, (ID_CLASS)ID_MERC, work->add_point, POINT_MAX, 7, 0);
            Flg_on(work->flag, MERC_FLAG_ADD_POINT);
            work->disp_add_point = work->add_point;
            work->add_point = 0;
        }
    } else if (IdIsAnimEnd(&mercId.id_sys, UNIT_ADD_POINT, (ID_CLASS)ID_MERC)) {
        Flg_off(work->flag, MERC_FLAG_ADD_POINT);
        work->point += work->disp_add_point;
    }
    IdSetTrans(&mercId.id_sys, UNIT_POINT, (ID_CLASS)ID_MERC, true);
    IdSetNum(&mercId.id_sys, UNIT_POINT + 1, (ID_CLASS)ID_MERC, work->point, POINT_MAX, 7, 0);

    /* The time */
    int min;
    int sec;
    int csec;
    if (Flg_ck(work->flag, MERC_FLAG_ADD_TIME)) {
        Flg_off(work->flag, MERC_FLAG_ADD_TIME);
        min = work->add_time / 60;
        sec = work->add_time % 60;
        csec = 0;
        work->add_time = 0;
        IdSetTrans(&mercId.id_sys, UNIT_ADD_TIME, (ID_CLASS)ID_MERC, true);
        IdSetAnmStart(&mercId.id_sys, UNIT_ADD_TIME, (ID_CLASS)ID_MERC, true);
        IdSetNum(&mercId.id_sys, UNIT_ADD_TIME + 5, (ID_CLASS)ID_MERC, min, 9, 1, 1);
        IdSetNum(&mercId.id_sys, UNIT_ADD_TIME + 3, (ID_CLASS)ID_MERC, sec, 99, 2, 1);
        IdSetNum(&mercId.id_sys, UNIT_ADD_TIME + 1, (ID_CLASS)ID_MERC, csec, 99, 2, 1);
    }
    Cckpt.getCountDown()->getTime(min, sec, csec);
    IdSetTrans(&mercId.id_sys, UNIT_TIME, (ID_CLASS)ID_MERC, true);
    IdSetNum(&mercId.id_sys, UNIT_TIME + 5, (ID_CLASS)ID_MERC, min, 99, 2, 1);
    IdSetNum(&mercId.id_sys, UNIT_TIME + 3, (ID_CLASS)ID_MERC, sec, 99, 2, 1);
    IdSetNum(&mercId.id_sys, UNIT_TIME + 1, (ID_CLASS)ID_MERC, csec, 99, 2, 1);
    bool enough = true;
    if (min <= 0 && sec < 30) {
        enough = false;
    }
    if (!enough) {
        if (!Flg_ck(work->flag, MERC_FLAG_TIME_WARN)) {
            IdSetColStart(&mercId.id_sys, UNIT_TIME, 0xFE, (ID_CLASS)ID_MERC);
            IdSetColLoop(&mercId.id_sys, UNIT_TIME, (ID_CLASS)ID_MERC, true);
        }
        Flg_on(work->flag, MERC_FLAG_TIME_WARN);
    } else {
        if (Flg_ck(work->flag, MERC_FLAG_TIME_WARN)) {
            IdSetColStart(&mercId.id_sys, UNIT_TIME, 0xFD, (ID_CLASS)ID_MERC);
            IdSetColLoop(&mercId.id_sys, UNIT_TIME, (ID_CLASS)ID_MERC, false);
        }
        Flg_off(work->flag, MERC_FLAG_TIME_WARN);
    }

    IdSetNum(&mercId.id_sys, UNIT_COMBO + 1, (ID_CLASS)ID_MERC, work->combo, 999, 3, 0);
    IdSetNum(&mercId.id_sys, UNIT_BONUS_POINT, (ID_CLASS)ID_MERC, bonus_point, 9999, 4, 0);
    IdSetNum(&mercId.id_sys, UNIT_BONUS + 1, (ID_CLASS)ID_MERC, work->bonus_cnt, 99, 2, 0);
    work->frame_kill = 0;
    return 1;
}

int MercSysMoveMain(MercSysWork* work)
{
    if (work == NULL) {
        return 0;
    }
    MERC_STEP* step = &work->main_step;

    memset(step, 0, sizeof(MERC_STEP));
    MercSysMoveStart(work);
    mercId.dispMissionStart();
    work->main_step.active = 1;
    while (step->active) {
        MercSysMoveScore(work);
        if (!(pG->status_flag[0] & STATUS_FLAG_END) && Cckpt.getCountDown()->isEnd() == true) {
            step->active = 0;
            break;
        }
        if (pG->status_flag[0] & STATUS_FLAG_END) {
            MercSysComboEnd(work);
        }
        if ((u32)Cckpt.getCountDown()->getFrame() < 900) {
            if (work->snd_id == 0) {
                work->snd_id = SndCall(6, 0x78, NULL, 0, 0, NULL);
            }
        } else if (work->snd_id) {
            SndCall(6, 0x7A, NULL, 0, 0, NULL);
            work->snd_id = 0;
        }
        mercId.id_sys.move();
        mercId.id_sys.trans();
        SceSleep(1);
    }
    MercSysComboEnd(work);
    SndCall(6, 0x7A, NULL, 0, 0, NULL);
    MercSysResultMove(work);
    SceExit();
    return 1;
}

int MercSysComboEnd(MercSysWork* work)
{
    Flg_off(work->flag, MERC_FLAG_COMBO_START);
    Flg_off(work->flag, MERC_FLAG_COMBO_END);
    IdSetTrans(&mercId.id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, false);
    Flg_off(work->flag, MERC_FLAG_BONUS_START);
    Flg_off(work->flag, MERC_FLAG_BONUS_END);
    IdSetTrans(&mercId.id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, false);
    work->combo = 0;
    work->combo_time = 0;
    work->bonus_time = 0;
    return 1;
}

int MercSysResultInit(MercSysWork* work)
{
    MercSysSaveWork save;
    int min;
    int sec;
    int csec;

    if (work == NULL) {
        return 0;
    }
    Cckpt.getCountDown()->getTime(min, sec, csec);
    work->time = min * 6000 + sec * 100 + csec;
    work->score = work->point;
    work->max_combo = work->combo_max;
    work->kill_num = work->kill_cnt;
    work->result_player = work->player;

    work->rank = 0;
    for (int i = 0; i < RANK_NUM; i++) {
        if (RankTbl[work->stage][i] <= work->score) {
            work->rank = i;
        } else {
            break;
        }
    }
    if (work->rank > RANK_NUM - 1) {
        work->rank = RANK_NUM - 1;
    }

    MercSysGetSaveWork(&save);
    if (save.best[work->stage].point < work->score) {
        save.best[work->stage].point = work->score;
        save.best[work->stage].player = work->result_player;
        save.best[work->stage].is_new = 1;
    } else {
        save.best[work->stage].is_new = 0;
    }
    if (save.rank[work->result_player][work->stage] < work->rank) {
        save.rank[work->result_player][work->stage] = work->rank;
    }
    MercSysSetSaveWork(&save);
    work->best_point = save.best[work->stage].point;
    work->best_player = save.best[work->stage].player;
    work->is_new = save.best[work->stage].is_new;

    u32 ext_flag = extFlagTbl[work->stage];
    if (!Flg_ck(pSys->extra_flag, ext_flag) && work->rank >= 4) {
        Flg_on(pSys->extra_flag, ext_flag);
        Flg_on(work->flag, mercSysGetFlag[work->stage]);
    }
    int cnt = 0;
    for (int i = 0; i < MERC_STAGE_NUM; i++) {
        for (int j = 0; j < MERC_PLAYER_NUM; j++) {
            if (save.rank[j][i] >= RANK_NUM - 1) {
                cnt++;
            }
        }
    }
    if (!Flg_ck(pSys->extra_flag, SYS_FLAG_COMPLETE) && cnt >= MERC_STAGE_NUM * MERC_PLAYER_NUM) {
        Flg_on(pSys->extra_flag, SYS_FLAG_COMPLETE);
        Flg_on(work->flag, MERC_FLAG_COMPLETE);
    }
    return 1;
}

int MercSysResultMove(MercSysWork* work)
{
    static u32 stop_flag_back;
    static u32 disp_flag_back;

    if (work == NULL) {
        return 0;
    }
    MERC_RESULT_STEP* step = &work->result_step;

    memset(step, 0, sizeof(MERC_RESULT_STEP));
    step->field_0x08 = 0;
    SceEventStart(false);

    cDataSwap swap;
    MercResult* result = NULL;
    work->result_step.active = 1;
    while (step->active) {
        switch (step->r_no) {
        case 0:
            SndSeStopDoor();
            mercId.dispTimeUp();
            SndRoomStrStop(3);
            SndRoomBgmStop(0, 3);
            SndStrReq(work->str_id, 4, 600, 0);
            step->r_no++;
            step->count = 0;
        case 1:
            MercSysMoveScore(work);
            if (IdIsAnimEnd(&mercId.id_sys, 0, (ID_CLASS)ID_MERC_MES)) {
                FadeOut(2, 0);
                MercSysResultInit(work);
                disp_flag_back = pG->disp_flag[0];
                pG->disp_flag[0] = 0xFFFFFFFF;
                Flg_off(pG->disp_flag, 18);
                Flg_off(pG->disp_flag, 20);
                Flg_off(pG->disp_flag, 15);
                stop_flag_back = pG->stop_flag[0];
                pG->stop_flag[0] = 0xFFFFFFFF;
                Flg_off(pG->stop_flag, 8);
                Flg_off(pG->stop_flag, 25);
                step->r_no++;
                step->count = 0;
            }
            break;
        case 2:
            step->count++;
            if (step->count >= 2) {
                static char name[] = "SS/___/omk_r1.dat";
                u32 size;

                mercId.kill();
                setLangExt3(name + 3);
                Dvd.FileExistCheck(name, &size);
                size += sizeof(MercResult);
                size += swap_margin;
                swap.SwapOut((u32)pG->room_data, size, 0);
                result = new MercResult;
                result->init(work);
                work->str_id = SndStrReq(0, 0x3A, 0x80000003, 0, 0, 0.0f);
                step->r_no++;
                step->count = 0;
            }
            break;
        case 3:
            if (!result->move(work)) {
                SndStrReq(work->str_id, 8, 0, 0);
                step->r_no++;
                step->count = 0;
            }
            break;
        case 4:
            result->quit();
            delete result;
            swap.SwapIn();
            step->active = 0;
            break;
        }
        mercId.id_sys.move();
        mercId.id_sys.trans();
        SceSleep(1);
    }
    SceSleep(1);
    FadeOut(2, 0);
    CardSysSave();
    Flg_on(pG->system_flag, 5);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    return 1;
}

/* The flags of the ranks in the save data: three for each player and stage */
#define RANK_BIT_NUM 3

void MercSysGetSaveWork(MercSysSaveWork* save)
{
    for (int i = 0; i < MERC_STAGE_NUM; i++) {
        u32 data = pSys->merc_point[i];
        u32 point = (data & 0x0FFFFFFF) * 10;
        u32 player = (data & 0x70000000) >> 28;
        u32 is_new = (data & 0x80000000) >> 31;
        save->best[i].point = point;
        save->best[i].player = player;
        save->best[i].is_new = is_new;
        for (int j = 0; j < MERC_PLAYER_NUM; j++) {
            int no = j * RANK_BIT_NUM;
            int stage_no = i * (RANK_BIT_NUM * MERC_PLAYER_NUM);
            int rank = 0;

            if (Flg_ck(pSys->merc_flag, no + stage_no)) {
                rank |= 4;
            }
            if (Flg_ck(pSys->merc_flag, no + stage_no + 1)) {
                rank |= 2;
            }
            if (Flg_ck(pSys->merc_flag, no + stage_no + 2)) {
                rank |= 1;
            }
            save->rank[j][i] = rank;
        }
    }
}

void MercSysSetSaveWork(MercSysSaveWork* save)
{
    for (int i = 0; i < MERC_STAGE_NUM; i++) {
        u32 point = save->best[i].point;
        u32 player = save->best[i].player;
        u32 is_new = save->best[i].is_new;
        point /= 10;
        point &= 0x0FFFFFFF;
        player <<= 28;
        player &= 0x70000000;
        is_new <<= 31;
        is_new &= 0x80000000;
        pSys->merc_point[i] = point | player | is_new;
        for (int j = 0; j < MERC_PLAYER_NUM; j++) {
            int no = j * RANK_BIT_NUM;
            int stage_no = i * (RANK_BIT_NUM * MERC_PLAYER_NUM);
            int rank = save->rank[j][i];

            if (rank & 4) {
                Flg_on(pSys->merc_flag, no + stage_no);
            } else {
                Flg_off(pSys->merc_flag, no + stage_no);
            }
            if (rank & 2) {
                Flg_on(pSys->merc_flag, no + stage_no + 1);
            } else {
                Flg_off(pSys->merc_flag, no + stage_no + 1);
            }
            if (rank & 1) {
                Flg_on(pSys->merc_flag, no + stage_no + 2);
            } else {
                Flg_off(pSys->merc_flag, no + stage_no + 2);
            }
        }
    }
}

int MercSysSetPoint(MERCE_TYPE type, int point)
{
    MercSysWork* work = &MercSysWk;

    if (work == NULL) {
        return 0;
    }
    if (!Flg_ck(pG->system_flag, 1)) {
        return 1;
    }
    if (type == MERCE_TYPE_NUM - 1) {
        work->point += point;
        return 1;
    }

    if (work->combo == 1 && work->first_time > 0) {
        work->first_time = 0;
        Flg_on(work->flag, MERC_FLAG_COMBO_START);
    }
    if (work->combo == 0) {
        work->first_time = combo_time;
    }
    work->combo++;
    if (work->combo_max < work->combo) {
        work->combo_max = work->combo;
    }
    if (work->combo > 1) {
        work->combo_time = combo_time;
        Flg_off(work->flag, MERC_FLAG_COMBO_END);
    }

    u32 no = work->combo - 1;
    if (no >= COMBO_NUM - 1) {
        no = COMBO_NUM - 1;
    }
    u32 add = point_tbl[type][no] - base_point_tbl[type];
    if (work->bonus_time > 0) {
        work->bonus_cnt++;
        if (add < bonus_point) {
            add = bonus_point;
        }
    }
    work->add_point += add;
    work->point += base_point_tbl[type];
    work->frame_kill++;
    work->kill_cnt++;
    return 1;
}

int MercSysSetAddTime(int time)
{
    MercSysWork* work = &MercSysWk;

    if (work == NULL) {
        return 0;
    }
    if (!Flg_ck(pG->system_flag, 1)) {
        return 1;
    }
    work->add_time += time;
    Flg_on(work->flag, MERC_FLAG_ADD_TIME);
    return 1;
}

int MercSysSetBonusTime(int time)
{
    MercSysWork* work = &MercSysWk;

    if (work == NULL) {
        return 0;
    }
    if (!Flg_ck(pG->system_flag, 1)) {
        return 1;
    }
    if (work->bonus_time == 0) {
        work->bonus_cnt = 0;
        Flg_on(work->flag, MERC_FLAG_BONUS_START);
    }
    work->bonus_time += time;
    Flg_off(work->flag, MERC_FLAG_BONUS_END);
    return 1;
}

void IdSetTrans(IDSystem* id_sys, int no, ID_CLASS id, bool on)
{
    ID_UNIT* unit = id_sys->unitPtr(no, id);

    if (unit) {
        if (on == true) {
            unit->be_flag |= ID_BE_TRANS;
        } else {
            unit->be_flag &= ~ID_BE_TRANS;
        }
    }
}

void IdSetAnmStart(IDSystem* id_sys, int no, ID_CLASS id, bool on)
{
    ID_UNIT* unit = id_sys->unitPtr(no, id);

    if (unit) {
        if (on == true) {
            unit->stop_flag &= 0xF0;
        } else {
            unit->stop_flag |= 0xF;
        }
        id_sys->setTime(unit, 0);
    }
}

void IdSetColInit(IDSystem* id_sys, int no, ID_CLASS id)
{
    ID_UNIT* unit = id_sys->unitPtr(no, id);

    if (unit) {
        unit->r = 255.0f;
        unit->g = 255.0f;
        unit->b = 255.0f;
        unit->a = 255.0f;
        unit->color_time = NULL;
    }
}

void IdSetColLoop(IDSystem* id_sys, int no, ID_CLASS id, bool on)
{
    ID_UNIT* unit = id_sys->unitPtr(no, id);

    if (unit) {
        if (on == true) {
            unit->loop_flag |= 4;
        } else {
            unit->loop_flag &= ~4;
        }
    }
}

/* The unit takes over the colours of another one. */
void IdSetColStart(IDSystem* id_sys, int no, int src_no, ID_CLASS id)
{
    ID_UNIT* unit = id_sys->unitPtr(no, id);
    ID_UNIT* src = id_sys->unitPtr(src_no, id);

    if (unit && src) {
        unit->r0 = src->r0;
        unit->g0 = src->g0;
        unit->b0 = src->b0;
        unit->a0 = src->a0;
        unit->r1 = src->r1;
        unit->g1 = src->g1;
        unit->b1 = src->b1;
        unit->a1 = src->a1;
        unit->color_time = src->color_time;
        unit->color_frame = 0;
    }
}

/* Shows a number, one unit for each digit. */
void IdSetNum(IDSystem* id_sys, int no, ID_CLASS id, int num, int max, int digits, u32 zero)
{
    int digit[32];

    int rest = num;
    if (rest > max) {
        rest = max;
    }
    for (int i = 0; i < digits; i++) {
        digit[i] = rest % 10;
        rest /= 10;
    }
    u32 on = zero;
    for (int i = digits - 1; i >= 0; i--) {
        ID_UNIT* unit = id_sys->unitPtr(no + i, id);
        if (unit == NULL) {
            return;
        }
        if (!on && digit[i] == 0 && i != 0) {
            unit->be_flag &= ~ID_BE_TRANS;
        } else {
            on = 1;
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
        }
    }
}

void IdSetTexNo(IDSystem* id_sys, int no, ID_CLASS id, int tex_no)
{
    ID_UNIT* unit = id_sys->unitPtr(no, id);

    if (unit) {
        unit->anm_flag |= 2;
        unit->ptn_no = tex_no;
    }
}

int IdIsAnimEnd(IDSystem* id_sys, int no, ID_CLASS id)
{
    ID_UNIT* unit = id_sys->unitPtr(no, id);

    if (unit == NULL) {
        return 1;
    }
    return (unit->end_flag & 3) != 0;
}

void MercID::init(u32 num)
{
    static char name[] = "SS/___/id400.dat";
    u32 addr;

    setLangExt3(name + 3);
    int id = DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 1798);
    Dvd.ReadCheck(id, NULL, NULL, &addr);
    data = (u32*)addr;
    id_sys.gameInit(num);
    id_sys.roomInit();
    tex = DataAdr(data, 4);
    main_id = (_ID_FILE_HEADER*)DataAdr(data, 5);
    start_id = (_ID_FILE_HEADER*)DataAdr(data, 6);
    time_up_id = (_ID_FILE_HEADER*)DataAdr(data, 7);
    set();
    id_sys.set(main_id, 0xFF, (ID_CLASS)ID_MERC, 13, 5, 0);
    IdSetTrans(&id_sys, UNIT_POINT, (ID_CLASS)ID_MERC, false);
    IdSetTrans(&id_sys, UNIT_ADD_POINT, (ID_CLASS)ID_MERC, false);
    IdSetTrans(&id_sys, UNIT_TIME, (ID_CLASS)ID_MERC, false);
    IdSetTrans(&id_sys, UNIT_ADD_TIME, (ID_CLASS)ID_MERC, false);
    IdSetTrans(&id_sys, UNIT_COMBO, (ID_CLASS)ID_MERC, false);
    IdSetTrans(&id_sys, UNIT_BONUS, (ID_CLASS)ID_MERC, false);
}

void MercID::set()
{
    IdTexRelease(TEX_OWNER_6);
    IdTexDataLoad(tex, TEX_OWNER_6);
}

void MercID::kill()
{
    IdTexRelease(TEX_OWNER_6);
    id_sys.kill(0xFF, (ID_CLASS)ID_MERC);
    id_sys.kill(0xFF, (ID_CLASS)ID_MERC_MES);
}

void MercID::dispMissionStart()
{
    id_sys.set(start_id, 0xFF, (ID_CLASS)ID_MERC_MES, 13, 4, 0);
    SndCall(6, 0x7C, NULL, 0, 0, NULL);
}

void MercID::dispTimeUp()
{
    id_sys.set(time_up_id, 0xFF, (ID_CLASS)ID_MERC_MES, 13, 4, 0);
    SndCall(6, 0x7E, NULL, 0, 0, NULL);
}

int MercResult::init(MercSysWork* work)
{
    if (work == NULL) {
        return 0;
    }
    static char name[] = "SS/___/omk_r1.dat";
    u32 addr;

    setLangExt3(name + 3);
    int id = DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 1949);
    Dvd.ReadCheck(id, NULL, NULL, &addr);
    data = (u32*)addr;
    IdTexRelease(TEX_OWNER_COCKPIT);
    IdSys.roomInit();
    tex = DataAdr(data, 4);
    player_id[0] = (_ID_FILE_HEADER*)DataAdr(data, 5);
    player_id[1] = (_ID_FILE_HEADER*)DataAdr(data, 6);
    player_id[2] = (_ID_FILE_HEADER*)DataAdr(data, 7);
    player_id[3] = (_ID_FILE_HEADER*)DataAdr(data, 8);
    player_id[4] = (_ID_FILE_HEADER*)DataAdr(data, 9);
    get_id = (_ID_FILE_HEADER*)DataAdr(data, 10);
    complete_id = (_ID_FILE_HEADER*)DataAdr(data, 11);
    IdTexDataLoad(tex, TEX_OWNER_7);
    IdSys.set(player_id[work->result_player], 0xFF, (ID_CLASS)ID_MERC_RESULT, 13, 6, 0);
    r_no = 0;
    count = 0;
    field_0x32 = 0;
    field_0x33 = 0;
    return 1;
}

int MercResult::move(MercSysWork* work)
{
    if (work == NULL) {
        return 0;
    }
    u32 get_mes[MERC_STAGE_NUM];
    get_mes[0] = work->room.get_mes[0];
    get_mes[1] = work->room.get_mes[1];
    get_mes[2] = work->room.get_mes[2];
    get_mes[3] = work->room.get_mes[3];

    switch (r_no) {
    case 0:
        FadeIn(2, 10);
        r_no++;
        break;
    case 1: {
        /* The time is no longer shown. */
        int time = work->time;
        int csec = time % 100;
        time /= 100;
        int sec = time % 60;
        int min = time / 60;

        IdSetNum(&IdSys, 0x11, (ID_CLASS)ID_MERC_RESULT, work->kill_num, 9999, 4, 0);
        IdSetNum(&IdSys, 0x21, (ID_CLASS)ID_MERC_RESULT, work->score, 999999, 6, 0);
        IdSetNum(&IdSys, 0x31, (ID_CLASS)ID_MERC_RESULT, work->max_combo, 999, 3, 0);
        for (int i = 1; i < RANK_NUM; i++) {
            bool on;
            if (i <= work->rank) {
                on = true;
            } else {
                on = false;
            }
            IdSetTrans(&IdSys, i, (ID_CLASS)ID_MERC_RESULT, on);
        }
        IdSetTrans(&IdSys, 0, (ID_CLASS)ID_MERC_RESULT, true);
        IdSetTexNo(&IdSys, 0, (ID_CLASS)ID_MERC_RESULT, work->best_player);
        IdSetNum(&IdSys, 0x41, (ID_CLASS)ID_MERC_RESULT, work->best_point, 999999, 6, 0);
        if (Key.trg & KEY_OK) {
            FadeOut(2, 10);
            if (Flg_ck(work->flag, mercSysGetFlag[work->stage])) {
                r_no = 10;
            } else if (Flg_ck(work->flag, MERC_FLAG_COMPLETE)) {
                r_no = 20;
            } else {
                r_no = 30;
            }
        }
        break;
    }

    /* What the stage gives */
    case 10:
        if (FadeCheck(2)) {
            break;
        }
        FadeIn(2, 10);
        IdSys.kill(0xFF, (ID_CLASS)ID_MERC_RESULT);
        IdSys.set(get_id, 0xFF, (ID_CLASS)ID_MERC_RESULT, 13, 4, 0);
        for (int i = 0; i < MERC_STAGE_NUM; i++) {
            u32 no = extFlagTbl[i];
            bool on;
            if (Flg_ck(pSys->extra_flag, no)) {
                on = true;
            } else {
                on = false;
            }
            IdSetTrans(&IdSys, i + 1, (ID_CLASS)ID_MERC_RESULT, on);
        }
        IdSetTrans(&IdSys, work->stage + 1, (ID_CLASS)ID_MERC_RESULT, true);
        IdSetAnmStart(&IdSys, work->stage + 1, (ID_CLASS)ID_MERC_RESULT, true);
        IdSetColStart(&IdSys, work->stage + 1, 0, (ID_CLASS)ID_MERC_RESULT);
        r_no++;
        count = 0;
        break;
    case 11:
        if (FadeCheck(2)) {
            break;
        }
        count++;
        if (count < 30) {
            break;
        }
        setMes(get_mes[work->stage], 0xF0);
        r_no++;
        break;
    case 12:
        if (Key.trg & KEY_OK) {
            cMes.DeleteAll();
            FadeOut(2, 10);
            if (Flg_ck(work->flag, MERC_FLAG_COMPLETE)) {
                r_no = 20;
            } else {
                r_no = 30;
            }
        }
        break;

    /* Everything is done */
    case 20:
        if (FadeCheck(2)) {
            break;
        }
        FadeIn(2, 10);
        IdSys.kill(0xFF, (ID_CLASS)ID_MERC_RESULT);
        IdSys.set(complete_id, 0xFF, (ID_CLASS)ID_MERC_RESULT, 13, 4, 0);
        r_no++;
        count = 0;
        break;
    case 21:
        if (FadeCheck(2)) {
            break;
        }
        count++;
        if (count < 30) {
            break;
        }
        setMes(work->room.complete_mes, 0xF0);
        r_no++;
        break;
    case 22:
        if (Key.trg & KEY_OK) {
            cMes.DeleteAll();
            FadeOut(2, 10);
            r_no = 30;
        }
        break;

    case 30:
        if (!FadeCheck(2)) {
            return 0;
        }
        break;
    }
    return 1;
}

void MercResult::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
}

void AdaResult::init()
{
    static char name[] = "SS/___/omk_r0.dat";
    u32 addr;

    setLangExt3(name + 3);
    int id_no = DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 2278);
    Dvd.ReadCheck(id_no, NULL, NULL, &addr);
    data = (u32*)addr;
    IdTexRelease(TEX_OWNER_COCKPIT);
    IdSys.roomInit();
    tex = DataAdr(data, 4);
    id = (_ID_FILE_HEADER*)DataAdr(data, 5);
    IdTexDataLoad(tex, TEX_OWNER_7);
    IdSys.set(id, 0xFF, (ID_CLASS)ID_MERC_RESULT, 13, 6, 0);
    r_no = 0;
    count = 0;
    field_0x32 = 0;
    field_0x33 = 0;
}

int AdaResult::move(u32 mes)
{
    switch (r_no) {
    case 0:
        FadeKillAll();
        FadeIn(2, 10);
        IdSys.set(id, 0xFF, (ID_CLASS)ID_MERC_RESULT, 13, 4, 0);
        r_no++;
        count = 0;
        break;
    case 1: {
        if (FadeCheck(2)) {
            break;
        }
        count++;
        if (count < 30) {
            break;
        }
        bool two_lines = pSys->language == 4;
        if (two_lines) {
            SceMesSet(mes, 0xF0, 1, 100, mesBottom() - cMes.getMes(0)->getLineSpace());
        } else {
            SceMesSet(mes, 0xF0, 1, 100, mesBottom());
        }
        r_no++;
        break;
    }
    case 2:
        if (Key.trg & KEY_OK) {
            cMes.DeleteAll();
            FadeOut(2, 10);
            r_no++;
        }
        break;
    case 3:
        if (!FadeCheck(2)) {
            return 0;
        }
        break;
    }
    return 1;
}

void AdaResult::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
}
