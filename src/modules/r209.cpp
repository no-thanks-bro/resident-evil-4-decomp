/* Room 209: the leader in the upper room, and the big hall with its four doors, the bridges and the lift */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em10.h"
#include "em_box.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "obj.h"
#include "obj00.h"
#include "obj15.h"
#include "obj_wep.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st2.h"
#include "vu0math.h"

#define PANEL_NUM 4
#define AREA_NUM 8
#define ROUTE_MAX 5

/* What the game remembers of this room. */
enum R209_SAVE_FLAG {
    RSF_LEADER_LEFT = 1,             /* he is behind the wall that closes */
    RSF_KEY_DOOR_OPEN = 2,
    RSF_LEADER_DEAD = 3,
    RSF_HALL_DONE = 4,
    RSF_BRIDGE_UP = 5,
    RSF_PANEL_DONE = 6,
    RSF_GATLING_UP = 7,
    RSF_BRIDGE2_OUT = 8,
    RSF_BOX_OPEN = 10
};

/* What holds until the player leaves. */
enum R209_ROOM_FLAG {
    RMF_PL_WAS_OUT = 1,
    RMF_LEADER_WAS_OUT = 2,
    RMF_LIFT_USED = 5,
    RMF_DOORS_DONE = 10,             /* the play around the two doors is over */
    RMF_CANCEL = 11                  /* the player has skipped the scene */
};

/* The place that opens or closes in the hall: two gates and a lift go up and down, four doors turn. */
class cR209Door {
public:
    enum { SMD_GATE_A = 2, SMD_GATE_B = 3, SMD_LIFT = 0xA1, SMD_TURN_A = 0xB3, SMD_TURN_B, SMD_TURN_C, SMD_TURN_D };
    enum { STATUS_CLOSED, STATUS_OPENED, STATUS_MOVE = 4 };

    u8 r_no0;                        /* 0x00 */
    u8 r_no1;                        /* 0x01 */
    cObj* obj;                       /* 0x04 */
    Vec pos;                         /* 0x10: where it is when it is closed */
    float ang_y;                     /* 0x20 */
    float height;                    /* 0x24: how far it goes up */
    float speed;                     /* 0x28: when it falls */
    u32 se;                          /* 0x2C */
    int active;                      /* 0x30 */
    u32 smd_no;                      /* 0x34 */
    int status;                      /* 0x38 */
    int timer;                       /* 0x3C */
    u32 door_flag;                   /* 0x40: its number in the flags of the doors on the map */
    cSat* sat;                       /* 0x44 */
    cSat* eat;                       /* 0x48 */
    /* size 0x50 */

    void init(u32 no);
    void move();
    void wait();
    void open();
    void close();
    void setOpen();
    void setClose();
    void setOpened();
    void setClosed();
    int getStatus();
    void satOn() { sat->flag |= 4; }
};

/* An enemy and the way he goes. */
struct R209_EM {
    cEmWrap em;                      /* 0x00 */
    int pos_no;                      /* 0x0C: the place where the leader goes, -1 = he is there */
    int on;                          /* 0x10: he came through his door */
    int is_set;                      /* 0x14 */
    int is_new;                      /* 0x18: a new way was given */
    Vec* route[ROUTE_MAX];           /* 0x1C */
    int route_no;                    /* 0x30: the next point of it */
    /* size 0x34 */
};

/* One line of the tables of enemies */
struct R209_EM_SET {
    int em;                          /* index in the work memory */
    int list;                        /* line in the list of the stage */
    int door;                        /* the door he comes through */
};

struct R209_WORK {
    R209_EM leader;                  /* 0x00 */
    cObj* leader_obj;                /* 0x34 */
    R209_EM em[23];                  /* 0x38 */
    cEmDoor* key_door;               /* 0x4E4 */
    u32 field_0x4e8;                 /* 0x4E8 */
    cEmDoor* hall_door;              /* 0x4EC */
    cEmDoor* door[2];                /* 0x4F0 */
    u32 pl_out_time;                 /* 0x4F8 */
    int leader_in;                   /* 0x4FC: the leader is in the upper room */
    int pl_in;                       /* 0x500: the player is */
    int side;                        /* 0x504: 1, 2 = the player left by the first or the second door */
    cObjGatling* gatling;            /* 0x508 */
    cObj* panel_base;                /* 0x50C */
    cObj* panel[PANEL_NUM];          /* 0x510 */
    u32 area_old[8];                 /* 0x520: who is in which area, one bit each */
    u32 area[8];                     /* 0x540 */
    u32 area_on[8];                  /* 0x560: just came in */
    u32 area_off[8];                 /* 0x580: just left */
    u32 field_0x5a0;                 /* 0x5A0 */
    u8 panel_rev[PANEL_NUM];         /* 0x5A4: 1 = its other side is seen */
    Vec panel_pos[PANEL_NUM];        /* 0x5B0: from the base */
    u32 em_num;                      /* 0x5F0 */
    int em_no[8];                    /* 0x5F4 */
    u8 field_0x614[0x8];             /* 0x614 */
    cSat* bridge_sat;                /* 0x61C */
    cSat* bridge2_sat;               /* 0x620 */
    cSat* gap_sat;                   /* 0x624 */
    cSat* bridge_eat;                /* 0x628 */
    cSat* bridge2_eat;               /* 0x62C */
    u32 field_0x630;                 /* 0x630 */
    u32 str_id;                      /* 0x634 */
    u32 se_id;                       /* 0x638 */
    cEmWrap lift_em[2];              /* 0x63C */
    cR209Door turn_door[4];          /* 0x660 */
    cR209Door gate[2];               /* 0x7A0 */
    cR209Door lift;                  /* 0x840 */
    SCE_TASK* task[4];               /* 0x890 */
    cEmHit* hit;                     /* 0x8A0 */
    /* size 0x8B0 */
};

static R209_WORK* pWork;

static Vec leader_pos[] = {
    { -37320.0f, 1950.0f, 24415.0f },
    { -19660.0f, 6000.0f, 27190.0f },
    { -30740.0f, 1000.0f, 16330.0f },
    { -31650.0f, 2000.0f, 21450.0f },
    { -24040.0f, 6000.0f, 22300.0f },
    { -42270.0f, 4000.0f, 10027.0f },
    { -41522.0f, 4000.0f, 7581.0f },
    { -18070.0f, 6000.0f, 8900.0f },
};
static int hall_em[] = { 7, 8, 9, 10, 11, 12, 13, 14 };
static Vec door_pos[] = {
    { -58048.0f, 7216.0f, 14032.0f },
    { -58390.0f, 7216.0f, 628.0f },
    { -74392.0f, 7216.0f, 266.0f },
    { -74265.0f, 7216.0f, 14347.0f },
};
static Vec zero_vec = { 0.0f, 0.0f, 0.0f };
static Vec goal_pos[] = {
    { -74403.0f, 7216.0f, 13395.0f },
    { -74170.0f, 7216.0f, 14660.0f },
    { -75500.0f, 7216.0f, 7950.0f },
    { -74507.0f, 7216.0f, 0.0f },
    { -73985.0f, 7216.0f, 1270.0f },
    { -66500.0f, 7216.0f, 0.0f },
    { -58477.0f, 7216.0f, 1045.0f },
    { -58380.0f, 7216.0f, 115.0f },
    { -60500.0f, 7216.0f, 7600.0f },
    { -57865.0f, 7216.0f, 14221.0f },
    { -58422.0f, 7216.0f, 13990.0f },
    { -66500.0f, 7216.0f, 15500.0f },
};
static Vec via_pos[] = {
    { -75480.0f, 7216.0f, 7465.0f },
    { -66790.0f, 7216.0f, 15670.0f },
    { -57280.0f, 7216.0f, 7780.0f },
    { -66350.0f, 7216.0f, -343.0f },
};

static int ckUpperRoom(cModel* model);
static bool ckAim(cEmWrap* em);
static void leaderTask();
static void leaderEventTask();
static void leaderEventEnd();
static void leaderGoto(int no, u32 mode);
static void leaderWayTask();
static void leaderBackTask();
static void door0Task(int at);
static void door1Task(int at);
static void liftWallTask();
static void liftWallEnd();
static void keyDoorTask();
static void keyTask();
static void gatlingTask();
static void gatlingEnd();
static void leaderDeadTask();
static void leaderDeadEnd();
static void hallTask();
static void hallEmTask();
static void hallDoorTask();
static void hallDoorEnd();
static void gateTask();
static void gateEnd();
static void bridgeTask();
static void bridgeEnd();
static void hitDeleteTask();
static void boxTask();
static void bridge2Task();
static void bridge2End();
static void liftTask(u32 no);
static void liftEnd();
static void liftCloseTask();
static void moveHallEm();
static void setRouteA(int no, int is_first, int goal);
static void setRouteB(int no, int is_first, int goal);
static void setRouteC(int no, int is_first, int goal);
static void setRouteD(int no, int is_first, int goal);
static void routeTask();
static void evtFunc(Event* evt, u32);
static void panelTask();
static void turnPanel(cObj** panel);
static void panelOpen();
static void panelEnd();
static void lookPanel(int no);
static void stopStr(int at);
static void doorEmTask(int no);
static void openBox(int no);
static void setOpenedBox(int no);
static void bgmTask();

