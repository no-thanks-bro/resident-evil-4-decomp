#include "include_asm.h"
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
        case 1:
        case 4:
        case 5:
        case 7:
            if (wk->field_0xb98 == 0) {
                int lock;

                wk->field_0xb98 = 120;
                if (wk->field_0xbaf != 2) {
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
                wk->field_0xb90 = 0;
                em->dmg_info.kind = 0x16;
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
    if (em->dmg_info.kind == 0x19 || em->dmg_info.kind == 0x1F || em->dmg_info.kind == 0x20) {
        return;
    }
    int near_hit = 0;
    if (em->dmg_info.yarare->field_0x30 < 36000000.0f) {
        near_hit = 1;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == 0x10) {
        em->dmg_info.time = 17;
    }
    LifeDownSet2(em, Em32GetDamage(em), 0, wk->field_0xbaf != 2);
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
    if (wk->field_0xbaf == 1 && (wk->flag & 0x100000)) {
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
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 17:
    case 38:
    case 43:
        point = (u8)(Rnd() % 10) + 10;
        break;
    case 11:
    case 27:
    case 29:
    case 39:
        point = (u8)(Rnd() % 10) + 5;
        break;
    case 12:
        point = (u8)(Rnd() % 20) + 20;
        break;
    case 9:
    case 10:
    case 16:
    case 20:
    case 21:
    case 40:
        point = (u8)(Rnd() % 25) + 25;
        break;
    case 7:
    case 8:
    case 33:
        if (near_hit) {
            point = (u8)(Rnd() % 70) + 50;
        } else {
            point = (u8)(Rnd() % 20) + 10;
        }
        break;
    case 5:
    case 6:
    case 44:
        point = (u8)(Rnd() % 100) + 50;
        break;
    case 45:
    default:
        point = 1000;
        break;
    case 14:
        point = 0;
        break;
    }
    if (wk->field_0xbaf == 1) {
        point /= 2;
    }
    if (wk->field_0xbaf == 2) {
        point /= 4;
    }
    wk->field_0xb90 += point;
    switch (em->dmg_info.kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 16:
    case 17:
    case 20:
    case 21:
    case 27:
    case 29:
    case 33:
    case 38:
    case 39:
    case 40:
    case 43:
        if (wk->field_0xb90 > 100) {
            wk->field_0xb90 = 0;
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 14:
        break;
    case 45:
    default:
        wk->field_0xb90 = 0;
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
    if (wk->field_0xb84) {
        wk->field_0xb84--;
    }
    if (wk->field_0xb88) {
        wk->field_0xb88--;
    }
    if (wk->field_0xb8c) {
        wk->field_0xb8c--;
    }
    if (wk->field_0xb98) {
        wk->field_0xb98--;
    }
    if (wk->field_0xbaf != 2 && em->hp <= 1) {
        wk->field_0xb84 = 30;
        wk->field_0xb8c = 30;
    }
    wk->field_0x818 = 0xFF;
    wk->field_0x819 = 0xFF;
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
        wk->field_0xb9c++;
    } else {
        wk->field_0xb9c = 0;
    }
    Em32ClothMove(em);
    if (em->hp > 0 && (be_flag & 2) && !(wk->flag & 0x10000)) {
        if (wk->field_0xba2) {
            wk->field_0xba2--;
        } else {
            wk->field_0xba2 = 59;
            SndCall(8, 0x30, &em->pos, em->id, 0, em);
        }
    }
    Em32VoiceStop(em);
    if (wk->flag & 0x20000) {
        be_flag |= 0x10;
        if (wk->flag & 0x10000) {
            if (em->field_0x15c_b[0] < 0xF7) {
                em->field_0x15c_b[0] += 8;
            } else {
                em->field_0x15c_b[0] = 0xFF;
            }
        } else {
            if (em->field_0x15c_b[0] > 8) {
                em->field_0x15c_b[0] -= 8;
            } else {
                em->field_0x15c_b[0] = 0;
            }
        }
    } else {
        be_flag &= ~0x10;
    }
}

static void Em32_R0_Init(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cModelInfo* info;
    cParts* p;
    Vec ofs;

    if (!em->modelInit(DataAdr(em->field_0x480, 4), DataAdr(em->field_0x480, 5))) {
        em->r_no[0] = 0xFF;
        return;
    }
    info = ModInfoMgr.create(DataAdr(em->field_0x480, 6), DataAdr(em->field_0x480, 5));
    if (info) {
        em->addModel(info);
    }
    wk->field_0xb40 = 0;
    info = ModInfoMgr.create(DataAdr(em->field_0x480, 7), DataAdr(em->field_0x480, 5));
    if (info) {
        em->addModel(info);
    }
    em->be_flag |= 0x1000000;
    EspDataLoad(DataAdr(em->field_0x480, 8), 0x2A, ESP_DATALOAD_FLG_0);
    Em32ModelSet(em);
    wk->field_0xb50 = NULL;
    wk->field_0xb5c = GetCtrlCtrl12();
    em->field_0x398 = &Em32_fs_tbl;
    Em32ClothInit(em);
    em->getPartsPtr(0x21)->field_0x114 |= 0x1000;
    em->getPartsPtr(0x27)->field_0x114 |= 0x1000;
    em->getPartsPtr(0x2D)->field_0x114 |= 0x1000;
    em->getPartsPtr(0x33)->field_0x114 |= 0x1000;
    em->motion.field_0xe4 = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 1500.0f, 1, 0x2000, 10);
    em->atari_info.setPriority((cAtariInfo::PRIORITY)1);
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
    wk->field_0xb54 = 0.0f;
    wk->field_0xb84 = 0;
    wk->field_0xb88 = (u8)(Rnd() % 150) + 150;
    wk->field_0xb8c = 600;
    wk->field_0x9b4 = 0;
    wk->field_0x818 = 0xFF;
    wk->field_0xb90 = 0;
    wk->field_0xba8 = 59;
    wk->voice_id = 0;
    wk->field_0xbaa = EspPullCoreKind();
    wk->field_0xbab = EspPullCoreKind();
    wk->field_0xbac = EspPullCoreKind();
    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 0, wk->field_0xbaa, em, NULL);
    wk->field_0xbaf = 0;
    wk->field_0xb3c = (MOTION_INFO*)mem_alloc(0xF0, NULL, 0, true, 13, 16);
    if (wk->field_0xb3c) {
        memset(wk->field_0xb3c, 0, 0xF0);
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
    if (wk->field_0xb3c) {
        wk->field_0xb3c->field_0xd8 = 1.0f;
        MotionSetCore(em, wk->field_0xb3c, EmMotion(em, 173), NULL, 0, 4, 0);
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
        wk->yarare[25].field_0x2c |= 1;
        wk->yarare[26].field_0x2c |= 1;
        wk->yarare[27].field_0x2c |= 1;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 5, 0, wk->field_0xbab, em, NULL);
        EffectEspDelete(0, wk->field_0xbaa, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbaa, em);
        EffectEfmDelete(0, wk->field_0xbaa, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 6, 0, wk->field_0xbaa, em, NULL);
        SndStop(wk->voice_id, 0);
        wk->field_0xba8 = 2;
        SndCall(8, 0x17, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->field_0xbaf = 1;
            wk->field_0xb84 = 10;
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
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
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
        if (em->motion.field_0xcc & 1) {
            wk->field_0xbaf = 2;
        }
        if (wk->field_0xbaf != 2) {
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
        em->be_flag &= ~0x2;
        EffectEspDelete(0, wk->field_0xbaa, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbaa, em);
        EffectEfmDelete(0, wk->field_0xbaa, em);
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), EmMotion(em, 84), 0, 5, 0);
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->field_0x4ac &= ~0x1;
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 83), EmMotion(em, 84), 0, 5, 0);
        Em32YarareSet(em, 1);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 1, wk->field_0xbaa, em, NULL);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xC, 1, wk->field_0xbaa, em, NULL);
        em->be_flag |= 0x2;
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
        em->be_flag &= ~0x2;
        em->field_0x188 = 0.0f;
        bool wait = !(em->field_0x4ac & 1);
        if (wait) {
            break;
        }
        em->field_0x4ac &= ~0x1;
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
        em->be_flag |= 0x2;
        em->field_0x188 = 1.0f;
        Em32YarareSet(em, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->be_flag &= ~0x2;
            em->field_0x188 = 0.0f;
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
        em->be_flag &= ~0x2;
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 122), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        if (!(em->field_0x4ac & 1)) {
            break;
        }
        em->r_no[2]++;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 122), NULL, 0, 1, 0);
        Em32YarareSet(em, 1);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 1, wk->field_0xbaa, em, NULL);
        em->be_flag |= 0x2;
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
        switch (wk->field_0xbaf) {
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
            if (em->pl_dist < 225000000.0f && wk->field_0x7c4 < RAD(30.0f)) {
                wk->flag |= 0x200;
            }
        } else if (wk->field_0xb84 == 0) {
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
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
        switch (wk->field_0xbaf) {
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
        wk->field_0x4 = 15;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
            break;
        }
        switch (wk->field_0xbaf) {
        case 0:
        default:
            if (Em32BackCk(em)) {
                break;
            }
            if (wk->flag & 1) {
                if (wk->field_0x834 < RAD(60.0f) && wk->field_0x838 < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->field_0x838 < 4000000.0f) {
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
                if (wk->field_0x834 < RAD(30.0f) && wk->field_0x838 > 9000000.0f && wk->field_0x838 < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x12;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
            break;
        case 1:
            if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x7c4 < RAD(45.0f) && em->pl_dist < 9000000.0f) {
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
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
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
        switch (wk->field_0xbaf) {
        case 0:
        default:
            wk->field_0xac0 = EmMotion(em, 11);
            wk->field_0xacc = EmMotion(em, 12);
            wk->field_0xac4 = EmMotion(em, 13);
            wk->field_0xac8 = EmMotion(em, 14);
            break;
        case 1:
            wk->field_0xac0 = EmMotion(em, 63);
            wk->field_0xacc = EmMotion(em, 64);
            wk->field_0xac4 = EmMotion(em, 65);
            wk->field_0xac8 = EmMotion(em, 66);
            break;
        case 2:
            wk->field_0xac0 = EmMotion(em, 58);
            wk->field_0xacc = EmMotion(em, 59);
            wk->field_0xac4 = EmMotion(em, 60);
            wk->field_0xac8 = EmMotion(em, 61);
            break;
        }
        wk->field_0xad8 = 5;
        wk->field_0x9bc = 10;
        if (em->r_no[3]) {
            wk->field_0x9bc = 0;
        }
        wk->field_0x9c0 = 0;
        wk->field_0x9b8 = 0.0f;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->field_0x800, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->field_0x9b8 = wk->field_0x9b8 * 0.9f + rate * 0.1f;
        em->ang.y += wk->field_0x9b8 * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->field_0xac0, wk->field_0xac4, wk->field_0xac8, wk->field_0xacc, NULL, NULL, wk->field_0xad8);
        if (MotionMove(em, NULL)) {
            if (Em32WallCk(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        switch (wk->field_0xbaf) {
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
                if (wk->field_0x834 < RAD(60.0f) && wk->field_0x838 < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->field_0x838 < 4000000.0f) {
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
                if (wk->field_0xb8c == 0 && wk->field_0x834 < RAD(30.0f) && wk->field_0x838 > 9000000.0f && wk->field_0x838 < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x12;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (wk->field_0xb88 == 0 && em->pl_dist > 36000000.0f) {
                if (Rnd() % 10 >= 8) {
                    Em32PointCk_00(em);
                } else {
                    wk->field_0xb88 = (u8)(Rnd() % 150) + 150;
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
            if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x7c4 < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        case 2:
            if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 25000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xB;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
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
    if (wk->field_0xb9c > 30 && wk->field_0xbaf != 0) {
        wk->field_0xb9c = 0;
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
        switch (wk->field_0xbaf) {
        case 0:
        default:
            wk->field_0xac0 = EmMotion(em, 33);
            wk->field_0xacc = EmMotion(em, 34);
            wk->field_0xac4 = EmMotion(em, 35);
            wk->field_0xac8 = EmMotion(em, 36);
            break;
        case 1:
            wk->field_0xac0 = EmMotion(em, 93);
            wk->field_0xacc = EmMotion(em, 94);
            wk->field_0xac4 = EmMotion(em, 95);
            wk->field_0xac8 = EmMotion(em, 96);
            break;
        case 2:
            wk->field_0xac0 = EmMotion(em, 48);
            wk->field_0xacc = EmMotion(em, 49);
            wk->field_0xac4 = EmMotion(em, 50);
            wk->field_0xac8 = EmMotion(em, 51);
            break;
        }
        wk->field_0xad8 = 5;
        wk->field_0x9bc = 10;
        wk->field_0x9c0 = 0;
        wk->field_0x4 = Rnd() % 4 + 3;
        wk->field_0x9b8 = 0.0f;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->field_0x800, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->field_0x9b8 = wk->field_0x9b8 * 0.9f + rate * 0.1f;
        em->ang.y += wk->field_0x9b8 * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->field_0xac0, wk->field_0xac4, wk->field_0xac8, wk->field_0xacc, NULL, NULL, wk->field_0xad8);
        if (MotionMove(em, NULL)) {
            if (wk->field_0x4 == 0) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            wk->field_0x4--;
            if (Em32WallCk(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        switch (wk->field_0xbaf) {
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
                if (wk->field_0x834 < RAD(60.0f) && wk->field_0x838 < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->field_0x838 < 4000000.0f) {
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
                if (wk->field_0xb8c == 0 && wk->field_0x834 < RAD(30.0f) && wk->field_0x838 > 9000000.0f && wk->field_0x838 < 25000000.0f) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x12;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (wk->field_0xb88 == 0 && em->pl_dist > 36000000.0f) {
                if (Rnd() % 10 >= 8) {
                    Em32PointCk_00(em);
                } else {
                    wk->field_0xb88 = (u8)(Rnd() % 150) + 150;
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
            if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1D;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x7c4 < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        case 2:
            if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 25000000.0f) {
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
    if (wk->field_0xb9c > 30 && wk->field_0xbaf != 0) {
        wk->field_0xb9c = 0;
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
        switch (wk->field_0xbaf) {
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
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2 && wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 25000000.0f) {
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
        wk->field_0xac0 = EmMotion(em, 109);
        wk->field_0xacc = EmMotion(em, 110);
        wk->field_0xac4 = EmMotion(em, 111);
        wk->field_0xac8 = EmMotion(em, 112);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x25, 0, wk->field_0xbab, em, NULL);
        wk->field_0xad8 = 1;
        wk->field_0x9bc = 10;
        wk->field_0x9c0 = 0;
        wk->field_0x9b8 = 0.0f;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        ang = Muku(&em->pos, &wk->field_0x800, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->field_0x9b8 = wk->field_0x9b8 * 0.9f + rate * 0.1f;
        em->ang.y += wk->field_0x9b8 * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->field_0xac0, wk->field_0xac4, wk->field_0xac8, wk->field_0xacc, NULL, NULL, wk->field_0xad8);
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2]++;
            }
            break;
        }
        if (em->motion.field_0xcc & 1) {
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
        wk->field_0xac0 = EmMotion(em, 79);
        wk->field_0xacc = EmMotion(em, 80);
        wk->field_0xac4 = EmMotion(em, 81);
        wk->field_0xac8 = EmMotion(em, 82);
        wk->field_0xad8 = 5;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x26, 0, wk->field_0xbab, em, NULL);
        wk->field_0x9bc = 10;
        wk->field_0x9c0 = 0;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 3:
        ang = Muku(&em->pos, &wk->field_0x800, em->ang.y, PI);
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < RAD(-45.0f)) {
            ang = RAD(-45.0f);
        }
        rate = ang * (255.0f / RAD(45.0f));
        wk->field_0x9b8 = wk->field_0x9b8 * 0.9f + rate * 0.1f;
        em->ang.y += wk->field_0x9b8 * (1.0f / 255.0f) * RAD(5.625f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em32TurnMotionSet(em, wk->field_0xac0, wk->field_0xac4, wk->field_0xac8, wk->field_0xacc, NULL, NULL, wk->field_0xad8);
        if (MotionMove(em, NULL) || (em->motion.field_0xcc & 4)) {
            if (wk->field_0xbad == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0xbad) {
                wk->field_0xb84 = 60;
                EffectEspDelete(0, wk->field_0xbab, em, NULL);
                EffectEspgenDelete(0, wk->field_0xbab, em);
                EffectEfmDelete(0, wk->field_0xbab, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0xD;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                EffectEspDelete(0, wk->field_0xbab, em, NULL);
                EffectEspgenDelete(0, wk->field_0xbab, em);
                EffectEfmDelete(0, wk->field_0xbab, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (wk->field_0xb9c > 30) {
                wk->field_0xb9c = 0;
                if (Rnd() % 10 >= 5) {
                    EffectEspDelete(0, wk->field_0xbab, em, NULL);
                    EffectEspgenDelete(0, wk->field_0xbab, em);
                    EffectEfmDelete(0, wk->field_0xbab, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x20;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            if (Rnd() % 10 >= 8) {
                EffectEspDelete(0, wk->field_0xbab, em, NULL);
                EffectEspgenDelete(0, wk->field_0xbab, em);
                EffectEfmDelete(0, wk->field_0xbab, em);
                em->r_no[0] = 1;
                em->r_no[1] = 0x1F;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (pG->rank < 10) {
                if (Rnd() % 10 >= 8) {
                    EffectEspDelete(0, wk->field_0xbab, em, NULL);
                    EffectEspgenDelete(0, wk->field_0xbab, em);
                    EffectEfmDelete(0, wk->field_0xbab, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
                if (em->pl_dist > 64000000.0f) {
                    EffectEspDelete(0, wk->field_0xbab, em, NULL);
                    EffectEspgenDelete(0, wk->field_0xbab, em);
                    EffectEfmDelete(0, wk->field_0xbab, em);
                    em->r_no[0] = 1;
                    em->r_no[1] = 8;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    break;
                }
            }
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x26, 0, wk->field_0xbab, em, NULL);
        }
        if (em->motion.field_0xcc & 1) {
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
        switch (wk->field_0xbaf) {
        case 0:
        default:
            if (wk->field_0x7d0.y < RAD(135.0f)) {
                if (wk->field_0x7d0.x < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 26), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 24), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 10, 1, 0);
            }
            break;
        case 1:
            if (wk->field_0x7d0.y < RAD(135.0f)) {
                if (wk->field_0x7d0.x < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 103), EmMotion(em, 104), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 101), EmMotion(em, 102), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 99), EmMotion(em, 100), 10, 1, 0);
            }
            break;
        case 2:
            if (wk->field_0x7d0.y < RAD(135.0f)) {
                if (wk->field_0x7d0.x < 0.0f) {
                    MotionSetCore(em, &em->motion, EmMotion(em, 56), EmMotion(em, 57), 10, 1, 0);
                } else {
                    MotionSetCore(em, &em->motion, EmMotion(em, 54), EmMotion(em, 55), 10, 1, 0);
                }
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 52), EmMotion(em, 53), 10, 1, 0);
            }
            break;
        }
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2 && wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 25000000.0f) {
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
        switch (wk->field_0xbaf) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 77), EmMotion(em, 78), frame, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 9, 0, wk->field_0xbac, em, NULL);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 62), NULL, frame, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 131), EmMotion(em, 132), frame, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x23, 0, wk->field_0xbac, em, NULL);
            break;
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            switch (wk->field_0xbaf) {
            case 0:
            default:
                if ((wk->flag & 1) && wk->field_0x834 < RAD(60.0f) && wk->field_0x838 < 6250000.0f) {
                    if (Rnd() % 10 >= 5 && wk->field_0x838 < 4000000.0f) {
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
                if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 9000000.0f && Rnd() % 10 >= 5) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1D;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                    return;
                }
                if (wk->field_0x7c4 < RAD(45.0f) && em->pl_dist < 9000000.0f) {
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
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
                if (wk->field_0x7c4 < RAD(30.0f) && em->pl_dist < 25000000.0f) {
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
        } else if (wk->field_0x7d0.y > RAD(75.0f) && em->pl_dist > 12250000.0f) {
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
            wk->field_0x30 = em->ang.y - RAD(90.0f);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 73), EmMotion(em, 74), 10, 1, 0);
            wk->field_0x30 = em->ang.y + RAD(90.0f);
        }
        wk->field_0x30 = LIMIT_ANGLE(wk->field_0x30);
        wk->field_0xbad = 0;
        wk->field_0x8 = 24;
        wk->field_0xc = 0;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 8) {
            ang = Muku(&em->pos, &wk->field_0x800, wk->field_0x30, RAD(5.625f));
            wk->field_0x30 += ang;
            wk->field_0x30 = LIMIT_ANGLE(wk->field_0x30);
            em->ang.y += ang;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad == 0) {
                GameAddPoint(LVADD_11);
            }
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 5 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (em->pl_dist < 25000000.0f) {
                wk->field_0xb84 = 60;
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
        if (em->motion.field_0xcc & 1) {
            Em32PartsHitCk(em, 0, 0x12);
            Em32PartsHitCk(em, 0, 0x13);
            Em32PartsHitCk(em, 0, 0x14);
            Em32PartsHitCk(em, 0, 0x15);
            Em32PartsHitCk(em, 0, 0x16);
            Em32PartsHitCk(em, 0, 0x17);
            Em32PartsHitCk(em, 0, 0x18);
            Em32PartsHitCk(em, 0, 0x19);
        }
        if (wk->field_0xc) {
            wk->field_0xc--;
            break;
        }
        if (wk->field_0x8 && wk->field_0xbad == 0 && em->pl_dist < 36000000.0f) {
            wk->field_0x8--;
            ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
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
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xB, 0, wk->field_0xbac, em, NULL);
        wk->field_0xbad = 0;
        wk->field_0x8 = 30;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad == 0) {
                GameAddPoint(LVADD_11);
            }
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((em->pl_dist < 25000000.0f && pG->rank < 10) || wk->field_0xbad) {
                wk->field_0xb84 = 60;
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
        if (em->motion.field_0xcc & 1) {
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
    if (em->motion.field_0xcc & 1) {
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
        if (wk->field_0xbad) {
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
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x15, 0, wk->field_0xbac, em, NULL);
        wk->field_0x8 = 30;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((em->pl_dist < 25000000.0f && pG->rank < 10) || wk->field_0xbad) {
                wk->field_0xb84 = 60;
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
        wk->field_0xba8 = 2;
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
        wk->field_0x14 = SndCall(8, 0x15, &em->pos, em->id, 0, em);
        wk->field_0x4 = 0;
        wk->field_0x8 = 0;
        wk->field_0x10 = 0;
        em->dmg_info.set(0, 0);
        em->r_no[2]++;
    case 1:
        if (EmCatchMotionMove(em, 1.0f, 1.0f)) {
            em->dmg_info.time = 2;
            em->r_no[2] = 4;
            break;
        }
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            wk->field_0x8 = 4;
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 7, 0, 0, em, NULL);
        }
        if (em->motion.field_0xd4 > 10.0f - 0.3f && em->motion.field_0xd4 < 10.0f + 0.3f) {
            wk->field_0x10 = SndCall(8, 0xE, &em->pos, em->id, 0, em);
        }
        if (em->motion.field_0xd4 > 30.0f - 0.3f && em->motion.field_0xd4 < 30.0f + 0.3f) {
            SndCall(8, 0x12, &pPL->pos, em->id, 0, pPL);
        }
        LifeDownSet2(pPL, 20, 0, 1);
        PlGachaMove();
        if ((pG->pl_life > 1 && PlGachaGet() > 30) || em->dmg_info.isDamage()) {
            em->r_no[2] = 2;
            break;
        }
        if (Em32PlHideCk(em)) {
            SndStop(wk->field_0x10, 0);
            SndStop(wk->field_0x14, 0);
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
        wk->field_0x4 = 15;
        em->r_no[2]++;
    case 3:
        if (wk->field_0x4) {
            wk->field_0x4--;
            EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            em->atari_info.on();
            if (MotionMove(em, NULL)) {
                if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                    break;
                }
                if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                    break;
                }
                if (Rnd() % 10 >= 5 && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                    break;
                }
                if (wk->field_0x7d0.y > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    wk->field_0xb84 = 60;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        }
        if (em->motion.field_0xcc & 1) {
            SndStop(wk->field_0x10, 0);
            SndStop(wk->field_0x14, 0);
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
    em->field_0x460 = em->pos;
}

static void Em32PlCatch_00(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 137), NULL, 0, 1, 0);
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (*(u16*)pPL->field_0x490->r_no != 0x1101) {
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 138), NULL, 0, 1, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x29, 0, 0, pl, NULL);
        pl->field_0x4d0 = 15;
        pl->r_no[2]++;
    case 3:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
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
        if (pl->motion.field_0xd4 > 40.0f - 0.3f && pl->motion.field_0xd4 < 40.0f + 0.3f) {
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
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
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xA, 0, wk->field_0xbac, em, NULL);
        wk->field_0xbad = 0;
        wk->field_0xb8c = 600;
        wk->field_0x4 = 10;
        start = 25;
        len = 15;
        wk->field_0x8 = start;
        wk->field_0xc = len;
        if (pG->rank < 4) {
            wk->field_0x8 = 27;
            wk->field_0xc = 13;
        }
        if (pG->rank < 2) {
            wk->field_0x8 = 30;
            wk->field_0xc = 10;
        }
        if (pG->rank >= 7) {
            wk->field_0x8 = 22;
            wk->field_0xc = 18;
        }
        if (pG->rank >= 10) {
            wk->field_0x8 = 20;
            wk->field_0xc = 20;
        }
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad == 0) {
                GameAddPoint(LVADD_11);
            }
            if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if ((em->pl_dist < 25000000.0f && pG->rank < 10) || wk->field_0xbad) {
                wk->field_0xb84 = 60;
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
        if (em->motion.field_0xcc & 1) {
            Em32PartsHitCk(em, 2, 0x12);
            Em32PartsHitCk(em, 2, 0x13);
            Em32PartsHitCk(em, 2, 0x14);
            Em32PartsHitCk(em, 2, 0x15);
            Em32PartsHitCk(em, 2, 0x16);
            Em32PartsHitCk(em, 2, 0x17);
            Em32PartsHitCk(em, 2, 0x18);
            Em32PartsHitCk(em, 2, 0x19);
        }
        if (wk->field_0xc) {
            wk->field_0xc--;
            break;
        }
        if (wk->field_0x8 && wk->field_0xbad == 0) {
            wk->field_0x8--;
            PSMTXInverse(em->field_0x10, mat);
            PSMTXMultVec(mat, &pPL->pos, &pos);
            if (pos.x > -1000.0f && pos.x < 1000.0f && pos.z > -500.0f && pos.z < 7000.0f) {
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid4, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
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
    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.set(0, 30);
    switch (pl->r_no[2]) {
    case 0: {
        float ang = ABSF(Muku(&pl->pos, &pl->field_0x490->pos, pl->ang.y, PI));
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
    pl->field_0x480 = pl->field_0x484;
}

static void Em32ActAvoid3(cEm* e)
{
    EM32_WORK* wk = &((cEm32*)e)->wk;

    if (wk->field_0xbae == 0) {
        wk->field_0xbae = 1;
        SetPlDamage(e, Em32PlAvoid_01);
        GameAddPoint(LVADD_9);
    }
}

static void Em32PlAvoid_01(cPlayer* pl)
{
    float ang;
    float dif;

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        ang = pl->field_0x490->ang.y + RAD(90.0f);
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
        pl->field_0x4d0 = 45;
        pl->field_0x4d4 = 0;
        pl->r_no[2]++;
    case 1:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
        } else if (Key.on & 0x1F) {
            pl->field_0x4d4 = 1;
        }
        if (pl->motion.field_0xd4 > 11.0f - 0.3f && pl->motion.field_0xd4 < 11.0f + 0.3f) {
            SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
        }
        if (pl->motion.field_0xd4 > 22.0f - 0.3f && pl->motion.field_0xd4 < 22.0f + 0.3f) {
            SndCall(5, 0x14, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 37.0f - 0.3f && pl->motion.field_0xd4 < 37.0f + 0.3f)
            || (pl->motion.field_0xd4 > 50.0f - 0.3f && pl->motion.field_0xd4 < 50.0f + 0.3f)) {
            SndCall(5, 2, &pl->pos, 0, 0, pl);
        }
        if ((pl->motion.field_0xd4 > 38.0f - 0.3f && pl->motion.field_0xd4 < 38.0f + 0.3f)
            || (pl->motion.field_0xd4 > 51.0f - 0.3f && pl->motion.field_0xd4 < 51.0f + 0.3f)) {
            SndCall(5, 3, &pl->pos, 0, 0, pl);
        }
        if (MotionMove(pl, NULL) || pl->field_0x4d4) {
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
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

    pl->field_0x480 = pl->field_0x490->field_0x480;
    pl->dmg_info.time = 30;
    switch (pl->r_no[2]) {
    case 0:
        Muku(&pl->field_0x490->pos, &pl->pos, pl->ang.y, PI);
        right = Rnd() & 1;
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = 2000.0f;
        to.y = 500.0f;
        to.z = 1000.0f;
        PSMTXMultVec(pl->field_0x10, &from, &from);
        PSMTXMultVec(pl->field_0x10, &to, &to);
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            right = true;
        }
        from.x = 0.0f;
        from.y = 500.0f;
        from.z = 0.0f;
        to.x = -2000.0f;
        to.y = 500.0f;
        to.z = 1000.0f;
        PSMTXMultVec(pl->field_0x10, &from, &from);
        PSMTXMultVec(pl->field_0x10, &to, &to);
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
        pl->field_0x4d0 = 50;
        pl->field_0x4d4 = 15;
        pl->r_no[2]++;
    case 1:
        Em32AvoidCamera((cEm32*)pl->field_0x490);
        if (pl->motion.field_0xd4 > 12.0f - 0.3f && pl->motion.field_0xd4 < 12.0f + 0.3f) {
            EstSet(NULL, 0xFFFFFFFF, &pl->pos, NULL, 3, 0x13, 0, 0, NULL, NULL);
            SndCall(5, 5, &pl->pos, 0, 0, pl);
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
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    PSMTXMultVec(pPL->field_0x10, &target, &target);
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
        switch (wk->field_0xbaf) {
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
        PSVECSubtract(&wk->field_0x980, &em->pos, &wk->field_0x20);
        wk->field_0x20.y = 0.0f;
        VECNormalize(&wk->field_0x20, &v);
        PSVECScale(&v, &v, 1000.0f);
        PSVECAdd(&wk->field_0x20, &v, &wk->field_0x20);
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            if (wk->flag & 0x1000) {
                em->ang.y += Muku2(em->ang.y, wk->field_0x9b0, RAD(22.5f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
            PSVECScale(&wk->field_0x20, &v, 0.1f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->field_0x20, &v, &wk->field_0x20);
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
        switch (wk->field_0xbaf) {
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
        wk->field_0x4 = 90;
        em->r_no[2]++;
    case 1:
        wk->flag |= 0x400;
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
        }
        if (em->r_no[3] == 0 || wk->field_0x4 == 0) {
            if (Em32DiveOutCk(em)) {
                break;
            }
        }
        if (Em32DivePosCk(em)) {
            break;
        }
        if (wk->field_0x4) {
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
        switch (wk->field_0xbaf) {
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
        PSVECSubtract(&wk->field_0x980, &em->pos, &wk->field_0x20);
        wk->field_0x20.y = 0.0f;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 1) {
            if (wk->flag & 0x1000) {
                em->ang.y += Muku2(em->ang.y, wk->field_0x9b0, RAD(22.5f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            } else {
                em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(22.5f));
                em->ang.y = LIMIT_ANGLE(em->ang.y);
            }
            PSVECScale(&wk->field_0x20, &v, 0.3f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->field_0x20, &v, &wk->field_0x20);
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
                wk->field_0xb88 = (u8)(Rnd() % 150) + 150;
                if (wk->field_0x7d0.y > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->field_0xbaf == 2) {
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
        switch (wk->field_0xbaf) {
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
        wk->field_0xbae = 0;
        wk->field_0xbad = 0;
        wk->field_0x4 = 15;
        if (pG->rank < 4) {
            wk->field_0x8 = 18;
        }
        if (pG->rank < 2) {
            wk->field_0x8 = 20;
        }
        if (pG->rank >= 7) {
            wk->field_0x8 = 12;
        }
        if (pG->rank >= 10) {
            wk->field_0x8 = 10;
        }
        wk->field_0x10 = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (wk->field_0xbae == 0) {
            switch (wk->field_0x10) {
            case 0:
            default:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid3, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid3, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                break;
            }
        }
        if (wk->field_0xbae != 0) {
            wk->field_0x4 = 0;
        }
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 85), EmMotion(em, 86), 10, 1, 0);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x21, 0, 0, em, NULL);
        wk->field_0xbad = 0;
        wk->field_0x4 = 1;
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0x14;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        if ((em->motion.field_0xcc & 4) && wk->field_0xbad == 0 && em->r_no[3] == 0) {
            wk->field_0x819 = wk->point->field_0x17;
            if (Em32DiveOutCk(em)) {
                em->r_no[3] = 1;
                break;
            }
        }
        if (wk->field_0x4 && wk->field_0xbad == 0 && wk->field_0xbae == 0) {
            switch (wk->field_0x10) {
            case 0:
            default:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid3, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid3, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                break;
            }
        }
        if (em->motion.field_0xcc & 1) {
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
            if (wk->field_0xbad != 0) {
                wk->field_0xbae = 1;
            }
            wk->field_0x4 = 0;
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
        switch (wk->field_0xbaf) {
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
        PSVECSubtract(&wk->point->pos, &em->pos, &wk->field_0x20);
        wk->field_0x20.y = 0.0f;
        em->r_no[2]++;
    case 1:
        if (em->motion.field_0xcc & 4) {
            PSVECScale(&wk->field_0x20, &v, 0.1f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->field_0x20, &v, &wk->field_0x20);
        }
        if (em->motion.field_0xcc & 1) {
            if (wk->point->field_0x16 == 0) {
                wk->point->field_0x16 = 1;
                wk->field_0x818 = wk->point->field_0x17;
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
        switch (wk->field_0xbaf) {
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
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 4, 0, wk->field_0xbaa, em, NULL);
        if (wk->point) {
            PSVECSubtract(&wk->point->pos, &em->pos, &wk->field_0x20);
        } else {
            wk->field_0x20.x = 0.0f;
            wk->field_0x20.y = 0.0f;
            wk->field_0x20.z = 0.0f;
        }
        em->be_flag |= 2;
        wk->field_0x20.y = 0.0f;
        em->r_no[2]++;
    case 1:
        em->field_0x188 += 0.1f;
        if (em->field_0x188 > 1.0f) {
            em->field_0x188 = 1.0f;
        }
        if (em->motion.field_0xcc & 4) {
            PSVECScale(&wk->field_0x20, &v, 0.15f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->field_0x20, &v, &wk->field_0x20);
        }
        if (em->motion.field_0xcc & 1) {
            if (wk->point && wk->point->field_0x16 == 0) {
                wk->point->field_0x16 = 1;
                wk->field_0x818 = wk->point->field_0x17;
                EstSet(NULL, 0xFFFFFFFF, &wk->point->pos, NULL, 1, 0, 0, 0, NULL, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            wk->flag &= ~0x80;
            wk->field_0xb88 = (u8)(Rnd() % 150) + 150;
            if (em->r_no[3]) {
                em->r_no[0] = 1;
                em->r_no[1] = 0;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                if (wk->field_0x7d0.y > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->field_0xbaf == 2) {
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
        wk->field_0x4 = 15;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->field_0x188 -= 0.1f;
            if (em->field_0x188 < 0.0f) {
                em->field_0x188 = 0.0f;
                em->be_flag &= ~2;
                if (em->hp <= 1) {
                    em->hp = 0;
                }
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        switch (wk->field_0xbaf) {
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
        EffectEspDelete(0, wk->field_0xbaa, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbaa, em);
        EffectEfmDelete(0, wk->field_0xbaa, em);
        wk->field_0x4 = (u8)(Rnd() % 30) + 60;
        if (pG->rank < 4) {
            wk->field_0x4 = (u8)(Rnd() % 60) + 90;
        }
        if (pG->rank < 2) {
            wk->field_0x4 = (u8)(Rnd() % 60) + 120;
        }
        if (pG->rank >= 7) {
            wk->field_0x4 = (u8)(Rnd() % 60) + 45;
        }
        if (pG->rank >= 10) {
            wk->field_0x8 = (u8)(Rnd() % 60) + 30;
        }
        em->r_no[2]++;
    case 3:
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 2000.0f;
        PSMTXMultVec(pPL->field_0x10, &v, &em->pos);
        em->pos.y = pPL->pos.y + 6000.0f;
        em->ang.y = pPL->ang.y + PI;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (em->hp <= 0) {
            break;
        }
        if (wk->field_0x4 >= 45) {
            if (pPL->r_no[0] == 0 && (pPL->r_no[1] == 1 || pPL->r_no[1] == 2 || pPL->r_no[1] == 3)) {
                if (wk->field_0x4) {
                    wk->field_0x4--;
                }
            }
        } else {
            if (wk->field_0x4) {
                wk->field_0x4--;
            }
        }
        if (wk->field_0x4 == 0) {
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
    if (em->motion.field_0xcc & 1) {
        Em32PartsHitCk(em, 3, 0x12);
        Em32PartsHitCk(em, 3, 0x13);
        Em32PartsHitCk(em, 3, 0x14);
        Em32PartsHitCk(em, 3, 0x15);
        Em32PartsHitCk(em, 3, 0x16);
        Em32PartsHitCk(em, 3, 0x17);
        Em32PartsHitCk(em, 3, 0x18);
        Em32PartsHitCk(em, 3, 0x19);
    }
    if (wk->field_0xbad) {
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
        PSVECSubtract(&wk->point->pos, &em->pos, &wk->field_0x20);
        wk->field_0x20.y = 0.0f;
        wk->field_0xbad = 0;
        wk->field_0x4 = 0;
        wk->field_0x8 = 25;
        if (pG->rank < 4) {
            wk->field_0x8 = 37;
        }
        if (pG->rank < 2) {
            wk->field_0x8 = 30;
        }
        if (pG->rank >= 7) {
            wk->field_0x8 = 23;
        }
        if (pG->rank >= 10) {
            wk->field_0x8 = 20;
        }
        em->field_0x188 = 0.0f;
        em->be_flag |= 2;
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x12, 0, 0, em, NULL);
        wk->field_0x10 = Rnd() & 1;
        if (pG->rank < 4) {
            wk->field_0x10 = 0;
        }
        em->r_no[2]++;
    case 1:
        em->field_0x188 += 0.1f;
        if (em->field_0x188 > 1.0f) {
            em->field_0x188 = 1.0f;
        }
        if (em->motion.field_0xcc & 4) {
            PSVECScale(&wk->field_0x20, &v, 0.1f);
            PSVECAdd(&em->pos, &v, &em->pos);
            PSVECSubtract(&wk->field_0x20, &v, &wk->field_0x20);
        }
        if (em->motion.field_0xcc & 2) {
            if (wk->point->field_0x16 == 0) {
                wk->point->field_0x16 = 1;
                wk->field_0x818 = wk->point->field_0x17;
                EstSet(NULL, 0xFFFFFFFF, &wk->point->pos, NULL, 1, 0, 0, 0, NULL, NULL);
            }
        }
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (wk->field_0xbad || (Rnd() & 1)) {
                if (Em32PointCk_01(em)) {
                    break;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 0x19;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->field_0x4) {
            wk->field_0x4--;
        } else if (wk->field_0x8 && wk->field_0xbad == 0 && em->pl_dist < 16000000.0f) {
            wk->field_0x8--;
            switch (wk->field_0x10) {
            case 0:
            default:
                ActBtn.set((ACTION_TYPE)0x13, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid2, em, 1, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x13, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid2, em, 1, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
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
        EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x14, 0, wk->field_0xbab, em, NULL);
        SndStop(wk->voice_id, 0);
        wk->field_0xba8 = 2;
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
        wk->field_0x14 = SndCall(8, 0x15, &em->pos, em->id, 0, em);
        wk->field_0x10 = 0;
        wk->field_0x4 = 125;
        wk->field_0x8 = 0;
        em->r_no[2]++;
    case 1:
        EmCatchMotionMove(em, 1.0f, 1.0f);
        if (wk->field_0x4) {
            wk->field_0x4--;
            LifeDownSet2(pPL, 20, 0, 1);
            PlGachaMove();
            if (pG->pl_life > 1 && PlGachaGet() >= 31) {
                em->r_no[2]++;
                break;
            }
            if (wk->field_0x8) {
                wk->field_0x8--;
            } else {
                wk->field_0x8 = 4;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 7, 0, 0, em, NULL);
            }
        }
        if (em->motion.field_0xcc & 1) {
            pG->pl_life = 0;
            VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
        }
        if (em->motion.field_0xd4 > 14.0f - 0.3f && em->motion.field_0xd4 < 14.0f + 0.3f) {
            wk->field_0x10 = SndCall(8, 0xE, &em->pos, em->id, 0, em);
        }
        if (em->motion.field_0xd4 > 18.0f - 0.3f && em->motion.field_0xd4 < 18.0f + 0.3f) {
            SndCall(8, 0x12, &pPL->pos, em->id, 0, pPL);
        }
        if (em->motion.field_0xd4 > 189.0f - 0.3f && em->motion.field_0xd4 < 189.0f + 0.3f) {
            em->be_flag &= ~2;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 41), EmMotion(em, 42), 0, 1, 0);
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, 58.78f, 0.0f, -468.21f, Em32PlCatch_01);
        pPL->r_no[2] = 2;
        EffectEspDelete(0, wk->field_0xbab, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbab, em);
        EffectEfmDelete(0, wk->field_0xbab, em);
        wk->field_0x4 = 15;
        em->r_no[2]++;
    case 3:
        if (wk->field_0x4) {
            wk->field_0x4--;
            EmCatchMotionMove(em, 1.0f, 1.0f);
        } else if (MotionMove(em, NULL)) {
            em->atari_info.on();
            if (wk->field_0xbad || (Rnd() & 1)) {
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
        if (em->motion.field_0xcc & 1) {
            SndStop(wk->field_0x10, 0);
            SndStop(wk->field_0x14, 0);
        }
        break;
    }
    em->field_0x460 = em->pos;
}

static void Em32PlCatch_01(cPlayer* pl)
{
    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 135), NULL, 0, 0x201, 0);
        pl->atari_info.off();
        pl->r_no[2]++;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pl->motion.field_0xd4 > 260.0f - 0.3f && pl->motion.field_0xd4 < 260.0f + 0.3f) {
            SndCall(5, 5, &pl->pos, 0, 0, pl);
        }
        break;
    case 2:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 136), NULL, 0, 0x201, 0);
        EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x28, 0, 0, pl, NULL);
        pl->field_0x4d0 = 15;
        pl->r_no[2]++;
    case 3:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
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
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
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
        wk->field_0x4 = 15;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        if (wk->field_0x4) {
            wk->field_0x4--;
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->field_0xbad == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->field_0xbad) {
                wk->field_0xb84 = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 0xA;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0x7c4 < RAD(45.0f) && em->pl_dist < 9000000.0f) {
                em->r_no[0] = 1;
                em->r_no[1] = 0x1C;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                if (wk->field_0x7d0.y > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->field_0xbaf == 2) {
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
    if (em->motion.field_0xcc & 1) {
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
        PSMTXMultVec(p->field_0x10, &v, &v);
        Em32AtkHitCk(em, 6, &v, &p->field_0xa0);
        p = em->getPartsPtr(0x5D);
        v.x = 0.0f;
        v.y = 500.0f;
        v.z = 0.0f;
        PSMTXMultVec(p->field_0x10, &v, &v);
        Em32AtkHitCk(em, 6, &v, &p->field_0xa0);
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
    if (em->motion.field_0xcc & 1) {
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
        if (wk->field_0xbad) {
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
        wk->field_0x8 = 30;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            GameAddPoint(LVADD_11);
            if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                break;
            }
            if ((wk->field_0xbad || Rnd() % 10 >= 5) && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (em->pl_dist < 25000000.0f && pG->rank < 10) {
                wk->field_0xb84 = 60;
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
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xE, 0, wk->field_0xbab, em, NULL);
        SndStop(wk->voice_id, 0);
        wk->field_0xba8 = 2;
        SndCall(8, 0xD, &em->pos, em->id, 0, em);
        wk->field_0x14 = SndCall(8, 0x1C, &em->pos, em->id, 0, em);
        wk->field_0x10 = 0;
        wk->field_0x4 = 0;
        wk->field_0x8 = 0;
        em->r_no[2]++;
    case 1:
        EmCatchMotionMove(em, 1.0f, 1.0f);
        if (em->motion.field_0xcc & 1) {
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
        if (em->motion.field_0xcc & 2) {
            wk->field_0x10 = SndCall(8, 0xE, &em->pos, em->id, 0, em);
        }
        if (Em32PlHideCk(em)) {
            SndStop(wk->field_0x10, 0);
            SndStop(wk->field_0x14, 0);
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 167), EmMotion(em, 168), 0, 1, 0);
        if (wk->field_0xb48) {
            wk->field_0xb48->be_flag &= ~2;
        }
        if (wk->field_0xb4c) {
            wk->field_0xb4c->be_flag &= ~2;
        }
        PlSetFace(1);
        EmCatchPLSet(em, PI, 1, -127.95f, 0.0f, -2747.37f, Em32PlCatch_02);
        pPL->r_no[2] = 2;
        EffectEspDelete(0, wk->field_0xbab, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbab, em);
        EffectEfmDelete(0, wk->field_0xbab, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x13, 0, 0, em, NULL);
        SndCall(8, 0xF, &em->pos, em->id, 0, em);
        wk->field_0x4 = 15;
        em->r_no[2]++;
    case 3:
        if (wk->field_0x4) {
            wk->field_0x4--;
            EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            em->atari_info.on();
            if (MotionMove(em, NULL)) {
                if ((wk->flag & 0x1000) && Em32NextAct(em)) {
                    break;
                }
                if (wk->field_0xbaf == 0 && Rnd() % 10 >= 8 && Em32PointCk_00(em)) {
                    break;
                }
                if (Rnd() % 10 >= 5 && em->pl_dist < 16000000.0f && Em32NextAct(em)) {
                    break;
                }
                if (wk->field_0x7d0.y > RAD(75.0f)) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xC;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    wk->field_0xb84 = 60;
                    em->r_no[0] = 1;
                    em->r_no[1] = 0xD;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
        }
        if (em->motion.field_0xcc & 1) {
            SndStop(wk->field_0x10, 0);
            SndStop(wk->field_0x14, 0);
        }
        break;
    }
    em->field_0x460 = em->pos;
}

static void Em32PlCatch_02(cPlayer* pl)
{
    EM32_WORK* wk = &((cEm32*)pl->field_0x490)->wk;

    STA_ON(STATUS_FLAG_30);
    pl->dmg_info.set(0, 10);
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 159), NULL, 0, 1, 0);
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pSys->field_0x09) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2C, 0, wk->field_0xbab, pl->field_0x490, NULL);
        } else {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2D, 0, wk->field_0xbab, pl->field_0x490, NULL);
        }
        pl->r_no[2]++;
        break;
    case 1:
        EmCatchMotionMove(pl, 1.0f, 1.0f);
        if (pl->motion.field_0xd4 > 110.0f - 0.3f && pl->motion.field_0xd4 < 110.0f + 0.3f) {
            if (pSys->field_0x09) {
                Em32PlDieEffSet((cEm32*)pl->field_0x490);
                pl->be_flag &= ~2;
            }
        }
        if (*(u16*)pPL->field_0x490->r_no != 0x1E01) {
            EffectEspDelete(0, wk->field_0xbab, pl->field_0x490, NULL);
            EffectEspgenDelete(0, wk->field_0xbab, pl->field_0x490);
            EffectEfmDelete(0, wk->field_0xbab, pl->field_0x490);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    case 2:
        pl->be_flag |= 2;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 160), NULL, 0, 1, 0);
        pl->field_0x958->setTrans(false, 0);
        wk->field_0xb50 = (cObjWep*)ObjMgr.create(11);
        if (wk->field_0xb50) {
            wk->field_0xb50->modelInit(DataAdr(pl->field_0x480, 172), DataAdr(pl->field_0x480, 171));
            wk->field_0xb50->atari_info.flag &= ~0x300;
            wk->field_0xb50->parts->parent = pPL->getPartsPtr(10);
            wk->field_0xb50->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
            wk->field_0xb50->field_0x410 = pPL;
            wk->field_0xb50->getPartsPtr(1)->ang.y = PI;
        }
        pl->field_0x4d0 = 15;
        pl->r_no[2]++;
    case 3:
        if (pl->field_0x4d0) {
            pl->field_0x4d0--;
            EmCatchMotionMove(pl, 1.0f, 1.0f);
        } else if (MotionMove(pl, NULL)) {
            if (wk->field_0xb50) {
                ObjMgr.destroy(wk->field_0xb50);
                wk->field_0xb50 = NULL;
            }
            pl->field_0x958->setTrans(true, 0);
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->field_0x460 = pl->pos;
    pl->field_0x480 = pl->field_0x484;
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
        wk->field_0x4 = 30;
        wk->field_0x8 = (u8)(Rnd() % 90) + 90;
        wk->field_0xc = 20;
        if (pG->rank < 4) {
            wk->field_0xc = 25;
        }
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1A, 0, 0, em, NULL);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        } else if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            em->atari_info.off();
        }
        break;
    case 2:
        em->atari_info.off();
        wk->field_0xbad = 0;
        wk->field_0xbae = 0;
        wk->field_0x10 = Rnd() & 1;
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
        if (wk->field_0xbae == 0) {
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
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            em->r_no[2]++;
        }
        if (wk->field_0x8 < wk->field_0xc && wk->field_0xbad == 0 && wk->field_0xbae == 0) {
            switch (wk->field_0x10) {
            case 0:
            default:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid3, em, 3, (ActionButton::DISP_FLAG)3, (ACTION_FUNC_TYPE)0, NULL);
                break;
            case 1:
                ActBtn.set((ACTION_TYPE)0x25, (SCE_PRIORITY)0xB, (void*)Em32ActAvoid3, em, 3, (ActionButton::DISP_FLAG)4, (ACTION_FUNC_TYPE)0, NULL);
                break;
            }
        }
        break;
    case 4:
        if (wk->field_0xbae == 0) {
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
        wk->field_0x4 = 5;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 5:
        wk->flag |= 0x8000;
        if (MotionMove(em, NULL)) {
            if (Rnd() % 10 >= 5) {
                wk->field_0x8 = (u8)(Rnd() % 60) + 20;
                em->r_no[2] = 2;
            } else {
                em->r_no[2]++;
            }
        } else if (em->motion.field_0xcc & 1) {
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
        wk->field_0x4 = 30;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0xD;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else if (wk->field_0x4) {
            wk->field_0x4--;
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
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x24, 0, wk->field_0xbab, em, NULL);
        wk->field_0x4 = 15;
        wk->field_0xbad = 0;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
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
    if (em->motion.field_0xcc & 1) {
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
        PSMTXMultVec(p->field_0x10, &v, &v);
        Em32AtkHitCk(em, 4, &v, &p->field_0xa0);
        p = em->getPartsPtr(0x5D);
        v.x = 0.0f;
        v.y = 500.0f;
        v.z = 0.0f;
        PSMTXMultVec(p->field_0x10, &v, &v);
        Em32AtkHitCk(em, 4, &v, &p->field_0xa0);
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
        wk->field_0xba8 = 2;
        switch (wk->field_0xbaf) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 37), EmMotion(em, 38), 3, 1, 0);
            SndCall(8, 0x20, &em->pos, em->id, 0, em);
            if (em->dmg_info.kind != 0x17) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1D, 0, 0, em, NULL);
            }
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 105), EmMotion(em, 106), 3, 1, 0);
            SndCall(8, 0x20, &em->pos, em->id, 0, em);
            if (em->dmg_info.kind != 0x17) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x1F, 0, 0, em, NULL);
            }
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 107), EmMotion(em, 108), 3, 1, 0);
            SndCall(8, 0x20, &em->pos, em->id, 0, em);
            if (em->dmg_info.kind != 0x17) {
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x20, 0, 0, em, NULL);
            }
            break;
        }
        EffectEspDelete(0, wk->field_0xbac, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbac, em);
        EffectEfmDelete(0, wk->field_0xbac, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 8, 0, 0, em, NULL);
        wk->field_0xb94 = 450;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (em->pl_dist < 25000000.0f && Em32NextAct(em)) {
                break;
            }
            if (wk->field_0x7d0.y > RAD(75.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 0xC;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->field_0xbaf == 2) {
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
        if (em->motion.field_0xcc & 4) {
            if (em->hp <= 1 && em->pos.x <= 25338.0f && Em32PointCk_00(em)) {
                break;
            }
            if (wk->field_0xbaf == 2) {
                if (Rnd() % 10 >= 5) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 0x1F;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else if (wk->field_0x7d0.y < RAD(30.0f)) {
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
        EffectEspDelete(0, wk->field_0xbac, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbac, em);
        EffectEfmDelete(0, wk->field_0xbac, em);
        EffectEspDelete(0, wk->field_0xbaa, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbaa, em);
        EffectEfmDelete(0, wk->field_0xbaa, em);
        EffectEspDelete(0, wk->field_0xbab, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbab, em);
        EffectEfmDelete(0, wk->field_0xbab, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x27, 1, wk->field_0xbab, em, NULL);
        em->clearStatus(EM_STATUS_5);
        wk->field_0xb58 = 1.0f;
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
        wk->field_0x4 = 30;
        wk->field_0x8 = 150;
        wk->flag |= 0x20;
        wk->field_0xb58 = 1.0f;
        SndCall(8, 0x38, &em->pos, em->id, 0, em);
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x2B, 1, wk->field_0xbab, em, NULL);
        em->r_no[2]++;
    case 3:
        if (wk->field_0x4) {
            wk->field_0x4--;
        } else {
            wk->field_0xb58 -= 0.003f;
            if (wk->field_0xb58 < 0.1f) {
                wk->field_0xb58 = 0.1f;
            }
            em->pos.y -= 6.0f;
        }
        TransMatrix(em->field_0x10, em->pos);
        if (wk->field_0x8) {
            wk->field_0x8--;
        } else {
            em->field_0x188 -= 0.1f;
            if (em->field_0x188 <= 0.0f) {
                em->field_0x188 = 0.0f;
                em->be_flag &= ~2;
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
    RouteCkPosToPos(&pos, &pPL->pos, &wk->field_0x7e0);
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
    wk->pl_ang = Muku(&pos, &wk->field_0x7e0, em->ang.y, PI);
    wk->field_0x7c4 = ABSF(wk->pl_ang);
    if (em->r_no[0] == 0) {
        wk->pl_ang = 0.0f;
        wk->field_0x7c4 = 0.0f;
        em->pl_dist = 1.0e16f;
    }
    wk->field_0x800 = wk->field_0x7e0;
    wk->field_0x7d0.x = wk->pl_ang;
    wk->field_0x7d0.y = wk->field_0x7c4;
    wk->field_0x7d0.z = em->pl_dist;
    wk->field_0x810 = pPL;
    wk->flag &= ~0x4;
}

static void Em32NeckMove(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* pl_neck;
    cParts* neck;
    Vec pos;

    if (wk->field_0xbaf == 2) {
        em->wk.flag &= ~0x10;
    }
    em->getPartsPtr(4);
    pl_neck = pPL->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 0.0f;
    PSMTXMultVec(pl_neck->field_0x10, &pos, &pos);
    if (wk->flag & 0x10) {
        float ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f));
        wk->field_0xb54 = wk->field_0xb54 * 0.9f + ang * 0.1f;
    } else {
        wk->field_0xb54 *= 0.9f;
    }
    neck = em->getPartsPtr(3);
    neck->field_0x114 |= 0x40000000;
    neck->field_0x1b0.x = 0.0f;
    neck->field_0x1b0.y = wk->field_0xb54;
    neck->field_0x1b0.z = 0.0f;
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

    if (wk->field_0xbaf == 2 && !(wk->flag & 0x8000)) {
        PenClothMove2(em, &wk->cloth);
        src = em->getPartsPtr(0x16);
        dst = em->getPartsPtr(0x51);
        PSMTXCopy(src->field_0x10, dst->field_0x10);
        src = em->getPartsPtr(0x17);
        dst = em->getPartsPtr(0x52);
        PSMTXCopy(src->field_0x10, dst->field_0x10);
    }
}

static void Em32TurnMotionSet(cEm32* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM32_WORK* wk = &em->wk;
    float rate = fabsf(wk->field_0x9b8);
    void* mot;
    void* seq;
    MOTION_INFO* info;

    MotionSetCore(em, &em->motion, mot0, mot3, wk->field_0x9bc, flag, wk->field_0x9c0);
    if (wk->field_0x9b8 > 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->field_0x9bc, flag, wk->field_0x9c0);
    em->field_0x310 = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->field_0x9bc) {
        wk->field_0x9bc--;
    }
    wk->field_0x9c0++;
    if (wk->field_0x9c0 >= em->motion.field_0xdc) {
        wk->field_0x9c0 = 0;
    }
}

static void Em32PartsHitCk(cEm32* em, u32 no, int parts)
{
    cParts* p = em->getPartsPtr(parts);

    Em32AtkHitCk(em, no, &p->world, &p->field_0xa0);
}

static bool Em32AtkHitCk(cEm32* em, u32 no, Vec* pos, Vec* old)
{
    EM32_WORK* wk = &em->wk;
    int hit;
    Vec dm_pos;
    Vec ang;

    if (wk->field_0xbad == 0) {
        hit = EmAtkHitCk(&Em32_atk[no], pos, old, 0);
        if (hit) {
            if (hit & 1) {
                wk->field_0xbad = 1;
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
                        if (pSys->field_0x09) {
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
                wk->field_0xbad = 1;
            }
            QuakeExec(0, 0, 5, 22.0f, 2);
            VibSetData(DataAdr(pG->field_0x50, 7), 7, 1);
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
    if (wk->field_0xbaf == 2) {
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
        wk->field_0x980 = p->pos;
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
    if (wk->field_0xbaf == 2) {
        return false;
    }
    found = 0;
    min = 169000000.0f;
    ang = em->ang.y;
    if (wk->flag & 0x1000) {
        ang = GetXZAngle(&em->pos, &wk->field_0x9a0);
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
        wk->field_0x980 = p->pos;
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
    if (wk->field_0xbaf == 2) {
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
    PSMTXMultVec(em->field_0x10, &pos, &pos);
    PSMTXMultVec(em->field_0x10, &to, &to);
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
        wk->field_0x980 = p->pos;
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
    if (wk->field_0xbaf == 2) {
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
    if (wk->field_0xbaf == 2) {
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
        if (p->field_0x16 != 1) {
            continue;
        }
        PSMTXRotRad(mat, 'y', p->ang);
        TransMatrix(mat, p->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        PSMTXMultVec(mat, &pos, &pos);
        if (SQ_DIST_XZ(&wk->field_0x820, &pos) > 1000000.0f) {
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
    if (wk->field_0xbaf == 2) {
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
    if (wk->field_0xbaf == 2) {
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
    if (wk->field_0xbaf != 0) {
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
        if (SQ_DIST_XZ(&wk->field_0x820, &p->pos) > 25000000.0f) {
            continue;
        }
        ang = GetXZAngle(&p->pos, &wk->field_0x820);
        PSMTXRotRad(mat, 'y', ang);
        TransMatrix(mat, p->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 2000.0f;
        PSMTXMultVec(mat, &pos, &pos);
        if (SQ_DIST_XZ(&wk->field_0x820, &pos) > 250000.0f) {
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
    bool off = pSys->field_0x09 == 0;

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

    if (pSys->field_0x09 == 0) {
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
    PSMTXMultVec(pPL->field_0x10, &pos, &pos);
    spd.x = 0.0f;
    spd.y = 80.0f;
    spd.z = 0.0f;
    if (pG->field_0x7eea == 2) {
        tpl = DataAdr(pG->field_0x58, 13);
    } else if (pG->field_0x7eea == 0 && pG->field_0x7eed == 2) {
        tpl = DataAdr(pG->field_0x58, 137);
    } else {
        tpl = DataAdr(pG->field_0x58, 7);
    }
    obj = SetObj01(DataAdr(pG->field_0x58, 12), tpl, &pos, &ang, &spd, 15.0f, 150.0f, 1000, 0x11);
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
        if (wk->field_0xbaf != 2) {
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
    wk->field_0x9b4 = no;
    em->field_0x188 = 1.0f;
    em->be_flag |= 2;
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
        wk->field_0xbaf = 1;
        em->hp = em->max_hp;
        em->atari_info.off();
        r_no[0] = 1;
        r_no[1] = 4;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 4:
        wk->field_0xbaf = 1;
        em->hp = em->max_hp;
        em->atari_info.off();
        em->field_0x4ac &= ~1;
        wk->flag |= 0x100000;
        r_no[0] = 1;
        r_no[1] = 5;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 5:
        wk->field_0xbaf = 1;
        em->hp = em->max_hp;
        em->atari_info.off();
        em->field_0x4ac &= ~1;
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
        em->field_0x4ac &= ~1;
        em->r_no[0] = 1;
        em->r_no[1] = 0xD;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    case 7:
        wk->field_0xbaf = 1;
        wk->field_0xb84 = 10;
        EffectEspDelete(0, wk->field_0xbab, em, NULL);
        EffectEspgenDelete(0, wk->field_0xbab, em);
        EffectEfmDelete(0, wk->field_0xbab, em);
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 1;
        break;
    }
}

int cEm32::getBreakNo()
{
    return wk.field_0x818;
}

int cEm32::getBreakNo2()
{
    return wk.field_0x819;
}

static void Em32PlPosCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* p = pPL->getPartsPtr(0);
    Vec move;

    PSVECSubtract(&p->world, &p->field_0xb0, &move);
    PSVECScale(&move, &move, 18.0f);
    PSVECAdd(&pPL->pos, &move, &wk->field_0x820);
    wk->field_0x830 = Muku(&em->pos, &wk->field_0x820, em->ang.y, PI);
    wk->field_0x834 = ABSF(wk->field_0x830);
    wk->pl_ang = ABSF(wk->field_0x830);
    wk->field_0x838 = SQ_DIST_XZ(&em->pos, &wk->field_0x820);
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

    wk->field_0x980 = pPL->pos;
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
            dist = SQ_DIST_XZ(&wk->field_0x9a0, &p->pos);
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
        wk->field_0x980 = p->pos;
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
            dist = SQ_DIST_XZ(&wk->field_0x9a0, &p->pos);
        } else {
            dist = SQ_DIST_XZ(&pPL->pos, &p->pos);
        }
        if (dist > min) {
            continue;
        }
        min = dist;
        wk->field_0x980 = p->pos;
    }
}

static int Em32GetDamage(cEm32* em)
{
    u32 level = 0;
    int damage;

    if (em->dmg_info.yarare->field_0x30 < 16000000.0f) {
        level = 1;
    }
    damage = 20;
    if (em->dmg_info.kind < 0x31) {
        damage = GetWepDmVal(em, em->dmg_info.kind, level);
        switch (em->dmg_info.kind) {
        case 5:
        case 6:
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
        PSMTXMultVec(em->field_0x10, &p0, &p0);
        PSMTXMultVec(em->field_0x10, &p1, &p1);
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
        PSMTXMultVec(em->field_0x10, &p0, &p0);
        PSMTXMultVec(em->field_0x10, &p1, &p1);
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

    if (em->dmg_info.yarare->field_0x30 < 36000000.0f) {
        near_hit = 1;
    }
    switch (em->dmg_info.kind) {
    case 0:
        break;
    case 11:
    case 12:
    case 27:
    case 29:
    case 39:
        EmDmBloodSet2(em, 0x2A, 2, 0, 0, 0);
        break;
    case 7:
    case 8:
    case 33:
        if (near_hit) {
            EmDmBloodSet2(em, 0x2A, 3, 0, 0, 0);
            break;
        }
    case 1:
    case 2:
    case 3:
    case 4:
    case 14:
    case 16:
    case 17:
    case 38:
    case 43:
        EmDmBloodSet2(em, 0x2A, 1, 0, 0, 0);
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
        EmDmBloodSet2(em, 0x2A, 3, 0, 0, 0);
        break;
    }
}

static void Em32ModelSet(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cModelInfo* info;
    cObj* obj;

    switch (pG->field_0x7eeb) {
    case 0:
    default:
        wk->field_0xb48 = (cObj00*)SetObj00(DataAdr(em->field_0x480, 149), DataAdr(pG->field_0x58, 5), &pPL->pos, &pPL->ang);
        if (wk->field_0xb48) {
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 150), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 151), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 152), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 153), DataAdr(pG->field_0x58, 17));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 154), DataAdr(pG->field_0x58, 17));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            wk->field_0xb48->be_flag &= ~2;
            wk->field_0xb48->light_info.flag = 1;
        }
        obj = SetObj00(DataAdr(em->field_0x480, 155), DataAdr(pG->field_0x58, 5), &pPL->pos, &pPL->ang);
        break;
    case 2:
        wk->field_0xb48 = (cObj00*)SetObj00(DataAdr(em->field_0x480, 174), DataAdr(pG->field_0x58, 5), &pPL->pos, &pPL->ang);
        if (wk->field_0xb48) {
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 150), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 151), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 152), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 153), DataAdr(pG->field_0x58, 17));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 154), DataAdr(pG->field_0x58, 17));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            wk->field_0xb48->be_flag &= ~2;
            wk->field_0xb48->light_info.flag = 1;
        }
        obj = SetObj00(DataAdr(em->field_0x480, 175), DataAdr(pG->field_0x58, 5), &pPL->pos, &pPL->ang);
        break;
    case 3:
        wk->field_0xb48 = (cObj00*)SetObj00(DataAdr(em->field_0x480, 176), DataAdr(pG->field_0x58, 5), &pPL->pos, &pPL->ang);
        if (wk->field_0xb48) {
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 150), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 151), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 152), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 153), DataAdr(pG->field_0x58, 17));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 154), DataAdr(pG->field_0x58, 17));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            wk->field_0xb48->be_flag &= ~2;
            wk->field_0xb48->light_info.flag = 1;
        }
        obj = SetObj00(DataAdr(em->field_0x480, 177), DataAdr(pG->field_0x58, 5), &pPL->pos, &pPL->ang);
        break;
    case 4:
        wk->field_0xb48 = (cObj00*)SetObj00(DataAdr(em->field_0x480, 178), DataAdr(pG->field_0x58, 5), &pPL->pos, &pPL->ang);
        if (wk->field_0xb48) {
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 179), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 180), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 181), DataAdr(pG->field_0x58, 7));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 153), DataAdr(pG->field_0x58, 17));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            info = ModInfoMgr.create(DataAdr(em->field_0x480, 154), DataAdr(pG->field_0x58, 17));
            if (info) {
                wk->field_0xb48->addModel(info);
            }
            wk->field_0xb48->be_flag &= ~2;
            wk->field_0xb48->light_info.flag = 1;
        }
        obj = SetObj00(DataAdr(em->field_0x480, 182), DataAdr(pG->field_0x58, 5), &pPL->pos, &pPL->ang);
        break;
    }
    wk->field_0xb4c = (cObj00*)obj;
    if (wk->field_0xb4c) {
        wk->field_0xb4c->be_flag &= ~2;
        wk->field_0xb4c->light_info.flag = 1;
    }
    if (wk->field_0xb48) {
        wk->field_0xb48->motion.field_0xe4 = &wk->attach_camera;
    }
}

static void Em32PlDieSet(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    cParts* p;

    SetPlDamage(em, Em32PlDamage_00);
    pG->pl_life = 0;
    pPL->be_flag &= ~2;
    pPL->ang.y = GetXZAngle(&em->pos, &pPL->pos);
    if (wk->field_0xb48) {
        wk->field_0xb48->setScrAtari(300.0f);
        wk->field_0xb48->be_flag |= 2;
        wk->field_0xb48->pos = pPL->pos;
        wk->field_0xb48->old_pos = pPL->pos;
        wk->field_0xb48->ang = pPL->ang;
        MotSetObj00(wk->field_0xb48, DataAdr(em->field_0x480, 156), 1, 0);
        MotionMove(wk->field_0xb48, NULL);
        wk->field_0xb48->partsWorldCalc();
        for (p = wk->field_0xb48->parts; p; p = p->next_parts) {
            p->field_0xa0 = p->world;
            p->field_0xb0 = p->field_0xa0;
        }
        EstSet(wk->field_0xb48, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x10, 0, 0, wk->field_0xb48, NULL);
    }
    if (wk->field_0xb4c) {
        wk->field_0xb4c->setScrAtari(300.0f);
        wk->field_0xb4c->be_flag |= 2;
        wk->field_0xb4c->pos = pPL->pos;
        wk->field_0xb4c->old_pos = pPL->pos;
        wk->field_0xb4c->ang = pPL->ang;
        MotSetObj00(wk->field_0xb4c, DataAdr(em->field_0x480, 157), 1, 0);
        MotionMove(wk->field_0xb4c, NULL);
        wk->field_0xb4c->partsWorldCalc();
        for (p = wk->field_0xb4c->parts; p; p = p->next_parts) {
            p->field_0xa0 = p->world;
            p->field_0xb0 = p->field_0xa0;
        }
        EstSet(wk->field_0xb48, 0xFFFFFFFF, NULL, NULL, 0x2A, 0x11, 0, 0, wk->field_0xb48, NULL);
    }
    VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
}

static void Em32PlDieEffSet(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (wk->field_0xb48) {
        wk->field_0xb48->be_flag |= 2;
        wk->field_0xb48->pos = pPL->pos;
        wk->field_0xb48->ang = pPL->ang;
        MotSetObj00(wk->field_0xb48, DataAdr(em->field_0x480, 161), 1, 0);
    }
    if (wk->field_0xb4c) {
        wk->field_0xb4c->be_flag |= 2;
        wk->field_0xb4c->pos = pPL->pos;
        wk->field_0xb4c->ang = pPL->ang;
        MotSetObj00(wk->field_0xb4c, DataAdr(em->field_0x480, 162), 1, 0);
        EstSet(wk->field_0xb4c, 0xFFFFFFFF, NULL, NULL, 0x2A, 0xF, 0, wk->field_0xbab, em, NULL);
    }
    VibSetData(DataAdr(pG->field_0x50, 7), 11, 1);
}

static void Em32PlDamage_00(cPlayer* pl)
{
    pl->field_0x480 = pl->field_0x490->field_0x480;
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 158), NULL, 3, 0x101, 0);
        pl->atari_info.off();
        pl->r_no[2]++;
    case 1:
        MotionMove(pl, NULL);
        break;
    }
    pl->field_0x480 = pl->field_0x484;
}

static void Em32RackBreak(cEm32* em)
{
    Vec pos;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 2000.0f;
    PSMTXMultVec(em->field_0x10, &pos, &pos);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmRack* rack = (cEmRack*)EmMgr.fastAt(i);
        if (!rack->isAlive()) {
            continue;
        }
        if (rack->id != 0x55) {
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
        wk->yarare[27].field_0x2c |= 1;
        em->yarare.field_0x2c &= ~0x40;
        for (i = 0; i < 30; i++) {
            wk->yarare[i].field_0x2c &= ~0x40;
        }
    } else {
        wk->yarare[27].field_0x2c |= 1;
        em->yarare.field_0x2c |= 0x40;
        for (i = 0; i < 30; i++) {
            wk->yarare[i].field_0x2c |= 0x40;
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

    PSMTXInverse(em->field_0x10, inv);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmBarred* barred = (cEmBarred*)EmMgr.fastAt(i);
        if (!barred->isAlive()) {
            continue;
        }
        if (barred->id != 0x5E) {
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

    if (wk->field_0xb3c && !(wk->flag & 0x4000)) {
        MotionMoveCore(em, wk->field_0xb3c, NULL);
        MotionSequenceCtrl(wk->field_0xb3c);
    }
}

static void Em32StepSe(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    if (wk->field_0xba8) {
        wk->field_0xba8--;
        return;
    }
    wk->field_0xba8 = 59;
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
        wk->field_0xba8 = 2;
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
        sca.y = wk->field_0xb58;
        sca.z = 1.0f;
        ScaleMatrix(mat, sca);
        for (cParts* p = em->parts; p; p = p->next_parts) {
            PSMTXConcat(mat, p->field_0x10, p->field_0x10);
            p->field_0x10[3][0] = p->world.x;
            p->field_0x10[3][1] = p->world.y;
            p->field_0x10[3][2] = p->world.z;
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
