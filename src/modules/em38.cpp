#include "include_asm.h"
#include "global.h"
#include "vu0math.h"
#include "em38.h"
#include "act_btn.h"
#include "atari.h"
#include "ctrl14.h"
#include "dmg.h"
#include "cam_ctrl.h"
#include "ctrl11.h"
#include "eff_sys.h"
#include "em25.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_door.h"
#include "em_set.h"
#include "em_shield.h"
#include "em_window.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
#include "est.h"
#include "game.h"
#include "sub.h"
#include "math.h"
#include "item.h"
#include "light.h"
#include "motion.h"
#include "new.h"
#include "obj.h"
#include "pad.h"
#include "pen_cloth.h"
#include "pl_wep.h"
#include "obj00.h"
#include "obj_wep.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "sce_at.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"

/* The functions of this file in their order; Em38_R1_0B = the state r_no[1] 0x0B. */
void Em38Init(cEm* em);
static void Em38DamageCk(cEm38* em);
static void Em38_R0_Init(cEm38* em);
static void Em38_R0_Move(cEm38* em);
static void Em38_R1_ck_none(cEm38* em);
static void Em38_R1_00(cEm38* em);
static void Em38_R1_01(cEm38* em);
static void Em38_R1_02(cEm38* em);
static void Em38_R1_ck_03(cEm38* em);
static void Em38_R1_03(cEm38* em);
static void Em38_R1_04(cEm38* em);
static void Em38PlCatch_00(cPlayer* pl);
static void Em38_R1_05(cEm38* em);
static void Em38_R1_06(cEm38* em);
static void Em38_R1_07(cEm38* em);
static void Em38_R1_08(cEm38* em);
static void Em38_R1_09(cEm38* em);
static void Em38_R1_ck_0A(cEm38* em);
static void Em38_R1_0A(cEm38* em);
static void Em38_R1_ck_0B(cEm38* em);
static void Em38_R1_0B(cEm38* em);
static void Em38_R1_0C(cEm38* em);
static void Em38_R1_0D(cEm38* em);
static void Em38PlCatch_01(cPlayer* pl);
static void Em38_R1_0E(cEm38* em);
static void Em38_R1_0F(cEm38* em);
static void Em38_R1_10(cEm38* em);
static void Em38_R0_Damage(cEm38* em);
static void Em38_R1_Dm_00(cEm38* em);
static void Em38_R1_Dm_01(cEm38* em);
static void Em38_R0_Die(cEm38* em);
static void Em38_R1_Die_00(cEm38* em);
static void Em38_R1_Die_01(cEm38* em);
static void Em38RouteCk(cEm38* em);
static void Em38NeckMove(cEm38* em);
static void Em38PartnerCk(cEm38* em);
static void Em38HeadPosSet(cEm38* em);
static void Em38ParasiteCk(cEm38* em);
static void Em38ShellMove(cEm38* em);
static void Em38AimMotionSet(cEm38* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag);
static void Em38BloodSet(cEm38* em);
static void Em38YarareSet(cEm38* em);
static void Em38YarareSet2(cEm38* em);
static void Em38YarareSet3(cEm38* em);
static void Em38YarareSet4(cEm38* em);
static int Em38GetDamage(cEm38* em);
static bool Em38AtkHitCk(cEm38* em, u32 no, int parts);
static bool Em38AtkHitCk2(cEm38* em, u32 no, tagVec* pos, tagVec* old);
static void Em38PlDamage_00(cPlayer* pl);
static void Em38ActAvoid(cEm* e);
static void Em38PlAvoid_00(cPlayer* pl);
static void Em38PlAvoidCamera(cEm38* em);
static void Em38ActAvoid2(cEm* e);
static void Em38PlAvoid_01(cPlayer* pl);
static void Em38ActAvoid3(cEm* e);
static void Em38PlAvoid_02(cPlayer* pl);
static void Em38CoverInit(cEm38* em);
static void Em38CoverMove(cEm38* em);
static void Em38ObjSet(cEm38* em);
static void Em38ObjMove(cEm38* em);

typedef void (*Em38Func)(cEm38* em);

/* By r_no[0]. */
static Em38Func Em38_R0_tbl[] = {
    Em38_R0_Init, Em38_R0_Move, Em38_R0_Damage, Em38_R0_Die,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em38Func Em38_R1_tbl[] = {
    Em38_R1_ck_none, Em38_R1_00,
    Em38_R1_ck_none, Em38_R1_01,
    Em38_R1_ck_none, Em38_R1_02,
    Em38_R1_ck_03, Em38_R1_03,
    Em38_R1_ck_none, Em38_R1_04,
    Em38_R1_ck_none, Em38_R1_05,
    Em38_R1_ck_none, Em38_R1_06,
    Em38_R1_ck_none, Em38_R1_07,
    Em38_R1_ck_none, Em38_R1_08,
    Em38_R1_ck_none, Em38_R1_09,
    Em38_R1_ck_0A, Em38_R1_0A,
    Em38_R1_ck_0B, Em38_R1_0B,
    Em38_R1_ck_none, Em38_R1_0C,
    Em38_R1_ck_none, Em38_R1_0D,
    Em38_R1_ck_none, Em38_R1_0E,
    Em38_R1_ck_none, Em38_R1_0F,
    Em38_R1_ck_none, Em38_R1_10,
};

static Em38Func Em38_Dm_tbl[] = {
    Em38_R1_Dm_00, Em38_R1_Dm_01,
};

static Em38Func Em38_Die_tbl[] = {
    Em38_R1_Die_00, Em38_R1_Die_01,
};

/* Which part takes whose place when a motion is mirrored: none. */
static s16 Em38_parts_tbl[] = {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,
     16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

/* How hard it hits: with an arm, twice; bites; with the head. */
static ATK_INFO Em38_atk[] = {
    { 1000.0f, 8, 500, 0, 10 },
    { 1000.0f, 8, 0, 0, 10 },
    { 1000.0f, 8, 500, 0, 10 },
    { 1800.0f, 8, 9999, 0, 10 },
    { 1800.0f, 8, 800, 0, 10 },
};

extern "C" void _prolog()
{
    EmInitFunc = Em38Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em38Init(cEm* em)
{
    new (em) cEm38;
}

void Em38DamageCk(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    int damage;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == 0x19 || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
        return;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == 0x10) {
        em->dmg_info.time = 17;
    }
    if (em->field_0x11d == 3 && wk->body && wk->body->ckShellClose()) {
        return;
    }
    yarare = em->dmg_info.yarare;
    damage = Em38GetDamage(em);
    LifeDownSet2(em, damage, 0, 1);
    Em38BloodSet(em);
    if (em->field_0x11d == 0 && yarare->field_0x2e == 0x3B) {
        wk->face_damage += damage;
    }
    if (em->field_0x11d == 4) {
        for (u32 i = 0; i < 2; i++) {
            EM38_COVER* cover = &wk->cover[i];
            if (cover->em == NULL) {
                continue;
            }
            if (yarare->field_0x2e != cover->parts + 1 && yarare->field_0x2e != cover->parts + 2) {
                continue;
            }
            cover->life -= damage;
            if (cover->life > 0) {
                continue;
            }
            cover->life = 0;
            if (cover->step == 3 || cover->step == 5) {
                cover->step = 6;
                cover->em->hp = 1;
                return;
            }
        }
    }
    if (em->hp <= 1 && em->field_0x11d == 3) {
        EmSetDie(em);
        EmSetDieCnt(em);
        em->hp = 0;
        em->r_no[0] = 3;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        if (wk->body) {
            wk->body->hp = 0;
            wk->body->r_no[0] = 3;
            wk->body->r_no[1] = 0;
            wk->body->r_no[2] = 0;
            wk->body->r_no[3] = 0;
        }
        return;
    }
    if (wk->flag & 0x10) {
        return;
    }
    if (em->field_0x11d == 0) {
        if (yarare->field_0x2e == 0x3B) {
            if (!(wk->flag & 8) && wk->voice_wait == 0 && wk->head) {
                Ctrl11SetSeEm38(wk->ctrl11, wk->head, 0x2D);
                wk->voice_wait = 180;
            }
            if (wk->face_damage >= 200) {
                wk->face_damage = 0;
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
        } else if (!(wk->flag & 8) && wk->voice_wait == 0 && wk->head) {
            Ctrl11SetSeEm38(wk->ctrl11, wk->head, 0x2A);
            wk->voice_wait = 180;
        }
    }
    if (em->field_0x11d == 3) {
        if (wk->voice_wait == 0) {
            Ctrl11SetSeEm38(wk->ctrl11, em, 0x23);
        }
        em->r_no[0] = 2;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void cEm38::move()
{
    cEm38* em = this;
    EM38_WORK* wk = &em->wk;

    if (em->r_no[0] != 0) {
        Em38DamageCk(em);
    }
    wk->flag &= ~0x2BF;
    if (wk->parasite_wait) {
        wk->parasite_wait--;
    }
    if (wk->atk_wait) {
        wk->atk_wait--;
    }
    if (wk->voice_wait) {
        wk->voice_wait--;
    }
    if (pPL->pos.y > 1000.0f && pPL->pos.y < 3000.0f) {
        u8 rnd = Rnd() % 120;
        wk->atk_wait = rnd + 120;
    }
    Em38RouteCk(em);
    Em38_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    Em38PartnerCk(em);
    if (em->r_no[0] != 0) {
        Em38ShellMove(em);
    }
    Em38NeckMove(em);
    Em38CoverMove(em);
    em->partsWorldCalc();
    EmAtCheck(em);
    em->atari_info.move();
    SatMgr.check(em, 0);
    Em38ParasiteCk(em);
    if (em->field_0x11d == 0 && em->hp > 0) {
        if (wk->se_wait) {
            wk->se_wait--;
        } else {
            wk->se_wait = 60;
            SndCall(8, 0x14, &em->pos, em->id, 0, em);
        }
    }
    if (em->field_0x11d == 0 && wk->voice_wait2 && wk->head) {
        wk->voice_wait2--;
        if (wk->voice_wait2 == 0) {
            Ctrl11SetSeEm38(wk->ctrl11, wk->head, 0x2E);
            wk->voice_wait = 180;
        }
    }
    if (field_0x11d == 3) {
        if (STA_CK(STATUS_FLAG_25)) {
            light_info.flag = 0x80;
        } else {
            light_info.flag = 4;
        }
    }
    Em38ObjMove(em);
}

void Em38_R0_Init(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    switch (em->field_0x11d) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->field_0x480, 4), DataAdr(em->field_0x480, 8)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        wk->model = ModInfoMgr.create(DataAdr(em->field_0x480, 9), DataAdr(em->field_0x480, 10));
        if (wk->model) {
            em->addModel(wk->model);
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 8)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 2:
        if (em->modelInit(DataAdr(em->field_0x480, 5), DataAdr(em->field_0x480, 8)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 3:
        if (em->modelInit(DataAdr(em->field_0x480, 6), DataAdr(em->field_0x480, 8)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 4:
        if (em->modelInit(DataAdr(em->field_0x480, 7), DataAdr(em->field_0x480, 8)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        em->pos.x = 0.0f;
        em->pos.y = 0.0f;
        em->pos.z = 0.0f;
        em->ang.x = 0.0f;
        em->ang.y = 0.0f;
        em->ang.z = 0.0f;
        break;
    }
    em->be_flag |= 0x1000;
    em->field_0x314 = (s32)Em38_parts_tbl;
    switch (em->field_0x11d) {
    case 0:
    default:
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 4);
        break;
    case 1:
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 4);
        break;
    case 2:
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 4);
        break;
    case 3:
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 4);
        break;
    case 4:
        em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 4);
        break;
    }
    em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 3000.0f, 1, 0x2000, 10);
    em->state.setFlag(1);
    em->atari_info.off();
    switch (em->field_0x11d) {
    case 0:
    default:
        Em38YarareSet(em);
        break;
    case 1:
    case 2:
        Em38YarareSet2(em);
        break;
    case 3:
        Em38YarareSet3(em);
        break;
    case 4:
        Em38YarareSet4(em);
        break;
    }
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->field_0x480, 11), 0x2E, ESP_DATALOAD_FLG_0);
    wk->eff_kind = EspPullCoreKind();
    wk->eff_kind2 = EspPullCoreKind();
    if (em->field_0x11d == 0) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 4, 1, wk->eff_kind2, em, NULL);
    }
    wk->ctrl11 = GetCtrlCtrl11();
    wk->flag = 0;
    wk->neck_ang_x = 0.0f;
    wk->neck_ang_y = 0.0f;
    wk->parasite_wait = 240;
    wk->face_damage = 0;
    wk->atk_wait = 270;
    wk->shell_step = 6;
    wk->aim = 0.0f;
    wk->voice_wait2 = 10;
    Em38ObjSet(em);
    Em38CoverInit(em);
    switch (em->field_0x11d) {
    case 0:
    default:
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 12), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        break;
    case 1:
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 47), NULL, 0, 5, 0);
        em->hp = 200;
        MotionMove(em, NULL);
        break;
    case 2:
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 47), NULL, 0, 5, 0);
        em->hp = 200;
        MotionMove(em, NULL);
        break;
    case 3:
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0xE;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 41), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        break;
    case 4:
        em->r_no[0] = 1;
        em->r_no[1] = 0x10;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 80), NULL, 0, 5, 0);
        MotionMove(em, NULL);
        break;
    }
    Em38_R0_Move(em);
}

