/* The boss of room 332, the last one: a body on legs with claws and eyes on them, and another half that belongs to
   it. It is called Saddler here, who is in the texts, but nothing ties him to the number. */
#include "new.h"
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em31.h"
#include "act_btn.h"
#include "atari.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "ctrl14.h"
#include "dmg.h"
#include "debug.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "EtcModel.h"
#include "em_atck.h"
#include "em_door.h"
#include "em_set.h"
#include "em_shield.h"
#include "em_switch.h"
#include "em_wep.h"
#include "em_window.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_sub.h"
#include "espgen.h"
#include "espgen42.h"
#include "est.h"
#include "foot_shadow.h"
#include "game.h"
#include "geometry.h"
#include "sub.h"
#include "math.h"
#include "item.h"
#include "light.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_wep.h"
#include "obj10.h"
#include "obj12.h"
#include "obj13.h"
#include "obj15.h"
#include "obj16.h"
#include "obj1d.h"
#include "obj_pillar.h"
#include "pen_cloth.h"
#include "em_cloth.h"
#include "obj00.h"
#include "obj01.h"
#include "obj_wep.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "sce_at.h"
#include "sce_com.h"
#include "ps2snd.h"
#include "ps2mtx.h"
#include "quake.h"
#include "rnd.h"
#include "roomdata.h"
#include "route.h"

/* The functions of this file in their order; Em31_R1_1B = the state r_no[1] 0x1B. */
void Em31Init(cEm* em);
static void Em31DamageCk(cEm31* em);
static void Em31DamageCk2(cEm31* em);
static void Em31_R0_Init(cEm31* em);
static void Em31_R0_Move(cEm31* em);
static void Em31_R1_ck_none(cEm31* em);
static void Em31_R1_00(cEm31* em);
static void Em31_R1_01(cEm31* em);
static void Em31_R1_02(cEm31* em);
static void Em31_R1_03(cEm31* em);
static void Em31_R1_04(cEm31* em);
static void Em31_R1_07(cEm31* em);
static void Em31_R1_08(cEm31* em);
static void Em31_R1_05(cEm31* em);
static void Em31_R1_06(cEm31* em);
static void Em31_R1_09(cEm31* em);
static void Em31ActAvoid(cEm* e);
static void Em31PlAvoid(cPlayer* pl);
static void Em31PlAvoidCamera(cEm31* em);
static void Em31_R1_0A(cEm31* em);
static void Em31_R1_ck_0B(cEm31* em);
static void Em31_R1_0B(cEm31* em);
static void Em31_R1_0C(cEm31* em);
static void Em31PlCatch_00(cPlayer* pl);
static void Em31_R1_ck_0D(cEm31* em);
static void Em31_R1_0D(cEm31* em);
static void Em31_R1_0E(cEm31* em);
static void Em31PlCatch_01(cPlayer* pl);
static void Em31_R1_0F(cEm31* em);
static void Em31_R1_10(cEm31* em);
static void Em31_R1_11(cEm31* em);
static void Em31_R1_12(cEm31* em);
static void Em31_R1_16(cEm31* em);
static void Em31_R1_17(cEm31* em);
static void Em31_R1_18(cEm31* em);
static void Em31_R1_13(cEm31* em);
static void Em31_R1_14(cEm31* em);
static void Em31_R1_15(cEm31* em);
static void Em31_R1_19(cEm31* em);
static void Em31_R1_1A(cEm31* em);
static void Em31_R1_1B(cEm31* em);
static void Em31_R1_1C(cEm31* em);
static void Em31_R1_1D(cEm31* em);
static void Em31_R1_1E(cEm31* em);
static void Em31_R1_1F(cEm31* em);
static void Em31_R1_20(cEm31* em);
static void Em31_R1_21(cEm31* em);
static void Em31_R1_22(cEm31* em);
static void Em31_R0_Damage(cEm31* em);
static void Em31_R1_Dm_00(cEm31* em);
static void Em31_R1_Dm_01(cEm31* em);
static void Em31_R1_Dm_02(cEm31* em);
static void Em31_R1_Dm_03(cEm31* em);
static void Em31PlClimb(cPlayer* pl);
static void Em31ActClimb(cEm* e);
static void Em31_R0_Die(cEm31* em);
static void Em31_R1_Die_00(cEm31* em);
static void Em31RouteCk(cEm31* em);
static bool Em31AtkHitCk(cEm31* em, Vec* pos, Vec* old, u32 no);
static void Em31PlDamage(cPlayer* pl);
static void Em31PlDamageCamera(cEm31* em);
static void Em31BodyCk(cEm31* em);
static void Em31BodyMatSet(cEm31* em);
static void Em31TentacleMove(cEm31* em);
static void Em31EyeInit(cEm31* em);
static void Em31EyeMove(cEm31* em);
static bool Em31EyeCk(cEm31* em, u8 damage);
static void Em31BodyMatCopy(cEm31* em);
static void Em31TentacleMotSet(cEm31* em);
static int Em31GetDamage(cEm31* em);
static void Em31YarareSet(cEm31* em, int no);
static int Em31PillarCk(cEm31* em);
static int Em31PillarCk2(cEm31* em);
static void Em31PillarBreak(cEm31* em, Vec* pos);
static int Em31PillarCk3(cEm31* em);
static void Em31DamageEff(cEm31* em);
static void Em31DamageEff2(cEm31* em);
static void Em31TentacleSet(cEm31* em);
static void Em31FootSe(cEm31* em);
static bool Em31DashCk(cEm31* em);
static bool Em31CatchCk(cEm31* em, u32 flag);
static bool Em31AtkCk(cEm31* em);
static void Em31PosMove(cEm31* em, u32 no);
static bool Em31PlAreaCk(cEm31* em);
static void Em31PlDie();
static void Em31ObjSet(cEm31* em);
static void Em31ObjDispCk(cEm31* em);
static void Em31BreathSe(cEm31* em);
static void Em31VoiceStop(cEm31* em);

typedef void (*Em31Func)(cEm31* em);

/* By r_no[0]. */
static Em31Func Em31_R0_tbl[] = {
    Em31_R0_Init, Em31_R0_Move, Em31_R0_Damage, Em31_R0_Die,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em31Func Em31_R1_tbl[] = {
    Em31_R1_ck_none, Em31_R1_00,
    Em31_R1_ck_none, Em31_R1_01,
    Em31_R1_ck_none, Em31_R1_02,
    Em31_R1_ck_none, Em31_R1_03,
    Em31_R1_ck_none, Em31_R1_04,
    Em31_R1_ck_none, Em31_R1_05,
    Em31_R1_ck_none, Em31_R1_06,
    Em31_R1_ck_none, Em31_R1_07,
    Em31_R1_ck_none, Em31_R1_08,
    Em31_R1_ck_none, Em31_R1_09,
    Em31_R1_ck_none, Em31_R1_0A,
    Em31_R1_ck_0B, Em31_R1_0B,
    Em31_R1_ck_none, Em31_R1_0C,
    Em31_R1_ck_0D, Em31_R1_0D,
    Em31_R1_ck_none, Em31_R1_0E,
    Em31_R1_ck_none, Em31_R1_0F,
    Em31_R1_ck_none, Em31_R1_10,
    Em31_R1_ck_none, Em31_R1_11,
    Em31_R1_ck_none, Em31_R1_12,
    Em31_R1_ck_none, Em31_R1_13,
    Em31_R1_ck_none, Em31_R1_14,
    Em31_R1_ck_none, Em31_R1_15,
    Em31_R1_ck_none, Em31_R1_16,
    Em31_R1_ck_none, Em31_R1_17,
    Em31_R1_ck_none, Em31_R1_18,
    Em31_R1_ck_none, Em31_R1_19,
    Em31_R1_ck_none, Em31_R1_1A,
    Em31_R1_ck_none, Em31_R1_1B,
    Em31_R1_ck_none, Em31_R1_1C,
    Em31_R1_ck_none, Em31_R1_1D,
    Em31_R1_ck_none, Em31_R1_1E,
    Em31_R1_ck_none, Em31_R1_1F,
    Em31_R1_ck_none, Em31_R1_20,
    Em31_R1_ck_none, Em31_R1_21,
    Em31_R1_ck_none, Em31_R1_22,
};

static Em31Func Em31_Dm_tbl[] = {
    Em31_R1_Dm_00, Em31_R1_Dm_01, Em31_R1_Dm_02, Em31_R1_Dm_03,
};

static Em31Func Em31_Die_tbl[] = {
    Em31_R1_Die_00,
};

/* How hard its legs and claws hit. */
static ATK_INFO Em31_atk[] = {
    { 1200.0f, 8, 1100, 0, 10 },
    { 1200.0f, 8, 1100, 0, 10 },
    { 1500.0f, 8, 2000, 0, 10 },
    { 1500.0f, 8, 800, 0, 10 },
    { 1000.0f, 8, 1100, 0, 10 },
    { 1000.0f, 8, 800, 0, 10 },
    { 1000.0f, 8, 800, 0, 10 },
    { 500.0f, 8, 400, 0, 10 },
};

/* Which part takes whose place when a motion is mirrored. */
static s16 Em31_parts_tbl[] = {
      0,   1,   8,   9,  10,  11,  12,  13,   2,   3,   4,   5,   6,   7,  20,  21,
     22,  23,  24,  25,  14,  15,  16,  17,  18,  19,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  46,  47,  48,  38,  39,  40,  41,  42,  43,  44,  45,  35,  36,
     37,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};
static s16 Em31_parts_tbl2[] = {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  29,  30,
     31,  32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  14,  15,  16,
     17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119,
};

/* What the player holds while he climbs up. */
static cObjWep* Em31_pl_obj = NULL;

extern "C" void _prolog()
{
    EmInitFunc = Em31Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em31Init(cEm* em)
{
    new (em) cEm31;
}

static void Em31DamageCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    int damage;

    if (em->hp <= 0) {
        return;
    }
    if (wk->body && wk->body->hp <= 0) {
        em->hp = 0;
        return;
    }
    if (wk->body && !(wk->flag & 0x90) && wk->body->ckWeakDamage()) {
        damage = wk->body->getTotalDamage();
        wk->flag &= ~0x40;
        wk->berserk_time = 0;
        wk->dash_wait = 450;
        if (damage >= em->max_hp / 20) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        wk->down_time = 210;
        if (wk->flag & 0x1000) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        wk->down_type = 0;
        wk->flag |= 0x4000;
        return;
    }
    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            if (wk->smoke_wait == 0) {
                wk->smoke_wait = 120;
            }
            break;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
    }
    yarare = em->dmg_info.yarare;
    damage = Em31GetDamage(em);
    if (wk->body) {
        LifeDownSet2(wk->body, damage, 0, 0);
        if (Em31EyeCk(em, 0)) {
            LifeDownSet2(wk->body, damage, 0, 0);
        }
        em->hp = wk->body->hp;
    }
    Em31DamageEff(em);
    if (em->hp <= 0) {
        return;
    }
    if (wk->flag & 0x80) {
        return;
    }
    if (wk->flag & 0x10) {
        return;
    }
    switch (yarare->parts_no) {
    case 27:
        if (Em31EyeCk(em, 1)) {
            wk->down_time = 210;
            if (wk->flag & 0x1000) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            wk->down_type = 0;
            wk->flag |= 0x4000;
        }
        break;
    case 29:
        if (Em31EyeCk(em, 1)) {
            wk->down_time = 210;
            if (wk->flag & 0x1000) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            }
            wk->down_type = 1;
            wk->flag |= 0x4000;
        }
        break;
    case 31:
        if (Em31EyeCk(em, 1)) {
            wk->down_time = 210;
            if (wk->flag & 0x1000) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 2;
            }
            wk->down_type = 2;
            wk->flag |= 0x4000;
        }
        break;
    case 33:
        if (Em31EyeCk(em, 1)) {
            wk->down_time = 210;
            if (wk->flag & 0x1000) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 3;
            }
            wk->down_type = 3;
            wk->flag |= 0x4000;
        }
        break;
    default:
        switch (em->dmg_info.kind) {
        case WEP_LAUNCHER:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_HUNK_HAND_GRE:
        case WEP_KLAUSER_GRE_LIGHT:
        case WEP_KLAUSER_BLADE:
            wk->down_time = 90;
            if (wk->flag & 0x1000) {
                em->r_no[0] = 2;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            wk->down_type = 0;
            wk->flag |= 0x4000;
            break;
        case WEP_GRE_LIGHT:
            wk->shut_time = 90;
            break;
        case WEP_NONE:
        default:
            break;
        }
        break;
    }
}

static void Em31DamageCk2(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    int damage;

    if (em->hp <= 0) {
        return;
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 0x11;
    }
    yarare = em->dmg_info.yarare;
    damage = Em31GetDamage(em);
    LifeDownSet2(em, damage, 0, 0);
    /* FAKE: both arms are the same and the compiler joins them again; the game has the marks of such a pair, not what it asked. */
    if (em->hp <= 0) {
        if (yarare->parts_no == 12) {
            wk->flag |= 0x100;
            wk->total_damage += damage;
            wk->flag |= 0x2000;
        }
    } else {
        if (yarare->parts_no == 12) {
            wk->flag |= 0x100;
            wk->total_damage += damage;
            wk->flag |= 0x2000;
        }
    }
    Em31DamageEff2(em);
}

void cEm31::move()
{
    cEm31* em = this;
    EM31_WORK* wk = &em->wk;

    wk->flag &= ~0x100;
    if (em->r_no[0] != 0) {
        switch (em->type) {
        case 0:
        default:
            Em31DamageCk(em);
            break;
        case 1:
            Em31DamageCk2(em);
            break;
        }
    }
    wk->flag &= ~0x869F;
    if (wk->atk_wait) {
        wk->atk_wait--;
    }
    if (wk->act_wait) {
        wk->act_wait--;
    }
    if (!(wk->flag & 0x40)) {
        if (wk->dash_wait) {
            wk->dash_wait--;
        }
    }
    if (pPL->dmg_info.isDamage()) {
        wk->atk_wait = 60;
    }
    if (wk->shut_time) {
        wk->shut_time--;
    }
    Em31RouteCk(em);
    Em31_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    Em31EyeMove(em);
    switch (em->type) {
    case 0:
    default:
        em->partsWorldCalc();
        break;
    case 1:
        Em31BodyMatSet(em);
        break;
    }
    EmAtCheck(em);
    em->atari_info.move();
    SatMgr.check(em, 0);
    if (em->type == 0) {
        Em31ClothMove2(em, &wk->cloth0);
        Em31ClothMove3(em, &wk->cloth1);
        if (em->hp > 0) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x1D, 0, 0, em, NULL);
        }
    }
    Em31TentacleMove(em);
    Em31FootSe(em);
    Em31VoiceStop(em);
    Em31ObjDispCk(em);
}

