/* The boss of room 31b, who fights with long arms and a tail. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em32.h"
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
#include "em_barred.h"
#include "em_cloth.h"
#include "em_dmg.h"
#include "em_door.h"
#include "em_rack.h"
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
#include "new.h"
#include "sub.h"
#include "math.h"
#include "item.h"
#include "light.h"
#include "motion.h"
#include "obj.h"
#include "pad.h"
#include "pl_wep.h"
#include "obj00.h"
#include "obj01.h"
#include "obj10.h"
#include "obj12.h"
#include "obj13.h"
#include "obj15.h"
#include "obj16.h"
#include "obj1d.h"
#include "obj20.h"
#include "obj_wep.h"
#include "pen_cloth.h"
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

/* The functions of this file in their order; Em32_R1_1B = the state r_no[1] 0x1B. */
void Em32Init(cEm* em);
static void Em32DamageCk(cEm32* em);
static void Em32_R0_Init(cEm32* em);
static void Em32_R0_Move(cEm32* em);
static void Em32_R1_ck_none(cEm32* em);
static void Em32_R1_00(cEm32* em);
static void Em32_R1_01(cEm32* em);
static void Em32_R1_02(cEm32* em);
static void Em32_R1_03(cEm32* em);
static void Em32_R1_04(cEm32* em);
static void Em32_R1_05(cEm32* em);
static void Em32_R1_06(cEm32* em);
static void Em32_R1_07(cEm32* em);
static void Em32_R1_08(cEm32* em);
static void Em32_R1_09(cEm32* em);
static void Em32_R1_0A(cEm32* em);
static void Em32_R1_0B(cEm32* em);
static void Em32_R1_0C(cEm32* em);
static void Em32_R1_0D(cEm32* em);
static void Em32_R1_0E(cEm32* em);
static void Em32_R1_0F(cEm32* em);
static void Em32_R1_ck_10(cEm32* em);
static void Em32_R1_10(cEm32* em);
static void Em32_R1_11(cEm32* em);
static void Em32PlCatch_00(cPlayer* pl);
static void Em32_R1_12(cEm32* em);
static void Em32ActAvoid(cEm* e);
static void Em32ActAvoid2(cEm* e);
static void Em32PlAvoid_00(cPlayer* pl);
static void Em32ActAvoid3(cEm* e);
static void Em32PlAvoid_01(cPlayer* pl);
static void Em32ActAvoid4(cEm* e);
static void Em32PlAvoid_02(cPlayer* pl);
static void Em32AvoidCamera(cEm32* em);
static void Em32_R1_13(cEm32* em);
static void Em32_R1_14(cEm32* em);
static void Em32_R1_15(cEm32* em);
static void Em32_R1_16(cEm32* em);
static void Em32_R1_17(cEm32* em);
static void Em32_R1_18(cEm32* em);
static void Em32_R1_19(cEm32* em);
static void Em32_R1_ck_1A(cEm32* em);
static void Em32_R1_1A(cEm32* em);
static void Em32_R1_1B(cEm32* em);
static void Em32PlCatch_01(cPlayer* pl);
static void Em32_R1_1C(cEm32* em);
static void Em32_R1_ck_1D(cEm32* em);
static void Em32_R1_1D(cEm32* em);
static void Em32_R1_1E(cEm32* em);
static void Em32PlCatch_02(cPlayer* pl);
static void Em32_R1_1F(cEm32* em);
static void Em32_R1_20(cEm32* em);
static void Em32_R0_Damage(cEm32* em);
static void Em32_R1_Dm_00(cEm32* em);
static void Em32_R0_Die(cEm32* em);
static void Em32_R1_Die_00(cEm32* em);
static void Em32RouteCk(cEm32* em);
static void Em32NeckMove(cEm32* em);
static void Em32ClothInit(cEm32* em);
static void Em32ClothMove(cEm32* em);
static void Em32TurnMotionSet(cEm32* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag);
static void Em32PartsHitCk(cEm32* em, u32 no, int parts);
static bool Em32AtkHitCk(cEm32* em, u32 no, Vec* pos, Vec* old);
static bool Em32WallCk(cEm32* em);
static bool Em32NextAct(cEm32* em);
static bool Em32JumpCk(cEm32* em);
static bool Em32DivePosCk(cEm32* em);
static bool Em32DiveOutCk(cEm32* em);
static bool Em32PointCk_00(cEm32* em);
static bool Em32PointCk_01(cEm32* em);
static void Em32PointSet(cEm32* em);
static bool Em32JumpPosCk(cEm32* em);
static void Em32PlDamageSe();
static void Em32PlShoot();
static void Em32PlPosCk(cEm32* em);
static void Em32HoleCk(cEm32* em);
static int Em32GetDamage(cEm32* em);
static bool Em32BackCk(cEm32* em);
static void Em32BloodSet(cEm32* em);
static void Em32ModelSet(cEm32* em);
static void Em32PlDieSet(cEm32* em);
static void Em32PlDieEffSet(cEm32* em);
static void Em32PlDamage_00(cPlayer* pl);
static void Em32RackBreak(cEm32* em);
static void Em32YarareSet(cEm32* em, u32 on);
static void Em32BarredBreak(cEm32* em);
static void Em32SubMotionMove(cEm32* em);
static void Em32StepSe(cEm32* em);
static void Em32VoiceStop(cEm32* em);
static void Em32ScaleMove(cEm32* em);
static void Em32PointFit(cEm32* em);
static bool Em32PlHideCk(cEm32* em);

extern FOOT_SHADOW_TBL Em32_fs_tbl;

typedef void (*Em32Func)(cEm32* em);

/* By r_no[0]. */
static Em32Func Em32_R0_tbl[] = {
    Em32_R0_Init, Em32_R0_Move, Em32_R0_Damage, Em32_R0_Die,
};

/* By r_no[1], two for each state: the first looks whether another state begins. */
static Em32Func Em32_R1_tbl[] = {
    Em32_R1_ck_none, Em32_R1_00,
    Em32_R1_ck_none, Em32_R1_01,
    Em32_R1_ck_none, Em32_R1_02,
    Em32_R1_ck_none, Em32_R1_03,
    Em32_R1_ck_none, Em32_R1_04,
    Em32_R1_ck_none, Em32_R1_05,
    Em32_R1_ck_none, Em32_R1_06,
    Em32_R1_ck_none, Em32_R1_07,
    Em32_R1_ck_none, Em32_R1_08,
    Em32_R1_ck_none, Em32_R1_09,
    Em32_R1_ck_none, Em32_R1_0A,
    Em32_R1_ck_none, Em32_R1_0B,
    Em32_R1_ck_none, Em32_R1_0C,
    Em32_R1_ck_none, Em32_R1_0D,
    Em32_R1_ck_none, Em32_R1_0E,
    Em32_R1_ck_none, Em32_R1_0F,
    Em32_R1_ck_10, Em32_R1_10,
    Em32_R1_ck_none, Em32_R1_11,
    Em32_R1_ck_none, Em32_R1_12,
    Em32_R1_ck_none, Em32_R1_13,
    Em32_R1_ck_none, Em32_R1_14,
    Em32_R1_ck_none, Em32_R1_15,
    Em32_R1_ck_none, Em32_R1_16,
    Em32_R1_ck_none, Em32_R1_17,
    Em32_R1_ck_none, Em32_R1_18,
    Em32_R1_ck_none, Em32_R1_19,
    Em32_R1_ck_1A, Em32_R1_1A,
    Em32_R1_ck_none, Em32_R1_1B,
    Em32_R1_ck_none, Em32_R1_1C,
    Em32_R1_ck_1D, Em32_R1_1D,
    Em32_R1_ck_none, Em32_R1_1E,
    Em32_R1_ck_none, Em32_R1_1F,
    Em32_R1_ck_none, Em32_R1_20,
};

static Em32Func Em32_Dm_tbl[] = {
    Em32_R1_Dm_00,
};

static Em32Func Em32_Die_tbl[] = {
    Em32_R1_Die_00,
};

/* How hard its arms and tail hit. */
static ATK_INFO Em32_atk[] = {
    { 400.0f, 8, 1100, 0, 10 },
    { 400.0f, 8, 0, 4, 10 },
    { 400.0f, 8, 1100, 0, 10 },
    { 1200.0f, 8, 0, 4, 10 },
    { 600.0f, 8, 1100, 0, 10 },
    { 600.0f, 8, 1100, 0, 10 },
    { 600.0f, 8, 1100, 0, 10 },
};