void Em38_R0_Move(cEm38* em)
{
    Em38_R1_tbl[em->r_no[1] * 2](em);
    Em38_R1_tbl[em->r_no[1] * 2 + 1](em);
}

void Em38_R1_ck_none(cEm38* em)
{
}

/* Sways from side to side, then attacks. */
void Em38_R1_00(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(4);
    float ang;
    float abs_ang;
    float aim;

    switch (em->r_no[2]) {
    case 0:
        wk->mot = EmMotion(em, 12);
        wk->mot2 = EmMotion(em, 14);
        wk->mot3 = EmMotion(em, 13);
        wk->mot_flag = 5;
        wk->aim_hokan = 0;
        wk->aim_frame = 0;
        wk->field_0x4 = 0;
        wk->count = (Rnd() & 1) + 2;
        em->r_no[2]++;
    case 1:
        ang = Muku(&parts->world, &pPL->pos, em->ang.y, PI);
        abs_ang = ABSF(ang);
        if (ang > RAD(40.0f)) {
            ang = RAD(40.0f);
        }
        if (ang < RAD(-40.0f)) {
            ang = RAD(-40.0f);
        }
        aim = ang * (255.0f / RAD(40.0f));
        wk->aim = wk->aim * 0.98f + aim * 0.02f;
        Em38AimMotionSet(em, wk->mot, wk->mot2, wk->mot3, NULL, NULL, NULL, wk->mot_flag);
        if (MotionMove(em, NULL)) {
            wk->field_0x4++;
            if (pG->rank < 2 && wk->field_0x4 < 2 && Rnd() % 10 >= 5) {
                break;
            }
            if (wk->atk_wait == 0 && ABSF(wk->aim - aim) < 10.0f && Rnd() % 10 >= 4 && abs_ang < RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->count) {
                wk->count--;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Lifts its head: down, waits, up again. */
void Em38_R1_01(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(4);
    float ang;
    float aim;

    switch (em->r_no[2]) {
    case 0:
        wk->mot = EmMotion(em, 32);
        wk->mot2 = EmMotion(em, 35);
        wk->mot3 = EmMotion(em, 34);
        wk->mot4 = EmMotion(em, 33);
        wk->mot_flag = 1;
        wk->aim_hokan = 30;
        wk->aim_frame = 0;
        if (wk->arm) {
            wk->arm->setAtkWait(120);
        }
        if (wk->arm2) {
            wk->arm2->setAtkWait(180);
        }
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x20;
        wk->aim *= 0.98f;
        Em38AimMotionSet(em, wk->mot, wk->mot2, wk->mot3, wk->mot4, NULL, NULL, wk->mot_flag);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->mot = EmMotion(em, 29);
        wk->mot2 = EmMotion(em, 31);
        wk->mot3 = EmMotion(em, 30);
        wk->mot_flag = 5;
        wk->aim_hokan = 0;
        wk->aim_frame = 0;
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x20;
        wk->aim *= 0.98f;
        Em38AimMotionSet(em, wk->mot, wk->mot2, wk->mot3, NULL, NULL, NULL, wk->mot_flag);
        if (MotionMove(em, NULL)) {
            if (wk->arm && wk->arm2 && (!wk->arm->ckIn() || !wk->arm2->ckIn())) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[2]++;
        }
        break;
    case 4:
        wk->mot = EmMotion(em, 36);
        wk->mot2 = EmMotion(em, 39);
        wk->mot3 = EmMotion(em, 38);
        wk->mot4 = EmMotion(em, 37);
        wk->mot_flag = 1;
        wk->aim_hokan = 0;
        wk->aim_frame = 0;
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x20;
        ang = Muku(&parts->world, &pPL->pos, em->ang.y, PI);
        if (ang > RAD(40.0f)) {
            ang = RAD(40.0f);
        }
        if (ang < RAD(-40.0f)) {
            ang = RAD(-40.0f);
        }
        aim = ang * (255.0f / RAD(40.0f));
        wk->aim = wk->aim * 0.98f + aim * 0.02f;
        Em38AimMotionSet(em, wk->mot, wk->mot2, wk->mot3, wk->mot4, NULL, NULL, wk->mot_flag);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Strikes with the head. */
void Em38_R1_02(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    em->getPartsPtr(4);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 30, 1, 0);
        if (wk->arm) {
            wk->arm->setAtkWait(210);
        }
        if (wk->arm2) {
            wk->arm2->setAtkWait(240);
        }
        wk->aim = 0.0f;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0xF, 1, wk->eff_kind, em, NULL);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            wk->aim = 0.0f;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em38AtkHitCk(em, 4, 0x17);
            Em38AtkHitCk(em, 4, 0x18);
            Em38AtkHitCk(em, 4, 0x19);
        }
        break;
    }
}

void Em38_R1_ck_03(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    if (wk->head == NULL) {
        return;
    }
    if (wk->head->hp <= 0) {
        return;
    }
    if (em->motion.field_0xcc & 1) {
        wk->hit = 0;
        Em38AtkHitCk(em, 3, 0x19);
        if (wk->hit) {
            VibSetData(DataAdr(pG->field_0x50, 7), 13, 1);
            Em38SetState(em, 1, 4);
            pPL->dmg_info.time = 30;
            em->dmg_info.time = 30;
            wk->head->dmg_info.time = 30;
            wk->head->dmg_info.flag = 0;
        }
    }
}

/* Bites. */
void Em38_R1_03(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    cParts* parts = em->getPartsPtr(4);
    float ang;
    float aim;

    switch (em->r_no[2]) {
    case 0:
        wk->mot = EmMotion(em, 15);
        wk->mot4 = EmMotion(em, 16);
        wk->mot2 = EmMotion(em, 18);
        wk->mot3 = EmMotion(em, 17);
        wk->mot_flag = 5;
        wk->aim_hokan = 30;
        wk->aim_frame = 0;
        if (wk->shell_step == 1 || wk->shell_step == 7) {
            wk->shell_step = 2;
            wk->shell_wait = 150;
        }
        wk->hit = 0;
        if (wk->head) {
            wk->head->setCritical();
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 6, 1, wk->eff_kind, em, NULL);
        wk->field_0x4 = 15;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x80;
        if (wk->field_0x4) {
            wk->field_0x4--;
            ang = Muku(&parts->world, &pPL->pos, em->ang.y, PI);
            if (ang > RAD(40.0f)) {
                ang = RAD(40.0f);
            }
            if (ang < RAD(-40.0f)) {
                ang = RAD(-40.0f);
            }
            aim = ang * (255.0f / RAD(40.0f));
            wk->aim = wk->aim * 0.995f + aim * 0.005f;
        }
        Em38AimMotionSet(em, wk->mot, wk->mot2, wk->mot3, wk->mot4, NULL, NULL, wk->mot_flag);
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            wk->atk_wait = 210;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Has the player in its mouth. */
void Em38_R1_04(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    em->dmg_info.time = 30;
    if (wk->head) {
        wk->head->dmg_info.time = 30;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 28), NULL, 0, 1, 0);
        PlSetFace(1);
        SetPlDamage(em, Em38PlCatch_00);
        wk->aim = 0.0f;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 8, 0, 0, em, NULL);
        SndCall(8, 0x21, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

void Em38PlCatch_00(cPlayer* pl)
{
    Vec pos;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        pos.x = -106.0f;
        pos.y = -5817.0f;
        pos.z = 13351.18f;
        PSMTXMultVec(pl->field_0x490->field_0x10, &pos, &pl->pos);
        pl->ang.y = pl->field_0x490->ang.y + PI;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 70), NULL, 0, 1, 0);
        pG->pl_life = 0;
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

/* An arm: stands and chooses its attack. */
void Em38_R1_05(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 47), NULL, 30, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 47), NULL, 30, 0x45, 0);
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->body && wk->body->hp <= 0) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->hp <= 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->atk_wait) {
            break;
        }
        if (pPL->pos.y > 2000.0f) {
            if (wk->body) {
                if (wk->body->ckHeadUp()) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (Rnd() % 10 < 2 && !wk->body->ckCritical() && pG->rank >= 2) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xA;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 9;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (pG->rank >= 2) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (wk->se_wait) {
        wk->se_wait--;
        return;
    }
    wk->se_wait = 60;
    SndCall(8, 0, &em->pos, em->id, 0, em);
}

/* The arm is in the wall. */
void Em38_R1_06(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->flag &= ~0x40;
        em->r_no[2]++;
    case 1:
        if (em->field_0x11d == 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 48), NULL, 0, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 48), NULL, 0, 0x45, 0);
        }
        MotionMove(em, NULL);
        break;
    }
}