static void Em31_R0_Init(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;

    switch (em->type) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 7)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        wk->field_0x948 = ModInfoMgr.create(DataAdr(em->motion_data, 5), DataAdr(em->motion_data, 7));
        if (wk->field_0x948) {
            em->addModel(wk->field_0x948);
        }
        em->parts_tbl = (s32)Em31_parts_tbl;
        for (parts = em->parts; parts; parts = parts->next_parts) {
            parts->flag |= 0x440;
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->motion_data, 8), DataAdr(em->motion_data, 7)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        em->parts_tbl = (s32)Em31_parts_tbl2;
        break;
    }
    em->setStatus(EM_STATUS_3);
    if (em->type == 0) {
        Em31ClothSet2(em, &wk->cloth0);
        Em31ClothSet3(em, &wk->cloth1);
    }
    em->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 2000.0f, 700.0f, 700.0f, 3000.0f, 1, 0x2000, 10);
    em->state.setFlag(1);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    if (em->type == 1) {
        em->atari_info.off();
    }
    switch (em->type) {
    case 0:
    default:
        YarareInit(em, 0.0f, 0.0f, 0.0f, 250.0f, 100.0f, 2, 1);
        YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 250.0f, 0.0f, 27, 1);
        YarareAdd(em, &wk->yarare[1], 0.0f, 0.0f, 0.0f, 250.0f, 0.0f, 29, 1);
        YarareAdd(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 250.0f, 0.0f, 31, 1);
        YarareAdd(em, &wk->yarare[3], 0.0f, 0.0f, 0.0f, 250.0f, 0.0f, 33, 1);
        YarareAdd(em, &wk->yarare[4], 0.0f, -200.0f, 0.0f, 250.0f, 200.0f, 52, 1);
        YarareAdd(em, &wk->yarare[5], 0.0f, -200.0f, 0.0f, 250.0f, 200.0f, 53, 1);
        YarareAdd(em, &wk->yarare[6], 0.0f, -200.0f, 0.0f, 250.0f, 200.0f, 54, 1);
        YarareAdd(em, &wk->yarare[7], 0.0f, -200.0f, 0.0f, 250.0f, 200.0f, 55, 1);
        YarareAdd(em, &wk->yarare[8], 0.0f, -200.0f, 0.0f, 250.0f, 200.0f, 56, 1);
        YarareAdd(em, &wk->yarare[9], -200.0f, 0.0f, 0.0f, 150.0f, 200.0f, 3, 3);
        YarareAdd(em, &wk->yarare[10], -1000.0f, 0.0f, 0.0f, 200.0f, 1000.0f, 4, 3);
        YarareAdd(em, &wk->yarare[11], -1000.0f, 0.0f, 0.0f, 200.0f, 1000.0f, 5, 3);
        YarareAdd(em, &wk->yarare[12], -1000.0f, 0.0f, 0.0f, 150.0f, 1000.0f, 6, 3);
        YarareAdd(em, &wk->yarare[13], -3000.0f, 0.0f, 0.0f, 150.0f, 3000.0f, 7, 3);
        YarareAdd(em, &wk->yarare[14], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 9, 3);
        YarareAdd(em, &wk->yarare[15], 0.0f, 0.0f, 0.0f, 200.0f, 1000.0f, 10, 3);
        YarareAdd(em, &wk->yarare[16], 0.0f, 0.0f, 0.0f, 200.0f, 1000.0f, 11, 3);
        YarareAdd(em, &wk->yarare[17], 0.0f, 0.0f, 0.0f, 150.0f, 1000.0f, 12, 3);
        YarareAdd(em, &wk->yarare[18], 0.0f, 0.0f, 0.0f, 150.0f, 3000.0f, 13, 3);
        YarareAdd(em, &wk->yarare[19], -200.0f, 0.0f, 0.0f, 150.0f, 200.0f, 15, 3);
        YarareAdd(em, &wk->yarare[20], -1000.0f, 0.0f, 0.0f, 200.0f, 1000.0f, 16, 3);
        YarareAdd(em, &wk->yarare[21], -1000.0f, 0.0f, 0.0f, 200.0f, 1000.0f, 17, 3);
        YarareAdd(em, &wk->yarare[22], -1000.0f, 0.0f, 0.0f, 150.0f, 1000.0f, 18, 3);
        YarareAdd(em, &wk->yarare[23], -3000.0f, 0.0f, 0.0f, 150.0f, 3000.0f, 19, 3);
        YarareAdd(em, &wk->yarare[24], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 21, 3);
        YarareAdd(em, &wk->yarare[25], 0.0f, 0.0f, 0.0f, 200.0f, 1000.0f, 22, 3);
        YarareAdd(em, &wk->yarare[26], 0.0f, 0.0f, 0.0f, 200.0f, 1000.0f, 23, 3);
        YarareAdd(em, &wk->yarare[27], 0.0f, 0.0f, 0.0f, 150.0f, 1000.0f, 24, 3);
        YarareAdd(em, &wk->yarare[28], 0.0f, 0.0f, 0.0f, 150.0f, 3000.0f, 25, 3);
        break;
    case 1:
        YarareInit(em, 0.0f, 0.0f, 0.0f, 300.0f, 0.0f, 12, 0);
        YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 200.0f, 0.0f, 13, 1);
        YarareAdd(em, &wk->yarare[1], 0.0f, 0.0f, 0.0f, 150.0f, 500.0f, 2, 1);
        YarareAdd(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 3, 1);
        YarareAdd(em, &wk->yarare[3], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 4, 1);
        YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 5, 1);
        YarareAdd(em, &wk->yarare[5], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 6, 1);
        YarareAdd(em, &wk->yarare[6], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 7, 1);
        YarareAdd(em, &wk->yarare[7], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 8, 1);
        YarareAdd(em, &wk->yarare[8], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 9, 1);
        YarareAdd(em, &wk->yarare[9], 0.0f, 0.0f, 0.0f, 170.0f, 300.0f, 10, 1);
        YarareAdd(em, &wk->yarare[10], 0.0f, 0.0f, 0.0f, 200.0f, 300.0f, 11, 1);
        YarareAdd(em, &wk->yarare[11], -200.0f, 0.0f, 0.0f, 150.0f, 200.0f, 17, 3);
        YarareAdd(em, &wk->yarare[12], -200.0f, 0.0f, 0.0f, 150.0f, 200.0f, 18, 3);
        YarareAdd(em, &wk->yarare[13], -200.0f, 0.0f, 0.0f, 150.0f, 200.0f, 19, 3);
        YarareAdd(em, &wk->yarare[14], -200.0f, 0.0f, 0.0f, 150.0f, 200.0f, 20, 3);
        YarareAdd(em, &wk->yarare[15], -200.0f, 0.0f, 0.0f, 150.0f, 200.0f, 21, 3);
        YarareAdd(em, &wk->yarare[16], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 32, 3);
        YarareAdd(em, &wk->yarare[17], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 33, 3);
        YarareAdd(em, &wk->yarare[18], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 34, 3);
        YarareAdd(em, &wk->yarare[19], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 35, 3);
        YarareAdd(em, &wk->yarare[20], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 36, 3);
        YarareAdd(em, &wk->yarare[21], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 47, 5);
        YarareAdd(em, &wk->yarare[22], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 48, 5);
        YarareAdd(em, &wk->yarare[23], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 49, 5);
        YarareAdd(em, &wk->yarare[24], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 50, 5);
        YarareAdd(em, &wk->yarare[25], 0.0f, 0.0f, 0.0f, 150.0f, 200.0f, 51, 5);
        break;
    }
    em->setTarget(1, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->motion_data, 9), 0x29, ESP_DATALOAD_FLG_0);
    wk->core_kind = EspPullCoreKind();
    wk->flag = 0;
    wk->field_0x824 = 0;
    wk->atk_wait = 0;
    wk->dash_wait = 450;
    wk->berserk_time = 0;
    wk->pillar = NULL;
    wk->field_0xacc = 0;
    wk->parent = NULL;
    wk->body = NULL;
    switch (em->type) {
    case 0:
    default:
        Em31EyeInit(em);
        Em31ObjSet(em);
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 64), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        break;
    case 1:
        Em31ObjSet(em);
        em->r_no[0] = 1;
        em->r_no[1] = 17;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 92), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        break;
    }
    Em31_R0_Move(em);
}

static void Em31_R0_Move(cEm31* em)
{
    Em31_R1_tbl[em->r_no[1] * 2](em);
    Em31_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em31_R1_ck_none(cEm31* em)
{
}

static void Em31_R1_00(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x200;
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 64), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (!(em->em_flag & 1)) {
            break;
        }
        em->r_no[2]++;
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 64), NULL, 0, 1, 0);
        em->setStatus(EM_STATUS_5);
        EstSet(em, -1, NULL, NULL, 0x29, 0x26, 1, wk->core_kind, em, NULL);
        em->r_no[2]++;
    case 3:
        if (em->motion.seq_frame > 400.0f - 0.3f && em->motion.seq_frame < 400.0f + 0.3f) {
            Em31TentacleSet(em);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em31_R1_01(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x40) {
            MotionSetCore(em, &em->motion, EmMotion(em, 55), NULL, 30, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
        }
        em->atari_info.on();
        wk->timer = (u8)(Rnd() % 60) + 90;
        if (pG->rank < 4) {
            wk->timer = (u8)(Rnd() % 60) + 120;
        }
        if (pG->rank < 2) {
            wk->timer = (u8)(Rnd() % 60) + 150;
        }
        if (pG->rank >= 7) {
            wk->timer = (u8)(Rnd() % 60) + 45;
        }
        if (pG->rank == 10) {
            wk->timer = 0;
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em31AtkCk(em)) {
            break;
        }
        if (wk->body && wk->body->ckAtkHit()) {
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            wk->timer = (u8)(Rnd() % 60) + 90;
        }
        if (wk->timer) {
            wk->timer--;
            break;
        }
        if (em->pl_dist > 8000.0f * 8000.0f) {
            float height = ABSF(em->pos.y - pPL->pos.y);
            if (wk->dash_wait == 0 && wk->target_ang_abs < RAD(30.0f) && height < 100.0f && !(wk->flag & 0x40) && pG->rank >= 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (wk->route_ang_abs > RAD(45.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em31PillarCk3(em)) {
        return;
    }
    if (Em31DashCk(em)) {
        return;
    }
    if (Em31CatchCk(em, 0)) {
        wk->throw_count = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em31_R1_02(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec old;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x40) {
            MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 10, 5, 3);
            wk->timer = 5;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 11), EmMotion(em, 12), 10, 5, 3);
            wk->timer = 2;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, PI / 64.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
                if (em->pl_dist > 8000.0f * 8000.0f) {
                    float height = ABSF(em->pos.y - pPL->pos.y);
                    if (wk->dash_wait == 0 && wk->target_ang_abs < RAD(30.0f) && height < 100.0f && !(wk->flag & 0x40) && pG->rank >= 2) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 5;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                        break;
                    }
                }
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (Em31AtkCk(em)) {
            break;
        }
        if (em->motion.seq_flag & 1) {
            parts = em->getPartsPtr(7);
            old = em->pos;
            pos = parts->world;
            pos.y += 500.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            EstSet(NULL, -1, &parts->world, NULL, 0x29, 0x11, 0, 0, NULL, NULL);
        }
        if (em->motion.seq_flag & 2) {
            parts = em->getPartsPtr(13);
            old = em->pos;
            pos = parts->world;
            pos.y += 500.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            EstSet(NULL, -1, &parts->world, NULL, 0x29, 0x11, 0, 0, NULL, NULL);
        }
        if (wk->target_ang_abs > RAD(45.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->pl_dist < 3500.0f * 3500.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->body && wk->body->ckAtkHit()) {
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em31PillarCk3(em)) {
        return;
    }
    if (Em31DashCk(em)) {
        return;
    }
    if (Em31CatchCk(em, 0)) {
        wk->throw_count = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em31_R1_03(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec old;
    cParts* parts;

    wk->flag |= 0x8000;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 60), EmMotion(em, 61), 10, 5, 3);
        if (wk->body) {
            wk->body->setDashAtk();
        }
        wk->timer = 5;
        if (pG->rank < 4) {
            wk->timer = 3;
        }
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, PI / 64.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (wk->timer == 0) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->timer--;
            if (wk->target_ang_abs > RAD(135.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (wk->target_ang_abs > RAD(135.0f)) {
            if (Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                if (wk->body) {
                    wk->body->setWait();
                }
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (wk->body && wk->body->ckAtkHit() && wk->timer > 0) {
            wk->timer = 1;
        }
        if (em->motion.seq_flag & 1) {
            parts = em->getPartsPtr(7);
            old = em->pos;
            pos = parts->world;
            pos.y += 500.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            EstSet(NULL, -1, &parts->world, NULL, 0x29, 0x11, 0, 0, NULL, NULL);
        }
        if (em->motion.seq_flag & 2) {
            parts = em->getPartsPtr(13);
            old = em->pos;
            pos = parts->world;
            pos.y += 500.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            EstSet(NULL, -1, &parts->world, NULL, 0x29, 0x11, 0, 0, NULL, NULL);
        }
        break;
    }
    if (Em31CatchCk(em, 0)) {
        wk->throw_count = 0;
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

static void Em31_R1_04(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->target_ang_abs > RAD(135.0f) || em->r_no[3]) {
            if (wk->target_ang < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 10, 0x41, 0);
            }
        } else if (wk->target_ang_abs > RAD(60.0f)) {
            if (wk->target_ang < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, 0x41, 0);
            }
        } else {
            if (wk->target_ang < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 0x41, 0);
            }
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em31CatchCk(em, 0)) {
                wk->throw_count = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->flag & 0x40) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (em->pl_dist > 8000.0f * 8000.0f) {
                float height = ABSF(em->pos.y - pPL->pos.y);
                if (wk->dash_wait == 0 && wk->target_ang_abs < RAD(30.0f) && height < 100.0f && !(wk->flag & 0x40) && pG->rank >= 2) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 5;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em31_R1_07(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    float ang;
    float pl_ang;
    float pl_ang_abs;
    float turn;
    float turn_abs;
    int side;
    int no;

    side = 1;
    if (em->pos.x > -44000.0f) {
        side = 0;
    }
    ang = -RAD(90.0f);
    if (side) {
        ang = RAD(90.0f);
    }
    pl_ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    pl_ang_abs = ABSF(pl_ang);
    if (em->r_no[2] == 0) {
        turn_abs = ABSF(Muku2(em->ang.y, ang, PI));
        if (turn_abs < RAD(15.0f)) {
            em->r_no[2] = 2;
        }
    }
    wk->flag &= ~0x40;
    wk->berserk_time = 0;
    wk->dash_wait = 450;
    switch (em->r_no[2]) {
    case 0: {
        turn = Muku2(em->ang.y, ang, PI);
        turn_abs = ABSF(turn);
        if (turn_abs > RAD(135.0f)) {
            if (turn < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 10, 0x41, 0);
            }
        } else if (turn_abs > RAD(60.0f)) {
            if (turn < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, 0x41, 0);
            }
        } else {
            if (turn < 0.0f) {
                MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 10, 0x41, 0);
            }
        }
        em->r_no[2]++;
    }
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (pl_ang > 0.0f) {
            MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 63), 10, 0x45, 3);
            wk->dir = 1;
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 62), EmMotion(em, 63), 10, 5, 3);
            wk->dir = 0;
        }
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku2(em->ang.y, ang, PI / 16.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (pl_ang_abs < RAD(5.0f)) {
            em->r_no[2] = 4;
            break;
        }
        if (!Em31CatchCk(em, 1)) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (Em31PlAreaCk(em)) {
            wk->jump_pos = em->pos;
            if (side) {
                wk->jump_pos.x = -35500.0f;
                wk->jump_pos.y = 15861.0f;
            } else {
                wk->jump_pos.x = -52600.0f;
                wk->jump_pos.y = 17361.0f;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pPL->pos.x > -31000.0f || pPL->pos.z < 55000.0f) {
            wk->jump_pos = em->pos;
            if (side) {
                wk->jump_pos.x = -35500.0f;
                wk->jump_pos.y = 15861.0f;
            } else {
                wk->jump_pos.x = -52600.0f;
                wk->jump_pos.y = 17361.0f;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->dir) {
            if (pl_ang < 0.0f) {
                em->r_no[2] = 2;
                break;
            }
        } else {
            if (pl_ang > 0.0f) {
                em->r_no[2] = 2;
                break;
            }
        }
        if (wk->body && wk->body->ckAtkEnable()) {
            no = Em31PillarCk2(em);
            if (no) {
                wk->body->setAtk(0);
                wk->body->r_no[3] = no;
                em->r_no[2] = 8;
            }
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 5:
        em->ang.y += Muku2(em->ang.y, ang, PI / 16.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (!Em31CatchCk(em, 1)) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->atk_wait == 0 && wk->body && wk->body->ckAtkEnable()) {
            em->r_no[2]++;
            break;
        }
        if (pl_ang_abs > RAD(10.0f)) {
            em->r_no[2] = 2;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 28), NULL, 30, 1, 0);
        if (wk->body) {
            wk->body->setPillarThrow();
        }
        wk->throw_count++;
        em->r_no[2]++;
    case 7:
        em->ang.y += Muku2(em->ang.y, ang, PI / 16.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            if (Rnd() % 10 >= 7 || wk->throw_count >= 3) {
                wk->jump_pos = em->pos;
                if (side) {
                    wk->jump_pos.x = -35500.0f;
                    wk->jump_pos.y = 15861.0f;
                } else {
                    wk->jump_pos.x = -52600.0f;
                    wk->jump_pos.y = 17361.0f;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2] = 2;
            }
        }
        break;
    case 8:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
        wk->timer = 90;
        em->r_no[2]++;
    case 9:
        em->ang.y += Muku2(em->ang.y, ang, PI / 16.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2] = 4;
        }
        break;
    }
}

static void Em31_R1_08(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;

    wk->flag |= 0x80;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 24), 10, 0, 0);
        if (wk->body) {
            wk->body->setJump();
        }
        PSVECSubtract(&wk->jump_pos, &em->pos, &wk->jump_move);
        EstSet(em, -1, NULL, NULL, 0x29, 0x18, 0, 0, em, NULL);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 2) {
            Vec move;
            PSVECScale(&wk->jump_move, &move, 0.1f);
            PSVECAdd(&em->pos, &move, &em->pos);
            PSVECSubtract(&wk->jump_move, &move, &wk->jump_move);
            em->atari_info.off();
        } else {
            em->atari_info.on();
        }
        if (em->motion.seq_flag & 1) {
            Vec pos;
            Vec old;
            pos = em->pos;
            old = em->pos;
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 4);
            parts = em->getPartsPtr(6);
            pos.x = -3000.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->mat, &pos, &pos);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            parts = em->getPartsPtr(12);
            pos.x = -3000.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->mat, &pos, &pos);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            parts = em->getPartsPtr(18);
            pos.x = -3000.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->mat, &pos, &pos);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
            parts = em->getPartsPtr(24);
            pos.x = -3000.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(parts->mat, &pos, &pos);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, 0);
        }
        if (MotionMove(em, NULL)) {
            if (wk->target_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em31_R1_05(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x8000;
    wk->berserk_time = 300;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 51), EmMotion(em, 52), 30, 1, 0);
        if (wk->body) {
            wk->body->setBerserkStart();
        }
        wk->flag |= 0x40;
        wk->dash_wait = 450;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->route_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em31_R1_06(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->dash_wait = 450;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 53), NULL, 30, 1, 0);
        wk->flag &= ~0x40;
        if (wk->body) {
            wk->body->setBerserkEnd();
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->route_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em31_R1_09(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec old;
    Vec pl_pos;
    Mtx mat;
    void* mot;
    void* mot2;
    u32 flag;
    cParts* parts;

    PSMTXInverse(em->mat, mat);
    PSMTXMultVec(mat, &pPL->pos, &pl_pos);
    switch (em->r_no[2]) {
    case 0:
        if (pl_pos.x > -300.0f && pl_pos.x < 300.0f) {
            em->r_no[3] = Rnd() % 3;
        } else {
            em->r_no[3] = 2;
        }
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 37);
            mot2 = EmMotion(em, 38);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 37);
            mot2 = EmMotion(em, 38);
            flag = 0x41;
            break;
        case 2:
            mot = EmMotion(em, 39);
            mot2 = EmMotion(em, 40);
            flag = 1;
            break;
        }
        if (wk->body) {
            wk->body->setStamp(em->r_no[3]);
        }
        MotionSetCore(em, &em->motion, mot, mot2, 10, flag, 0);
        wk->hit = 0;
        wk->avoid = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->hit && wk->flag & 0x40) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->hit) {
                wk->atk_wait = 60;
                if (pG->rank < 4) {
                    wk->atk_wait = 90;
                }
                if (pG->rank < 2) {
                    wk->atk_wait = 120;
                }
                if (pG->rank >= 7) {
                    wk->atk_wait = 30;
                }
                if (pG->rank >= 10) {
                    wk->atk_wait = 0;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        u32 no = 1;
        if (em->r_no[3] == 2) {
            no = 2;
        }
        if (em->motion.seq_flag & 1) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(12);
                pos.x = 3000.0f;
            } else {
                parts = em->getPartsPtr(6);
                pos.x = -3000.0f;
            }
            pos.y = 0.0f;
            pos.z = 0.0f;
            old = em->pos;
            PSMTXMultVec(parts->mat, &pos, &pos);
            EstSet(NULL, -1, &pos, NULL, 0x29, 0x10, 0, 0, NULL, NULL);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, no);
        }
        if (em->motion.seq_flag & 2) {
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(6);
                pos.x = -3000.0f;
            } else {
                parts = em->getPartsPtr(12);
                pos.x = 3000.0f;
            }
            pos.y = 0.0f;
            pos.z = 0.0f;
            old = em->pos;
            PSMTXMultVec(parts->mat, &pos, &pos);
            EstSet(NULL, -1, &pos, NULL, 0x29, 0x10, 0, 0, NULL, NULL);
            pos.y += 250.0f;
            Em31AtkHitCk(em, &pos, &old, no);
        }
        if (em->motion.seq_flag & 4 && wk->hit == 0 && wk->avoid == 0 && pl_pos.x > -2500.0f && pl_pos.x < 2500.0f && pl_pos.y > -500.0f &&
            pl_pos.y < 500.0f && pl_pos.z > 0.0f && pl_pos.z < 5000.0f) {
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em31ActAvoid, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    }
}