/* The parts of the cloth, what each hangs on, what hangs on it, and its resistance. */
static u8 Em32_cloth_parts[] = { 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x3D, 0x3E, 0x3F, 0x40 };
static u8 Em32_cloth_parent[] = { 0xFF, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0xFF, 0x3D, 0x3E, 0x3F };
static u8 Em32_cloth_child[] = { 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0xFF, 0x3E, 0x3F, 0x40, 0xFF };
static float Em32_cloth_limit[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

extern "C" void _prolog()
{
    EmInitFunc = Em32Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em32Init(cEm* em)
{
    em = EmMgr.cknew<cEm32>(em);
    em->motion.state |= 0x800000;
}

static void Em32DamageCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case DMG_TYPE_FIRE:
        case DMG_TYPE_FIRE_4:
        case DMG_TYPE_FIRE_5:
        case DMG_TYPE_FIRE_7:
            if (wk->fire_wait == 0) {
                int lock;

                wk->fire_wait = 120;
                if (wk->form != 2) {
                    lock = 1;
                } else {
                    lock = 0;
                }
                if (wk->flag & 0x800) {
                    lock = 1;
                }
                LifeDownSet2(em, 500, 0, lock);
                if (wk->flag & 0x800) {
                    return;
                }
                if (em->hp <= 0) {
                    EmSetDie(em);
                    EmSetDieCnt(em);
                    em->r_no[0] = 3;
                    em->r_no[1] = 0;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                wk->dm_point = 0;
                em->dmg_info.kind = WEP_GRE_FIRE;
                em->r_no[0] = 2;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                return;
            }
            break;
        }
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    wk->flag |= 0x200;
    if (em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN || em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    int near_hit = 0;
    if (em->dmg_info.yarare->dist2 < 36000000.0f) {
        near_hit = 1;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 17;
    }
    LifeDownSet2(em, Em32GetDamage(em), 0, wk->form != 2);
    Em32BloodSet(em);
    SndCall(8, 0xA, &em->pos, em->id, 0, em);
    if (em->hp <= 0) {
        EmSetDie(em);
        EmSetDieCnt(em);
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x800) {
        return;
    }
    if (wk->flag & 8) {
        return;
    }
    if (wk->flag & 0x100) {
        return;
    }
    if (wk->form == 1 && (wk->flag & 0x100000)) {
        int hp = em->hp;
        if (hp <= em->max_hp / 2) {
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    int point;
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_VP70:
    case WEP_ADA_RUGER:
    case WEP_WESKER_RUGER:
        point = (u8)(Rnd() % 10) + 10;
        break;
    case WEP_MACHINEGUN:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        point = (u8)(Rnd() % 10) + 5;
        break;
    case WEP_TOMPSON:
        point = (u8)(Rnd() % 20) + 20;
        break;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_KNIFE:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_ADA_HK_SNIPER:
        point = (u8)(Rnd() % 25) + 25;
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near_hit) {
            point = (u8)(Rnd() % 70) + 50;
        } else {
            point = (u8)(Rnd() % 20) + 10;
        }
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_WESKER_GOVERNMENT:
        point = (u8)(Rnd() % 100) + 50;
        break;
    case WEP_KLAUSER_BLADE:
    default:
        point = 1000;
        break;
    case WEP_MINE:
        point = 0;
        break;
    }
    if (wk->form == 1) {
        point /= 2;
    }
    if (wk->form == 2) {
        point /= 4;
    }
    wk->dm_point += point;
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_RIOT_GUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
        if (wk->dm_point > 100) {
            wk->dm_point = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case WEP_MINE:
        break;
    case WEP_KLAUSER_BLADE:
    default:
        wk->dm_point = 0;
        em->r_no[0] = 2;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
}

void cEm32::move()
{
    cEm32* em = this;
    EM32_WORK* wk = &em->wk;
    float old_dist;
    float dist;

    if (em->r_no[0] != 0) {
        Em32DamageCk(em);
    }
    wk->flag &= ~0x9CD5F;
    if (wk->act_wait) {
        wk->act_wait--;
    }
    if (wk->point_wait) {
        wk->point_wait--;
    }
    if (wk->atk_wait) {
        wk->atk_wait--;
    }
    if (wk->fire_wait) {
        wk->fire_wait--;
    }
    if (wk->form != 2 && em->hp <= 1) {
        wk->act_wait = 30;
        wk->atk_wait = 30;
    }
    wk->break_no = 0xFF;
    wk->break_no2 = 0xFF;
    if (em->r_no[0] != 0) {
        Em32RouteCk(em);
    }
    Em32PlPosCk(em);
    Em32_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    Em32SubMotionMove(em);
    Em32NeckMove(em);
    em->partsWorldCalc();
    Em32ScaleMove(em);
    old_dist = SQRTF(SQ_DIST_XZ(&em->old_pos, &em->pos));
    EmAtCheck(em);
    em->atari_info.move();
    if (!(wk->flag & 0x40)) {
        SatMgr.check(em, 0);
    }
    dist = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    if (dist < old_dist * 0.5f) {
        wk->stop_count++;
    } else {
        wk->stop_count = 0;
    }
    Em32ClothMove(em);
    if (em->hp > 0 && (be_flag & BE_TRANS) && !(wk->flag & 0x10000)) {
        if (wk->se_wait) {
            wk->se_wait--;
        } else {
            wk->se_wait = 59;
            SndCall(8, 0x30, &em->pos, em->id, 0, em);
        }
    }
    Em32VoiceStop(em);
    if (wk->flag & 0x20000) {
        be_flag |= BE_FOOT_SHADOW;
        if (wk->flag & 0x10000) {
            if (em->shadow_fade < 0xF7) {
                em->shadow_fade += 8;
            } else {
                em->shadow_fade = 0xFF;
            }
        } else {
            if (em->shadow_fade > 8) {
                em->shadow_fade -= 8;
            } else {
                em->shadow_fade = 0;
            }
        }
    } else {
        be_flag &= ~BE_FOOT_SHADOW;
    }
}

static void Em32_R0_Init(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cModelInfo* info;
    cParts* p;
    Vec ofs;

    if (!em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5))) {
        em->r_no[0] = 0xFF;
        return;
    }
    info = ModInfoMgr.create(DataAdr(em->motion_data, 6), DataAdr(em->motion_data, 5));
    if (info) {
        em->addModel(info);
    }
    wk->field_0xb40 = 0;
    info = ModInfoMgr.create(DataAdr(em->motion_data, 7), DataAdr(em->motion_data, 5));
    if (info) {
        em->addModel(info);
    }
    em->be_flag |= 0x1000000;
    EspDataLoad(DataAdr(em->motion_data, 8), 0x2A, ESP_DATALOAD_FLG_0);
    Em32ModelSet(em);
    wk->pl_wep = NULL;
    wk->ctrl12 = GetCtrlCtrl12();
    em->foot_shadow = &Em32_fs_tbl;
    Em32ClothInit(em);
    em->getPartsPtr(0x21)->flag |= 0x1000;
    em->getPartsPtr(0x27)->flag |= 0x1000;
    em->getPartsPtr(0x2D)->flag |= 0x1000;
    em->getPartsPtr(0x33)->flag |= 0x1000;
    em->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 1500.0f, 1, 0x2000, 10);
    em->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    em->state.setFlag(1);
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 0.0f;
    SetObaModel(em, 0x1C, &ofs, 700.0f, 900.0f, 0);
    SetObaModel(em, 0x1D, &ofs, 700.0f, 900.0f, 0);
    SetObaModel(em, 0x1E, &ofs, 700.0f, 900.0f, 0);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 300.0f, 200.0f, 2, 5);
    YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 250.0f, 200.0f, 3, 5);
    YarareAdd(em, &wk->yarare[1], 0.0f, 0.0f, 0.0f, 320.0f, 200.0f, 4, 5);
    YarareAdd(em, &wk->yarare[2], 0.0f, 0.0f, 0.0f, 200.0f, 100.0f, 6, 5);
    YarareAdd(em, &wk->yarare[3], 0.0f, 0.0f, -200.0f, 350.0f, 200.0f, 0x1B, 5);
    YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, -200.0f, 350.0f, 200.0f, 0x1C, 5);
    YarareAdd(em, &wk->yarare[5], 0.0f, 0.0f, -200.0f, 500.0f, 200.0f, 0x1D, 5);
    YarareAdd(em, &wk->yarare[6], 0.0f, 0.0f, -200.0f, 500.0f, 200.0f, 0x1E, 5);
    YarareAdd(em, &wk->yarare[7], 0.0f, 0.0f, -200.0f, 400.0f, 200.0f, 0x1F, 5);
    YarareAdd(em, &wk->yarare[8], 0.0f, 50.0f, -150.0f, 350.0f, 150.0f, 0x20, 5);
    YarareAdd(em, &wk->yarare[9], -450.0f, 0.0f, 0.0f, 130.0f, 450.0f, 9, 3);
    YarareAdd(em, &wk->yarare[10], -500.0f, 0.0f, 0.0f, 115.0f, 500.0f, 0xA, 3);
    YarareAdd(em, &wk->yarare[11], -150.0f, 0.0f, 0.0f, 150.0f, 150.0f, 0xC, 3);
    YarareAdd(em, &wk->yarare[12], 0.0f, 0.0f, 0.0f, 150.0f, 450.0f, 0x12, 3);
    YarareAdd(em, &wk->yarare[13], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 0x13, 3);
    YarareAdd(em, &wk->yarare[14], 0.0f, 0.0f, 0.0f, 150.0f, 300.0f, 0x14, 3);
    YarareAdd(em, &wk->yarare[15], 0.0f, 0.0f, 0.0f, 150.0f, 250.0f, 0x15, 3);
    YarareAdd(em, &wk->yarare[16], 0.0f, 0.0f, 0.0f, 130.0f, 250.0f, 0x16, 3);
    YarareAdd(em, &wk->yarare[17], 0.0f, -500.0f, 0.0f, 150.0f, 600.0f, 0x22, 1);
    YarareAdd(em, &wk->yarare[18], 0.0f, -800.0f, 0.0f, 150.0f, 800.0f, 0x23, 1);
    YarareAdd(em, &wk->yarare[19], 0.0f, -500.0f, 0.0f, 150.0f, 600.0f, 0x28, 1);
    YarareAdd(em, &wk->yarare[20], 0.0f, -800.0f, 0.0f, 150.0f, 800.0f, 0x29, 1);
    YarareAdd(em, &wk->yarare[21], 0.0f, -500.0f, 0.0f, 150.0f, 600.0f, 0x2E, 1);
    YarareAdd(em, &wk->yarare[22], 0.0f, -800.0f, 0.0f, 150.0f, 800.0f, 0x2F, 1);
    YarareAdd(em, &wk->yarare[23], 0.0f, -500.0f, 0.0f, 150.0f, 600.0f, 0x34, 1);
    YarareAdd(em, &wk->yarare[24], 0.0f, -800.0f, 0.0f, 150.0f, 800.0f, 0x35, 1);
    YarareAdd(em, &wk->yarare[25], 0.0f, 0.0f, 0.0f, 250.0f, 300.0f, 0x56, 0);
    YarareAdd(em, &wk->yarare[26], 0.0f, 0.0f, 0.0f, 250.0f, 300.0f, 0x57, 0);
    YarareAdd(em, &wk->yarare[27], 0.0f, 0.0f, 0.0f, 250.0f, 300.0f, 0x58, 0);
    em->setTarget(2, 0.0f, 0.0f, 0.0f);
    wk->flag = 0;
    wk->neck_ang = 0.0f;
    wk->act_wait = 0;
    wk->point_wait = (u8)(Rnd() % 150) + 150;
    wk->atk_wait = 600;
    wk->next_no = 0;
    wk->break_no = 0xFF;
    wk->dm_point = 0;
    wk->voice_wait = 59;
    wk->voice_id = 0;
    wk->eff_kind = EspPullCoreKind();
    wk->eff_kind2 = EspPullCoreKind();
    wk->eff_kind3 = EspPullCoreKind();
    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 0, wk->eff_kind, em, NULL);
    wk->form = 0;
    wk->sub_motion = (MOTION_INFO*)mem_alloc(0xF0, NULL, 0, true, 13, 16);
    if (wk->sub_motion) {
        memset(wk->sub_motion, 0, 0xF0);
    }
    p = em->getPartsPtr(0x53);
    p->sca.x = 0.0f;
    p->sca.y = 0.0f;
    p->sca.z = 0.0f;
    em->hp = 500;
    em->r_no[0] = 1;
    em->r_no[1] = 6;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 0, 1, 0);
    MotionMove(em, NULL);
    Em32_R0_Move(em);
    if (wk->sub_motion) {
        wk->sub_motion->seq_speed = 1.0f;
        MotionSetCore(em, wk->sub_motion, EmMotion(em, 173), NULL, 0, 4, 0);
    }
}

static void Em32_R0_Move(cEm32* em)
{
    Em32_R1_tbl[em->r_no[1] * 2](em);
    Em32_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em32_R1_ck_none(cEm32* em)
{
}

static void Em32_R1_00(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x4800;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 67), EmMotion(em, 68), 3, 1, 0);
        wk->yarare[25].flag |= 1;
        wk->yarare[26].flag |= 1;
        wk->yarare[27].flag |= 1;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 5, 0, wk->eff_kind2, em, NULL);
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 6, 0, wk->eff_kind, em, NULL);
        SndStop(wk->voice_id, 0);
        wk->voice_wait = 2;
        SndCall(8, 0x17, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->form = 1;
            wk->act_wait = 10;
            em->r_no[0] = 1;
            em->r_no[1] = 6;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em32_R1_01(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 123), EmMotion(em, 124), 3, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x22, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0xb94 = 450;
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->form == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            wk->form = 2;
        }
        if (wk->form != 2) {
            wk->flag |= 0x800;
        }
        break;
    }
}

static void Em32_R1_02(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->be_flag &= ~BE_TRANS;
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), EmMotion(em, 84), 0, 5, 0);
        MotionMove(em, NULL);
        if (!(em->em_flag & 1)) {
            break;
        }
        em->em_flag &= ~0x1;
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), EmMotion(em, 84), 0, 5, 0);
        Em32YarareSet(em, 1);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 1, wk->eff_kind, em, NULL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xC, 1, wk->eff_kind, em, NULL);
        em->be_flag |= BE_TRANS;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xD;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em32_R1_03(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->be_flag &= ~BE_TRANS;
        em->alpha = 0.0f;
        bool wait = !(em->em_flag & 1);
        if (wait) {
            break;
        }
        em->em_flag &= ~0x1;
        Em32YarareSet(em, 1);
        Em32PointSet(em);
        em->r_no[0] = 1;
        em->r_no[1] = 0x18;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    }
}

static void Em32_R1_04(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 121), NULL, 0, 1, 0);
        em->be_flag |= BE_TRANS;
        em->alpha = 1.0f;
        Em32YarareSet(em, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->be_flag &= ~BE_TRANS;
            em->alpha = 0.0f;
            em->r_no[2]++;
        }
        break;
    }
}

static void Em32_R1_05(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        em->be_flag &= ~BE_TRANS;
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 122), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (!(em->em_flag & 1)) {
            break;
        }
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 122), NULL, 0, 1, 0);
        Em32YarareSet(em, 1);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 1, wk->eff_kind, em, NULL);
        em->be_flag |= BE_TRANS;
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        break;
    }
}

static void Em32_R1_06(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em32YarareSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 30, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
            break;
        }
        wk->flag |= 0x200;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (!(wk->flag & 0x200)) {
            if (em->pl_dist < 64000000.0f) {
                wk->flag |= 0x200;
            }
            if (em->pl_dist < 225000000.0f && wk->pl_ang < RAD(30.0f)) {
                wk->flag |= 0x200;
            }
        } else if (wk->act_wait == 0) {
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->form == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (em->hp < 2 && em->pos.x <= 25338.0f && Em32PointCk_00(em)) {
        return;
    }
    Em32StepSe(em);
}