void R209Init()
{
    pWork = (R209_WORK*)mem_calloc(sizeof(R209_WORK), NULL, 0, true, 13, 16);
    getRoomEtcDoor(4, &pWork->hall_door, 1);
    pWork->turn_door[0].init(cR209Door::SMD_TURN_A);
    pWork->turn_door[1].init(cR209Door::SMD_TURN_B);
    pWork->turn_door[2].init(cR209Door::SMD_TURN_C);
    pWork->turn_door[3].init(cR209Door::SMD_TURN_D);
    pWork->gate[0].init(cR209Door::SMD_GATE_A);
    pWork->gate[1].init(cR209Door::SMD_GATE_B);
    pWork->lift.init(cR209Door::SMD_LIFT);
    pWork->gate[0].setOpened();
    pWork->gate[1].setOpened();
    if (!RSF_CK(pG->room_no, RSF_KEY_DOOR_OPEN) && getRoomEtcDoor(9, &pWork->key_door, 1) == 1) {
        pWork->key_door->setCloseLock();
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)keyDoorTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_HALL_DONE)) {
        EmReadSearch(0x1A, NULL, 0);
        EvtMgr.SetFunc("evt_r209s00_func", (u32)evtFunc);
        getRoomEtcDoor(4, &pWork->hall_door, 1);
        SceExec(SCE_TASK_ANY, (void*)hallTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_LEADER_DEAD)) {
        Vec pos = { 0.0f, -2.0f, 180.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };

        RSF_OFF(pG->room_no, RSF_LEADER_LEFT);
        Flg_off(pG->door_flag, 0x4E);
        pWork->leader.em.setEm(0x7D, 3, true, false, false);
        pWork->leader_obj = SetObj00(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), &pos, &ang);
        OyaSetObj00(pWork->leader_obj, pWork->leader.em.getPtr(), 2);
        EstSet(pWork->leader_obj, -1, NULL, NULL, 0, 0x2D, 1, 2, NULL, NULL);
        pWork->em[4].em.setEm(0x7E, 3, true, false, false);
        pWork->em[5].em.setEm(0x7F, 3, true, false, false);
        pWork->em[6].em.setEm(0x8B, 3, true, false, false);
        pWork->em[7].em.setEm(0x8D, 3, true, false, false);
        pWork->em[1].em.setEm(0x7B, 3, true, false, false);
        pWork->em[2].em.setEm(0x7C, 3, true, false, false);
        getRoomEtcDoor(2, &pWork->door[0], 1);
        getRoomEtcDoor(3, &pWork->door[1], 1);
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)leaderEventTask, NULL, 1);
        SceAtDataSet_exec(0x16, SCE_LEVEL_ANY, 0, (void*)liftWallTask, NULL, 1);
        SceAtDataSet_exec(13, SCE_LEVEL_ANY, 0, (void*)stopStr, (void*)13, 1);
        pWork->str_id = SndStrReq(0, 0x14, 0x80000003, 0, 0, 0.0f);
        SceAtSetEnable(0x8F, false);
    }
    if (RSF_CK(pG->room_no, RSF_LEADER_DEAD)) {
        SmdGetObjPtr(0xAC)->be_flag &= ~BE_TRANS;
        SceAtSetEnable(12, false);
    }
    pWork->panel_base = SmdGetObjPtr(0x84);
    pWork->panel[0] = SmdGetObjPtr(0x81);
    pWork->panel[1] = SmdGetObjPtr(0x82);
    pWork->panel[2] = SmdGetObjPtr(0x83);
    pWork->panel[3] = SmdGetObjPtr(0xB2);
    for (u32 i = 0; i < PANEL_NUM; i++) {
        PSVECSubtract(&pWork->panel[i]->pos, &pWork->panel_base->pos, &pWork->panel_pos[i]);
    }
    if (RSF_CK(pG->room_no, RSF_PANEL_DONE)) {
        const float ang[PANEL_NUM] = { 0.0f, PI, PI, 0.0f };

        pWork->panel_base->pos.z = 14530.0f;
        pWork->panel_base->matUpdate();
        for (u32 i = 0; i < PANEL_NUM; i++) {
            PSVECAdd(&pWork->panel_base->pos, &pWork->panel_pos[i], &pWork->panel[i]->pos);
            pWork->panel[i]->ang.y = ang[i];
            pWork->panel[i]->matUpdate();
        }
        SceAtSetEnable(0x21, false);
    } else {
        SceAtDataSet_exec(0x1E, SCE_LEVEL_ANY, 0, (void*)panelTask, NULL, 1);
        if (isJapanese() == true) {
            SceAtDataSet_exec(0x2E, SCE_LEVEL_ANY, 0, (void*)lookPanel, (void*)0, 1);
            SceAtDataSet_exec(0x2F, SCE_LEVEL_ANY, 0, (void*)lookPanel, (void*)1, 1);
            SceAtDataSet_exec(0x30, SCE_LEVEL_ANY, 0, (void*)lookPanel, (void*)2, 1);
            SceAtDataSet_exec(0x31, SCE_LEVEL_ANY, 0, (void*)lookPanel, (void*)3, 1);
        }
    }
    SmdGetObjPtr(2)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(3)->be_flag &= ~BE_TRANS;
    pWork->gap_sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero_vec, &zero_vec, 2);
    if (!RSF_CK(pG->room_no, RSF_BRIDGE2_OUT)) {
        SmdGetObjPtr(0xAD)->pos.z = 0.0f;
        SmdGetObjPtr(0xAD)->matUpdate();
    } else {
        SatMgr.destroy(pWork->gap_sat);
        pWork->bridge2_sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero_vec, &zero_vec, 4);
        pWork->bridge2_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero_vec, &zero_vec, 3);
    }
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_UP)) {
        SmdGetObjPtr(1)->pos.y = 4000.0f;
        SmdGetObjPtr(1)->matUpdate();
        SmdGetObjPtr(0xB7)->pos.y = 1491.0f;
        SmdGetObjPtr(0xB7)->matUpdate();
    } else {
        pWork->bridge_sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero_vec, &zero_vec, 3);
        pWork->bridge_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero_vec, &zero_vec, 2);
    }
    SceAtSetEnable(0x82, true);
    cModel* model = SceAtItemModelPtr(0x82);
    if (model) {
        Vec sca = { 0.65f, 0.65f, 0.65f };

        model->setSca(sca);
    }
    SceSetItemEvent(0x17, 0x82, RSF_BOX_OPEN, 0x17, (void*)openBox, (void*)setOpenedBox, (void*)0xB7, false);
}

