/* Room 300: the arrival on the island: a searchlight, and two mirrors that lead a laser beam to the door */
#include "new.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "act_btn.h"
#include "at_eff_info.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "datactrl.h"
#include "em10.h"
#include "em_hit.h"
#include "em_rock.h"
#include "em_set.h"
#include "em_wrap.h"
#include "esp01.h"
#include "esp_sub.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st3.h"
#include "sub.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R300_SAVE_FLAG {
    RSF_START = 0,
    RSF_ITEM_CLEAR = 1,
    RSF_FOUND = 2,
    RSF_ASHLEY = 3,
    RSF_ROCK = 4,
    RSF_DOOR_OPEN = 5,
    RSF_LIGHT_BROKEN = 6,
    RSF_LASER = 7,
    RSF_JUMP = 8,
    RSF_EM_SET = 9,
    RSF_EM_COUNT = 10,              /* three bits: how many have come one after the other */
    RSF_BGM = 13
};

/* What holds until the player leaves. */
enum R300_ROOM_FLAG {
    RMF_DOOR_OPEN = 0,
    RMF_LASER1 = 1,                 /* the beam reaches the second mirror */
    RMF_LASER0 = 2,                 /* the beam reaches the first mirror */
    RMF_BGM = 3,
    RMF_HIDE = 4,
    RMF_LASER_EFFECT = 5,
    RMF_STREAM = 6
};

#define NEXT_EM_NUM 8

struct R300_WORK {
    cEmWrap em[41];                  /* 0x000 */
    u8 field_0x1ec[8];               /* 0x1EC */
    cEmWrap jump_em;                 /* 0x1F4: he climbs over the wall */
    cEmWrap jump_em2;                /* 0x200: and stands behind it afterwards */
    cObj* ship;                      /* 0x20C */
    cObj* ashley;                    /* 0x210: on the shoulder of the one who carries her */
    float ship_ang[3];               /* 0x214: the height, and two angles */
    cEmRock* rock;                   /* 0x220 */
    Vec light_pos;                   /* 0x230: where the searchlight shines */
    float light_ang[2];              /* 0x240 */
    float mirror_ang[2];             /* 0x248 */
    CAMERA camera;                   /* 0x250 */
    cEmHit* light_hit;               /* 0x390 */
    Vec laser_pos[2];                /* 0x3A0: where the beam ends behind the first mirror, and behind the second */
    int se_wait;                     /* 0x3C0 */
    int count;                       /* 0x3C4: how long both mirrors have been right */
    cEmWrap ashley_em;               /* 0x3C8: the one who carries Ashley */
    float door_y;                    /* 0x3D4 */
    u32 door_se[2];                  /* 0x3D8 */
    Vec pl_pos;                      /* 0x3E0 */
    int stream;                      /* 0x3F0 */
    cDataUnit* ashley_data[7];       /* 0x3F4 */
    u8 field_0x410[0x38];            /* 0x410 */
    int next_em_set[NEXT_EM_NUM];    /* 0x448 */
};

static R300_WORK* pWork;

static const AtEffInfo eff_info = { 1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F };

/* The two mirrors: four angles of each, one of them sends the beam on. */
static float mirror0_ang[4] = { 2.99148f + PI / 4, 2.99148f, 2.99148f - PI / 4, 2.99148f - PI / 2 };
static float mirror1_ang[4] = { 1.0125f + PI / 6, 1.0125f + PI / 12, 1.0125f, 1.0125f - PI / 12 };
/* Where the beam goes from mirror to mirror */
static Vec laser_pos[4] = {
    { -8993.0f, -10906.0f, -38000.0f },
    { -33246.0f, -10906.0f, -40283.0f },
    { -20651.0f, -10906.0f, -19685.0f },
    { -8992.0f, -10906.0f, -30030.0f }
};
static Vec light_start = { -30199.0f, -18000.0f, -14034.0f };

static void setEmCount(int count);
static u32 getEmCount();
static void addEmCount();
static void setNextEm();
static void startTask();
static void evtFunc(Event* evt);
static void nextEmTask();
static void endFound();
static void foundTask();
static void emSetTask();
static void moveAshley(cEm* em);
static void endAshley();
static void ashleyTask();
static void sirenTask();
static void setLight(cObj* light, Vec pos, cObj* base);
static void mirror0Task();
static void mirror1Task();
static void endDoor();
static void doorTask();
static void drawLaser(Vec from, Vec to, u8 r, u8 g, u8 b, u8 a, float len, u32 no);
static void endLaser();
static void laserTask();
static void mirror0MesTask();
static void mirror1MesTask();
static void laserMesTask();
static void endJump();
static void jumpTask();
static void emSetTask2();
static void readAshley();
static void setAshley();
static void bgmTask();

static void setEmCount(int count)
{
    if (count & 1) {
        RSF_ON(pG->room_no, RSF_EM_COUNT);
    } else {
        RSF_OFF(pG->room_no, RSF_EM_COUNT);
    }
    if (count & 2) {
        RSF_ON(pG->room_no, RSF_EM_COUNT + 1);
    } else {
        RSF_OFF(pG->room_no, RSF_EM_COUNT + 1);
    }
    if (count & 4) {
        RSF_ON(pG->room_no, RSF_EM_COUNT + 2);
    } else {
        RSF_OFF(pG->room_no, RSF_EM_COUNT + 2);
    }
}

static u32 getEmCount()
{
    u32 count = 0;

    if (RSF_CK(pG->room_no, RSF_EM_COUNT)) {
        count += 1;
    }
    if (RSF_CK(pG->room_no, RSF_EM_COUNT + 1)) {
        count += 2;
    }
    if (RSF_CK(pG->room_no, RSF_EM_COUNT + 2)) {
        count += 4;
    }
    return count;
}

static void addEmCount() { setEmCount(getEmCount() + 1); }