static void Em32_R1_07(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    Em32YarareSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 5, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
            break;
        }
        wk->flag &= ~0x1;
        wk->timer = 15;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
            break;
        }
        switch (wk->form) {
        case 0:
        default:
            if (Em32BackCk(em)) {
                break;
            }
            if (wk->flag & 1) {
                if (wk->pl_next_ang < RAD(60.0f) && wk->pl_next_dist < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->pl_next_dist < 4000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xF;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x10;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    break;
                }
                if (wk->pl_next_ang < RAD(30.0f) && wk->pl_next_dist > 9000000.0f && wk->pl_next_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x12;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
            break;
        case 1:
            if (wk->pl_ang < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->pl_ang < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        case 2:
            break;
        }
        if (em->dmg_info.isDamage()) {
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->form == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->hit || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->form == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em32StepSe(em);
}

static void Em32_R1_08(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    float ang;
    float rate;

    wk->flag |= 0x10;
    Em32YarareSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            wk->turn_mot = EmMotion(em, 11);
            wk->turn_seq = EmMotion(em, 12);
            wk->turn_mot2 = EmMotion(em, 13);
            wk->turn_mot3 = EmMotion(em, 14);
            break;
        case 1:
            wk->turn_mot = EmMotion(em, 63);
            wk->turn_seq = EmMotion(em, 64);
            wk->turn_mot2 = EmMotion(em, 65);
            wk->turn_mot3 = EmMotion(em, 66);
            break;
        case 2:
            wk->turn_mot = EmMotion(em, 58);
            wk->turn_seq = EmMotion(em, 59);
            wk->turn_mot2 = EmMotion(em, 60);
            wk->turn_mot3 = EmMotion(em, 61);
            break;
        }
        wk->turn_flag = 5;
        wk->turn_hokan = 10;
        if (em->r_no[3]) {
            wk->turn_hokan = 0;
        }
        wk->turn_frame = 0;
        wk->turn = 0.0f;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->target_route, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->turn = wk->turn * 0.9f + rate * 0.1f;
        em->ang.y += wk->turn * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->turn_mot, wk->turn_mot2, wk->turn_mot3, wk->turn_seq, NULL, NULL, wk->turn_flag);
        if (MotionMove(em, NULL)) {
            if (Em32WallCk(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        switch (wk->form) {
        case 0:
        default:
            if (em->pos.x > 7000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em32BackCk(em)) {
                break;
            }
            if (wk->flag & 1) {
                if (wk->pl_next_ang < RAD(60.0f) && wk->pl_next_dist < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->pl_next_dist < 4000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xF;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x10;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    break;
                }
                if (wk->atk_wait == 0 && wk->pl_next_ang < RAD(30.0f) && wk->pl_next_dist > 9000000.0f && wk->pl_next_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x12;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (wk->point_wait == 0 && em->pl_dist > 36000000.0f) {
                if (Rnd() % 10 >= 8) {
                    Em32PointCk_00(em);
                } else {
                    wk->point_wait = (u8)(Rnd() % 150) + 150;
                }
            }
            break;
        case 1: {
            int hp = em->hp;
            if (hp <= em->max_hp / 2 && (wk->flag & 0x100000)) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->pl_ang < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->pl_ang < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        case 2:
            if (wk->pl_ang < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em32PartsHitCk(em, 4, 0x54);
            Em32PartsHitCk(em, 4, 0x55);
            Em32PartsHitCk(em, 4, 0x56);
            Em32PartsHitCk(em, 4, 0x57);
            Em32PartsHitCk(em, 4, 0x58);
            Em32PartsHitCk(em, 4, 0x59);
            Em32PartsHitCk(em, 4, 0x5A);
            Em32PartsHitCk(em, 4, 0x5B);
            Em32PartsHitCk(em, 4, 0x5C);
            Em32PartsHitCk(em, 4, 0x5D);
        }
        break;
    }
    if ((wk->flag & 0x1000) && Em32NextAct(em)) {
        return;
    }
    if (em->hp < 2 && em->pos.x <= 25338.0f && Em32PointCk_00(em)) {
        return;
    }
    if (Em32JumpCk(em)) {
        return;
    }
    Em32RackBreak(em);
    if (wk->stop_count > 30 && wk->form != 0) {
        wk->stop_count = 0;
        if (Rnd() % 10 >= 5) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x20;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    Em32StepSe(em);
}

static void Em32_R1_09(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    float ang;
    float rate;

    wk->flag |= 0x10;
    Em32YarareSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            wk->turn_mot = EmMotion(em, 33);
            wk->turn_seq = EmMotion(em, 34);
            wk->turn_mot2 = EmMotion(em, 35);
            wk->turn_mot3 = EmMotion(em, 36);
            break;
        case 1:
            wk->turn_mot = EmMotion(em, 93);
            wk->turn_seq = EmMotion(em, 94);
            wk->turn_mot2 = EmMotion(em, 95);
            wk->turn_mot3 = EmMotion(em, 96);
            break;
        case 2:
            wk->turn_mot = EmMotion(em, 48);
            wk->turn_seq = EmMotion(em, 49);
            wk->turn_mot2 = EmMotion(em, 50);
            wk->turn_mot3 = EmMotion(em, 51);
            break;
        }
        wk->turn_flag = 5;
        wk->turn_hokan = 10;
        wk->turn_frame = 0;
        wk->timer = Rnd() % 4 + 3;
        wk->turn = 0.0f;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->target_route, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->turn = wk->turn * 0.9f + rate * 0.1f;
        em->ang.y += wk->turn * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->turn_mot, wk->turn_mot2, wk->turn_mot3, wk->turn_seq, NULL, NULL, wk->turn_flag);
        if (MotionMove(em, NULL)) {
            if (wk->timer == 0) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->timer--;
            if (Em32WallCk(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        switch (wk->form) {
        case 0:
        default:
            if (em->pos.x > 7000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em32BackCk(em)) {
                break;
            }
            if (wk->flag & 1) {
                if (wk->pl_next_ang < RAD(60.0f) && wk->pl_next_dist < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->pl_next_dist < 4000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xF;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x10;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    break;
                }
                if (wk->atk_wait == 0 && wk->pl_next_ang < RAD(30.0f) && wk->pl_next_dist > 9000000.0f && wk->pl_next_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x12;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (wk->point_wait == 0 && em->pl_dist > 36000000.0f) {
                if (Rnd() % 10 >= 8) {
                    Em32PointCk_00(em);
                } else {
                    wk->point_wait = (u8)(Rnd() % 150) + 150;
                }
            }
            break;
        case 1: {
            int hp = em->hp;
            if (hp <= em->max_hp / 2 && (wk->flag & 0x100000)) {
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->pl_ang < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->pl_ang < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        case 2:
            if (wk->pl_ang < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        break;
    }
    if ((wk->flag & 0x1000) && Em32NextAct(em)) {
        return;
    }
    if (em->hp < 2 && em->pos.x <= 25338.0f && Em32PointCk_00(em)) {
        return;
    }
    if (Em32JumpCk(em)) {
        return;
    }
    Em32RackBreak(em);
    if (wk->stop_count > 30 && wk->form != 0) {
        wk->stop_count = 0;
        if (Rnd() % 10 >= 5) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x20;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    Em32StepSe(em);
}

static void Em32_R1_0A(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        default:
        case 0:
            MotionSetCore(em, &em->motion, EmMotion(em, 117), EmMotion(em, 118), 3, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 117), EmMotion(em, 118), 3, 1, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 97), EmMotion(em, 98), 3, 1, 0);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->form == 2 && wk->pl_ang < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em32StepSe(em);
}

static void Em32_R1_0B(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    float ang;
    float rate;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        wk->turn_mot = EmMotion(em, 109);
        wk->turn_seq = EmMotion(em, 110);
        wk->turn_mot2 = EmMotion(em, 111);
        wk->turn_mot3 = EmMotion(em, 112);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x25, 0, wk->eff_kind2, em, NULL);
        wk->turn_flag = 1;
        wk->turn_hokan = 10;
        wk->turn_frame = 0;
        wk->turn = 0.0f;
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->target_route, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->turn = wk->turn * 0.9f + rate * 0.1f;
        em->ang.y += wk->turn * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->turn_mot, wk->turn_mot2, wk->turn_mot3, wk->turn_seq, NULL, NULL, wk->turn_flag);
        if (MotionMove(em, NULL)) {
            if (wk->hit) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2]++;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em32PartsHitCk(em, 6, 0x54);
            Em32PartsHitCk(em, 6, 0x55);
            Em32PartsHitCk(em, 6, 0x56);
            Em32PartsHitCk(em, 6, 0x57);
            Em32PartsHitCk(em, 6, 0x58);
            Em32PartsHitCk(em, 6, 0x59);
            Em32PartsHitCk(em, 6, 0x5A);
            Em32PartsHitCk(em, 6, 0x5B);
            Em32PartsHitCk(em, 6, 0x5C);
            Em32PartsHitCk(em, 6, 0x5D);
        }
        break;
    case 2:
        wk->turn_mot = EmMotion(em, 79);
        wk->turn_seq = EmMotion(em, 80);
        wk->turn_mot2 = EmMotion(em, 81);
        wk->turn_mot3 = EmMotion(em, 82);
        wk->turn_flag = 5;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x26, 0, wk->eff_kind2, em, NULL);
        wk->turn_hokan = 10;
        wk->turn_frame = 0;
        wk->hit = 0;
        em->r_no[2]++;
    case 3:
        ang = Muku(&em->pos, &wk->target_route, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->turn = wk->turn * 0.9f + rate * 0.1f;
        em->ang.y += wk->turn * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->turn_mot, wk->turn_mot2, wk->turn_mot3, wk->turn_seq, NULL, NULL, wk->turn_flag);
        if (MotionMove(em, NULL) || (em->motion.seq_flag & 4)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->hit) {
                wk->act_wait = 60;
                EffectEspDelete(0, wk->eff_kind2, em, NULL);
                EffectEspgenDelete(0, wk->eff_kind2, em);
                EffectEfmDelete(0, wk->eff_kind2, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                EffectEspDelete(0, wk->eff_kind2, em, NULL);
                EffectEspgenDelete(0, wk->eff_kind2, em);
                EffectEfmDelete(0, wk->eff_kind2, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->stop_count > 30) {
                wk->stop_count = 0;
                if (Rnd() % 10 >= 5) {
                    EffectEspDelete(0, wk->eff_kind2, em, NULL);
                    EffectEspgenDelete(0, wk->eff_kind2, em);
                    EffectEfmDelete(0, wk->eff_kind2, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x20;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (Rnd() % 10 >= 8) {
                EffectEspDelete(0, wk->eff_kind2, em, NULL);
                EffectEspgenDelete(0, wk->eff_kind2, em);
                EffectEfmDelete(0, wk->eff_kind2, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0x1F;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (pG->rank < 10) {
                if (Rnd() % 10 >= 8) {
                    EffectEspDelete(0, wk->eff_kind2, em, NULL);
                    EffectEspgenDelete(0, wk->eff_kind2, em);
                    EffectEfmDelete(0, wk->eff_kind2, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (em->pl_dist > 64000000.0f) {
                    EffectEspDelete(0, wk->eff_kind2, em, NULL);
                    EffectEspgenDelete(0, wk->eff_kind2, em);
                    EffectEfmDelete(0, wk->eff_kind2, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x26, 0, wk->eff_kind2, em, NULL);
        }
        if (em->motion.seq_flag & 1) {
            Em32PartsHitCk(em, 6, 0x54);
            Em32PartsHitCk(em, 6, 0x55);
            Em32PartsHitCk(em, 6, 0x56);
            Em32PartsHitCk(em, 6, 0x57);
            Em32PartsHitCk(em, 6, 0x58);
            Em32PartsHitCk(em, 6, 0x59);
            Em32PartsHitCk(em, 6, 0x5A);
            Em32PartsHitCk(em, 6, 0x5B);
            Em32PartsHitCk(em, 6, 0x5C);
            Em32PartsHitCk(em, 6, 0x5D);
        }
        break;
    }
    Em32RackBreak(em);
}

static void Em32_R1_0C(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            if (wk->target_ang < RAD(135.0f)) {
                if (wk->target_ang_dir < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 26), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 24), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 10, 1, 0);
            }
            break;
        case 1:
            if (wk->target_ang < RAD(135.0f)) {
                if (wk->target_ang_dir < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 103), EmMotion(em, 104), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 101), EmMotion(em, 102), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 99), EmMotion(em, 100), 10, 1, 0);
            }
            break;
        case 2:
            if (wk->target_ang < RAD(135.0f)) {
                if (wk->target_ang_dir < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 55), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 52), EmMotion(em, 53), 10, 1, 0);
            }
            break;
        }
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->form == 2 && wk->pl_ang < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em32RackBreak(em);
    Em32StepSe(em);
}

static void Em32_R1_0D(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    u8 frame;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.on();
        frame = 10;
        if (em->r_no[3]) {
            frame = 0;
            wk->flag |= 0x40;
        }
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 77), EmMotion(em, 78), frame, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 9, 0, wk->eff_kind3, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, frame, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 131), EmMotion(em, 132), frame, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x23, 0, wk->eff_kind3, em, NULL);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            switch (wk->form) {
            case 0:
            default:
                if ((wk->flag & 1) && wk->pl_next_ang < RAD(60.0f) && wk->pl_next_dist < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->pl_next_dist < 4000000.0f) {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0xF;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    } else {
                        em->r_no[0] = 1;
                        em->r_no[1] = 0x10;
                        em->r_no[2] = 0;
                        em->r_no[3] = 0;
                    }
                    return;
                }
                break;
            case 1:
                if (wk->pl_ang < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->pl_ang < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1C;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                break;
            case 2:
                if (Rnd() % 10 >= 8) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1F;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->form == 2) {
                if (wk->pl_ang < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else if (wk->target_ang > RAD(75.0f) && em->pl_dist > 12250000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xC;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (em->hp < 2 && em->pos.x <= 25338.0f) {
        Em32PointCk_00(em);
    }
}

static void Em32_R1_0E(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    float ang;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 75), EmMotion(em, 76), 10, 1, 0);
            wk->turn_ang = em->ang.y - RAD(90.0f);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 73), EmMotion(em, 74), 10, 1, 0);
            wk->turn_ang = em->ang.y + RAD(90.0f);
        }
        wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
        wk->hit = 0;
        wk->work0 = 24;
        wk->work1 = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 8) {
            ang = Muku(&em->pos, &wk->target_route, wk->turn_ang, RAD(5.625f));
            wk->turn_ang += ang;
            wk->turn_ang = LIMIT_ANGLE(wk->turn_ang);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->form == 0 && Rnd() % 10 >= 5 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->hit || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (em->pl_dist < 25000000.0f) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em32PartsHitCk(em, 0, 0x12);
            Em32PartsHitCk(em, 0, 0x13);
            Em32PartsHitCk(em, 0, 0x14);
            Em32PartsHitCk(em, 0, 0x15);
            Em32PartsHitCk(em, 0, 0x16);
            Em32PartsHitCk(em, 0, 0x17);
            Em32PartsHitCk(em, 0, 0x18);
            Em32PartsHitCk(em, 0, 0x19);
        }
        if (wk->work1) {
            wk->work1--;
            break;
        }
        if (wk->work0 && wk->hit == 0 && em->pl_dist < 36000000.0f) {
            wk->work0--;
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em32ActAvoid, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
        break;
    }
}

static void Em32_R1_0F(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 69), EmMotion(em, 70), 15, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xB, 0, wk->eff_kind3, em, NULL);
        wk->hit = 0;
        wk->work0 = 30;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->form == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->hit || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((em->pl_dist < 25000000.0f && pG->rank < 10) || wk->hit) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em32PartsHitCk(em, 0, 0x12);
            Em32PartsHitCk(em, 0, 0x13);
            Em32PartsHitCk(em, 0, 0x14);
            Em32PartsHitCk(em, 0, 0x15);
            Em32PartsHitCk(em, 0, 0x16);
            Em32PartsHitCk(em, 0, 0x17);
            Em32PartsHitCk(em, 0, 0x18);
            Em32PartsHitCk(em, 0, 0x19);
        }
        break;
    }
}

static void Em32_R1_ck_10(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec pl_pos;
    float ang;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    if (!(wk->flag & 1)) {
        return;
    }
    if (!(wk->flag & 0x80000)) {
        return;
    }
    if (em->motion.seq_flag & 1) {
        ang = GetXZAngle(&pPL->pos, &em->pos);
        Muku2(pPL->ang.y, ang, PI);
        pos = em->pos;
        pl_pos = pPL->pos;
        pos.y = pPL->pos.y + 500.0f;
        pl_pos.y = pPL->pos.y + 500.0f;
        if (SatMgr.hitCheck(pos, pl_pos, NULL, NULL, 0, 0)) {
            return;
        }
        Em32PartsHitCk(em, 1, 0x12);
        Em32PartsHitCk(em, 1, 0x13);
        Em32PartsHitCk(em, 1, 0x14);
        Em32PartsHitCk(em, 1, 0x15);
        Em32PartsHitCk(em, 1, 0x16);
        Em32PartsHitCk(em, 1, 0x17);
        Em32PartsHitCk(em, 1, 0x18);
        Em32PartsHitCk(em, 1, 0x19);
        if (wk->hit) {
            Em32SetState(em, 1, 0x11);
        }
    }
}

static void Em32_R1_10(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 15, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x15, 0, wk->eff_kind3, em, NULL);
        wk->work0 = 30;
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->form == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->hit || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((em->pl_dist < 25000000.0f && pG->rank < 10) || wk->hit) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em32_R1_11(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x800;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 43), NULL, 0, 1, 0);
        PlSetDamageSe(0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, -244.56f, 0.0f, -1746.94f, Em32PlCatch_00);
        GameAddPoint(LVADD_2);
        PlGachaInit();
        SndStop(wk->voice_id, 0);
        wk->voice_wait = 2;
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
        wk->work3 = SndCall(8, 0x15, &em->pos, em->id, 0, em);
        wk->timer = 0;
        wk->work0 = 0;
        wk->work2 = 0;
        em->dmg_info.set(0, 0);
        em->r_no[2]++;
    case 1:
        if (EmCatchMotionMove(em, 1.0f, 1.0f)) {
            em->dmg_info.time = 2;
            em->r_no[2] = 4;
            break;
        }
        if (wk->work0) {
            wk->work0--;
        } else {
            wk->work0 = 4;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 7, 0, 0, em, NULL);
        }
        if (em->motion.seq_frame > 10.0f - 0.3f && em->motion.seq_frame < 10.0f + 0.3f) {
            wk->work2 = SndCall(8, 0xE, &em->pos, em->id, 0, em);
        }
        if (em->motion.seq_frame > 30.0f - 0.3f && em->motion.seq_frame < 30.0f + 0.3f) {
            SndCall(8, 0x12, &pPL->pos, em->id, 0, pPL);
        }
        LifeDownSet2(pPL, 20, 0, 1);
        PlGachaMove();
        if ((pG->pl_life > 1 && PlGachaGet() > 30) || em->dmg_info.isDamage()) {
            em->r_no[2] = 2;
            break;
        }
        if (Em32PlHideCk(em)) {
            SndStop(wk->work2, 0);
            SndStop(wk->work3, 0);
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 44), EmMotion(em, 45), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, 244.4f, 0.0f, -1558.34f, Em32PlCatch_00);
        pPL->r_no[2] = 2;
        wk->timer = 15;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            em->atari_info.on();
            if (MotionMove(em, NULL)) {
                if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                    break;
                }
                if (wk->form == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                    break;
                }
                if (Rnd() % 10 >= 5 && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                    break;
                }
                if (wk->target_ang > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    wk->act_wait = 60;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        }
        if (em->motion.seq_flag & 1) {
            SndStop(wk->work2, 0);
            SndStop(wk->work3, 0);
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 46), EmMotion(em, 47), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, 0.0f, 0.0f, -1456.3f, Em32PlCatch_00);
        pPL->r_no[2] = 4;
        pG->pl_life = 0;
        em->r_no[2]++;
    case 5:
        em->dmg_info.time = 2;
        EmCatchMotionMove(em, 1.0f, 1.0f);
        break;
    }
    em->catch_pos = em->pos;
}

