/* Room 10c: the waterfall: the lever that shuts the water off, the three boxes on ropes, the cover behind */
#include "noname.h"
#include "new.h"
#include "light.h"
#include "filter.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "cam_qfps.h"
#include "eff_sys.h"
#include "em.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "espgen42.h"
#include "est.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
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
#include "vu0vec.h"

/* What the game remembers of this room. */
enum R10C_SAVE_FLAG {
    RSF_EM_EVENT_DONE = 1,
    RSF_LEVER_PULLED = 5,
    RSF_GEAR_TURNS = 6,
    RSF_WATER_OFF = 7,
    RSF_COVER_OPEN = 8,
    RSF_DRY_EVENT_DONE = 9,
    RSF_WARPED = 10,                 /* the player has been behind the waterfall */
    RSF_BOX_AT_WALL_0 = 11,
    RSF_BOX_AT_WALL_1 = 12,
    RSF_BOX_AT_WALL_2 = 13,
    RSF_BOX_SHOT_0 = 14,
    RSF_BOX_SHOT_1 = 15,
    RSF_BOX_SHOT_2 = 16
};

/* What holds until the player leaves. */
enum R10C_ROOM_FLAG {
    RMF_EM_EVENT_BGM = 4,            /* the music begins before anybody has seen the player */
    RMF_BGM_STOP = 5,
    RMF_EAT_CHANGED = 6
};

struct R10C_WORK {
    TexRenderMng* tex_render;        /* 0x00 */
    cEm* event_em;                   /* 0x04: only there for the scene */
    cEm* em0;                        /* 0x08: come when the water is off */
    cEm* em1;                        /* 0x0C */
    cEm* em2;                        /* 0x10 */
    cEm* em3;                        /* 0x14 */
    cEm* em4;                        /* 0x18 */
    cEm* em5;                        /* 0x1C */
    cEm* em6;                        /* 0x20 */
    cEmHit* hit0;                    /* 0x24: three for each box that hangs on a rope: box, rope, hook */
    cEmHit* hit1;                    /* 0x28 */
    cEmHit* hit2;                    /* 0x2C */
    cEmHit* hit3;                    /* 0x30 */
    cEmHit* hit4;                    /* 0x34 */
    cEmHit* hit5;                    /* 0x38 */
    cEmHit* hit6;                    /* 0x3C */
    cEmHit* hit7;                    /* 0x40 */
    cEmHit* hit8;                    /* 0x44 */
    int water_snd0;                  /* 0x48 */
    int water_snd1;                  /* 0x4C */
    int water_snd2;                  /* 0x50 */
    u32 field_0x54;                  /* 0x54: a sound */
    u32 gear_snd0;                   /* 0x58 */
    u32 gear_snd1;                   /* 0x5C */
    u32 wheel_snd0;                  /* 0x60 */
    u32 wheel_snd1;                  /* 0x64 */
    u32 field_0x68;                  /* 0x68: a sound */
    u32 event_str;                   /* 0x6C */
    u32 time;                        /* 0x70: since the room began */
    cSat* water_eat;                 /* 0x74 */
    cSat* dry_eat;                   /* 0x78 */
    cSat* box_eat0;                  /* 0x7C */
    cSat* box_eat1;                  /* 0x80 */
    cSat* box_eat2;                  /* 0x84 */
    cEmWrap man0;                    /* 0x88 */
    cEmWrap man1;                    /* 0x94 */
};

static TEXBLEND_TBL tex_blend;
static R10C_WORK* pWork;

static Vec wheel_pos0 = { 88502.0f, -13247.0f, 26126.0f };
static Vec wheel_pos1 = { 86965.0f, -13247.0f, 26126.0f };
static Vec gear_pos = { 78926.0f, -13247.0f, 52214.0f };
static Vec warp_ofs0 = { -158.44f, -2608.9001f, -524.0f };
static Vec warp_ofs1 = { -158.44f, -4911.38f, 120.060005f };
static float lever_add = 0.008f;
static float swing_time = 0.5f;
static float swing_add = 0.0005f;
static float fall_add = -15.0f;
static float flow_add = 5.0f;

static void warpTask(int out);
static void emEventEnd();
static void emEventTask();
static void bgmTask();
static void toolBegin();
static void toolEnd();
static void thunderTask();
static void setTexBlend();
static int leverMove(cObj* obj, float* speed, float goal, float start, int axis);
static void gateEventEnd();
static void gateEventTask();
static void dryEventEnd();
static void dryEventTask();
static void waterTask();
static void hitMatUpdate(cEm* em);
static void boxTask();
static void boxFallTask(cObj* box);
static void coverTask();
static void eatChange();