/* It comes out of the wall. */
void Em38_R1_07(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 48), NULL, 0, 5, 0);
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x1F, 1, wk->eff_kind, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 48), NULL, 0, 0x45, 0);
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x21, 1, wk->eff_kind, em, NULL);
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x23, 1, wk->eff_kind, em, NULL);
        wk->atk_wait = 0;
        SndCall(8, 8, &em->pos, em->id, 0, em);
        wk->flag |= 0x40;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It goes back into the wall. */
void Em38_R1_08(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        EffectEspDelete(1, wk->eff_kind, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind, em);
        EffectEfmDelete(1, wk->eff_kind, em);
        if (em->field_0x11d == 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 49), NULL, 10, 1, 0);
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x20, 1, wk->eff_kind, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 49), NULL, 10, 0x41, 0);
            EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x21, 1, wk->eff_kind, em, NULL);
        }
        SndCall(8, 9, &em->pos, em->id, 0, em);
        wk->flag &= ~0x40;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Sweeps over the floor. */
void Em38_R1_09(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    Vec pos;
    float ang;
    float dir;
    float aim;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        wk->aim_hokan = 30;
        wk->aim_frame = 0;
        if (em->field_0x11d == 2) {
            wk->mot = EmMotion(em, 52);
            wk->mot4 = EmMotion(em, 53);
            wk->mot2 = EmMotion(em, 55);
            wk->mot3 = EmMotion(em, 54);
            wk->mot_flag = 1;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x16, 1, wk->eff_kind, em, NULL);
        } else {
            wk->mot = EmMotion(em, 52);
            wk->mot4 = EmMotion(em, 53);
            wk->mot2 = EmMotion(em, 54);
            wk->mot3 = EmMotion(em, 55);
            wk->mot_flag = 0x41;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x17, 1, wk->eff_kind, em, NULL);
        }
        wk->atk_wait = 270;
        if (pG->rank <= 2) {
            wk->atk_wait = 330;
        }
        if (pG->rank >= 8) {
            wk->atk_wait = 210;
        }
        wk->hit = 0;
        wk->avoid = 0;
        wk->field_0x4 = 25;
        if (pG->rank < 2) {
            wk->field_0x4 = 27;
        }
        if (pG->rank >= 8) {
            wk->field_0x4 = 22;
        }
        if (pG->rank >= 10) {
            wk->field_0x4 = 19;
        }
        wk->field_0xc = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 4000.0f;
        PSMTXMultVec(em->field_0x10, &pos, &pos);
        if (em->motion.flag & 0x40) {
            ang = em->ang.y - RAD(40.0f);
        } else {
            ang = em->ang.y + RAD(40.0f);
        }
        ang = LIMIT_ANGLE(ang);
        dir = Muku(&pos, &pPL->pos, ang, PI);
        if (em->motion.flag & 0x40) {
            if (dir > 0.0f) {
                if (dir > RAD(20.0f)) {
                    dir = RAD(20.0f);
                }
                aim = dir * (255.0f / RAD(20.0f));
            } else {
                if (dir < RAD(-45.0f)) {
                    dir = RAD(-45.0f);
                }
                aim = dir * (255.0f / RAD(45.0f));
            }
        } else {
            if (dir > 0.0f) {
                if (dir > RAD(45.0f)) {
                    dir = RAD(45.0f);
                }
                aim = dir * (255.0f / RAD(45.0f));
            } else {
                if (dir < RAD(-20.0f)) {
                    dir = RAD(-20.0f);
                }
                aim = dir * (255.0f / RAD(20.0f));
            }
        }
        wk->aim = wk->aim * 0.8f + aim * 0.2f;
        Em38AimMotionSet(em, wk->mot, wk->mot2, wk->mot3, wk->mot4, NULL, NULL, wk->mot_flag);
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->hp <= 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em38AtkHitCk(em, 0, 7);
            Em38AtkHitCk(em, 0, 8);
            Em38AtkHitCk(em, 0, 9);
            Em38AtkHitCk(em, 0, 0xA);
            Em38AtkHitCk(em, 0, 0xB);
            Em38AtkHitCk(em, 0, 0xC);
            Em38AtkHitCk(em, 0, 0xD);
            Em38AtkHitCk(em, 0, 0xE);
            Em38AtkHitCk(em, 0, 0xF);
            Em38AtkHitCk(em, 0, 0x10);
            Em38AtkHitCk(em, 0, 0x11);
            Em38AtkHitCk(em, 0, 0x12);
        }
        if (pPL->r_no[0] == 1 || pPL->r_no[0] == 2 || STA_CK(STATUS_FLAG_30)) {
            wk->avoid = 1;
        }
        if (wk->field_0x4 && wk->hit == 0 && wk->avoid == 0) {
            wk->field_0x4--;
            if ((pPL->pos.x < -3000.0f && em->field_0x11d == 1) || (pPL->pos.x > 3000.0f && em->field_0x11d == 2)) {
                if (pPL->r_no[0] == 4) {
                    if (wk->field_0xc) {
                        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                    } else {
                        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                    }
                } else {
                    if (wk->field_0xc) {
                        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                    } else {
                        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid, em, 1, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                    }
                }
            }
        }
        break;
    }
}

void Em38_R1_ck_0A(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    if (em->motion.field_0xcc & 1) {
        wk->hit = 0;
        Em38AtkHitCk(em, 1, 7);
        Em38AtkHitCk(em, 1, 8);
        Em38AtkHitCk(em, 1, 9);
        Em38AtkHitCk(em, 1, 0xA);
        Em38AtkHitCk(em, 1, 0xB);
        Em38AtkHitCk(em, 1, 0xC);
        Em38AtkHitCk(em, 1, 0xD);
        Em38AtkHitCk(em, 1, 0xE);
        Em38AtkHitCk(em, 1, 0xF);
        Em38AtkHitCk(em, 1, 0x10);
        Em38AtkHitCk(em, 1, 0x11);
        Em38AtkHitCk(em, 1, 0x12);
        if (wk->hit) {
            Em38SetState(em, 1, 0xD);
        }
    }
}