static void Em32PlCatch_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 137), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (*(u16*)pPL->catch_em->r_no != 0x1101) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 138), NULL, 0, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x29, 0, 0, pl, NULL);
        pl->work0 = 15;
        pl->r_no[2]++;
    case 3:
        if (pl->work0) {
            pl->work0--;
            EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else if (MotionMove(pl, NULL)) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 4:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 139), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 5:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pl->motion.seq_frame > 40.0f - 0.3f && pl->motion.seq_frame < 40.0f + 0.3f) {
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em32_R1_12(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    int len;
    int start;
    Mtx mat;
    Vec pos;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 71), EmMotion(em, 72), 10, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xA, 0, wk->eff_kind3, em, NULL);
        wk->hit = 0;
        wk->atk_wait = 600;
        wk->timer = 10;
        start = 25;
        len = 15;
        wk->work0 = start;
        wk->work1 = len;
        if (pG->rank < 4) {
            wk->work0 = 27;
            wk->work1 = 13;
        }
        if (pG->rank < 2) {
            wk->work0 = 30;
            wk->work1 = 10;
        }
        if (pG->rank >= 7) {
            wk->work0 = 22;
            wk->work1 = 18;
        }
        if (pG->rank >= 10) {
            wk->work0 = 20;
            wk->work1 = 20;
        }
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->form == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->hit || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((em->pl_dist < 25000000.0f && pG->rank < 10) || wk->hit) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.seq_flag & 1) {
            Em32PartsHitCk(em, 2, 0x12);
            Em32PartsHitCk(em, 2, 0x13);
            Em32PartsHitCk(em, 2, 0x14);
            Em32PartsHitCk(em, 2, 0x15);
            Em32PartsHitCk(em, 2, 0x16);
            Em32PartsHitCk(em, 2, 0x17);
            Em32PartsHitCk(em, 2, 0x18);
            Em32PartsHitCk(em, 2, 0x19);
        }
        if (wk->work1) {
            wk->work1--;
            break;
        }
        if (wk->work0 && wk->hit == 0) {
            wk->work0--;
            PSMTXInverse(em->mat, mat);
            PSMTXMultVec(mat, &pPL->pos, &pos);
            if (pos.x > -1000.0f && pos.x < 1000.0f && pos.z > -500.0f && pos.z < 7000.0f) {
                ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em32ActAvoid4, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        break;
    }
}

static void Em32ActAvoid(cEm* e)
{
    SetPlDamage(e, Em32PlAvoid_00);
    GameAddPoint(LVADD_9);
}

static void Em32ActAvoid2(cEm* e)
{
    SetPlDamage(e, Em32PlAvoid_00);
    pPL->r_no[3] = 1;
    GameAddPoint(LVADD_9);
}

static void Em32PlAvoid_00(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0: {
        float ang = ABSF(Muku(&pl->pos, &pl->catch_em->pos, pl->ang.y, PI));
        if (pl->r_no[3]) {
            if (ang < RAD(90.0f)) {
                MotionSetCore(pl, &pl->motion, EmMotion(pl, 143), NULL, 3, 1, 0);
            } else {
                MotionSetCore(pl, &pl->motion, EmMotion(pl, 142), NULL, 3, 1, 0);
            }
        } else {
            if (ang < RAD(90.0f)) {
                MotionSetCore(pl, &pl->motion, EmMotion(pl, 144), NULL, 3, 1, 0);
            } else {
                MotionSetCore(pl, &pl->motion, EmMotion(pl, 145), NULL, 3, 1, 0);
            }
        }
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->r_no[2]++;
    }
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em32ActAvoid3(cEm* e)
{
    EM32_WORK* wk = &((cEm32*)e)->wk;

    if (wk->avoid == 0) {
        wk->avoid = 1;
        SetPlDamage(e, Em32PlAvoid_01);
        GameAddPoint(LVADD_9);
    }
}

static void Em32PlAvoid_01(cPlayer* pl)
{
    float ang;
    float dif;

    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        ang = pl->catch_em->ang.y + RAD(90.0f);
        ang = LIMIT_ANGLE(ang);
        dif = Muku2(pl->ang.y, ang, PI);
        dif = ABSF(dif);
        if (dif < RAD(45.0f)) {
            pl->ang.y = ang;
        }
        if (dif > RAD(135.0f)) {
            pl->ang.y = ang + PI;
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 148), NULL, 3, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
        SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
        SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        GameAddPoint(LVADD_11);
        pl->work0 = 45;
        pl->work1 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->work0) {
            pl->work0--;
        } else if (Key.on & 0x1F) {
            pl->work1 = 1;
        }
        if (pl->motion.seq_frame > 11.0f - 0.3f && pl->motion.seq_frame < 11.0f + 0.3f) {
            SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.seq_frame > 22.0f - 0.3f && pl->motion.seq_frame < 22.0f + 0.3f) {
            SndCall(5, 0x14, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.seq_frame > 37.0f - 0.3f && pl->motion.seq_frame < 37.0f + 0.3f)
            || (pl->motion.seq_frame > 50.0f - 0.3f && pl->motion.seq_frame < 50.0f + 0.3f)) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.seq_frame > 38.0f - 0.3f && pl->motion.seq_frame < 38.0f + 0.3f)
            || (pl->motion.seq_frame > 51.0f - 0.3f && pl->motion.seq_frame < 51.0f + 0.3f)) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL) || pl->work1) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em32ActAvoid4(cEm* e)
{
    SetPlDamage(e, Em32PlAvoid_02);
    GameAddPoint(LVADD_9);
}

static void Em32PlAvoid_02(cPlayer* pl)
{
    bool right;
    Vec from;
    Vec to;

    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        Muku(&pl->catch_em->pos, &pl->pos, pl->ang.y, PI);
        right = Rnd() & 1;
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = 2000.0f;
        to.y = 500.0f;
        to.z = 1000.0f;
        PSMTXMultVec(pl->mat, &from, &from);
        PSMTXMultVec(pl->mat, &to, &to);
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            right = true;
        }
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = -2000.0f;
        to.y = 500.0f;
        to.z = 1000.0f;
        PSMTXMultVec(pl->mat, &from, &from);
        PSMTXMultVec(pl->mat, &to, &to);
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            right = false;
        }
        if (right) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 146), EmMotion(pl, 147), 3, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 146), EmMotion(pl, 147), 3, 0x41, 0);
        }
        GameAddPoint(LVADD_11);
        SndCall(1, 0x48, &pl->pos, 0, 0, pl);
        SndCall(1, 0x11, &pl->getPartsPtr(4)->world, 0, 0, pl);
        pl->work0 = 50;
        pl->work1 = 15;
        pl->r_no[2]++;
    case 1:
        Em32AvoidCamera((cEm32*)pl->catch_em);
        if (pl->motion.seq_frame > 12.0f - 0.3f && pl->motion.seq_frame < 12.0f + 0.3f) {
            EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        if (pl->work1) {
            pl->ang.y += Muku(&pl->pos, &pl->catch_em->pos, pl->ang.y, RAD(22.5f));
            pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        }
        if (MotionMove(pl, NULL)) {
            pl->work0 = 0;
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

static void Em32AvoidCamera(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;
    Vec hit;
    Vec dir;
    float len;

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
        len = SQRTF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) - 250.0f;
        VECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, len);
        PSVECAdd(&wk->camera.target, &dir, &wk->camera.pos);
    }
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

static void Em32_R1_13(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec v;

    wk->flag |= 0x940;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 27), EmMotion(em, 28), 10, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 87), EmMotion(em, 88), 10, 1, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 87), EmMotion(em, 88), 10, 1, 0);
            break;
        }
        PSVECSubtract(&wk->goto_pos, &em->pos, &wk->rest_way);
        wk->rest_way.y = 0.0f;
        VECNormalize(&wk->rest_way, &v);
        PSVECScale(&v, &v, 1000.0f);
        PSVECAdd(&wk->rest_way, &v, &wk->rest_way);
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            if (wk->flag & 0x1000) {
                em->ang.y += Muku2(em->ang.y, wk->dest_ang, RAD(22.5f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
            PSVECScale(&wk->rest_way, &v, 0.1f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->rest_way, &v, &wk->rest_way);
        }
        if (MotionMove(em, NULL)) {
            wk->flag |= 0x400;
            if (Em32DiveOutCk(em)) {
                break;
            }
            if (em->r_no[3]) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x14;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Em32DivePosCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x14;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 0x15;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em32_R1_14(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x940;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 30, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
            break;
        }
        wk->timer = 90;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x400;
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        }
        if (em->r_no[3] == 0 || wk->timer == 0) {
            if (Em32DiveOutCk(em)) {
                break;
            }
        }
        if (Em32DivePosCk(em)) {
            break;
        }
        if (wk->timer) {
            break;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0x15;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    Em32StepSe(em);
}

static void Em32_R1_15(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec v;

    wk->flag |= 0x940;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 29), EmMotion(em, 30), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x18, 0, 0, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 89), EmMotion(em, 90), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x19, 0, 0, em, NULL);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 89), EmMotion(em, 90), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x19, 0, 0, em, NULL);
            break;
        }
        Em32HoleCk(em);
        PSVECSubtract(&wk->goto_pos, &em->pos, &wk->rest_way);
        wk->rest_way.y = 0.0f;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 1) {
            if (wk->flag & 0x1000) {
                em->ang.y += Muku2(em->ang.y, wk->dest_ang, RAD(22.5f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
            PSVECScale(&wk->rest_way, &v, 0.3f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->rest_way, &v, &wk->rest_way);
        }
        if (MotionMove(em, NULL)) {
            wk->flag &= ~0x400;
            if (wk->flag & 0x1000) {
                wk->flag &= ~0x1000;
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                wk->point_wait = (u8)(Rnd() % 150) + 150;
                if (wk->target_ang > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->form == 2) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
        }
        break;
    }
}

static void Em32_R1_16(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0xC50;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 77), NULL, 10, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
            break;
        }
        wk->avoid = 0;
        wk->hit = 0;
        wk->timer = 15;
        if (pG->rank < 4) {
            wk->work0 = 18;
        }
        if (pG->rank < 2) {
            wk->work0 = 20;
        }
        if (pG->rank >= 7) {
            wk->work0 = 12;
        }
        if (pG->rank >= 10) {
            wk->work0 = 10;
        }
        wk->work2 = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (wk->avoid == 0) {
            switch (wk->work2) {
            case 0:
            default:
                ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em32ActAvoid3, em, 3, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
                break;
            case 1:
                ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em32ActAvoid3, em, 3, ActionButton::BTN_A_B, ACTION_FUNC_TYPE_CALL, NULL);
                break;
            }
        }
        if (wk->avoid != 0) {
            wk->timer = 0;
        }
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 85), EmMotion(em, 86), 10, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x21, 0, 0, em, NULL);
        wk->hit = 0;
        wk->timer = 1;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x14;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if ((em->motion.seq_flag & 4) && wk->hit == 0 && em->r_no[3] == 0) {
            wk->break_no2 = wk->point->param1;
            if (Em32DiveOutCk(em)) {
                em->r_no[3] = 1;
                break;
            }
        }
        if (wk->timer && wk->hit == 0 && wk->avoid == 0) {
            switch (wk->work2) {
            case 0:
            default:
                ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em32ActAvoid3, em, 3, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
                break;
            case 1:
                ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em32ActAvoid3, em, 3, ActionButton::BTN_A_B, ACTION_FUNC_TYPE_CALL, NULL);
                break;
            }
        }
        if (em->motion.seq_flag & 1) {
            Em32PartsHitCk(em, 5, 0x54);
            Em32PartsHitCk(em, 5, 0x55);
            Em32PartsHitCk(em, 5, 0x56);
            Em32PartsHitCk(em, 5, 0x57);
            Em32PartsHitCk(em, 5, 0x58);
            Em32PartsHitCk(em, 5, 0x59);
            Em32PartsHitCk(em, 5, 0x5A);
            Em32PartsHitCk(em, 5, 0x5B);
            Em32PartsHitCk(em, 5, 0x5C);
            Em32PartsHitCk(em, 5, 0x5D);
            if (wk->hit != 0) {
                wk->avoid = 1;
            }
            wk->timer = 0;
        }
        break;
    }
}

static void Em32_R1_17(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec v;

    wk->flag |= 0x940;
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 16), 10, 1, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 115), EmMotion(em, 116), 10, 1, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 115), EmMotion(em, 116), 10, 1, 0);
            break;
        }
        PSVECSubtract(&wk->point->pos, &em->pos, &wk->rest_way);
        wk->rest_way.y = 0.0f;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 4) {
            PSVECScale(&wk->rest_way, &v, 0.1f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->rest_way, &v, &wk->rest_way);
        }
        if (em->motion.seq_flag & 1) {
            if (wk->point->param0 == 0) {
                wk->point->param0 = 1;
                wk->break_no = wk->point->param1;
                EstSet(NULL, 0xFFFFFFFF, &wk->point->pos, NULL, 1, 1, 0, 0, NULL, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            wk->flag |= 0x80;
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em32_R1_18(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec v;

    wk->flag |= 0x940;
    Em32YarareSet(em, 1);
    switch (em->r_no[2]) {
    case 0:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x16, 0, 0, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 169), EmMotion(em, 170), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x17, 0, 0, em, NULL);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 169), EmMotion(em, 170), 10, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x17, 0, 0, em, NULL);
            break;
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 0, wk->eff_kind, em, NULL);
        if (wk->point) {
            PSVECSubtract(&wk->point->pos, &em->pos, &wk->rest_way);
        } else {
            wk->rest_way.x = 0.0f;
            wk->rest_way.y = 0.0f;
            wk->rest_way.z = 0.0f;
        }
        em->be_flag |= BE_TRANS;
        wk->rest_way.y = 0.0f;
        em->r_no[2]++;
    case 1:
        em->alpha += 0.1f;
        if (em->alpha > 1.0f) {
            em->alpha = 1.0f;
        }
        if (em->motion.seq_flag & 4) {
            PSVECScale(&wk->rest_way, &v, 0.15f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->rest_way, &v, &wk->rest_way);
        }
        if (em->motion.seq_flag & 1) {
            if (wk->point && wk->point->param0 == 0) {
                wk->point->param0 = 1;
                wk->break_no = wk->point->param1;
                EstSet(NULL, 0xFFFFFFFF, &wk->point->pos, NULL, 1, 0, 0, 0, NULL, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            wk->flag &= ~0x80;
            wk->point_wait = (u8)(Rnd() % 150) + 150;
            if (em->r_no[3]) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                if (wk->target_ang > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->form == 2) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
        }
        break;
    }
}