static void Em31ActAvoid(cEm* e)
{
    cEm31* em = (cEm31*)e;
    EM31_WORK* wk = &em->wk;

    wk->avoid = 1;
    SetPlDamage(em, Em31PlAvoid);
}

static void Em31PlAvoid(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        if (pl->r_no[3]) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 109), EmMotion(pl, 110), 3, 0x41, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 109), EmMotion(pl, 110), 3, 1, 0);
        }
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->work0 = 50;
        pl->work1 = 15;
        pl->r_no[2]++;
    case 1:
        Em31PlAvoidCamera((cEm31*)pl->catch_em);
        if (pl->work1) {
            pl->ang.y += Muku(&pl->pos, &pl->catch_em->pos, pl->ang.y, PI / 16.0f);
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        MotionMove(pl, NULL);
        if (pl->motion.seq_frame > 12.0f - 0.3f && pl->motion.seq_frame < 12.0f + 0.3f) {
            EstSet(NULL, -1, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pl->work0) {
            pl->work0--;
        } else {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em31PlAvoidCamera(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    Vec hit;
    Vec dir;
    float dis;

    wk->camera.fovy = cam->fovy;
    pos.x = -376.0f;
    pos.y = 575.0f;
    pos.z = -1831.0f;
    target.x = -244.0f;
    target.y = 809.0f;
    target.z = 52.6f;
    PSMTXMultVec(pPL->mat, &pos, &pos);
    PSMTXMultVec(pPL->mat, &target, &target);
    PosToPos(&cam->target, &target, &wk->camera.target, 1.0f);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 1.0f);
    if (EatMgr.hitCheck(wk->camera.target, wk->camera.pos, &hit, NULL, 0x8000, 0)) {
        PSVECSubtract(&hit, &wk->camera.target, &dir);
        dis = SQRTF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        dis -= 250.0f;
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            PSVECNormalize(&dir, &dir);
        }
        PSVECScale(&dir, &dir, dis);
        PSVECAdd(&wk->camera.target, &dir, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em31_R1_0A(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec old;
    void* mot;
    void* mot2;
    u32 flag;
    cParts* parts;

    switch (em->r_no[2]) {
    case 0:
        em->r_no[3] = Rnd() & 1;
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 35);
            mot2 = EmMotion(em, 36);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 35);
            mot2 = EmMotion(em, 36);
            flag = 0x41;
            break;
        }
        if (wk->body) {
            wk->body->setWait();
        }
        MotionSetCore(em, &em->motion, mot, mot2, 10, flag, 0);
        if (wk->body) {
            wk->body->setVoice(0x19, 90);
        }
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->hit && wk->flag & 0x40) {
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->hit) {
                wk->atk_wait = 60;
                if (pG->rank < 4) {
                    wk->atk_wait = 90;
                }
                if (pG->rank < 2) {
                    wk->atk_wait = 120;
                }
                if (pG->rank >= 7) {
                    wk->atk_wait = 30;
                }
                if (pG->rank >= 10) {
                    wk->atk_wait = 0;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 2) {
            old = em->pos;
            if (em->motion.flag & 0x40) {
                parts = em->getPartsPtr(6);
                pos.x = -3000.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->mat, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
                pos.x = -2500.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->mat, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
                pos.x = -2000.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->mat, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
            } else {
                parts = em->getPartsPtr(12);
                pos.x = 3000.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->mat, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
                pos.x = 2500.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->mat, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
                pos.x = 2000.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSMTXMultVec(parts->mat, &pos, &pos);
                pos.y += 250.0f;
                Em31AtkHitCk(em, &pos, &old, 3);
            }
        }
        break;
    }
}

static void Em31_R1_ck_0B(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (wk->body && wk->body->motion.seq_flag & 2 && !pPL->dmg_info.isDamage() && pG->pl_life > 0 && !(wk->flag & 0x4000) && wk->body->hp > 0 && em->hp > 0) {
        cParts* parts = wk->body->getPartsPtr(13);
        if (SQ_DIST_XZ(&pPL->pos, &parts->world) > 1500.0f * 1500.0f) {
            return;
        }
        pPL->dmg_info.time = 2;
        em->dmg_info.time = 2;
        wk->body->dmg_info.time = 2;
        em->r_no[0] = 1;
        em->r_no[1] = 0xC;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->body->dmg_info.flag = 0;
        VibSetData(DataAdr(pG->core_data, 7), 11, 1);
    }
}

static void Em31_R1_0B(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), NULL, 10, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x20, 0, 0, em, NULL);
        if (wk->body) {
            wk->body->setCatch();
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em31_R1_0C(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        Em31PosMove(em, 0);
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 27), 0, 1, 0);
        SetPlDamage(em, Em31PlCatch_00);
        if (wk->body) {
            wk->body->setCatchHit();
        }
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->atari_info.on();
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            wk->flag &= ~0x40;
            wk->berserk_time = 0;
            wk->dash_wait = 450;
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em31PlCatch_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        pl->pos.x = 0.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = 4500.0f;
        PSMTXMultVec(pl->catch_em->mat, &pl->pos, &pl->pos);
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 116), NULL, 0, 1, 0);
        PlSetFace(1);
        EstSet(pl, -1, NULL, NULL, 0x29, 0x36, 0, 0, pl, NULL);
        SndCall(1, 0xC, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->atari_info.off();
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL) && pG->pl_life > 0) {
            pl->r_no[2]++;
            break;
        }
        if (pl->motion.seq_frame > 86.0f - 0.3f && pl->motion.seq_frame < 86.0f + 0.3f) {
            SndCall(8, 0x2E, &pl->pos, pl->catch_em->id, 0, pl);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
            LifeDownSet(pPL, 900, 0);
            if (pG->pl_life > 0) {
                PlSetDamageSe(0);
            } else {
                PlSetDamageSe(13);
            }
        }
        if (pl->motion.seq_frame > 102.0f - 0.3f && pl->motion.seq_frame < 102.0f + 0.3f) {
            SndCall(5, 4, &pl->pos, 0, 0, pl);
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 115), NULL, 5, 1, 0);
        EstSet(pl, -1, NULL, NULL, 0x29, 0x38, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.seq_frame > 29.0f - 0.3f && pl->motion.seq_frame < 29.0f + 0.3f) {
            SndCall(1, 4, &pl->getPartsPtr(4)->world, 0, 0, pl);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em31_R1_ck_0D(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (wk->body && wk->body->motion.seq_flag & 2 && !pPL->dmg_info.isDamage() && pG->pl_life > 0 && !(wk->flag & 0x4000) && wk->body->hp > 0 && em->hp > 0) {
        cParts* parts = wk->body->getPartsPtr(11);
        if (SQ_DIST_XZ(&pPL->pos, &parts->world) > 2000.0f * 2000.0f) {
            return;
        }
        pPL->dmg_info.time = 2;
        em->dmg_info.time = 2;
        wk->body->dmg_info.time = 2;
        em->r_no[0] = 1;
        em->r_no[1] = 0xE;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->body->dmg_info.flag = 0;
        VibSetData(DataAdr(pG->core_data, 7), 11, 1);
    }
}

static void Em31_R1_0D(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), NULL, 10, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x20, 0, 0, em, NULL);
        if (wk->body) {
            wk->body->setStepCatch();
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            wk->flag &= ~0x40;
            wk->berserk_time = 0;
            wk->dash_wait = 450;
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em31_R1_0E(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        Em31PosMove(em, 0);
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 27), 0, 1, 0);
        SetPlDamage(em, Em31PlCatch_01);
        if (wk->body) {
            wk->body->setStepCatchHit();
        }
        wk->timer = 30;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->atari_info.on();
        }
        if (MotionMove(em, NULL)) {
            em->atari_info.on();
            wk->flag &= ~0x40;
            wk->berserk_time = 0;
            wk->dash_wait = 450;
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em31PlCatch_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        pl->pos.x = 0.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = 4500.0f;
        PSMTXMultVec(pl->catch_em->mat, &pl->pos, &pl->pos);
        pl->ang.y = pl->catch_em->ang.y + PI;
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 114), NULL, 0, 1, 0);
        PlSetFace(1);
        EstSet(pl, -1, NULL, NULL, 0x29, 0x37, 0, 0, pl, NULL);
        SndCall(1, 0xC, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->atari_info.off();
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL) && pG->pl_life > 0) {
            pl->r_no[2]++;
            break;
        }
        if (pl->motion.seq_frame > 86.0f - 0.3f && pl->motion.seq_frame < 86.0f + 0.3f) {
            SndCall(8, 0x2E, &pl->pos, pl->catch_em->id, 0, pl);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
            LifeDownSet(pPL, 900, 0);
            if (pG->pl_life > 0) {
                PlSetDamageSe(0);
            } else {
                PlSetDamageSe(13);
            }
        }
        if (pl->motion.seq_frame > 102.0f - 0.3f && pl->motion.seq_frame < 102.0f + 0.3f) {
            SndCall(5, 4, &pl->pos, 0, 0, pl);
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 115), NULL, 5, 1, 0);
        EstSet(pl, -1, NULL, NULL, 0x29, 0x38, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.seq_frame > 29.0f - 0.3f && pl->motion.seq_frame < 29.0f + 0.3f) {
            SndCall(1, 4, &pl->getPartsPtr(4)->world, 0, 0, pl);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em31_R1_0F(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    float ang;
    float ang_abs;
    u32 no;

    GetPlPos(&pos, 18.0f, NULL);
    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&em->pos, &pos, em->ang.y, PI);
        ang_abs = fabsf(ang);
        no = 0;
        if (ang_abs > RAD(20.0f)) {
            no = 1;
        }
        if (ang_abs > RAD(90.0f)) {
            no = 3;
            if (ang < 0.0f) {
                no = 2;
            }
        }
        if (em->r_no[3]) {
            no = em->r_no[3];
        }
        switch (no) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 30, 1, 0);
            if (wk->body) {
                wk->body->setAtk(0);
            }
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 29), EmMotion(em, 30), 30, 1, 0);
            if (wk->body) {
                wk->body->setAtk(1);
            }
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 33), EmMotion(em, 34), 30, 1, 0);
            if (wk->body) {
                wk->body->setAtk(2);
            }
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 33), EmMotion(em, 34), 30, 0x41, 0);
            if (wk->body) {
                wk->body->setAtk(3);
            }
            break;
        case 4:
            MotionSetCore(em, &em->motion, EmMotion(em, 29), EmMotion(em, 30), 30, 0x41, 0);
            if (wk->body) {
                wk->body->setAtk(4);
            }
            break;
        }
        em->r_no[2]++;
    case 1:
        if (wk->body->ckAtkHit()) {
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->target_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->atk_wait) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em31_R1_10(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;

    GetPlPos(&pos, 18.0f, NULL);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 14), 30, 1, 0);
        if (wk->body) {
            wk->body->setAtk(0);
        }
        em->r_no[2]++;
    case 1:
        if (wk->body->ckAtkHit()) {
            wk->atk_wait = 60;
            if (pG->rank < 4) {
                wk->atk_wait = 90;
            }
            if (pG->rank < 2) {
                wk->atk_wait = 120;
            }
            if (pG->rank >= 7) {
                wk->atk_wait = 30;
            }
            if (pG->rank >= 10) {
                wk->atk_wait = 0;
            }
        }
        if (MotionMove(em, NULL)) {
            if (wk->target_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->atk_wait) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em31_R1_11(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 92), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (!(em->em_flag & 1)) {
            break;
        }
        em->r_no[2]++;
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 92), NULL, 0, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x24, 1, wk->core_kind, em, NULL);
        EstSet(NULL, -1, NULL, NULL, 0x29, 0x25, 1, wk->core_kind, em, NULL);
        em->setStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_12(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    void* mot;
    u32 rate;
    int berserk;

    Em31BodyCk(em);
    wk->atk_enable = 1;
    switch (em->r_no[2]) {
    case 0:
        mot = EmMotion(em, 68);
        wk->dir = 0;
        if (wk->parent) {
            if (wk->parent->ckBerserk()) {
                mot = EmMotion(em, 69);
                wk->dir = 1;
            }
            if (wk->parent->ckEyeBreak()) {
                mot = EmMotion(em, 106);
                wk->dir = 0;
            }
        }
        rate = 10;
        if (em->r_no[3]) {
            rate = 0;
        }
        MotionSetCore(em, &em->motion, mot, NULL, rate, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        berserk = 0;
        if (wk->parent && (wk->parent->ckBerserk() || wk->parent->ckEyeBreak())) {
            berserk = 1;
        }
        if (wk->dir != berserk) {
            em->r_no[2] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
    if (wk->parent && (wk->parent->ckBerserk() || wk->parent->ckEyeBreak())) {
        Em31YarareSet(em, 1);
    }
    Em31BreathSe(em);
}

static void Em31_R1_16(cEm31* em)
{
    void* mot;
    void* mot2;
    u32 flag;
    u32 rate;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 103);
            mot2 = NULL;
            flag = 1;
            rate = 10;
            break;
        case 1:
            mot = EmMotion(em, 103);
            mot2 = NULL;
            flag = 0x41;
            rate = 10;
            break;
        case 2:
            mot = EmMotion(em, 102);
            mot2 = NULL;
            flag = 1;
            rate = 0;
            break;
        }
        em->setVoice(0x19, 2);
        MotionSetCore(em, &em->motion, mot, mot2, rate, flag, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->r_no[3] == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em31YarareSet(em, 0);
    Em31BreathSe(em);
}

static void Em31_R1_17(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    void* mot;
    void* mot2;
    u32 flag;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        switch (em->r_no[3]) {
        case 0:
        default:
            mot = EmMotion(em, 71);
            mot2 = EmMotion(em, 72);
            flag = 1;
            break;
        case 1:
            mot = EmMotion(em, 73);
            mot2 = EmMotion(em, 74);
            flag = 1;
            break;
        case 2:
            mot = EmMotion(em, 75);
            mot2 = EmMotion(em, 76);
            flag = 1;
            break;
        case 3:
            mot = EmMotion(em, 75);
            mot2 = EmMotion(em, 76);
            flag = 0x41;
            break;
        case 4:
            mot = EmMotion(em, 73);
            mot2 = EmMotion(em, 74);
            flag = 0x41;
            break;
        }
        MotionSetCore(em, &em->motion, mot, mot2, 3, flag, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x1A, 0, 0, em, NULL);
        em->setVoice(0x19, 2);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (em->r_no[3]) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x12;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            cParts* parts;
            u32 no = 5;
            if (em->r_no[3]) {
                no = 6;
            }
            Em31BodyMatSet(em);
            parts = em->getPartsPtr(0);
            Em31AtkHitCk(em, &em->getPartsPtr(2)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(3)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(4)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(5)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(6)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(7)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(8)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(9)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(10)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(11)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(17)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(32)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(52)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(28)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(43)->world, &parts->world, no);
            Em31AtkHitCk(em, &em->getPartsPtr(58)->world, &parts->world, no);
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_18(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    Em31BodyCk(em);
    wk->atk_enable = 1;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 100), EmMotion(em, 101), 3, 5, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x1A, 0, 0, em, NULL);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            EstSet(em, -1, NULL, NULL, 0x29, 0x1A, 0, 0, em, NULL);
        }
        if (em->motion.seq_flag & 1) {
            cParts* parts;
            Em31BodyMatSet(em);
            parts = em->getPartsPtr(0);
            Em31AtkHitCk(em, &em->getPartsPtr(2)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(3)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(4)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(5)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(6)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(7)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(8)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(9)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(10)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(11)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(17)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(32)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(52)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(28)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(43)->world, &parts->world, 5);
            Em31AtkHitCk(em, &em->getPartsPtr(58)->world, &parts->world, 5);
        }
        if (em->motion.seq_frame > 22.0f - 0.3f && em->motion.seq_frame < 22.0f + 0.3f) {
            em->setVoice(0x19, 2);
        }
        break;
    }
    Em31YarareSet(em, 1);
}

