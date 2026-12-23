/* The living armour, a parasite in it: some stand at the wall and strike when the player goes past. */
#include "global.h"
#include "vu0math.h"
#include "em3c.h"
#include "act_btn.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_door.h"
#include "espgen.h"
#include "est.h"
#include "game.h"
#include "new.h"
#include "sub.h"
#include "light.h"
#include "pad.h"
#include "obj16.h"
#include "pl_sub.h"
#include "player.h"
#include "pl_npc.h"
#include "ps2snd.h"
#include "rnd.h"
#include "route.h"

/* The functions of this file in their order; Em3c_R1_0B = the state r_no[1] 0x0B. */
void Em3cInit(cEm* em);
static void Em3cDamageCk(cEm3c* em);
static void Em3c_R0_Init(cEm3c* em);
static void Em3c_R0_Move(cEm3c* em);
static void Em3c_R1_00(cEm3c* em);
static void Em3c_R1_01(cEm3c* em);
static void Em3cPlWait(cPlayer* pl);
static void Em3cActAvoid(cEm* e);
static void Em3cPlAvoid(cPlayer* pl);
static void Em3cSubWait();
static void Em3cSubAvoid();
static void Em3c_R1_02(cEm3c* em);
static void Em3c_R1_03(cEm3c* em);
static void Em3c_R1_04(cEm3c* em);
static void Em3c_R1_05(cEm3c* em);
static void Em3c_R1_06(cEm3c* em);
static void Em3c_R1_07(cEm3c* em);
static void Em3cPlDamage_00(cPlayer* pl);
static void Em3c_R0_Damage(cEm3c* em);
static void Em3c_R1_Dm_00(cEm3c* em);
static void Em3c_R1_Dm_01(cEm3c* em);
static void Em3c_R1_Dm_02(cEm3c* em);
static void Em3c_R0_Die(cEm3c* em);
static void Em3c_R1_Die_00(cEm3c* em);
static bool Em3cAtkHitCk2(cEm3c* em, tagVec* pos, u32 no);
static bool Em3cAtkHitCk(cEm3c* em, u32 no);
static void Em3cRouteCk(cEm3c* em);
static void Em3cModelSet(cEm3c* em);
static void Em3cPartsFallSet(cEm3c* em, s16 wait);
static void Em3cHeadFallSet(cEm3c* em);
static void Em3cPartsFallMove(cEm3c* em);
static int Em3cGetDamage(cEm3c* em);
static void Em3cParasiteSet(cEm3c* em);
static void Em3cFootSe(cEm3c* em);
static bool Em3cWaitCk(cEm3c* em);
static bool Em3cFindCk(cEm3c* em);
static void Em3cDoorCk(cEm3c* em);
static void Em3cNoSuspendSet(cEm3c* em, int on);

typedef void (*Em3cFunc)(cEm3c* em);

/* By r_no[0]. */
static Em3cFunc Em3c_R0_tbl[] = {
    Em3c_R0_Init, Em3c_R0_Move, Em3c_R0_Damage, Em3c_R0_Die,
};

/* By r_no[1]. */
static Em3cFunc Em3c_R1_tbl[] = {
    Em3c_R1_00, Em3c_R1_01, Em3c_R1_02, Em3c_R1_03, Em3c_R1_04, Em3c_R1_05, Em3c_R1_06, Em3c_R1_07,
};

static Em3cFunc Em3c_Dm_tbl[] = {
    Em3c_R1_Dm_00, Em3c_R1_Dm_01, Em3c_R1_Dm_02,
};

static Em3cFunc Em3c_Die_tbl[] = {
    Em3c_R1_Die_00,
};

/* How hard it hits: down, to the side, from its place at the wall. */
static ATK_INFO Em3c_atk[] = {
    { 400.0f, 8, 780, 0, 10 },
    { 400.0f, 8, 380, 0, 10 },
    { 1000.0f, 8, 780, 0, 10 },
};

/* The parts that fall down when it breaks, and how many frames later than the first. */
static u8 Em3c_fall_parts[] = {
    1, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 22, 23, 24, 27, 28, 29, 30,
};
static s16 Em3c_fall_wait[] = {
    3, 2, 6, 5, 4, 3, 2, 1, 6, 5, 4, 3, 2, 1, 4, 5, 6, 7, 4, 5, 6, 5, 5, 5, 4,
};

/* How far the five points of em3cPartsOffset are from each other. */
static float Em3c_fall_len[5][5][5] = { 0.0f };