static void Em32_R1_19(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec v;

    wk->flag |= 0x840;
    em->dmg_info.time = 2;
    Em32YarareSet(em, 0);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 15), NULL, 10, 1, 0);
        wk->timer = 15;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->alpha -= 0.1f;
            if (em->alpha < 0.0f) {
                em->alpha = 0.0f;
                em->be_flag &= ~BE_TRANS;
                if (em->hp <= 1) {
                    em->hp = 0;
                }
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 30, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 30, 5, 0);
            break;
        }
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        wk->timer = (u8)(Rnd() % 30) + 60;
        if (pG->rank < 4) {
            wk->timer = (u8)(Rnd() % 60) + 90;
        }
        if (pG->rank < 2) {
            wk->timer = (u8)(Rnd() % 60) + 120;
        }
        if (pG->rank >= 7) {
            wk->timer = (u8)(Rnd() % 60) + 45;
        }
        if (pG->rank >= 10) {
            wk->work0 = (u8)(Rnd() % 60) + 30;
        }
        em->r_no[2]++;
    case 3:
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 2000.0f;
        PSMTXMultVec(pPL->mat, &v, &em->pos);
        em->pos.y = pPL->pos.y + 6000.0f;
        em->ang.y = pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (em->hp <= 0) {
            break;
        }
        if (wk->timer >= 45) {
            if (pPL->r_no[0] == 0 && (pPL->r_no[1] == 1 || pPL->r_no[1] == 2 || pPL->r_no[1] == 3)) {
                if (wk->timer) {
                    wk->timer--;
                }
            }
        } else {
            if (wk->timer) {
                wk->timer--;
            }
        }
        if (wk->timer == 0) {
            if (!Em32JumpPosCk(em)) {
                Em32PointCk_01(em);
            }
        }
        break;
    }
    Em32StepSe(em);
}

static void Em32_R1_ck_1A(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec from;
    Vec to;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    from = em->pos;
    to = pPL->pos;
    from.y = pPL->pos.y + 500.0f;
    to.y = pPL->pos.y + 500.0f;
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return;
    }
    if (em->motion.seq_flag & 1) {
        Em32PartsHitCk(em, 3, 0x12);
        Em32PartsHitCk(em, 3, 0x13);
        Em32PartsHitCk(em, 3, 0x14);
        Em32PartsHitCk(em, 3, 0x15);
        Em32PartsHitCk(em, 3, 0x16);
        Em32PartsHitCk(em, 3, 0x17);
        Em32PartsHitCk(em, 3, 0x18);
        Em32PartsHitCk(em, 3, 0x19);
    }
    if (wk->hit) {
        Em32SetState(em, 1, 0x1B);
    }
}

static void Em32_R1_1A(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec v;

    wk->flag |= 0x840;
    Em32YarareSet(em, 0);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 3, 1, 0);
        PSVECSubtract(&wk->point->pos, &em->pos, &wk->rest_way);
        wk->rest_way.y = 0.0f;
        wk->hit = 0;
        wk->timer = 0;
        wk->work0 = 25;
        if (pG->rank < 4) {
            wk->work0 = 37;
        }
        if (pG->rank < 2) {
            wk->work0 = 30;
        }
        if (pG->rank >= 7) {
            wk->work0 = 23;
        }
        if (pG->rank >= 10) {
            wk->work0 = 20;
        }
        em->alpha = 0.0f;
        em->be_flag |= BE_TRANS;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x12, 0, 0, em, NULL);
        wk->work2 = Rnd() & 1;
        if (pG->rank < 4) {
            wk->work2 = 0;
        }
        em->r_no[2]++;
    case 1:
        em->alpha += 0.1f;
        if (em->alpha > 1.0f) {
            em->alpha = 1.0f;
        }
        if (em->motion.seq_flag & 4) {
            PSVECScale(&wk->rest_way, &v, 0.1f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->rest_way, &v, &wk->rest_way);
        }
        if (em->motion.seq_flag & 2) {
            if (wk->point->param0 == 0) {
                wk->point->param0 = 1;
                wk->break_no = wk->point->param1;
                EstSet(NULL, 0xFFFFFFFF, &wk->point->pos, NULL, 1, 0, 0, 0, NULL, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (wk->hit || (Rnd() & 1)) {
                if (Em32PointCk_01(em)) {
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->timer) {
            wk->timer--;
        } else if (wk->work0 && wk->hit == 0 && em->pl_dist < 16000000.0f) {
            wk->work0--;
            switch (wk->work2) {
            case 0:
            default:
                ActBtn.set(ACTION_TYPE_CROUCH, SCE_PRIORITY_11, (void*)Em32ActAvoid2, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
                break;
            case 1:
                ActBtn.set(ACTION_TYPE_CROUCH, SCE_PRIORITY_11, (void*)Em32ActAvoid2, em, 1, ActionButton::BTN_A_B, ACTION_FUNC_TYPE_CALL, NULL);
                break;
            }
        }
        break;
    }
}

static void Em32_R1_1B(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x840;
    em->dmg_info.set(0, 2);
    Em32YarareSet(em, 0);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 39), EmMotion(em, 40), 0, 1, 0);
        PlSetDamageSe(0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, -83.83f, 0.0f, -2411.41f, Em32PlCatch_01);
        GameAddPoint(LVADD_2);
        PlGachaInit();
        em->atari_info.off();
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xD, 0, 0, em, NULL);
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x14, 0, wk->eff_kind2, em, NULL);
        SndStop(wk->voice_id, 0);
        wk->voice_wait = 2;
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
        wk->work3 = SndCall(8, 0x15, &em->pos, em->id, 0, em);
        wk->work2 = 0;
        wk->timer = 125;
        wk->work0 = 0;
        em->r_no[2]++;
    case 1:
        EmCatchMotionMove(em, 1.0f, 1.0f);
        if (wk->timer) {
            wk->timer--;
            LifeDownSet2(pPL, 20, 0, 1);
            PlGachaMove();
            if (pG->pl_life > 1 && PlGachaGet() >= 31) {
                em->r_no[2]++;
                break;
            }
            if (wk->work0) {
                wk->work0--;
            } else {
                wk->work0 = 4;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 7, 0, 0, em, NULL);
            }
        }
        if (em->motion.seq_flag & 1) {
            pG->pl_life = 0;
            VibSetData(DataAdr(pG->core_data, 7), 11, 1);
        }
        if (em->motion.seq_frame > 14.0f - 0.3f && em->motion.seq_frame < 14.0f + 0.3f) {
            wk->work2 = SndCall(8, 0xE, &em->pos, em->id, 0, em);
        }
        if (em->motion.seq_frame > 18.0f - 0.3f && em->motion.seq_frame < 18.0f + 0.3f) {
            SndCall(8, 0x12, &pPL->pos, em->id, 0, pPL);
        }
        if (em->motion.seq_frame > 189.0f - 0.3f && em->motion.seq_frame < 189.0f + 0.3f) {
            em->be_flag &= ~BE_TRANS;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), EmMotion(em, 42), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, 58.78f, 0.0f, -468.21f, Em32PlCatch_01);
        pPL->r_no[2] = 2;
        EffectEspDelete(0, wk->eff_kind2, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind2, em);
        EffectEfmDelete(0, wk->eff_kind2, em);
        wk->timer = 15;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            EmCatchMotionMove(em, 1.0f, 1.0f);
        } else if (MotionMove(em, NULL)) {
            em->atari_info.on();
            if (wk->hit || (Rnd() & 1)) {
                if (Em32PointCk_01(em)) {
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (em->motion.seq_flag & 1) {
            SndStop(wk->work2, 0);
            SndStop(wk->work3, 0);
        }
        break;
    }
    em->catch_pos = em->pos;
}

static void Em32PlCatch_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 135), NULL, 0, 0x201, 0);
        pl->atari_info.off();
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pl->motion.seq_frame > 260.0f - 0.3f && pl->motion.seq_frame < 260.0f + 0.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 136), NULL, 0, 0x201, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x28, 0, 0, pl, NULL);
        pl->work0 = 15;
        pl->r_no[2]++;
    case 3:
        if (pl->work0) {
            pl->work0--;
            EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else {
            pl->atari_info.on();
            if (MotionMove(pl, NULL)) {
                pl->atari_info.on();
                EndPlDamage();
                pl->dmg_info.set(0, 30);
            }
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em32_R1_1C(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* p;
    Vec v;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 113), EmMotion(em, 114), 10, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1E, 0, 0, em, NULL);
        wk->timer = 15;
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->hit) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xA;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->pl_ang < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                if (wk->target_ang > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->form == 2) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
        }
        break;
    }
    if (em->motion.seq_flag & 1) {
        Em32PartsHitCk(em, 6, 0x54);
        Em32PartsHitCk(em, 6, 0x55);
        Em32PartsHitCk(em, 6, 0x56);
        Em32PartsHitCk(em, 6, 0x57);
        Em32PartsHitCk(em, 6, 0x58);
        Em32PartsHitCk(em, 6, 0x59);
        Em32PartsHitCk(em, 6, 0x5A);
        Em32PartsHitCk(em, 6, 0x5B);
        Em32PartsHitCk(em, 6, 0x5C);
        Em32PartsHitCk(em, 6, 0x5D);
        p = em->getPartsPtr(0x5A);
        v.x = 0.0f;
        v.y = 500.0f;
        v.z = 0.0f;
        PSMTXMultVec(p->mat, &v, &v);
        Em32AtkHitCk(em, 6, &v, &p->old_world);
        p = em->getPartsPtr(0x5D);
        v.x = 0.0f;
        v.y = 500.0f;
        v.z = 0.0f;
        PSMTXMultVec(p->mat, &v, &v);
        Em32AtkHitCk(em, 6, &v, &p->old_world);
    }
}

static void Em32_R1_ck_1D(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec from;
    Vec to;
    float ang;

    if (em->hp <= 0) {
        return;
    }
    if (em->r_no[2] == 0) {
        return;
    }
    if (!(wk->flag & 1)) {
        return;
    }
    if (!(wk->flag & 0x80000)) {
        return;
    }
    if (em->motion.seq_flag & 1) {
        ang = GetXZAngle(&pPL->pos, &em->pos);
        Muku2(pPL->ang.y, ang, PI);
        from = em->pos;
        to = pPL->pos;
        from.y = pPL->pos.y + 500.0f;
        to.y = pPL->pos.y + 500.0f;
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            return;
        }
        Em32PartsHitCk(em, 1, 0x12);
        Em32PartsHitCk(em, 1, 0x13);
        Em32PartsHitCk(em, 1, 0x14);
        Em32PartsHitCk(em, 1, 0x15);
        Em32PartsHitCk(em, 1, 0x16);
        Em32PartsHitCk(em, 1, 0x17);
        Em32PartsHitCk(em, 1, 0x18);
        Em32PartsHitCk(em, 1, 0x19);
        if (wk->hit) {
            Em32SetState(em, 1, 0x1E);
        }
    }
}

static void Em32_R1_1D(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 163), EmMotion(em, 164), 15, 1, 0);
        wk->work0 = 30;
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (wk->form == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->hit || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (em->pl_dist < 25000000.0f && pG->rank < 10) {
                wk->act_wait = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
}

static void Em32_R1_1E(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    em->dmg_info.set(0, 2);
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 165), EmMotion(em, 166), 0, 1, 0);
        PlSetDamageSe(0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, 248.54f, 0.0f, -3618.97f, Em32PlCatch_02);
        GameAddPoint(LVADD_2);
        PlGachaInit();
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xE, 0, wk->eff_kind2, em, NULL);
        SndStop(wk->voice_id, 0);
        wk->voice_wait = 2;
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
        wk->work3 = SndCall(8, 0x1C, &em->pos, em->id, 0, em);
        wk->work2 = 0;
        wk->timer = 0;
        wk->work0 = 0;
        em->r_no[2]++;
    case 1:
        EmCatchMotionMove(em, 1.0f, 1.0f);
        if (em->motion.seq_flag & 1) {
            pG->pl_life = 0;
        }
        if (pG->pl_life > 1) {
            LifeDownSet2(pPL, 20, 0, 1);
            PlGachaMove();
            if (PlGachaGet() >= 31) {
                em->r_no[2]++;
                break;
            }
        }
        if (em->motion.seq_flag & 2) {
            wk->work2 = SndCall(8, 0xE, &em->pos, em->id, 0, em);
        }
        if (Em32PlHideCk(em)) {
            SndStop(wk->work2, 0);
            SndStop(wk->work3, 0);
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 167), EmMotion(em, 168), 0, 1, 0);
        if (wk->pl_die_obj) {
            wk->pl_die_obj->be_flag &= ~BE_TRANS;
        }
        if (wk->pl_die_obj2) {
            wk->pl_die_obj2->be_flag &= ~BE_TRANS;
        }
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, -127.95f, 0.0f, -2747.37f, Em32PlCatch_02);
        pPL->r_no[2] = 2;
        EffectEspDelete(0, wk->eff_kind2, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind2, em);
        EffectEfmDelete(0, wk->eff_kind2, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x13, 0, 0, em, NULL);
        SndCall(8, 0xF, &em->pos, em->id, 0, em);
        wk->timer = 15;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
            EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            em->atari_info.on();
            if (MotionMove(em, NULL)) {
                if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                    break;
                }
                if (wk->form == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                    break;
                }
                if (Rnd() % 10 >= 5 && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                    break;
                }
                if (wk->target_ang > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    wk->act_wait = 60;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        }
        if (em->motion.seq_flag & 1) {
            SndStop(wk->work2, 0);
            SndStop(wk->work3, 0);
        }
        break;
    }
    em->catch_pos = em->pos;
}