void R209Main()
{
    u32 area[8] = { 0 };
    const int area_at[] = { 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D };
    u32 i;

    pWork->em_num = 0;
    if (RSF_CK(pG->room_no, RSF_LEADER_DEAD)) {
        for (i = 0; i < 8; i++) {
            R209_EM* em = &pWork->em[hall_em[i]];

            if (em->is_set == 1 && em->em.isActive() == 1 && em->em.ckParasite() == 0) {
                pWork->em_no[pWork->em_num] = hall_em[i];
                pWork->em_num++;
            }
        }
        u32 num = AREA_NUM;
        for (i = 0; i < num; i++) {
            if (SceAtCheckHitModel(area_at[i], pPL)) {
                Flg_on(area, i);
                Flg_on(area, i / 2 + 0x80);
            }
        }
        for (i = 0; i < pWork->em_num; i++) {
            int no = pWork->em_no[i];

            for (u32 j = 0; j < num; j++) {
                if (SceAtCheckHitModel(area_at[j], pWork->em[no].em.getPtr())) {
                    Flg_on(area, i * 8 + j + 8);
                }
            }
        }
        if (Flg_ck(pG->loop_flag, 10)) {
            Flg_on(area, 0x40);
        }
    }
    for (i = 0; i < 8; i++) {
        pWork->area_old[i] = pWork->area[i];
        pWork->area[i] = area[i];
        pWork->area_on[i] = (pWork->area_old[i] ^ area[i]) & area[i];
        pWork->area_off[i] = (pWork->area_old[i] ^ area[i]) & pWork->area_old[i];
    }
    if (!RSF_CK(pG->room_no, RSF_LEADER_DEAD)) {
        if (!pWork->leader.em.isActive()) {
            RSF_ON(pG->room_no, RSF_LEADER_DEAD);
            pWork->leader_obj->be_flag &= ~BE_TRANS;
            EffectEspDelete(1, 2, NULL, NULL);
            EffectEspgenDelete(1, 2, NULL);
            EffectEfmDelete(1, 2, NULL);
        } else {
            if (RSF_CK(pG->room_no, RSF_LEADER_LEFT) && !RSF_CK(pG->room_no, RSF_GATLING_UP) && RMF_CK(RMF_DOORS_DONE)) {
                RSF_ON(pG->room_no, RSF_GATLING_UP);
                SceExec(SCE_TASK_ANY, (void*)gatlingTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            if (pWork->leader.em.ckGoto() != 1) {
                pWork->leader.pos_no = -1;
            }
            pWork->leader_in = ckUpperRoom(pWork->leader.em.getPtr());
            pWork->pl_in = ckUpperRoom(pPL);
            if (pWork->leader_in == 0) {
                RMF_ON(RMF_LEADER_WAS_OUT);
            }
            if (pWork->pl_in == 0) {
                RMF_ON(RMF_PL_WAS_OUT);
                pWork->pl_out_time++;
            } else {
                pWork->pl_out_time = 0;
            }
            if (RMF_CK(RMF_LEADER_WAS_OUT) && pWork->leader_in == 1 && pWork->pl_in == 1) {
                int leader_side = SceAtCheckHitModel(4, pWork->leader.em.getPtr()) ? 1 : 2;
                int pl_side = SceAtCheckHitModel(4, pPL) ? 1 : 2;

                if (leader_side == pl_side) {
                    SceAtSetEnable(0x19, false);
                    SceAtSetEnable(0x1A, false);
                    SceAtSetEnable(0x1C, false);
                    SceAtSetEnable(0x1D, false);
                    pWork->leader.em.getPtr()->character = 0;
                }
            }
        }
    }
    moveHallEm();
    if (SceCountEmAlive(0x10, 0x20) == 0 && pWork->str_id != 0xFFFFFFFF) {
        SndStrReq(pWork->str_id, 4, 600, 0);
        pWork->str_id = 0xFFFFFFFF;
    }
    for (i = 0; i < 7; i++) {
        pWork->turn_door[i].move();
    }
}

static int ckUpperRoom(cModel* model)
{
    if (SceAtCheckHitModel(5, model)) {
        return false;
    }
    if (SceAtCheckHitModel(6, model)) {
        return false;
    }
    return SceAtCheckHitModel(7, model) == 0;
}

/* Does the player aim at him? */
static bool ckAim(cEmWrap* em)
{
    if (em->isActive()) {
        cEm* ptr = em->getPtr();

        if (pPL->wep->obj->target_em == ptr) {
            return true;
        }
    }
    return false;
}

static void leaderTask()
{
    cEmWrap* em = &pWork->leader.em;
    cEm* ptr = em->getPtr();
    bool loop = true;

    while (loop) {
        em->setFindPL();
        if (RSF_CK(pG->room_no, RSF_LEADER_LEFT)) {
            loop = false;
        }
        if (em->isActive()) {
            bool aim = ckAim(em);

            ptr->dmg_info.time = 2;
            if (aim == true) {
                leaderGoto(6, 1);
            }
        } else {
            loop = false;
        }
        SceSleep(1);
    }
    SceExit();
}

static void leaderEventTask()
{
    bool open = false;
    cEmDoor* door;

    getRoomEtcDoor(1, &door, 1);
    pWork->leader.em.setFindPL();
    while (!open) {
        if (door->em_flag & 0x10000000) {
            open = true;
        }
        SceSleep(1);
    }
    SceEventStart(true);
    pWork->leader.em.setNoSuspend(true);
    pWork->leader_obj->setNoSuspend(true);
    pWork->em[4].em.setNoSuspend(true);
    pWork->em[5].em.setNoSuspend(true);
    pWork->em[6].em.setNoSuspend(true);
    pWork->em[7].em.setNoSuspend(true);
    CamCtrl.CutCall(3);
    pWork->leader.em.setGoto(&pPL->pos, 8);
    SceSetEventCancel(true, (void*)leaderEventEnd, NULL, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(2);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    leaderEventEnd();
}

static void leaderEventEnd()
{
    CamCtrl.Comeback(0);
    pWork->leader.em.setNoSuspend(false);
    pWork->leader_obj->setNoSuspend(false);
    pWork->em[4].em.setNoSuspend(false);
    pWork->em[5].em.setNoSuspend(false);
    pWork->em[6].em.setNoSuspend(false);
    pWork->em[7].em.setNoSuspend(false);
    pWork->em[6].em.setFlag(1);
    pWork->em[7].em.setFlag(1);
    SceEventEnd(0);
    while (pWork->leader.em.ckGoto() == 8) {
        pWork->leader.em.getPtr()->dmg_info.time = 2;
        SceSleep(1);
    }
    leaderGoto(5, 1);
    SceExec(SCE_TASK_ANY, (void*)leaderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void leaderGoto(int no, u32 mode)
{
    pWork->leader.pos_no = no;
    pWork->leader.em.setGoto(&leader_pos[no], mode);
}

static void leaderWayTask()
{
    leaderGoto(1, 1);
    while (pWork->leader.em.ckGoto() == 1) {
        SceSleep(1);
    }
    leaderGoto(0, 1);
    while (pWork->leader.em.ckGoto() == 1) {
        SceSleep(1);
    }
    leaderGoto(2, 1);
    SceExit();
}

static void leaderBackTask()
{
    leaderGoto(4, 1);
    SceExit();
}

/* The first door of the upper room; 0x1A = its inner side */
static void door0Task(int at)
{
    if (!pWork->leader.em.isActive()) {
        SceExit();
    }
    if (pWork->leader.em.getPtr()->hp <= 0) {
        SceExit();
    }
    if (pWork->door[0]->em_flag & 0x20000000) {
        SceExit();
    }
    if (pWork->door[0]->em_flag & 0x10000000) {
        SceExit();
    }
    SceAtSetEnable(0x19, false);
    SceAtSetEnable(0x1A, false);
    if (at == 0x1A) {
        if (pWork->leader.em.isActive()) {
            if (pWork->leader_in == 0) {
                if (!SceAtCheckHitModel(5, pWork->leader.em.getPtr())) {
                    setPosAng(&pWork->leader.em, leader_pos[0], 2.32f);
                }
                while (!(pWork->door[0]->em_flag & 0x10000000)) {
                    SceSleep(1);
                }
                leaderGoto(4, 1);
                pWork->em[0].em.setEm(0x79, 3, false, false, false);
            } else {
                pWork->leader.em.setPos(leader_pos[1]);
                SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)leaderBackTask, NULL, 1);
                pWork->em[0].em.setEm(0x79, 3, false, false, false);
            }
        }
        while (pWork->door[0]->em_flag & 0x10000000) {
            SceSleep(1);
        }
        if (pWork->pl_in == 0) {
            pWork->side = 1;
        } else {
            leaderGoto(1, 1);
        }
    } else {
        if (pWork->side == 2) {
            if (pWork->leader_in == 1) {
                RMF_ON(RMF_DOORS_DONE);
                SceAtSetEnable(0x19, false);
                SceAtSetEnable(0x1A, false);
                SceAtSetEnable(0x1C, false);
                SceAtSetEnable(0x1D, false);
                SceExit();
            } else {
                SceAtSetEnable(0x19, false);
                SceAtSetEnable(0x1A, false);
                SceAtSetEnable(0x1C, false);
                SceAtSetEnable(0x1D, false);
                pWork->leader.em.setGoto(&pWork->leader.em.getPtr()->pos, 1);
                pWork->leader.em.getPtr()->character = 0;
                SceExit();
            }
        } else if (pWork->leader_in == 1) {
            if (pWork->pl_out_time >= 150) {
                RMF_ON(RMF_DOORS_DONE);
                SceAtSetEnable(0x19, false);
                SceAtSetEnable(0x1A, false);
                SceAtSetEnable(0x1C, false);
                SceAtSetEnable(0x1D, false);
                SceExit();
            } else {
                leaderGoto(1, 1);
            }
        } else {
            leaderGoto(1, 1);
        }
        while (pWork->door[0]->em_flag & 0x10000000) {
            SceSleep(1);
        }
        if (pWork->pl_in == 0) {
            pWork->side = 1;
        } else {
            leaderGoto(1, 1);
        }
    }
    SceAtSetEnable(0x19, true);
    SceAtSetEnable(0x1A, true);
    SceExit();
}

/* The second door of the upper room; 0x1D = its inner side */
static void door1Task(int at)
{
    if (!pWork->leader.em.isActive()) {
        SceExit();
    }
    if (pWork->leader.em.getPtr()->hp <= 0) {
        SceExit();
    }
    if (pWork->door[1]->em_flag & 0x20000000) {
        SceExit();
    }
    if (pWork->door[1]->em_flag & 0x10000000) {
        SceExit();
    }
    SceAtSetEnable(0x1C, false);
    SceAtSetEnable(0x1D, false);
    if (at == 0x1D) {
        pWork->em[0].em.setEm(0x79, 3, false, false, false);
        if (pWork->leader_in == 0) {
            if (!SceAtCheckHitModel(7, pWork->leader.em.getPtr())) {
                setPosAng(&pWork->leader.em, leader_pos[1], 2.32f);
            }
            while (!(pWork->door[1]->em_flag & 0x10000000)) {
                SceSleep(1);
            }
            if (pWork->task[0]) {
                SceKill(pWork->task[0]);
            }
            leaderGoto(2, 1);
        } else {
            int leader_side = SceAtCheckHitModel(4, pWork->leader.em.getPtr()) ? 1 : 2;

            while (!(pWork->door[1]->em_flag & 0x10000000)) {
                SceSleep(1);
            }
            if (leader_side == 1) {
                leaderGoto(2, 1);
            } else if (pWork->task[0] == NULL) {
                pWork->task[0] = SceExec(SCE_TASK_ANY, (void*)leaderWayTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        while (pWork->door[1]->em_flag & 0x10000000) {
            SceSleep(1);
        }
        if (pWork->pl_in == 0) {
            pWork->side = 2;
        } else {
            if (pWork->task[0]) {
                SceKill(pWork->task[0]);
            }
            leaderGoto(0, 1);
        }
    } else {
        if (pWork->side == 1) {
            if (pWork->leader_in == 1) {
                RMF_ON(RMF_DOORS_DONE);
                SceAtSetEnable(0x19, false);
                SceAtSetEnable(0x1A, false);
                SceAtSetEnable(0x1C, false);
                SceAtSetEnable(0x1D, false);
                SceExit();
            } else {
                SceAtSetEnable(0x19, false);
                SceAtSetEnable(0x1A, false);
                SceAtSetEnable(0x1C, false);
                SceAtSetEnable(0x1D, false);
                pWork->leader.em.setGoto(&pWork->leader.em.getPtr()->pos, 1);
                pWork->leader.em.getPtr()->character = 0;
                SceExit();
            }
        } else if (pWork->leader_in == 1) {
            if (pWork->pl_out_time >= 150) {
                RMF_ON(RMF_DOORS_DONE);
                SceAtSetEnable(0x19, false);
                SceAtSetEnable(0x1A, false);
                SceAtSetEnable(0x1C, false);
                SceAtSetEnable(0x1D, false);
                SceExit();
            } else {
                if (pWork->task[0]) {
                    SceKill(pWork->task[0]);
                }
                leaderGoto(0, 1);
            }
        } else {
            if (pWork->task[0]) {
                SceKill(pWork->task[0]);
            }
            leaderGoto(0, 1);
        }
        while (pWork->door[1]->em_flag & 0x10000000) {
            SceSleep(1);
        }
        if (pWork->pl_in == 0) {
            pWork->side = 2;
        } else {
            if (pWork->task[0]) {
                SceKill(pWork->task[0]);
            }
            leaderGoto(0, 1);
        }
    }
    SceAtSetEnable(0x1C, true);
    SceAtSetEnable(0x1D, true);
    SceExit();
}

/* The wall closes behind the leader. */
static void liftWallTask()
{
    cObj* obj = SmdGetObjPtr(0xAC);
    cEmWrap* em = &pWork->leader.em;

    if (!em->isActive()) {
        SceExit();
    }
    while (PlGetStatus() != 1) {
        SceSleep(1);
    }
    setPosAng(em, -41412.0f, 4000.0f, 10379.0f, 2.27f);
    SceEventStart(true);
    SceAtSetEnable(12, false);
    em->setNoSuspend(true);
    pWork->leader_obj->setNoSuspend(true);
    leaderGoto(7, 1);
    CamCtrl.CutCall(12);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)liftWallEnd, NULL, RMF_CANCEL, true);
    pWork->se_id = RoomSeCall(3, &obj->pos, 0, 0, NULL);
    while (obj->pos.y < 2900.0f) {
        obj->pos.y += 33.0f;
        obj->matUpdate();
        SceSleep(1);
        em->getPtr()->atari_info.offOba();
    }
    RoomSeCall(4, &obj->pos, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SmdGetObjPtr(0xAC)->be_flag &= ~BE_TRANS;
    CamCtrl.CutCall(13);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    liftWallEnd();
}

static void liftWallEnd()
{
    cEmWrap* em = &pWork->leader.em;

    if (RMF_CK(RMF_CANCEL)) {
        setPosAng(em, -20980.0f, 6000.0f, 7828.0f, 1.11f);
        SmdGetObjPtr(0xAC)->be_flag &= ~BE_TRANS;
        SndStop(pWork->se_id, 0);
    }
    cEm* ptr = GetEmPtrFromList(0x80);
    if (ptr) {
        EmMgr.destroy(ptr);
    }
    CamCtrl.Comeback(0);
    RSF_ON(pG->room_no, RSF_LEADER_LEFT);
    em->getPtr()->atari_info.onOba();
    em->setNoSuspend(false);
    pWork->leader_obj->setNoSuspend(false);
    SceAtDataSet_exec(0x1A, SCE_LEVEL_ANY, 0, (void*)door0Task, (void*)0x1A, 1);
    SceAtDataSet_exec(0x19, SCE_LEVEL_ANY, 0, (void*)door0Task, (void*)0x19, 1);
    SceAtDataSet_exec(0x1D, SCE_LEVEL_ANY, 0, (void*)door1Task, (void*)0x1D, 1);
    SceAtDataSet_exec(0x1C, SCE_LEVEL_ANY, 0, (void*)door1Task, (void*)0x1C, 1);
    Flg_on(pG->door_flag, 0x4E);
    SceEventEnd(0);
    while (em->ckGoto() == 1) {
        SceSleep(1);
    }
    while (!SceAtHitCheck(11) && !ckAim(&pWork->leader.em)) {
        SceSleep(1);
    }
    leaderGoto(1, 1);
    SceExit();
}

static void keyDoorTask()
{
    SceUpCut(0, -1, 1, UP_CUT_ATTR_CAMERA_STAYS);
    if (ItemMgr.num(ITEM_GALLERY_KEY)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    } else {
        CamCtrl.Comeback(0);
    }
    SceExit();
}

static void keyTask()
{
    while (!ItemMgr.check(ITEM_GALLERY_KEY)) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_KEY_DOOR_OPEN);
    Flg_on(pG->door_flag, 0x35);
    SceAtSetEnable(2, false);
    pWork->key_door->setNormal();
    SceUpCut(1, -1, 2, UP_CUT_ATTR_NONE);
    SceExit();
}

/* The leader gets a gun that comes up out of the floor. */
static void gatlingTask()
{
    Vec pos;
    Vec ang;

    if (!pWork->leader.em.isActive()) {
        SceExit();
    }
    if (pWork->leader.em.getPtr()->hp <= 0) {
        SceExit();
    }
    SceEventStart(true);
    pWork->door[0]->setNoSuspend(false);
    pWork->door[1]->setNoSuspend(false);
    STA_ON(STATUS_FLAG_46);
    SndStrReq(pWork->str_id, 4, 400, 0);
    pWork->str_id = SndStrReq(0, 0x1B, 0x80000003, 0, 0, 0.0f);
    pos.x = -27050.0f;
    pos.y = 1000.0f;
    pos.z = 13348.0f;
    ang.x = 0.0f;
    ang.y = PI / 4;
    ang.z = 0.0f;
    pWork->gatling = SetObjGatling(DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), &pos, &ang);
    if (pWork->gatling) {
        pWork->gatling->setEat(DataAdr(pG->room_data, 18), 4);
    }
    cEm10* em = (cEm10*)pWork->leader.em.getPtr();
    em->setGatling(pWork->gatling, DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40),
                   DataAdr(pG->room_data, 41));
    em->setNoSuspend(true);
    pWork->leader_obj->setNoSuspend(true);
    pWork->gatling->setNoSuspend(true);
    CamCtrl.CutCall(0x11);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)gatlingEnd, NULL, RMF_CANCEL, true);
    pWork->se_id = RoomSeCall(7, &pWork->gatling->pos, 0, 0, NULL);
    while (pWork->gatling->pos.y < 3250.0f) {
        pWork->gatling->pos.y += 30.0f;
        SceSleep(1);
    }
    pWork->gatling->pos.y = 3250.0f;
    RoomSeCall(8, &pWork->gatling->pos, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gatlingEnd();
}

static void gatlingEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        SndStop(pWork->se_id, 0);
        pWork->gatling->pos.y = 3250.0f;
    }
    CamCtrl.Comeback(0);
    pWork->leader.em.setNoSuspend(false);
    pWork->leader_obj->setNoSuspend(false);
    pWork->gatling->setNoSuspend(false);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    pWork->leader.em.setFlag(1);
    SceExec(SCE_TASK_ANY, (void*)leaderDeadTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* What the leader leaves behind is shown. */
static void leaderDeadTask()
{
    while (pWork->leader.em.isActive() == 1) {
        SceSleep(1);
    }
    SceSleep(15);
    SceEventStart(true);
    SceAtSetEnable(0x8F, true);
    cModel* model = SceAtItemModelPtr(0x8F);
    if (model) {
        model->setNoSuspend(true);
        model->light_info.flag &= ~0x20;
        model->light_info.flag |= 0x10;
    }
    CamCtrl.CutCall(0x18);
    SceSetEventCancel(true, (void*)leaderDeadEnd, NULL, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    leaderDeadEnd();
}

static void leaderDeadEnd()
{
    cModel* model = SceAtItemModelPtr(0x8F);

    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (model) {
        model->setNoSuspend(false);
        model->light_info.flag |= 0x20;
        model->light_info.flag &= ~0x10;
    }
    SceExit();
}

/* The big hall: the event, then the enemies who come out of the four doors */
static void hallTask()
{
    SearchEmModule(0x1A);
    while (!(pWork->hall_door->em_flag & 0x20000000)) {
        SceSleep(1);
    }
    while (!(pWork->hall_door->em_flag & 0x10000000)) {
        pPL->dmg_info.time = 2;
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_LEADER_DEAD);
    SceDestroyEm(0x10, 0x20);
    memset(pWork->em, 0, sizeof(pWork->em));
    SceSleep(2);
    SndBgmTblSet(0x209, 1);
    SYS_ON(SYSTEM_FLAG_15);
    SubScreenWait(60);
    EvtMgr.EvtReadExec("event/evd/r209s00.evd", 0, 0);
    EvtMgr.EvtPosSet(-61599.5f, 3999.99f, 7411.11f, -1.05787f);
    SceAtSetEnable(0, false);
    setPosAng(pPL, -57725.0f, 4000.0f, 7285.0f, -1.74f);
    if (pWork->em[0].em.setEm(0x93, 3, true, false, false) == true) {
        pWork->em[0].is_set = 1;
        pWork->em[0].on = 1;
        pWork->em[0].em.setFindPL();
    }
    if (pWork->em[1].em.setEm(0x94, 3, true, false, false) == true) {
        pWork->em[1].is_set = 1;
        pWork->em[1].on = 1;
    }
    if (pWork->em[2].em.setEm(0x95, 3, true, false, false) == true) {
        pWork->em[2].is_set = 1;
        pWork->em[2].on = 1;
    }
    if (pWork->em[3].em.setEm(0x96, 3, true, false, false) == true) {
        pWork->em[3].is_set = 1;
        pWork->em[3].on = 1;
    }
    if (pWork->em[15].em.setEm(0x88, 3, true, false, false) == true) {
        pWork->em[15].on = 1;
    }
    if (pWork->em[16].em.setEm(0x89, 3, true, false, false) == true) {
        pWork->em[16].is_set = 1;
        pWork->em[16].on = 1;
    }
    SceAtDataSet_exec(0x15, SCE_LEVEL_ANY, 0, (void*)bridgeTask, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)boxTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)hallEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->gate[0].setClosed();
    pWork->gate[1].setClosed();
    CamCtrl.Comeback(0);
    SceExit();
}

/* Who comes next into the hall */
static void hallEmTask()
{
    int lift_no = 0;
    u32 step = 0;
    const R209_EM_SET tbl[] = { { 4, 0xA3, -1 }, { 5, 0xA4, -1 }, { 6, 0xA5, -1 } };
    u32 lift_flag = 0;

    while (!RSF_CK(pG->room_no, RSF_HALL_DONE)) {
        u32 num = SceCountEmAlive(0x10, 0x20);

        switch (step) {
        case 0:
            if (num < 3) {
                SceExec(SCE_TASK_ANY, (void*)hallDoorTask, NULL, 0, SCE_PRIORITY_2, NULL);
                step++;
            }
            break;
        case 1:
            if (isEasy() == true) {
                if (pWork->em_num == 0) {
                    SceExec(SCE_TASK_ANY, (void*)doorEmTask, (void*)4, 0, SCE_PRIORITY_2, NULL);
                    SceExec(SCE_TASK_ANY, (void*)doorEmTask, (void*)5, 0, SCE_PRIORITY_2, NULL);
                    step++;
                }
            } else {
                if (pWork->em_num < 3) {
                    SceExec(SCE_TASK_ANY, (void*)doorEmTask, (void*)4, 0, SCE_PRIORITY_2, NULL);
                    SceExec(SCE_TASK_ANY, (void*)doorEmTask, (void*)5, 0, SCE_PRIORITY_2, NULL);
                    step++;
                }
            }
            break;
        case 2:
            step++;
            break;
        case 3:
            if (RSF_CK(pG->room_no, RSF_BRIDGE2_OUT) && pWork->em_num < 2) {
                if (pG->rank >= 8) {
                    for (u32 i = 0; i < 3; i++) {
                        pWork->em[tbl[i].em].em.setEm(tbl[i].list, 3, true, false, false);
                        pWork->em[tbl[i].em].is_set = 1;
                        pWork->em[tbl[i].em].on = 1;
                        pWork->em[tbl[i].em].em.setFindPL();
                    }
                }
                step++;
            }
            break;
        }
        if (pG->not_easy) {
            bool call = false;

            if (Flg_ck(pWork->area_on, 0x40) && !RMF_CK(RMF_LIFT_USED)) {
                if (!(lift_flag & 1)) {
                    u32 dead = 0;

                    if (!pWork->em[0].em.isActive()) {
                        dead++;
                    }
                    if (!pWork->em[1].em.isActive()) {
                        dead++;
                    }
                    if (!pWork->em[2].em.isActive()) {
                        dead++;
                    }
                    if (!pWork->em[3].em.isActive()) {
                        dead++;
                    }
                    if (dead >= 2) {
                        lift_flag |= 1;
                        call = true;
                        lift_no = 0;
                    }
                }
                if (!(lift_flag & 2) && RSF_CK(pG->room_no, RSF_BRIDGE_UP)) {
                    lift_flag |= 2;
                    call = true;
                    lift_no = 1;
                }
                if (call) {
                    SceExec(SCE_TASK_ANY, (void*)liftTask, (void*)lift_no, 0, SCE_PRIORITY_2, NULL);
                }
            }
        }
        SceSleep(1);
    }
    SceExit();
}

/* The four doors of the hall open. */
static void hallDoorTask()
{
    pWork->task[0] = pWork->task[1] = pWork->task[2] = pWork->task[3] = NULL;
    SceEventStart(true);
    pWork->task[1] = SceExec(SCE_TASK_ANY, (void*)doorEmTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
    if (pG->not_easy) {
        pWork->task[0] = SceExec(SCE_TASK_ANY, (void*)doorEmTask, (void*)0, 0, SCE_PRIORITY_2, NULL);
        pWork->task[2] = SceExec(SCE_TASK_ANY, (void*)doorEmTask, (void*)2, 0, SCE_PRIORITY_2, NULL);
    }
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)hallDoorEnd, NULL, RMF_CANCEL, true);
    CamCtrl.CutCall(0x12);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->task[3] = SceExec(SCE_TASK_ANY, (void*)doorEmTask, (void*)3, 0, SCE_PRIORITY_2, NULL);
    CamCtrl.CutCall(0x13);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    hallDoorEnd();
}