static void Em31_R1_13(cEm31* em)
{
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 98), NULL, 3, 1, 0);
        em->setVoice(0x19, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 1);
}

static void Em31_R1_14(cEm31* em)
{
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 99), NULL, 3, 1, 0);
        em->setVoice(0x37, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_15(cEm31* em)
{
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 77), NULL, 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (em->motion.seq_frame > 19.0f - 0.3f && em->motion.seq_frame < 19.0f + 0.3f) {
            em->setVoice(0x19, 2);
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_19(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;
    int near;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        near = 0;
        if (wk->parent) {
            PSMTXInverse(em->mat, mat);
            PSMTXMultVec(mat, &pPL->pos, &pos);
            if (pos.z < 3000.0f) {
                near = 1;
            }
        }
        if (near) {
            MotionSetCore(em, &em->motion, EmMotion(em, 104), EmMotion(em, 105), 0, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 88), EmMotion(em, 89), 0, 1, 0);
        }
        em->setVoice(0x19, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_1A(cEm31* em)
{
    Em31BodyCk(em);
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 90), EmMotion(em, 91), 0, 1, 0);
        EstSet(NULL, -1, NULL, NULL, 0x29, 0x21, 0, 0, NULL, NULL);
        SndCall(8, 0x28, &em->getPartsPtr(0)->world, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_1B(cEm31* em)
{
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 78), EmMotion(em, 79), 0, 1, 0);
        em->setVoice(0x19, 2);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_1C(cEm31* em)
{
    Em31BodyCk(em);
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 80), EmMotion(em, 81), 0, 1, 0);
        EstSet(NULL, -1, NULL, NULL, 0x29, 0x21, 0, 0, NULL, NULL);
        SndCall(8, 0x28, &em->getPartsPtr(0)->world, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_1D(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;

    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 96), EmMotion(em, 97), 3, 1, 0);
        em->setVoice(0x19, 2);
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.seq_flag & 2 && wk->parent) {
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 2500.0f;
            PSMTXMultVec(wk->parent->mat, &pos, &pos);
            wk->pillar = SetPillar(DataAdr(em->motion_data, 122), DataAdr(em->motion_data, 123), &pos, &wk->parent->ang);
            if (wk->pillar) {
                wk->pillar->setThrow(DataAdr(em->motion_data, 124), DataAdr(em->motion_data, 125), DataAdr(em->motion_data, 126), DataAdr(em->motion_data, 117), 0);
            }
        }
        if (em->motion.seq_flag & 1 && wk->pillar) {
            wk->pillar = NULL;
        }
        if (em->motion.seq_flag & 4) {
            em->setVoice(0x19, 2);
        }
        break;
    }
    Em31YarareSet(em, 0);
}

static void Em31_R1_1E(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 70), NULL, 3, 1, 0);
        if (wk->pillar) {
            wk->pillar->setFall(DataAdr(em->motion_data, 125), DataAdr(em->motion_data, 127));
            wk->pillar = NULL;
        }
        wk->total_damage = 0;
        em->setVoice(0x1C, 2);
        Em31YarareSet(em, 0);
        em->em_flag &= ~1;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em31_R1_1F(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em31BodyCk(em);
    wk->atk_enable = 1;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 83), EmMotion(em, 84), 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 83), EmMotion(em, 84), 3, 1, 0);
        }
        wk->flag |= 0x1000;
        wk->flag &= ~0x4000;
        if (wk->pillar) {
            wk->pillar->setFall((u32)EmMotion(em, 125), (u32)EmMotion(em, 127));
            wk->pillar = NULL;
        }
        wk->total_damage = 0;
        em->setVoice(0x1C, 2);
        Em31YarareSet(em, 0);
        em->em_flag &= ~0x1;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->flag &= ~0x2000;
            wk->down_rate = 0;
            em->r_no[2]++;
        }
        break;
    case 2:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 85), NULL, wk->down_rate, 0x45, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 85), NULL, wk->down_rate, 5, 0);
        }
        Em31YarareSet(em, 1);
        wk->timer = 0;
        em->r_no[2]++;
    case 3:
        if (wk->timer % 3 == 0) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x17, 0, 0, em, NULL);
        }
        wk->timer++;
        MotionMove(em, NULL);
        if (em->em_flag & 1) {
            em->r_no[2]++;
            break;
        }
        Em31BreathSe(em);
        break;
    case 4:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 86), NULL, 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 86), NULL, 3, 1, 0);
        }
        if (wk->flag & 0x2000) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x16, 0, 0, em, NULL);
        }
        Em31YarareSet(em, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 6:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 82), NULL, 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 82), NULL, 3, 1, 0);
        }
        Em31YarareSet(em, 1);
        em->setVoice(0x1C, 2);
        em->r_no[2]++;
    case 7:
        if (wk->timer % 3 == 0) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x17, 0, 0, em, NULL);
        }
        wk->timer++;
        if (MotionMove(em, NULL)) {
            wk->down_rate = 0;
            em->r_no[2] = 2;
            break;
        }
        if (em->em_flag & 1) {
            em->r_no[2] = 4;
        }
        break;
    }
}

static void Em31_R1_20(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em31BodyCk(em);
    wk->atk_enable = 1;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 87), NULL, 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 87), NULL, 3, 1, 0);
        }
        if (wk->pillar) {
            wk->pillar->setFall((u32)EmMotion(em, 125), (u32)EmMotion(em, 127));
            wk->pillar = NULL;
        }
        em->setVoice(0x1C, 2);
        Em31YarareSet(em, 1);
        em->em_flag &= ~0x1;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            LifeDownSet(em, em->max_hp / 20, 0);
            em->r_no[0] = 1;
            em->r_no[1] = 0x1F;
            em->r_no[2] = 2;
        }
        break;
    }
}

static void Em31_R1_21(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em31BodyCk(em);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 85), NULL, 0, 1, 0);
        wk->total_damage = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL) || (em->motion.seq_frame > 41.0f - 0.3f && em->motion.seq_frame < 41.0f + 0.3f)) {
            em->r_no[2]++;
            break;
        }
        Em31BreathSe(em);
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 129), NULL, 0, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x30, 0, 0, em, NULL);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            break;
        }
        if (em->motion.seq_frame > 78.0f - 0.3f && em->motion.seq_frame < 78.0f + 0.3f) {
            em->setVoice(0x1F, 150);
        }
        Em31BreathSe(em);
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 86), NULL, 0, 1, 0);
        Em31YarareSet(em, 0);
        EstSet(em, -1, NULL, NULL, 0x29, 0x35, 0, 0, em, NULL);
        em->setVoice(0x37, 2);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            LifeDownSet(em, em->max_hp / 20, 0);
            em->r_no[0] = 1;
            em->r_no[1] = 0x12;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em31_R1_22(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->atk_enable = 0;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 93), NULL, 0, 1, 0);
        em->hp = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 94), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 95), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 5:
        MotionMove(em, NULL);
        break;
    }
}

static void Em31_R0_Damage(cEm31* em)
{
    em->wk.flag |= 8;
    Em31_Dm_tbl[em->r_no[1]](em);
}

static void Em31_R1_Dm_00(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), EmMotion(em, 42), 3, 1, 0);
        if (wk->body) {
            wk->body->setDmNormal();
        }
        wk->flag &= ~0x40;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (Em31CatchCk(em, 0)) {
                wk->throw_count = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        break;
    }
}

static void Em31_R1_Dm_01(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    u32 flag;
    float height;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        flag = 0x201;
        if (wk->flag & 0x1000) {
            flag = 0x100;
        }
        wk->flag |= 0x1000;
        wk->flag &= ~0x4000;
        em->r_no[3] = wk->down_type;
        switch (em->r_no[3]) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 43), EmMotion(em, 44), 3, flag, 0);
            if (wk->body) {
                wk->body->setDown(0);
            }
            break;
        case 1:
            flag |= 0x40;
            MotionSetCore(em, &em->motion, EmMotion(em, 43), EmMotion(em, 44), 3, flag, 0);
            if (wk->body) {
                wk->body->setDown(1);
            }
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 45), NULL, 3, flag, 0);
            if (wk->body) {
                wk->body->setDown(0);
            }
            break;
        case 3:
            flag |= 0x40;
            MotionSetCore(em, &em->motion, EmMotion(em, 45), NULL, 3, flag, 0);
            if (wk->body) {
                wk->body->setDown(1);
            }
            break;
        }
        wk->flag &= ~0x40;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        switch (em->r_no[3]) {
        case 0:
        case 2:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 47), NULL, 3, 5, 0);
            break;
        case 1:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 47), NULL, 3, 0x45, 0);
            break;
        }
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (wk->body && wk->body->ckWeakDamage()) {
            if (wk->body->getTotalDamage() < em->max_hp / 20) {
                em->r_no[2] = 6;
                break;
            }
            wk->down_time = 0;
        }
        if (wk->down_time == 0) {
            em->r_no[2]++;
            break;
        }
        wk->down_time--;
        height = ABSF(em->pos.y - pPL->pos.y);
        if (em->pl_dist < 7500.0f * 7500.0f && height < 100.0f) {
            ActBtn.set(ACTION_TYPE_CLIMB, SCE_PRIORITY_11, (void*)Em31ActClimb, em, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    case 4:
        switch (em->r_no[3]) {
        case 0:
        case 2:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 48), EmMotion(em, 49), 3, 1, 0);
            break;
        case 1:
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 48), EmMotion(em, 49), 3, 0x41, 0);
            break;
        }
        if (wk->body) {
            wk->body->em_flag |= 1;
        }
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (Em31CatchCk(em, 0)) {
                wk->throw_count = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        break;
    case 6:
        if (em->motion.flag & 0x40) {
            MotionSetCore(em, &em->motion, EmMotion(em, 54), NULL, 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 54), NULL, 3, 1, 0);
        }
        wk->body->setDownDamage();
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 2;
            break;
        }
        if (wk->body && wk->body->ckWeakDamage()) {
            if (wk->body->getTotalDamage() >= em->max_hp / 20) {
                wk->down_time = 0;
            }
        }
        if (wk->down_time == 0) {
            em->r_no[2] = 4;
            break;
        }
        wk->down_time--;
        height = ABSF(em->pos.y - pPL->pos.y);
        if (em->pl_dist < 7500.0f * 7500.0f && height < 100.0f) {
            ActBtn.set(ACTION_TYPE_CLIMB, SCE_PRIORITY_11, (void*)Em31ActClimb, em, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    }
}

static void Em31_R1_Dm_02(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 50), NULL, 3, 0x41, 0);
            if (wk->body) {
                wk->body->setDamageCrane(1);
            }
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 50), NULL, 3, 1, 0);
            if (wk->body) {
                wk->body->setDamageCrane(0);
            }
        }
        wk->flag &= ~0x40;
        em->atari_info.on();
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->down_time = 210;
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 2;
        }
        break;
    }
}