static void Em32PlCatch_02(cPlayer* pl)
{
    EM32_WORK* wk = &((cEm32*)pl->catch_em)->wk;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 159), NULL, 0, 1, 0);
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pSys->version) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2C, 0, wk->eff_kind2, pl->catch_em, NULL);
        } else {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2D, 0, wk->eff_kind2, pl->catch_em, NULL);
        }
        pl->r_no[2]++;
        break;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pl->motion.seq_frame > 110.0f - 0.3f && pl->motion.seq_frame < 110.0f + 0.3f) {
            if (pSys->version) {
                Em32PlDieEffSet((cEm32*)pl->catch_em);
                pl->be_flag &= ~BE_TRANS;
            }
        }
        if (*(u16*)pPL->catch_em->r_no != 0x1E01) {
            EffectEspDelete(0, wk->eff_kind2, pl->catch_em, NULL);
            EffectEspgenDelete(0, wk->eff_kind2, pl->catch_em);
            EffectEfmDelete(0, wk->eff_kind2, pl->catch_em);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 2:
        pl->be_flag |= BE_TRANS;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 160), NULL, 0, 1, 0);
        pl->wep->setTrans(false, 0);
        wk->pl_wep = (cObjWep*)ObjMgr.create(cObjMgr::ID_WEP);
        if (wk->pl_wep) {
            wk->pl_wep->modelInit(DataAdr(pl->motion_data, 172), DataAdr(pl->motion_data, 171));
            wk->pl_wep->atari_info.flag &= ~0x300;
            wk->pl_wep->parts->parent = pPL->getPartsPtr(10);
            wk->pl_wep->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
            wk->pl_wep->parent_model = pPL;
            wk->pl_wep->getPartsPtr(1)->ang.y = PI;
        }
        pl->work0 = 15;
        pl->r_no[2]++;
    case 3:
        if (pl->work0) {
            pl->work0--;
            EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else if (MotionMove(pl, NULL)) {
            if (wk->pl_wep) {
                ObjMgr.destroy(wk->pl_wep);
                wk->pl_wep = NULL;
            }
            pl->wep->setTrans(true, 0);
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->catch_pos = pl->pos;
    pl->motion_data = pl->org_motion_data;
}

static void Em32_R1_1F(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Mtx mat;
    Vec v;

    wk->flag |= 0x10810;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 125), EmMotion(em, 126), 10, 1, 0);
        wk->timer = 30;
        wk->work0 = (u8)(Rnd() % 90) + 90;
        wk->work1 = 20;
        if (pG->rank < 4) {
            wk->work1 = 25;
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1A, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        } else if (wk->timer) {
            wk->timer--;
        } else {
            em->atari_info.off();
        }
        break;
    case 2:
        em->atari_info.off();
        wk->hit = 0;
        wk->avoid = 0;
        wk->work2 = Rnd() & 1;
        em->ang.y = pPL->ang.y;
        GetPlPos(&em->pos, 18.0f, NULL);
        PSMTXRotRad(mat, 'y', em->ang.y);
        TransMatrix(mat, em->pos);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -2500.0f;
        PSMTXMultVec(mat, &v, &em->pos);
        em->r_no[2]++;
    case 3:
        wk->flag |= 0x8000;
        if (wk->avoid == 0) {
            em->ang.y = pPL->ang.y;
            GetPlPos(&em->pos, 18.0f, NULL);
            PSMTXRotRad(mat, 'y', em->ang.y);
            TransMatrix(mat, em->pos);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -2500.0f;
            PSMTXMultVec(mat, &v, &em->pos);
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 127), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (wk->work0) {
            wk->work0--;
        } else {
            em->r_no[2]++;
        }
        if (wk->work0 < wk->work1 && wk->hit == 0 && wk->avoid == 0) {
            switch (wk->work2) {
            case 0:
            default:
                ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em32ActAvoid3, em, 3, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
                break;
            case 1:
                ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)Em32ActAvoid3, em, 3, ActionButton::BTN_A_B, ACTION_FUNC_TYPE_CALL, NULL);
                break;
            }
        }
        break;
    case 4:
        if (wk->avoid == 0) {
            em->ang.y = pPL->ang.y;
            GetPlPos(&em->pos, 18.0f, NULL);
            PSMTXRotRad(mat, 'y', em->ang.y);
            TransMatrix(mat, em->pos);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -2500.0f;
            PSMTXMultVec(mat, &v, &em->pos);
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 127), EmMotion(em, 128), 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1B, 0, 0, em, NULL);
        wk->timer = 5;
        wk->hit = 0;
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x8000;
        if (MotionMove(em, NULL)) {
            if (Rnd() % 10 >= 5) {
                wk->work0 = (u8)(Rnd() % 60) + 20;
                em->r_no[2] = 2;
            } else {
                em->r_no[2]++;
            }
        } else if (em->motion.seq_flag & 1) {
            Em32PartsHitCk(em, 4, 0x54);
            Em32PartsHitCk(em, 4, 0x55);
            Em32PartsHitCk(em, 4, 0x56);
            Em32PartsHitCk(em, 4, 0x57);
            Em32PartsHitCk(em, 4, 0x58);
            Em32PartsHitCk(em, 4, 0x59);
            Em32PartsHitCk(em, 4, 0x5A);
            Em32PartsHitCk(em, 4, 0x5B);
            Em32PartsHitCk(em, 4, 0x5C);
            Em32PartsHitCk(em, 4, 0x5D);
        }
        break;
    case 6:
        Em32PointFit(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 129), EmMotion(em, 130), 0, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1C, 0, 0, em, NULL);
        wk->timer = 30;
        wk->hit = 0;
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xD;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->timer) {
            wk->timer--;
        } else {
            em->atari_info.on();
        }
        break;
    }
}

static void Em32_R1_20(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* p;
    Vec v;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 133), EmMotion(em, 134), 10, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x24, 0, wk->eff_kind2, em, NULL);
        wk->timer = 15;
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->form == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    if (em->motion.seq_flag & 1) {
        Em32PartsHitCk(em, 4, 0x54);
        Em32PartsHitCk(em, 4, 0x55);
        Em32PartsHitCk(em, 4, 0x56);
        Em32PartsHitCk(em, 4, 0x57);
        Em32PartsHitCk(em, 4, 0x58);
        Em32PartsHitCk(em, 4, 0x59);
        Em32PartsHitCk(em, 4, 0x5A);
        Em32PartsHitCk(em, 4, 0x5B);
        Em32PartsHitCk(em, 4, 0x5C);
        Em32PartsHitCk(em, 4, 0x5D);
        p = em->getPartsPtr(0x5A);
        v.x = 0.0f;
        v.y = 500.0f;
        v.z = 0.0f;
        PSMTXMultVec(p->mat, &v, &v);
        Em32AtkHitCk(em, 4, &v, &p->old_world);
        p = em->getPartsPtr(0x5D);
        v.x = 0.0f;
        v.y = 500.0f;
        v.z = 0.0f;
        PSMTXMultVec(p->mat, &v, &v);
        Em32AtkHitCk(em, 4, &v, &p->old_world);
        Em32BarredBreak(em);
    }
}

static void Em32_R0_Damage(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em32_Dm_tbl[em->r_no[1]](em);
}

static void Em32_R1_Dm_00(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        SndStop(wk->voice_id, 0);
        wk->voice_wait = 2;
        switch (wk->form) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 37), EmMotion(em, 38), 3, 1, 0);
            SndCall(8, 0x20, &em->pos, em->id, 0, em);
            if (em->dmg_info.kind != WEP_GRE_LIGHT) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1D, 0, 0, em, NULL);
            }
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 105), EmMotion(em, 106), 3, 1, 0);
            SndCall(8, 0x20, &em->pos, em->id, 0, em);
            if (em->dmg_info.kind != WEP_GRE_LIGHT) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1F, 0, 0, em, NULL);
            }
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 107), EmMotion(em, 108), 3, 1, 0);
            SndCall(8, 0x20, &em->pos, em->id, 0, em);
            if (em->dmg_info.kind != WEP_GRE_LIGHT) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x20, 0, 0, em, NULL);
            }
            break;
        }
        EffectEspDelete(0, wk->eff_kind3, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind3, em);
        EffectEfmDelete(0, wk->eff_kind3, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 8, 0, 0, em, NULL);
        wk->field_0xb94 = 450;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->pl_dist < 25000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->target_ang > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->form == 2) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            } else if (Rnd() % 10 >= 5 || em->pl_dist < 49000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 8;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 9;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        if (em->motion.seq_flag & 4) {
            if (em->hp <= 1 && em->pos.x <= 25338.0f && Em32PointCk_00(em)) {
                break;
            }
            if (wk->form == 2) {
                if (Rnd() % 10 >= 5) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1F;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->target_ang < RAD(30.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xB;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
        }
        break;
    }
}

static void Em32_R0_Die(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em32_Die_tbl[em->r_no[1]](em);
}

static void Em32_R1_Die_00(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec pos = { 54602.0f, 4315.0f, 10346.0f };

    wk->flag |= 0x4000;
    switch (em->r_no[2]) {
    case 0:
        em->atari_info.off();
        em->setPos(pos);
        em->ang.y = 0.0f;
        CamCtrl.clearAttachCamera();
        MotionSetCore(em, &em->motion, EmMotion(em, 119), EmMotion(em, 120), 3, 1, 0);
        EffectEspDelete(0, wk->eff_kind3, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind3, em);
        EffectEfmDelete(0, wk->eff_kind3, em);
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        EffectEspDelete(0, wk->eff_kind2, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind2, em);
        EffectEfmDelete(0, wk->eff_kind2, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x27, 1, wk->eff_kind2, em, NULL);
        em->clearStatus(EM_STATUS_5);
        wk->scale_y = 1.0f;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->setStatus(EM_STATUS_8);
            EmSetDropItem(em);
            wk->flag |= 0x2000;
            em->r_no[2]++;
        }
        break;
    case 2:
        wk->timer = 30;
        wk->work0 = 150;
        wk->flag |= 0x20;
        wk->scale_y = 1.0f;
        SndCall(8, 0x38, &em->pos, em->id, 0, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2B, 1, wk->eff_kind2, em, NULL);
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->scale_y -= 0.003f;
            if (wk->scale_y < 0.1f) {
                wk->scale_y = 0.1f;
            }
            em->pos.y -= 6.0f;
        }
        TransMatrix(em->mat, em->pos);
        if (wk->work0) {
            wk->work0--;
        } else {
            em->alpha -= 0.1f;
            if (em->alpha <= 0.0f) {
                em->alpha = 0.0f;
                em->be_flag &= ~BE_TRANS;
                em->be_flag |= 0x4000;
                em->r_no[2]++;
            }
        }
        break;
    }
}

static void Em32RouteCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec from;
    Vec to;

    if (em->hp <= 0) {
        return;
    }
    pos = em->getPartsPtr(0x1C)->world;
    pos.y = em->pos.y;
    RouteCkPosToPos(&pos, &pPL->pos, &wk->pl_route);
    from = pos;
    from.y += 1500.0f;
    to.x = pPL->pos.x;
    to.y = pPL->pos.y + 1500.0f;
    to.z = pPL->pos.z;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0x4000) == 0) {
        wk->flag |= 1;
    }
    from = pos;
    from.y += 1500.0f;
    to.x = pPL->pos.x;
    to.y = pPL->pos.y + 1500.0f;
    to.z = pPL->pos.z;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0) == 0) {
        wk->flag |= 0x80000;
    }
    wk->pl_ang_dir = Muku(&pos, &wk->pl_route, em->ang.y, PI);
    wk->pl_ang = ABSF(wk->pl_ang_dir);
    if (em->r_no[0] == 0) {
        wk->pl_ang_dir = 0.0f;
        wk->pl_ang = 0.0f;
        em->pl_dist = 1.0e16f;
    }
    wk->target_route = wk->pl_route;
    wk->target_ang_dir = wk->pl_ang_dir;
    wk->target_ang = wk->pl_ang;
    wk->target_dist = em->pl_dist;
    wk->target = pPL;
    wk->flag &= ~0x4;
}

static void Em32NeckMove(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* pl_neck;
    cParts* neck;
    Vec pos;

    if (wk->form == 2) {
        em->wk.flag &= ~0x10;
    }
    em->getPartsPtr(4);
    pl_neck = pPL->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 0.0f;
    PSMTXMultVec(pl_neck->mat, &pos, &pos);
    if (wk->flag & 0x10) {
        float ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f));
        wk->neck_ang = wk->neck_ang * 0.9f + ang * 0.1f;
    } else {
        wk->neck_ang *= 0.9f;
    }
    neck = em->getPartsPtr(3);
    neck->flag |= 0x40000000;
    neck->add_ang.x = 0.0f;
    neck->add_ang.y = wk->neck_ang;
    neck->add_ang.z = 0.0f;
}

static void Em32ClothInit(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    wk->cloth.num = 12;
    wk->cloth.parts_no = Em32_cloth_parts;
    wk->cloth.left = NULL;
    wk->cloth.right = NULL;
    wk->cloth.left2 = NULL;
    wk->cloth.right2 = NULL;
    wk->cloth.parent_no = Em32_cloth_parent;
    wk->cloth.child_no = Em32_cloth_child;
    wk->cloth.limit_ang = Em32_cloth_limit;
    wk->cloth.wind_phase = NULL;
    wk->cloth.wind_rate = NULL;
    wk->cloth.gravity_tbl = NULL;
    wk->cloth.resist_tbl = NULL;
    wk->cloth.at = NULL;
    wk->cloth.at_num = 0;
    wk->cloth.gravity = 40.0f;
    wk->cloth.resist = 0.6f;
    wk->cloth.repeat = 0;
    wk->cloth.wind_ang = 0.0f;
    wk->cloth.spring = 0.05f;
    wk->cloth.move_rate = 0.0f;
    wk->cloth.flag = 0;
    wk->cloth.parts = NULL;
    PenClothSet(em, &wk->cloth, 100.0f);
}

static void Em32ClothMove(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* src;
    cParts* dst;

    if (wk->form == 2 && !(wk->flag & 0x8000)) {
        PenClothMove2(em, &wk->cloth);
        src = em->getPartsPtr(0x16);
        dst = em->getPartsPtr(0x51);
        PSMTXCopy(src->mat, dst->mat);
        src = em->getPartsPtr(0x17);
        dst = em->getPartsPtr(0x52);
        PSMTXCopy(src->mat, dst->mat);
    }
}

static void Em32TurnMotionSet(cEm32* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM32_WORK* wk = &em->wk;
    float rate = fabsf(wk->turn);
    void* mot;
    void* seq;
    MOTION_INFO* info;

    MotionSetCore(em, &em->motion, mot0, mot3, wk->turn_hokan, flag, wk->turn_frame);
    if (wk->turn > 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->turn_hokan, flag, wk->turn_frame);
    em->blend_motion = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->turn_hokan) {
        wk->turn_hokan--;
    }
    wk->turn_frame++;
    if (wk->turn_frame >= em->motion.seq_max_frame) {
        wk->turn_frame = 0;
    }
}

static void Em32PartsHitCk(cEm32* em, u32 no, int parts)
{
    cParts* p = em->getPartsPtr(parts);

    Em32AtkHitCk(em, no, &p->world, &p->old_world);
}