/* The five points around a part that breaks off, by the kind of the part. */
Vec em3cPartsOffset[5][5] = {
    { { 0.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, -300.0f }, { 300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
    { { 0.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, -300.0f }, { 300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f }, { 0.0f, 600.0f, 0.0f } },
    { { 0.0f, 0.0f, 200.0f }, { 0.0f, 0.0f, -200.0f }, { 200.0f, 0.0f, 0.0f }, { -200.0f, 0.0f, 0.0f }, { 0.0f, -500.0f, 0.0f } },
    { { 0.0f, 0.0f, 200.0f }, { 0.0f, 0.0f, -200.0f }, { 200.0f, 0.0f, 0.0f }, { -200.0f, 0.0f, 0.0f }, { 0.0f, -600.0f, 0.0f } },
    { { 0.0f, 0.0f, 2000.0f }, { 0.0f, 0.0f, -500.0f }, { 200.0f, 0.0f, 0.0f }, { -200.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
};

extern "C" void _prolog()
{
    EmInitFunc = Em3cInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em3cInit(cEm* em)
{
    new (em) cEm3c;
}

void Em3cDamageCk(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    bool near;
    u32 part;
    int damage;

    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (em->dmg_info.kind == WEP_KICK || em->dmg_info.kind == WEP_GRE_FIRE || em->dmg_info.kind == WEP_EGG || em->dmg_info.kind == WEP_EGG_BROWN ||
        em->dmg_info.kind == WEP_EGG_GOLD) {
        return;
    }
    yarare = em->dmg_info.yarare;
    near = false;
    if (yarare->dist2 < 3.6e7f) {
        near = true;
    }
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == WEP_KNIFE) {
        em->dmg_info.time = 17;
    }
    wk->flag |= 0x80;
    part = 0;
    if (yarare->parts_no == 3) {
        part = 1;
    }
    if (yarare->parts_no == 5) {
        part = 2;
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_WESKER_RUGER:
    default:
        switch (part) {
        case 0:
        default:
            SndCall(8, 0xE, &em->pos, em->id, 0, em);
            EmDmBloodSet2(em, 0x31, 0, 0, 0, 0);
            break;
        case 1:
            SndCall(8, 0x38, &em->pos, em->id, 0, em);
            EmDmBloodSet2(em, 0x31, 0x14, 0, 0, 0);
            break;
        case 2:
            SndCall(8, 0xF, &em->pos, em->id, 0, em);
            EmDmBloodSet2(em, 0x31, 0, 0, 0, 0);
            break;
        }
        break;
    case WEP_LAUNCHER:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_HUNK_HAND_GRE:
    case WEP_KLAUSER_BLADE:
        switch (part) {
        case 0:
        default:
            SndCall(8, 0xE, &em->pos, em->id, 0, em);
            EmDmBloodSet2(em, 0x31, 1, 0, 0, 0);
            break;
        case 1:
            SndCall(8, 0x38, &em->pos, em->id, 0, em);
            EmDmBloodSet2(em, 0x31, 0x14, 0, 0, 0);
            break;
        case 2:
            SndCall(8, 0xF, &em->pos, em->id, 0, em);
            EmDmBloodSet2(em, 0x31, 1, 0, 0, 0);
            break;
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near) {
            switch (part) {
            case 0:
            default:
                SndCall(8, 0xE, &em->pos, em->id, 0, em);
                EmDmBloodSet2(em, 0x31, 1, 0, 0, 0);
                break;
            case 1:
                SndCall(8, 0x38, &em->pos, em->id, 0, em);
                EmDmBloodSet2(em, 0x31, 0x14, 0, 0, 0);
                break;
            case 2:
                SndCall(8, 0xF, &em->pos, em->id, 0, em);
                EmDmBloodSet2(em, 0x31, 1, 0, 0, 0);
                break;
            }
        } else {
            switch (part) {
            case 0:
            default:
                SndCall(8, 0xE, &em->pos, em->id, 0, em);
                EmDmBloodSet2(em, 0x31, 0, 0, 0, 0);
                break;
            case 1:
                SndCall(8, 0x38, &em->pos, em->id, 0, em);
                EmDmBloodSet2(em, 0x31, 0x14, 0, 0, 0);
                break;
            case 2:
                SndCall(8, 0xF, &em->pos, em->id, 0, em);
                EmDmBloodSet2(em, 0x31, 0, 0, 0, 0);
                break;
            }
        }
        break;
    case WEP_GRE_LIGHT:
    case WEP_KLAUSER_GRE_LIGHT:
    case WEP_LASER:
        break;
    }
    if (wk->flag & 0x400) {
        return;
    }
    damage = Em3cGetDamage(em);
    LifeDownSet(em, damage, 0);
    if (wk->parasite && em->dmg_info.kind == WEP_GRE_LIGHT) {
        em->hp = 0;
    }
    if (wk->parasite && em->dmg_info.kind == WEP_KLAUSER_GRE_LIGHT) {
        em->hp = 0;
    }
    if (wk->parasite && em->dmg_info.kind == WEP_LASER) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        if (wk->parasite) {
            SndCall(8, 0x3D, &em->pos, em->id, 0, em);
            switch (em->type) {
            case 0:
            case 1:
            default:
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0x15, 0, 0, em, NULL);
                break;
            case 2:
            case 3:
                EstSet(NULL, 0xFFFFFFFF, &wk->parasite->getPartsPtr(9)->world, NULL, 0x31, 0x26, 0, 0, NULL, NULL);
                break;
            }
        }
        EmSetDie(em);
        EmSetDieCnt(em);
        em->r_no[0] = 3;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x200) {
        return;
    }
    if (wk->flag & 0x100) {
        return;
    }
    if (yarare->parts_no == 5) {
        if (wk->parasite) {
            SndCall(8, 0x37, &em->pos, em->id, 0, em);
        }
        wk->head_life -= damage;
        wk->head_count--;
        if (wk->head_life <= 0) {
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
        if (wk->head_count <= 0 && !(wk->flag & 0x200)) {
            wk->head_count = (u8)(Rnd() % 3) + 1;
            em->r_no[0] = 2;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return;
    }
    if (em->hp < em->max_hp / 2 && !(wk->flag & 0x800)) {
        em->r_no[0] = 2;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_MINE:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_SPEAR:
    case WEP_HUNK_HAND_GRE:
    case WEP_WESKER_GOVERNMENT:
    case WEP_KLAUSER_BLADE:
    default:
        if (Rnd() & 3) {
            em->r_no[0] = 2;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (near && Rnd() % 10 > 4) {
            em->r_no[0] = 2;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

void cEm3c::move()
{
    cEm3c* em = this;
    EM3C_WORK* wk = &em->wk;
    cParts* parts;
    float dist;
    float dist2;

    if (em->r_no[0] != 0) {
        Em3cDamageCk(em);
    }
    wk->flag &= ~0x707;
    if (wk->field_0xa0) {
        wk->field_0xa0--;
    }
    if (wk->atk_wait) {
        wk->atk_wait--;
    }
    if (wk->run_wait) {
        wk->run_wait--;
    }
    if (pPL->dmg_info.isDamage() && wk->atk_wait < 5) {
        wk->atk_wait = 5;
    }
    Em3cRouteCk(em);
    Em3c_R0_tbl[em->r_no[0]](em);
    em->partsWorldCalc();
    dist = SQRTF(SQ_DIST_XZ(&em->old_pos, &em->pos));
    EmAtCheck(em);
    em->atari_info.move();
    SatMgr.check(em, 0);
    dist2 = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    if (dist2 < dist * 0.5f) {
        wk->stop_count++;
    } else {
        wk->stop_count = 0;
    }
    Em3cPartsFallMove(em);
    if (wk->head_wait) {
        wk->head_wait--;
        if (wk->head_wait == 0) {
            parts = em->getPartsPtr(3);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
            parts = em->getPartsPtr(4);
            parts->sca.x = 0.0f;
            parts->sca.y = 0.0f;
            parts->sca.z = 0.0f;
        }
    }
    Em3cFootSe(em);
    if (wk->parasite) {
        if (wk->se_wait) {
            wk->se_wait--;
        } else if (em->hp > 0) {
            wk->se_wait = 30;
            switch (em->type) {
            case 0:
            case 1:
            default:
                SndCall(8, 0x3A, &em->pos, em->id, 0, em);
                break;
            case 2:
            case 3:
                SndCall(8, 0x30, &em->pos, em->id, 0, em);
                break;
            }
        }
    }
    if (wk->parasite && wk->parasite->parts && wk->parasite->isAlive()) {
        Mtx mat;
        Vec pos;

        PSMTXInverse(em->getPartsPtr(2)->mat, mat);
        switch (em->type) {
        case 0:
        case 1:
        default:
            parts = wk->parasite->getPartsPtr(21);
            break;
        case 2:
        case 3:
            parts = wk->parasite->getPartsPtr(9);
            break;
        }
        PSMTXMultVec(mat, &parts->world, &pos);
        wk->yarare[10].pos = pos;
        wk->yarare[10].flag |= 1;
    } else {
        wk->yarare[10].flag &= ~1;
    }
}

void Em3c_R0_Init(cEm3c* em)
{
    em->route_ck = 1;
    EM3C_WORK* wk = &em->wk;

    Em3cModelSet(em);
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, -900.0f, 0.0f, 550.0f, 450.0f, 450.0f, 1800.0f, 1, 0x2000, 10);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 200.0f, 250.0f, 2, 1);
    YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 150.0f, 100.0f, 5, 1);
    YarareAdd(em, &wk->yarare[1], -300.0f, 0.0f, 0.0f, 120.0f, 300.0f, 8, 3);
    YarareAdd(em, &wk->yarare[2], -300.0f, 0.0f, 0.0f, 100.0f, 300.0f, 9, 3);
    YarareAdd(em, &wk->yarare[3], 0.0f, 0.0f, 0.0f, 120.0f, 300.0f, 14, 3);
    YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 100.0f, 300.0f, 15, 3);
    YarareAdd(em, &wk->yarare[5], 0.0f, -400.0f, 0.0f, 150.0f, 400.0f, 19, 1);
    YarareAdd(em, &wk->yarare[6], 0.0f, -400.0f, 0.0f, 130.0f, 400.0f, 20, 1);
    YarareAdd(em, &wk->yarare[7], 0.0f, -400.0f, 0.0f, 150.0f, 400.0f, 23, 1);
    YarareAdd(em, &wk->yarare[8], 0.0f, -400.0f, 0.0f, 130.0f, 400.0f, 24, 1);
    YarareAdd(em, &wk->yarare[9], 0.0f, 300.0f, 0.0f, 150.0f, 50.0f, 3, 0);
    YarareAdd(em, &wk->yarare[10], 0.0f, 0.0f, 0.0f, 300.0f, 0.0f, 3, 0);
    EspDataLoad(DataAdr(em->motion_data, 4), 0x31, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->head_wait = 0;
    wk->field_0xa0 = 0;
    wk->atk_wait = 0;
    wk->se_wait = 60;
    wk->run_wait = 300;
    wk->start_pos = em->pos;
    wk->start_ang = em->ang;
    wk->head_life = em->max_hp / 14 + (u8)(Rnd() % 25) + 1;
    wk->head_count = (u8)(Rnd() % 3) + 1;
    switch (em->type) {
    default:
        wk->wep_type = 0;
        break;
    case 1:
    case 3:
        wk->wep_type = 1;
        break;
    }
    switch (em->type) {
    default:
        wk->parasite_type = 0;
        break;
    case 2:
    case 3:
        wk->parasite_type = 1;
        break;
    }
    wk->eff_kind = EspPullCoreKind();
    for (u32 i = 0; i < 5; i++) {
        for (u32 j = 0; j < 5; j++) {
            for (u32 k = 0; k < 5; k++) {
                if (j == k) {
                    Em3c_fall_len[i][j][k] = 0.0f;
                } else {
                    Em3c_fall_len[i][j][k] = GetDistance3(&em3cPartsOffset[i][j], &em3cPartsOffset[i][k]);
                }
            }
        }
    }
    switch (em->set_no) {
    case 0:
    default:
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 1:
        em->setStatus(EM_STATUS_B);
        em->atari_info.off();
        wk->flag |= 0x400;
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 2:
        em->setStatus(EM_STATUS_B);
        em->atari_info.setPriority(cAtariInfo::PRIORITY_2);
        em->atari_info.offSca();
        em->be_flag |= BE_NO_ITEM;
        wk->flag |= 0x400;
        em->r_no[0] = 1;
        em->r_no[1] = 1;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    if (wk->wep_type) {
        MotionSetCore(em, &em->motion, EmMotion(em, 42), NULL, 0, 1, 0);
    } else {
        MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 0, 1, 0);
    }
    MotionMove(em, NULL);
    Em3c_R0_Move(em);
}

void Em3c_R0_Move(cEm3c* em)
{
    Em3c_R1_tbl[em->r_no[1]](em);
}

/* Stands at the wall until it is woken up. */
void Em3c_R1_00(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;

    wk->flag |= 0x400;
    switch (em->r_no[2]) {
    case 0:
        em->hp = 1000;
        em->r_no[2]++;
    case 1:
        if (wk->wep_type) {
            MotionSetCore(em, &em->motion, EmMotion(em, 51), EmMotion(em, 52), 0, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 26), 0, 1, 0);
        }
        MotionMove(em, NULL);
        if (!(em->em_flag & 1)) {
            break;
        }
        em->clearStatus(EM_STATUS_B);
        em->r_no[2]++;
    case 2:
        em->setStatus(EM_STATUS_5);
        em->hp = em->max_hp;
        wk->flag |= 0x80;
        em->atari_info.on();
        if (wk->wep_type) {
            MotionSetCore(em, &em->motion, EmMotion(em, 51), EmMotion(em, 52), 0, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 26), 0, 1, 0);
        }
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (wk->abs_ang > RAD(120.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 5;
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

/* Stands at the wall and strikes when the player goes past. */
void Em3c_R1_01(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos;

    wk->flag |= 0x400;
    switch (em->r_no[2]) {
    case 0:
        if (wk->wep_type) {
            MotionSetCore(em, &em->motion, EmMotion(em, 71), NULL, 0, 5, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 69), NULL, 0, 5, 0);
        }
        wk->act_no = 0;
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (pG->pl_life <= 0) {
            break;
        }
        EspMTXInverse(&em->mat, &mat);
        PSMTXMultVec(mat, &pPL->pos, &pos);
        if (pos.x < -1000.0f) {
            break;
        }
        if (pos.x > 1000.0f) {
            break;
        }
        if (pos.y < -500.0f) {
            break;
        }
        if (pos.y > 500.0f) {
            break;
        }
        if (pos.z < 0.0f) {
            break;
        }
        if (pos.z > 3000.0f) {
            break;
        }
        em->r_no[2]++;
    case 2:
        em->hp = 0;
        EmSetDie(em);
        em->atari_info.off();
        SetPlDamage(em, Em3cPlWait);
        if (pSUB) {
            float dist = SQ_DIST(&em->pos, &pSUB->pos);
            if (pSUB->hp > 0 && dist < 2.5e7f) {
                SetSubDamage(em, Em3cSubWait);
            }
        }
        Em3cNoSuspendSet(em, 1);
        wk->timer = 25;
        if (pG->rank < 2) {
            wk->timer = 30;
        }
        if (pG->rank < 4) {
            wk->timer = 30;
        }
        if (pG->rank > 6) {
            wk->timer = 23;
        }
        if (pG->rank > 9) {
            wk->timer = 21;
        }
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                wk->act_no = (Rnd() & 1) + 1;
            }
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        if (wk->wep_type) {
            MotionSetCore(em, &em->motion, EmMotion(em, 47), EmMotion(em, 48), 0, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0x23, 0, 0, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 22), 0, 1, 0);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0x20, 0, 0, em, NULL);
        }
        wk->timer = 60;
        wk->act_end = 0;
        em->r_no[2]++;
    case 5:
        MotionMove(em, NULL);
        if (Em3cAtkHitCk(em, 2) == true) {
            Em3cNoSuspendSet(em, 0);
        }
        if (em->motion.seq_flag & 1) {
            wk->act_no = 0;
        }
        if (wk->hit) {
            wk->act_end = 1;
            em->em_flag |= 2;
        }
        if (em->motion.seq_flag & 4) {
            Vec eff;

            if (wk->wep_type) {
                eff.x = 100.0f;
                eff.y = 0.0f;
                eff.z = 1000.0f;
            } else {
                eff.x = 100.0f;
                eff.y = 0.0f;
                eff.z = 1150.0f;
            }
            PSMTXMultVec(em->mat, &eff, &eff);
            EstSet(NULL, 0xFFFFFFFF, &eff, &em->ang, 0x31, 2, 0, 0, NULL, NULL);
        }
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
        }
        break;
    }
    if (wk->act_end == 0) {
        switch (wk->act_no) {
        case 1:
            ActBtn.set((ACTION_TYPE)0x25, SCE_PRIORITY_5, (void*)Em3cActAvoid, em, 0x42, (ActionButton::DISP_FLAG)3, ACTION_FUNC_TYPE_CALL, NULL);
            break;
        case 2:
            ActBtn.set((ACTION_TYPE)0x25, SCE_PRIORITY_5, (void*)Em3cActAvoid, em, 0x42, (ActionButton::DISP_FLAG)4, ACTION_FUNC_TYPE_CALL, NULL);
            break;
        }
    }
}

/* The player stands before the armor that strikes. */
void Em3cPlWait(cPlayer* pl)
{
    Vec pos;

    pl->motion_data = pl->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 1800.0f;
        PSMTXMultVec(pl->catch_em->mat, &pos, &pl->pos);
        pl->ang.y = GetXZAngle(&pl->pos, &pl->catch_em->pos);
        pl->atari_info.off();
        if (pG->pl_type == 1) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 100), NULL, 3, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 99), NULL, 3, 1, 0);
        }
        pl->work0 = 5;
        pl->r_no[2]++;
    case 1:
        if (pl->work0) {
            pl->work0--;
        } else {
            pl->atari_info.on();
        }
        MotionMove(pl, NULL);
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* The button was pressed in time. */
void Em3cActAvoid(cEm* e)
{
    cEm3c* em = (cEm3c*)e;
    EM3C_WORK* wk = &em->wk;

    wk->act_no = 0;
    wk->act_end = 1;
    pPL->dmg_info.time = 2;
    SetPlDamage(em, Em3cPlAvoid);
    if (pSUB) {
        float dist = SQ_DIST(&em->pos, &pSUB->pos);
        if (pSUB->hp > 0 && dist < 1.6e7f) {
            SetSubDamage(em, Em3cSubAvoid);
        }
    }
    GameAddPoint(LVADD_9);
}