static void Em31_R1_Dm_03(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    wk->flag |= 0x80;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        Em31PosMove(em, 1);
        MotionSetCore(em, &em->motion, EmMotion(em, 47), NULL, 0, 1, 0);
        SetPlDamage(em, Em31PlClimb);
        if (wk->body) {
            wk->body->setClimb();
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL) || (em->motion.seq_frame > 41.0f - 0.3f && em->motion.seq_frame < 41.0f + 0.3f)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 128), NULL, 0, 1, 0);
        em->atari_info.on();
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 48), NULL, 0, 1, 0);
        em->r_no[2]++;
    case 5:
        if (MotionMove(em, NULL)) {
            if (Em31CatchCk(em, 0)) {
                wk->throw_count = 0;
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        break;
    }
}

static void Em31PlClimb(cPlayer* pl)
{
    cParts* parts = pl->getPartsPtr(4);

    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        pl->pos.x = 0.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = -7000.0f;
        PSMTXMultVec(pl->catch_em->mat, &pl->pos, &pl->pos);
        pl->ang.y = pl->catch_em->ang.y;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 130), NULL, 0, 0x201, 0);
        EstSet(pl, -1, NULL, NULL, 0x29, 0x34, 0, 0, pl, NULL);
        pl->atari_info.off();
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
            break;
        }
        if (pl->motion.seq_frame > 16.0f - 0.3f && pl->motion.seq_frame < 16.0f + 0.3f) {
            SndCall(8, 0x39, &parts->world, pl->catch_em->id, 0, pl);
        }
        break;
    case 2:
        pl->pos.x = 0.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = 0.0f;
        PSMTXMultVec(pl->catch_em->mat, &pl->pos, &pl->pos);
        pl->ang.y = pl->catch_em->ang.y;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 131), NULL, 0, 0x201, 0);
        Em31_pl_obj = (cObjWep*)ObjMgr.cManager<cObj>::create(cObjMgr::ID_WEP);
        if (Em31_pl_obj) {
            Em31_pl_obj->modelInit(DataAdr(pl->motion_data, 134), DataAdr(pl->motion_data, 133));
            Em31_pl_obj->atari_info.flag &= ~0x300;
            Em31_pl_obj->parts->parent = pPL->getPartsPtr(10);
            Em31_pl_obj->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
            Em31_pl_obj->parent_model = pPL;
            Em31_pl_obj->be_flag &= ~BE_TRANS;
            EstSet(pl, -1, NULL, NULL, 0x29, 0x31, 0, 0, pl, NULL);
        }
        pl->r_no[2]++;
    case 3:
        if (MotionMove(pl, NULL)) {
            pl->r_no[2]++;
            break;
        }
        if (pl->motion.seq_frame > 25.0f - 0.3f && pl->motion.seq_frame < 25.0f + 0.3f) {
            pl->wep->setTrans(0, 0);
            if (Em31_pl_obj) {
                Em31_pl_obj->be_flag |= BE_TRANS;
            }
        }
        if (pl->motion.seq_frame > 14.0f - 0.3f && pl->motion.seq_frame < 14.0f + 0.3f) {
            SndCall(8, 0x3A, &parts->world, pl->catch_em->id, 0, pl);
        }
        if (pl->motion.seq_frame > 69.0f - 0.3f && pl->motion.seq_frame < 69.0f + 0.3f) {
            SndCall(8, 0x3B, &parts->world, pl->catch_em->id, 0, pl);
        }
        break;
    case 4:
        pl->wep->setTrans(1, 0);
        if (Em31_pl_obj) {
            ObjMgr.destroy(Em31_pl_obj);
            Em31_pl_obj = NULL;
        }
        pl->pos.x = 0.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = 4500.0f;
        PSMTXMultVec(pl->catch_em->mat, &pl->pos, &pl->pos);
        pl->ang.y = pl->catch_em->ang.y;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 132), NULL, 0, 0x201, 0);
        EstSet(pl, -1, NULL, NULL, 0x29, 0x33, 0, 0, pl, NULL);
        pl->r_no[2]++;
    case 5:
        if (MotionMove(pl, NULL)) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
            break;
        }
        if (pl->motion.seq_frame > 11.0f - 0.3f && pl->motion.seq_frame < 11.0f + 0.3f) {
            SndCall(8, 0x3C, &parts->world, pl->catch_em->id, 0, pl);
        }
        if (pl->motion.seq_frame > 34.0f - 0.3f && pl->motion.seq_frame < 34.0f + 0.3f) {
            SndCall(8, 0x3D, &parts->world, pl->catch_em->id, 0, pl);
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em31ActClimb(cEm* e)
{
    e->r_no[0] = 2;
    e->r_no[1] = 3;
    e->r_no[2] = 0;
    e->r_no[3] = 0;
    e->dmg_info.set(0, 30);
    pPL->dmg_info.set(0, 30);
}

static void Em31_R0_Die(cEm31* em)
{
    em->wk.flag |= 8;
    Em31_Die_tbl[em->r_no[1]](em);
}

static void Em31_R1_Die_00(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 i;

    if (wk->pillar) {
        ObjMgr.destroy(wk->pillar);
        wk->pillar = NULL;
    }
    if (Em31_pl_obj) {
        ObjMgr.destroy(Em31_pl_obj);
        Em31_pl_obj = NULL;
    }
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.offSca();
        em->pos.x = -52850.0f;
        em->pos.y = 17500.0f;
        em->pos.z = 67000.0f;
        em->ang.y = 0.0f;
        em->hp = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 65), NULL, 0, 1, 0);
        if (wk->body) {
            wk->body->r_no[0] = 1;
            wk->body->r_no[1] = 0x22;
            wk->body->r_no[2] = 0;
            wk->body->r_no[3] = 0;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        em->atari_info.offSca();
        em->pos.x = -53000.0f;
        em->pos.y = 17500.0f;
        em->pos.z = 68000.0f;
        em->ang.y = 0.0f;
        MotionSetCore(em, &em->motion, EmMotion(em, 66), NULL, 0, 1, 0);
        if (wk->body) {
            wk->body->r_no[0] = 1;
            wk->body->r_no[1] = 0x22;
            wk->body->r_no[2] = 2;
            wk->body->r_no[3] = 0;
        }
        for (i = 0; i < 4; i++) {
            if (wk->tentacle[i]) {
                wk->tentacle[i]->clearLostWait();
                wk->tentacle[i] = NULL;
            }
        }
        if (wk->flag & 0x800) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x2A, 1, wk->core_kind, em, NULL);
            EstSet(em, -1, NULL, NULL, 0x29, 0x2D, 1, wk->core_kind, em, NULL);
            if (wk->body) {
                EstSet(wk->body, -1, NULL, NULL, 0x29, 0x32, 1, wk->core_kind, em, NULL);
            }
        } else {
            EstSet(em, -1, NULL, NULL, 0x29, 0x2E, 1, wk->core_kind, em, NULL);
            if (wk->body) {
                EstSet(wk->body, -1, NULL, NULL, 0x29, 0x2F, 1, wk->core_kind, em, NULL);
            }
        }
        wk->timer = 90;
        em->r_no[2]++;
    case 3:
        if (wk->flag & 0x800) {
            if (wk->timer) {
                wk->timer--;
            } else {
                for (info = em->model_info; info; info = info->next_info) {
                    info->color.r--;
                    if (info->color.r < 0x30) {
                        info->color.r = 0x30;
                    }
                    info->color.g = info->color.r;
                    info->color.b = info->color.r;
                }
                if (wk->body) {
                    for (info = wk->body->model_info; info; info = info->next_info) {
                        info->color.r--;
                        if (info->color.r < 0x30) {
                            info->color.r = 0x30;
                        }
                        info->color.g = info->color.r;
                        info->color.b = info->color.r;
                    }
                }
            }
        }
        if (MotionMove(em, NULL)) {
            EffectEspDelete(1, wk->core_kind, em, NULL);
            EffectEspgenDelete(1, wk->core_kind, em);
            EffectEfmDelete(1, wk->core_kind, em);
            em->clearStatus(EM_STATUS_5);
            em->r_no[2]++;
        }
        break;
    case 4:
        em->atari_info.offSca();
        em->pos.x = -53000.0f;
        em->pos.y = 17500.0f;
        em->pos.z = 68000.0f;
        em->ang.y = 0.0f;
        em->hp = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 67), NULL, 0, 1, 0);
        if (wk->body) {
            wk->body->r_no[0] = 1;
            wk->body->r_no[1] = 0x22;
            wk->body->r_no[2] = 4;
            wk->body->r_no[3] = 0;
        }
        for (i = 0; i < 4; i++) {
            if (wk->tentacle[i]) {
                wk->tentacle[i]->clearLostWait();
                wk->tentacle[i] = NULL;
            }
        }
        EffectEspDelete(1, wk->core_kind, em, NULL);
        EffectEspgenDelete(1, wk->core_kind, em);
        EffectEfmDelete(1, wk->core_kind, em);
        if (wk->flag & 0x800) {
            for (info = em->model_info; info; info = info->next_info) {
                info->color.r = 0x30;
                info->color.g = 0x30;
                info->color.b = 0x30;
            }
            if (wk->body) {
                for (info = wk->body->model_info; info; info = info->next_info) {
                    info->color.r = 0x30;
                    info->color.g = 0x30;
                    info->color.b = 0x30;
                }
            }
        }
        em->setStatus(EM_STATUS_8);
        EmSetDropItem(em);
        em->r_no[2]++;
    case 5:
        MotionMove(em, NULL);
        break;
    }
}

static void Em31RouteCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;

    if (em->hp <= 0) {
        return;
    }
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = -500.0f;
    PSMTXMultVec(em->mat, &pos, &pos);
    if (RouteCkPosToPos(&pos, &pPL->pos, &wk->route_pos)) {
        wk->flag |= 1;
    }
    wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
    wk->route_ang_abs = ABSF(wk->route_ang);
    wk->target_pos = wk->route_pos;
    wk->target_ang = wk->route_ang;
    wk->target_ang_abs = wk->route_ang_abs;
    if (em->r_no[0] == 0) {
        wk->route_ang = 0.0f;
        wk->route_ang_abs = 0.0f;
        em->pl_dist = 100000000.0f;
    }
}

static u8 Em31_cloth1_parts[] = {
    34,
};

static u8 Em31_cloth1_parent[] = {
    0xFF,
};

static u8 Em31_cloth1_child[] = {
    0xFF,
};

static float Em31_cloth1_limit[] = {
    0.3f,
};

void Em31ClothSet(cEm* em, CLOTH_INFO* info)
{
    info->num = 1;
    info->parts_no = Em31_cloth1_parts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = Em31_cloth1_parent;
    info->child_no = Em31_cloth1_child;
    info->limit_ang = Em31_cloth1_limit;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 0;
    info->at_em = em;
    info->gravity = 30.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x40;
    info->parts = NULL;
    PenClothSet(em, info, 1000.0f);
}

void Em31ClothMove(cEm* e, CLOTH_INFO* info)
{
    cEm31* em = (cEm31*)e;
    cParts* parts;

    if (!(em->wk.flag & 0x200)) {
        PenClothMove3(em, info, false);
        for (u32 i = 35; i < 74; i++) {
            parts = em->getPartsPtr(i);
            PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
            parts->world.x = parts->mat[3][0];
            parts->world.y = parts->mat[3][1];
            parts->world.z = parts->mat[3][2];
        }
    }
}

static u8 Em31_cloth2_parts[] = {
    38, 39, 40, 41, 42, 43, 44, 45, 49, 50, 51, 52, 53, 54, 55,
};

static u8 Em31_cloth2_parent[] = {
    0xFF, 38, 39, 40, 41, 42, 43, 44, 0xFF, 49, 0xFF, 51, 52, 53, 54,
};

static u8 Em31_cloth2_child[] = {
    39, 40, 41, 42, 43, 44, 45, 0xFF, 50, 0xFF, 52, 53, 54, 55, 0xFF,
};

static float Em31_cloth2_limit[] = {
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
};