static bool Em32AtkHitCk(cEm32* em, u32 no, Vec* pos, Vec* old)
{
    EM32_WORK* wk = &em->wk;
    int hit;
    Vec dm_pos;
    Vec ang;

    if (wk->hit == 0) {
        hit = EmAtkHitCk(&Em32_atk[no], pos, old, 0);
        if (hit) {
            if (hit & 1) {
                wk->hit = 1;
                if (no == 6) {
                    if (EmGetDmPos(pPL, &dm_pos, &ang)) {
                        ang.x = ang.z = 0.0f;
                        ang.y = pPL->ang.y;
                        EstSet(NULL, 0xFFFFFFFF, &dm_pos, &ang, 0x2A, 0x31, 0, 0, NULL, NULL);
                    }
                } else {
                    EmPlBloodSet2(em, pos, 1, 0x2A, 0x2A);
                }
                switch (no) {
                case 0:
                    SndCall(8, 7, &em->pos, em->id, 0, em);
                    pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                    PlSetDamage(8, 0, 0);
                    break;
                case 6:
                    if (em->r_no[1] == 0x1C) {
                        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2F, 0, 0, em, NULL);
                    } else if (em->r_no[1] == 0xB) {
                        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x30, 0, 0, em, NULL);
                    }
                case 4:
                    SndCall(8, 0x1B, &em->pos, em->id, 0, em);
                    if (pG->pl_life <= 0) {
                        if (pSys->version) {
                            Em32PlDieSet(em);
                        } else {
                            EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2E, 0, 0, pPL, NULL);
                            pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                            PlSetDamage(8, 0, 0);
                        }
                    }
                    break;
                case 2:
                    SndCall(8, 7, &em->pos, em->id, 0, em);
                    pPL->ang.y = GetXZAngle(&pPL->pos, &em->pos);
                    PlSetDamage(8, 0, 0);
                    break;
                }
            }
            if (hit & 2) {
                EmSubBloodSet(em, pos, 1, 0xFF, 0xFF);
                wk->hit = 1;
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
            VibSetData(DataAdr(pG->core_data, 7), 7, 1);
            return true;
        }
    }
    return false;
}

static bool Em32WallCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec pl_pos;
    float ang;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->form == 2) {
        return false;
    }
    pos = em->pos;
    pl_pos = pPL->pos;
    pos.y += 1000.0f;
    pl_pos.y += 1000.0f;
    if (SatMgr.hitCheck(pos, pl_pos, NULL, NULL, 0, 0) == 0) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 36000000.0f) {
            continue;
        }
        if (ABSF(Muku2(ang, GetXZAngle(&em->pos, &p->pos), PI)) > RAD(60.0f)) {
            continue;
        }
        wk->goto_pos = p->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static bool Em32NextAct(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec to;
    int found;
    float min;
    float ang;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->form == 2) {
        return false;
    }
    found = 0;
    min = 169000000.0f;
    ang = em->ang.y;
    if (wk->flag & 0x1000) {
        ang = GetXZAngle(&em->pos, &wk->dest_pos);
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        float dist = SQ_DIST_XZ(&em->pos, &p->pos);
        if (min < dist) {
            continue;
        }
        if (p->pos.x < -11550.0f && em->pos.x > -11550.0f) {
            continue;
        }
        if (p->pos.x > -11550.0f && em->pos.x < -11550.0f) {
            continue;
        }
        if (p->pos.x < 6921.0f && em->pos.x > 6921.0f) {
            continue;
        }
        if (p->pos.x > 6921.0f && em->pos.x < 6921.0f) {
            continue;
        }
        pos = em->pos;
        to = p->pos;
        to.y = pos.y = em->pos.y + 3000.0f;
        if (EatMgr.hitCheck(pos, to, NULL, NULL, 0, 0)) {
            continue;
        }
        if ((wk->flag & 0x1000) && ABSF(Muku2(ang, GetXZAngle(&em->pos, &p->pos), PI)) > RAD(60.0f)) {
            continue;
        }
        min = dist;
        wk->goto_pos = p->pos;
        found = 1;
    }
    if (!found) {
        return false;
    }
    if (wk->flag & 0x1000) {
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    } else {
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
    }
    return true;
}

static bool Em32JumpCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec to;
    float ang;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->form == 2) {
        return false;
    }
    if (Em32DivePosCk(em) && Em32NextAct(em)) {
        return true;
    }
    pos.x = 0.0f;
    pos.y = 500.0f;
    pos.z = 0.0f;
    to.x = 0.0f;
    to.y = 500.0f;
    to.z = 1600.0f;
    PSMTXMultVec(em->mat, &pos, &pos);
    PSMTXMultVec(em->mat, &to, &to);
    if (!(SatMgr.hitCheck2(pos, to, NULL, NULL, 0, 0) & 0x400000)) {
        return false;
    }
    ang = GetXZAngle(&em->pos, &pPL->pos);
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 0) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 36000000.0f) {
            continue;
        }
        if (p->pos.x < -11550.0f && em->pos.x > -11550.0f) {
            continue;
        }
        if (p->pos.x > -11550.0f && em->pos.x < -11550.0f) {
            continue;
        }
        if (p->pos.x < 6921.0f && em->pos.x > 6921.0f) {
            continue;
        }
        if (p->pos.x > 6921.0f && em->pos.x < 6921.0f) {
            continue;
        }
        if (ABSF(Muku2(ang, GetXZAngle(&em->pos, &p->pos), PI)) > RAD(60.0f)) {
            continue;
        }
        wk->goto_pos = p->pos;
        em->r_no[0] = 1;
        em->r_no[1] = 0x13;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static bool Em32DivePosCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Vec pos;
    Vec from;
    Vec to;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->form == 2) {
        return false;
    }
    GetPlPos(&pos, 20.0f, NULL);
    from = pPL->pos;
    to = pos;
    from.y += 500.0f;
    to.y += 500.0f;
    PosToPos(&from, &to, &to, 0.5f);
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0x400000)) {
        return false;
    }
    if (pPL->pos.x > 13125.0f && pPL->pos.x < 21684.0f && pPL->pos.z > 0.0f && pPL->pos.z < 2500.0f) {
        return true;
    }
    if (pPL->pos.x > 18336.0f && pPL->pos.x < 21566.0f && pPL->pos.z > 0.0f && pPL->pos.z < 2703.0f) {
        return true;
    }
    return false;
}

static bool Em32DiveOutCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->form == 2) {
        return false;
    }
    if (!Em32DivePosCk(em)) {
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
        if (p->param0 != 1) {
            continue;
        }
        PSMTXRotRad(mat, 'y', p->ang);
        TransMatrix(mat, p->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(mat, &pos, &pos);
        if (SQ_DIST_XZ(&wk->pl_next_pos, &pos) > 1000000.0f) {
            continue;
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = -2000.0f;
        PSMTXMultVec(mat, &pos, &em->pos);
        em->ang.y = p->ang;
        wk->point = p;
        em->r_no[0] = 1;
        em->r_no[1] = 0x16;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static bool Em32PointCk_00(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->form == 2) {
        return false;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 18) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 2250000.0f) {
            continue;
        }
        wk->point = p;
        em->r_no[0] = 1;
        em->r_no[1] = 0x17;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static bool Em32PointCk_01(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->form == 2) {
        return false;
    }
    if (em->hp < 2) {
        return false;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 18) {
            continue;
        }
        if (p->kind == 1) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 250000.0f) {
            continue;
        }
        wk->point = p;
        em->r_no[0] = 1;
        em->r_no[1] = 0x18;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static void Em32PointSet(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    float min;

    wk->point = NULL;
    if (pG->emi == NULL) {
        return;
    }
    min = 25000000.0f;
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 18) {
            continue;
        }
        float dist = SQ_DIST_XZ(&em->pos, &p->pos);
        if (dist > min) {
            continue;
        }
        min = dist;
        wk->point = p;
    }
}

static bool Em32JumpPosCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Mtx mat;
    Vec pos;
    Vec from;
    Vec to;
    float ang;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->form != 0) {
        return false;
    }
    if (em->hp <= 1) {
        return false;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 18) {
            continue;
        }
        if (p->kind == 1) {
            continue;
        }
        if (SQ_DIST_XZ(&wk->pl_next_pos, &p->pos) > 25000000.0f) {
            continue;
        }
        ang = GetXZAngle(&p->pos, &wk->pl_next_pos);
        PSMTXRotRad(mat, 'y', ang);
        TransMatrix(mat, p->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 2000.0f;
        PSMTXMultVec(mat, &pos, &pos);
        if (SQ_DIST_XZ(&wk->pl_next_pos, &pos) > 250000.0f) {
            continue;
        }
        if (p->pos.x < -11550.0f && pPL->pos.x > -11550.0f) {
            continue;
        }
        if (p->pos.x > -11550.0f && pPL->pos.x < -11550.0f) {
            continue;
        }
        if (p->pos.x < 6921.0f && pPL->pos.x > 6921.0f) {
            continue;
        }
        if (p->pos.x > 6921.0f && pPL->pos.x < 6921.0f) {
            continue;
        }
        from = p->pos;
        to = pPL->pos;
        from.y = pPL->pos.y + 500.0f;
        to.y = pPL->pos.y + 500.0f;
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            return false;
        }
        wk->point = p;
        em->pos = p->pos;
        em->ang.y = ang;
        em->r_no[0] = 1;
        em->r_no[1] = 0x1A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}

static void Em32PlDamageSe()
{
    bool off = pSys->version == 0;

    if (off) {
        PlSetDamageSe(13);
    } else {
        pPL->setHead(0);
        SndCall(1, 0x3E, &pPL->pos, 0, 0, pPL);
    }
}

static void Em32PlShoot()
{
    Vec pos;
    Vec spd;
    Vec ang;
    u32 tpl;
    cObj* obj;

    if (pSys->version == 0) {
        return;
    }
    pPL->getPartsPtr(3);
    spd.x = 0.0f;
    spd.y = 80.0f;
    spd.z = -50.0f;
    ang = pPL->ang;
    ang.z = RAD(70.0f);
    ang.y = LIMIT_ANGLE(ang.y);
    pos.x = 763.44f;
    pos.y = 6000.0f;
    pos.z = 810.41f;
    PSMTXMultVec(pPL->mat, &pos, &pos);
    spd.x = 0.0f;
    spd.y = 80.0f;
    spd.z = 0.0f;
    if (pG->pl_type == 2) {
        tpl = DataAdr(pG->pl_data, 13);
    } else if (pG->pl_type == 0 && pG->sub_costume == 2) {
        tpl = DataAdr(pG->pl_data, 137);
    } else {
        tpl = DataAdr(pG->pl_data, 7);
    }
    obj = SetObj01(DataAdr(pG->pl_data, 12), tpl, &pos, &ang, &spd, 15.0f, 150.0f, 1000, 0x11);
    if (obj) {
        obj->light_info.flag = 1;
        Obj01SetEst(obj, 0xFFFFFFFF, 0xFFFFFFFF, 4, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    }
}

void cEm32::setNext(u32 no)
{
    cEm32* em = this;
    EM32_WORK* wk = &em->wk;
    Vec pos_tbl[8] = {
        { -2216.05f, 0.0f, 1314.91f },
        { 9393.0f, 6000.0f, 4016.0f },
        { 0.0f, 0.0f, 0.0f },
        { -20388.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 50810.0f, 4315.0f, 9845.0f },
        { -2261.05f, 0.0f, 1041.91f },
        { 10189.0f, 0.0f, 4379.0f },
    };
    float ang_tbl[8] = { RAD(180.0f), RAD(45.0f), 0.0f, -0.88f, 0.0f, 0.88f, RAD(180.0f), RAD(45.0f) };

    if (no >= 8) {
        return;
    }
    if (no == 3) {
        if (wk->form != 2) {
            em->hp = 500;
        }
        return;
    }
    setPos(pos_tbl[no]);
    ang.y = ang_tbl[no];
    MotionSetCore(em, &em->motion, EmMotion(em, 17), NULL, 0, 1, 0);
    MotionMove(em, NULL);
    em->partsWorldCalc();
    old_pos = pos;
    wk->next_no = no;
    em->alpha = 1.0f;
    em->be_flag |= BE_TRANS;
    wk->point = NULL;
    switch (no) {
    case 0:
    default:
        wk->flag &= ~0x1000;
        em->hp = 500;
        r_no[0] = 1;
        r_no[1] = 2;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 1:
        wk->flag &= ~0x1000;
        em->hp = 1500;
        r_no[0] = 1;
        r_no[1] = 3;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 2:
        wk->form = 1;
        em->hp = em->max_hp;
        em->atari_info.off();
        r_no[0] = 1;
        r_no[1] = 4;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 4:
        wk->form = 1;
        em->hp = em->max_hp;
        em->atari_info.off();
        em->em_flag &= ~1;
        wk->flag |= 0x100000;
        r_no[0] = 1;
        r_no[1] = 5;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 5:
        wk->form = 1;
        em->hp = em->max_hp;
        em->atari_info.off();
        em->em_flag &= ~1;
        wk->flag |= 0x100000;
        wk->flag |= 0x20000;
        em->r_no[0] = 1;
        em->r_no[1] = 0xD;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    case 6:
        em->hp = em->max_hp;
        em->atari_info.off();
        em->em_flag &= ~1;
        em->r_no[0] = 1;
        em->r_no[1] = 0xD;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    case 7:
        wk->form = 1;
        wk->act_wait = 10;
        EffectEspDelete(0, wk->eff_kind2, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind2, em);
        EffectEfmDelete(0, wk->eff_kind2, em);
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    }
}

int cEm32::getBreakNo()
{
    return wk.break_no;
}

int cEm32::getBreakNo2()
{
    return wk.break_no2;
}

static void Em32PlPosCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* p = pPL->getPartsPtr(0);
    Vec move;

    PSVECSubtract(&p->world, &p->older_world, &move);
    PSVECScale(&move, &move, 18.0f);
    PSVECAdd(&pPL->pos, &move, &wk->pl_next_pos);
    wk->pl_next_ang_dir = Muku(&em->pos, &wk->pl_next_pos, em->ang.y, PI);
    wk->pl_next_ang = ABSF(wk->pl_next_ang_dir);
    wk->pl_ang_dir = ABSF(wk->pl_next_ang_dir);
    wk->pl_next_dist = SQ_DIST_XZ(&em->pos, &wk->pl_next_pos);
}