/* The next one of the eight that come one after the other */
static void setNextEm()
{
    /* Two numbers for each: in the work memory, and in the list */
    const int tbl[NEXT_EM_NUM * 2] = { 13, 0x44, 14, 0x3C, 15, 0x0A, 16, 0x3E, 17, 0x0C, 18, 0x4C, 19, 0x3D, 20, 0x4F };
    cEm* em = NULL;
    u32 no = getEmCount();

    if (no < NEXT_EM_NUM && pWork->next_em_set[no] == 0) {
        pWork->em[tbl[no * 2]].setEm(tbl[no * 2 + 1], -1, false, true, true);
        pWork->em[tbl[no * 2]].setFindPL();
        em = pWork->em[tbl[no * 2]].getPtr();
        pWork->next_em_set[no] = 1;
    }
    if (em) {
        addEmCount();
    }
}

void R300Init()
{
    pWork = (R300_WORK*)mem_calloc(sizeof(R300_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r300s00_func", (u32)evtFunc);
    EvtMgr.SetFunc("evt_r300s99_func", (u32)evtFunc);
    Flg_on(pG->door_flag, 106);
    PlRegistMotion(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    {
        Vec pos = { 40449.0f, -20000.0f, -40999.0f };
        Vec ang = { 0.0f, -2.19f, 0.0f };

        pWork->ship = SetObjSmd(DataAdr(pG->room_data, 42), DataAdr(pG->room_data, 43), pos, ang, 0x10, true);
        pWork->ship->setNoSuspend(0);
    }
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)2, &eff_info);
    if (!RSF_CK(pG->room_no, RSF_LIGHT_BROKEN)) {
        EstSet(SmdGetObjPtr(0x37), 0xFFFFFFFF, NULL, NULL, 1, 6, 1, 2, NULL, NULL);
        pWork->light_hit =
            SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(0x37)->pos, &SmdGetObjPtr(0x37)->ang, 0);
        YarareInitCube(pWork->light_hit, 0.0f, -250.0f, 0.0f, 450.0f, 450.0f, 450.0f, 0, 1);
    } else {
        LightMgr.offKind(1);
    }
    if (!RSF_CK(pG->room_no, RSF_ROCK)) {
        Vec pos;
        Vec ang;

        pos.x = -5451.59f;
        pos.y = -12058.55f;
        pos.z = -13416.52f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        pWork->rock = SetRock(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), &pos, &ang, 3);
        if (pWork->rock) {
            pWork->rock->setDropMot2(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 38),
                DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 41));
            pWork->rock->setNoSuspend(1);
        }
        EM_LIST list;

        list.id = 0x1D;
        list.type = 14;
        list.set_no = 0x1C;
        list.em_flag = 0;
        list.pos_x = -589;
        list.pos_y = -690;
        list.pos_z = -1107;
        list.ang_x = 0;
        list.ang_y = 15837;
        list.ang_z = 0;
        list.hp = 0;
        list.guard_r = 1;
        list.character = 1;
        EmSetEvent(&list);
        list.id = 0x1D;
        list.type = 15;
        list.set_no = 0x1C;
        list.em_flag = 0;
        list.pos_x = -658;
        list.pos_y = -690;
        list.pos_z = -1118;
        list.ang_x = 0;
        list.ang_y = 12196;
        list.ang_z = 0;
        list.hp = 0;
        list.guard_r = 1;
        list.character = 1;
        EmSetEvent(&list);
        list.id = 0x1D;
        list.type = 16;
        list.set_no = 0x1C;
        list.em_flag = 0;
        list.pos_x = -488;
        list.pos_y = -690;
        list.pos_z = -1136;
        list.ang_x = 0;
        list.ang_y = -4551;
        list.ang_z = 0;
        list.hp = 0;
        list.guard_r = 1;
        list.character = 1;
        EmSetEvent(&list);
    }
    if (!RSF_CK(pG->room_no, RSF_START)) {
        RSF_ON(pG->room_no, RSF_START);
        SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else if (SYS_CK(SYSTEM_FLAG_0C)) {
        if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
            SndRoomStrStart(1, 0, true);
        }
    }
    if (!RSF_CK(pG->room_no, RSF_ITEM_CLEAR)) {
        RSF_ON(pG->room_no, RSF_ITEM_CLEAR);
        memset(pG->save_item, 0, sizeof(pG->save_item));
    }
    if (!RSF_CK(pG->room_no, RSF_ASHLEY)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)ashleyTask, NULL, 1);
        pWork->se_wait = (u8)(Rnd() % 60);
    }
    if (!RSF_CK(pG->room_no, RSF_FOUND)) {
        SceAtDataSet_exec(15, SCE_LEVEL_ANY, 0, (void*)emSetTask, NULL, 1);
    }
    if (RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        SmdGetObjPtr(0x42)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x42)->pos.y += 3000.0f;
        SceAtSetEnable(8, false);
        SmdGetObjPtr(0x3C)->ang.y = pWork->mirror_ang[0] = mirror0_ang[1];
        SmdGetObjPtr(0x3D)->ang.y = pWork->mirror_ang[1] = mirror1_ang[2];
        RMF_ON(RMF_LASER1);
        pWork->count = 1;
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(6, false);
        SceAtSetEnable(7, false);
    } else {
        pWork->mirror_ang[0] = mirror0_ang[0];
        pWork->mirror_ang[1] = 0.85f;
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)mirror0Task, NULL, 1);
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)mirror1Task, NULL, 1);
        if (RSF_CK(pG->room_no, RSF_LASER)) {
            SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)mirror0MesTask, NULL, 1);
            SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)mirror1MesTask, NULL, 1);
            SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)laserMesTask, NULL, 1);
        } else {
            SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)laserTask, NULL, 1);
        }
    }
    if (RSF_CK(pG->room_no, RSF_LASER)) {
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 9, 1, 0, NULL, NULL);
    }
    pWork->light_pos = light_start;
    setLight(SmdGetObjPtr(0x37), light_start, SmdGetObjPtr(0x36));
    if (!RSF_CK(pG->room_no, RSF_JUMP)) {
        SceAtDataSet_exec(13, SCE_LEVEL_ANY, 0, (void*)jumpTask, NULL, 1);
        SceAtDataSet_exec(14, SCE_LEVEL_ANY, 0, (void*)jumpTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceAtDataSet_exec(16, SCE_LEVEL_ANY, 0, (void*)emSetTask2, NULL, 1);
    } else {
        cEmWrap em[2];

        em[0].setEm(3, -1, true, true, true);
        em[1].setEm(4, -1, true, true, true);
        if (pG->room_no_old == 0x301) {
            EM_LIST* list;
            Vec pos;
            float ang;

            list = &pG->em_list[0x65];
            pos.x = list->pos_x * 10.0f;
            pos.y = list->pos_y * 10.0f;
            pos.z = list->pos_z * 10.0f;
            ang = list->ang_y * 360 / 32768;
            em[0].setPos(pos);
            em[0].setAng(0.0f, ang, 0.0f);
            list = &pG->em_list[0x55];
            pos.x = list->pos_x * 10.0f;
            pos.y = list->pos_y * 10.0f;
            pos.z = list->pos_z * 10.0f;
            ang = list->ang_y * 360 / 32768;
            em[1].setPos(pos);
            em[1].setAng(0.0f, ang, 0.0f);
        }
    }
    readAshley();
}

