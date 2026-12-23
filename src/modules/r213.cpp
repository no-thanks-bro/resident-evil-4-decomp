/* Room 213: the nest under the ceiling, and the bridge that comes down when its two chains are shot */
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em_atck.h"
#include "em_cloth.h"
#include "em_dmg.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "obj1d.h"
#include "pen_cloth.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "rnd.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sub.h"
#include "vu0vec.h"

/* What the game remembers of this room. */
enum R213_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_LEVER_PULLED = 1,
    RSF_NEST_FALLEN = 2,
    RSF_CHAIN_CUT_0 = 3,
    RSF_CHAIN_CUT_1 = 4,
    RSF_BRIDGE_DOWN = 7,
    RSF_BRIDGE_HALF = 8,
    RSF_BOX_OPEN_0 = 9,
    RSF_BOX_OPEN_1 = 10,
    RSF_BOX_OPEN_2 = 11,
    RSF_EM_C3_SET = 12,
    RSF_EM_CA_SET = 13
};

enum { R213_EM_NUM = 9, R213_SAT_MAX = 3, R213_CHAIN_NUM = 2, R213_CHAIN_PARTS = 18 };

/* What chainSet() does with a chain that holds the bridge. */
enum { CHAIN_CREATE, CHAIN_TARGET, CHAIN_CUT, CHAIN_REMOVE };

/* How the bridge stands. */
enum { BRIDGE_UP, BRIDGE_HALF, BRIDGE_DOWN };

struct R213_WORK {
    TexRenderMng* tex_render;        /* 0x00 */
    u8 field_0x04[0x4];              /* 0x04 */
    cEmHit* hit[5];                  /* 0x08: the nest, then the ends of the two chains */
    cEmWrap em[R213_EM_NUM];         /* 0x1C */
    cSat* sat[R213_SAT_MAX];         /* 0x88: of the nest, of the bridge up and down */
    cSat* eat[R213_SAT_MAX];         /* 0x94: of the nest, -, of the bridge */
    cObjChain* chain[R213_CHAIN_NUM];  /* 0xA0 */
    float ang;                       /* 0xA8: of the bridge */
    float ang_to;                    /* 0xAC: where it turns to */
    float ang_next;                  /* 0xB0: where it turns to when the next chain is cut */
    s32 cut_num;                     /* 0xB4: how many chains are cut */
    u8 field_0xb8[0x4];              /* 0xB8 */
    s32 is_str;                      /* 0xBC: the music of the fight plays */
};

static TEXBLEND_TBL tex_blend;
static R213_WORK* pWork;
static EM_HIT_WORK* pHitWork;
CLOTH_INFO Cloth;

static void setOpenedBox(int no);
static void openBox(int no);
static void nestInit();
static void nestTask();
static void nestClear();
static void nestFall();
static void nestFallEnd();
static void enemyTask();
static void bridgeInit();
static void chainInit(int no, int obj_no, int hit_no, int flag);
static void leverSet(int is_pulled);
static void bridgeSet(int state);
static void chainSet(int kind, int no, int obj_no, int hit_no, int flag);
static void bridgeTask();
static void bridgeMove(float ang, u8 is_first);
static void bridgeAng(float ang);
static void chainMove(int no, int obj_no, int flag, float ang, int is_force);
static void chainDamage(int no, int obj_no, int hit_no, int flag);
static void countCut();
static void leverPull();
static void leverPullEnd();
static void chainCut(int is_right);
static void chainCutEnd();
static void bridgeFall();
static void bridgeFallEnd();
static void strTask();
static void eventTask();
void Evt_R213S00_Func(Event* evt, u32 arg1);

static Vec bridge_pos = { -14500.0f, 0.0f, -53000.0f };
static Vec bridge_ang = { 0.0f, 0.0f, 0.0f };

/* The nest breathes: how fast each axis goes, and how far. */
static float nest_speed_x = 0.07f;
static float nest_speed_y = 0.06f;
static float nest_speed_z = 0.04f;
static float nest_size_x = 0.04f;
static float nest_size_y = 0.005f;
static float nest_size_z = 0.03f;