static void Em32HoleCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Vec from;
    Vec to;
    float dist;
    float min;
    bool found;
    int i;
    EMI_POINT* p;

    wk->goto_pos = pPL->pos;
    if (pG->emi == NULL) {
        return;
    }
    min = 1.0e16f;
    found = false;
    for (i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 1) {
            continue;
        }
        if (wk->flag & 0x1000) {
            dist = SQ_DIST_XZ(&wk->dest_pos, &p->pos);
            if (dist > min) {
                continue;
            }
        } else {
            dist = SQ_DIST_XZ(&pPL->pos, &p->pos);
            if (dist < 12250000.0f) {
                continue;
            }
            if (dist > min) {
                continue;
            }
            from = pPL->pos;
            to = p->pos;
            from.y += 500.0f;
            to.y += 500.0f;
            if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
                continue;
            }
        }
        min = dist;
        wk->goto_pos = p->pos;
        found = true;
    }
    if (found) {
        return;
    }
    min = 1.0e16f;
    for (i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 17) {
            continue;
        }
        if (p->kind != 1) {
            continue;
        }
        if (wk->flag & 0x1000) {
            dist = SQ_DIST_XZ(&wk->dest_pos, &p->pos);
        } else {
            dist = SQ_DIST_XZ(&pPL->pos, &p->pos);
        }
        if (dist > min) {
            continue;
        }
        min = dist;
        wk->goto_pos = p->pos;
    }
}

static int Em32GetDamage(cEm32* em)
{
    u32 level = 0;
    int damage;

    if (em->dmg_info.yarare->dist2 < 16000000.0f) {
        level = 1;
    }
    damage = 20;
    if (em->dmg_info.kind < WEP_NUM) {
        damage = GetWepDmVal(em, em->dmg_info.kind, level);
        switch (em->dmg_info.kind) {
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
            damage /= 2;
            break;
        }
    }
    return damage;
}

static bool Em32BackCk(cEm32* em)
{
    Vec pl_pos;
    Vec pos;
    Vec p0;
    Vec p1;
    float ang;
    float dist;

    if (pG->rank < 2) {
        return false;
    }
    ang = Muku(&em->pos, &pPL->pos, em->ang.y, PI);
    pos = em->pos;
    pos.y += 500.0f;
    pl_pos = pPL->pos;
    pl_pos.y += 500.0f;
    if (ang > 0.0f) {
        p0.x = 0.0f;
        p0.y = 500.0f;
        p0.z = 3217.65f;
        p1.x = 4000.0f;
        p1.y = 500.0f;
        p1.z = 3217.65f;
        PSMTXMultVec(em->mat, &p0, &p0);
        PSMTXMultVec(em->mat, &p1, &p1);
        dist = SQ_DIST_XZ(&pl_pos, &p1);
        if (dist > 1000000.0f) {
            return false;
        }
        if (SatMgr.hitCheck(pos, p0, NULL, NULL, 0, 0)) {
            return false;
        }
        if (SatMgr.hitCheck(p0, pl_pos, NULL, NULL, 0, 0)) {
            return false;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0xE;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    } else {
        p0.x = 0.0f;
        p0.y = 500.0f;
        p0.z = 3217.65f;
        p1.x = -4000.0f;
        p1.y = 500.0f;
        p1.z = 3217.65f;
        PSMTXMultVec(em->mat, &p0, &p0);
        PSMTXMultVec(em->mat, &p1, &p1);
        dist = SQ_DIST_XZ(&pl_pos, &p1);
        if (dist > 1000000.0f) {
            return false;
        }
        if (SatMgr.hitCheck(pos, p0, NULL, NULL, 0, 0)) {
            return false;
        }
        if (SatMgr.hitCheck(p0, pl_pos, NULL, NULL, 0, 0)) {
            return false;
        }
        em->r_no[0] = 1;
        em->r_no[1] = 0xE;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        return true;
    }
}

static void Em32BloodSet(cEm32* em)
{
    int near_hit = 0;

    if (em->dmg_info.yarare->dist2 < 36000000.0f) {
        near_hit = 1;
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
        break;
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        EmDmBloodSet2(em, 0x2A, 2, 0, 0, 0);
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near_hit) {
            EmDmBloodSet2(em, 0x2A, 3, 0, 0, 0);
            break;
        }
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MINE:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_ADA_RUGER:
    case WEP_WESKER_RUGER:
        EmDmBloodSet2(em, 0x2A, 1, 0, 0, 0);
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
    case WEP_ADA_HK_SNIPER:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
        EmDmBloodSet2(em, 0x2A, 3, 0, 0, 0);
        break;
    }
}

static void Em32ModelSet(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cModelInfo* info;
    cObj* obj;

    switch (pG->pl_costume) {
    case 0:
    default:
        wk->pl_die_obj = (cObj00*)SetObj00(DataAdr(em->motion_data, 149), DataAdr(pG->pl_data, 5), &pPL->pos, &pPL->ang);
        if (wk->pl_die_obj) {
            info = ModInfoMgr.create(DataAdr(em->motion_data, 150), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 151), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 152), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 153), DataAdr(pG->pl_data, 17));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 154), DataAdr(pG->pl_data, 17));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            wk->pl_die_obj->be_flag &= ~BE_TRANS;
            wk->pl_die_obj->light_info.flag = 1;
        }
        obj = SetObj00(DataAdr(em->motion_data, 155), DataAdr(pG->pl_data, 5), &pPL->pos, &pPL->ang);
        break;
    case 2:
        wk->pl_die_obj = (cObj00*)SetObj00(DataAdr(em->motion_data, 174), DataAdr(pG->pl_data, 5), &pPL->pos, &pPL->ang);
        if (wk->pl_die_obj) {
            info = ModInfoMgr.create(DataAdr(em->motion_data, 150), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 151), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 152), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 153), DataAdr(pG->pl_data, 17));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 154), DataAdr(pG->pl_data, 17));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            wk->pl_die_obj->be_flag &= ~BE_TRANS;
            wk->pl_die_obj->light_info.flag = 1;
        }
        obj = SetObj00(DataAdr(em->motion_data, 175), DataAdr(pG->pl_data, 5), &pPL->pos, &pPL->ang);
        break;
    case 3:
        wk->pl_die_obj = (cObj00*)SetObj00(DataAdr(em->motion_data, 176), DataAdr(pG->pl_data, 5), &pPL->pos, &pPL->ang);
        if (wk->pl_die_obj) {
            info = ModInfoMgr.create(DataAdr(em->motion_data, 150), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 151), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 152), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 153), DataAdr(pG->pl_data, 17));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 154), DataAdr(pG->pl_data, 17));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            wk->pl_die_obj->be_flag &= ~BE_TRANS;
            wk->pl_die_obj->light_info.flag = 1;
        }
        obj = SetObj00(DataAdr(em->motion_data, 177), DataAdr(pG->pl_data, 5), &pPL->pos, &pPL->ang);
        break;
    case 4:
        wk->pl_die_obj = (cObj00*)SetObj00(DataAdr(em->motion_data, 178), DataAdr(pG->pl_data, 5), &pPL->pos, &pPL->ang);
        if (wk->pl_die_obj) {
            info = ModInfoMgr.create(DataAdr(em->motion_data, 179), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 180), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 181), DataAdr(pG->pl_data, 7));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 153), DataAdr(pG->pl_data, 17));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->motion_data, 154), DataAdr(pG->pl_data, 17));
            if (info) {
                wk->pl_die_obj->addModel(info);
            }
            wk->pl_die_obj->be_flag &= ~BE_TRANS;
            wk->pl_die_obj->light_info.flag = 1;
        }
        obj = SetObj00(DataAdr(em->motion_data, 182), DataAdr(pG->pl_data, 5), &pPL->pos, &pPL->ang);
        break;
    }
    wk->pl_die_obj2 = (cObj00*)obj;
    if (wk->pl_die_obj2) {
        wk->pl_die_obj2->be_flag &= ~BE_TRANS;
        wk->pl_die_obj2->light_info.flag = 1;
    }
    if (wk->pl_die_obj) {
        wk->pl_die_obj->motion.attach_camera = &wk->attach_camera;
    }
}

static void Em32PlDieSet(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* p;

    SetPlDamage(em, Em32PlDamage_00);
    pG->pl_life = 0;
    pPL->be_flag &= ~BE_TRANS;
    pPL->ang.y = GetXZAngle(&em->pos, &pPL->pos);
    if (wk->pl_die_obj) {
        wk->pl_die_obj->setScrAtari(300.0f);
        wk->pl_die_obj->be_flag |= BE_TRANS;
        wk->pl_die_obj->pos = pPL->pos;
        wk->pl_die_obj->old_pos = pPL->pos;
        wk->pl_die_obj->ang = pPL->ang;
        MotSetObj00(wk->pl_die_obj, DataAdr(em->motion_data, 156), 1, 0);
        MotionMove(wk->pl_die_obj, NULL);
        wk->pl_die_obj->partsWorldCalc();
        for (p = wk->pl_die_obj->parts; p; p = p->next_parts) {
            p->old_world = p->world;
            p->older_world = p->old_world;
        }
        EstSet(wk->pl_die_obj, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x10, 0, 0, wk->pl_die_obj, NULL);
    }
    if (wk->pl_die_obj2) {
        wk->pl_die_obj2->setScrAtari(300.0f);
        wk->pl_die_obj2->be_flag |= BE_TRANS;
        wk->pl_die_obj2->pos = pPL->pos;
        wk->pl_die_obj2->old_pos = pPL->pos;
        wk->pl_die_obj2->ang = pPL->ang;
        MotSetObj00(wk->pl_die_obj2, DataAdr(em->motion_data, 157), 1, 0);
        MotionMove(wk->pl_die_obj2, NULL);
        wk->pl_die_obj2->partsWorldCalc();
        for (p = wk->pl_die_obj2->parts; p; p = p->next_parts) {
            p->old_world = p->world;
            p->older_world = p->old_world;
        }
        EstSet(wk->pl_die_obj, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x11, 0, 0, wk->pl_die_obj, NULL);
    }
    VibSetData(DataAdr(pG->core_data, 7), 11, 1);
}

static void Em32PlDieEffSet(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (wk->pl_die_obj) {
        wk->pl_die_obj->be_flag |= BE_TRANS;
        wk->pl_die_obj->pos = pPL->pos;
        wk->pl_die_obj->ang = pPL->ang;
        MotSetObj00(wk->pl_die_obj, DataAdr(em->motion_data, 161), 1, 0);
    }
    if (wk->pl_die_obj2) {
        wk->pl_die_obj2->be_flag |= BE_TRANS;
        wk->pl_die_obj2->pos = pPL->pos;
        wk->pl_die_obj2->ang = pPL->ang;
        MotSetObj00(wk->pl_die_obj2, DataAdr(em->motion_data, 162), 1, 0);
        EstSet(wk->pl_die_obj2, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xF, 0, wk->eff_kind2, em, NULL);
    }
    VibSetData(DataAdr(pG->core_data, 7), 11, 1);
}

static void Em32PlDamage_00(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 158), NULL, 3, 0x101, 0);
        pl->atari_info.off();
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void Em32RackBreak(cEm32* em)
{
    Vec pos;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 2000.0f;
    PSMTXMultVec(em->mat, &pos, &pos);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmRack* rack = (cEmRack*)EmMgr.fastAt(i);
        if (!rack->isAlive()) {
            continue;
        }
        if (rack->id != EM_ID_RACK) {
            continue;
        }
        if (rack->hp <= 0) {
            continue;
        }
        if (SQ_DIST(&pos, &rack->pos) > 9000000.0f) {
            continue;
        }
        rack->setBreak(&em->pos);
    }
}

static void Em32YarareSet(cEm32* em, u32 on)
{
    EM32_WORK* wk = &em->wk;

    u32 i;

    if (on) {
        wk->yarare[27].flag |= 1;
        em->yarare.flag &= ~0x40;
        for (i = 0; i < 30; i++) {
            wk->yarare[i].flag &= ~0x40;
        }
    } else {
        wk->yarare[27].flag |= 1;
        em->yarare.flag |= 0x40;
        for (i = 0; i < 30; i++) {
            wk->yarare[i].flag |= 0x40;
        }
    }
}

int cEm32::ckDie()
{
    if (wk.flag & 0x2000) {
        return true;
    }
    return false;
}

static void Em32BarredBreak(cEm32* em)
{
    Mtx inv;
    Vec pos;

    PSMTXInverse(em->mat, inv);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmBarred* barred = (cEmBarred*)EmMgr.fastAt(i);
        if (!barred->isAlive()) {
            continue;
        }
        if (barred->id != EM_ID_BARRED) {
            continue;
        }
        if (barred->hp <= 0) {
            continue;
        }
        PSMTXMultVec(inv, &barred->pos, &pos);
        if (pos.x > -2000.0f && pos.x < 2000.0f && pos.y > -500.0f && pos.y < 500.0f && pos.z > 0.0f && pos.z < 1500.0f) {
            barred->setBreak(&em->pos);
            barred->ang.y = em->ang.y;
            SndCall(6, 0xD, &barred->pos, 0, 0, NULL);
        }
    }
}

static void Em32SubMotionMove(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (wk->sub_motion && !(wk->flag & 0x4000)) {
        MotionMoveCore(em, wk->sub_motion, NULL);
        MotionSequenceCtrl(wk->sub_motion);
    }
}

static void Em32StepSe(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (wk->voice_wait) {
        wk->voice_wait--;
        return;
    }
    wk->voice_wait = 59;
    wk->voice_id = SndCall(8, 0x33, &em->pos, em->id, 0, em);
}

static void Em32VoiceStop(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (em->motion.se_no == 0) {
        return;
    }
    switch (em->motion.se_no) {
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 33:
    case 36:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
        SndStop(wk->voice_id, 0);
        wk->voice_wait = 2;
        break;
    }
}

static void Em32ScaleMove(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Mtx mat;
    Vec sca;

    if (wk->flag & 0x20) {
        PSMTXIdentity(mat);
        sca.x = 1.0f;
        sca.y = wk->scale_y;
        sca.z = 1.0f;
        ScaleMatrix(mat, sca);
        for (cParts* p = em->parts; p; p = p->next_parts) {
            PSMTXConcat(mat, p->mat, p->mat);
            p->mat[3][0] = p->world.x;
            p->mat[3][1] = p->world.y;
            p->mat[3][2] = p->world.z;
        }
    }
}

static void Em32PointFit(cEm32* em)
{
    Vec pos;
    float ang;
    float min;
    float dist;

    if (pG->emi == NULL) {
        return;
    }
    pos = em->pos;
    ang = em->ang.y;
    min = 1.0e16f;
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 7) {
            continue;
        }
        dist = SQ_DIST_XZ(&em->pos, &p->pos);
        if (dist > min) {
            continue;
        }
        min = dist;
        pos = p->pos;
        ang = p->ang;
    }
    if (ABSF(Muku2(em->ang.y, ang, PI)) > RAD(90.0f)) {
        ang += PI;
    }
    ang = LIMIT_ANGLE(ang);
    em->ang.y = ang;
    em->pos = pos;
}

static bool Em32PlHideCk(cEm32* em)
{
    Vec from;
    Vec to;

    from = em->pos;
    to = pPL->pos;
    from.y += 500.0f;
    to.y += 500.0f;
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return true;
    }
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return true;
    }
    return false;
}

/* inline functions */