void R10cInit()
{
    pWork = (R10C_WORK*)mem_calloc(sizeof(R10C_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(0x12, NULL, 0);
    {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        pWork->water_eat = EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 6);
    }
    EstSet(pPL, -1, NULL, NULL, 3, 2, 0x800, 0, NULL, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 3, 0x800, 0, NULL, NULL);
    STA_ON(STATUS_FLAG_35);
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)waterTask, NULL, 2, SCE_PRIORITY_2, NULL);
    setTexBlend();
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)warpTask, NULL, 1);
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)warpTask, (void*)1, 1);
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)gateEventTask, NULL, 1);
    } else {
        SmdGetObjPtr(12)->setMove(true);
        SmdGetObjPtr(12)->parts->ang.z = -1.6f;
    }
    if (!RSF_CK(pG->room_no, RSF_EM_EVENT_DONE)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)emEventTask, NULL, 1);
    }
    /* FAKE: the value is not used; the three questions are in the game, but not which flags they ask for */
    float box_y;
    if (RSF_CK(pG->room_no, RSF_BOX_AT_WALL_0)) {
        box_y = -16601.0f;
    }
    if (RSF_CK(pG->room_no, RSF_BOX_AT_WALL_1)) {
        box_y = -16601.0f;
    }
    if (RSF_CK(pG->room_no, RSF_BOX_AT_WALL_2)) {
        box_y = -16601.0f;
    }
    SceExec(SCE_TASK_ANY, (void*)boxTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 2, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0x80, SCE_LEVEL_ANY, 0, (void*)coverTask, NULL, 1);
    SceAtPtr(0x80)->act_type = ACTION_TYPE_CHECK;
    if (RSF_CK(pG->room_no, RSF_COVER_OPEN)) {
        SceAtSetEnable(7, false);
        cObj* cover = SmdGetObjPtr(0x71);
        cover->setMove(true);
        cover->pos.y = 2800.0f;
    }
    if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        SetSstDispFlag(9, 1);
        RMF_OFF(RMF_BGM_STOP);
        RSF_ON(pG->room_no, RSF_WATER_OFF);
        SetSstDispFlag(0, 0);
        EffectEspDelete(0, 13, NULL, NULL);
        EffectEspgenDelete(0, 13, NULL);
        EffectEfmDelete(0, 13, NULL);
        SceAtSetEnable(0x11, false);
        SceAtSetEnable(0x12, false);
        SmdGetObjPtr(0)->setTrans(false);
        SmdGetObjPtr(14)->setTrans(true);
        SmdGetObjPtr(0x44)->model_info->blend_flag = 0;
        SmdSetTrans(0x55, 0);
        SmdSetTrans(0x5A, 0);
        SmdSetTrans(0x58, 0);
        SmdSetTrans(0x59, 0);
        SmdSetTrans(0x56, 0);
        SmdSetTrans(0x57, 0);
        SceAtSetEnable(14, false);
        SceAtSetEnable(15, true);
        SceAtSetEnable(12, false);
        SceAtSetEnable(13, false);
        eatChange();
        if (!RSF_CK(pG->room_no, RSF_DRY_EVENT_DONE)) {
            SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)dryEventTask, NULL, 1);
        }
    } else {
        SetSstDispFlag(9, 0);
        SmdSetTrans(0x58, 0);
        SmdSetTrans(0x59, 0);
        pWork->water_snd0 = SeAtSndCall(0);
        pWork->water_snd1 = SeAtSndCall(1);
        pWork->water_snd2 = SeAtSndCall(2);
        SceAtSetEnable(14, true);
        SceAtSetEnable(15, false);
    }
    if (pPL->pos.y < -5000.0f) {
        RMF_ON(RMF_BGM_STOP);
    }
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    if (RSF_CK(pG->room_no, RSF_BOX_AT_WALL_0)) {
        SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 2);
    }
    if (RSF_CK(pG->room_no, RSF_BOX_AT_WALL_1)) {
        SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
    }
    if (RSF_CK(pG->room_no, RSF_BOX_AT_WALL_2)) {
        SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 4);
    }
    pWork->box_eat0 = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
    pWork->box_eat1 = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
    pWork->box_eat2 = EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
    if (pSys->language) {
        SceAtSetEnable(12, false);
        SceAtSetEnable(13, false);
    }
}

void R10cMain()
{
    pWork->time++;
    if (Flg_ck(pG->item_flag, 9)) {
        SCF_ON(SCENARIO_FLAG_17);
    }
    pWork->box_eat0->setCoord(SmdGetObjPtr(0x61)->pos, SmdGetObjPtr(0x61)->ang);
    pWork->box_eat1->setCoord(SmdGetObjPtr(0x62)->pos, SmdGetObjPtr(0x62)->ang);
    pWork->box_eat2->setCoord(SmdGetObjPtr(0x63)->pos, SmdGetObjPtr(0x63)->ang);
}

/* The player climbs through the hole beside the waterfall, in or out. */
static void warpTask(int out)
{
    cPlayer* pl = pPL;
    Vec pos = { 66428.0f, -827.0f, 28530.0f };
    Vec ang = { 0.0f, -RAD(90.0f), 0.0f };
    Vec pl_pos;
    u32 stop = pG->stop_flag[0];

    KeyStop(0x540EFCF1000);
    Flg_set(pG->stop_flag, 0xFFFFFFFF);
    Flg_off(pG->stop_flag, 8);
    FadeOut(2, 10);
    SceSleep(10);
    SmdSetTrans(0x5C, 0);
    pG->stop_flag[0] = stop;
    FadeIn(2, 10);
    SceEventStart(false);
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    if (out == 0) {
        SndStrReq(1, 0x25, 0x80000003, 0, 0, 0.0f);
        {
            Mtx mat;
            low_RotMatrix(mat, ang);
            TransMatrix(mat, pos);
            PSMTXMultVec(mat, &warp_ofs0, &pl_pos);
            setPosAng(pPL, pl_pos, ang);
            cObj* obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
            if (!obj) {
                return;
            }
            pPL->setNoSuspend(1);
            pPL->cModel::motionSet(DataAdr(pG->room_data, 36), 10, 0, 0x201, 0);
            obj->motionSet(DataAdr(pG->room_data, 34), 10, 0, 1, 0);
            SceSleep((u32)MotionGetMaxFrame(&pPL->motion) - 30);
            FadeOut(2, 30);
            SceSleep(30);
            pPL->setNoSuspend(0);
            ObjMgr.destroy(obj);
        }
        {
            Vec next = { 68595.0f, -15000.0f, 26806.0f };
            setPosAng(pPL, next, 1.82f);
        }
        if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
            RMF_OFF(RMF_BGM_STOP);
        } else {
            RMF_ON(RMF_BGM_STOP);
        }
    } else {
        SndStrReq(1, 0x26, 0x80000003, 0, 0, 0.0f);
        {
            Mtx mat;
            low_RotMatrix(mat, ang);
            TransMatrix(mat, pos);
            PSMTXMultVec(mat, &warp_ofs1, &pl_pos);
            setPosAng(pPL, pl_pos, ang);
            cObj* obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
            if (!obj) {
                return;
            }
            pPL->setNoSuspend(1);
            pPL->cModel::motionSet(DataAdr(pG->room_data, 35), 10, 0, 1, 0);
            obj->motionSet(DataAdr(pG->room_data, 33), 10, 0, 1, 0);
            SceSleep((u32)MotionGetMaxFrame(&pPL->motion) - 30);
            FadeOut(2, 30);
            SceSleep(30);
            pPL->setNoSuspend(0);
            ObjMgr.destroy(obj);
        }
        {
            Vec next = { 65038.0f, -768.0f, 28296.0f };
            setPosAng(pPL, next, -1.56f);
        }
        RMF_OFF(RMF_BGM_STOP);
    }
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    SceEventEnd(0);
    CamCtrl.qfps.setPlayerLocation(pPL->mat, pPL->floor_normal);
    FadeIn(2, 30);
    SmdSetTrans(0x5C, 1);
    if (!RSF_CK(pG->room_no, RSF_WARPED)) {
        RSF_ON(pG->room_no, RSF_WARPED);
        OpeOwTypeSet(2);
    }
    SceExit();
}