static void hallDoorEnd()
{
    const R209_EM_SET tbl[] = { { 9, 0x98, 3 }, { 11, 0x9A, 1 }, { 12, 0x9B, 0 }, { 10, 0x99, 2 } };

    if (RMF_CK(RMF_CANCEL)) {
        for (u32 i = 0; i < 4; i++) {
            if (isEasy() == true && (i == 0 || i == 2)) {
                continue;
            }
            pWork->turn_door[i].setClosed();
            if (pWork->task[i]) {
                SceKill(pWork->task[i]);
            }
            pWork->em[tbl[i].em].em.setEm(tbl[i].list, 3, true, false, false);
            pWork->em[tbl[i].em].is_set = 1;
            pWork->em[tbl[i].em].on = 1;
            pWork->em[tbl[i].em].em.setPos(door_pos[i]);
            pWork->em[tbl[i].em].em.setNoSuspend(false);
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)routeTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The gates open when the treasure of the hall is taken. */
static void gateTask()
{
    SceAtDataReset(0x82);
    SceAtExecute(0x82);
    while (!SceAtItemFlgCk(0x82)) {
        SceSleep(1);
    }
    SceEventStart(true);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)gateEnd, NULL, RMF_CANCEL, true);
    CamCtrl.CutCall(4);
    pWork->gate[1].setOpen();
    while (pWork->gate[1].getStatus() != cR209Door::STATUS_OPENED) {
        SceSleep(1);
    }
    CamCtrl.CutCall(5);
    pWork->gate[0].setOpen();
    while (pWork->gate[0].getStatus() != cR209Door::STATUS_OPENED) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gateEnd();
}