void Em3cPlAvoid(cPlayer* pl)
{
    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.time = 2;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->pl_type == 1) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 101), NULL, 3, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
            SndCall(1, 5, &pl->pos, pl->id, 0, pl);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 96), NULL, 3, 1, 0);
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, pl, NULL);
            SndCall(1, 0x43, &pl->getPartsPtr(4)->world, 0, 0, pl);
            SndCall(1, 0x44, &pl->getPartsPtr(4)->world, 0, 0, pl);
        }
        pl->atari_info.on();
        pl->r_no[2]++;
    case 1:
        if (pG->pl_type == 1) {
            if (pl->motion.seq_frame > 24.7f && pl->motion.seq_frame < 25.3f) {
                SndCall(5, 5, &pl->pos, 0, 0, pl);
                if (pG->sub_costume == 2) {
                    SndCall(1, 0x43, &pl->pos, pl->id, 0, NULL);
                }
            }
            if (pl->motion.seq_frame > 60.7f && pl->motion.seq_frame < 61.3f) {
                SndCall(1, 6, &pl->pos, pl->id, 0, pl);
                SndCall(1, 0x12, &pl->pos, pl->id, 0, pl);
                if (pG->sub_costume == 2) {
                    SndCall(1, 0x43, &pl->pos, pl->id, 0, NULL);
                }
            }
        } else {
            if (pl->motion.seq_frame > 10.7f && pl->motion.seq_frame < 11.3f) {
                SndCall(1, 0x4F, &pl->pos, 0, 0, pl);
            }
            if (pl->motion.seq_frame > 21.7f && pl->motion.seq_frame < 22.3f) {
                SndCall(5, 0x14, &pl->pos, 0, 0, pl);
            }
            if ((pl->motion.seq_frame > 36.7f && pl->motion.seq_frame < 37.3f) ||
                (pl->motion.seq_frame > 49.7f && pl->motion.seq_frame < 50.3f)) {
                SndCall(5, 2, &pl->pos, 0, 0, pl);
            }
            if ((pl->motion.seq_frame > 37.7f && pl->motion.seq_frame < 38.3f) ||
                (pl->motion.seq_frame > 50.7f && pl->motion.seq_frame < 51.3f)) {
                SndCall(5, 3, &pl->pos, 0, 0, pl);
            }
        }
        if (MotionMove(pl, NULL)) {
            Em3cNoSuspendSet((cEm3c*)pl->catch_em, 0);
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* The partner next to the player. */
void Em3cSubWait()
{
    cSubChar* sub = (cSubChar*)pSUB;
    Vec pos;

    sub->motion_data = sub->catch_em->motion_data;
    sub->dmg_info.time = 2;
    switch (sub->r_no[2]) {
    case 0:
        pos.x = 400.0f;
        pos.y = 0.0f;
        pos.z = 2100.0f;
        PSMTXMultVec(sub->catch_em->mat, &pos, &sub->pos);
        sub->ang.y = GetXZAngle(&sub->pos, &sub->catch_em->pos) + RAD(-10.0f);
        sub->ang.y = LIMIT_ANGLE(sub->ang.y);
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 100), NULL, 3, 0x101, 0);
        sub->atari_info.off();
        sub->work0 = 50;
        sub->r_no[2]++;
    case 1:
        MotionMove(sub, NULL);
        if (!(sub->catch_em->em_flag & 2) && sub->work0) {
            sub->work0--;
        } else {
            sub->r_no[2]++;
        }
        break;
    case 2:
        sub->atari_info.on();
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 101), NULL, 3, 0x101, 0);
        EstSet(sub, 0xFFFFFFFF, NULL, NULL, 3, 0x14, 0, 0, sub, NULL);
        SndCall(8, 4, &sub->pos, sub->id, 0, sub);
        sub->r_no[2]++;
    case 3:
        if (sub->motion.seq_frame > 24.7f && sub->motion.seq_frame < 25.3f) {
            SndCall(5, 5, &sub->pos, 0, 0, sub);
        }
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
        }
        break;
    }
    sub->motion_data = sub->org_motion_data;
}