/* Also called when the player skips the scene. */
static void emEventEnd()
{
    EmMgr.destroy(pWork->event_em);
    pPL->setNoSuspend(0);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    EM_LIST* list = &pG->em_list[3];
    list->set_no = 0;
    list->flag |= 0x1;
    cEm* em = EmSetFromList2(3, 1);
    pWork->man0.setPtr(em, true);
    list = &pG->em_list[4];
    list->flag |= 0x1;
    em = EmSetFromList2(4, 1);
    pWork->man1.setPtr(em, true);
    pPL->setPos(6609.0f, 0.0f, 17172.0f);
    pPL->setAng(0.0f, 0.56f, 0.0f);
    RMF_OFF(RMF_EM_EVENT_BGM);
    SceExit();
}

static void emEventTask()
{
    int time = 0;

    if (!RSF_CK(pG->room_no, RSF_EM_EVENT_DONE)) {
        RSF_ON(pG->room_no, RSF_EM_EVENT_DONE);
        RMF_OFF(RMF_BGM_STOP);
        EM_LIST* list = &pG->em_list[2];
        cEm* em = EmSetFromList2(2, 1);
        list->set_no = 0;
        em->setNoSuspend(1);
        pWork->event_em = em;
        EstSet(em, -1, NULL, NULL, 1, 0x1F, 1, 2, NULL, NULL);
        em->em_flag |= 0x1;
        MotionSetCore(em, &em->motion, (void*)DataAdr(pG->room_data, 38), NULL, 0, 1, 0);
        SndStrReq(1, 0x23, 0x80000003, 0, 0, 0.0f);
        SceEventStart(false);
        STA_ON(STATUS_FLAG_46);
        SceSetEventCancel(true, (void*)emEventEnd, NULL, -1, true);
        CamCtrl.CutCall(0x11);
        while (!CamCtrl.IsMotionEnd()) {
            time++;
            SceSleep(1);
        }
        CamCtrl.CutCall(0x12);
        while (!CamCtrl.IsMotionEnd()) {
            time++;
            if (time == 220) {
                RMF_ON(3);
                RMF_ON(RMF_EM_EVENT_BGM);
            }
            SceSleep(1);
        }
        pPL->setNoSuspend(1);
        pPL->setPos(3145.0f, 0.0f, 10394.0f);
        pPL->setAng(0.0f, 0.4f, 0.0f);
        CamCtrl.CutCall(0x13);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        emEventEnd();
    }
    SceExit();
}

static void bgmTask()
{
    int play = 0;

    for (;;) {
        if ((SceCkFindPL(NULL) == true || RMF_CK(RMF_EM_EVENT_BGM)) && !RMF_CK(RMF_BGM_STOP)) {
            if (play == 0) {
                SndRoomStrStart(1, 0, true);
                play = 1;
            }
        } else {
            if (play == 1) {
                SndRoomStrStop(3);
                play = 0;
            }
        }
        SceSleep(1);
    }
}

static void toolBegin()
{
}

static void toolEnd()
{
}

static void thunderTask()
{
    SceSleep(1);
    EffSetToolStateCallBack(0, toolBegin, toolEnd);
    u8 rnd = Rnd() % 30;
    int time = rnd * 5 + 90;
    for (;;) {
        if (time == 0) {
            if (!STA_CK(STATUS_FLAG_26)) {
                EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 0, NULL, NULL);
                u8 rnd = Rnd() % 30;
                time = rnd * 5 + 90;
            }
            SceSndCallThunder();
        }
        time--;
        SceSleep(1);
    }
}

/* The water */
static void setTexBlend()
{
    TEXBLEND_TBL* tbl = &tex_blend;
    cObj* obj;

    if (GetTexRenderMgr(&pWork->tex_render)) {
        tbl->num = 1;
        tbl->field_0x01 = 0;
        tbl->tex[0].no = 0xF7;
        tbl->tex[0].render_no = pWork->tex_render->no;
        pWork->tex_render->type = RTX_REPTYPE_1;
        TexRenderMng* render = pWork->tex_render;
        render->width = 64;
        render->height = 64;
        EstSet(NULL, -1, NULL, NULL, 1, 0, pWork->tex_render->est_flag | 1, 0, NULL, NULL);
    }
    obj = SmdGetObjPtr(14);
    obj->setTrans(false);
    obj = SmdGetObjPtr(0x5);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0x7);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0x0);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xC0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0x55);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xFF;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0x56);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xFF;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0x57);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xFF;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0x58);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xFF;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0x59);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xFF;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0x5A);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xFF;
    obj->overlay_kind = 2;
    obj->field_0x15f = 0x12;
    obj->overlay_rate = 0xA0;
    obj = SmdGetObjPtr(0xE);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->color.a = 0xF0;
    obj->overlay_kind = 2;
    obj->field_0x15f = 2;
    obj->overlay_rate = 0;
}

/* Turns a lever to an angle, it springs back a little there. 1 = it has arrived. The axis is not used, it is always z. */
static int leverMove(cObj* obj, float* speed, float goal, float start, int axis)
{
    int up;

    if (start < goal) {
        obj->parts->ang.z += *speed;
        up = 1;
    } else {
        obj->parts->ang.z -= *speed;
        up = 0;
    }
    if (*speed >= 0.0f) {
        if (up ? obj->parts->ang.z < goal : obj->parts->ang.z > goal) {
            *speed += lever_add * 1.85f;
        } else {
            *speed = -lever_add;
            obj->parts->ang.z = goal;
            return 1;
        }
    }
    return 0;
}