/* The parts of a chain, and what each one hangs on and holds. */
static u8 chain_parts_no[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18,
};
static u8 chain_parent_no[] = {
    0xFF, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17,
};
static u8 chain_child_no[] = {
    2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 0xFF,
};
int NumClothTbl = R213_CHAIN_PARTS;

void R213Init()
{
    pWork = (R213_WORK*)mem_calloc(sizeof(R213_WORK), NULL, 0, true, 13, 16);

    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    cEmDoor* door0;
    cEmDoor* door1;

    for (int i = 0; i < R213_SAT_MAX; i++) {
        pWork->sat[i] = NULL;
        pWork->eat[i] = NULL;
    }
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 2);
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &bridge_pos, &bridge_ang, 2);
    EvtMgr.SetFunc("evt_r213s00_func", (u32)Evt_R213S00_Func);
    if (getRoomEtcDoor(0x22, &door0, 1) && getRoomEtcDoor(0x23, &door1, 1)) {
        door0->setDoor(door1);
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        EmReadSearch(GetEmIdFromList(0xC4), NULL, 0);
        SceAtSetEnable(2, true);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
    } else {
        SceAtSetEnable(2, false);
        SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    nestInit();
    SceSetItemEvent(0xA, 0x81, RSF_BOX_OPEN_0, 9, (void*)openBox, (void*)setOpenedBox, (void*)0x81, false);
    SceSetItemEvent(0xB, 0x84, RSF_BOX_OPEN_1, 12, (void*)openBox, (void*)setOpenedBox, (void*)0x84, false);
    SceSetItemEvent(0xC, 0x90, RSF_BOX_OPEN_2, 13, (void*)openBox, (void*)setOpenedBox, (void*)0x90, false);
    bridgeInit();
    SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SetSstAddAreaFlag(0x800);
}

void R213Main()
{
}

static void setOpenedBox(int no)
{
    if (no == 0x81) {
        OpenBoxMain(OPEN_BOX_LID_X_MINUS, true, 0x5B, 0x42, -1, -1);
    }
    if (no == 0x84) {
        OpenBoxMain(OPEN_BOX_SLIDE_Z_MINUS, true, 0x1B, 0x44, -1, -1);
    }
    if (no == 0x90) {
        OpenBoxMain(OPEN_BOX_SLIDE_Z_MINUS, true, 0x1B, 0x45, -1, -1);
    }
    SceExit();
}

static void openBox(int no)
{
    if (no == 0x81) {
        OpenBoxMain(OPEN_BOX_LID_X_MINUS, false, 0x5B, 0x42, -1, -1);
    }
    if (no == 0x84) {
        OpenBoxMain(OPEN_BOX_SLIDE_Z_MINUS, false, 0x1B, 0x44, -1, -1);
    }
    if (no == 0x90) {
        OpenBoxMain(OPEN_BOX_SLIDE_Z_MINUS, false, 0x1B, 0x45, -1, -1);
    }
}