void Em31ClothSet2(cEm* em, CLOTH_INFO* info)
{
    info->num = 15;
    info->parts_no = Em31_cloth2_parts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = Em31_cloth2_parent;
    info->child_no = Em31_cloth2_child;
    info->limit_ang = Em31_cloth2_limit;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 0;
    info->at_em = em;
    info->gravity = 30.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x40;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em31ClothMove2(cEm* e, CLOTH_INFO* info)
{
    cEm31* em = (cEm31*)e;
    cParts* parts;

    if (!(em->wk.flag & 0x200)) {
        PenClothMove3(em, info, false);
        for (u32 i = 56; i < 74; i++) {
            parts = em->getPartsPtr(i);
            PSMTXConcat(parts->parent->mat, parts->local_mat, parts->mat);
            parts->world.x = parts->mat[3][0];
            parts->world.y = parts->mat[3][1];
            parts->world.z = parts->mat[3][2];
        }
    }
}

static u8 Em31_cloth3_parts[] = {
    56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73,
};

static u8 Em31_cloth3_parent[] = {
    0xFF, 56, 57, 58, 0xFF, 60, 61, 62, 63, 64, 65, 0xFF, 67, 0xFF, 69, 70,
    71, 72,
};

static u8 Em31_cloth3_child[] = {
    57, 58, 59, 0xFF, 61, 62, 63, 64, 65, 66, 0xFF, 68, 0xFF, 70, 71, 72,
    73, 0xFF,
};

static float Em31_cloth3_limit[] = {
    0.3f, 0.6f, 0.9f, 1.0f, 0.3f, 0.6f, 0.9f, 1.0f, 1.0f, 1.0f,
    1.0f, 0.5f, 1.0f, 0.3f, 0.6f, 0.9f, 1.0f, 1.0f,
};

void Em31ClothSet3(cEm* em, CLOTH_INFO* info)
{
    info->num = 18;
    info->parts_no = Em31_cloth3_parts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = Em31_cloth3_parent;
    info->child_no = Em31_cloth3_child;
    info->limit_ang = Em31_cloth3_limit;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->at = NULL;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 0;
    info->at_em = em;
    info->gravity = 30.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.0f;
    info->flag = 0x40;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

void Em31ClothMove3(cEm* e, CLOTH_INFO* info)
{
    cEm31* em = (cEm31*)e;

    if (!(em->wk.flag & 0x200)) {
        PenClothMove3(em, info, false);
    }
}

static bool Em31AtkHitCk(cEm31* em, Vec* pos, Vec* old, u32 no)
{
    EM31_WORK* wk = &em->wk;
    ATK_INFO* atk;
    int hit;

    Em31PillarBreak(em, pos);
    if (wk->hit) {
        return false;
    }
    atk = &Em31_atk[no];
    if (pG->pl_life >= 2) {
        atk->flag |= 4;
    } else {
        atk->flag &= ~4;
    }
    hit = EmAtkHitCk(atk, pos, old, 1);
    if (hit) {
        if (hit & 1) {
            wk->hit = 1;
            wk->flag |= 0x400;
            switch (no) {
            case 0:
                SndCall(8, 0x2A, &pPL->pos, em->id, 0, pPL);
                pPL->pos.x = pos->x;
                pPL->pos.z = pos->z;
                SetPlDamage(em, Em31PlDamage);
                break;
            case 1:
                SndCall(8, 0x2A, &pPL->pos, em->id, 0, pPL);
                pPL->pos.x = pos->x;
                pPL->pos.z = pos->z;
                SetPlDamage(em, Em31PlDamage);
                pPL->r_no[3] = 1;
                break;
            case 2:
                SndCall(8, 0x2A, &pPL->pos, em->id, 0, pPL);
                pPL->pos.x = pos->x;
                pPL->pos.z = pos->z;
                SetPlDamage(em, Em31PlDamage);
                pPL->r_no[3] = 3;
                break;
            case 4:
                SndCall(8, 0x2A, &pPL->pos, em->id, 0, pPL);
                SetPlDamage(em, Em31PlDamage);
                pPL->r_no[3] = 2;
                break;
            case 5:
                if (pG->pl_life <= 0) {
                    Em31PlDie();
                } else {
                    EstSet(pPL, -1, NULL, NULL, 0x29, 0x1B, 0, 0, pPL, NULL);
                    EstSet(em, -1, NULL, NULL, 0x29, 0x1C, 0, 0, em, NULL);
                }
                SndCall(8, 0xF, &pPL->pos, em->id, 0, pPL);
                break;
            case 6:
                if (pG->pl_life <= 0) {
                    Em31PlDie();
                } else {
                    EstSet(pPL, -1, NULL, NULL, 0x29, 0x1B, 0, 0, pPL, NULL);
                    EstSet(em, -1, NULL, NULL, 0x29, 0x1C, 0, 0, em, NULL);
                }
                SndCall(8, 0xF, &pPL->pos, em->id, 0, pPL);
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                if (pG->pl_life <= 0) {
                    EstSet(pPL, -1, NULL, NULL, 0x29, 0x3A, 0, 0, pPL, NULL);
                } else {
                    EstSet(pPL, -1, NULL, NULL, 0x29, 0x3B, 0, 0, pPL, NULL);
                }
                PlSetDamage(8, 0, 0);
                break;
            case 3:
                EmPlBloodSet2(em, pos, 1, 0x29, 0x3D);
                SndCall(8, 0xF, &pPL->pos, em->id, 0, pPL);
                pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                if (pG->pl_life <= 0) {
                    EstSet(pPL, -1, NULL, NULL, 0x29, 0x3A, 0, 0, pPL, NULL);
                } else {
                    EstSet(pPL, -1, NULL, NULL, 0x29, 0x3B, 0, 0, pPL, NULL);
                }
                PlSetDamage(8, 0, 0);
                break;
            case 7:
                SndCall(8, 0xF, &pPL->pos, em->id, 0, pPL);
                break;
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
            return true;
        }
    }
    return false;
}

static void Em31PlDamage(cPlayer* pl)
{
    int end;

    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 107), NULL, 3, 1, 0);
        PlSetFace(1);
        pl->atari_info.offOba();
        if (pG->pl_life > 0) {
            PlSetDamageSe(0);
        } else {
            PlSetDamageSe(13);
        }
        switch (pl->r_no[3]) {
        case 0:
        default:
            EstSet(pl, -1, NULL, NULL, 0x29, 0x1E, 0, 0, pl, NULL);
            break;
        case 1:
            EstSet(pl, -1, NULL, NULL, 0x29, 0x1F, 0, 0, pl, NULL);
            break;
        case 2:
            break;
        }
        pl->r_no[2]++;
    case 1:
        Em31PlDamageCamera((cEm31*)pl->catch_em);
        end = 0;
        if (pl->r_no[3] != 1) {
            if (pl->motion.seq_frame > 50.0f - 0.3f && pl->motion.seq_frame < 50.0f + 0.3f) {
                end = 1;
            }
        }
        if (MotionMove(pl, NULL) || end == 1) {
            if (pG->pl_life > 0) {
                pl->atari_info.on();
                pPL->setRno(PL_R0_DAMAGE, 0, 10, 0);
            }
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em31PlDamageCamera(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;
    cParts* parts;

    wk->camera.fovy = cam->fovy;
    pos.x = 0.0f;
    pos.y = 3000.0f;
    pos.z = -3000.0f;
    PSMTXMultVec(pPL->mat, &pos, &pos);
    PosToPos(&cam->pos, &pos, &wk->camera.pos, 0.1f);
    parts = pPL->getPartsPtr(0);
    PosToPos(&cam->target, &parts->world, &wk->camera.target, 0.3f);
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

/* Looks for the other half and tells it who its body is. */
static void Em31BodyCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (wk->parent) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm31* e = (cEm31*)EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id == 0x31 && e != em && e->type == 0) {
            wk->parent = e;
            e->wk.body = em;
            return;
        }
    }
}

static void Em31BodyMatSet(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;

    if (em->type == 1) {
        if (wk->parent == NULL) {
            em->partsWorldCalc();
        } else {
            parts = wk->parent->getPartsPtr(1);
            em->pos.x = 0.0f;
            em->pos.y = 0.0f;
            em->pos.z = 0.0f;
            em->ang.x = 0.0f;
            em->ang.y = 0.0f;
            em->ang.z = 0.0f;
            RotMatrix(em->mat, em->ang);
            TransMatrix(em->mat, em->pos);
            ScaleMatrix(em->mat, em->sca);
            PSMTXConcat(parts->mat, em->mat, em->mat);
            em->partsWorldCalc();
            Em31BodyMatCopy(em);
        }
    }
}

void cEm31::setDamage()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x12;
        r_no[2] = 0;
        r_no[3] = (r_no[3] + 1) & 1;
    }
}

void cEm31::setDamageCrane(u8 no)
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x20;
        r_no[2] = 0;
        r_no[3] = no;
    }
}

void cEm31::setCranePos(u8 no)
{
    EM31_WORK* w = &wk;
    Vec p;
    float y;

    if (type == 0) {
        switch (no) {
        case 0:
        default:
            p.x = -52979.0f;
            p.y = 17361.0f;
            p.z = 59571.0f;
            y = PI;
            break;
        case 1:
            p.x = -35250.0f;
            p.y = 15811.0f;
            p.z = 81442.0f;
            y = 0.0f;
            break;
        }
        ang.y = y;
        setPos(p);
        old_pos = p;
        w->atk_wait = 60;
        if (pG->rank < 4) {
            w->atk_wait = 90;
        }
        if (pG->rank < 2) {
            w->atk_wait = 120;
        }
        r_no[0] = 1;
        r_no[1] = 1;
        r_no[2] = 0;
        r_no[3] = 0;
        if (w->body) {
            w->body->setWait();
        }
    }
}

bool cEm31::ckAtkEnable()
{
    EM31_WORK* w = &wk;

    if (type != 1) {
        return false;
    }
    if (w->atk_enable) {
        return true;
    }
    return false;
}

void cEm31::setAtk(u8 no)
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x17;
        r_no[2] = 0;
        r_no[3] = no;
    }
}

void cEm31::setDashAtk()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x18;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setWait()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x12;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setClimb()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x21;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setPillarThrow()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1D;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setBerserkStart()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x13;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setBerserkEnd()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x14;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setJump()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x15;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setStamp(u8 no)
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x16;
        r_no[2] = 0;
        r_no[3] = no;
    }
}

void cEm31::setCatch()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x19;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setCatchHit()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1A;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setStepCatch()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1B;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setStepCatchHit()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1C;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setDmNormal()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1E;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setDown(u8 no)
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1F;
        r_no[2] = 0;
        r_no[3] = no;
    }
}

void cEm31::setDownDamage()
{
    if (type == 1) {
        r_no[0] = 1;
        r_no[1] = 0x1F;
        r_no[2] = 6;
    }
}

bool cEm31::ckWeakDamage()
{
    if (type != 1) {
        return false;
    }
    if (wk.flag & 0x100) {
        return true;
    }
    return false;
}

bool cEm31::ckDownEnable()
{
    if (type != 0) {
        return false;
    }
    if (wk.flag & 0x4000) {
        return true;
    }
    return false;
}

void cEm31::setDownBody()
{
    if (type == 0) {
        r_no[0] = 2;
        r_no[1] = 1;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setDownCancel()
{
    EM31_WORK* w = &wk;

    if (type == 0) {
        r_no[0] = 2;
        r_no[1] = 1;
        r_no[2] = 2;
        if (w->body) {
            w->body->setDown(r_no[3]);
            w->body->r_no[2] = 2;
        }
    }
}

int cEm31::getTotalDamage()
{
    return wk.total_damage;
}

static void Em31TentacleMove(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    u32 i;
    u8 hit;

    if (em->type) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (wk->tentacle[i]) {
            if (wk->tentacle_se_wait) {
                wk->tentacle_se_wait--;
            } else {
                wk->tentacle_se_wait = 29;
                SndCall(8, 9, &em->getPartsPtr(0)->world, em->id, 0, em);
            }
            break;
        }
    }
    Em31TentacleMotSet(em);
    hit = wk->hit;
    wk->hit = 0;
    for (i = 0; i < 4; i++) {
        if (wk->tentacle[i]) {
            Em31AtkHitCk(em, &wk->tentacle[i]->getPartsPtr(7)->world, &em->pos, 7);
        }
    }
    wk->hit = hit;
}

static void Em31EyeInit(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;

    if (em->type) {
        return;
    }
    wk->eye[0].state = 1;
    wk->eye[0].shut = 0;
    wk->eye[0].lid_no = 0x1B;
    wk->eye[0].lid_ang = RAD(179.0f);
    wk->eye[0].timer = (u8)(Rnd() % 90) + 90;
    parts = em->getPartsPtr(0x1B);
    wk->eye[0].parts_no = 0x1A;
    wk->eye[0].open_y = parts->pos.y;
    wk->eye[0].shut_y = parts->pos.y - 50.0f;
    wk->eye[0].hp = 2;
    wk->eye[1].state = 1;
    wk->eye[1].shut = 0;
    wk->eye[1].lid_no = 0x1D;
    wk->eye[1].lid_ang = RAD(-179.0f);
    wk->eye[1].timer = (u8)(Rnd() % 90) + 90;
    parts = em->getPartsPtr(0x1C);
    wk->eye[1].parts_no = 0x1C;
    wk->eye[1].open_y = parts->pos.y;
    wk->eye[1].shut_y = parts->pos.y - 50.0f;
    wk->eye[1].hp = 2;
    wk->eye[2].state = 1;
    wk->eye[2].shut = 0;
    wk->eye[2].lid_no = 0x1F;
    wk->eye[2].lid_ang = RAD(179.0f);
    wk->eye[2].timer = (u8)(Rnd() % 90) + 90;
    parts = em->getPartsPtr(0x1E);
    wk->eye[2].parts_no = 0x1E;
    wk->eye[2].open_y = parts->pos.y;
    wk->eye[2].shut_y = parts->pos.y - 50.0f;
    wk->eye[2].hp = 1;
    wk->eye[3].state = 1;
    wk->eye[3].shut = 0;
    wk->eye[3].lid_no = 0x21;
    wk->eye[3].lid_ang = RAD(-179.0f);
    wk->eye[3].timer = (u8)(Rnd() % 90) + 90;
    parts = em->getPartsPtr(0x20);
    wk->eye[3].parts_no = 0x20;
    wk->eye[3].open_y = parts->pos.y;
    wk->eye[3].shut_y = parts->pos.y - 50.0f;
    wk->eye[3].hp = 1;
}

static void Em31EyeMove(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec target;
    Vec dir;
    cParts* parts;
    float ang;

    if (em->type) {
        return;
    }
    target = pPL->getPartsPtr(4)->world;
    target.y -= 150.0f;
    for (u32 i = 0; i < 4; i++) {
        EM31_EYE* eye = &wk->eye[i];
        switch (eye->state) {
        case 0:
            SndCall(8, 0x2D, &em->getPartsPtr(eye->lid_no)->world, em->id, 0, em);
            eye->timer = (u8)(Rnd() % 90) + 90;
            if (pG->rank >= 7) {
                eye->timer = (u8)(Rnd() % 60) + 60;
            }
            if (pG->rank < 4) {
                eye->timer = (u8)(Rnd() % 90) + 150;
            }
            if (pG->rank < 2) {
                eye->timer = (u8)(Rnd() % 90) + 250;
            }
            eye->state++;
        case 1:
            parts = em->getPartsPtr(eye->lid_no);
            parts->ang.z *= 0.7f;
            parts = em->getPartsPtr(eye->parts_no);
            parts->pos.y = parts->pos.y * 0.9f + eye->open_y * 0.1f;
            parts->sca.y = parts->sca.z = parts->sca.x = parts->sca.x * 0.7f + 1.0f * 0.3f;
            eye->shut = 0;
            if ((wk->flag & 0xC8) || wk->shut_time) {
                eye->timer = 0;
            }
            if (eye->timer) {
                eye->timer--;
            } else {
                eye->timer = (u8)(Rnd() % 90) + 90;
                if (pG->rank < 4) {
                    eye->timer = (u8)(Rnd() % 60) + 60;
                }
                eye->state++;
            }
            break;
        case 2:
            SndCall(8, 0x2D, &em->getPartsPtr(eye->lid_no)->world, em->id, 0, em);
            eye->state++;
        case 3:
            parts = em->getPartsPtr(eye->lid_no);
            parts->ang.z = parts->ang.z * 0.7f + eye->lid_ang * 0.3f;
            parts = em->getPartsPtr(eye->parts_no);
            parts->pos.y = parts->pos.y * 0.5f + eye->shut_y * 0.5f;
            parts->sca.y = parts->sca.z = parts->sca.x = parts->sca.x * 0.7f + 0.8f * 0.3f;
            eye->shut = 1;
            if ((wk->flag & 0xC8) || wk->shut_time) {
                if (eye->timer) {
                    eye->timer = (u8)(Rnd() % 90) + 90;
                }
            }
            if (eye->timer) {
                eye->timer--;
            } else {
                eye->state = 0;
            }
            break;
        case 4:
            eye->state++;
        case 5:
            parts = em->getPartsPtr(eye->lid_no);
            parts->ang.z *= 0.7f;
            parts = em->getPartsPtr(eye->parts_no);
            parts->sca.x *= 0.7f;
            if (parts->sca.x < 0.1f) {
                parts->sca.x = 0.1f;
            }
            parts->sca.z = parts->sca.y = parts->sca.x;
            eye->shut = 0;
            break;
        }
        parts = em->getPartsPtr(eye->parts_no);
        dir.x = 0.0f;
        dir.y = 1.0f;
        dir.z = 0.0f;
        PSMTXMultVecSR(parts->parent->mat, &dir, &dir);
        ang = Vu0Atan2f(dir.x, dir.z);
        parts->add_ang.y = Muku(&parts->world, &target, ang, RAD(45.0f));
        PSVECSubtract(&target, &parts->world, &dir);
        ang = -Vu0Atan2f(dir.y, SQRTF(dir.x * dir.x + dir.z * dir.z));
        ang = Muku2(0.0f, ang, RAD(45.0f));
        if (eye->lid_ang > 0.0f) {
            parts->add_ang.z = ang;
        } else {
            parts->add_ang.z = -ang;
        }
        parts->add_ang.x = 0.0f;
        parts->flag |= 0x40000000;
    }
}

/* Was one of the open eyes hit? It loses one of its few points when damage is set. */
static bool Em31EyeCk(cEm31* em, u8 damage)
{
    EM31_WORK* wk = &em->wk;
    YARARE_INFO* yarare;

    if (em->type) {
        return false;
    }
    yarare = em->dmg_info.yarare;
    for (u32 i = 0; i < 4; i++) {
        EM31_EYE* eye = &wk->eye[i];
        if (eye->parts_no == yarare->parts_no - 1) {
            if (eye->shut) {
                return false;
            }
            if (eye->hp <= 0) {
                return false;
            }
            if (damage) {
                eye->hp--;
                if (eye->hp <= 0) {
                    eye->hp = 0;
                    yarare->flag &= ~1;
                    eye->state = 4;
                } else {
                    eye->state = 2;
                    eye->timer = 900;
                }
            }
            return true;
        }
    }
    return false;
}

static void Em31BodyMatCopy(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;
    cParts* parts2;

    if (em->type == 1 && wk->parent) {
        parts = em->getPartsPtr(1);
        parts2 = wk->parent->getPartsPtr(0x52);
        PSMTXCopy(parts->mat, parts2->mat);
        parts2->world = parts->world;
    }
}

void cEm31::setHitCrane(tagVec* p)
{
    int back;

    if (type == 0) {
        back = 0;
        if (p && Muku(&pos, p, ang.y, PI) < 0.0f) {
            back = 1;
        }
        r_no[0] = 2;
        r_no[1] = 2;
        r_no[2] = 0;
        r_no[3] = back;
    }
}

/* They reach out when the player is near. */
static void Em31TentacleMotSet(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    u32 num;

    if (wk->flag & 0x20) {
        if (em->pl_dist < 7000.0f * 7000.0f) {
            return;
        }
        wk->flag &= ~0x20;
        num = (*(u16*)EmMotion(em, 120) & 0x3FFF) / 4;
        for (u32 i = 0; i < 4; i++) {
            if (wk->tentacle[i]) {
                MotSetObj16(wk->tentacle[i], DataAdr(em->motion_data, 120), 4, i * num);
            }
        }
    } else {
        if (em->pl_dist > 5000.0f * 5000.0f) {
            return;
        }
        wk->flag |= 0x20;
        num = (*(u16*)EmMotion(em, 121) & 0x3FFF) / 4;
        for (u32 i = 0; i < 4; i++) {
            if (wk->tentacle[i]) {
                MotSetObj16(wk->tentacle[i], DataAdr(em->motion_data, 121), 4, i * num);
            }
        }
    }
}

bool cEm31::ckBerserk()
{
    if (type != 0) {
        return false;
    }
    if (wk.flag & 0x40) {
        return true;
    }
    return false;
}

static int Em31GetDamage(cEm31* em)
{
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near;
    int damage;

    near = 0;
    if (yarare->dist2 < 6000.0f * 6000.0f) {
        near = 1;
    }
    damage = 100;
    if (em->dmg_info.kind < WEP_NUM) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    switch (em->type) {
    case 0:
    default:
        damage /= 5;
        break;
    case 1:
        if (yarare->parts_no != 12) {
            damage /= 5;
        }
        break;
    }
    if (em->dmg_info.kind == WEP_LASER) {
        damage = 29999;
    }
    return damage;
}

/* Chooses which of the first two parts of its body can be hit. */
static void Em31YarareSet(cEm31* em, int body)
{
    EM31_WORK* wk = &em->wk;

    if (body) {
        em->yarare.flag |= 1;
        wk->yarare[0].flag &= ~1;
    } else {
        em->yarare.flag &= ~1;
        wk->yarare[0].flag |= 1;
    }
}

void cEm31::setDie()
{
    if (type == 0) {
        wk.flag |= 0x800;
        r_no[0] = 3;
        r_no[1] = 0;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}

void cEm31::setDieNormal()
{
    if (type == 0) {
        r_no[0] = 3;
        r_no[1] = 0;
        r_no[2] = 2;
        r_no[3] = 0;
    }
}

void cEm31::setDieCancel()
{
    if (type == 0) {
        r_no[0] = 3;
        r_no[1] = 0;
        r_no[2] = 4;
        r_no[3] = 0;
    }
}

static int Em31PillarCk(cEm31* em)
{
    Mtx mat;
    Vec pos;

    PSMTXInverse(em->mat, mat);
    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObjPillar* obj = (cObjPillar*)ObjMgr.fastAt(i);
        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != 0x1F) {
            continue;
        }
        if (!obj->ckSet()) {
            continue;
        }
        PSMTXMultVec(mat, &obj->pos, &pos);
        if (pos.x > -3500.0f && pos.x < 3500.0f && pos.y > -500.0f && pos.y < 500.0f && pos.z > 0.0f && pos.z < 4000.0f) {
            if (pos.x < 0.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 15;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 15;
                em->r_no[2] = 0;
                em->r_no[3] = 4;
            }
            return true;
        }
    }
    return false;
}