/* Also called when the player skips the scene. */
static void gateEventEnd()
{
    SndStop(pWork->gear_snd0, 0);
    SndStop(pWork->gear_snd1, 0);
    SndStop(pWork->water_snd0, 0);
    SndStop(pWork->water_snd1, 0);
    SndStop(pWork->field_0x68, 0);
    SndStop(pWork->water_snd2, 0);
    SndStop(pWork->field_0x54, 0);
    SndStop(pWork->wheel_snd0, 0);
    SndStop(pWork->wheel_snd1, 0);
    SndStrReq(pWork->event_str, 4, 0, 0);
    SceAtSetEnable(0x11, false);
    SceAtSetEnable(0x12, false);
    pWork->time = 0;
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)dryEventTask, NULL, 1);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_4F);
    EffectEspDelete(0x2001, 6, NULL, NULL);
    EffectEspgenDelete(0x2001, 6, NULL);
    EffectEfmDelete(0x2001, 6, NULL);
    EffectEspDelete(0x2001, 4, NULL, NULL);
    EffectEspgenDelete(0x2001, 4, NULL);
    EffectEfmDelete(0x2001, 4, NULL);
    EffectEspDelete(0x2001, 5, NULL, NULL);
    EffectEspgenDelete(0x2001, 5, NULL);
    EffectEfmDelete(0x2001, 5, NULL);
    SetSstDispFlag(9, 1);
    RSF_ON(pG->room_no, RSF_WATER_OFF);
    SetSstDispFlag(0, 0);
    EffectEspDelete(0, 13, NULL, NULL);
    EffectEspgenDelete(0, 13, NULL);
    EffectEfmDelete(0, 13, NULL);
    SceAtSetEnable(0x11, false);
    SceAtSetEnable(0x12, false);
    SndStop(pWork->water_snd0, 0);
    SndStop(pWork->water_snd1, 0);
    SndStop(pWork->water_snd2, 0);
    SmdGetObjPtr(0)->setTrans(false);
    SmdGetObjPtr(14)->setTrans(true);
    SmdSetTrans(0x55, 0);
    SmdSetTrans(0x5A, 0);
    SmdSetTrans(0x58, 0);
    SmdSetTrans(0x59, 0);
    SmdSetTrans(0x56, 0);
    SmdSetTrans(0x57, 0);
    SceAtSetEnable(14, false);
    SceAtSetEnable(15, true);
    SmdGetObjPtr(0x44)->model_info->blend_flag = 0;
    SceAtSetEnable(12, false);
    SceAtSetEnable(13, false);
    eatChange();
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* The lever that closes the sluice */
static void gateEventTask()
{
    SceEventStart(false);
    CamCtrl.CutCall(0x14);
    SceMesSet(0, 0x20, 1, 100, mesBottom());
    if (SceMesGetSelection() == 1) {
        SceAtSetEnable(5, false);
        STA_ON(STATUS_FLAG_4F);
        SndCall(6, 3, NULL, 0, 0, NULL);
        RMF_ON(RMF_BGM_STOP);
        CamCtrl.CutCall(0x14);
        float speed = 0.0f;
        SmdGetObjPtr(12)->setMove(true);
        while (!leverMove(SmdGetObjPtr(12), &speed, -1.6f, 0.0f, 2)) {
            SceSleep(1);
        }
        SceSleep(15);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        pWork->event_str = SndStrReq(1, 0xC7, 0x80000003, 0, 0, 0.0f);
        SceSetEventCancel(true, (void*)gateEventEnd, NULL, -1, true);
        RSF_ON(pG->room_no, RSF_LEVER_PULLED);
        EstSet(NULL, -1, NULL, NULL, 1, 4, 0x2001, 6, NULL, NULL);
        CamCtrl.CutCall(0x15);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        RSF_ON(pG->room_no, RSF_GEAR_TURNS);
        CamCtrl.CutCall(0x16);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(0x17);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(0x18);
        EstSet(NULL, -1, NULL, NULL, 1, 9, 0x2001, 6, NULL, NULL);
        SceSleep(80);
        RSF_ON(pG->room_no, RSF_WATER_OFF);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SmdSetTrans(0x56, 0);
        SmdSetTrans(0x57, 0);
        SceAtSetEnable(14, false);
        SceAtSetEnable(15, true);
        SceAtSetEnable(12, false);
        SceAtSetEnable(13, false);
        eatChange();
        SndStop(pWork->water_snd0, 0);
        SndStop(pWork->water_snd1, 0);
        SndStop(pWork->water_snd2, 0);
        SmdGetObjPtr(0)->setTrans(false);
        SmdGetObjPtr(14)->setTrans(true);
        SetSstDispFlag(0, 0);
        EffectEspDelete(0, 13, NULL, NULL);
        EffectEspgenDelete(0, 13, NULL);
        EffectEfmDelete(0, 13, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 8, 0x2001, 6, NULL, NULL);
        CamCtrl.CutCall(0x19);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SetSstDispFlag(9, 1);
        SceSetEventCancel(false, NULL, NULL, -1, true);
        SceSetEventCancel(false, NULL, NULL, -1, true);
        gateEventEnd();
    } else {
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        STA_OFF(STATUS_FLAG_4F);
        SceExit();
    }
}

/* Also called when the player skips the scene. */
static void dryEventEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->em0->setNoSuspend(0);
    pWork->em1->setNoSuspend(0);
    pWork->em2->setNoSuspend(0);
    pWork->em3->setNoSuspend(0);
    pWork->em4->setNoSuspend(0);
    pWork->em5->setNoSuspend(0);
    pWork->em6->setNoSuspend(0);
    SceExit();
}