static void nestInit()
{
    TEXBLEND_TBL* tbl = &tex_blend;

    pWork->tex_render = NULL;
    if (RSF_CK(pG->room_no, RSF_NEST_FALLEN)) {
        nestClear();
        return;
    }
    SceAtSetEnable(0x87, false);
    SceAtSetEnable(0x88, false);
    SceAtSetEnable(0x89, false);
    SceAtSetEnable(0x8A, false);
    SceAtSetEnable(0x8B, false);
    SceAtSetEnable(0x8C, false);
    SceAtSetEnable(0x8D, false);
    SceAtSetEnable(0x8E, false);
    if (GetTexRenderMgr(&pWork->tex_render)) {
        tbl->num = 1;
        tbl->field_0x01 = 0;
        tbl->tex[0].no = 0xF7;
        tbl->tex[0].render_no = pWork->tex_render->no;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, pWork->tex_render->est_flag | 1, 2, NULL, NULL);
    }
    cObj* obj = SmdGetObjPtr(0x12);
    if (obj) {
        obj->model_info->setTexBlendTbl(tbl);
        obj->model_info->setBlendRatio(0xFF);
        obj->overlay_kind = 1;
        obj->field_0x15f = 15;
        obj->overlay_rate = 180;
        obj->model_info->setSpecular(0xFF, 0xFF, 0xFF);
    }
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 5, 1, 2, NULL, NULL);
    SceExec(SCE_TASK_ANY, (void*)nestTask, NULL, 0, SCE_PRIORITY_2, NULL);
    cObj* nest = SmdGetObjPtr(0x12);
    if (nest) {
        pWork->hit[0] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &nest->pos, NULL, 3);
        cEmHit* hit = pWork->hit[0];
        if (hit) {
            pHitWork = &hit->wk;
            YarareInit(hit, 0.0f, -9000.0f, 0.0f, 6000.0f, 15000.0f, 0, 0x81);
            YarareAdd(hit, &pHitWork->yarare[0], 200.0f, -12000.0f, 600.0f, 5000.0f, 0.0f, 0, 0x81);
            YarareAdd(hit, &pHitWork->yarare[1], 100.0f, -15000.0f, 800.0f, 3700.0f, 0.0f, 0, 0x81);
            YarareAdd(hit, &pHitWork->yarare[2], 300.0f, -17500.0f, 500.0f, 2900.0f, 0.0f, 0, 0x81);
            YarareAdd(hit, &pHitWork->yarare[3], 500.0f, -20000.0f, 300.0f, 1800.0f, 0.0f, 0, 0x81);
            hit->hp = 6000;
        }
    }
}

/* The nest breathes and buzzes until enough shots have hit it. */
static void nestTask()
{
    cObj* nest0 = SmdGetObjPtr(0x11);
    cObj* nest1 = SmdGetObjPtr(0x12);

    if (nest0 == NULL) {
        SceExit();
    }
    if (nest1 == NULL) {
        SceExit();
    }
    nest0->be_flag |= BE_MOVE;
    nest1->be_flag |= BE_MOVE;

    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    int se_wait = 0;

    for (;;) {
        se_wait--;
        if (se_wait <= 0) {
            se_wait = (u8)(Rnd() % 20) + 60;
            SndCall(6, 3, &nest0->pos, 0, 0, NULL);
        }
        x += nest_speed_x;
        y += nest_speed_y;
        z += nest_speed_z;
        nest0->sca.x = 1.0f + Vu0Sinf(x) * nest_size_x;
        nest0->sca.y = 1.0f + Vu0Cosf(y) * nest_size_y;
        nest0->sca.z = 1.0f + Vu0Sinf(z) * nest_size_z;
        nest1->sca.x = 1.0f + Vu0Sinf(x) * nest_size_x;
        nest1->sca.y = 1.0f + Vu0Cosf(y) * nest_size_y;
        nest1->sca.z = 1.0f + Vu0Sinf(z) * nest_size_z;
        if (!RSF_CK(pG->room_no, RSF_NEST_FALLEN)) {
            cEmHit* hit = pWork->hit[0];

            if (hit && hit->ckStatus() == 1) {
                Vec pos;
                Vec ang;
                int damage;

                switch (hit->dmg_info.kind) {
                case WEP_MACHINEGUN:
                case WEP_TOMPSON:
                case WEP_KLAUSER_MACHINEGUN:
                case WEP_ADA_MACHINEGUN:
                    EmDmBloodSet2(hit, 1, 0x10, 0, 0, 2);
                    break;
                default:
                    EmDmBloodSet2(hit, 1, 6, 0, 0, 2);
                    break;
                }
                if (EmGetDmPos(hit, &pos, &ang)) {
                    SndCall(6, 11, &pos, 0, 0, NULL);
                }
                damage = 100;
                if (hit->dmg_info.kind < WEP_NUM) {
                    damage = GetWepDmVal(hit, hit->dmg_info.kind, 0);
                    if (GetWepSizeGroup(hit->dmg_info.kind) == 0) {
                        damage = (u32)(damage * 0.64f);
                    }
                }
                hit->hp -= damage;
                if (hit->hp <= 0) {
                    hit->hp = 0;
                    SceExec(SCE_TASK_ANY, (void*)nestFall, NULL, 0, SCE_PRIORITY_2, NULL);
                    SceExit();
                }
            }
        }
        SceSleep(1);
    }
}