/* Strikes from above. */
void Em38_R1_0A(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 50), EmMotion(em, 51), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x14, 1, wk->eff_kind, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 50), EmMotion(em, 51), 10, 0x41, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x15, 1, wk->eff_kind, em, NULL);
        }
        wk->atk_wait = 270;
        if (pG->rank <= 2) {
            wk->atk_wait = 330;
        }
        if (pG->rank >= 8) {
            wk->atk_wait = 210;
        }
        wk->hit = 0;
        wk->avoid = 0;
        wk->field_0x4 = 25;
        if (pG->rank < 2) {
            wk->field_0x4 = 27;
        }
        if (pG->rank >= 8) {
            wk->field_0x4 = 22;
        }
        if (pG->rank >= 10) {
            wk->field_0x4 = 19;
        }
        wk->field_0x8 = 10;
        wk->field_0xc = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->hp <= 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pPL->r_no[0] == 1 || pPL->r_no[0] == 2 || STA_CK(STATUS_FLAG_30)) {
            wk->avoid = 1;
        }
        if (wk->field_0x8) {
            wk->field_0x8--;
            break;
        }
        if (wk->field_0x4 && wk->hit == 0 && wk->avoid == 0) {
            wk->field_0x4--;
            if ((pPL->pos.x < 4000.0f && em->field_0x11d == 1) || (pPL->pos.x > -4000.0f && em->field_0x11d == 2)) {
                if (pPL->r_no[0] == 4) {
                    if (wk->field_0xc) {
                        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid2, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                    } else {
                        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid2, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                    }
                } else {
                    if (wk->field_0xc) {
                        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid2, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                    } else {
                        ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid2, em, 1, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                    }
                }
            }
        }
        break;
    }
}

void Em38_R1_ck_0B(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    if (em->motion.field_0xcc & 1) {
        wk->hit = 0;
        Em38AtkHitCk(em, 1, 7);
        Em38AtkHitCk(em, 1, 8);
        Em38AtkHitCk(em, 1, 9);
        Em38AtkHitCk(em, 1, 0xA);
        Em38AtkHitCk(em, 1, 0xB);
        Em38AtkHitCk(em, 1, 0xC);
        Em38AtkHitCk(em, 1, 0xD);
        Em38AtkHitCk(em, 1, 0xE);
        Em38AtkHitCk(em, 1, 0xF);
        Em38AtkHitCk(em, 1, 0x10);
        Em38AtkHitCk(em, 1, 0x11);
        Em38AtkHitCk(em, 1, 0x12);
        if (wk->hit) {
            Em38SetState(em, 1, 0xD);
        }
    }
}

/* Strikes along the wall while the body has its head up. */
void Em38_R1_0B(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 58), EmMotion(em, 59), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x1B, 1, wk->eff_kind, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 60), EmMotion(em, 61), 10, 0x41, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x1A, 1, wk->eff_kind, em, NULL);
        }
        wk->atk_wait = 270;
        if (pG->rank <= 2) {
            wk->atk_wait = 330;
        }
        if (pG->rank >= 8) {
            wk->atk_wait = 210;
        }
        wk->hit = 0;
        wk->avoid = 0;
        wk->field_0x4 = 30;
        if (pG->rank < 2) {
            wk->field_0x4 = 33;
        }
        if (pG->rank >= 8) {
            wk->field_0x4 = 27;
        }
        if (pG->rank >= 10) {
            wk->field_0x4 = 24;
        }
        wk->field_0x8 = 20;
        wk->field_0xc = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->hp <= 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pPL->r_no[0] == 1 || pPL->r_no[0] == 2 || STA_CK(STATUS_FLAG_30)) {
            wk->avoid = 1;
        }
        if (wk->field_0x8) {
            wk->field_0x8--;
            break;
        }
        if (wk->field_0x4 && wk->hit == 0 && wk->avoid == 0) {
            wk->field_0x4--;
            if ((pPL->pos.x < 6000.0f && em->field_0x11d == 1) || (pPL->pos.x > -6000.0f && em->field_0x11d == 2)) {
                if (pPL->r_no[0] == 4) {
                    if (em->field_0x11d == 1) {
                        if (wk->field_0xc) {
                            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid3, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                        } else {
                            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid3, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                        }
                    } else {
                        if (wk->field_0xc) {
                            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid2, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                        } else {
                            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid2, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                        }
                    }
                } else {
                    if (em->field_0x11d == 1) {
                        if (wk->field_0xc) {
                            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid3, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                        } else {
                            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid3, em, 1, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                        }
                    } else {
                        if (wk->field_0xc) {
                            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid2, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                        } else {
                            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em38ActAvoid2, em, 1, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                        }
                    }
                }
            }
        }
        break;
    }
}

void Em38_R1_0C(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x18, 1, wk->eff_kind, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 10, 0x41, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x19, 1, wk->eff_kind, em, NULL);
        }
        wk->atk_wait = 270;
        if (pG->rank <= 2) {
            wk->atk_wait = 330;
        }
        if (pG->rank >= 8) {
            wk->atk_wait = 210;
        }
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->hp <= 1) {
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.field_0xcc & 1) {
            Em38AtkHitCk(em, 2, 7);
            Em38AtkHitCk(em, 2, 8);
            Em38AtkHitCk(em, 2, 9);
            Em38AtkHitCk(em, 2, 0xA);
            Em38AtkHitCk(em, 2, 0xB);
            Em38AtkHitCk(em, 2, 0xC);
            Em38AtkHitCk(em, 2, 0xD);
            Em38AtkHitCk(em, 2, 0xE);
            Em38AtkHitCk(em, 2, 0xF);
            Em38AtkHitCk(em, 2, 0x10);
            Em38AtkHitCk(em, 2, 0x11);
            Em38AtkHitCk(em, 2, 0x12);
        }
        break;
    }
}

/* It has caught the player. */
void Em38_R1_0D(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->field_0x11d == 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 63), 0, 1, 0);
            PlSetFace(1);
            SetPlDamage(em, Em38PlCatch_01);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 63), 0, 0x41, 0);
            PlSetFace(1);
            SetPlDamage(em, Em38PlCatch_01);
            pPL->r_no[3] = 1;
        }
        wk->field_0x4 = 91;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 7, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xd4 > 14.7f && em->motion.field_0xd4 < 15.3f && wk->head) {
            Ctrl11SetSeEm38(wk->ctrl11, wk->head, 0x29);
            wk->voice_wait = 180;
        }
        if (em->motion.field_0xd4 > 9.7f && em->motion.field_0xd4 < 10.3f) {
            SndCall(8, 0x26, &em->getPartsPtr(4)->world, em->id, 0, pPL);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em38PlCatch_01(cPlayer* pl)
{
    Vec pos;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.off();
        if (pPL->r_no[3]) {
            pos.x = -7405.05f;
            pos.y = -2000.0f;
            pos.z = 11349.85f;
            PSMTXMultVec(pl->field_0x490->field_0x10, &pos, &pl->pos);
            pl->ang.y = pl->field_0x490->ang.y + PI;
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 71), NULL, 0, 0x41, 0);
        } else {
            pos.x = 7405.05f;
            pos.y = -2000.0f;
            pos.z = 11349.85f;
            PSMTXMultVec(pl->field_0x490->field_0x10, &pos, &pl->pos);
            pl->ang.y = pl->field_0x490->ang.y + PI;
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 71), NULL, 0, 1, 0);
        }
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2E, 0xE, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            if (pG->pl_life > 0) {
                pl->r_no[2]++;
            }
        } else if (pl->motion.field_0xd4 > 87.7f && pl->motion.field_0xd4 < 88.3f) {
            LifeDownSet(pPL, 550, 0);
            PlSetDamageSe(0);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        break;
    case 2:
        pl->atari_info.flag |= 0x300;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 76), NULL, 0, 1, 0);
        SndCall(1, 0x29, &pl->getPartsPtr(0)->world, 0, 0, pPL);
        SndCall(1, 4, &pl->pos, 0, 0, pl);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x1C, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.field_0xd4 > 21.7f && pl->motion.field_0xd4 < 22.3f) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 19.7f && pl->motion.field_0xd4 < 20.3f) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
}

/* The head of Salazar: on the body. */
void Em38_R1_0E(cEm38* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), NULL, 30, 5, 0);
        Em38PartnerCk(em);
        em->r_no[2]++;
    case 1:
        Em38HeadPosSet(em);
        MotionMove(em, NULL);
        break;
    }
}

/* It gives the order to bite. */
void Em38_R1_0F(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 44), NULL, 10, 1, 0);
        Em38PartnerCk(em);
        Ctrl11SetSeEm38(wk->ctrl11, em, 0x27);
        wk->voice_wait = 180;
        em->r_no[2]++;
    case 1:
        Em38HeadPosSet(em);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* The covers of the arms. */
void Em38_R1_10(cEm38* em)
{
    Em38PartnerCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 80), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

void Em38_R0_Damage(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em38_Dm_tbl[em->r_no[1]](em);
}