/* The enemies that come when the water is off */
static void dryEventTask()
{
    if (!RSF_CK(pG->room_no, RSF_DRY_EVENT_DONE)) {
        RSF_ON(pG->room_no, RSF_DRY_EVENT_DONE);
        SceSleep(30);
        RMF_OFF(RMF_BGM_STOP);
        SndStrReq(1, 7, 3, 0, 0, 0.0f);
        SceEventStart(true);
        CamCtrl.CutCall(0x1B);
        pWork->man0.destroy();
        pWork->man1.destroy();
        pWork->em0 = setEm(6, -1, true, true, true);
        pWork->em1 = setEm(7, -1, true, true, true);
        pWork->em2 = setEm(8, -1, true, true, true);
        pWork->em3 = setEm(9, -1, true, true, true);
        pWork->em4 = setEm(10, -1, true, true, true);
        pWork->em5 = setEm(11, -1, true, true, true);
        pWork->em6 = setEm(12, -1, true, true, true);
        pWork->em0->setNoSuspend(1);
        pWork->em1->setNoSuspend(1);
        pWork->em2->setNoSuspend(1);
        pWork->em3->setNoSuspend(1);
        pWork->em4->setNoSuspend(1);
        pWork->em5->setNoSuspend(1);
        pWork->em6->setNoSuspend(1);
        SceSetEventCancel(true, (void*)dryEventEnd, NULL, -1, true);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        dryEventEnd();
    }
    SceExit();
}

/* The water wheel, its gears and the sluice */
static void waterTask()
{
    float speed_max = 0.0163f;
    float speed_add = 0.00023812501f;
    float gear_speed = 0.0f;
    float wheel_speed = 0.0f;
    float door_speed = 0.0f;
    float gate_speed = 30.0f;
    cObj* obj0 = SmdGetObjPtr(6);
    cObj* obj1 = SmdGetObjPtr(10);
    cObj* obj2 = SmdGetObjPtr(0x33);
    cObj* obj3 = SmdGetObjPtr(8);
    cObj* gear0 = SmdGetGroupObjPtr(0x35);
    cObj* gear1 = SmdGetGroupNext(gear0);
    Vec* rot0 = &((cObjScr*)obj0)->rotate.speed;
    Vec* rot1 = &((cObjScr*)obj1)->rotate.speed;
    Vec* rot2 = &((cObjScr*)obj2)->rotate.speed;
    Vec* rot3 = &((cObjScr*)obj3)->rotate.speed;

    gear0->setMove(true);
    gear1->setMove(true);
    cObj* door0 = SmdGetGroupObjPtr(4);
    cObj* door1 = SmdGetGroupObjPtr(0x5A);
    door0->setMove(true);
    door1->setMove(true);
    cObj* gate0 = SmdGetGroupObjPtr(0x6D);
    cObj* gate1 = SmdGetGroupObjPtr(0x72);
    gate0->setMove(true);
    gate1->setMove(true);
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
            if (pWork->time < 100) {
                door0->ang.y = -1.2f;
            }
            if (door0->ang.y > -1.2f) {
                SmdSetTrans(0x58, 1);
                SmdSetTrans(0x59, 1);
                SmdSetTrans(0x56, 0);
                SmdSetTrans(0x57, 0);
                SceAtSetEnable(14, false);
                SceAtSetEnable(15, true);
                SceAtSetEnable(12, false);
                SceAtSetEnable(13, false);
                eatChange();
                door_speed += 0.001f;
                door0->ang.y -= door_speed;
                if (door0->ang.y <= -1.2f) {
                    door0->ang.y = -1.2f;
                }
                door1->ang.y = door0->ang.y;
            }
        }
        if (RSF_CK(pG->room_no, RSF_WATER_OFF)) {
            if (pWork->time > 100 && gate_speed == 30.0f) {
                SndStop(pWork->water_snd1, 0);
            }
            gate_speed -= 20.0f;
            if (gate0->pos.y > 300.0f) {
                gate0->pos.y += gate_speed;
                gate1->pos.y += gate_speed;
            }
            if (gate0->pos.y <= -500.0f) {
                gate0->pos.y = -500.0f;
                gate1->pos.y = -500.0f;
            }
            if (gate0->pos.y < 1300.0f) {
                cObj* water = SmdGetObjPtr(0);
                water->setMove(true);
                water->pos.y += (gate0->pos.y - 1300.0f + -647.0f - water->pos.y) * 0.12f;
            }
        }
        if (!RSF_CK(pG->room_no, RSF_GEAR_TURNS) && !RSF_CK(pG->room_no, RSF_WATER_OFF)) {
            if (wheel_speed == 0.0f) {
                EffectEspDelete(0x2001, 4, NULL, NULL);
                EffectEspgenDelete(0x2001, 4, NULL);
                EffectEfmDelete(0x2001, 4, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, 5, 0x2001, 4, NULL, NULL);
                pWork->wheel_snd0 = SndCall(6, 0x56, &wheel_pos0, 0, 0, NULL);
                pWork->wheel_snd1 = SndCall(6, 0x59, &wheel_pos1, 0, 0, NULL);
            }
            wheel_speed += speed_add;
            if (wheel_speed > speed_max) {
                wheel_speed = speed_max;
            }
        } else {
            wheel_speed *= 0.95f;
            if (wheel_speed != 0.0f && wheel_speed < 0.0001f) {
                wheel_speed = 0.0f;
                EffectEspDelete(0x2001, 4, NULL, NULL);
                EffectEspgenDelete(0x2001, 4, NULL);
                EffectEfmDelete(0x2001, 4, NULL);
                SndCall(6, 0x5C, &wheel_pos0, 0, 0, NULL);
                SndCall(6, 0x61, &wheel_pos1, 0, 0, NULL);
            }
        }
        rot0->z = wheel_speed;
        rot1->z = -wheel_speed;
        rot2->y = -wheel_speed;
        if (RSF_CK(pG->room_no, RSF_GEAR_TURNS)) {
            if (RSF_CK(pG->room_no, RSF_WATER_OFF)) {
                if (gear_speed != 0.0f) {
                    gear_speed = 0.0f;
                    EffectEspDelete(0x2001, 5, NULL, NULL);
                    EffectEspgenDelete(0x2001, 5, NULL);
                    EffectEfmDelete(0x2001, 5, NULL);
                    SndStop(pWork->gear_snd0, 0);
                    SndStop(pWork->gear_snd1, 0);
                }
            } else {
                if (gear_speed == 0.0f) {
                    EffectEspDelete(0x2001, 5, NULL, NULL);
                    EffectEspgenDelete(0x2001, 5, NULL);
                    EffectEfmDelete(0x2001, 5, NULL);
                    EstSet(NULL, -1, NULL, NULL, 1, 6, 0x2001, 5, NULL, NULL);
                    pWork->gear_snd0 = SndCall(6, 0x56, &gear_pos, 0, 0, NULL);
                    pWork->gear_snd1 = SndCall(6, 0x59, &gear_pos, 0, 0, NULL);
                }
                gear_speed += speed_add;
                if (gear_speed > speed_max) {
                    gear_speed = speed_max;
                }
            }
        } else {
            gear_speed *= 0.95f;
            if (gear_speed != 0.0f && gear_speed < 0.0001f) {
                gear_speed = 0.0f;
                EffectEspDelete(0x2001, 5, NULL, NULL);
                EffectEspgenDelete(0x2001, 5, NULL);
                EffectEfmDelete(0x2001, 5, NULL);
                SndStop(pWork->gear_snd0, 0);
                SndStop(pWork->gear_snd1, 0);
            }
        }
        rot3->z = gear_speed;
        gear0->ang.y += gear_speed;
        gear1->ang.y -= gear_speed;
        SceSleep(1);
    }
}