/* The searchlight wanders between these places, two movements on top of each other. */
static Vec light_pos0a = { -17458.0f, -18000.0f, -8171.0f };
static Vec light_pos0b = { -30199.0f, -18000.0f, -14034.0f };
static float light_speed0 = 0.007f;
static Vec light_pos1a = { -26030.0f, -17612.0f, -9145.0f };
static Vec light_pos1b = { -12080.0f, -17612.0f, -11880.0f };
static float light_speed1 = 0.031f;
/* The part of the way that a mirror turns in a frame */
static float mirror_speed = 0.2f;
static float laser_len0 = 0.989f;
static float laser_len1 = 0.66f;

/* A mirror is right when it is nearer than this to its angle. */
#define MIRROR_LIMIT 0.0055f

void R300Main()
{
    if (SceCountEmAlive(0x10, 0x20) == 3 && pWork->rock && pG->pl_life > 0 && !pPL->dmg_info.isDamage()) {
        if (SQ_DIST_XZ(&pPL->pos, &pWork->rock->pos) < 6250000.0f) {
            RSF_ON(pG->room_no, RSF_ROCK);
            pWork->rock->em_flag |= 1;
        }
    }
    if (!RSF_CK(pG->room_no, RSF_LIGHT_BROKEN)) {
        if (pWork->light_hit->ckStatus() == 1) {
            pWork->light_hit->hp = 0;
            RSF_ON(pG->room_no, RSF_LIGHT_BROKEN);
            EffectEspDelete(1, 2, NULL, NULL);
            EffectEspgenDelete(1, 2, NULL);
            EffectEfmDelete(1, 2, NULL);
            EstSet(NULL, 0xFFFFFFFF, &SmdGetObjPtr(0x37)->pos, &SmdGetObjPtr(0x37)->ang, 1, 7, 1, 0, NULL, NULL);
            LightMgr.offKind(1);
            SndCall(6, 8, &SmdGetObjPtr(0x37)->pos, 0, 0, NULL);
        }
        Vec pos;
        if (!RSF_CK(pG->room_no, RSF_FOUND)) {
            pWork->light_ang[0] += light_speed0;
            pWork->light_ang[0] = LIMIT_ANGLE(pWork->light_ang[0]);
            float rate = SINF(pWork->light_ang[0]) * 0.5f + 0.5f;
            Vec a;
            Vec b;
            Vec add;
            Vec center;
            PSVECScale(&light_pos0a, &a, rate);
            PSVECScale(&light_pos0b, &b, 1.0f - rate);
            PSVECAdd(&a, &b, &pos);
            pWork->light_ang[1] += light_speed1;
            pWork->light_ang[1] = LIMIT_ANGLE(pWork->light_ang[1]);
            rate = SINF(pWork->light_ang[1]) * 0.5f + 0.5f;
            PSVECScale(&light_pos1a, &a, rate);
            PSVECScale(&light_pos1b, &b, 1.0f - rate);
            PSVECAdd(&a, &b, &add);
            PSVECAdd(&light_pos1a, &light_pos1b, &center);
            PSVECScale(&center, &center, 0.5f);
            PSVECSubtract(&add, &center, &add);
            PSVECAdd(&pos, &add, &pos);
        } else if (Flg_ck(pG->loop_flag, 0)) {
            pos = pPL->pos;
            pos.y += 0.0f;
        } else {
            pos = pWork->light_pos;
        }
        Vec move;
        PSVECSubtract(&pos, &pWork->light_pos, &move);
        PSVECScale(&move, &move, 0.035f);
        PSVECAdd(&pWork->light_pos, &move, &pWork->light_pos);
        setLight(SmdGetObjPtr(0x37), pWork->light_pos, SmdGetObjPtr(0x36));
    }
    if (!RSF_CK(pG->room_no, RSF_ASHLEY)) {
        if (Flg_ck(pG->loop_flag, 1)) {
            pWork->se_wait--;
            if (pWork->se_wait < 0) {
                pWork->se_wait = (u8)(Rnd() % 180) + 90;
                SndCall(6, 0x19, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
            }
        }
    }
    if (Flg_ck(pG->loop_flag, 2)) {
        if (!RMF_CK(RMF_HIDE)) {
            RMF_ON(RMF_HIDE);
            SmdSetTrans(0x13, 0);
            SmdSetTrans(0x15, 0);
            SmdSetTrans(0x16, 0);
            SmdSetTrans(0x1A, 0);
        }
    } else {
        if (RMF_CK(RMF_HIDE)) {
            RMF_OFF(RMF_HIDE);
            SmdSetTrans(0x13, 1);
            SmdSetTrans(0x15, 1);
            SmdSetTrans(0x16, 1);
            SmdSetTrans(0x1A, 1);
        }
    }
    pWork->ship_ang[0] += 0.05f;
    pWork->ship_ang[1] += 0.035f;
    pWork->ship_ang[2] += 0.065f;
    pWork->ship_ang[0] = LIMIT_ANGLE(pWork->ship_ang[0]);
    pWork->ship_ang[1] = LIMIT_ANGLE(pWork->ship_ang[1]);
    pWork->ship_ang[2] = LIMIT_ANGLE(pWork->ship_ang[2]);
    pWork->ship->pos.y = SINF(pWork->ship_ang[0]) * 100.0f + -20000.0f;
    pWork->ship->ang.x = SINF(pWork->ship_ang[1]) * 0.05f;
    pWork->ship->ang.z = COSF(pWork->ship_ang[2]) * 0.01f;
    cObj* mirror = SmdGetObjPtr(0x3C);
    mirror->be_flag |= BE_MOVE;
    float ang = Muku2(mirror->ang.y, pWork->mirror_ang[0], 0.25f) + mirror->ang.y;
    mirror->ang.y = (ang - mirror->ang.y) * mirror_speed + mirror->ang.y;
    mirror = SmdGetObjPtr(0x3D);
    mirror->be_flag |= BE_MOVE;
    ang = Muku2(mirror->ang.y, pWork->mirror_ang[1], 0.25f) + mirror->ang.y;
    mirror->ang.y = (ang - mirror->ang.y) * mirror_speed + mirror->ang.y;
    RMF_OFF(RMF_LASER0);
    if (RSF_CK(pG->room_no, RSF_LASER)) {
        drawLaser(laser_pos[0], laser_pos[1], 0xFF, 0, 0, 0x80, 192000.0f, 0);
        float diff = fabsf(SmdGetObjPtr(0x3D)->ang.y - mirror1_ang[2]);
        Vec normal;
        Vec dir;
        Vec add;
        normal.y = 0.0f;
        normal.x = SINF(SmdGetObjPtr(0x3D)->ang.y);
        normal.z = COSF(SmdGetObjPtr(0x3D)->ang.y);
        PSVECSubtract(&laser_pos[1], &laser_pos[0], &dir);
        PSVECScale(&normal, &add, PSVECDotProduct(&normal, &dir) * -2.0f);
        PSVECAdd(&dir, &add, &dir);
        if (diff < MIRROR_LIMIT) {
            PSVECScale(&dir, &dir, laser_len0);
        } else {
            PSVECScale(&dir, &dir, laser_len0 * 3.0f);
        }
        PSVECAdd(&dir, &laser_pos[1], &pWork->laser_pos[0]);
        drawLaser(laser_pos[1], pWork->laser_pos[0], 0xFF, 0, 0, 0x80, 128000.0f, 1);
        RMF_ON(RMF_LASER0);
        if (diff < MIRROR_LIMIT) {
            if (!RMF_CK(RMF_LASER1)) {
                SndCall(6, 0x12, &SmdGetObjPtr(0x3C)->pos, 0, 0, NULL);
            }
            RMF_ON(RMF_LASER1);
            diff = fabsf(SmdGetObjPtr(0x3C)->ang.y - mirror0_ang[1]);
            normal.y = 0.0f;
            normal.x = SINF(SmdGetObjPtr(0x3C)->ang.y);
            normal.z = COSF(SmdGetObjPtr(0x3C)->ang.y);
            PSVECSubtract(&pWork->laser_pos[0], &laser_pos[1], &dir);
            PSVECScale(&normal, &add, PSVECDotProduct(&normal, &dir) * -2.0f);
            PSVECAdd(&dir, &add, &dir);
            if (diff < MIRROR_LIMIT) {
                PSVECScale(&dir, &dir, laser_len1);
            } else {
                PSVECScale(&dir, &dir, laser_len1 * 3.0f);
            }
            PSVECAdd(&dir, &pWork->laser_pos[0], &pWork->laser_pos[1]);
            drawLaser(pWork->laser_pos[0], pWork->laser_pos[1], 0xFF, 0, 0, 0x80, 64000.0f, 1);
            if (diff < MIRROR_LIMIT) {
                float diff0 = Muku2(SmdGetObjPtr(0x3C)->ang.y, pWork->mirror_ang[0], 0.25f);
                float diff1 = Muku2(SmdGetObjPtr(0x3D)->ang.y, pWork->mirror_ang[1], 0.25f);
                if (fabsf(diff0) < MIRROR_LIMIT && fabsf(diff1) < MIRROR_LIMIT) {
                    pWork->mirror_ang[0] = mirror0_ang[1];
                    pWork->mirror_ang[1] = mirror1_ang[2];
                    pWork->count++;
                    if (pWork->count >= 25) {
                        if (!RMF_CK(RMF_DOOR_OPEN)) {
                            RMF_ON(RMF_DOOR_OPEN);
                        }
                    }
                } else {
                    pWork->count = 0;
                }
            } else {
                RMF_OFF(RMF_DOOR_OPEN);
            }
        } else {
            RMF_OFF(RMF_LASER1);
            RMF_OFF(RMF_DOOR_OPEN);
        }
    }
    if (RMF_CK(RMF_LASER1)) {
        if (!RMF_CK(RMF_LASER_EFFECT)) {
            RMF_ON(RMF_LASER_EFFECT);
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 10, 1, 3, NULL, NULL);
        }
    } else {
        if (RMF_CK(RMF_LASER_EFFECT)) {
            RMF_OFF(RMF_LASER_EFFECT);
            EffectEspDelete(1, 3, NULL, NULL);
            EffectEspgenDelete(1, 3, NULL);
            EffectEfmDelete(1, 3, NULL);
        }
    }
}