/* The room without the nest: it has fallen down, and its enemies with it. */
static void nestClear()
{
    SmdSetTrans(0x11, 0);
    SmdSetTrans(0x12, 0);
    SceAtSetEnable(0x87, true);
    SceAtSetEnable(0x88, true);
    SceAtSetEnable(0x89, true);
    SceAtSetEnable(0x8A, true);
    SceAtSetEnable(0x8B, true);
    SceAtSetEnable(0x8C, true);
    SceAtSetEnable(0x8D, true);
    SceAtSetEnable(0x8E, true);
    if (pWork->sat[0]) {
        pWork->sat[0]->offFlag(4);
    }
    if (pWork->eat[0]) {
        pWork->eat[0]->offFlag(4);
    }
    if (isEasy() != true) {
        pWork->em[0].setFlag(0x20000000);
        pWork->em[1].setFlag(0x20000000);
    }
    pWork->em[2].setFlag(0x20000000);
    pWork->em[4].setFlag(0x20000000);
    pWork->em[5].setFlag(0x20000000);
    pWork->em[7].setFlag(0x20000000);
    pWork->em[8].setFlag(0x20000000);
    pWork->em[3].setFlag(0x20000000);
    pWork->em[6].setFlag(0x20000000);
    pWork->em[3].setHp(0);
    pWork->em[6].setHp(0);
}

static void nestFall()
{
    if (RSF_CK(pG->room_no, RSF_NEST_FALLEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_NEST_FALLEN);
    SceEventStart(true);
    cEmHit* hit = pWork->hit[0];
    if (hit) {
        EffectEspDelete(0, 2, hit, NULL);
        EffectEspgenDelete(0, 2, hit);
        EffectEfmDelete(0, 2, hit);
    }
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    SmdSetTrans(0x11, 0);
    SmdSetTrans(0x12, 0);
    Sofdec.Initialize("movie/r213c00.sfd", 0);
    SceSleep(1);
    nestFallEnd();
}

static void nestFallEnd()
{
    nestClear();
    EffectEspDelete(0x2001, 3, NULL, NULL);
    EffectEspgenDelete(0x2001, 3, NULL);
    EffectEfmDelete(0x2001, 3, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SndRoomBgmMuteAll(false, 0);
    pWork->is_str = 0;
    SceExit();
}

/* Two more enemies come when others have died. */
static void enemyTask()
{
    if (isEasy() != true) {
        pWork->em[0].setPtr(0xC2, -1, false);
    }
    pWork->em[2].setPtr(0xC4, -1, false);
    pWork->em[4].setPtr(0xC6, -1, false);
    pWork->em[5].setPtr(0xC7, -1, false);
    pWork->em[7].setPtr(0xC9, -1, false);
    if (RSF_CK(pG->room_no, RSF_NEST_FALLEN)) {
        if (isEasy() != true) {
            pWork->em[0].setFlag(0x20000000);
            pWork->em[1].setFlag(0x20000000);
        }
        pWork->em[2].setFlag(0x20000000);
        pWork->em[4].setFlag(0x20000000);
        pWork->em[5].setFlag(0x20000000);
        pWork->em[7].setFlag(0x20000000);
        pWork->em[8].setFlag(0x20000000);
    }
    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_EM_C3_SET) && isEasy() != true && !pWork->em[0].isActive()) {
            pWork->em[1].setPtr(0xC3, -1, false);
            RSF_ON(pG->room_no, RSF_EM_C3_SET);
        }
        if (!RSF_CK(pG->room_no, RSF_EM_CA_SET) && (!pWork->em[2].isActive() || !pWork->em[4].isActive() ||
                                         !pWork->em[5].isActive() || !pWork->em[7].isActive())) {
            pWork->em[8].setPtr(0xCA, -1, false);
            RSF_ON(pG->room_no, RSF_EM_CA_SET);
        }
        SceSleep(1);
    }
}