static void gateEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->gate[0].setOpened();
        pWork->gate[1].setOpened();
    }
    SceAtSetEnable(0, true);
    pWork->hall_door->setNormal();
    SmdGetObjPtr(2)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(3)->be_flag &= ~BE_TRANS;
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    RSF_ON(pG->room_no, RSF_HALL_DONE);
    SceExit();
}

/* The first switch: a part of the bridge comes up. */
static void bridgeTask()
{
    cObj* bridge = SmdGetObjPtr(1);
    cObj* bridge2 = SmdGetObjPtr(0xB7);
    s16 room_no = pG->room_no;

    if (!RSF_CK(room_no, RSF_BRIDGE_UP)) {
        SceMesSet(4, 0, 1, 100, mesBottom());
        if (SceMesGetSelection() == 1) {
            RSF_ON(pG->room_no, RSF_BRIDGE_UP);
            RoomSeCall(0x17, NULL, 0, 0, NULL);
            SceEventStart(true);
            CamCtrl.CutCall(6);
            pWork->hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &bridge->pos, &bridge->ang, 1);
            if (pWork->hit) {
                pWork->hit->atari_info.init(0.0f, 0.0f, 0.0f, 2000.0f, 2000.0f, 2000.0f, 2000.0f, 0, 2, 0);
                pWork->hit->atari_info.setPriority(cAtariInfo::PRIORITY_3);
                pWork->hit->atari_info.offSca();
            }
            EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 2, NULL, NULL);
            RMF_OFF(RMF_CANCEL);
            SceSetEventCancel(true, (void*)bridgeEnd, NULL, RMF_CANCEL, true);
            pWork->se_id = RoomSeCall(13, NULL, 0, 0, NULL);
            bridge->be_flag |= BE_MOVE;
            bridge2->be_flag |= BE_MOVE;
            while (bridge->pos.y < 11225.0f) {
                bridge->pos.y += 50.0f;
                bridge2->pos.y += 50.0f;
                SceSleep(1);
            }
            bridge->pos.y = 11225.0f;
            bridge2->pos.y = 8716.0f;
            RoomSeCall(14, NULL, 0, 0, NULL);
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            SceSetEventCancel(false, NULL, NULL, -1, true);
            bridgeEnd();
        }
    }
    SceExit();
}

static void bridgeEnd()
{
    cObj* bridge = SmdGetObjPtr(1);
    cObj* bridge2 = SmdGetObjPtr(0xB7);

    if (RMF_CK(RMF_CANCEL)) {
        if (pWork->se_id) {
            SndStop(pWork->se_id, 0);
        }
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
    }
    bridge->pos.y = 11225.0f;
    bridge2->pos.y = 8716.0f;
    SceSleep(2);
    bridge->be_flag &= ~BE_MOVE;
    bridge2->be_flag &= ~BE_MOVE;
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->bridge_sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero_vec, &zero_vec, 3);
    pWork->bridge_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero_vec, &zero_vec, 2);
    SceExec(SCE_TASK_ANY, (void*)hitDeleteTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtSetEnable(0x15, false);
    SceExit();
}

static void hitDeleteTask()
{
    SceSleep(2);
    if (pWork->hit) {
        EmMgr.destroy(pWork->hit);
    }
    SceExit();
}

/* The second switch stands behind a box. */
static void boxTask()
{
    cEmBox* box;

    if (getRoomEtcBox(0x20, &box, 1) == 1) {
        while (box->hp > 0) {
            SceSleep(1);
        }
    }
    SceAtDataSet_exec(0x1B, SCE_LEVEL_ANY, 0, (void*)bridge2Task, NULL, 1);
    SceExit();
}