void Em3cSubAvoid()
{
    cSubChar* sub = (cSubChar*)pSUB;

    sub->dmg_info.time = 2;
    switch (sub->r_no[2]) {
    case 0:
        sub->atari_info.on();
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 70), NULL, 3, 1, 0);
        SndCall(8, 4, &sub->pos, sub->id, 0, sub);
        sub->r_no[2]++;
    case 1:
        if (MotionMove(sub, NULL)) {
            sub->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 71), NULL, 3, 1, 0);
        sub->r_no[2]++;
    case 3:
        if (MotionMove(sub, NULL) && sub->r_no[3] == 0) {
            sub->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 72), NULL, 3, 1, 0);
        sub->r_no[2]++;
    case 5:
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
        }
        break;
    }
}

/* Stands and waits. */
void Em3c_R1_02(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        if (wk->wep_type) {
            MotionSetCore(em, &em->motion, EmMotion(em, 42), NULL, 10, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 10, 1, 0);
        }
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        Em3cFindCk(em);
        if (!(wk->flag & 0x80)) {
            break;
        }
        if (Em3cWaitCk(em)) {
            break;
        }
        if (wk->atk_wait) {
            break;
        }
        if (wk->abs_ang > RAD(120.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Walks to the player. */
void Em3c_R1_03(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    u16 frame;
    Vec pos;
    float ang;
    float dist;

    switch (em->r_no[2]) {
    case 0:
        if (wk->wep_type) {
            frame = (u32)((float)(*(u16*)EmMotion(em, 43) & 0x3FFF) * em->r_no[3] / 256.0f);
            MotionSetCore(em, &em->motion, EmMotion(em, 43), EmMotion(em, 44), 10, 5, frame);
        } else {
            frame = (u32)((float)(*(u16*)EmMotion(em, 17) & 0x3FFF) * em->r_no[3] / 256.0f);
            MotionSetCore(em, &em->motion, EmMotion(em, 17), EmMotion(em, 18), 10, 5, frame);
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.hokan_count == 0) {
            em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(2.8125f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL) && Em3cWaitCk(em)) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->atk_wait && em->pl_dist < 6250000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        GetPlPos(&pos, 18.0f, NULL);
        dist = SQ_DIST_XZ(&em->pos, &pos);
        ang = Muku(&em->pos, &pos, em->ang.y, PI);
        if (ABSF(ang) < RAD(90.0f) && dist < 4000000.0f) {
            switch (em->type) {
            case 0:
            case 1:
            default:
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 2:
            case 3:
                if (wk->parasite && (Rnd() & 1) && wk->parasite->ckAtkEnable()) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 6;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
            break;
        }
        if (wk->abs_ang > RAD(120.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (pG->rank > 9) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        }
        if (wk->route_dist > 7000.0f && wk->run_wait == 0 && pG->rank > 1) {
            if (Rnd() % 10 > 4) {
                wk->run_wait = 150;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    }
    Em3cDoorCk(em);
}

/* Runs to the player. */
void Em3c_R1_04(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    u16 frame;
    Vec pos;
    float ang;
    float dist;

    switch (em->r_no[2]) {
    case 0:
        if (wk->wep_type) {
            frame = (u32)((float)(*(u16*)EmMotion(em, 45) & 0x3FFF) * em->r_no[3] / 256.0f);
            MotionSetCore(em, &em->motion, EmMotion(em, 45), EmMotion(em, 46), 5, 5, frame);
        } else {
            frame = (u32)((float)(*(u16*)EmMotion(em, 19) & 0x3FFF) * em->r_no[3] / 256.0f);
            MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 5, 5, frame);
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.hokan_count == 0) {
            em->ang.y += Muku(&em->pos, &wk->goal, em->ang.y, RAD(3.75f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (em->pl_dist < 9000000.0f && (wk->flag & 1)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (Em3cWaitCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (wk->atk_wait && em->pl_dist < 6250000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 2;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        GetPlPos(&pos, 18.0f, NULL);
        dist = SQ_DIST_XZ(&em->pos, &pos);
        ang = Muku(&em->pos, &pos, em->ang.y, PI);
        if (ABSF(ang) < RAD(90.0f) && dist < 4000000.0f) {
            switch (em->type) {
            case 0:
            case 1:
            default:
                em->r_no[0] = 1;
                em->r_no[1] = 6;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            case 2:
            case 3:
                if (wk->parasite && (Rnd() & 1) && wk->parasite->ckAtkEnable()) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 6;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
                break;
            }
            break;
        }
        if (wk->abs_ang > RAD(120.0f)) {
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em3cDoorCk(em);
}

/* Turns around. */
void Em3c_R1_05(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    float add;

    switch (em->r_no[2]) {
    case 0:
        if (wk->wep_type) {
            MotionSetCore(em, &em->motion, EmMotion(em, 53), EmMotion(em, 54), 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 27), EmMotion(em, 28), 5, 1, 0);
        }
        wk->turn = em->ang.y + PI;
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 8) {
            add = Muku(&em->pos, &wk->goal, wk->turn, RAD(5.625f));
            wk->turn += add;
            wk->turn = LIMIT_ANGLE(wk->turn);
            em->ang.y += add;
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (Em3cWaitCk(em)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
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

/* Strikes with its weapon. */
void Em3c_R1_06(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    Vec pos;
    int side;
    float ang;

    switch (em->r_no[2]) {
    case 0:
        GetPlPos(&pos, 18.0f, NULL);
        ang = Muku(&em->pos, &pos, em->ang.y, PI);
        if (ABSF(ang) < RAD(15.0f)) {
            side = 0;
        } else {
            side = 1;
        }
        if (pG->pl_type == 1) {
            side = 0;
        }
        if (Rnd() % 10 > 4) {
            side = 0;
        }
        if (pG->rank <= 1) {
            side = 0;
        }
        wk->timer = 20;
        if (pG->rank < 3) {
            wk->timer = 10;
        }
        if (pG->rank > 7) {
            wk->timer = 30;
        }
        if (wk->wep_type) {
            if (side) {
                MotionSetCore(em, &em->motion, EmMotion(em, 57), EmMotion(em, 58), 5, 5, 0);
                wk->atk_no = 1;
                wk->timer = 0;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0x25, 0, 0, em, NULL);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 55), EmMotion(em, 56), 5, 5, 0);
                wk->atk_no = 0;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0x24, 0, 0, em, NULL);
            }
        } else {
            if (side) {
                MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 32), 5, 5, 0);
                wk->atk_no = 1;
                wk->timer = 0;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0x22, 0, 0, em, NULL);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 29), EmMotion(em, 30), 5, 5, 0);
                wk->atk_no = 0;
                EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0x21, 0, 0, em, NULL);
            }
        }
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            em->ang.y += Muku(&em->pos, &wk->pl_pos, em->ang.y, RAD(5.625f));
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            if (wk->hit == 0) {
                GameAddPoint(LVADD_11);
            }
            if (wk->hit || em->pl_dist < 6250000.0f) {
                wk->atk_wait = 45;
                if (pG->rank < 4) {
                    wk->atk_wait = 60;
                }
                if (pG->rank < 2) {
                    wk->atk_wait = 75;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
            break;
        }
        Em3cAtkHitCk(em, wk->atk_no);
        if (em->motion.seq_flag & 4) {
            Vec eff;

            if (wk->wep_type) {
                eff.x = 100.0f;
                eff.y = 0.0f;
                eff.z = 1000.0f;
            } else {
                eff.x = 100.0f;
                eff.y = 0.0f;
                eff.z = 1150.0f;
            }
            PSMTXMultVec(em->mat, &eff, &eff);
            EstSet(NULL, 0xFFFFFFFF, &eff, &em->ang, 0x31, 2, 0, 0, NULL, NULL);
        }
        break;
    }
}

/* The parasite strikes. */
void Em3c_R1_07(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    int end;
    int ret;

    switch (em->r_no[2]) {
    case 0:
        switch (em->type) {
        case 0:
        case 1:
        default:
            em->r_no[3] = 0;
            if (wk->wep_type) {
                MotionSetCore(em, &em->motion, EmMotion(em, 42), NULL, 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 16), NULL, 10, 1, 0);
            }
            break;
        case 2:
        case 3:
            em->r_no[3] = 1;
            if (wk->wep_type) {
                MotionSetCore(em, &em->motion, EmMotion(em, 67), NULL, 10, 1, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 41), NULL, 10, 1, 0);
            }
            break;
        }
        if (wk->parasite) {
            switch (em->type) {
            case 0:
            case 1:
            default:
                wk->parasite->setAtk(0);
                break;
            case 2:
            case 3:
                wk->parasite->setCritical();
                break;
            }
        }
        wk->timer = 120;
        wk->hit = 0;
        em->r_no[2]++;
    case 1:
        end = 0;
        ret = MotionMove(em, NULL);
        if (em->r_no[3]) {
            end = ret != 0;
        } else {
            if (wk->timer) {
                wk->timer--;
            } else {
                end = 1;
            }
        }
        if (wk->parasite && wk->parasite->ckAtkHit()) {
            wk->hit = 1;
        }
        if (end) {
            if (wk->hit) {
                wk->atk_wait = 45;
                if (pG->rank < 4) {
                    wk->atk_wait = 60;
                }
                if (pG->rank < 2) {
                    wk->atk_wait = 75;
                }
                em->r_no[0] = 1;
                em->r_no[1] = 2;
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

void Em3cPlDamage_00(cPlayer* pl)
{
    int flag;

    pl->motion_data = pl->catch_em->motion_data;
    pl->dmg_info.set(0, 2);
    switch (pl->r_no[2]) {
    case 0:
        flag = pl->r_no[3] ? 0x41 : 1;
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 97), EmMotion(pl, 98), 3, flag, 0);
        PlSetDamageSe(0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
            pl->dmg_info.set(0, 15);
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

void Em3c_R0_Damage(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;

    wk->flag |= 0x100;
    Em3c_Dm_tbl[em->r_no[1]](em);
}

void Em3c_R1_Dm_00(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    void* mot;
    void* seq;
    u32 dir;
    float ang;

    switch (em->r_no[2]) {
    case 0:
        ang = Muku(&em->pos, &em->dmg_info.pos, em->ang.y, PI);
        if (ABSF(ang) < RAD(90.0f)) {
            dir = 0;
        } else {
            dir = 1;
        }
        if (Rnd() & 1) {
            dir = 2;
        }
        if (wk->wep_type) {
            switch (dir) {
            case 0:
            default:
                mot = EmMotion(em, 59);
                seq = EmMotion(em, 60);
                break;
            case 1:
                mot = EmMotion(em, 61);
                seq = EmMotion(em, 62);
                break;
            case 2:
                mot = EmMotion(em, 63);
                seq = EmMotion(em, 64);
                break;
            }
        } else {
            switch (dir) {
            case 0:
            default:
                mot = EmMotion(em, 33);
                seq = EmMotion(em, 34);
                break;
            case 1:
                mot = EmMotion(em, 35);
                seq = EmMotion(em, 36);
                break;
            case 2:
                mot = EmMotion(em, 37);
                seq = EmMotion(em, 38);
                break;
            }
        }
        MotionSetCore(em, &em->motion, mot, seq, 5, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (pG->rank > 9) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->route_dist > 7000.0f && wk->run_wait == 0 && pG->rank > 1 && Rnd() % 10 > 4) {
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

/* Staggers far back; the parasite comes out when it has lost half of its life. */
void Em3c_R1_Dm_01(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    void* mot;
    void* seq;

    switch (em->r_no[2]) {
    case 0:
        if (wk->wep_type) {
            mot = EmMotion(em, 63);
            seq = EmMotion(em, 64);
        } else {
            mot = EmMotion(em, 37);
            seq = EmMotion(em, 38);
        }
        MotionSetCore(em, &em->motion, mot, seq, 5, 1, 0);
        wk->timer = 60;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (pG->rank > 9) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->route_dist > 7000.0f && wk->run_wait == 0 && pG->rank > 1 && Rnd() % 10 > 4) {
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
            break;
        }
        if (em->hp < em->max_hp / 2 && !(wk->flag & 0x800) && wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                Em3cHeadFallSet(em);
            }
        }
        break;
    }
}

/* Is hit on the head. */
void Em3c_R1_Dm_02(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;

    wk->flag |= 0x200;
    switch (em->r_no[2]) {
    case 0:
        if (wk->wep_type) {
            MotionSetCore(em, &em->motion, EmMotion(em, 65), EmMotion(em, 66), 5, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 39), EmMotion(em, 40), 5, 1, 0);
        }
        SndCall(8, 0x11, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (pG->rank > 9) {
                em->r_no[0] = 1;
                em->r_no[1] = 4;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else if (wk->route_dist > 7000.0f && wk->run_wait == 0 && pG->rank > 1 && Rnd() % 10 > 4) {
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
            break;
        }
        if ((em->motion.seq_flag & 1) && wk->head_life <= 0) {
            Em3cHeadFallSet(em);
        }
        break;
    }
}

void Em3c_R0_Die(cEm3c* em)
{
    em->route_ck = 0;
    Em3c_Die_tbl[em->r_no[1]](em);
}

/* Falls to pieces. */
void Em3c_R1_Die_00(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 60;
        if (em->r_no[3]) {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 5, 0, 0, em, NULL);
        } else {
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0, 0, 0, em, NULL);
            EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 3, 0, 0, em, NULL);
        }
        SndCall(8, 4, &em->pos, em->id, 0, em);
        if (wk->add_model) {
            wk->add_model->be_flag &= ~INFO_BE_TRANS;
        }
        em->atari_info.off();
        if (wk->parasite) {
            wk->parasite->clearLostWait();
            EffectEspDelete(0, wk->eff_kind, wk->parasite, NULL);
            EffectEspgenDelete(0, wk->eff_kind, wk->parasite);
            EffectEfmDelete(0, wk->eff_kind, wk->parasite);
            wk->parasite = NULL;
        }
        Em3cPartsFallSet(em, 0);
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                em->clearStatus(EM_STATUS_5);
                em->setStatus(EM_STATUS_8);
                EmSetDropItem(em);
                if (em->r_no[3] == 0) {
                    SndCall(8, 0x3E, &em->pos, em->id, 0, em);
                }
            }
        } else {
            em->clearStatus(EM_STATUS_5);
            em->ot_kind = 1;
            em->alpha -= 0.02857f;
            if (em->alpha < 0.0f) {
                em->alpha = 0.0f;
                em->setTrans(false);
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        em->be_flag |= 0x4000;
        break;
    }
}

bool Em3cAtkHitCk2(cEm3c* em, tagVec* pos, u32 no)
{
    EM3C_WORK* wk = &em->wk;
    ATK_INFO* atk = &Em3c_atk[no];
    cParts* parts;
    u32 flag;
    int hit;
    float ang;

    parts = GetPartsAddr(em->parts, 26);
    flag = 0;
    if (no == 2) {
        flag = 1;
    }
    hit = EmAtkHitCk(atk, pos, &parts->older_world, flag);
    if (hit) {
        wk->hit = 1;
        if (hit & 1) {
            if (no) {
                if (!(pG->pl_type == 1 && pG->sub_costume == 2)) {
                    EmPlBloodSet2(em, &parts->world, 1, 0x31, 6);
                }
            } else {
                if (!(pG->pl_type == 1 && pG->sub_costume == 2)) {
                    EmPlBloodSet2(em, &parts->world, 1, 0x31, 0xA);
                }
            }
            if (no == 1 && pG->pl_life > 0) {
                EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 0x31, 9, 0, 0, pPL, NULL);
                PlSetFace(1);
                SetPlDamage(em, Em3cPlDamage_00);
                ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                if (ABSF(ang) < RAD(90.0f)) {
                    pPL->ang.y += Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 0;
                } else {
                    pPL->ang.y += Muku(&em->pos, &pPL->pos, pPL->ang.y, PI);
                    pPL->r_no[3] = 1;
                }
            }
        }
        if (hit & 2) {
            if (no) {
                EmSubBloodSet(em, &parts->world, 1, 0x31, 6);
            } else {
                EmSubBloodSet(em, &parts->world, 1, 0x31, 0xA);
            }
        }
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        SndCall(8, 9, &em->pos, em->id, 0, em);
        return true;
    }
    return false;
}

/* Three or four points along the blade. */
bool Em3cAtkHitCk(cEm3c* em, u32 no)
{
    EM3C_WORK* wk = &em->wk;
    cParts* parts;
    Vec pos;

    if (wk->hit) {
        return false;
    }
    if (!(em->motion.seq_flag & 1)) {
        return false;
    }
    parts = GetPartsAddr(em->parts, 26);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    if (Em3cAtkHitCk2(em, &pos, no)) {
        return true;
    }
    parts = GetPartsAddr(em->parts, 26);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 500.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    if (Em3cAtkHitCk2(em, &pos, no)) {
        return true;
    }
    parts = GetPartsAddr(em->parts, 26);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 1000.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    if (Em3cAtkHitCk2(em, &pos, no)) {
        return true;
    }
    if (no == 2) {
        parts = GetPartsAddr(em->parts, 26);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 1500.0f;
        PSMTXMultVec(parts->mat, &pos, &pos);
        if (Em3cAtkHitCk2(em, &pos, no)) {
            return true;
        }
    }
    return false;
}

/* Several of them do not go to the same place: each to another side of the player. */
void Em3cRouteCk(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    Vec pos;
    Vec target;
    Vec hit;
    Vec d;
    float dist;

    if (em->hp <= 0) {
        return;
    }
    if (RouteCkTiming(em)) {
        return;
    }
    dist = SQRTF(em->pl_dist);
    if (dist > 6000.0f) {
        dist = 6000.0f;
    }
    dist *= 1.0f / 6000.0f;
    switch (em->list_no % 5) {
    case 0:
    default:
        pos.x = 0.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 1:
        pos.x = dist * 1500.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 2:
        pos.x = dist * -1500.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 3:
        pos.x = dist * 2000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    case 4:
        pos.x = dist * -2000.0f;
        pos.y = 500.0f;
        pos.z = 0.0f;
        break;
    }
    PSMTXMultVec(pPL->mat, &pos, &pos);
    target = pPL->pos;
    target.y += 500.0f;
    if (SatMgr.hitCheck(target, pos, &hit, NULL, 0, 0)) {
        PSVECSubtract(&target, &hit, &d);
        VECNormalize(&d, &d);
        PSVECScale(&d, &d, 350.0f);
        PSVECAdd(&hit, &d, &pos);
    }
    target = pos;
    if (RouteCkToPos(em, &target, &wk->pl_pos, 0, NULL)) {
        wk->flag |= 1;
    }
    wk->pl_ang = Muku(&em->pos, &wk->pl_pos, em->ang.y, PI);
    wk->pl_abs_ang = ABSF(wk->pl_ang);
    if (em->r_no[0] == 0) {
        wk->pl_ang = 0.0f;
        wk->pl_abs_ang = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    wk->route_dist = RouteCkPosToPosDis(&em->pos, &pPL->pos);
    wk->goal = wk->pl_pos;
    wk->ang = wk->pl_ang;
    wk->abs_ang = wk->pl_abs_ang;
    wk->dist = em->pl_dist;
    wk->target_em = pPL;
    wk->flag &= ~4;
}

void Em3cModelSet(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    Mtx mat;
    u32 mdl;

    switch (em->type) {
    case 0:
    default:
        em->modelInit(DataAdr(em->motion_data, 5), DataAdr(em->motion_data, 6));
        break;
    case 1:
        em->modelInit(DataAdr(em->motion_data, 5), DataAdr(em->motion_data, 6));
        break;
    case 2:
        em->modelInit(DataAdr(em->motion_data, 9), DataAdr(em->motion_data, 10));
        break;
    case 3:
        em->modelInit(DataAdr(em->motion_data, 9), DataAdr(em->motion_data, 10));
        break;
    }
    wk->add_model = NULL;
    switch (em->type) {
    case 0:
    default:
        mdl = DataAdr(em->motion_data, 7);
        break;
    case 1:
        mdl = DataAdr(em->motion_data, 7);
        break;
    case 2:
        mdl = DataAdr(em->motion_data, 11);
        break;
    case 3:
        mdl = DataAdr(em->motion_data, 11);
        break;
    }
    wk->add_model = ModInfoMgr.create(mdl, DataAdr(em->motion_data, 8));
    if (wk->add_model) {
        em->addModel(wk->add_model);
    }
    PSMTXRotRad(mat, 'y', em->ang.y);
    TransMatrix(mat, em->pos);
    wk->wep_model = NULL;
    switch (em->type) {
    case 0:
    case 2:
    default:
        wk->wep_model = ModInfoMgr.create(DataAdr(em->motion_data, 12), DataAdr(em->motion_data, 13));
        if (wk->wep_model) {
            em->addModel(wk->wep_model);
        }
        break;
    case 1:
    case 3:
        wk->wep_model = ModInfoMgr.create(DataAdr(em->motion_data, 14), DataAdr(em->motion_data, 15));
        if (wk->wep_model) {
            em->addModel(wk->wep_model);
        }
        break;
    }
    em->sca.x = 1.2f;
    em->sca.y = 1.2f;
    em->sca.z = 1.2f;
}

/* All of its parts break off. */
void Em3cPartsFallSet(cEm3c* em, s16 wait)
{
    cParts* parts;
    PARTS_FALL* fall;
    u32 no;
    int type;

    for (u32 i = 0; i < sizeof(Em3c_fall_parts); i++) {
        no = Em3c_fall_parts[i];
        parts = em->getPartsPtr(no);
        if (parts->flag & 0x1000000) {
            continue;
        }
        fall = &parts->fall;
        parts->flag |= 0x25000002;
        switch (no) {
        case 2:
        case 3:
        default:
            type = 0;
            break;
        case 1:
            type = 1;
            break;
        case 16:
            type = 4;
            break;
        case 18:
        case 22:
            type = 2;
            break;
        case 17:
        case 19:
        case 20:
        case 23:
        case 24:
            type = 3;
            break;
        }
        for (u32 j = 0; j < 5; j++) {
            PSMTXMultVec(parts->mat, &em3cPartsOffset[type][j], &fall->point[j]);
            fall->speed[j].x = fRand1_1() * 50.0f;
            fall->speed[j].y = fRand1_1() * 30.0f;
            fall->speed[j].z = fRand1_1() * 50.0f;
        }
        fall->wait = wait + Em3c_fall_wait[i];
    }
}

/* The helmet breaks off and the parasite comes out. */
void Em3cHeadFallSet(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    cParts* parts;
    PARTS_FALL* fall;
    Vec speed;
    int type;

    wk->head_life = 0;
    wk->yarare[0].flag &= ~1;
    if (wk->flag & 0x10) {
        return;
    }
    parts = em->getPartsPtr(3);
    if (parts->flag & 0x1000000) {
        return;
    }
    parts->flag |= 0x25000002;
    fall = &parts->fall;
    type = 0;
    speed.x = 0.0f;
    speed.y = 0.0f;
    speed.z = 10.0f;
    PSMTXMultVecSR(em->mat, &speed, &speed);
    for (u32 i = 0; i < 5; i++) {
        PSMTXMultVec(parts->mat, &em3cPartsOffset[type][i], &fall->point[i]);
        fall->speed[i].x = fRand1_1() * 10.0f + speed.x;
        fall->speed[i].y = fRand1_1() * 10.0f + speed.y;
        fall->speed[i].z = fRand1_1() * 10.0f + speed.z;
    }
    fall->wait = 0;
    wk->head_wait = 45;
    wk->flag |= 0x10;
    EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 4, 0, 0, em, NULL);
    SndCall(8, 7, &em->pos, em->id, 0, em);
    Em3cParasiteSet(em);
}

/* The parts that have broken off fall: five points each, which keep their distance. */
void Em3cPartsFallMove(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    cParts* parts;
    PARTS_FALL* fall;
    Vec old[5];
    Vec d;
    Vec x;
    Vec y;
    Vec z;
    u32 no;
    u32 j;
    int type;
    float val;
    float add;

    if (!(em->be_flag & BE_TRANS)) {
        return;
    }
    for (u32 i = 0; i < sizeof(Em3c_fall_parts); i++) {
        no = Em3c_fall_parts[i];
        parts = em->getPartsPtr(no);
        if (!(parts->flag & 0x1000000)) {
            continue;
        }
        switch (no) {
        case 2:
        case 3:
        default:
            type = 0;
            break;
        case 1:
            type = 1;
            break;
        case 16:
            type = 4;
            break;
        case 18:
        case 22:
            type = 2;
            break;
        case 17:
        case 19:
        case 20:
        case 23:
        case 24:
            type = 3;
            break;
        }
        fall = &parts->fall;
        if (fall->wait) {
            fall->wait--;
            continue;
        }
        for (j = 0; j < 5; j++) {
            fall->speed[j].y -= 10.0f;
            old[j] = fall->point[j];
            PSVECAdd(&fall->point[j], &fall->speed[j], &fall->point[j]);
            fall->ground = 0;
        }
        for (u32 n = 0; n < 5; n++) {
            for (j = 0; j < 5; j++) {
                for (u32 k = 0; k < 5; k++) {
                    if (j == k) {
                        continue;
                    }
                    PSVECSubtract(&fall->point[k], &fall->point[j], &d);
                    val = PSVECMag(&d);
                    add = (Em3c_fall_len[type][j][k] - val) * 0.5f;
                    val = 1.0f / val * add;
                    PSVECScale(&d, &d, val);
                    PSVECAdd(&fall->point[k], &d, &fall->point[k]);
                    PSVECSubtract(&fall->point[j], &d, &fall->point[j]);
                    if (fall->point[j].y < em->pos.y) {
                        fall->point[j].y = em->pos.y;
                        fall->ground |= 1 << j;
                    }
                    if (fall->point[k].y < em->pos.y) {
                        fall->point[k].y = em->pos.y;
                        fall->ground |= 1 << k;
                    }
                }
            }
        }
        val = 0.0f;
        for (j = 0; j < 5; j++) {
            if ((fall->ground >> j) & 1) {
                fall->speed[j].x *= 0.8f;
                fall->speed[j].y *= fRand0_1() * 0.2f + -0.6f;
                fall->speed[j].z *= 0.8f;
                if (no == 3 && (wk->flag & 0x10) && !(wk->flag & 0x40)) {
                    SndCall(8, 8, &em->pos, em->id, 0, em);
                    wk->flag |= 0x40;
                }
            } else {
                PSVECSubtract(&fall->point[j], &old[j], &fall->speed[j]);
                PSVECScale(&fall->speed[j], &fall->speed[j], 0.999f);
            }
            val += fall->speed[j].x * fall->speed[j].x + fall->speed[j].y * fall->speed[j].y + fall->speed[j].z * fall->speed[j].z;
        }
        if (val < 1.0f) {
            parts->flag &= ~0x1000000;
        }
        PSVECSubtract(&fall->point[0], &fall->point[1], &z);
        PSVECSubtract(&fall->point[2], &fall->point[3], &x);
        PSVECCrossProduct(&z, &x, &y);
        PSVECCrossProduct(&y, &z, &x);
        VECNormalize(&x, &x);
        VECNormalize(&y, &y);
        VECNormalize(&z, &z);
        parts->mat[0][0] = x.x;
        parts->mat[0][1] = x.y;
        parts->mat[0][2] = x.z;
        parts->mat[1][0] = y.x;
        parts->mat[1][1] = y.y;
        parts->mat[1][2] = y.z;
        parts->mat[2][0] = z.x;
        parts->mat[2][1] = z.y;
        parts->mat[2][2] = z.z;
        PSVECAdd(&fall->point[0], &fall->point[1], &d);
        PSVECScale(&d, &d, 0.5f);
        TransMatrix(parts->mat, d);
        ScaleMatrix(parts->mat, parts->sca);
        parts->world = d;
    }
    parts = em->parts;
    if (parts) {
        parts = parts->next_parts;
    }
    while (parts) {
        if (!(parts->flag & 0x1000000)) {
            cParts* parent = (cParts*)parts->parent;
            if (parent->flag & 0x1000000) {
                PSMTXConcat(parent->mat, parts->local_mat, parts->mat);
                parts->world.x = parts->mat[3][0];
                parts->world.y = parts->mat[3][1];
                parts->world.z = parts->mat[3][2];
            }
        }
        if (parts) {
            parts = parts->next_parts;
        }
    }
}

int Em3cGetDamage(cEm3c* em)
{
    YARARE_INFO* yarare = em->dmg_info.yarare;
    u32 near = 0;
    int damage;

    if (yarare->dist2 < 3.6e7f) {
        near = 1;
    }
    damage = 20;
    if (em->dmg_info.kind <= WEP_ADA_BOW) {
        damage = GetWepDmVal(em, em->dmg_info.kind, near);
    }
    if (yarare->parts_no == 3) {
        damage *= 3;
    }
    if (em->dmg_info.kind == WEP_LASER && yarare->parts_no == 3) {
        damage = 9999;
    }
    return damage;
}

void Em3cParasiteSet(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    cObj* obj;
    Vec pos;
    Vec ang;
    u32 mdl;
    u32 tex;
    u32 mot0;
    u32 mot1;
    u32 mot2;
    u32 mot3;
    u32 mot4;
    u32 mot5;
    u32 mot6;
    u32 mot7;
    u32 mot8;
    u32 mot9;
    u32 mot10;
    u32 frame;
    int tentacle;

    wk->flag |= 0x800;
    frame = (*(u16*)EmMotion(em, 74) & 0x3FFF) / 4u;
    switch (em->type) {
    case 0:
    case 1:
    default:
        mdl = (u32)EmMotion(em, 75);
        tex = (u32)EmMotion(em, 76);
        mot0 = (u32)EmMotion(em, 77);
        mot1 = (u32)EmMotion(em, 78);
        mot2 = (u32)EmMotion(em, 82);
        mot3 = (u32)EmMotion(em, 84);
        mot4 = (u32)EmMotion(em, 85);
        mot5 = (u32)EmMotion(em, 85);
        mot6 = (u32)EmMotion(em, 85);
        mot7 = (u32)EmMotion(em, 79);
        mot8 = (u32)EmMotion(em, 83);
        mot9 = (u32)EmMotion(em, 80);
        mot10 = (u32)EmMotion(em, 81);
        tentacle = 1;
        break;
    case 2:
    case 3:
        mdl = (u32)EmMotion(em, 86);
        tex = (u32)EmMotion(em, 87);
        mot0 = (u32)EmMotion(em, 88);
        mot1 = (u32)EmMotion(em, 88);
        mot2 = (u32)EmMotion(em, 89);
        mot3 = (u32)EmMotion(em, 90);
        mot4 = (u32)EmMotion(em, 94);
        mot5 = (u32)EmMotion(em, 92);
        mot6 = (u32)EmMotion(em, 95);
        mot7 = (u32)EmMotion(em, 91);
        mot8 = (u32)EmMotion(em, 91);
        mot9 = (u32)EmMotion(em, 93);
        mot10 = (u32)EmMotion(em, 93);
        tentacle = 0;
        break;
    }
    pos.x = 0.0f;
    pos.y = 200.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    if (tentacle) {
        wk->parasite = (cObj16*)SetObj16(mdl, tex, em, em, 2, 0xB, &pos, &ang);
    } else {
        wk->parasite = (cObj16*)SetObj16(mdl, tex, em, em, 2, 0xD, &pos, &ang);
    }
    if (wk->parasite) {
        wk->parasite->setMotData(mot0, mot1, mot2, mot3, mot4, mot5, mot6, mot7, mot8, mot9, mot10);
        wk->parasite->setMotData(mot0, mot1, mot2, mot3, mot4, mot5, mot6, mot7, mot8, mot9, mot10);
        wk->parasite->setPlDmgMot((u32)EmMotion(em, 97), (u32)EmMotion(em, 98));
    }
    if (tentacle) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = -RAD(38.0f);
        ang.y = 0.0f;
        ang.z = 0.0f;
        obj = SetObj16((u32)EmMotion(em, 72), (u32)EmMotion(em, 73), em, (cEm*)wk->parasite, 0x16, 0xC, &pos, &ang);
        if (obj) {
            MotSetObj16(obj, (u32)EmMotion(em, 74), 4, 0);
            wk->tentacle[0] = (cObj16*)obj;
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = RAD(35.0f);
        obj = SetObj16((u32)EmMotion(em, 72), (u32)EmMotion(em, 73), em, (cEm*)wk->parasite, 0x17, 0xC, &pos, &ang);
        if (obj) {
            MotSetObj16(obj, (u32)EmMotion(em, 74), 4, frame);
            wk->tentacle[1] = (cObj16*)obj;
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = -RAD(30.0f);
        obj = SetObj16((u32)EmMotion(em, 72), (u32)EmMotion(em, 73), em, (cEm*)wk->parasite, 0x18, 0xC, &pos, &ang);
        if (obj) {
            MotSetObj16(obj, (u32)EmMotion(em, 74), 4, frame * 2);
            wk->tentacle[2] = (cObj16*)obj;
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        obj = SetObj16((u32)EmMotion(em, 72), (u32)EmMotion(em, 73), em, (cEm*)wk->parasite, 0x19, 0xC, &pos, &ang);
        if (obj) {
            MotSetObj16(obj, (u32)EmMotion(em, 74), 4, frame * 3);
            wk->tentacle[3] = (cObj16*)obj;
        }
    }
    SndCall(8, 0x36, &em->getPartsPtr(3)->world, em->id, 0, em);
    if (tentacle) {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0x11, 1, 0, em, NULL);
    } else {
        EstSet(em, 0xFFFFFFFF, NULL, NULL, 0x31, 0xD, 1, 0, em, NULL);
    }
    if (wk->parasite) {
        EstSet(wk->parasite, 0xFFFFFFFF, NULL, NULL, 0x31, 0x12, 0, wk->eff_kind, wk->parasite, NULL);
    }
    wk->yarare[9].flag |= 1;
}

void Em3cFootSe(cEm3c* em)
{
    u8 no = em->motion.se_no;

    if (no == 0) {
        return;
    }
    if (no == 0) {
        return;
    }
    if (no == 1 || no == 2) {
        em->motion.se_no = 0;
        SndCall(8, 0, &em->getPartsPtr(0)->world, em->id, 0, em);
    }
}

/* Others are nearer to the player, so it waits. */
bool Em3cWaitCk(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    u32 num = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm3c* e = (cEm3c*)EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x3C) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (!e->checkStatus(EM_STATUS_5)) {
            continue;
        }
        if (e->wk.route_dist < wk->route_dist) {
            num++;
        }
    }
    if (pG->rank < 3) {
        if (num == 0) {
            return false;
        }
    } else {
        if (num < 2) {
            return false;
        }
    }
    if (em->pl_dist > 2.5e7f && !(wk->flag & 1)) {
        return false;
    }
    return true;
}

bool Em3cFindCk(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;

    if (wk->flag & 0x80) {
        return false;
    }
    if (!(wk->flag & 1)) {
        return false;
    }
    if (wk->pl_abs_ang < RAD(60.0f) && em->pl_dist < 1e8f) {
        wk->flag |= 0x80;
        return true;
    }
    if (STA_CK(STATUS_FLAG_22)) {
        float dis;
        float r;
        switch (pG->sound_kind) {
        case 0:
        default:
            r = 10000.0f;
            /* goes on: it is always the longer distance */
        case 1:
            r = 25000.0f;
        }
        dis = SQ_DIST(&em->pos, &pG->sound_pos);
        if (dis < r * r && (wk->flag & 1) && wk->route_dist < 25000.0f) {
            wk->flag |= 0x80;
            return true;
        }
    }
    if (STA_CK(STATUS_FLAG_08) && wk->route_dist < 25000.0f) {
        wk->flag |= 0x80;
        return true;
    }
    if (em->dmg_info.isDamage()) {
        wk->flag |= 0x80;
        return true;
    }
    return false;
}

/* Opens a door that stops it. */
void Em3cDoorCk(cEm3c* em)
{
    EM3C_WORK* wk = &em->wk;
    EM_DOOR_WORK* dw;
    Vec pos;
    float ang;

    if (wk->stop_count % 10 != 5) {
        return;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEmDoor* door = (cEmDoor*)EmMgr.fastAt(i);
        if (!door->isAlive()) {
            continue;
        }
        if (door->id != EM_ID_DOOR) {
            continue;
        }
        if (door->hp <= 0) {
            continue;
        }
        if (SQ_DIST(&em->pos, &door->pos) > 6250000.0f) {
            continue;
        }
        dw = &door->wk;
        ang = Muku2(dw->base_ang, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(45.0f) && ang < RAD(135.0f)) {
            continue;
        }
        PSMTXMultVec(dw->inv_mat, &em->pos, &pos);
        if (ang < RAD(90.0f)) {
            if (pos.z > 0.0f) {
                continue;
            }
            if (pos.z < -800.0f) {
                continue;
            }
        } else {
            if (pos.z < 0.0f) {
                continue;
            }
            if (pos.z > 800.0f) {
                continue;
            }
        }
        if (pos.x > dw->width) {
            continue;
        }
        if (pos.x < -dw->width) {
            continue;
        }
        if (pos.y > 500.0f) {
            continue;
        }
        if (pos.y < -500.0f) {
            continue;
        }
        switch (door->ckOpen()) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            continue;
        }
        door->setOpen(&em->pos, 0, 0, 0);
    }
}

/* The first blow goes on while the rest of the room stands still. */
void Em3cNoSuspendSet(cEm3c* em, int on)
{
    if (on) {
        STA_ON(STATUS_FLAG_23);
        pPL->setNoSuspend(1);
        em->setNoSuspend(1);
        if (pSUB) {
            pSUB->setNoSuspend(1);
        }
        EffectEventDelete();
        STA_ON(STATUS_FLAG_46);
    } else {
        STA_OFF(STATUS_FLAG_23);
        pPL->setNoSuspend(0);
        em->setNoSuspend(0);
        if (pSUB) {
            pSUB->setNoSuspend(0);
        }
        STA_OFF(STATUS_FLAG_46);
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);
        if (!e->isAlive()) {
            continue;
        }
        if (e->id != 0x3C) {
            continue;
        }
        if (e == em) {
            continue;
        }
        if (e->r_no[0] != 1) {
            continue;
        }
        if (e->r_no[1] > 1) {
            continue;
        }
        if (on) {
            e->setNoSuspend(1);
        } else {
            e->setNoSuspend(0);
        }
    }
}

/* inline functions */