void DoorOpenEnd()
{
    EffectEspDelete(0, 3, NULL, NULL);
    EffectEspgenDelete(0, 3, NULL);
    EffectEfmDelete(0, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 9, 1, 3, NULL, NULL);
}

void DoorCloseEnd()
{
    EffectEspDelete(0, 3, NULL, NULL);
    EffectEspgenDelete(0, 3, NULL);
    EffectEfmDelete(0, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 8, 1, 3, NULL, NULL);
}

static void hitMatUpdate(cEm* em)
{
    RotMatrix(em->mat, em->ang);
    TransMatrix(em->mat, em->pos);
    ScaleMatrix(em->mat, em->sca);
    em->partsMatCalc();
    em->partsWorldCalc();
}

/* The three boxes that swing on their ropes until they are shot down */
static void boxTask()
{
    Vec dir0;
    Vec dir1;
    Vec dir2;
    Mtx mat;
    Vec pos;

    PSVECSubtract(&SmdGetObjPtr(0x61)->pos, &SmdGetObjPtr(0x5E)->pos, &dir0);
    PSVECSubtract(&SmdGetObjPtr(0x62)->pos, &SmdGetObjPtr(0x5F)->pos, &dir1);
    PSVECSubtract(&SmdGetObjPtr(0x63)->pos, &SmdGetObjPtr(0x60)->pos, &dir2);
    SmdGetObjPtr(0x5E)->setMove(true);
    SmdGetObjPtr(0x5F)->setMove(true);
    SmdGetObjPtr(0x60)->setMove(true);
    SmdGetObjPtr(0x61)->setMove(true);
    SmdGetObjPtr(0x62)->setMove(true);
    SmdGetObjPtr(0x63)->setMove(true);
    SmdGetObjPtr(0x6A)->setMove(true);
    SmdGetObjPtr(0x6B)->setMove(true);
    SmdGetObjPtr(0x6C)->setMove(true);
    float ang0 = 0.0f;
    float ang1 = 0.0f;
    float ang2 = 0.0f;
    float speed0 = 0.01f;
    float speed1 = 0.05f;
    float speed2 = 0.06f;
    if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_0)) {
        pWork->hit0 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x61)->pos, &SmdGetObjPtr(0x61)->ang, 0);
        YarareInitCube(pWork->hit0, 0.0f, 0.0f, 0.0f, 750.0f, 1500.0f, 750.0f, 0, 1);
        pWork->hit1 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x61)->pos, &SmdGetObjPtr(0x61)->ang, 0);
        YarareInitCube(pWork->hit1, 0.0f, 1500.0f, 0.0f, 100.0f, 1800.0f, 100.0f, 0, 1);
        pWork->hit2 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x61)->pos, &SmdGetObjPtr(0x61)->ang, 0);
        YarareInitCube(pWork->hit2, 0.0f, 450.0f, 0.0f, 500.0f, 1500.0f, 500.0f, 0, 1);
    } else {
        SmdSetTrans(0x6A, 0);
        SceExec(SCE_TASK_ANY, (void*)boxFallTask, SmdGetObjPtr(0x61), 0, SCE_PRIORITY_2, NULL);
        cObj* box = SmdGetObjPtr(0x61);
        box->pos.x = 93412.0f;
        box->pos.y = -16601.0f;
        box->pos.z = 32568.0f;
    }
    if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_1)) {
        pWork->hit3 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x62)->pos, &SmdGetObjPtr(0x62)->ang, 0);
        YarareInitCube(pWork->hit3, 0.0f, 0.0f, 0.0f, 750.0f, 1500.0f, 750.0f, 0, 1);
        pWork->hit4 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x62)->pos, &SmdGetObjPtr(0x61)->ang, 0);
        YarareInitCube(pWork->hit4, 0.0f, 1500.0f, 0.0f, 100.0f, 1800.0f, 100.0f, 0, 1);
        pWork->hit5 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x62)->pos, &SmdGetObjPtr(0x61)->ang, 0);
        YarareInitCube(pWork->hit5, 0.0f, 450.0f, 0.0f, 500.0f, 1500.0f, 500.0f, 0, 1);
    } else {
        SmdSetTrans(0x6B, 0);
        SceExec(SCE_TASK_ANY, (void*)boxFallTask, SmdGetObjPtr(0x62), 0, SCE_PRIORITY_2, NULL);
        cObj* box = SmdGetObjPtr(0x62);
        box->pos.x = 93412.0f;
        box->pos.y = -16601.0f;
        box->pos.z = 42216.0f;
    }
    if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_2)) {
        pWork->hit6 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x63)->pos, &SmdGetObjPtr(0x63)->ang, 0);
        YarareInitCube(pWork->hit6, 0.0f, 0.0f, 0.0f, 750.0f, 1500.0f, 750.0f, 0, 1);
        pWork->hit7 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x63)->pos, &SmdGetObjPtr(0x61)->ang, 0);
        YarareInitCube(pWork->hit7, 0.0f, 1500.0f, 0.0f, 100.0f, 1800.0f, 100.0f, 0, 1);
        pWork->hit8 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x63)->pos, &SmdGetObjPtr(0x61)->ang, 0);
        YarareInitCube(pWork->hit8, 0.0f, 450.0f, 0.0f, 500.0f, 1500.0f, 500.0f, 0, 1);
    } else {
        SmdSetTrans(0x6C, 0);
        SceExec(SCE_TASK_ANY, (void*)boxFallTask, SmdGetObjPtr(0x63), 0, SCE_PRIORITY_2, NULL);
        cObj* box = SmdGetObjPtr(0x63);
        box->pos.x = 93412.0f;
        box->pos.y = -16601.0f;
        box->pos.z = 46723.0f;
    }
    for (;;) {
        ang0 += speed0 * swing_time;
        ang1 += speed1 * swing_time;
        ang2 += speed2 * swing_time;
        if (ang0 > 0.0f) {
            speed0 -= swing_add;
        } else {
            speed0 += swing_add;
        }
        if (ang1 > 0.0f) {
            speed1 -= swing_add;
        } else {
            speed1 += swing_add;
        }
        if (ang2 > 0.0f) {
            speed2 -= swing_add;
        } else {
            speed2 += swing_add;
        }
        if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_0)) {
            SmdGetObjPtr(0x5E)->ang.y = ang0;
            SmdGetObjPtr(0x61)->ang.y = ang0;
            SmdGetObjPtr(0x6A)->ang.y = ang0;
            RotMatrix(mat, SmdGetObjPtr(0x5E)->ang);
            PSMTXMultVec(mat, &dir0, &pos);
            PSVECAdd(&pos, &SmdGetObjPtr(0x5E)->pos, &pos);
            SmdGetObjPtr(0x61)->pos = pos;
            SmdGetObjPtr(0x6A)->pos.x = pos.x;
            SmdGetObjPtr(0x6A)->pos.z = pos.z;
            pWork->hit0->pos = pos;
            pWork->hit1->pos = pos;
            pWork->hit2->pos = pos;
            pWork->hit0->ang.y = ang0;
            pWork->hit1->ang.y = ang0;
            pWork->hit2->ang.y = ang0;
            hitMatUpdate(pWork->hit0);
            hitMatUpdate(pWork->hit1);
            hitMatUpdate(pWork->hit2);
        }
        if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_1)) {
            SmdGetObjPtr(0x5F)->ang.y = ang1;
            SmdGetObjPtr(0x62)->ang.y = ang1;
            SmdGetObjPtr(0x6B)->ang.y = ang1;
            RotMatrix(mat, SmdGetObjPtr(0x5F)->ang);
            PSMTXMultVec(mat, &dir1, &pos);
            PSVECAdd(&pos, &SmdGetObjPtr(0x5F)->pos, &pos);
            SmdGetObjPtr(0x62)->pos = pos;
            SmdGetObjPtr(0x6B)->pos.x = pos.x;
            SmdGetObjPtr(0x6B)->pos.z = pos.z;
            pWork->hit3->pos = pos;
            pWork->hit4->pos = pos;
            pWork->hit5->pos = pos;
            pWork->hit3->ang.y = ang1;
            pWork->hit4->ang.y = ang1;
            pWork->hit5->ang.y = ang1;
            hitMatUpdate(pWork->hit3);
            hitMatUpdate(pWork->hit4);
            hitMatUpdate(pWork->hit5);
        }
        if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_2)) {
            SmdGetObjPtr(0x60)->ang.y = ang2;
            SmdGetObjPtr(0x63)->ang.y = ang2;
            SmdGetObjPtr(0x6C)->ang.y = ang2;
            RotMatrix(mat, SmdGetObjPtr(0x60)->ang);
            PSMTXMultVec(mat, &dir2, &pos);
            PSVECAdd(&pos, &SmdGetObjPtr(0x60)->pos, &pos);
            SmdGetObjPtr(0x63)->pos = pos;
            SmdGetObjPtr(0x6C)->pos.x = pos.x;
            SmdGetObjPtr(0x6C)->pos.z = pos.z;
            pWork->hit6->pos = pos;
            pWork->hit7->pos = pos;
            pWork->hit8->pos = pos;
            pWork->hit6->ang.y = ang2;
            pWork->hit7->ang.y = ang2;
            pWork->hit8->ang.y = ang2;
            hitMatUpdate(pWork->hit6);
            hitMatUpdate(pWork->hit7);
            hitMatUpdate(pWork->hit8);
        }
        if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_0)) {
            if (pWork->hit0->ckStatus() == 1 || pWork->hit1->ckStatus() == 1 || pWork->hit2->ckStatus() == 1) {
                pWork->hit0->hp = 0;
                pWork->hit1->hp = 0;
                pWork->hit2->hp = 0;
                SmdSetTrans(0x6A, 0);
                SndCall(6, 1, &SmdGetObjPtr(0x61)->pos, 0, 0, NULL);
                EstSet(NULL, -1, &SmdGetObjPtr(0x61)->pos, NULL, 1, 10, 0, 0, NULL, NULL);
                SceExec(SCE_TASK_ANY, (void*)boxFallTask, SmdGetObjPtr(0x61), 0, SCE_PRIORITY_2, NULL);
                RSF_ON(pG->room_no, RSF_BOX_SHOT_0);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_1)) {
            if (pWork->hit3->ckStatus() == 1 || pWork->hit4->ckStatus() == 1 || pWork->hit5->ckStatus() == 1) {
                pWork->hit3->hp = 0;
                pWork->hit4->hp = 0;
                pWork->hit5->hp = 0;
                SmdSetTrans(0x6B, 0);
                SndCall(6, 1, &SmdGetObjPtr(0x62)->pos, 0, 0, NULL);
                EstSet(NULL, -1, &SmdGetObjPtr(0x62)->pos, NULL, 1, 10, 0, 0, NULL, NULL);
                SceExec(SCE_TASK_ANY, (void*)boxFallTask, SmdGetObjPtr(0x62), 0, SCE_PRIORITY_2, NULL);
                RSF_ON(pG->room_no, RSF_BOX_SHOT_1);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_BOX_SHOT_2)) {
            if (pWork->hit6->ckStatus() == 1 || pWork->hit7->ckStatus() == 1 || pWork->hit8->ckStatus() == 1) {
                pWork->hit6->hp = 0;
                pWork->hit7->hp = 0;
                pWork->hit8->hp = 0;
                SmdSetTrans(0x6C, 0);
                SndCall(6, 1, &SmdGetObjPtr(0x63)->pos, 0, 0, NULL);
                EstSet(NULL, -1, &SmdGetObjPtr(0x63)->pos, NULL, 1, 10, 0, 0, NULL, NULL);
                SceExec(SCE_TASK_ANY, (void*)boxFallTask, SmdGetObjPtr(0x63), 0, SCE_PRIORITY_2, NULL);
                RSF_ON(pG->room_no, RSF_BOX_SHOT_2);
            }
        }
        SceSleep(1);
    }
}