static void bridgeInit()
{
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)leverPull, NULL, 1);
        leverSet(false);
    } else {
        leverSet(true);
    }
    chainInit(0, 0x40, 1, RSF_CHAIN_CUT_0);
    chainInit(1, 0x41, 2, RSF_CHAIN_CUT_1);
    countCut();
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        SceExec(SCE_TASK_ANY, (void*)bridgeTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
            bridgeSet(BRIDGE_UP);
        } else {
            bridgeSet(BRIDGE_HALF);
        }
    } else {
        bridgeSet(BRIDGE_DOWN);
    }
}

static void chainInit(int no, int obj_no, int hit_no, int flag)
{
    chainSet(CHAIN_CREATE, no, obj_no, hit_no, flag);
    if (!RSF_CK(pG->room_no, flag)) {
        if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
            chainSet(CHAIN_TARGET, no, obj_no, hit_no, flag);
        }
    } else if (!RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        chainSet(CHAIN_CUT, no, obj_no, hit_no, flag);
    } else {
        chainSet(CHAIN_REMOVE, no, obj_no, hit_no, flag);
    }
}

static void leverSet(int is_pulled)
{
    if (is_pulled == true) {
        cObj* lever = SmdGetObjPtr(0x1E);

        if (lever) {
            lever->setAng(PI / 2.0f, lever->ang.y, lever->ang.z);
        }
    }
}

static void bridgeSet(int state)
{
    if (state == BRIDGE_DOWN) {
        RSF_ON(pG->room_no, RSF_CHAIN_CUT_1);
        if (pWork->sat[1]) {
            pWork->sat[1]->offFlag(4);
        }
        if (pWork->sat[2]) {
            pWork->sat[2]->onFlag(4);
        }
    } else {
        if (pWork->sat[1]) {
            pWork->sat[1]->onFlag(4);
        }
        if (pWork->sat[2]) {
            pWork->sat[2]->offFlag(4);
        }
    }
    if (state == BRIDGE_UP) {
        pWork->ang = 20.0f * PI / 180.0f;
    }
    if (state == BRIDGE_HALF) {
        pWork->ang = pWork->cut_num * (0.1f * PI / 180.0f) + PI / 4.0f;
    }
    if (state == BRIDGE_DOWN) {
        pWork->ang = PI / 2.0f;
    }
    pWork->ang_to = pWork->ang;
    bridgeAng(pWork->ang);
}

static void chainSet(int kind, int no, int obj_no, int hit_no, int flag)
{
    Vec fix_pos[R213_CHAIN_NUM] = { { -19550.0f, 5730.0f, -53900.0f }, { -19550.0f, 5730.0f, -52100.0f } };

    switch (kind) {
    case CHAIN_CREATE: {
        CLOTH_INFO* cloth = &Cloth;

        cloth->num = NumClothTbl;
        cloth->parts_no = chain_parts_no;
        cloth->left = NULL;
        cloth->right = NULL;
        cloth->left2 = NULL;
        cloth->right2 = NULL;
        cloth->parent_no = chain_parent_no;
        cloth->child_no = chain_child_no;
        cloth->limit_ang = NULL;
        cloth->wind_phase = NULL;
        cloth->wind_rate = NULL;
        cloth->at = NULL;
        cloth->gravity_tbl = NULL;
        cloth->resist_tbl = NULL;
        cloth->at_num = 0;
        cloth->at_em = NULL;
        cloth->gravity = 50.0f;
        cloth->resist = 0.8f;
        cloth->repeat = 120;
        cloth->wind_ang = 0.0f;
        cloth->move_rate = 0.0f;
        cloth->spring = 0.1f;
        cloth->flag = 0;
        cloth->parts = NULL;

        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        cObjChain* chain = SetChain(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang);

        pWork->chain[no] = chain;
        if (chain) {
            chain->setNoSuspend(1);
            chain->setChain(cloth);
            PenClothFixSet((cEm*)chain, cloth, 0x10, &fix_pos[no]);
        }
        break;
    }
    case CHAIN_TARGET: {
        cObj* obj = SmdGetObjPtr(obj_no);

        if (obj) {
            pWork->hit[hit_no] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &obj->pos, NULL, 1);
            cEmHit* hit = pWork->hit[hit_no];
            if (hit) {
                YarareInit(hit, -300.0f, 0.0f, 0.0f, 500.0f, 0.0f, 0, 1);
                hit->hp = 1;
            }
        }
        break;
    }
    case CHAIN_CUT:
    case CHAIN_REMOVE: {
        RSF_ON(pG->room_no, flag);
        if (pWork->hit[hit_no]) {
            pWork->hit[hit_no]->hp = 0;
        }
        cObjChain* chain = pWork->chain[no];
        if (chain) {
            if (kind == CHAIN_REMOVE) {
                chain->be_flag &= ~BE_TRANS;
            } else {
                PenClothFixClear((cEm*)chain, &Cloth, 0x10);
            }
        }
        SmdSetTrans(obj_no, 0);
        break;
    }
    }
}