/* 1 = one stands on its left, 2 = on its right */
static int Em31PillarCk2(cEm31* em)
{
    Mtx mat;
    Vec pos;

    PSMTXInverse(em->mat, mat);
    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObjPillar* obj = (cObjPillar*)ObjMgr.fastAt(i);
        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != 0x1F) {
            continue;
        }
        if (!obj->ckSet()) {
            continue;
        }
        PSMTXMultVec(mat, &obj->pos, &pos);
        if (pos.x > 0.0f && pos.x < 2500.0f && pos.y > -500.0f && pos.y < 500.0f && pos.z > -1500.0f && pos.z < 3500.0f) {
            return 1;
        }
        if (pos.x > -2500.0f && pos.x < 0.0f && pos.y > -500.0f && pos.y < 500.0f && pos.z > -1500.0f && pos.z < 3500.0f) {
            return 2;
        }
    }
    return 0;
}

static void Em31PillarBreak(cEm31* em, Vec* pos)
{
    EM31_WORK* wk = &em->wk;

    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObjPillar* obj = (cObjPillar*)ObjMgr.fastAt(i);
        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != 0x1F) {
            continue;
        }
        if (!obj->ckSet()) {
            continue;
        }
        if (!(SQ_DIST_XZ(pos, &obj->pos) < 1000.0f * 1000.0f)) {
            continue;
        }
        if (wk->parent) {
            obj->setBreak(&wk->parent->pos, DataAdr(em->motion_data, 109), DataAdr(em->motion_data, 110));
            SndCall(8, 0x2B, pos, em->id, 0, NULL);
        }
    }
}

/* Jumps at the player when no pillar stands between them. */
static int Em31PillarCk3(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    if (!(wk->flag & 1)) {
        return false;
    }
    if (em->pl_dist < 15000.0f * 15000.0f) {
        return false;
    }
    if (ABSF(em->pos.y - pPL->pos.y) > 100.0f) {
        return false;
    }
    if (pPL->pos.x > -52000.0f && pPL->pos.x < -36000.0f && pPL->pos.z > 55000.0f && pPL->pos.z < 61000.0f) {
        return false;
    }
    if (pPL->pos.x > -52000.0f && pPL->pos.x < -36000.0f && pPL->pos.z > 79000.0f) {
        return false;
    }
    pos.x = -43811.0f;
    pos.y = 15861.0f;
    pos.z = 47353.0f;
    if (SQ_DIST_XZ(&pPL->pos, &pos) < 4000.0f * 4000.0f) {
        return false;
    }
    PSMTXRotRad(mat, 'y', GetXZAngle(&em->pos, &pPL->pos));
    TransMatrix(mat, em->pos);
    PSMTXInverse(mat, mat);
    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObjPillar* obj = (cObjPillar*)ObjMgr.fastAt(i);
        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != 0x1F) {
            continue;
        }
        if (!obj->ckSet()) {
            continue;
        }
        PSMTXMultVec(mat, &obj->pos, &pos);
        if (pos.x > -3500.0f && pos.x < 3500.0f && pos.z > 0.0f && pos.z * pos.z < em->pl_dist) {
            return false;
        }
    }
    wk->jump_pos = pPL->pos;
    wk->flag &= ~0x40;
    em->r_no[0] = 1;
    em->r_no[1] = 8;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

static void Em31DamageEff(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    int near;
    u32 kind;

    near = 0;
    if (yarare->dist2 < 6000.0f * 6000.0f) {
        near = 1;
    }
    kind = 0;
    if (yarare == &wk->yarare[4] || yarare == &wk->yarare[5] || yarare == &wk->yarare[6] || yarare == &wk->yarare[7] || yarare == &wk->yarare[8]) {
        kind = 1;
    }
    if (Em31EyeCk(em, 0)) {
        kind = 2;
        if (yarare == &wk->yarare[0]) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x12, 0, 0, em, NULL);
        }
        if (yarare == &wk->yarare[1]) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x13, 0, 0, em, NULL);
        }
        if (yarare == &wk->yarare[2]) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x14, 0, 0, em, NULL);
        }
        if (yarare == &wk->yarare[3]) {
            EstSet(em, -1, NULL, NULL, 0x29, 0x15, 0, 0, em, NULL);
        }
    }
    switch (kind) {
    case 0:
    default:
        SndCall(8, 3, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        default:
            EmDmBloodSet2(em, 0x29, 4, 0, 0, 0);
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_MACHINEGUN:
            EmDmBloodSet2(em, 0x29, 6, 0, 0, 0);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                EmDmBloodSet2(em, 0x29, 5, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 4, 0, 0, 0);
            }
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_SPEAR:
        case WEP_ENEMY:
        case WEP_KLAUSER_BOW:
        case WEP_ADA_HK_SNIPER:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            EmDmBloodSet2(em, 0x29, 5, 0, 0, 0);
            break;
        case WEP_KNIFE:
        case WEP_KNIFE_26:
            EmDmBloodSet2(em, 0x29, 7, 0, 0, 0);
            break;
        case WEP_KICK:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_KLAUSER_GRE_LIGHT:
            break;
        }
        break;
    case 1:
        SndCall(8, 6, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        default:
            EmDmBloodSet2(em, 0x29, 0, 0, 0, 0);
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_MACHINEGUN:
            EmDmBloodSet2(em, 0x29, 2, 0, 0, 0);
            if (!(Rnd() & 3) && EmGetDmPos(em, &pos, &ang)) {
                EstSet(NULL, -1, &pos, NULL, 0x29, 0xD, 0, 0, NULL, NULL);
            }
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                EmDmBloodSet2(em, 0x29, 1, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 0, 0, 0, 0);
            }
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_SPEAR:
        case WEP_ENEMY:
        case WEP_KLAUSER_BOW:
        case WEP_ADA_HK_SNIPER:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            EmDmBloodSet2(em, 0x29, 1, 0, 0, 0);
            break;
        case WEP_KNIFE:
        case WEP_KNIFE_26:
            EmDmBloodSet2(em, 0x29, 3, 0, 0, 0);
            break;
        case WEP_KICK:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_KLAUSER_GRE_LIGHT:
            break;
        }
        break;
    case 2:
        SndCall(8, 6, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        default:
            EmDmBloodSet2(em, 0x29, 8, 0, 0, 0);
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_MACHINEGUN:
            EmDmBloodSet2(em, 0x29, 10, 0, 0, 0);
            if (!(Rnd() & 3) && EmGetDmPos(em, &pos, &ang)) {
                EstSet(NULL, -1, &pos, NULL, 0x29, 0xB, 0, 0, NULL, NULL);
            }
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                EmDmBloodSet2(em, 0x29, 9, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 8, 0, 0, 0);
            }
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_SPEAR:
        case WEP_ENEMY:
        case WEP_KLAUSER_BOW:
        case WEP_ADA_HK_SNIPER:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            EmDmBloodSet2(em, 0x29, 9, 0, 0, 0);
            break;
        case WEP_KNIFE:
        case WEP_KNIFE_26:
            EmDmBloodSet2(em, 0x29, 12, 0, 0, 0);
            break;
        case WEP_KICK:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_KLAUSER_GRE_LIGHT:
            break;
        }
        break;
    }
}

static void Em31DamageEff2(cEm31* em)
{
    Vec pos;
    Vec ang;
    YARARE_INFO* yarare = em->dmg_info.yarare;
    int near;
    u32 kind;

    near = 0;
    if (yarare->dist2 < 6000.0f * 6000.0f) {
        near = 1;
    }
    kind = 0;
    if (yarare == &em->yarare) {
        kind = 1;
    }
    switch (kind) {
    case 0:
    default:
        SndCall(8, 3, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        default:
            EmDmBloodSet2(em, 0x29, 4, 0, 0, 0);
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_MACHINEGUN:
            EmDmBloodSet2(em, 0x29, 6, 0, 0, 0);
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                EmDmBloodSet2(em, 0x29, 5, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 4, 0, 0, 0);
            }
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_SPEAR:
        case WEP_ENEMY:
        case WEP_KLAUSER_BOW:
        case WEP_ADA_HK_SNIPER:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            EmDmBloodSet2(em, 0x29, 5, 0, 0, 0);
            break;
        case WEP_KNIFE:
        case WEP_KNIFE_26:
            EmDmBloodSet2(em, 0x29, 7, 0, 0, 0);
            break;
        case WEP_KICK:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_KLAUSER_GRE_LIGHT:
            break;
        }
        break;
    case 1:
        SndCall(8, 6, &em->getPartsPtr(0)->world, em->id, 0, em);
        switch (em->dmg_info.kind) {
        case WEP_NONE:
        default:
            EmDmBloodSet2(em, 0x29, 8, 0, 0, 0);
            break;
        case WEP_MACHINEGUN:
        case WEP_TOMPSON:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_MACHINEGUN:
            EmDmBloodSet2(em, 0x29, 10, 0, 0, 0);
            if (!(Rnd() & 3) && EmGetDmPos(em, &pos, &ang)) {
                EstSet(NULL, -1, &pos, NULL, 0x29, 0xB, 0, 0, NULL, NULL);
            }
            break;
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_RIOT_GUN:
            if (near) {
                EmDmBloodSet2(em, 0x29, 9, 0, 0, 0);
            } else {
                EmDmBloodSet2(em, 0x29, 8, 0, 0, 0);
            }
            break;
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_LAUNCHER:
        case WEP_MAGNUM:
        case WEP_BLAST:
        case WEP_HAND_GRE:
        case WEP_SPEAR:
        case WEP_ENEMY:
        case WEP_KLAUSER_BOW:
        case WEP_ADA_HK_SNIPER:
        case WEP_HUNK_HAND_GRE:
        case WEP_WESKER_GOVERNMENT:
        case WEP_KLAUSER_BLADE:
            EmDmBloodSet2(em, 0x29, 9, 0, 0, 0);
            break;
        case WEP_KNIFE:
        case WEP_KNIFE_26:
            EmDmBloodSet2(em, 0x29, 12, 0, 0, 0);
            break;
        case WEP_KICK:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_KLAUSER_GRE_LIGHT:
            break;
        }
        break;
    }
}

static void Em31TentacleSet(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;
    Vec ang;
    u32 num;

    parts = em->getPartsPtr(0x4A);
    parts->ang.x = RAD(-70.0f);
    parts->ang.y = RAD(20.0f);
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x4B);
    parts->ang.x = RAD(-70.0f);
    parts->ang.y = RAD(-20.0f);
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x4C);
    parts->ang.x = RAD(-120.0f);
    parts->ang.y = RAD(-20.0f);
    parts->ang.z = 0.0f;
    parts = em->getPartsPtr(0x4D);
    parts->ang.x = RAD(-120.0f);
    parts->ang.y = RAD(20.0f);
    parts->ang.z = 0.0f;
    num = (*(u16*)EmMotion(em, 120) & 0x3FFF) / 4;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    if (wk->tentacle[0] == NULL) {
        wk->tentacle[0] = (cObj16*)SetObj16(DataAdr(em->motion_data, 118), DataAdr(em->motion_data, 119), em, em, 0x4A, 0x10, &pos, &ang);
        if (wk->tentacle[0]) {
            MotSetObj16(wk->tentacle[0], DataAdr(em->motion_data, 120), 4, 0);
        }
    }
    if (wk->tentacle[1] == NULL) {
        wk->tentacle[1] = (cObj16*)SetObj16(DataAdr(em->motion_data, 118), DataAdr(em->motion_data, 119), em, em, 0x4B, 0x10, &pos, &ang);
        if (wk->tentacle[1]) {
            MotSetObj16(wk->tentacle[1], DataAdr(em->motion_data, 120), 4, num);
        }
    }
    if (wk->tentacle[2] == NULL) {
        wk->tentacle[2] = (cObj16*)SetObj16(DataAdr(em->motion_data, 118), DataAdr(em->motion_data, 119), em, em, 0x4C, 0x10, &pos, &ang);
        if (wk->tentacle[2]) {
            MotSetObj16(wk->tentacle[2], DataAdr(em->motion_data, 120), 4, num * 2);
        }
    }
    if (wk->tentacle[3] == NULL) {
        wk->tentacle[3] = (cObj16*)SetObj16(DataAdr(em->motion_data, 118), DataAdr(em->motion_data, 119), em, em, 0x4D, 0x10, &pos, &ang);
        if (wk->tentacle[3]) {
            MotSetObj16(wk->tentacle[3], DataAdr(em->motion_data, 120), 4, num * 3);
        }
    }
}