/* Hit in the eye: sinks down and stays there for a while. */
void Em38_R1_Dm_00(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->mot = EmMotion(em, 21);
        wk->mot2 = EmMotion(em, 26);
        wk->mot3 = EmMotion(em, 27);
        wk->mot4 = EmMotion(em, 22);
        wk->mot_flag = 1;
        wk->aim_hokan = 30;
        wk->aim_frame = 0;
        if (wk->shell_step == 3 || wk->shell_step == 5) {
            wk->shell_step = 6;
        }
        EffectEspDelete(1, wk->eff_kind, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind, em);
        EffectEfmDelete(1, wk->eff_kind, em);
        em->r_no[2]++;
    case 1:
        wk->aim *= 0.9f;
        Em38AimMotionSet(em, wk->mot, wk->mot2, wk->mot3, wk->mot4, NULL, NULL, wk->mot_flag);
        if (MotionMove(em, NULL)) {
            if (wk->shell_step == 1 || wk->shell_step == 7) {
                if (wk->flag & 0x100) {
                    wk->shell_step = 2;
                } else {
                    wk->shell_step = 10;
                    wk->flag |= 0x100;
                }
            }
            wk->shell_wait = 240;
            wk->aim = 0.0f;
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 3, 5, 0);
        wk->field_0x4 = 190;
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), EmMotion(em, 25), 3, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        break;
    }
}

/* Salazar himself is hit. */
void Em38_R1_Dm_01(cEm38* em)
{
    switch (em->r_no[2]) {
    case 0:
        if (Rnd() % 10 >= 5) {
            MotionSetCore(em, &em->motion, EmMotion(em, 42), NULL, 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 43), NULL, 5, 1, 0);
        }
        Em38PartnerCk(em);
        em->r_no[2]++;
    case 1:
        Em38HeadPosSet(em);
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xE;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void Em38_R0_Die(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em38_Die_tbl[em->r_no[1]](em);
}

void Em38_R1_Die_00(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 40), NULL, 3, 1, 0);
        em->clearStatus(EM_STATUS_5);
        EffectEspDelete(1, wk->eff_kind2, em, NULL);
        EffectEspgenDelete(1, wk->eff_kind2, em);
        EffectEfmDelete(1, wk->eff_kind2, em);
        em->atari_info.off();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            break;
        }
        if (em->motion.field_0xd4 > 199.7f && em->motion.field_0xd4 < 200.3f) {
            wk->shell_step = 8;
        }
        break;
    }
}

void Em38_R1_Die_01(cEm38* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 46), NULL, 3, 1, 0);
        em->clearStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 1:
        Em38HeadPosSet(em);
        if (MotionMove(em, NULL)) {
            em->atari_info.flag &= ~0x300;
        }
        break;
    }
}

void Em38RouteCk(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (RouteCkToPos(em, &pPL->pos, &wk->field_0x6d0, 0, NULL)) {
        wk->flag |= 1;
    }
    wk->field_0x6b0 = Muku(&em->pos, &wk->field_0x6d0, em->ang.y, PI);
    wk->field_0x6b4 = ABSF(wk->field_0x6b0);
    if (em->r_no[0] == 0) {
        wk->field_0x6b0 = 0.0f;
        wk->field_0x6b4 = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    wk->field_0x6f0 = wk->field_0x6d0;
    wk->field_0x6c0 = wk->field_0x6b0;
    wk->field_0x6c4 = wk->field_0x6b4;
    wk->field_0x6c8 = em->pl_dist;
    wk->field_0x700 = pPL;
    wk->flag &= ~4;
    if (wk->flag & 2) {
        if (!(wk->flag & 1) || em->pl_dist > em->field_0x49c) {
            wk->field_0x6f0 = wk->field_0x6e0;
            wk->field_0x6c0 = wk->field_0x6b8;
            wk->field_0x6c4 = wk->field_0x6bc;
            wk->field_0x6c8 = em->field_0x49c;
            wk->field_0x700 = pSUB;
            wk->flag |= 4;
        }
    }
}

/* The eye follows the player. */
void Em38NeckMove(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    Vec pl_pos;
    Vec d;
    float ang;
    float ang_x;

    if (em->field_0x11d != 0) {
        return;
    }
    parts = em->getPartsPtr(0x1F);
    d.x = 0.0f;
    d.y = 0.0f;
    d.z = 1.0f;
    PSMTXMultVecSR(parts->field_0x10, &d, &d);
    ang = Vu0Atan2f(d.x, d.z);
    parts = em->getPartsPtr(0x3A);
    pos = parts->world;
    pl_pos = pPL->getPartsPtr(4)->world;
    wk->neck_ang_y = wk->neck_ang_y * 0.5f + Muku(&pos, &pl_pos, ang, RAD(60.0f)) * 0.5f;
    PSVECSubtract(&pl_pos, &parts->world, &d);
    ang_x = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
    if (ang_x > RAD(45.0f)) {
        ang_x = RAD(45.0f);
    }
    if (ang_x < RAD(-45.0f)) {
        ang_x = RAD(-45.0f);
    }
    wk->neck_ang_x = wk->neck_ang_x * 0.5f + ang_x * 0.5f;
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = wk->neck_ang_x;
    parts->field_0x1b0.y = wk->neck_ang_y;
    parts->field_0x1b0.z = 0.0f;
}

/* Looks for the other parts of Salazar, each one is an enemy of its own. */
void Em38PartnerCk(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x38) {
            continue;
        }
        if (e == em) {
            continue;
        }
        switch (e->field_0x11d) {
        case 0:
            if (wk->body == NULL) {
                wk->body = (cEm38*)e;
            }
            break;
        case 1:
            if (wk->arm == NULL) {
                wk->arm = (cEm38*)e;
                wk->cover[0].em = (cEm38*)e;
            }
            break;
        case 2:
            if (wk->arm2 == NULL) {
                wk->arm2 = (cEm38*)e;
                wk->cover[1].em = (cEm38*)e;
            }
            break;
        case 3:
            if (wk->head == NULL) {
                wk->head = (cEm38*)e;
            }
            break;
        case 4:
            if (wk->cover_em == NULL) {
                wk->cover_em = (cEm38*)e;
            }
            break;
        }
    }
}

/* Puts the head into the body. */
void Em38HeadPosSet(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    cParts* parts;

    em->motion.state &= ~0x40000000;
    if (em->field_0x11d != 3) {
        return;
    }
    if (wk->body == NULL) {
        return;
    }
    parts = wk->body->getPartsPtr(4);
    em->pos.x = 0.0f;
    em->pos.y = -128.0f;
    em->pos.z = 1450.0f;
    em->ang.x = 0.0f;
    em->ang.y = 0.0f;
    em->ang.z = 0.0f;
    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    PSMTXConcat(parts->field_0x10, em->field_0x10, em->field_0x10);
    em->motion.state |= 0x40000000;
}

/* Lets a parasite out that waits. */
void Em38ParasiteCk(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    Vec pos;

    if (wk->parasite_wait) {
        return;
    }
    if (em->field_0x11d != 4) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm25* e = (cEm25*)EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x25) {
            continue;
        }
        if (!e->ckHide()) {
            continue;
        }
        u8 rnd = Rnd() % 3;
        switch (rnd) {
        case 0:
        default:
            pos.x = 3540.0f;
            pos.y = 0.0f;
            pos.z = -15050.0f;
            break;
        case 1:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -12450.0f;
            break;
        case 2:
            pos.x = 3540.0f;
            pos.y = 0.0f;
            pos.z = -15050.0f;
            break;
        }
        e->setBirth(&pos, 0.0f);
        wk->parasite_wait = 240;
        return;
    }
}

/* The shell in front of Salazar: open, closes, closed, opens. */
void Em38ShellMove(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    MOTION_INFO* motion;

    if (em->field_0x11d != 0) {
        return;
    }
    switch (wk->shell_step) {
    case 0:
        wk->shell_motion.field_0xd8 = 1.0f;
        MotionSetCore(em, &wk->shell_motion, EmMotion(em, 65), NULL, 0, 4, 0);
        wk->shell_step++;
    case 1:
        wk->flag |= 0x200;
        motion = &wk->shell_motion;
        MotionMoveCore(em, motion, NULL);
        MotionSequenceCtrl(motion);
        if (em->hp <= 0) {
            wk->shell_step = 2;
        }
        break;
    case 2:
        wk->shell_motion.field_0xd8 = 1.0f;
        MotionSetCore(em, &wk->shell_motion, EmMotion(em, 66), NULL, 0, 0, 0);
        wk->shell_step++;
        SndCall(8, 0x12, &em->pos, em->id, 0, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 5, 0, 0, em, NULL);
    case 3:
        motion = &wk->shell_motion;
        MotionMoveCore(em, motion, NULL);
        if (MotionSequenceCtrl(motion)) {
            wk->shell_step++;
        }
        break;
    case 4:
        wk->shell_motion.field_0xd8 = 1.0f;
        MotionSetCore(em, &wk->shell_motion, EmMotion(em, 64), NULL, 0, 4, 0);
        wk->shell_step++;
    case 5:
        motion = &wk->shell_motion;
        MotionMoveCore(em, motion, NULL);
        MotionSequenceCtrl(motion);
        if (em->hp <= 0) {
            break;
        }
        if (wk->shell_wait) {
            wk->shell_wait--;
            break;
        }
        wk->shell_step++;
        break;
    case 6:
        wk->shell_motion.field_0xd8 = 1.0f;
        MotionSetCore(em, &wk->shell_motion, EmMotion(em, 67), NULL, 0, 0, 0);
        SndCall(8, 0x13, &em->pos, em->id, 0, em);
        wk->shell_step++;
    case 7:
        motion = &wk->shell_motion;
        MotionMoveCore(em, motion, NULL);
        if (MotionSequenceCtrl(motion)) {
            wk->shell_step = 0;
        } else if (em->hp <= 0) {
            wk->shell_step = 2;
        }
        break;
    case 8:
        wk->shell_motion.field_0xd8 = 1.0f;
        MotionSetCore(em, &wk->shell_motion, EmMotion(em, 68), NULL, 0, 0, 0);
        wk->shell_step++;
    case 9:
        motion = &wk->shell_motion;
        MotionMoveCore(em, motion, NULL);
        MotionSequenceCtrl(motion);
        break;
    case 10:
        wk->shell_motion.field_0xd8 = 1.0f;
        MotionSetCore(em, &wk->shell_motion, EmMotion(em, 66), NULL, 0, 0, 0);
        wk->shell_step++;
        SndCall(8, 0x12, &em->pos, em->id, 0, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x24, 0, 0, em, NULL);
    case 11:
        motion = &wk->shell_motion;
        MotionMoveCore(em, motion, NULL);
        if (MotionSequenceCtrl(motion)) {
            wk->shell_step = 4;
        }
        break;
    }
}