/* The first visit: the event of the arrival */
static void startTask()
{
    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(1);
    EvtMgr.EvtReadMram("event/evd/r300s00.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
    STA_ON(STATUS_FLAG_34);
    SceSleep(1);
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r300s00.evd", 0, 0);
    EvtMgr.EvtPosSet(38112.4f, -100000.0f, -41599.2f, -1.95251f);
    FadeIn(2, 60);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_34);
    Vec pos = { 28550.0f, -17000.0f, -40370.0f };
    Vec ang = { 0.0f, -2.23f, 0.0f };
    pPL->setPos(pos);
    pPL->setAng(ang);
    CamCtrl.Comeback(0);
    OpeSetOpenTerm((OpeMdtNo)0x13, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    SndRoomStrStart(1, 0, true);
    SndBgmTblSet(0x300, 3);
    SceExit();
}

static void evtFunc(Event* evt)
{
    if (evt->func_no == EVT_FUNC_MOVE && evt->cut == 13 && evt->frame == 82) {
        FadeOut(2, 60);
    }
}

static void nextEmTask()
{
    for (;;) {
        u32 num = SceCountEmAlive(0x10, 0x20);
        if (num < 8) {
            setNextEm();
        }
        SceSleep(1);
    }
}

static void endFound()
{
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    pPL->setNoSuspend(0);
    cEmWrap em0;
    cEmWrap em1;
    cEmWrap em2;
    em0.setEm(0x49, -1, true, true, true);
    em1.setEm(0x4A, -1, true, true, true);
    em2.setEm(5, -1, true, true, true);
    em0.setNoSuspend(false);
    em1.setNoSuspend(false);
    em2.setNoSuspend(false);
    em0.setGoto(&pPL->pos, 12);
    em1.setGoto(&pPL->pos, 12);
    em2.setGoto(&pPL->pos, 12);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The searchlight finds the player. */
static void foundTask()
{
    SceExec(SCE_TASK_ANY, (void*)sirenTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SndRoomStrStop(3);
    SndBgmTblSet(0x300, 1);
    SndRoomStrStart(1, 0, true);
    RMF_ON(RMF_BGM);
    SceSleep(15);
    RSF_ON(pG->room_no, RSF_FOUND);
    SmdGetObjPtr(0)->type = 0;
    pPL->setPos(-19430.0f, -18000.0f, -7920.0f);
    pPL->setAng(0.0f, -3.04f, 0.0f);
    pWork->light_pos.x = -27548.0f;
    pWork->light_pos.y = -18000.0f;
    pWork->light_pos.z = -10660.0f;
    SceEventStart(false);
    SceSetEventCancel(true, (void*)endFound, NULL, -1, true);
    CamCtrl.CutCall(9);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 12, 1, 4, NULL, NULL);
    pPL->setNoSuspend(1);
    CamCtrl.CutCall(24);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 49), 10, 0, 1, 0);
    SceSleep((u32)MotionGetMaxFrame(&pPL->motion));
    pPL->setNoSuspend(0);
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    cEmWrap em0;
    cEmWrap em1;
    cEmWrap em2;
    em0.setEm(0x49, -1, true, true, true);
    em1.setEm(0x4A, -1, true, true, true);
    em2.setEm(5, -1, true, true, true);
    em0.setNoSuspend(true);
    em1.setNoSuspend(true);
    em2.setNoSuspend(true);
    Vec pos = { -26388.0f, -18000.0f, -15860.0f };
    em0.setGoto(&pos, 12);
    em1.setGoto(&pos, 12);
    em0.setFindPL();
    em1.setFindPL();
    em2.setFindPL();
    CamCtrl.CutCall(10);
    SceSleep(15);
    SndCall(8, 0x1A, &em2.getPtr()->pos, em2.getPtr()->id, 0, em2.getPtr());
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endFound();
}