/* Waits until the chains are shot; the bridge comes down a little with each one. */
static void bridgeTask()
{
    if (RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        SceExit();
    }
    for (;;) {
        int old_num = pWork->cut_num;
        u8 is_cut[R213_CHAIN_NUM];

        for (int i = 0; i < R213_CHAIN_NUM; i++) {
            is_cut[i] = false;
        }
        if (RSF_CK(pG->room_no, RSF_CHAIN_CUT_0)) {
            is_cut[0] = true;
        }
        if (RSF_CK(pG->room_no, RSF_CHAIN_CUT_1)) {
            is_cut[1] = true;
        }
        chainDamage(0, 0x40, 1, RSF_CHAIN_CUT_0);
        chainDamage(1, 0x41, 2, RSF_CHAIN_CUT_1);
        countCut();
        int cut_num = pWork->cut_num - old_num;
        if (cut_num > 0) {
            int is_right = false;

            pWork->ang_next = cut_num * (0.1f * PI / 180.0f) + pWork->ang;
            if (RSF_CK(pG->room_no, RSF_CHAIN_CUT_0) && !is_cut[0]) {
                is_right = false;
            }
            if (RSF_CK(pG->room_no, RSF_CHAIN_CUT_1) && !is_cut[1]) {
                is_right = true;
            }
            SceExec(SCE_TASK_ANY, (void*)chainCut, (void*)is_right, 0, SCE_PRIORITY_2, NULL);
        }
        if (RSF_CK(pG->room_no, RSF_CHAIN_CUT_0) && RSF_CK(pG->room_no, RSF_CHAIN_CUT_1)) {
            SceExit();
        }
        SceSleep(1);
    }
}

/* Turns the bridge down to an angle, faster and faster, and lets it shake there. */
static void bridgeMove(float ang, u8 is_first)
{
    if (ang < pWork->ang_to) {
        return;
    }
    pWork->ang_to = ang;

    float speed = 0.5f;
    float speed_add = 0.05f;
    float shake = 2.0f;
    float shake_sub = 0.2f;

    while (pWork->ang < pWork->ang_to) {
        pWork->ang += speed * PI / 180.0f;
        speed += speed_add;
        if (pWork->ang >= pWork->ang_to) {
            pWork->ang = pWork->ang_to;
        }
        bridgeAng(pWork->ang);
        SceSleep(1);
    }
    if (is_first == true) {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 13, 1, 6, NULL, NULL);
    }
    for (int i = 0; i < 10; i++) {
        shake -= shake_sub;
        if (shake < 0.1f) {
            shake = 0.1f;
        }
        bridgeAng(pWork->ang + fRand1_1() * shake * PI / 180.0f);
        SceSleep(1);
    }
    bridgeAng(pWork->ang);
}

static void bridgeAng(float ang)
{
    if (ang > PI / 2.0f) {
        ang = PI / 2.0f;
    }
    if (ang < 0.0f) {
        ang = 0.0f;
    }
    ang = -ang;
    cObj* bridge = SmdGetObjPtr(0x3B);
    if (bridge) {
        bridge->setAng(bridge->ang.x, bridge->ang.y, ang);
        if (pWork->eat[2]) {
            pWork->eat[2]->setCoord(bridge_pos, bridge->ang);
        }
    }
    chainMove(0, 0x40, RSF_CHAIN_CUT_0, ang, false);
    chainMove(1, 0x41, RSF_CHAIN_CUT_1, ang, false);
}