/* A motion between straight on, left and right, by wk->aim (-256 to 256). */
void Em38AimMotionSet(cEm38* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM38_WORK* wk = &em->wk;
    float rate = fabsf(wk->aim);
    void* mot;
    void* seq;
    MOTION_INFO* info;

    MotionSetCore(em, &em->motion, mot0, mot3, wk->aim_hokan, flag, wk->aim_frame);
    if (wk->aim > 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->aim_hokan, flag, wk->aim_frame);
    em->field_0x310 = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->aim_hokan) {
        wk->aim_hokan--;
    }
    wk->aim_frame++;
    if (wk->aim_frame >= em->motion.field_0xdc) {
        wk->aim_frame = 0;
    }
}

/* Blood and sound for a hit, by the part that was hit and the weapon. */
void Em38BloodSet(cEm38* em)
{
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near = 0;
    cParts* parts;

    if (yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    parts = em->getPartsPtr(yarare->field_0x2e - 1);
    if (em->field_0x11d == 0) {
        if (yarare->field_0x2e == 0x3B) {
            SndCall(8, 5, &parts->world, em->id, 0, em);
            switch (em->dmg_info.kind) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 14:
            case 16:
            case 17:
            case 38:
            case 43:
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 9, 0, 0, em, NULL);
                break;
            case 11:
            case 12:
            case 27:
            case 29:
            case 39:
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0xA, 0, 0, em, NULL);
                break;
            case 7:
            case 8:
            case 33:
                if (near) {
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0xB, 0, 0, em, NULL);
                } else {
                    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 9, 0, 0, em, NULL);
                }
                break;
            case 5:
            case 6:
            case 9:
            case 10:
            case 13:
            case 15:
            case 18:
            case 19:
            case 21:
            case 40:
            case 41:
            case 44:
            case 45:
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2E, 0xB, 0, 0, em, NULL);
                break;
            }
        } else {
            SndCall(8, 0x1A, &parts->world, em->id, 0, em);
            EmDmBloodSet2(em, 0x2E, 3, 0, 0, 0);
        }
        return;
    }
    if (em->field_0x11d == 4 && yarare->field_0x2e == 3) {
        SndCall(8, 0x1A, &parts->world, em->id, 0, em);
        EmDmBloodSet2(em, 0x2E, 3, 0, 0, 0);
        return;
    }
    if (em->field_0x11d == 1 || em->field_0x11d == 2 || em->field_0x11d == 4) {
        SndCall(8, 5, &parts->world, em->id, 0, em);
    }
    if (em->field_0x11d == 3) {
        SndCall(8, 0x1B, &parts->world, em->id, 0, em);
    }
    switch (em->dmg_info.kind) {
    case 0:
        break;
    case 11:
    case 12:
    case 27:
    case 29:
    case 39:
        EmDmBloodSet2(em, 0x2E, 1, 0, 0, 0);
        break;
    case 7:
    case 8:
    case 33:
        if (near) {
            EmDmBloodSet2(em, 0x2E, 2, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x2E, 0, 0, 0, 0);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 14:
    case 16:
    case 17:
    case 38:
    case 43:
        EmDmBloodSet2(em, 0x2E, 0, 0, 0, 0);
        break;
    case 5:
    case 6:
    case 9:
    case 10:
    case 13:
    case 15:
    case 18:
    case 19:
    case 21:
    case 40:
    case 41:
    case 44:
    case 45:
        EmDmBloodSet2(em, 0x2E, 2, 0, 0, 0);
        break;
    }
}

void Em38YarareSet(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    YarareInit(em, 0.0f, 0.0f, 0.0f, 1000.0f, 1000.0f, 3, 5);
    YarareAdd(em, &wk->field_0x30, 0.0f, 0.0f, 0.0f, 1000.0f, 1000.0f, 4, 5);
    YarareAdd(em, &wk->field_0x70, 0.0f, 0.0f, 0.0f, 1000.0f, 500.0f, 5, 5);
    YarareAdd(em, &wk->field_0xb0, 0.0f, -800.0f, 1000.0f, 1100.0f, 1000.0f, 5, 5);
    YarareAdd(em, &wk->field_0xf0, 0.0f, 0.0f, 0.0f, 500.0f, 1000.0f, 0x12, 5);
    YarareAdd(em, &wk->field_0x130, 0.0f, 0.0f, 0.0f, 500.0f, 1000.0f, 0x13, 5);
    YarareAdd(em, &wk->field_0x170, 0.0f, 0.0f, 0.0f, 500.0f, 1000.0f, 0x14, 5);
    YarareAdd(em, &wk->field_0x1b0, 0.0f, 0.0f, 0.0f, 500.0f, 1000.0f, 0x15, 5);
    YarareAdd(em, &wk->field_0x1f0, 0.0f, 0.0f, 0.0f, 500.0f, 1000.0f, 0x16, 5);
    YarareAdd(em, &wk->field_0x230, 0.0f, 0.0f, 0.0f, 500.0f, 1000.0f, 0x17, 5);
    YarareAdd(em, &wk->field_0x270, 0.0f, 0.0f, 0.0f, 500.0f, 1000.0f, 0x18, 5);
    YarareAdd(em, &wk->field_0x2b0, 0.0f, 0.0f, 0.0f, 500.0f, 1000.0f, 0x19, 5);
    YarareAdd(em, &wk->field_0x2f0, 0.0f, -100.0f, 0.0f, 650.0f, 900.0f, 0x1A, 5);
    YarareAddCube(em, &wk->field_0x330, -500.0f, -200.0f, 0.0f, 500.0f, 200.0f, 500.0f, 6, 1);
    YarareAddCube(em, &wk->field_0x370, -500.0f, -200.0f, 400.0f, 500.0f, 200.0f, 1200.0f, 7, 1);
    YarareAddCube(em, &wk->field_0x3b0, -500.0f, -100.0f, 200.0f, 500.0f, 200.0f, 900.0f, 8, 1);
    YarareAddCube(em, &wk->field_0x3f0, -500.0f, -200.0f, 0.0f, 700.0f, 200.0f, 900.0f, 9, 1);
    YarareAddCube(em, &wk->field_0x430, -500.0f, -200.0f, 200.0f, 700.0f, 200.0f, 1000.0f, 0xA, 1);
    YarareAddCube(em, &wk->field_0x470, -500.0f, -100.0f, 300.0f, 700.0f, 200.0f, 700.0f, 0xB, 1);
    YarareAddCube(em, &wk->field_0x4b0, 500.0f, -200.0f, 0.0f, 500.0f, 200.0f, 700.0f, 0xC, 1);
    YarareAddCube(em, &wk->field_0x4f0, 500.0f, -200.0f, 400.0f, 500.0f, 200.0f, 1200.0f, 0xD, 1);
    YarareAddCube(em, &wk->field_0x530, 500.0f, -100.0f, 200.0f, 500.0f, 200.0f, 900.0f, 0xE, 1);
    YarareAddCube(em, &wk->field_0x570, 500.0f, -200.0f, 0.0f, 700.0f, 200.0f, 900.0f, 0xF, 1);
    YarareAddCube(em, &wk->field_0x5b0, 500.0f, -200.0f, 0.0f, 700.0f, 200.0f, 1000.0f, 0x10, 1);
    YarareAddCube(em, &wk->field_0x5f0, 500.0f, -100.0f, 0.0f, 700.0f, 200.0f, 700.0f, 0x11, 1);
    YarareAdd(em, &wk->field_0x630, 0.0f, 0.0f, 20.0f, 320.0f, 0.0f, 0x3B, 1);
    YarareAdd(em, &wk->field_0x670, 300.0f, -100.0f, 600.0f, 450.0f, 900.0f, 0x1B, 5);
}