static void emSetTask()
{
    setEm(0, -1, true, true, true);
    setEm(1, -1, true, true, true);
    setEm(2, -1, true, true, true);
    setEm(7, -1, true, true, true);
    setEm(11, -1, true, true, true);
    if (!RSF_CK(pG->room_no, RSF_LIGHT_BROKEN)) {
        SceExec(SCE_TASK_ANY, (void*)foundTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExit();
}

/* Ashley lies on the shoulder of the one who carries her. */
static void moveAshley(cEm* em)
{
    Vec ofs;

    ofs.x = -176.17f;
    ofs.y = 0.0f;
    ofs.z = 40.95f;
    PSMTXMultVec(em->mat, &ofs, &pWork->ashley->pos);
    pWork->ashley->ang.y = em->ang.y + PI;
    pWork->ashley->ang.y = LIMIT_ANGLE(pWork->ashley->ang.y);
}

static void endAshley()
{
    if (!RMF_CK(RMF_STREAM)) {
        SndStrReq(pWork->stream, 8, 0, 0);
    }
    pWork->ashley_em.destroy();
    ObjMgr.destroy(pWork->ashley);
    SndStop(pWork->door_se[0], 0);
    SndStop(pWork->door_se[1], 0);
    SmdGetObjPtr(0x42)->pos.y = pWork->door_y;
    SceAtSetEnable(8, true);
    RSF_ON(pG->room_no, RSF_ASHLEY);
    pPL->setNoSuspend(0);
    SPF_OFF(STOP_FLAG_03);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* Ashley is carried through the door, and it closes. */
static void ashleyTask()
{
    SceEventStart(true);
    pWork->stream = SndStrReq(0, 0x39, 0x80000003, 0, 0, 0.0f);
    pPL->setNoSuspend(1);
    SPF_ON(STOP_FLAG_03);
    SmdGetObjPtr(0x42)->be_flag |= BE_MOVE;
    pWork->door_y = SmdGetObjPtr(0x42)->pos.y;
    SmdGetObjPtr(0x42)->pos.y += 3000.0f;
    SceAtSetEnable(8, false);
    setAshley();
    pWork->ashley_em.setEm(0x27, -1, true, true, true);
    SceSetEventCancel(true, (void*)endAshley, NULL, -1, true);
    if (pWork->ashley_em.getPtr()) {
        pWork->ashley_em.setNoSuspend(true);
        CamCtrl.CutCall(21);
        u32 time = 0;
        while (!CamCtrl.IsMotionEnd()) {
            moveAshley(pWork->ashley_em.getPtr());
            time++;
            if (time == 150) {
                pWork->door_se[0] = SndCall(6, 0xD, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
            }
            if (time > 150) {
                if (time < 195) {
                    SmdGetObjPtr(0x42)->pos.y -= 3000.0f / 45.0f;
                }
                moveAshley(pWork->ashley_em.getPtr());
            }
            if (time == 12) {
                pWork->door_se[1] = SndCall(6, 0xF, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
            }
            if (time == 122) {
                SndCall(6, 0x10, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
            }
            if (time == 137) {
                SndCall(6, 0x10, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
            }
            SceSleep(1);
        }
    }
    RMF_ON(RMF_STREAM);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endAshley();
}

static void sirenTask()
{
    u32 count = 0;

    while (count < 1) {
        count++;
        Vec pos = { -9506.0f, -1238.0f, -25208.0f };

        SndCall(6, 6, &pos, 0, 0, NULL);
        SceSleep(360);
    }
    SceExit();
}

/* Turns the searchlight to a place, and its base with it. */
static void setLight(cObj* light, Vec pos, cObj* base)
{
    Vec dir;
    Vec ang;
    Mtx mtx;

    PSVECSubtract(&light->pos, &pos, &dir);
    light->be_flag |= BE_MOVE;
    base->be_flag |= BE_MOVE;
    float dist = SQRTF(dir.x * dir.x + dir.z * dir.z);
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(dir.x, dir.z) - PI / 2;
    ang.z = PI / 2 - Vu0Atan2f(dist, dir.y);
    RotMatrixZXY(mtx, ang);
    Matrix2AxisAngle(mtx, ang);
    light->ang = ang;
    ang.x = 0.0f;
    ang.y = Vu0Atan2f(dir.x, dir.z) - PI / 2;
    ang.z = 0.0f;
    RotMatrixZXY(mtx, ang);
    Matrix2AxisAngle(mtx, ang);
    base->ang = ang;
}

/* The player turns the second mirror; the camera stands behind it and turns with it. */
static void mirror0Task()
{
    SceEventStart(true);
    CamCtrl.CutCall(17);
    SceSleep(1);
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() == 1) {
        CamCtrl.CutCall(13);
        SceSleep(1);
        pWork->count = 0;
        RMF_OFF(RMF_DOOR_OPEN);
        pWork->camera = pG->camera;
        for (;;) {
            ActBtn.set((ACTION_TYPE)0x42, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)11, ACTION_FUNC_TYPE_CALL, NULL);
            SPF_OFF(STOP_FLAG_17);
            if (pWork->count == 0) {
                if (Key.trg & 0x40000000) {
                    break;
                }
                if (Key.on & 0x8000000) {
                    pWork->mirror_ang[0] += RAD(0.3f);
                }
                if (Key.on & 0x4000000) {
                    pWork->mirror_ang[0] -= RAD(0.3f);
                }
            }
            if (pWork->count == 1) {
                SndCall(6, 0x12, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
            }
            if (RMF_CK(RMF_DOOR_OPEN)) {
                SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
                break;
            }
            if (pWork->mirror_ang[0] > 3.92f) {
                pWork->mirror_ang[0] = 3.92f;
            }
            if (pWork->mirror_ang[0] < 2.59f) {
                pWork->mirror_ang[0] = 2.59f;
            }
            CAMERA* cam = &pWork->camera;
            Vec pos = { -20664.0f, -10229.0f, -19603.0f };
            Mtx mtx;
            Vec dir;
            dir.x = cam->target.x - pos.x;
            dir.y = 0.0f;
            dir.z = cam->target.z - pos.z;
            float len = PSVECMag(&dir);
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = len;
            if (RMF_CK(RMF_LASER1)) {
                float ang = Vu0Atan2f(pWork->laser_pos[1].x - pWork->laser_pos[0].x, pWork->laser_pos[1].z - pWork->laser_pos[0].z);
                ang += Muku2(ang, SmdGetObjPtr(0x3C)->ang.y, PI) * 0.3f;
                PSMTXRotRad(mtx, 'y', ang);
            } else {
                PSMTXRotRad(mtx, 'y', SmdGetObjPtr(0x3C)->ang.y);
            }
            PSMTXMultVecSR(mtx, &dir, &dir);
            dir.y = cam->target.y - pos.y;
            PSVECAdd(&dir, &pos, &cam->target);
            dir.x = cam->pos.x - pos.x;
            dir.y = 0.0f;
            dir.z = cam->pos.z - pos.z;
            len = PSVECMag(&dir);
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = len;
            if (RMF_CK(RMF_LASER1)) {
                float ang = Vu0Atan2f(pWork->laser_pos[1].x - pWork->laser_pos[0].x, pWork->laser_pos[1].z - pWork->laser_pos[0].z);
                ang += Muku2(ang, SmdGetObjPtr(0x3C)->ang.y, PI) * 0.3f;
                PSMTXRotRad(mtx, 'y', ang);
            } else {
                PSMTXRotRad(mtx, 'y', SmdGetObjPtr(0x3C)->ang.y);
            }
            PSMTXMultVecSR(mtx, &dir, &dir);
            dir.x = -dir.x;
            dir.y = cam->pos.y - pos.y;
            dir.z = -dir.z;
            PSVECAdd(&dir, &pos, &cam->pos);
            pWork->camera.roll = 0.0f;
            CameraSetOrientationRoll(&pWork->camera);
            CamCtrl.SetExtraCamera(&pWork->camera);
            SceSleep(1);
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The player turns the first mirror; the camera stands behind it and turns with it. */
static void mirror1Task()
{
    SceEventStart(true);
    CamCtrl.CutCall(18);
    SceSleep(1);
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() == 1) {
        CamCtrl.CutCall(12);
        SceSleep(1);
        pWork->count = 0;
        RMF_OFF(RMF_DOOR_OPEN);
        pWork->camera = pG->camera;
        for (;;) {
            ActBtn.set((ACTION_TYPE)0x42, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)11, ACTION_FUNC_TYPE_CALL, NULL);
            SPF_OFF(STOP_FLAG_17);
            if (pWork->count == 0) {
                if (Key.trg & 0x40000000) {
                    break;
                }
                if (Key.on & 0x8000000) {
                    pWork->mirror_ang[1] += RAD(0.3f);
                }
                if (Key.on & 0x4000000) {
                    pWork->mirror_ang[1] -= RAD(0.3f);
                }
            }
            if (pWork->count == 1) {
                SndCall(6, 0x12, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
            }
            if (RMF_CK(RMF_DOOR_OPEN)) {
                SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
                break;
            }
            if (pWork->mirror_ang[1] > 1.26f) {
                pWork->mirror_ang[1] = 1.26f;
            }
            if (pWork->mirror_ang[1] < 0.67f) {
                pWork->mirror_ang[1] = 0.67f;
            }
            CAMERA* cam = &pWork->camera;
            Vec pos = { -33306.0f, -10229.0f, -40392.0f };
            Mtx mtx;
            Vec dir;
            dir.x = cam->target.x - pos.x;
            dir.y = 0.0f;
            dir.z = cam->target.z - pos.z;
            float len = PSVECMag(&dir);
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = len;
            if (RMF_CK(RMF_LASER0)) {
                float ang = Vu0Atan2f(pWork->laser_pos[0].x - laser_pos[1].x, pWork->laser_pos[0].z - laser_pos[1].z);
                ang += Muku2(ang, SmdGetObjPtr(0x3D)->ang.y, PI) * 0.3f;
                PSMTXRotRad(mtx, 'y', ang);
            } else {
                PSMTXRotRad(mtx, 'y', SmdGetObjPtr(0x3D)->ang.y);
            }
            PSMTXMultVecSR(mtx, &dir, &dir);
            dir.y = cam->target.y - pos.y;
            PSVECAdd(&dir, &pos, &cam->target);
            dir.x = cam->pos.x - pos.x;
            dir.y = 0.0f;
            dir.z = cam->pos.z - pos.z;
            len = PSVECMag(&dir);
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = len;
            if (RMF_CK(RMF_LASER0)) {
                float ang = Vu0Atan2f(pWork->laser_pos[0].x - laser_pos[1].x, pWork->laser_pos[0].z - laser_pos[1].z);
                ang += Muku2(ang, SmdGetObjPtr(0x3D)->ang.y, PI) * 0.3f;
                PSMTXRotRad(mtx, 'y', ang);
            } else {
                PSMTXRotRad(mtx, 'y', SmdGetObjPtr(0x3D)->ang.y);
            }
            PSMTXMultVecSR(mtx, &dir, &dir);
            dir.x = -dir.x;
            dir.y = cam->pos.y - pos.y;
            dir.z = -dir.z;
            PSVECAdd(&dir, &pos, &cam->pos);
            pWork->camera.roll = 0.0f;
            CameraSetOrientationRoll(&pWork->camera);
            CamCtrl.SetExtraCamera(&pWork->camera);
            SceSleep(1);
        }
        if (RMF_CK(RMF_LASER1)) {
            pWork->mirror_ang[1] = mirror1_ang[2];
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void endDoor()
{
    Flg_on(pG->door_flag, 90);
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    SmdGetObjPtr(0x42)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x42)->pos.y = -8825.0f;
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    SCF_ON(SCENARIO_FLAG_49);
    SceAtSetEnable(8, false);
    SceAtSetEnable(6, false);
    SceAtSetEnable(7, false);
    SceAtSetEnable(9, false);
    SceAtSetEnable(10, false);
    SceAtSetEnable(12, false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    RMF_OFF(RMF_BGM);
    if (SceCountEmAlive(0x10, 0x20) == 0) {
        setEm(0x45, -1, true, true, true);
        setEm(0x39, -1, true, true, true);
        setEm(0x41, -1, true, true, true);
        setEm(0x42, -1, true, true, true);
    }
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* The beam opens the door. */
static void doorTask()
{
    if (RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        SceExit();
    }
    SceEventStart(true);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 11, 1, 4, NULL, NULL);
    SceSetEventCancel(true, (void*)endDoor, NULL, -1, true);
    CamCtrl.CutCall(14);
    SceSleep(1);
    SceSleep(20);
    SceSleep(40);
    SmdGetObjPtr(0x42)->be_flag |= BE_MOVE;
    SndCall(6, 0xD, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
    for (u32 i = 0; i < 45; i++) {
        SmdGetObjPtr(0x42)->pos.y += 3000.0f / 45.0f;
        SceSleep(1);
    }
    SceSleep(35);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endDoor();
}

/* The beam: three sprites from one place to the other, or to the first wall. */
static void drawLaser(Vec from, Vec to, u8 r, u8 g, u8 b, u8 a, float len, u32 no)
{
    Vec hit;
    Vec speed;
    cEsp* esp;
    u32 i;

    if (EatMgr.hitCheck(from, to, &hit, NULL, 0, 0)) {
        to = hit;
    }
    for (i = 0; i < 3; i++) {
        if (EspEstSetSelect(1, 8, i, &esp, 1)) {
            ((cEsp01*)esp)->work.pos = from;
            esp->pos = from;
            PSVECSubtract(&to, &from, &speed);
            esp->speed = speed;
            esp->r = r * esp->r;
            esp->g = g * esp->g;
            esp->b = b * esp->b;
            esp->a = a * esp->a;
            esp->r *= 1.0f / 255.0f;
            esp->g *= 1.0f / 255.0f;
            esp->b *= 1.0f / 255.0f;
            esp->a *= 1.0f / 255.0f;
            esp->flag2 |= 0x40;
        }
    }
}

static void endLaser()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)mirror0MesTask, NULL, 1);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)mirror1MesTask, NULL, 1);
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)laserMesTask, NULL, 1);
    SceAtSetEnable(11, false);
    SceExit();
}

/* The player switches the laser on. */
static void laserTask()
{
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 9, 1, 0, NULL, NULL);
    SceEventStart(true);
    RSF_ON(pG->room_no, RSF_LASER);
    SndCall(6, 0x11, &SmdGetObjPtr(0x42)->pos, 0, 0, NULL);
    SceSetEventCancel(true, (void*)endLaser, NULL, -1, true);
    CamCtrl.CutCall(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(16);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endLaser();
}

static void mirror0MesTask()
{
    SceEventStart(true);
    CamCtrl.CutCall(19);
    SceSleep(1);
    SceMesSet(1, 0, 1, 100, mesBottom());
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void mirror1MesTask()
{
    SceEventStart(true);
    CamCtrl.CutCall(20);
    SceSleep(1);
    SceMesSet(2, 0, 1, 100, mesBottom());
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void laserMesTask()
{
    SceMesSet(3, 0, 1, 100, mesBottom());
    SceExit();
}

static void endJump()
{
    pWork->jump_em.destroy();
    pWork->jump_em2.setEm(0xBF, -1, true, true, true);
    pWork->jump_em2.setFindPL();
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    pPL->setPos(pWork->pl_pos);
    SceExec(SCE_TASK_ANY, (void*)nextEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* An enemy jumps down in front of the player. */
static void jumpTask()
{
    if (RSF_CK(pG->room_no, RSF_JUMP)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_JUMP);
    SceAtSetEnable(13, false);
    SceAtSetEnable(14, false);
    if (!RSF_CK(pG->room_no, RSF_BGM)) {
        SndRoomStrStop(3);
        SndBgmTblSet(0x300, 1);
        SndRoomStrStart(1, 0, true);
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceEventStart(true);
    STA_ON(STATUS_FLAG_46);
    Vec pos = { -28500.0f, -14200.0f, -24783.0f };
    pWork->jump_em.setEm(0x4B, -1, true, true, true);
    ((cEm10*)pWork->jump_em.getPtr())->setEvtMotion(DataAdr(pG->room_data, 51), DataAdr(pG->room_data, 52), 0, 0);
    pWork->jump_em.setNoSuspend(true);
    pWork->jump_em.setFindPL();
    pWork->pl_pos = pPL->pos;
    pPL->setPos(-28074.0f, -18000.0f, -14061.0f);
    CamCtrl.CutCall(22);
    SceSetEventCancel(true, (void*)endJump, NULL, -1, true);
    SceSleep(10);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->jump_em.setPos(pos);
    {
        cEmWrap* em = &pWork->jump_em;
        Vec ang;

        ang.x = 0.0f;
        ang.y = 1.32f;
        ang.z = 0.0f;
        em->setAng(ang);
    }
    pWork->jump_em.setGoto(&pPL->pos, 11);
    for (u32 i = 0; i < 35; i++) {
        pWork->jump_em.getPtr()->move();
    }
    CamCtrl.CutCall(23);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endJump();
}

static void emSetTask2()
{
    setEm(3, -1, true, true, true);
    setEm(4, -1, true, true, true);
    RSF_ON(pG->room_no, RSF_EM_SET);
    SceExit();
}

/* Reads the model of Ashley, in the clothes she wears. */
static void readAshley()
{
    if (pG->sub_costume == 2) {
        pWork->ashley_data[0] = DC.setData("etc/ashley/pl1700.bin");
        pWork->ashley_data[1] = DC.setData("etc/ashley/pl1700.tpl");
        pWork->ashley_data[2] = DC.setData("etc/ashley/pl1701.bin");
        pWork->ashley_data[3] = DC.setData("etc/ashley/pl1701.tpl");
        pWork->ashley_data[4] = DC.setData("etc/ashley/pl17rh00.bin");
        pWork->ashley_data[5] = DC.setData("etc/ashley/pl17lh00.bin");
        pWork->ashley_data[6] = DC.setData("etc/ashley/pl17rh00.tpl");
    } else if (pG->sub_costume != 1) {
        pWork->ashley_data[0] = DC.setData("etc/ashley/pl0100.bin");
        pWork->ashley_data[1] = DC.setData("etc/ashley/pl0100.tpl");
        pWork->ashley_data[2] = DC.setData("etc/ashley/pl0101.bin");
        pWork->ashley_data[3] = DC.setData("etc/ashley/pl0101.tpl");
        pWork->ashley_data[4] = DC.setData("etc/ashley/pl01rh00.bin");
        pWork->ashley_data[5] = DC.setData("etc/ashley/pl01lh00.bin");
        pWork->ashley_data[6] = DC.setData("etc/ashley/pl01rh00.tpl");
    } else {
        pWork->ashley_data[0] = DC.setData("etc/ashley/pl0500.bin");
        pWork->ashley_data[1] = DC.setData("etc/ashley/pl0500.tpl");
        pWork->ashley_data[2] = DC.setData("etc/ashley/pl0501.bin");
        pWork->ashley_data[3] = DC.setData("etc/ashley/pl0501.tpl");
        pWork->ashley_data[4] = DC.setData("etc/ashley/pl05rh00.bin");
        pWork->ashley_data[5] = DC.setData("etc/ashley/pl05lh00.bin");
        pWork->ashley_data[6] = DC.setData("etc/ashley/pl05rh00.tpl");
    }
    pWork->ashley_data[0]->setCommand(DATA_COMMAND_LOAD_TO_MRAM, NULL, 1);
    pWork->ashley_data[1]->setCommand(DATA_COMMAND_LOAD_TO_MRAM, NULL, 1);
    pWork->ashley_data[2]->setCommand(DATA_COMMAND_LOAD_TO_MRAM, NULL, 1);
    pWork->ashley_data[3]->setCommand(DATA_COMMAND_LOAD_TO_MRAM, NULL, 1);
    pWork->ashley_data[4]->setCommand(DATA_COMMAND_LOAD_TO_MRAM, NULL, 1);
    pWork->ashley_data[5]->setCommand(DATA_COMMAND_LOAD_TO_MRAM, NULL, 1);
    pWork->ashley_data[6]->setCommand(DATA_COMMAND_LOAD_TO_MRAM, NULL, 1);
}

static void setAshley()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };
    cModelInfo* info;

    pWork->ashley = SetObjSmd(pWork->ashley_data[0]->addr, pWork->ashley_data[1]->addr, zero, zero, 0x10, true);
    MotionSetCore(pWork->ashley, &pWork->ashley->motion, (void*)DataAdr(pG->room_data, 48), NULL, 0, 5, 0);
    info = ModInfoMgr.create(pWork->ashley_data[2]->addr, pWork->ashley_data[3]->addr);
    if (info) {
        pWork->ashley->addModel(info);
    }
    info = ModInfoMgr.create(pWork->ashley_data[4]->addr, pWork->ashley_data[6]->addr);
    if (info) {
        pWork->ashley->addModel(info);
    }
    info = ModInfoMgr.create(pWork->ashley_data[5]->addr, pWork->ashley_data[6]->addr);
    if (info) {
        pWork->ashley->addModel(info);
    }
}

/* Music as long as somebody has seen the player */
static void bgmTask()
{
    int play = 0;

    RSF_ON(pG->room_no, RSF_BGM);
    for (;;) {
        if (SceCkFindPL(NULL) == 1 || RMF_CK(RMF_BGM)) {
            if (play == 0) {
                SndRoomStrStart(1, 0, true);
                play = 1;
            }
        } else if (play == 1) {
            SndRoomStrStop(3);
            play = 0;
        }
        SceSleep(1);
    }
}