/* A box falls into the water and drifts to the wall. */
static void boxFallTask(cObj* box)
{
    float flow = 0.0f;
    float speed = -20.0f;
    int in_water = 0;
    int at_wall = 0;

    for (;;) {
        speed += fall_add;
        float depth = box->pos.y - -16141.0f;
        if (depth < 0.0f) {
            float rate = speed < -100.0f ? 0.8f : 0.935f;
            speed *= rate;
            speed += depth * 0.0025f * fall_add;
        }
        if (box->pos.x < 93412.0f && box->pos.y < -16141.0f) {
            if (!in_water) {
                in_water = 1;
                SndCall(6, 13, &box->pos, 0, 0, NULL);
                float height;
                if (GetWaterHeight(box->pos, &height)) {
                    Vec pos = box->pos;
                    pos.y = 0.0f;
                    EstSet(NULL, -1, &pos, NULL, 1, 7, 0, 0, NULL, NULL);
                }
            }
            flow += flow_add;
            if (flow > 100.0f) {
                flow = 100.0f;
            }
        }
        float x = box->pos.x;
        if (x >= 93412.0f) {
            flow = 0.0f;
            box->pos.x = 93412.0f;
            box->ang.y *= 0.96f;
            if (!at_wall) {
                at_wall = 1;
                if (pWork->time > 100) {
                    SndCall(6, 14, &box->pos, 0, 0, NULL);
                }
                Vec pos = { 0.0f, 0.0f, 0.0f };
                Vec ang = { 0.0f, 0.0f, 0.0f };
                if (box == SmdGetObjPtr(0x61)) {
                    RSF_ON(pG->room_no, RSF_BOX_AT_WALL_0);
                    SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 2);
                }
                if (box == SmdGetObjPtr(0x62)) {
                    RSF_ON(pG->room_no, RSF_BOX_AT_WALL_1);
                    SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
                }
                if (box == SmdGetObjPtr(0x63)) {
                    RSF_ON(pG->room_no, RSF_BOX_AT_WALL_2);
                    SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 4);
                }
            }
            box->pos.y += (-16601.0f - box->pos.y) * 0.05f;
            speed *= 0.5f;
        }
        if (in_water == 1) {
            if (box == SmdGetObjPtr(0x61)) {
                box->pos.z += (32568.0f - box->pos.z) * 0.022f;
            }
            if (box == SmdGetObjPtr(0x62)) {
                box->pos.z += (42216.0f - box->pos.z) * 0.022f;
            }
            if (box == SmdGetObjPtr(0x63)) {
                box->pos.z += (46723.0f - box->pos.z) * 0.022f;
            }
            box->ang.y *= 0.97f;
        }
        box->pos.x += flow;
        box->pos.y += speed;
        SceSleep(1);
    }
}