/* Lets a chain go along with the bridge, and what hangs at its end with the chain. */
static void chainMove(int no, int obj_no, int flag, float ang, int is_force)
{
    Vec ofs[R213_CHAIN_NUM] = { { -180.0f, 5500.0f, -900.0f }, { -180.0f, 5500.0f, 900.0f } };
    cObj* bridge = SmdGetObjPtr(0x3B);

    if (bridge) {
        cObjChain* chain = pWork->chain[no];

        if (chain) {
            Vec pos;
            Mtx mtx;

            RotMatrix(mtx, bridge->ang);
            PSMTXMultVec(mtx, &ofs[no], &pos);
            PSVECAdd(&pos, &bridge->pos, &pos);
            chain->setPos(pos);

            float rate = 0.22f;
            chain->setAng(chain->ang.x, chain->ang.y, bridge->ang.z * rate - PI / 2.0f);
            if (RSF_CK(pG->room_no, RSF_BRIDGE_HALF)) {
                cObj* obj = SmdGetObjPtr(obj_no);

                if (obj) {
                    cParts* parts = chain->getPartsPtr(17);

                    if (parts->world.x > obj->pos.x || is_force) {
                        Vec pos;

                        pos.x = parts->world.x;
                        pos.y = obj->pos.y;
                        pos.z = obj->pos.z;
                        float ang_z = GetXYAngle(&obj->pos, &chain->pos);
                        obj->setPos(pos);
                        obj->setAng(obj->ang.x, obj->ang.y, ang_z);
                    }
                }
            }
        }
    }
}

static void chainDamage(int no, int obj_no, int hit_no, int flag)
{
    if (!RSF_CK(pG->room_no, flag)) {
        cEmHit* hit = pWork->hit[hit_no];

        if (hit && hit->ckStatus() == 1) {
            int damage;

            EmDmBloodSet2(hit, 1, 9, 0, 0, 4);
            damage = 100;
            if (hit->dmg_info.kind < WEP_NUM) {
                damage = GetWepDmVal(hit, hit->dmg_info.kind, 0);
            }
            hit->hp -= damage;
            if (hit->hp <= 0) {
                Vec pos;
                Vec ang;

                hit->hp = 0;
                if (EmGetDmPos(hit, &pos, &ang)) {
                    SndCall(6, 10, &hit->pos, 0, 0, NULL);
                    ang.x = 0.0f;
                    ang.y = 0.0f;
                    ang.z = 0.0f;
                    EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 1, 10, 1, 5, NULL, NULL);
                    chainSet(CHAIN_CUT, no, obj_no, hit_no, flag);
                }
            }
        }
    }
}

static void countCut()
{
    pWork->cut_num = 0;
    if (RSF_CK(pG->room_no, RSF_CHAIN_CUT_0)) {
        pWork->cut_num++;
    }
    if (RSF_CK(pG->room_no, RSF_CHAIN_CUT_1)) {
        pWork->cut_num++;
    }
}

static void leverPull()
{
    if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        SceExit();
    }
    SceEventStart(true);
    CamCtrl.CutCall(3);
    SceSleep(10);
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() != 1) {
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_LEVER_PULLED);
    SceAtSetEnable(4, false);
    SceSetEventCancel(true, (void*)leverPullEnd, NULL, -1, true);
    cObj* lever = SmdGetObjPtr(0x1E);
    if (lever) {
        SndCall(6, 0, &lever->pos, 0, 0, NULL);
        for (;;) {
            lever->setAng(lever->ang.x + 4.0f * PI / 180.0f, lever->ang.y, lever->ang.z);
            if (lever->ang.x >= PI / 2.0f) {
                break;
            }
            SceSleep(1);
        }
        lever->setAng(PI / 2.0f, lever->ang.y, lever->ang.z);
    }
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        CamCtrl.CutCall(4);
        SceSleep(10);
        cObj* obj = SmdGetObjPtr(0x3B);
        if (obj) {
            SndCall(6, 7, &obj->pos, 0, 0, NULL);
        }
        bridgeMove(PI / 4.0f, true);
        SceSleep(20);
        CamCtrl.CutCall(7);
        SceSleep(10);
        RSF_ON(pG->room_no, RSF_BRIDGE_HALF);
        obj = SmdGetObjPtr(0x40);
        EstSet(NULL, 0xFFFFFFFF, &obj->pos, &obj->ang, 1, 12, 1, 6, NULL, NULL);
        obj = SmdGetObjPtr(0x41);
        EstSet(NULL, 0xFFFFFFFF, &obj->pos, &obj->ang, 1, 12, 1, 6, NULL, NULL);
        SndCall(6, 8, &obj->pos, 0, 0, NULL);
        bridgeMove(pWork->ang + 0.1f * PI / 180.0f, false);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSleep(20);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    leverPullEnd();
}