void Em38YarareSet2(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    YarareInit(em, 0.0f, 0.0f, 0.0f, 1000.0f, 2000.0f, 2, 5);
    YarareAdd(em, &wk->field_0x30, 0.0f, 0.0f, 0.0f, 950.0f, 1900.0f, 3, 5);
    YarareAdd(em, &wk->field_0x70, 0.0f, 0.0f, 0.0f, 900.0f, 1800.0f, 4, 5);
    YarareAdd(em, &wk->field_0xb0, 0.0f, 0.0f, 0.0f, 860.0f, 1700.0f, 5, 5);
    YarareAdd(em, &wk->field_0xf0, 0.0f, 0.0f, 0.0f, 820.0f, 1600.0f, 6, 5);
    YarareAdd(em, &wk->field_0x130, 0.0f, 0.0f, 0.0f, 800.0f, 1500.0f, 7, 5);
    YarareAdd(em, &wk->field_0x170, 0.0f, 0.0f, 0.0f, 760.0f, 1400.0f, 8, 5);
    YarareAdd(em, &wk->field_0x1b0, 0.0f, 0.0f, 0.0f, 720.0f, 1300.0f, 9, 5);
    YarareAdd(em, &wk->field_0x1f0, 0.0f, 0.0f, 0.0f, 680.0f, 1200.0f, 0xA, 5);
    YarareAdd(em, &wk->field_0x230, 0.0f, 0.0f, 0.0f, 640.0f, 1100.0f, 0xB, 5);
    YarareAdd(em, &wk->field_0x270, 0.0f, 0.0f, 0.0f, 600.0f, 1000.0f, 0xC, 5);
    YarareAdd(em, &wk->field_0x2b0, 0.0f, 0.0f, 0.0f, 560.0f, 900.0f, 0xD, 5);
    YarareAdd(em, &wk->field_0x2f0, 0.0f, 0.0f, 0.0f, 520.0f, 800.0f, 0xE, 5);
    YarareAdd(em, &wk->field_0x330, 0.0f, 0.0f, 0.0f, 480.0f, 700.0f, 0xF, 5);
    YarareAdd(em, &wk->field_0x370, 0.0f, 0.0f, 0.0f, 440.0f, 600.0f, 0x10, 5);
    YarareAdd(em, &wk->field_0x3b0, 0.0f, 0.0f, 0.0f, 400.0f, 500.0f, 0x11, 5);
    YarareAdd(em, &wk->field_0x3f0, 0.0f, 0.0f, 0.0f, 380.0f, 400.0f, 0x12, 5);
}

void Em38YarareSet3(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    YarareInit(em, 0.0f, 0.0f, 0.0f, 400.0f, 200.0f, 2, 1);
    YarareAdd(em, &wk->field_0x30, 0.0f, 0.0f, 0.0f, 400.0f, 100.0f, 3, 1);
    YarareAdd(em, &wk->field_0x70, 0.0f, 0.0f, 0.0f, 300.0f, 200.0f, 6, 1);
    YarareAdd(em, &wk->field_0xb0, 0.0f, -300.0f, 0.0f, 150.0f, 300.0f, 0xB, 1);
    YarareAdd(em, &wk->field_0xf0, 0.0f, -300.0f, 0.0f, 150.0f, 300.0f, 0xC, 1);
    YarareAdd(em, &wk->field_0x130, 0.0f, -300.0f, 0.0f, 150.0f, 300.0f, 0xD, 1);
    YarareAdd(em, &wk->field_0x170, 0.0f, 0.0f, 0.0f, 200.0f, 400.0f, 0x11, 3);
    YarareAdd(em, &wk->field_0x1b0, 0.0f, 0.0f, 0.0f, 120.0f, 400.0f, 0x12, 3);
    YarareAdd(em, &wk->field_0x1f0, 0.0f, 0.0f, 0.0f, 150.0f, 50.0f, 0x14, 3);
}

void Em38YarareSet4(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    YarareInitCube(em, 0.0f, -2000.0f, 0.0f, 2000.0f, 4000.0f, 1500.0f, 3, 1);
    YarareAdd(em, &wk->field_0x30, 0.0f, 500.0f, 0.0f, 2800.0f, 0.0f, 0x10, 1);
    YarareAdd(em, &wk->field_0x70, 0.0f, 500.0f, 0.0f, 2800.0f, 0.0f, 0x12, 1);
}

int Em38GetDamage(cEm38* em)
{
    u32 near = 0;
    int damage;

    if (em->dmg_info.yarare->field_0x30 < 36000000.0f) {
        near = 1;
    }
    damage = 20;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (em->dmg_info.kind == 0x2E) {
        damage = 29999;
    }
    return damage;
}

bool Em38AtkHitCk(cEm38* em, u32 no, int parts)
{
    cParts* p = em->getPartsPtr(parts);

    return Em38AtkHitCk2(em, no, &p->world, &p->field_0xa0);
}

bool Em38AtkHitCk2(cEm38* em, u32 no, tagVec* pos, tagVec* old)
{
    EM38_WORK* wk = &em->wk;
    int hit;

    if (wk->hit) {
        return false;
    }
    hit = EmAtkHitCk(&Em38_atk[no], pos, old, 1);
    if (hit) {
        if (hit & 1) {
            wk->hit = 1;
            switch (no) {
            case 0:
                PlSetFace(1);
                SetPlDamage(em, Em38PlDamage_00);
                SndCall(8, 0xD, &em->pos, em->id, 0, em);
                break;
            case 1:
                break;
            case 2:
                PlSetFace(1);
                SetPlDamage(em, Em38PlDamage_00);
                SndCall(8, 0xD, &em->pos, em->id, 0, em);
                break;
            case 3:
                pG->pl_life = 0;
                break;
            case 4:
                PlSetFace(1);
                SetPlDamage(em, Em38PlDamage_00);
                break;
            }
        }
        QuakeExec(0, 0, 5, 22.0f, 2);
        VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        return true;
    }
    return false;
}

/* The player is thrown down. */
void Em38PlDamage_00(cPlayer* pl)
{
    pl->dmg_info.set(0, 10);
    STA_ON(STATUS_FLAG_30);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->pl_life <= 0) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 73), NULL, 5, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2E, 0xD, 0, 0, pl, NULL);
            PlSetDamageSe(13);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 72), NULL, 5, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2E, 0xC, 0, 0, pl, NULL);
            PlSetDamageSe(0);
        }
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL) && pG->pl_life > 0) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.field_0xd4 > 4.7f && pl->motion.field_0xd4 < 5.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pG->pl_life > 0) {
            if ((pl->motion.field_0xd4 > 87.7f && pl->motion.field_0xd4 < 88.3f) ||
                (pl->motion.field_0xd4 > 116.7f && pl->motion.field_0xd4 < 117.3f)) {
                SndCall(5, 0, &pl->pos, 0, 0, pl);
            }
            if ((pl->motion.field_0xd4 > 106.7f && pl->motion.field_0xd4 < 107.3f) ||
                (pl->motion.field_0xd4 > 130.7f && pl->motion.field_0xd4 < 131.3f)) {
                SndCall(5, 1, &pl->pos, 0, 0, pl);
            }
            if (pl->motion.field_0xd4 > 59.7f && pl->motion.field_0xd4 < 60.3f) {
                SndCall(1, 4, &pl->pos, 0, 0, pl);
                SndCall(1, 0x29, &pl->getPartsPtr(0)->world, 0, 0, pPL);
            }
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

bool cEm38::ckHeadUp()
{
    if (field_0x11d != 0) {
        return false;
    }
    if (wk.flag & 0x20) {
        return true;
    }
    return false;
}

void cEm38::setAtkWait(int time)
{
    wk.atk_wait = time;
}

void Em38ActAvoid(cEm* e)
{
    cEm38* em = (cEm38*)e;
    EM38_WORK* wk = &em->wk;

    SetPlDamage(em, Em38PlAvoid_00);
    wk->avoid = 1;
    GameAddPoint(LVADD_9);
}

/* The player rolls to the side that has room. */
void Em38PlAvoid_00(cPlayer* pl)
{
    Vec pos;
    Vec pos2;
    Mtx* mtx;
    u32 left;
    u32 wall;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        Muku(&pl->field_0x490->pos, &pl->pos, pl->ang.y, PI);
        mtx = &pl->field_0x10;
        left = Rnd() & 1;
        wall = 0;
        pos.x = 0.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        pos2.x = 2000.0f;
        pos2.y = 500.0f;
        pos2.z = 1000.0f;
        PSMTXMultVec(*mtx, &pos, &pos);
        PSMTXMultVec(*mtx, &pos2, &pos2);
        if (SatMgr.hitCheck(pos, pos2, NULL, NULL, 0, 0)) {
            wall |= 1;
        }
        pos.x = 0.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        pos2.x = -2000.0f;
        pos2.y = 500.0f;
        pos2.z = 1000.0f;
        PSMTXMultVec(*mtx, &pos, &pos);
        PSMTXMultVec(*mtx, &pos2, &pos2);
        if (SatMgr.hitCheck(pos, pos2, NULL, NULL, 0, 0)) {
            wall |= 2;
        }
        if (wall & 1) {
            left = 1;
        }
        if (wall & 2) {
            left = 0;
        }
        if (left) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 74), EmMotion(pl, 75), 5, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 74), EmMotion(pl, 75), 5, 0x41, 0);
        }
        GameAddPoint(LVADD_11);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->field_0x4d0 = 50;
        pl->field_0x4d4 = 15;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d8) {
            Em38PlAvoidCamera((cEm38*)pl->field_0x490);
            if (pl->motion.field_0xd4 > 11.7f && pl->motion.field_0xd4 < 12.3f) {
                EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
                SndCall(5, 5, &pl->pos, 0, 0, pl);
            }
        }
        if (pl->field_0x4d4) {
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, RAD(22.5f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        if (MotionMove(pl, NULL)) {
            pl->field_0x4d0 = 0;
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

void Em38PlAvoidCamera(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    Vec hit;
    Vec d;

    wk->camera.fovy = cam->fovy;
    pos.x = -376.0f;
    pos.y = 575.0f;
    pos.z = -1831.0f;
    target.x = -244.0f;
    target.y = 809.0f;
    target.z = 52.6f;
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PSMTXMultVec(pPL->field_0x10, &target, &target);
    PosToPos(&cam->target, &target, &wk->camera.target, 1.0f);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 1.0f);
    if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
        PSVECSubtract(&hit, &wk->camera.target, &d);
        float len = SQRTF(d.x * d.x + d.y * d.y + d.z * d.z) - 250.0f;
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, len);
        PSVECAdd(&wk->camera.target, &d, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SquareDistance(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

void Em38ActAvoid2(cEm* e)
{
    cEm38* em = (cEm38*)e;
    EM38_WORK* wk = &em->wk;

    SetPlDamage(em, Em38PlAvoid_01);
    wk->avoid = 1;
    GameAddPoint(LVADD_9);
}

/* The player jumps over the arm. */
void Em38PlAvoid_01(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 78), NULL, 5, 1, 5);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->field_0x4d0 = 50;
        pl->field_0x4d4 = 15;
        pl->field_0x4d8 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d4) {
            pl->ang.y += Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, RAD(22.5f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        if (pl->motion.field_0xd4 > 10.7f && pl->motion.field_0xd4 < 11.3f) {
            SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 21.7f && pl->motion.field_0xd4 < 22.3f) {
            SndCall(5, 0x14, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 36.7f && pl->motion.field_0xd4 < 37.3f) ||
            (pl->motion.field_0xd4 > 49.7f && pl->motion.field_0xd4 < 50.3f)) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 37.7f && pl->motion.field_0xd4 < 38.3f) ||
            (pl->motion.field_0xd4 > 50.7f && pl->motion.field_0xd4 < 51.3f)) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL)) {
            pl->field_0x4d0 = 0;
        }
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