static void bridge2Task()
{
    cObj* obj = SmdGetObjPtr(0xAD);

    if (RSF_CK(pG->room_no, RSF_BRIDGE_UP) && !RSF_CK(pG->room_no, RSF_BRIDGE2_OUT)) {
        SceMesSet(5, 0, 1, 100, mesBottom());
        if (SceMesGetSelection() == 1) {
            RoomSeCall(0x17, NULL, 0, 0, NULL);
            RSF_ON(pG->room_no, RSF_BRIDGE2_OUT);
            SceAtSetEnable(0x1B, false);
            SceEventStart(true);
            EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 2, NULL, NULL);
            CamCtrl.CutCall(14);
            RMF_OFF(RMF_CANCEL);
            SceSetEventCancel(true, (void*)bridge2End, NULL, RMF_CANCEL, true);
            obj->be_flag |= BE_MOVE;
            pWork->se_id = RoomSeCall(15, NULL, 0, 0, NULL);
            while (obj->pos.z < 3322.0f) {
                obj->pos.z += 50.0f;
                SceSleep(1);
            }
            obj->pos.z = 3322.0f;
            RoomSeCall(16, NULL, 0, 0, NULL);
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            SceSetEventCancel(false, NULL, NULL, -1, true);
            bridge2End();
        }
    } else {
        SceMesSet(6, 0, 1, 100, mesBottom());
    }
    SceExit();
}