static void leverPullEnd()
{
    leverSet(true);
    RSF_ON(pG->room_no, RSF_BRIDGE_HALF);
    if (!RSF_CK(pG->room_no, RSF_CHAIN_CUT_0)) {
        chainSet(CHAIN_TARGET, 0, 0x40, 1, RSF_CHAIN_CUT_0);
    }
    if (!RSF_CK(pG->room_no, RSF_CHAIN_CUT_1)) {
        chainSet(CHAIN_TARGET, 1, 0x41, 2, RSF_CHAIN_CUT_1);
    }
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        bridgeSet(BRIDGE_HALF);
    }
    EffectEspDelete(1, 6, NULL, NULL);
    EffectEspgenDelete(1, 6, NULL);
    EffectEfmDelete(1, 6, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Shows how the bridge comes down a little, when a chain is cut. */
static void chainCut(int is_right)
{
    SceEventStart(true);
    SceSetEventCancel(true, (void*)chainCutEnd, NULL, -1, true);
    if (!is_right) {
        CamCtrl.CutCall(7);
    } else {
        CamCtrl.CutCall(8);
    }
    bridgeMove(pWork->ang_next, false);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(10);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    chainCutEnd();
}

static void chainCutEnd()
{
    bridgeSet(BRIDGE_HALF);
    if (RSF_CK(pG->room_no, RSF_CHAIN_CUT_0) && RSF_CK(pG->room_no, RSF_CHAIN_CUT_1)) {
        SceExec(SCE_TASK_ANY, (void*)bridgeFall, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Both chains are cut. */
static void bridgeFall()
{
    if (RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_BRIDGE_DOWN);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)bridgeFallEnd, NULL, -1, true);
    CamCtrl.CutCall(6);
    cObj* bridge = SmdGetObjPtr(0x3B);
    if (bridge) {
        SndCall(6, 9, &bridge->pos, 0, 0, NULL);
    }
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 15, 1, 7, NULL, NULL);
    bridgeMove(PI / 2.0f, false);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(20);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    bridgeFallEnd();
}

static void bridgeFallEnd()
{
    bridgeSet(BRIDGE_DOWN);
    EffectEspDelete(1, 7, NULL, NULL);
    EffectEspgenDelete(1, 7, NULL);
    EffectEfmDelete(1, 7, NULL);
    chainSet(CHAIN_REMOVE, 0, 0x40, 1, RSF_CHAIN_CUT_0);
    chainSet(CHAIN_REMOVE, 1, 0x41, 2, RSF_CHAIN_CUT_1);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The music plays as long as an enemy sees the player. */
static void strTask()
{
    for (;;) {
        if (SceCkFindPL(NULL) == true) {
            if (!pWork->is_str) {
                SndRoomStrStart(1, 0, true);
                pWork->is_str = true;
            }
        } else if (pWork->is_str == true) {
            SndRoomStrStop(3);
            pWork->is_str = false;
        }
        SceSleep(1);
    }
}

static void eventTask()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SceAtSetEnable(2, false);
    SCF_ON(SCENARIO_FLAG_39);
    SubCharCtrl(SCC_MODE_DESTROY, 0);
    STA_OFF(STATUS_FLAG_65);
    EvtMgr.EvtReadExec("event/evd/r213s00.evd", 0, 0);
    EvtMgr.EvtPosSet(63.1873f, -0.00109f, -47515.3f, -1.76429f);
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

void Evt_R213S00_Func(Event* evt, u32 arg1)
{
}