/* The cover that opens when the thing beside it is taken */
static void coverTask()
{
    SceMesSet(3, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() == 2) {
        SceExit();
    }
    SceAtDataReset(0x80);
    SceAtExecute(0x80);
    while (!SceAtItemFlgCk(0x80)) {
        SceSleep(1);
    }
    SceEventStart(false);
    CamCtrl.CutCall(0x1A);
    float speed = 25.0f;
    EstSet(NULL, -1, NULL, NULL, 1, 12, 1, 3, NULL, NULL);
    SndCall(6, 0, NULL, 0, 0, NULL);
    for (;;) {
        cObj* cover = SmdGetObjPtr(0x71);
        cover->setMove(true);
        cover->pos.y += speed;
        speed *= 0.997f;
        if (cover->pos.y > 2400.0f) {
            break;
        }
        SceSleep(1);
    }
    SndCall(6, 6, NULL, 0, 0, NULL);
    SceAtSetEnable(7, false);
    RSF_ON(pG->room_no, RSF_COVER_OPEN);
    Flg_on(pG->door_flag, 0x27);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    Vec pos = { 40147.0f, -14349.0f, 36583.0f };
    Vec ang = { 0.0f, -1.4f, 0.0f };
    pPL->setPos(pos);
    pPL->setAng(ang);
    OpeSetOpenTerm((OpeMdtNo)9, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    SceExit();
}

/* Without the water shots go through where it was. */
static void eatChange()
{
    if (!RMF_CK(RMF_EAT_CHANGED)) {
        RMF_ON(RMF_EAT_CHANGED);
        Vec zero = { 0.0f, 0.0f, 0.0f };
        pWork->dry_eat = EatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 7);
        EatMgr.destroy(pWork->water_eat);
    }
}