static void bridge2End()
{
    cObj* obj = SmdGetObjPtr(0xAD);

    if (RMF_CK(RMF_CANCEL)) {
        if (pWork->se_id) {
            SndStop(pWork->se_id, 0);
        }
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
    }
    obj->pos.z = 3322.0f;
    SceSleep(2);
    obj->be_flag &= ~BE_MOVE;
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->bridge2_sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero_vec, &zero_vec, 4);
    pWork->bridge2_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &zero_vec, &zero_vec, 3);
    SatMgr.destroy(pWork->gap_sat);
    if (pG->not_easy) {
        cEmDoor* door;

        pWork->em[21].em.setEm(0xA1, 3, true, false, false);
        pWork->em[22].em.setEm(0xA2, 3, true, false, false);
        while (1) {
            if (SceAtHitCheck(0x25)) {
                getRoomEtcDoor(0x21, &door, 1);
                if (door && door->hp > 0 && !(door->em_flag & 0x10000000)) {
                    SceSleep(1);
                }
                pWork->em[21].em.setFlag(1);
                pWork->em[22].em.setFlag(1);
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

/* Two enemies come up with the lift. */
static void liftTask(u32 no)
{
    RMF_ON(RMF_LIFT_USED);
    while (pWork->lift.getStatus() != cR209Door::STATUS_CLOSED) {
        SceSleep(1);
    }
    switch (no) {
    case 0:
        pWork->lift_em[0].setEm(0x9D, 3, true, false, false);
        pWork->lift_em[1].setEm(0x9E, 3, true, false, false);
        break;
    case 1:
        pWork->lift_em[0].setEm(0x9F, 3, true, false, false);
        pWork->lift_em[1].setEm(0xA0, 3, true, false, false);
        break;
    case 2:
        pWork->lift_em[0].setEm(0xA1, 3, true, false, false);
        pWork->lift_em[1].setEm(0xA2, 3, true, false, false);
        break;
    }
    SceEventStart(true);
    pWork->lift_em[0].setNoSuspend(true);
    pWork->lift_em[1].setNoSuspend(true);
    CamCtrl.CutCall(15);
    RMF_OFF(RMF_CANCEL);
    SceSetEventCancel(true, (void*)liftEnd, NULL, RMF_CANCEL, true);
    pWork->lift.setOpen();
    while (pWork->lift.getStatus() != cR209Door::STATUS_OPENED) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    liftEnd();
}

static void liftEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        pWork->lift.setOpened();
    }
    CamCtrl.Comeback(0);
    pWork->lift_em[0].setNoSuspend(false);
    pWork->lift_em[1].setNoSuspend(false);
    SceEventEnd(0);
    pWork->lift_em[0].setFlag(1);
    pWork->lift_em[1].setFlag(1);
    SceSleep(150);
    SceExec(SCE_TASK_ANY, (void*)liftCloseTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void liftCloseTask()
{
    pWork->lift.setClose();
    while (pWork->lift.getStatus() != cR209Door::STATUS_CLOSED) {
        SceSleep(1);
    }
    pWork->lift_em[0].destroy();
    pWork->lift_em[1].destroy();
    RMF_OFF(RMF_LIFT_USED);
    SceExit();
}

/* The player came to another side of the hall: the enemies share the ways to him. */
static void moveHallEm()
{
    if (pWork->em_num) {
        if (Flg_ck(pWork->area_on, 0x80)) {
            int is_first = Flg_ck(pWork->area_on, 0) == 0;

            switch (pWork->em_num) {
            case 1:
                setRouteA(0, is_first, 8);
                break;
            case 2:
                setRouteA(0, is_first, 6);
                setRouteA(1, is_first, 10);
                break;
            case 3:
                setRouteA(0, is_first, 6);
                setRouteA(1, is_first, 8);
                setRouteA(2, is_first, 10);
                break;
            case 4:
                setRouteA(0, is_first, 6);
                setRouteA(1, is_first, 7);
                setRouteA(2, is_first, 9);
                setRouteA(3, is_first, 10);
                break;
            }
        } else if (Flg_ck(pWork->area_on, 0x81)) {
            int is_first = Flg_ck(pWork->area_on, 2) == 0;

            switch (pWork->em_num) {
            case 1:
                setRouteB(0, is_first, 5);
                break;
            case 2:
                setRouteB(0, is_first, 4);
                setRouteB(1, is_first, 6);
                break;
            case 3:
                setRouteB(0, is_first, 4);
                setRouteB(1, is_first, 5);
                setRouteB(2, is_first, 6);
                break;
            case 4:
                setRouteB(0, is_first, 4);
                setRouteB(1, is_first, 3);
                setRouteB(2, is_first, 7);
                setRouteB(3, is_first, 6);
                break;
            }
        } else if (Flg_ck(pWork->area_on, 0x82)) {
            int is_first = Flg_ck(pWork->area_on, 4) == 0;

            switch (pWork->em_num) {
            case 1:
                setRouteC(0, is_first, 2);
                break;
            case 2:
                setRouteC(0, is_first, 0);
                setRouteC(1, is_first, 4);
                break;
            case 3:
                setRouteC(0, is_first, 0);
                setRouteC(1, is_first, 2);
                setRouteC(2, is_first, 4);
                break;
            case 4:
                setRouteC(0, is_first, 0);
                setRouteC(1, is_first, 1);
                setRouteC(2, is_first, 3);
                setRouteC(3, is_first, 4);
                break;
            }
        } else if (Flg_ck(pWork->area_on, 0x83)) {
            int is_first = Flg_ck(pWork->area_on, 6) == 0;

            switch (pWork->em_num) {
            case 1:
                setRouteD(0, is_first, 11);
                break;
            case 2:
                setRouteD(0, is_first, 0);
                setRouteD(1, is_first, 10);
                break;
            case 3:
                setRouteD(0, is_first, 0);
                setRouteD(1, is_first, 10);
                setRouteD(2, is_first, 11);
                break;
            case 4:
                setRouteD(0, is_first, 9);
                setRouteD(1, is_first, 10);
                setRouteD(2, is_first, 0);
                setRouteD(3, is_first, 1);
                break;
            }
        }
    }
}

/* Is the enemy in this area? */
#define EM_AREA_CK(no, at) Flg_ck(pWork->area, (no) * 8 + 8 + (at))

/* FAKE: something without code stands between the clearing of the way and the choice of the points */
#define ROUTE_EMPTY() do { } while (0)

static void setRouteA(int no, int is_first, int goal)
{
    int num = 0;
    R209_EM* em = &pWork->em[pWork->em_no[no]];

    em->is_new = 1;
    memset(em->route, 0, sizeof(em->route));
    ROUTE_EMPTY();
    if ((EM_AREA_CK(no, 0) && EM_AREA_CK(no, 1)) || EM_AREA_CK(no, 1)) {
        em->route[num++] = &via_pos[3];
        if (goal >= 8 && goal <= 10) {
            em->route[num++] = &via_pos[2];
        }
    } else if (EM_AREA_CK(no, 6) || EM_AREA_CK(no, 7)) {
        if (goal >= 8 && goal <= 10) {
            em->route[num++] = &via_pos[2];
        }
    } else if (EM_AREA_CK(no, 0)) {
        em->route[num++] = &via_pos[1];
        if (goal >= 6 && goal <= 8) {
            em->route[num++] = &via_pos[2];
        }
    } else if (EM_AREA_CK(no, 2) || EM_AREA_CK(no, 3)) {
        if (goal >= 6 && goal <= 8) {
            em->route[num++] = &via_pos[2];
        }
    }
    em->route[num] = &goal_pos[goal];
}

static void setRouteB(int no, int is_first, int goal)
{
    int num = 0;
    R209_EM* em = &pWork->em[pWork->em_no[no]];

    em->is_new = 1;
    memset(em->route, 0, sizeof(em->route));
    ROUTE_EMPTY();
    if (EM_AREA_CK(no, 0) && EM_AREA_CK(no, 1)) {
        if (goal >= 5 && goal <= 7) {
            em->route[num++] = &via_pos[3];
        }
    } else if (EM_AREA_CK(no, 2) || EM_AREA_CK(no, 3) || EM_AREA_CK(no, 0)) {
        em->route[num++] = &via_pos[0];
        if (goal >= 5 && goal <= 7) {
            em->route[num++] = &via_pos[3];
        }
    } else if (EM_AREA_CK(no, 4) || EM_AREA_CK(no, 5)) {
        if (goal >= 3 && goal <= 5) {
            em->route[num++] = &via_pos[3];
        }
    }
    em->route[num] = &goal_pos[goal];
}

static void setRouteC(int no, int is_first, int goal)
{
    int num = 0;
    R209_EM* em = &pWork->em[pWork->em_no[no]];

    em->is_new = 1;
    memset(em->route, 0, sizeof(em->route));
    ROUTE_EMPTY();
    if ((EM_AREA_CK(no, 4) && EM_AREA_CK(no, 5)) || EM_AREA_CK(no, 5)) {
        em->route[num++] = &via_pos[3];
        if (goal >= 0 && goal <= 2) {
            em->route[num++] = &via_pos[0];
        }
    } else if (EM_AREA_CK(no, 6) || EM_AREA_CK(no, 7)) {
        if (goal >= 0 && goal <= 2) {
            em->route[num++] = &via_pos[0];
        }
    } else if (EM_AREA_CK(no, 4)) {
        em->route[num++] = &via_pos[1];
        if (goal >= 2 && goal <= 4) {
            em->route[num++] = &via_pos[0];
        }
    } else if (EM_AREA_CK(no, 2) || EM_AREA_CK(no, 3)) {
        if (goal >= 2 && goal <= 4) {
            em->route[num++] = &via_pos[0];
        }
    }
    em->route[num] = &goal_pos[goal];
}

static void setRouteD(int no, int is_first, int goal)
{
    int num = 0;
    R209_EM* em = &pWork->em[pWork->em_no[no]];

    em->is_new = 1;
    memset(em->route, 0, sizeof(em->route));
    ROUTE_EMPTY();
    if ((EM_AREA_CK(no, 0) && EM_AREA_CK(no, 1)) || EM_AREA_CK(no, 0)) {
        if (goal >= 9 && goal <= 11) {
            em->route[num++] = &via_pos[1];
        }
    } else if (EM_AREA_CK(no, 6) || EM_AREA_CK(no, 7) || EM_AREA_CK(no, 1)) {
        em->route[num++] = &via_pos[0];
        if (goal >= 9 && goal <= 11) {
            em->route[num++] = &via_pos[1];
        }
    } else if (EM_AREA_CK(no, 4) || EM_AREA_CK(no, 5)) {
        if ((goal >= 0 && goal <= 1) || goal == 11) {
            em->route[num++] = &via_pos[1];
        }
    }
    em->route[num] = &goal_pos[goal];
}

/* Sends the enemies of the hall from point to point. */
static void routeTask()
{
    for (;;) {
        for (u32 i = 0; i < 8; i++) {
            R209_EM* em = &pWork->em[hall_em[i]];
            cEmWrap* wrap = &em->em;

            if (wrap->isActive() && em->on) {
                if (em->is_new) {
                    wrap->setFindPL();
                    em->route_no = 0;
                    wrap->setGoto(em->route[0], 1);
                    em->route_no++;
                    em->is_new = 0;
                } else if (wrap->ckGoto() != 1) {
                    wrap->setFindPL();
                    if (em->route[em->route_no]) {
                        wrap->setGoto(em->route[em->route_no], 1);
                        em->route_no++;
                    }
                }
            }
        }
        SceSleep(1);
    }
}

static void evtFunc(Event* evt, u32)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        pWork->hall_door->setClose();
        pWork->hall_door->setCloseLock();
        break;
    case EVT_FUNC_MOVE:
        break;
    case EVT_FUNC_END:
        SmdGetObjPtr(2)->be_flag |= BE_TRANS;
        SmdGetObjPtr(3)->be_flag |= BE_TRANS;
        break;
    case EVT_FUNC_CANCEL:
        SmdGetObjPtr(2)->be_flag |= BE_TRANS;
        SmdGetObjPtr(3)->be_flag |= BE_TRANS;
        break;
    }
}

/* The riddle of the four panels: two or three neighbours turn together. */
static void panelTask()
{
    cObj* panel[PANEL_NUM];
    const u8 num_tbl[PANEL_NUM][2] = { { 1, 2 }, { 3, 2 }, { 2, 1 }, { 2, 3 } };
    int loop = 1;
    int cancel = 0;
    u32 i;

    SceEventStart(true);
    CamCtrl.CutCall(9);
    SceSleep(1);
    SceMesSet(2, 0, 1, 100, mesBottom());
    s8 sel = 1;
    do {
        panel[0] = panel[1] = panel[2] = panel[3] = NULL;
        SceMesSet(3, 0x280, sel, 100, mesBottom());
        sel = SceMesGetSelection();
        switch ((s8)(sel + 1)) {
        case 2:
            panel[0] = pWork->panel[0];
            panel[1] = pWork->panel[1];
            break;
        case 3:
            panel[0] = pWork->panel[0];
            panel[1] = pWork->panel[1];
            panel[2] = pWork->panel[2];
            break;
        case 4:
            panel[1] = pWork->panel[1];
            panel[2] = pWork->panel[2];
            panel[3] = pWork->panel[3];
            break;
        case 5:
            panel[2] = pWork->panel[2];
            panel[3] = pWork->panel[3];
            break;
        case 0:
        case 7:
            cancel = 1;
        case 6:
            loop = 0;
            break;
        }
        if (panel[0] || panel[1] || panel[2] || panel[3]) {
            turnPanel(panel);
        }
    } while (loop);
    u8 sum = 0;
    for (i = 0; i < PANEL_NUM; i++) {
        sum += num_tbl[i][pWork->panel_rev[i]];
    }
    if (sum == 6 && cancel == 0) {
        panelOpen();
    } else {
        if (cancel == 0) {
            SceMesSet(7, 0, 1, 100, mesBottom());
        }
        for (i = 0; i < PANEL_NUM; i++) {
            panel[i] = NULL;
            if (pWork->panel_rev[i] == 1) {
                panel[i] = pWork->panel[i];
            }
        }
        if (panel[0] || panel[1] || panel[2] || panel[3]) {
            turnPanel(panel);
        }
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
    }
    SceExit();
}

static void turnPanel(cObj** panel)
{
    float ang = 0.0f;

    RoomSeCall(0x13, NULL, 0, 0, NULL);
    do {
        for (u32 i = 0; i < PANEL_NUM; i++) {
            if (panel[i]) {
                panel[i]->ang.y += 0.1f;
                panel[i]->matUpdate();
            }
        }
        ang += 0.1f;
        SceSleep(1);
    } while (ang < PI);
    for (u32 i = 0; i < PANEL_NUM; i++) {
        if (panel[i]) {
            pWork->panel_rev[i] ^= 1;
            panel[i]->ang.y = pWork->panel_rev[i] ? PI : 0.0f;
            panel[i]->matUpdate();
        }
    }
}

static void panelOpen()
{
    CamCtrl.CutCall(16);
    RoomSeCall(0x14, NULL, 0, 0, NULL);
    pWork->panel_base->be_flag |= BE_MOVE;
    while (pWork->panel_base->pos.z < 14530.0f) {
        pWork->panel_base->pos.z += 75.0f;
        for (u32 i = 0; i < PANEL_NUM; i++) {
            pWork->panel[i]->pos.z += 75.0f;
            pWork->panel[i]->matUpdate();
        }
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    panelEnd();
}

static void panelEnd()
{
    pWork->panel_base->pos.z = 14530.0f;
    for (u32 i = 0; i < PANEL_NUM; i++) {
        PSVECAdd(&pWork->panel_base->pos, &pWork->panel_pos[i], &pWork->panel[i]->pos);
    }
    SceAtSetEnable(0x1E, false);
    RSF_ON(pG->room_no, RSF_PANEL_DONE);
    SceAtSetEnable(0x21, false);
    SceAtSetEnable(0x2E, false);
    SceAtSetEnable(0x2F, false);
    SceAtSetEnable(0x30, false);
    SceAtSetEnable(0x31, false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    GameSave.save(pSaveData, -1);
}

static void lookPanel(int no)
{
    const int cut[PANEL_NUM][2] = { { 8, 9 }, { 10, 11 }, { 12, 13 }, { 14, 15 } };

    SceUpCut(cut[no][pWork->panel_rev[no]], -1, -1, UP_CUT_ATTR_NONE);
    SceExit();
}

static void stopStr(int at)
{
    if (pWork->str_id != 0xFFFFFFFF) {
        SndStrReq(pWork->str_id, 4, 600, 0);
        pWork->str_id = 0xFFFFFFFF;
        SceAtSetEnable(at, false);
    }
    SceExit();
}

/* An enemy comes through a door of the hall. */
static void doorEmTask(int no)
{
    const int door_at[] = { 14, 15, 16, 17 };
    const R209_EM_SET tbl[] = {
        { 9, 0x98, 3 }, { 11, 0x9A, 1 }, { 12, 0x9B, 0 }, { 10, 0x99, 2 },
        { 7, 0x90, 2 }, { 8, 0x91, 0 }, { 13, 0x87, 2 }, { 14, 0x8A, 3 },
    };
    int em_no = tbl[no].em;
    int list = tbl[no].list;
    int door = tbl[no].door;

    while (pWork->turn_door[door].getStatus() != cR209Door::STATUS_CLOSED) {
        SceSleep(1);
    }
    if (!pWork->em[em_no].em.setEm(list, 3, true, false, false)) {
        SceExit();
    }
    pWork->em[em_no].is_set = 1;
    cEmWrap* em = &pWork->em[em_no].em;
    em->setNoSuspend(true);
    Vec pos = em->getPtr()->pos;
    pWork->turn_door[door].setOpen();
    while (pWork->turn_door[door].getStatus() != cR209Door::STATUS_OPENED) {
        em->getPtr()->pos = pos;
        em->clearFindPL();
        SceSleep(1);
    }
    em->setGoto(&door_pos[door], 1);
    while (SceAtCheckHitModel(door_at[door], em->getPtr()) && em->isActive()) {
        SceSleep(1);
    }
    pWork->em[em_no].on = 1;
    pWork->turn_door[door].satOn();
    SceSleep(30);
    pWork->turn_door[door].setClose();
    while (pWork->turn_door[door].getStatus() != cR209Door::STATUS_CLOSED) {
        SceSleep(1);
    }
    em->setNoSuspend(false);
    SceExit();
}

static void openBox(int no)
{
    OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 0x5B, no, -1, -1);
    SceAtDataSet_exec(0x82, SCE_LEVEL_ANY, 0, (void*)gateTask, NULL, 1);
}

static void setOpenedBox(int no)
{
    OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 0x5B, no, -1, -1);
    SceExit();
}

static void bgmTask()
{
    for (;;) {
        while (SceCountEmAlive(0x10, 0x20) == 0) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 0, true);
        while (SceCountEmAlive(0x10, 0x20)) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
    }
}