void Em38ActAvoid3(cEm* e)
{
    cEm38* em = (cEm38*)e;
    EM38_WORK* wk = &em->wk;

    SetPlDamage(em, Em38PlAvoid_02);
    wk->avoid = 1;
    GameAddPoint(LVADD_9);
}

/* The player ducks. */
void Em38PlAvoid_02(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 79), NULL, 5, 1, 0);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

void Em38CoverInit(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    if (em->field_0x11d != 4) {
        return;
    }
    wk->cover[0].step = 4;
    wk->cover[0].field_0x1 = 0;
    wk->cover[0].parts = 15;
    wk->cover[0].parts2 = 16;
    wk->cover[0].wait = 600;
    wk->cover[0].eff_wait = 0;
    wk->cover[0].turn = 0;
    wk->cover[0].wave = 0.0f;
    wk->cover[0].ang = 0.0f;
    wk->cover[0].em = NULL;
    wk->cover[0].life = 200;
    wk->cover[1].step = 4;
    wk->cover[1].field_0x1 = 0;
    wk->cover[1].parts = 17;
    wk->cover[1].parts2 = 18;
    wk->cover[1].wait = 600;
    wk->cover[1].eff_wait = 0;
    wk->cover[1].turn = 0;
    wk->cover[1].wave = 0.0f;
    wk->cover[1].ang = 0.0f;
    wk->cover[1].em = NULL;
    wk->cover[1].life = 200;
}

/* The covers turn, open and close; behind each one is an arm. */
void Em38CoverMove(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    cParts* parts;
    float ang;
    float ang2;
    float sca;

    if (em->field_0x11d != 4) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    if (wk->body == NULL) {
        return;
    }
    for (u32 i = 0; i < 2; i++) {
        EM38_COVER* cover = &wk->cover[i];
        int dir;
        int rest;
        float base;

        if (cover->em == NULL) {
            continue;
        }
        dir = 0;
        switch (cover->step) {
        case 0:
            cover->wait = Rnd() % 300 + 750;
            cover->step++;
        case 1:
            if (cover->wait) {
                cover->wait--;
            } else {
                cover->step++;
            }
            break;
        case 2:
            cover->time = 120;
            cover->life = 200;
            cover->step++;
        case 3:
            dir = 1;
            if (cover->time) {
                cover->time--;
                if (cover->time == 30) {
                    cover->em->setIn();
                }
            } else {
                cover->step++;
            }
            break;
        case 4:
            cover->step++;
        case 5:
            if (cover->em->hp <= 1) {
                cover->step++;
            }
            break;
        case 6:
            cover->time = 120;
            cover->step++;
        case 7:
            dir = 2;
            if (cover->time) {
                cover->time--;
            } else {
                cover->step = 0;
            }
            break;
        }
        switch (dir) {
        case 0:
        default:
            cover->speed *= 0.95f;
            break;
        case 1:
            cover->turn++;
            if (cover->turn >= 360) {
                cover->turn = 0;
            }
            cover->speed += RAD(0.1f);
            if (cover->speed > RAD(5.0f)) {
                cover->speed = RAD(5.0f);
            }
            break;
        case 2:
            cover->turn--;
            if (cover->turn < 0) {
                cover->turn = 359;
            }
            cover->speed -= RAD(1.0f);
            if (cover->speed < RAD(-5.0f)) {
                cover->speed = RAD(-5.0f);
            }
            break;
        }
        cover->ang += cover->speed;
        cover->ang = LIMIT_ANGLE(cover->ang);
        if (wk->body->hp > 0 && ABSF(cover->speed) > RAD(2.0f)) {
            if (cover->eff_wait) {
                cover->eff_wait--;
            } else {
                cover->eff_wait = 7;
                if (i == 0) {
                    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x1D, 0, 0, NULL, NULL);
                } else {
                    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 0x2E, 0x1E, 0, 0, NULL, NULL);
                }
            }
        }
        base = cover->turn / 30 * RAD(30.0f) + cover->ang;
        rest = cover->turn % 30;
        if (rest >= 15) {
            ang = RAD(30.0f);
        } else {
            ang = rest * RAD(2.0f);
        }
        if (rest < 15) {
            ang2 = 0.0f;
        } else {
            ang2 = (rest - 15) * RAD(2.0f);
        }
        ang += base;
        ang2 += base;
        ang = LIMIT_ANGLE(ang);
        ang2 = LIMIT_ANGLE(ang2);
        if (i == 0) {
            ang = -ang;
            ang2 = -ang2;
        }
        sca = SINF(cover->wave) * 0.1f + 1.0f;
        cover->wave += RAD(5.0f);
        parts = em->getPartsPtr(cover->parts);
        parts->ang.y = ang;
        parts->sca.y = sca;
        RotMatrix(parts->field_0x50, parts->ang);
        TransMatrix(parts->field_0x50, parts->pos);
        ScaleMatrix(parts->field_0x50, parts->sca);
        parts = em->getPartsPtr(cover->parts2);
        parts->ang.y = ang2;
        parts->sca.y = sca;
        RotMatrix(parts->field_0x50, parts->ang);
        TransMatrix(parts->field_0x50, parts->pos);
        ScaleMatrix(parts->field_0x50, parts->sca);
    }
}

void cEm38::setIn()
{
    if ((field_0x11d == 1 || field_0x11d == 2) && r_no[1] == 6) {
        hp = 200;
        r_no[0] = 1;
        r_no[1] = 7;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

bool cEm38::ckIn()
{
    if (field_0x11d != 1 && field_0x11d != 2) {
        return false;
    }
    if (wk.flag & 0x40) {
        return true;
    }
    return false;
}

void cEm38::setCritical()
{
    if (field_0x11d == 3) {
        r_no[0] = 1;
        r_no[1] = 0xF;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

bool cEm38::ckCritical()
{
    if (field_0x11d != 3) {
        return false;
    }
    if (wk.flag & 0x80) {
        return true;
    }
    return false;
}

bool cEm38::ckDown()
{
    if (field_0x11d != 0) {
        return false;
    }
    if (r_no[0] == 2 && r_no[1] == 0) {
        return true;
    }
    return false;
}

bool cEm38::ckShellClose()
{
    if (field_0x11d != 0) {
        return false;
    }
    if (wk.flag & 0x200) {
        return true;
    }
    return false;
}

/* The eye of the body. */
void Em38ObjSet(cEm38* em)
{
    EM38_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    wk->obj = NULL;
    if (em->field_0x11d != 0) {
        return;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    wk->obj = SetObj00(DataAdr(em->field_0x480, 81), DataAdr(em->field_0x480, 82), &pos, &ang);
    if (wk->obj) {
        wk->obj->sca.x = 1.3f;
        wk->obj->sca.y = 1.3f;
        wk->obj->sca.z = 1.3f;
        wk->obj->light_info.flag = 0x80;
        OyaSetObj00(wk->obj, em, 0x3A);
        wk->obj->atari_info.off();
    }
}

void Em38ObjMove(cEm38* em)
{
    EM38_WORK* wk = &em->wk;

    if (em->field_0x11d != 0) {
        return;
    }
    if (wk->obj == NULL) {
        return;
    }
    if (STA_CK(STATUS_FLAG_25) && em->hp > 0) {
        wk->obj->be_flag |= 2;
        wk->obj->field_0x156 = 0;
    } else {
        wk->obj->be_flag &= ~2;
        wk->obj->field_0x156 = 1;
    }
}

/* inline functions */