void cEm31::setAppearCancel()
{
    EM31_WORK* w = &wk;
    cParts* p;

    switch (type) {
    case 0:
    default:
        Em31TentacleSet(this);
        for (p = parts; p; p = p->next_parts) {
            p->sca.x = 1.0f;
            p->sca.y = 1.0f;
            p->sca.z = 1.0f;
        }
        MotionSetCore(this, &motion, EmMotion(this, 10), NULL, 0, 5, 0);
        MotionMove(this, NULL);
        setStatus(EM_STATUS_5);
        EffectEspDelete(1, w->core_kind, this, NULL);
        EffectEspgenDelete(1, w->core_kind, this);
        EffectEfmDelete(1, w->core_kind, this);
        r_no[0] = 1;
        r_no[1] = 2;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 1:
        for (p = parts; p; p = p->next_parts) {
            p->sca.x = 1.0f;
            p->sca.y = 1.0f;
            p->sca.z = 1.0f;
        }
        MotionSetCore(this, &motion, EmMotion(this, 68), NULL, 0, 5, 0);
        MotionMove(this, NULL);
        setStatus(EM_STATUS_5);
        EffectEspDelete(1, w->core_kind, this, NULL);
        EffectEspgenDelete(1, w->core_kind, this);
        EffectEfmDelete(1, w->core_kind, this);
        r_no[0] = 1;
        r_no[1] = 0x12;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    }
}

static void Em31FootSe(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    cParts* parts;

    if (!(em->motion.seq_flag & 0xF0)) {
        return;
    }
    if (em->motion.seq_flag & 0x10) {
        if (em->motion.flag & 0x40) {
            parts = em->getPartsPtr(13);
        } else {
            parts = em->getPartsPtr(7);
        }
        EstSet(NULL, -1, &parts->world, NULL, 0x29, 0xE, 0, 0, NULL, NULL);
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->flag & 0x8000) {
            SndCall(8, 0x27, &pos, em->id, 0, em);
            EstSet(NULL, -1, NULL, NULL, 0x29, 0x3C, 0, 0, NULL, NULL);
        } else {
            SndCall(8, 0, &pos, em->id, 0, em);
        }
    }
    if (em->motion.seq_flag & 0x20) {
        if (em->motion.flag & 0x40) {
            parts = em->getPartsPtr(7);
        } else {
            parts = em->getPartsPtr(13);
        }
        EstSet(NULL, -1, &parts->world, NULL, 0x29, 0xE, 0, 0, NULL, NULL);
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->flag & 0x8000) {
            SndCall(8, 0x27, &pos, em->id, 0, em);
            EstSet(NULL, -1, NULL, NULL, 0x29, 0x3C, 0, 0, NULL, NULL);
        } else {
            SndCall(8, 0, &pos, em->id, 0, em);
        }
    }
    if (em->motion.seq_flag & 0x40) {
        if (em->motion.flag & 0x40) {
            parts = em->getPartsPtr(25);
        } else {
            parts = em->getPartsPtr(19);
        }
        EstSet(NULL, -1, &parts->world, NULL, 0x29, 0xE, 0, 0, NULL, NULL);
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->flag & 0x8000) {
            SndCall(8, 0x27, &pos, em->id, 0, em);
            EstSet(NULL, -1, NULL, NULL, 0x29, 0x3C, 0, 0, NULL, NULL);
        } else {
            SndCall(8, 0, &pos, em->id, 0, em);
        }
    }
    if (em->motion.seq_flag & 0x80) {
        if (em->motion.flag & 0x40) {
            parts = em->getPartsPtr(19);
        } else {
            parts = em->getPartsPtr(25);
        }
        EstSet(NULL, -1, &parts->world, NULL, 0x29, 0xE, 0, 0, NULL, NULL);
        pos = parts->world;
        pos.y += 500.0f;
        if (wk->flag & 0x8000) {
            SndCall(8, 0x27, &pos, em->id, 0, em);
            EstSet(NULL, -1, NULL, NULL, 0x29, 0x3C, 0, 0, NULL, NULL);
        } else {
            SndCall(8, 0, &pos, em->id, 0, em);
        }
    }
}

bool cEm31::ckAtkHit()
{
    if (type != 1) {
        return false;
    }
    if (wk.flag & 0x400) {
        return true;
    }
    return false;
}

int cEm31::ckRocketEnable()
{
    EM31_WORK* w = &wk;

    switch (type) {
    case 0:
        if (w->body == NULL) {
            return 0;
        }
        if (w->body->hp > w->body->max_hp / 2) {
            return 0;
        }
        return w->body->hp > 0;
    case 1:
        if (hp > max_hp / 2) {
            return 0;
        }
        return hp > 0;
    }
    return 0;
}

int cEm31::ckEyeBreak()
{
    EM31_WORK* w = &wk;

    if (type) {
        return 0;
    }
    for (u32 i = 0; i < 4; i++) {
        EM31_EYE* eye = &w->eye[i];
        if (eye->hp > 0) {
            return 0;
        }
    }
    return 1;
}

static bool Em31DashCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    if (pG->emi == NULL) {
        return false;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        if (p->param0 != 0) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 3000.0f * 3000.0f) {
            continue;
        }
        PSMTXRotRad(mat, 'y', p->ang);
        TransMatrix(mat, p->pos);
        PSMTXInverse(mat, mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        if (pos.z < 6000.0f) {
            continue;
        }
        for (int j = 0; j < pG->emi->num; j++) {
            EMI_POINT* q = &pG->emi->point[j];
            if (q->type != 17) {
                continue;
            }
            if (q->kind != 0) {
                continue;
            }
            if (q->param0 != 1) {
                continue;
            }
            if (p->param1 != q->param1) {
                continue;
            }
            if (ABSF(Muku(&em->pos, &q->pos, em->ang.y, PI)) > RAD(15.0f)) {
                continue;
            }
            wk->jump_pos = q->pos;
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

/* Do the two stand on different grounds? */
static bool Em31CatchCk(cEm31* em, u32 flag)
{
    if (flag) {
        if (pPL->pos.x < -49000.0f && em->pos.x > -39000.0f && em->pos.x < -34000.0f && em->pos.z > 55000.0f) {
            return true;
        }
        if (pPL->pos.x > -39000.0f && em->pos.x < -49000.0f) {
            return true;
        }
    } else {
        if (pPL->pos.x < -49000.0f && em->pos.x > -39000.0f && em->pos.x < -35000.0f && em->pos.z > 55000.0f) {
            return true;
        }
        if (pPL->pos.x > -39000.0f) {
            return em->pos.x < -49000.0f;
        }
    }
    return false;
}

static bool Em31AtkCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Mtx mat;
    Vec pl_pos;
    Vec pos;

    GetPlPos(&pl_pos, 18.0f, NULL);
    pl_pos.y = pPL->pos.y;
    PSMTXInverse(em->mat, mat);
    PSMTXMultVec(mat, &pl_pos, &pos);
    if (Em31PillarCk(em)) {
        return true;
    }
    if (wk->atk_wait) {
        return false;
    }
    if (pPL->pos.y < em->pos.y + 1000.0f && !(wk->flag & 0x40)) {
        if (pos.x > -2500.0f && pos.x < 2500.0f && pos.z > 3000.0f && pos.z < 4000.0f) {
            if (Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 10;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return true;
        }
    }
    if (wk->body == NULL) {
        return false;
    }
    if (wk->body->ckAtkEnable()) {
        if (pos.x > -1000.0f && pos.x < 1000.0f && pos.y > 1000.0f && pos.z < 6000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 13;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
        if (wk->act_wait) {
            return false;
        }
        if (Rnd() % 10 >= 5) {
            wk->act_wait = 15;
            return false;
        }
        if (pos.x > -500.0f && pos.x < 500.0f && pos.y > -100.0f && pos.y < 100.0f && pos.z > 3000.0f && pos.z < 5000.0f) {
            if (Rnd() % 10 < 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            return true;
        }
        if (pos.x > -800.0f && pos.x < 800.0f && pos.y > -100.0f && pos.y < 100.0f && pos.z > 0.0f && pos.z < 2000.0f) {
            switch (Rnd() & 3) {
            case 0:
            case 1:
            default:
                em->r_no[0] = 1;
                em->r_no[1] = 11;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 2:
                em->r_no[0] = 1;
                em->r_no[1] = 16;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 3:
                wk->jump_pos = pPL->pos;
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            return true;
        }
        if (SQ_DIST_XZ(&em->pos, &pl_pos) < 5000.0f * 5000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 15;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return true;
        }
    }
    return false;
}

/* Puts it on the middle of the ground it stands on, along the way. */
static void Em31PosMove(cEm31* em, u32 no)
{
    if (em->pos.x < -44500.0f) {
        em->pos.x = -53000.0f;
        if (em->pos.z < 65000.0f) {
            em->pos.z = 65000.0f;
        }
        if (em->pos.z > 75000.0f) {
            em->pos.z = 75000.0f;
        }
        em->pos.y = 17361.0f;
        if (em->ang.y > -RAD(90.0f) && em->ang.y < RAD(90.0f)) {
            if (no) {
                em->ang.y = 0.0f;
            } else {
                em->ang.y = RAD(30.0f);
            }
        } else {
            if (no) {
                em->ang.y = RAD(180.0f);
            } else {
                em->ang.y = RAD(210.0f);
            }
        }
    } else if (em->pos.x < -32000.0f && em->pos.z > 55188.0f) {
        em->pos.x = -35000.0f;
        if (em->pos.z < 65000.0f) {
            em->pos.z = 65000.0f;
        }
        if (em->pos.z > 75000.0f) {
            em->pos.z = 75000.0f;
        }
        em->pos.y = 15861.0f;
        if (em->ang.y > -RAD(90.0f) && em->ang.y < RAD(90.0f)) {
            if (no) {
                em->ang.y = 0.0f;
            } else {
                em->ang.y = RAD(30.0f);
            }
        } else {
            if (no) {
                em->ang.y = RAD(180.0f);
            } else {
                em->ang.y = RAD(210.0f);
            }
        }
    } else {
        em->pos.x = -28822.0f;
        em->pos.y = 15861.0f;
        em->pos.z = 53249.0f;
        if (em->ang.y > -RAD(90.0f) && em->ang.y < RAD(90.0f)) {
            if (no) {
                em->ang.y = 0.0f;
            } else {
                em->ang.y = RAD(30.0f);
            }
        } else {
            if (no) {
                em->ang.y = RAD(180.0f);
            } else {
                em->ang.y = RAD(210.0f);
            }
        }
    }
}

static bool Em31PlAreaCk(cEm31* em)
{
    Vec pos[2] = {
        { -51085.0f, 19361.0f, 52299.0f },
        { -37130.0f, 17861.0f, 87721.0f },
    };

    for (u32 i = 0; i < 2; i++) {
        if (SQ_DIST_XZ(&pPL->pos, &pos[i]) > 3000.0f * 3000.0f) {
            continue;
        }
        if (ABSF(pPL->pos.y - pos[i].y) > 500.0f) {
            continue;
        }
        return true;
    }
    return false;
}

static void Em31PlDie()
{
    Vec pos;
    Vec speed;
    cParts* parts;
    cObj* obj;
    u32 model;

    if (isEffJpn()) {
        PlSetDamageSe(13);
        EstSet(pPL, -1, NULL, NULL, 0x29, 0x29, 0, 0, pPL, NULL);
        return;
    }
    SndCall(1, 0x3E, &pPL->pos, 0, 0, pPL);
    EstSet(pPL, -1, NULL, NULL, 0x29, 0x27, 0, 0, pPL, NULL);
    pPL->setHead(0);
    parts = pPL->getPartsPtr(3);
    if (pG->pl_type == 2) {
        pos.x = 0.0f;
        pos.y = 84.0f;
        pos.z = 0.0f;
    } else {
        pos.x = 0.0f;
        pos.y = 68.0f;
        pos.z = 28.0f;
    }
    speed.x = 0.0f;
    speed.y = 50.0f;
    speed.z = -25.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    PSMTXMultVecSR(pPL->mat, &speed, &speed);
    if (pG->pl_type == 2) {
        model = DataAdr(pG->pl_data, 13);
    } else if (pG->sub_costume == 2 && pG->pl_type == 0) {
        model = DataAdr(pG->pl_data, 137);
    } else {
        model = DataAdr(pG->pl_data, 7);
    }
    obj = SetObj01(DataAdr(pG->pl_data, 12), model, &pos, &pPL->ang, &speed, 10.0f, 150.0f, 1000, 0x11);
    if (obj) {
        obj->light_info.flag = 1;
        Obj01SetEst(obj, 0xFFFFFFFF, 0xFFFFFFFF, 4, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    }
    EstSet(obj, -1, NULL, NULL, 0x29, 0x28, 0, 0, obj, NULL);
}

/* What the infrared scope shows of the weak places. */
static void Em31ObjSet(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    Vec pos;
    Vec ang;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    switch (em->type) {
    case 0:
    default:
        for (u32 i = 0; i < 4; i++) {
            EM31_EYE* eye = &wk->eye[i];
            eye->obj = SetObj00(DataAdr(em->motion_data, 6), DataAdr(em->motion_data, 7), &pos, &ang);
            if (eye->obj) {
                eye->obj->sca.x = 1.1f;
                eye->obj->sca.y = 1.1f;
                eye->obj->sca.z = 1.1f;
                eye->obj->light_info.flag = 0x80;
                OyaSetObj00(eye->obj, em, eye->parts_no);
                eye->obj->atari_info.off();
            }
        }
        break;
    case 1:
        wk->obj = SetObj00(DataAdr(em->motion_data, 6), DataAdr(em->motion_data, 7), &pos, &ang);
        if (wk->obj) {
            wk->obj->sca.x = 1.3f;
            wk->obj->sca.y = 1.3f;
            wk->obj->sca.z = 1.3f;
            wk->obj->light_info.flag = 0x80;
            OyaSetObj00(wk->obj, em, 11);
            wk->obj->atari_info.off();
        }
        break;
    }
}

static void Em31ObjDispCk(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    switch (em->type) {
    case 0:
    default:
        for (u32 i = 0; i < 4; i++) {
            EM31_EYE* eye = &wk->eye[i];
            if (eye->obj) {
                if (STA_CK(STATUS_FLAG_25) && eye->hp > 0 && em->hp > 0 && eye->shut == 0) {
                    eye->obj->be_flag |= BE_TRANS;
                    eye->obj->model_type = 0;
                } else {
                    eye->obj->be_flag &= ~BE_TRANS;
                    eye->obj->model_type = 1;
                }
            }
        }
        break;
    case 1:
        if (wk->obj) {
            if (STA_CK(STATUS_FLAG_25) && em->hp > 0 && em->yarare.flag & 1) {
                wk->obj->be_flag |= BE_TRANS;
                wk->obj->model_type = 0;
            } else {
                wk->obj->be_flag &= ~BE_TRANS;
                wk->obj->model_type = 1;
            }
        }
        break;
    }
}

void cEm31::setVoice(u32 no, int wait)
{
    EM31_WORK* w = &wk;

    if (type == 1) {
        SndStop(w->voice_id, 0);
        cParts* p = getPartsPtr(11);
        w->voice_id = SndCall(8, no, &p->world, id, 0, this);
        SndStop(w->breath_id, 0);
        w->breath_wait = wait;
    }
}

static void Em31BreathSe(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (em->type == 1) {
        if (wk->breath_wait) {
            wk->breath_wait--;
        } else {
            wk->breath_wait = 59;
            wk->breath_id = SndCall(8, 0x21, &em->getPartsPtr(11)->world, em->id, 0, em);
        }
    }
}

/* Some motions have a voice of their own. */
static void Em31VoiceStop(cEm31* em)
{
    EM31_WORK* wk = &em->wk;

    if (em->type != 1) {
        return;
    }
    if (em->motion.se_no == 0) {
        return;
    }
    switch (em->motion.se_no) {
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1D:
    case 0x20:
    case 0x38:
        SndStop(wk->breath_id, 0);
        wk->breath_wait = 2;
        break;
    }
}