void cR209Door::init(u32 no)
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    active = false;
    smd_no = no;
    obj = SmdGetObjPtr(no);
    if (obj) {
        obj->be_flag |= BE_MOVE;
        pos = obj->pos;
        ang_y = obj->ang.y;
        height = 0.0f;
        switch (smd_no) {
        case SMD_LIFT:
            height = 1738.0f;
            eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &obj->pos, &obj->ang, 1);
            break;
        case SMD_GATE_A:
            height = 2700.0f;
            door_flag = 0x40;
            break;
        case SMD_GATE_B:
            height = 2700.0f;
            door_flag = 0x36;
            break;
        case SMD_TURN_A:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 5);
            break;
        case SMD_TURN_B:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 6);
            break;
        case SMD_TURN_C:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 7);
            break;
        case SMD_TURN_D:
            sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 8);
            break;
        }
        r_no0 = 0;
        active = true;
    }
}

void cR209Door::move()
{
    static void (cR209Door::*func[])() = { &cR209Door::wait, &cR209Door::open, &cR209Door::close };

    if (active) {
        (this->*func[r_no0])();
    }
}

void cR209Door::wait()
{
}

void cR209Door::open()
{
    int se_no;

    switch (r_no1) {
    case 0:
        switch (smd_no) {
        case SMD_LIFT:
            se_no = 0x11;
            break;
        case SMD_GATE_B:
            se_no = 3;
            break;
        case SMD_GATE_A:
            se_no = 5;
            break;
        case SMD_TURN_A:
            se_no = 0x18;
            break;
        case SMD_TURN_B:
            se_no = 0x1A;
            break;
        case SMD_TURN_C:
            se_no = 0x1C;
            break;
        case SMD_TURN_D:
            se_no = 0x1E;
            break;
        default:
            se_no = -1;
            break;
        }
        if (se_no != -1) {
            se = RoomSeCall(se_no, &obj->pos, 0, 0, obj);
        }
        r_no1++;
    case 1:
        switch (smd_no) {
        case SMD_GATE_A:
        case SMD_GATE_B:
        case SMD_LIFT:
            obj->pos.y += 40.0f;
            if (obj->pos.y > pos.y + height) {
                obj->pos.y = pos.y + height;
                r_no1++;
            }
            if (eat) {
                eat->setCoord(obj->pos, obj->ang);
            }
            break;
        default:
            obj->ang.y += 0.05f;
            if (obj->ang.y > PI) {
                obj->ang.y = -PI;
                r_no1++;
            }
            break;
        }
        break;
    case 2:
        switch (smd_no) {
        case SMD_LIFT:
            se_no = 0x12;
            break;
        case SMD_GATE_A:
            pWork->hall_door->setNormal();
            se_no = 6;
            break;
        case SMD_GATE_B:
            se_no = 4;
            SceAtSetEnable(0, true);
            break;
        case SMD_TURN_A:
            se_no = 0x19;
            sat->flag &= ~4;
            break;
        case SMD_TURN_B:
            se_no = 0x1B;
            sat->flag &= ~4;
            break;
        case SMD_TURN_C:
            se_no = 0x1D;
            sat->flag &= ~4;
            break;
        case SMD_TURN_D:
            se_no = 0x1F;
            sat->flag &= ~4;
            break;
        default:
            se_no = -1;
            break;
        }
        if (se_no != -1) {
            se = RoomSeCall(se_no, &obj->pos, 0, 0, obj);
        }
        obj->pos = pos;
        obj->pos.y += height;
        status = STATUS_OPENED;
        r_no0 = 0;
        r_no1 = 0;
        if (door_flag) {
            Flg_on(pG->door_flag, door_flag);
        }
        break;
    }
}

void cR209Door::close()
{
    int se_no;

    switch (r_no1) {
    case 0:
        switch (smd_no) {
        case SMD_LIFT:
            se_no = 0x11;
            speed = -40.0f;
            break;
        case SMD_GATE_B:
            SceAtSetEnable(0, false);
            speed = -50.0f;
            se_no = -1;
            break;
        case SMD_GATE_A:
            pWork->hall_door->setCloseLock();
            speed = -50.0f;
            se_no = -1;
            break;
        case SMD_TURN_A:
            se_no = 0x18;
            sat->flag |= 4;
            break;
        case SMD_TURN_B:
            se_no = 0x1A;
            sat->flag |= 4;
            break;
        case SMD_TURN_C:
            se_no = 0x1C;
            sat->flag |= 4;
            break;
        case SMD_TURN_D:
            se_no = 0x1E;
            sat->flag |= 4;
            break;
        default:
            se_no = -1;
            break;
        }
        if (se_no != -1) {
            se = RoomSeCall(se_no, &obj->pos, 0, 0, obj);
        }
        r_no1++;
    case 1:
        switch (smd_no) {
        case SMD_GATE_A:
        case SMD_GATE_B:
            speed -= 10.0f;
        case SMD_LIFT:
            obj->pos.y += speed;
            if (obj->pos.y < pos.y) {
                obj->pos.y = pos.y;
                r_no1++;
            }
            if (eat) {
                eat->setCoord(obj->pos, obj->ang);
            }
            break;
        default:
            obj->ang.y += 0.05f;
            if (obj->ang.y > 0.0f) {
                obj->ang.y = 0.0f;
                r_no1++;
            }
            break;
        }
        break;
    case 2:
        switch (smd_no) {
        case SMD_LIFT:
            se_no = 0x12;
            break;
        case SMD_GATE_A:
        case SMD_GATE_B:
            se_no = -1;
            break;
        case SMD_TURN_A:
            se_no = 0x19;
            break;
        case SMD_TURN_B:
            se_no = 0x1B;
            break;
        case SMD_TURN_C:
            se_no = 0x1D;
            break;
        case SMD_TURN_D:
            se_no = 0x1F;
            break;
        default:
            se_no = -1;
            break;
        }
        if (se_no != -1) {
            se = RoomSeCall(se_no, &obj->pos, 0, 0, obj);
        }
        status = STATUS_CLOSED;
        r_no0 = 0;
        r_no1 = 0;
        if (door_flag) {
            Flg_off(pG->door_flag, door_flag);
        }
        break;
    }
}

void cR209Door::setOpen()
{
    if (active && status != STATUS_OPENED && r_no0 != 1) {
        status = STATUS_MOVE;
        r_no0 = 1;
        r_no1 = 0;
    }
}

void cR209Door::setClose()
{
    if (active && status != STATUS_CLOSED && r_no0 != 2) {
        status = STATUS_MOVE;
        r_no0 = 2;
        r_no1 = 0;
    }
}

void cR209Door::setOpened()
{
    if (active) {
        status = STATUS_OPENED;
        r_no0 = 0;
        r_no1 = 0;
        obj->pos.y = pos.y + height;
        switch (smd_no) {
        case SMD_GATE_B:
            SceAtSetEnable(0, true);
            break;
        case SMD_GATE_A:
            pWork->hall_door->setNormal();
            break;
        default:
            obj->ang.y = -PI;
            sat->flag &= ~4;
            break;
        case SMD_LIFT:
            break;
        }
        SndStop(se, 0);
        if (door_flag) {
            Flg_on(pG->door_flag, door_flag);
        }
    }
}

void cR209Door::setClosed()
{
    if (active) {
        status = STATUS_CLOSED;
        r_no0 = 0;
        r_no1 = 0;
        obj->pos.y = pos.y;
        switch (smd_no) {
        case SMD_GATE_B:
            SceAtSetEnable(0, false);
            break;
        case SMD_GATE_A:
            pWork->hall_door->setCloseLock();
            break;
        default:
            obj->ang.y = 0.0f;
            sat->flag |= 4;
            break;
        case SMD_LIFT:
            break;
        }
        SndStop(se, 0);
        if (door_flag) {
            Flg_off(pG->door_flag, door_flag);
        }
    }
}

int cR209Door::getStatus()
{
    if (active) {
        return status;
    }
    return -1;
}
