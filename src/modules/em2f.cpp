/* The monster of the lake, "Del Lago" in the texts. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em2f.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "ctrl12.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "esp_call.h"
#include "espgen42.h"
#include "est.h"
#include "game.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "obj16.h"
#include "obj1c.h"
#include "pad.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "quake.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"

/* The functions of this file in their order; Em2f_R1_01 = the state r_no[1] 1. */
void Em2fInit(cEm* em);
static void Em2fDamageCk(cEm2f* em);
static void Em2f_R0_Init(cEm2f* em);
static void Em2f_R0_Move(cEm2f* em);
static void Em2f_R1_00(cEm2f* em);
static void Em2f_R1_01(cEm2f* em);
static void Em2f_R1_02(cEm2f* em);
static void Em2f_R1_03(cEm2f* em);
static void Em2f_R1_04(cEm2f* em);
static void Em2f_R1_05(cEm2f* em);
static void Em2f_R1_06(cEm2f* em);
static void Em2f_R1_07(cEm2f* em);
static void Em2f_R1_08(cEm2f* em);
static void Em2f_R1_09(cEm2f* em);
static void Em2f_R1_0A(cEm2f* em);
static void Em2fCameraMove(cEm2f* em);
static void Em2f_R0_Damage(cEm2f* em);
static void Em2f_R1_Dm_00(cEm2f* em);
static void Em2f_R0_Die(cEm2f* em);
static void Em2f_R1_Die_00(cEm2f* em);
static void Em2fRouteCk(cEm2f* em);
static void Em2fMotionSet(cEm2f* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r);
static void Em2fNeckMove(cEm2f* em);
static void Em2fWaveSet(cEm2f* em);
static u8 Em2fRestSet(cEm2f* em);
static void Em2fSetPos_00(cEm2f* em);
static void Em2fSetPos_01(cEm2f* em);
static void Em2fSetPos_02(cEm2f* em);
static void Em2fSetPos_03(cEm2f* em);
static void Em2fHide(cEm2f* em);
static int Em2fNextAct(cEm2f* em);
static void Em2fSwim(cEm2f* em);
static void Em2fBoatHitCk(cEm2f* em);
static void Em2fTentacleMove(cEm2f* em);

typedef void (*Em2fFunc)(cEm2f* em);

/* By r_no[0]. */
static Em2fFunc Em2f_R0_tbl[] = { Em2f_R0_Init, Em2f_R0_Move, Em2f_R0_Damage, Em2f_R0_Die };

/* By r_no[1]. */
static Em2fFunc Em2f_R1_tbl[] = {
    Em2f_R1_00, Em2f_R1_01, Em2f_R1_02, Em2f_R1_03, Em2f_R1_04, Em2f_R1_05,
    Em2f_R1_06, Em2f_R1_07, Em2f_R1_08, Em2f_R1_09, Em2f_R1_0A,
};

static Em2fFunc Em2f_R1_Dm_tbl[] = { Em2f_R1_Dm_00 };

static Em2fFunc Em2f_R1_Die_tbl[] = { Em2f_R1_Die_00 };

/* Where it swims to in a room without points of its own. */
static Vec Em2f_rest_tbl[] = {
    { -25230.0f, -2000.0f, 98080.0f },
    { 11390.0f, -2000.0f, 113600.0f },
    { 49290.0f, -2000.0f, 18650.0f },
    { 95900.0f, -2000.0f, 18650.0f },
};

static s16 Em2f_parts_tbl[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 13, 14, 15, 10, 11, 12,
    16, 20, 21, 22, 17, 18, 19, 23, 24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
};

/* The place at the shore. */
static Vec Em2f_shore_pos = { -46800.0f, -734.0f, 22157.0f };

static CAMERA Em2f_camera = { { { 0.0f } } };

/* Is the motion at this frame? */
#define MOT_FRAME(em, frame) ((em)->motion.seq_frame > (frame) - 0.3f && (em)->motion.seq_frame < (frame) + 0.3f)

extern "C" void _prolog()
{
    EmInitFunc = Em2fInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em2fInit(cEm* em)
{
    em = EmMgr.cknew<cEm2f>(em);
}

static void Em2fDamageCk(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    int damage;

    wk->flag &= ~0x40;
    if (!em->dmg_info.flag) {
        return;
    }
    em->dmg_info.flag = 0;
    wk->flag |= 0x40;
    switch (em->dmg_info.kind) {
    case WEP_NONE:
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
        damage = 1;
        break;
    case WEP_SPEAR:
        damage = 100;
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        damage = 1;
        if (em->pl_dist > 36000000.0f) {
            damage = 3;
        }
        break;
    case WEP_KLAUSER_BLADE:
    default:
        damage = 1000;
        break;
    }
    LifeDownSet2(em, damage, 0, 0);
    if (em->hp <= 0) {
        EmSetDie(em);
        EmSetDieCnt(em);
        em->clearStatus(EM_STATUS_5);
    }
}

void cEm2f::move()
{
    EM2F_WORK* wk = &this->wk;

    if (r_no[0]) {
        Em2fDamageCk(this);
    }
    if (wk->wait) {
        wk->wait--;
    }
    wk->flag &= ~0x58F;
    Em2fRouteCk(this);
    Em2f_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    partsWorldCalc();
    EmAtCheck(this);
    atari_info.move();
    SatMgr.check(this, 0);
    Em2fBoatHitCk(this);
    if (motion.seq_flag & 0x10) {
        if (wk->swim_se_timer) {
            wk->swim_se_timer--;
        } else {
            wk->swim_se_timer = 90;
            wk->swim_se = SndCall(8, 11, &pos, id, 0, this);
        }
        if (wk->water_se_timer) {
            wk->water_se_timer--;
        } else {
            wk->water_se_timer = 57;
            wk->water_se = SndCall(8, 12, &pos, id, 0, this);
        }
        if (wk->flag & 0x400) {
            if (wk->voice_timer) {
                wk->voice_timer--;
            } else {
                wk->voice_timer = 45;
                SndCall(8, 16, &pos, id, 0, this);
            }
        }
    } else {
        SndStop(wk->swim_se, 0);
        SndStop(wk->water_se, 0);
    }
    Em2fTentacleMove(this);
}

static void Em2f_R0_Init(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    switch (em->type) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->motion_data, 4), DataAdr(em->motion_data, 5)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->motion_data, 6), DataAdr(em->motion_data, 7)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 50000.0f, 50000.0f, 50000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 700.0f, 3500.0f, 3500.0f, 2000.0f, 1, 2, 0);
    YarareInit(em, 0.0f, -200.0f, 0.0f, 1200.0f, 1000.0f, 9, 5);
    YarareAdd(em, &wk->yarare[0], 0.0f, -200.0f, 0.0f, 1200.0f, 1400.0f, 2, 5);
    YarareAdd(em, &wk->yarare[1], 0.0f, -100.0f, 0.0f, 1400.0f, 1400.0f, 4, 5);
    YarareAdd(em, &wk->yarare[2], 0.0f, -200.0f, 0.0f, 1200.0f, 700.0f, 6, 5);
    YarareAdd(em, &wk->yarare[3], 0.0f, 0.0f, 0.0f, 700.0f, 1400.0f, 25, 5);
    YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 900.0f, 1000.0f, 27, 5);
    YarareAdd(em, &wk->yarare[5], 0.0f, 0.0f, 0.0f, 700.0f, 600.0f, 28, 5);
    YarareAdd(em, &wk->yarare[6], 0.0f, 0.0f, -600.0f, 500.0f, 600.0f, 29, 5);
    em->parts_tbl = (s32)Em2f_parts_tbl;
    em->hp = 1000;
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->motion_data, 8), 0x27, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->start_y = em->pos.y;
    wk->deep_eff_timer = 30;
    wk->wave_eff_timer = 3;
    wk->swim_eff_timer = 3;
    wk->neck_mode = 0;
    wk->field_0x6d0 = 0;
    wk->field_0x717 = 0;
    wk->jump_num = (u8)(Rnd() % 3) + 1;
    wk->swim_se_timer = 0;
    wk->water_se_timer = 0;
    wk->voice_timer = 0;
    wk->swim_se = 0;
    wk->water_se = 0;
    wk->boat = NULL;
    wk->act_type = Rnd() & 1;
    for (u32 i = 0; i < 6; i++) {
        wk->tentacle[i] = NULL;
    }
    wk->ctrl = GetCtrlCtrl12();
    wk->eff_kind = EspPullCoreKind();
    wk->water_y = em->pos.y;
    wk->point_no = 0xFFFFFFFF;
    wk->depth = wk->depth_next = Em2fRestSet(em);
    switch (em->set_no) {
    case 0:
    default:
        em->setStatus(EM_STATUS_5);
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 0x401, 0);
        MotionMove(em, NULL);
        break;
    case 1:
        em->atari_info.flag &= ~0x100;
        em->setStatus(EM_STATUS_5);
        em->sca.x = 2.0f;
        em->sca.y = 2.0f;
        em->sca.z = 2.0f;
        em->r_no[0] = 1;
        em->r_no[1] = 2;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 0x401, 0);
        MotionMove(em, NULL);
        break;
    case 2:
        em->atari_info.flag &= ~0x100;
        em->sca.x = 2.0f;
        em->sca.y = 2.0f;
        em->sca.z = 2.0f;
        em->setStatus(EM_STATUS_3);
        em->atari_info.flag &= ~0x300;
        em->atari_info.flag |= 4;
        em->r_no[0] = 1;
        em->r_no[1] = 10;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 0x401, 0);
        MotionMove(em, NULL);
        break;
    }
    Em2f_R0_Move(em);
}

static void Em2f_R0_Move(cEm2f* em)
{
    em->em_flag &= ~0x1FC;
    Em2f_R1_tbl[em->r_no[1]](em);
    if (em->motion.seq_flag & 1) {
        em->em_flag |= 4;
    }
    if (em->motion.seq_flag & 0x80) {
        em->em_flag |= 8;
    }
    if (em->motion.seq_flag & 8) {
        em->em_flag |= 0x10;
    }
}

static void Em2f_R1_00(cEm2f* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 10, 0x405, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
}

static void Em2f_R1_01(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 10, 0x405, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, PI / 32.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (em->pl_dist < 1000000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2f_R1_02(cEm2f* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 1, 0);
        MotionMove(em, NULL);
        em->setTrans(false);
        em->r_no[2]++;
    case 1:
        if (STA_CK(STATUS_FLAG_2A)) {
            em->setTrans(true);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* It swims from point to point. */
static void Em2f_R1_03(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    u32 attr = (wk->flag & 0x20) ? 0x445 : 0x405;
    cParts* parts;
    float add;
    float dist;
    float ang;

    switch (em->r_no[2]) {
    case 0:
        em->atari_info.flag &= ~0x100;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), EmMotion(em, 29), 30, attr, 0);
        wk->wait = (u8)(Rnd() % 90) + 90;
        wk->blend = 0.0f;
        wk->blend_hokan = 10;
        wk->blend_frame = 0;
        if (wk->flag & 0x10) {
            wk->move_y = wk->water_y - 5000.0f - em->pos.y;
        } else {
            wk->move_y = wk->water_y - em->pos.y;
        }
        wk->timer = 0;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->rest_pos, em->ang.y, PI / 200.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        MotionMove(em, NULL);
        if (em->motion.seq_flag & 0x40) {
            wk->flag |= 0x20;
        } else {
            wk->flag &= ~0x20;
        }
        add = wk->move_y * 0.05f;
        em->pos.y += add;
        wk->move_y -= add;
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), EmMotion(em, 31), 30, attr, 0);
        EstSet(em, -1, NULL, NULL, 0x27, 12, 0, wk->eff_kind, em, NULL);
        wk->timer = 80;
        em->r_no[2]++;
    case 3:
        em->ang.y += Muku(&em->pos, &wk->rest_pos, em->ang.y, PI / 200.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 13), EmMotion(em, 30), 30, attr, 0);
        EstSet(em, -1, NULL, NULL, 0x27, 4, 0, wk->eff_kind, em, NULL);
        wk->timer = 80;
        em->r_no[2]++;
    case 5:
        em->ang.y += Muku(&em->pos, &wk->rest_pos, em->ang.y, PI / 200.0f);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    }
    Em2fWaveSet(em);
    if (Em2fNextAct(em)) {
        return;
    }
    if (wk->timer) {
        wk->timer--;
    }
    parts = em->getPartsPtr(8);
    dist = SQ_DIST_XZ(&parts->world, &wk->rest_pos);
    if (dist < 100000000.0f) {
        wk->depth = wk->depth_next;
        wk->depth_next = Em2fRestSet(em);
        dist = SQ_DIST_XZ(&em->pos, &wk->rest_pos);
        if (wk->depth == 2) {
            if (wk->timer == 0) {
                if (wk->jump_num) {
                    em->r_no[0] = 1;
                    em->r_no[1] = 6;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                } else {
                    em->r_no[0] = 1;
                    em->r_no[1] = 9;
                    em->r_no[2] = 0;
                    em->r_no[3] = 0;
                }
            }
            return;
        }
    }
    if (wk->timer) {
        return;
    }
    ang = ABSF(Muku(&parts->world, &wk->rest_pos, em->ang.y, PI));
    if (ang > RAD(60.0f) && dist < 1600000000.0f) {
        Em2fSwim(em);
        return;
    }
    if (ang > RAD(135.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (ang > RAD(60.0f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (wk->flag & 0x10) {
        if (wk->depth == 0) {
            wk->flag &= ~0x10;
            em->r_no[2] = 4;
        }
    } else {
        if (wk->depth == 1) {
            wk->flag |= 0x10;
            em->r_no[2] = 2;
        }
    }
}

/* It turns to the next point. */
static void Em2f_R1_04(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    u32 attr = (wk->flag & 0x20) ? 0x445 : 0x405;

    switch (em->r_no[2]) {
    case 0:
        if (Muku(&em->pos, &wk->rest_pos, em->ang.y, PI) < 0.0f) {
            if (wk->flag & 0x20) {
                MotionSetCore(em, &em->motion, EmMotion(em, 16), EmMotion(em, 33), 30, attr, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 32), 30, attr, 0);
            }
            if (!(wk->flag & 0x10)) {
                EstSet(em, -1, NULL, NULL, 0x27, 1, 0, wk->eff_kind, em, NULL);
            }
        } else {
            if (wk->flag & 0x20) {
                MotionSetCore(em, &em->motion, EmMotion(em, 15), EmMotion(em, 32), 30, attr, 0);
            } else {
                MotionSetCore(em, &em->motion, EmMotion(em, 16), EmMotion(em, 33), 30, attr, 0);
            }
            if (!(wk->flag & 0x10)) {
                EstSet(em, -1, NULL, NULL, 0x27, 13, 0, wk->eff_kind, em, NULL);
            }
        }
        em->r_no[2]++;
    case 1:
        if (em->motion.seq_flag & 2) {
            em->ang.y += Muku(&em->pos, &wk->rest_pos, em->ang.y, PI / 200.0f);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em2fWaveSet(em);
    Em2fNextAct(em);
}

/* It turns round and goes down or up. */
static void Em2f_R1_05(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    u32 attr = (wk->flag & 0x20) ? 0x445 : 0x405;

    switch (em->r_no[2]) {
    case 0:
        if (wk->flag & 0x10) {
            MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 43), 30, attr, 0);
            wk->flag &= ~0x10;
            EstSet(em, -1, NULL, NULL, 0x27, 18, 0, wk->eff_kind, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 42), 30, attr, 0);
            wk->flag |= 0x10;
            EstSet(em, -1, NULL, NULL, 0x27, 17, 0, wk->eff_kind, em, NULL);
        }
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em2fWaveSet(em);
    Em2fNextAct(em);
}

/* It jumps out of the water. */
static void Em2f_R1_06(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    u32 attr = (wk->flag & 0x20) ? 0x445 : 0x405;

    switch (em->r_no[2]) {
    case 0:
        if (STA_CK(STATUS_FLAG_2A)) {
            if (wk->jump_num) {
                wk->jump_num--;
            }
        }
        if (wk->flag & 0x10) {
            MotionSetCore(em, &em->motion, EmMotion(em, 24), EmMotion(em, 41), 30, attr, 0);
            EstSet(em, -1, NULL, NULL, 0x27, 16, 0, wk->eff_kind, em, NULL);
        } else if (Rnd() & 3) {
            MotionSetCore(em, &em->motion, EmMotion(em, 22), EmMotion(em, 39), 30, attr, 0);
            EstSet(em, -1, NULL, NULL, 0x27, 14, 0, wk->eff_kind, em, NULL);
        } else if (Rnd() & 1) {
            MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 36), 30, attr, 0);
            EstSet(em, -1, NULL, NULL, 0x27, 9, 0, wk->eff_kind, em, NULL);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 20), EmMotion(em, 37), 30, attr, 0);
            EstSet(em, -1, NULL, NULL, 0x27, 8, 0, wk->eff_kind, em, NULL);
        }
        wk->flag &= ~0x10;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            wk->flag &= ~0x10;
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    Em2fWaveSet(em);
    Em2fNextAct(em);
}

/* It comes at the boat from the front. */
static void Em2f_R1_07(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    em->em_flag |= 0x80;
    switch (em->r_no[2]) {
    case 0:
        Em2fSetPos_00(em);
        wk->flag &= ~0x20;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), EmMotion(em, 29), 0, 5, 0);
        wk->timer = 149;
        wk->timer2 = 15;
        wk->act_enable = 0;
        wk->flag |= 0x10;
        em->r_no[2]++;
    case 1:
        em->em_flag |= 0x108;
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            if (!STA_CK(STATUS_FLAG_29)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2]++;
            }
            break;
        }
        if (wk->timer2) {
            wk->timer2--;
            if (wk->timer2 == 0) {
                SndCall(8, 14, &em->pos, em->id, 0, em);
            }
        }
        break;
    case 2:
        Em2fSetPos_01(em);
        if (wk->flag & 0x200) {
            SndRoomStrStart(1, 3, true);
            wk->flag &= ~0x200;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 10), EmMotion(em, 29), 0, 5, 75);
        wk->flag |= 0x10;
        wk->timer = 170;
        em->r_no[2]++;
    case 3:
        em->em_flag |= 0x108;
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), EmMotion(em, 38), 10, 0x401, 0);
        wk->flag &= ~0x10;
        EstSet(em, -1, NULL, NULL, 0x27, 7, 0, wk->eff_kind, em, NULL);
        wk->timer = 0;
        wk->timer2 = 90;
        em->r_no[2]++;
    case 5:
        if (wk->timer2) {
            wk->timer2--;
            em->em_flag |= 0x100;
        }
        if (MotionMove(em, NULL)) {
            Em2fSwim(em);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            if (em->motion.seq_flag & 1) {
                if (STA_CK(STATUS_FLAG_29)) {
                    pPL->setRno(PL_R0_MOVE, PL_R1_BOAT, 9, 0);
                    SndCall(8, 30, &em->pos, em->id, 0, em);
                    SndCall(8, 31, &pPL->pos, em->id, 0, pPL);
                }
                wk->timer = 30;
                em->em_flag |= 0x40;
            }
            if (wk->timer) {
                wk->timer--;
                AddWaterPower(em->pos, 3.0f);
            }
            if (MOT_FRAME(em, 130.0f)) {
                em->em_flag |= 0x40;
            }
        }
        break;
    }
    if (!STA_CK(STATUS_FLAG_29)) {
        wk->act_enable = 1;
    }
    if (wk->act_enable && Em2fNextAct(em)) {
        return;
    }
    Em2fWaveSet(em);
}

/* It comes at the boat with its mouth open. */
static void Em2f_R1_08(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em2fSetPos_00(em);
        wk->flag &= ~0x20;
        MotionSetCore(em, &em->motion, EmMotion(em, 10), EmMotion(em, 29), 0, 5, 0);
        wk->timer = 149;
        wk->act_enable = 0;
        wk->timer2 = 15;
        wk->flag |= 0x10;
        em->r_no[2]++;
    case 1:
        em->em_flag |= 0x108;
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            if (!STA_CK(STATUS_FLAG_29)) {
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2]++;
            }
            break;
        }
        if (wk->timer2) {
            wk->timer2--;
            if (wk->timer2 == 0) {
                SndCall(8, 14, &em->pos, em->id, 0, em);
            }
        }
        break;
    case 2:
        Em2fSetPos_02(em);
        if (wk->flag & 0x200) {
            SndRoomStrStart(1, 3, true);
            wk->flag &= ~0x200;
        }
        MotionSetCore(em, &em->motion, EmMotion(em, 10), EmMotion(em, 29), 0, 5, 0);
        wk->flag |= 0x10;
        wk->timer = 180;
        em->r_no[2]++;
    case 3:
        em->em_flag |= 0x108;
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 40), 10, 0x401, 0);
        wk->flag &= ~0x10;
        EstSet(em, -1, NULL, NULL, 0x27, 15, 0, wk->eff_kind, em, NULL);
        wk->timer = 0;
        wk->timer2 = 90;
        em->r_no[2]++;
    case 5:
        if (wk->timer2) {
            wk->timer2--;
            em->em_flag |= 0x100;
        }
        if (em->motion.seq_flag & 4) {
            SndCall(8, 25, &em->pos, em->id, 0, em);
        }
        if (MotionMove(em, NULL)) {
            if (pG->pl_life <= 0) {
                em->r_no[2]++;
            } else {
                Em2fSwim(em);
                em->r_no[0] = 1;
                em->r_no[1] = 3;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        } else {
            if (em->motion.seq_flag & 1) {
                if (STA_CK(STATUS_FLAG_29)) {
                    pPL->setRno(PL_R0_MOVE, PL_R1_BOAT, 9, 0);
                    pPL->setTrans(false);
                    SndCall(8, 30, &em->pos, em->id, 0, em);
                }
                wk->timer = 30;
            }
            if (wk->timer) {
                wk->timer--;
                AddWaterPower(em->pos, 3.0f);
            }
            if (MOT_FRAME(em, 60.0f)) {
                em->em_flag |= 0x40;
            }
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), EmMotion(em, 31), 30, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x27, 12, 0, wk->eff_kind, em, NULL);
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            Em2fSwim(em);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (!STA_CK(STATUS_FLAG_29)) {
        wk->act_enable = 1;
    }
    if (wk->act_enable && Em2fNextAct(em)) {
        return;
    }
    Em2fWaveSet(em);
}

/* It dives, comes back far away and swims at the boat over the water. */
static void Em2f_R1_09(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    u32 attr = (wk->flag & 0x20) ? 0x445 : 0x405;

    if (wk->flag & 0x40) {
        wk->damage = 1;
    }
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 28), EmMotion(em, 45), 30, attr, 0);
        wk->flag &= ~0x20;
        wk->jump_num = (u8)(Rnd() % 3) + 1;
        wk->timer = 120;
        SndRoomStrStop(5);
        SndEventStrStop(5);
        wk->flag |= 0x200;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->em_flag |= 0x28;
        }
        if (MotionMove(em, NULL)) {
            em->setTrans(false);
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), EmMotion(em, 29), 0, 5, 0);
        wk->flag |= 0x10;
        wk->timer = (u8)(Rnd() % 90) + 90;
        em->r_no[2]++;
    case 3:
        em->em_flag |= 0x128;
        MotionMove(em, NULL);
        if (wk->timer) {
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 4:
        Em2fSetPos_03(em);
        wk->damage = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 50), EmMotion(em, 52), 30, attr, 0);
        em->setTrans(true);
        SndRoomStrStart(1, 3, true);
        wk->flag &= ~0x200;
        EstSet(em, -1, NULL, NULL, 0x27, 21, 0, wk->eff_kind, em, NULL);
        em->r_no[2]++;
    case 5:
        em->em_flag |= 0x12C;
        wk->flag |= 0x480;
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 6:
        MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 51), 30, 5, 0);
        SndCall(8, 26, &em->pos, em->id, 0, em);
        SndCall(8, 28, &em->pos, em->id, 0, em);
        wk->flag &= ~0x10;
        em->r_no[2]++;
    case 7:
        em->em_flag |= 0x12C;
        wk->flag |= 0x580;
        MotionMove(em, NULL);
        if (em->pl_dist < 900000000.0f) {
            if (wk->damage) {
                em->r_no[2] = 10;
            } else {
                em->r_no[2] = 8;
            }
        }
        break;
    case 8:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), EmMotion(em, 40), 10, 0x401, 0);
        wk->flag &= ~0x10;
        EstSet(em, -1, NULL, NULL, 0x27, 15, 0, wk->eff_kind, em, NULL);
        wk->timer2 = 90;
        em->r_no[2]++;
    case 9:
        em->em_flag |= 0x12C;
        if (wk->timer2) {
            wk->timer2--;
            em->em_flag |= 0x100;
        }
        wk->flag |= 0x480;
        if (em->motion.seq_flag & 4) {
            SndCall(8, 27, &em->pos, em->id, 0, em);
        }
        if (MotionMove(em, NULL)) {
            Em2fSwim(em);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    case 10:
        MotionSetCore(em, &em->motion, EmMotion(em, 14), EmMotion(em, 31), 30, attr, 0);
        EstSet(em, -1, NULL, NULL, 0x27, 22, 0, wk->eff_kind, em, NULL);
        wk->timer2 = 90;
        em->r_no[2]++;
    case 11:
        em->em_flag |= 0x28;
        if (wk->timer2) {
            wk->timer2--;
            em->em_flag |= 0x100;
        }
        if (MotionMove(em, NULL)) {
            Em2fSwim(em);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em2fNextAct(em)) {
        return;
    }
    Em2fWaveSet(em);
}

/* It eats the player who shoots at the water from the shore. */
static void Em2f_R1_0A(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    Mtx mtx;
    Vec pos;

    switch (em->r_no[2]) {
    case 0:
        em->ang.y = -1.57f;
        PSMTXRotRad(mtx, 'y', em->ang.y);
        pos.x = -58.0f;
        pos.y = -48095.0f;
        pos.z = -35742.0f;
        PSMTXMultVecSR(mtx, &pos, &pos);
        PSVECAdd(&Em2f_shore_pos, &pos, &em->pos);
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 0x405, 0);
        MotionMove(em, NULL);
        em->setTrans(false);
        wk->timer = 5;
        em->r_no[2]++;
    case 1:
        if (SQ_DIST_XZ(&Em2f_shore_pos, &pPL->pos) > 6250000.0f) {
            break;
        }
        if (pPL->pos.y < -800.0f) {
            break;
        }
        if (!STA_CK(STATUS_FLAG_08)) {
            break;
        }
        if (wk->timer) {
            QuakeExec(0, 0, 30, 3.0f, 2);
            wk->timer--;
        } else {
            em->r_no[2]++;
        }
        break;
    case 2:
        em->ang.y = -1.57f;
        PSMTXRotRad(mtx, 'y', em->ang.y);
        pos.x = -58.0f;
        pos.y = -24500.0f;
        pos.z = -20000.0f;
        PSMTXMultVecSR(mtx, &pos, &pos);
        PSVECAdd(&Em2f_shore_pos, &pos, &em->pos);
        em->setTrans(true);
        KeyStop(0x540EFCF1000);
        wk->cam_pos.x = -51287.0f;
        wk->cam_pos.y = 3580.0f;
        wk->cam_pos.z = 23010.0f;
        wk->cam_target.x = -46241.0f;
        wk->cam_target.y = 28.0f;
        wk->cam_target.z = 22609.0f;
        wk->timer = 3;
        wk->timer2 = 15;
        MotionSetCore(em, &em->motion, EmMotion(em, 27), EmMotion(em, 44), 0, 1, 0);
        EstSet(em, -1, NULL, NULL, 0x27, 19, 0, wk->eff_kind, em, NULL);
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
        } else {
            if (wk->timer2) {
                wk->timer2--;
                if (wk->timer2 == 0) {
                    wk->cam_pos.x = -57285.0f;
                    wk->cam_pos.y = 38.0f;
                    wk->cam_pos.z = 22167.0f;
                    wk->cam_target.x = -45583.0f;
                    wk->cam_target.y = 221.0f;
                    wk->cam_target.z = 22613.0f;
                }
            }
            Em2fCameraMove(em);
        }
        if (em->motion.seq_flag & 4) {
            pPL->setTrans(false);
        }
        if (em->motion.seq_flag & 1) {
            DiedemoExec(2, 0);
            pG->pl_life = 0;
        }
        if (MotionMove(em, NULL)) {
            em->setTrans(false);
            em->hp = 0;
            em->r_no[2]++;
        }
        break;
    }
}

static void Em2fCameraMove(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Vec pos;

    PosToPos(&cam->pos, &wk->cam_pos, &Em2f_camera.pos, 0.1f);
    PosToPos(&cam->target, &wk->cam_target, &Em2f_camera.target, 0.1f);
    pos.x = fRand1_1() * 50.0f;
    pos.y = fRand1_1() * 50.0f;
    pos.z = fRand1_1() * 50.0f;
    PSVECAdd(&Em2f_camera.pos, &pos, &Em2f_camera.pos);
    PSVECAdd(&Em2f_camera.target, &pos, &Em2f_camera.target);
    Em2f_camera.fovy = cam->fovy;
    Em2f_camera.up.x = 0.0f;
    Em2f_camera.up.y = -1.0f;
    Em2f_camera.up.z = 0.0f;
    Em2f_camera.distance = SQRTF(SQ_DIST(&Em2f_camera.pos, &Em2f_camera.target));
    CameraSetOrientationUp(&Em2f_camera);
    CamCtrl.extra = &Em2f_camera;
}

static void Em2f_R0_Damage(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2f_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em2f_R1_Dm_00(cEm2f* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 9), NULL, 3, 0x401, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

static void Em2f_R0_Die(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em2f_R1_Die_tbl[em->r_no[1]](em);
}

static void Em2f_R1_Die_00(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        Em2fHide(em);
        MotionSetCore(em, &em->motion, EmMotion(em, 46), NULL, 0, 0x401, 0);
        pPL->setRno(PL_R0_MOVE, PL_R1_BOAT, 12, 0);
        if (wk->boat) {
            wk->boat->r_no[0] = 1;
            wk->boat->r_no[1] = 1;
            wk->boat->r_no[2] = 0;
            wk->boat->r_no[3] = 0;
        }
        wk->timer = 112;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->r_no[2]++;
        } else if (wk->timer) {
            wk->timer--;
            if (wk->timer == 0) {
                em->clearStatus(EM_STATUS_5);
            }
        }
        break;
    case 2:
        wk->timer = 30;
        em->r_no[2]++;
    case 3:
        if (wk->timer) {
            wk->timer--;
        } else {
            em->alpha -= 0.02f;
            if (em->alpha < 0.0f) {
                em->alpha = 0.0f;
                em->setTrans(false);
            }
        }
        break;
    }
}

static void Em2fRouteCk(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (RouteCkToPos(em, &pPL->pos, &wk->route_pos, 0, NULL)) {
        wk->flag |= 1;
    }
    wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
    wk->route_ang_abs = ABSF(wk->route_ang);
    if (em->r_no[0] == 0) {
        wk->route_ang = 0.0f;
        wk->route_ang_abs = 0.0f;
        em->pl_dist = 100000000.0f;
    }
    wk->target_pos = wk->route_pos;
    wk->target_ang = wk->route_ang;
    wk->target_ang_abs = wk->route_ang_abs;
    wk->target_dist = em->pl_dist;
    wk->target = pPL;
    wk->flag &= ~4;
    if (wk->flag & 2) {
        if (!(wk->flag & 1) || em->pl_dist > em->sub_dist) {
            wk->target_pos = wk->sub_pos;
            wk->target_ang = wk->sub_ang;
            wk->target_ang_abs = wk->sub_ang_abs;
            wk->target_dist = em->sub_dist;
            wk->target = pSUB;
            wk->flag |= 4;
        }
    }
}

/* Two motions at once: the second one to the left or to the right by wk.blend. */
static void Em2fMotionSet(cEm2f* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r)
{
    EM2F_WORK* wk = &em->wk;
    float blend = ABSF(wk->blend);
    MOTION_INFO* motion2;
    void* mot2;
    void* seq2;

    MotionSetCore(em, &em->motion, mot, seq, wk->blend_hokan, 5, wk->blend_frame);
    if (wk->blend < 0.0f) {
        mot2 = mot_l;
        seq2 = seq_l;
    } else {
        mot2 = mot_r;
        seq2 = seq_r;
    }
    motion2 = &wk->motion2;
    MotionSetCore(em, motion2, mot2, seq2, wk->blend_hokan, 5, wk->blend_frame);
    em->blend_motion = motion2;
    motion2->blend_ratio = blend / 256.0f;
    if (wk->blend_hokan) {
        wk->blend_hokan--;
    }
    wk->blend_frame++;
    if (wk->blend_frame >= em->motion.seq_max_frame) {
        wk->blend_frame = 0;
    }
}

/* Its neck becomes thinner for a moment. */
static void Em2fNeckMove(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    Mtx mtx;
    Vec scale;
    cParts* parts;

    switch (wk->neck_mode) {
    case 0:
        return;
    case 1:
        wk->neck_scale = 0.9f;
        wk->neck_mode++;
        break;
    case 2:
        wk->neck_scale += 0.05f;
        if (wk->neck_scale >= 1.1f) {
            wk->neck_mode++;
        }
        break;
    case 3:
        wk->neck_scale -= 0.05f;
        if (wk->neck_scale < 1.0f) {
            wk->neck_scale = 1.0f;
            wk->neck_mode = 0;
            return;
        }
        break;
    }
    scale.x = wk->neck_scale;
    scale.y = 1.0f;
    scale.z = 1.0f;
    PSMTXIdentity(mtx);
    ScaleMatrix(mtx, scale);
    parts = em->getPartsPtr(1);
    PSMTXConcat(parts->local_mat, mtx, parts->local_mat);
    scale.x = 1.0f / wk->neck_scale;
    PSMTXIdentity(mtx);
    ScaleMatrix(mtx, scale);
    parts = em->getPartsPtr(6);
    PSMTXConcat(parts->local_mat, mtx, parts->local_mat);
}

/* The water around it. */
static void Em2fWaveSet(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    if (em->pos.y + 2000.0f > wk->water_y) {
        AddWaterPower(em->getPartsPtr(0)->world, fRand0_1() * 0.3f + 0.3f);
        AddWaterPower(em->getPartsPtr(4)->world, fRand0_1() * 0.3f + 0.3f);
        AddWaterPower(em->getPartsPtr(7)->world, fRand0_1() * 0.3f + 0.3f);
        AddWaterPower(em->getPartsPtr(24)->world, fRand0_1() * 0.3f + 0.3f);
        AddWaterPower(em->getPartsPtr(27)->world, fRand0_1() * 0.3f + 0.3f);
        if (wk->wave_eff_timer) {
            wk->wave_eff_timer--;
            if (wk->wave_eff_timer == 0) {
                wk->wave_eff_timer = 9;
                EstSet(em, -1, NULL, NULL, 0x27, 3, 0, wk->eff_kind, em, NULL);
            }
        }
        if (wk->swim_eff_timer) {
            wk->swim_eff_timer--;
            if (wk->swim_eff_timer == 0) {
                wk->swim_eff_timer = 3;
                if (wk->flag & 0x100) {
                    EstSet(em, -1, NULL, NULL, 0x27, 20, 0, wk->eff_kind, em, NULL);
                } else {
                    EstSet(em, -1, NULL, NULL, 0x27, 6, 0, wk->eff_kind, em, NULL);
                }
            }
        }
    } else {
        if (wk->deep_eff_timer) {
            wk->deep_eff_timer--;
            if (wk->deep_eff_timer == 0) {
                wk->deep_eff_timer = 2;
                EstSet(em, -1, NULL, NULL, 0x27, 2, 0, wk->eff_kind, em, NULL);
            }
        }
    }
}

/* The next point to swim to. Returns how deep it is there. */
static u8 Em2fRestSet(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    EMI_POINT* point;
    u32 no;
    u32 i;

    if (pG->emi == NULL) {
        i = Rnd() & 3;
        wk->rest_pos = Em2f_rest_tbl[i];
        return Rnd() % 3;
    }
    no = 0xFFFFFFFF;
    for (i = 0; i < pG->emi->num; i++) {
        point = &pG->emi->point[i];
        if (point->type == 2) {
            if (wk->point_no < i) {
                wk->point_no = i;
                wk->rest_pos = point->pos;
                return point->kind;
            }
            if (i < no) {
                no = i;
            }
        }
    }
    if (no == 0xFFFFFFFF) {
        i = Rnd() & 3;
        wk->rest_pos = Em2f_rest_tbl[i];
        return Rnd() % 3;
    }
    wk->point_no = no;
    point = &pG->emi->point[no];
    wk->rest_pos = point->pos;
    return point->kind;
}

/* Under the water in front of the boat. */
static void Em2fSetPos_00(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* boat = EmMgr.fastAt(i);
        Mtx mtx;
        Vec pos;

        if (!boat->isAlive()) {
            continue;
        }
        if (boat->id != 0x0F) {
            continue;
        }
        em->ang.x = 0.0f;
        em->ang.y = pPL->ang.y;
        em->ang.z = 0.0f;
        em->setTrans(true);
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        PSMTXRotRad(mtx, 'y', em->ang.y);
        PosToPos(&boat->pos, &pPL->pos, &pos, 0.5f);
        pos.y = wk->water_y;
        TransMatrix(mtx, pos);
        pos.x = -5000.0f;
        pos.y = -5000.0f;
        pos.z = -40000.0f;
        PSMTXMultVec(mtx, &pos, &em->pos);
        return;
    }
}

/* Beside the boat, for the attack from the front. */
static void Em2fSetPos_01(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* boat = EmMgr.fastAt(i);
        Mtx mtx;
        Vec pos;
        Vec ofs;

        if (!boat->isAlive()) {
            continue;
        }
        if (boat->id != 0x0F) {
            continue;
        }
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        PSMTXRotRad(mtx, 'y', boat->ang.y);
        TransMatrix(mtx, boat->pos);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 500.0f;
        PSMTXMultVec(mtx, &ofs, &ofs);
        em->ang.y = boat->ang.y - PI / 2.0f + PI / 32.0f;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSMTXRotRad(mtx, 'y', em->ang.y);
        pos = ofs;
        pos.y = wk->water_y;
        TransMatrix(mtx, pos);
        pos.x = 0.0f;
        pos.y = -5000.0f;
        pos.z = -133000.0f;
        PSMTXMultVec(mtx, &pos, &em->pos);
        return;
    }
}

/* Beside the boat, for the attack with the open mouth. */
static void Em2fSetPos_02(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* boat = EmMgr.fastAt(i);
        Mtx mtx;
        Vec pos;
        Vec ofs;

        if (!boat->isAlive()) {
            continue;
        }
        if (boat->id != 0x0F) {
            continue;
        }
        EffectEspDelete(0, wk->eff_kind, em, NULL);
        EffectEspgenDelete(0, wk->eff_kind, em);
        EffectEfmDelete(0, wk->eff_kind, em);
        PSMTXRotRad(mtx, 'y', boat->ang.y);
        TransMatrix(mtx, boat->pos);
        ofs.x = 2000.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        PSMTXMultVec(mtx, &ofs, &ofs);
        em->ang.y = boat->ang.y - PI / 2.0f + PI / 16.0f;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        PSMTXRotRad(mtx, 'y', em->ang.y);
        pos = ofs;
        pos.y = wk->water_y;
        TransMatrix(mtx, pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = -133000.0f;
        PSMTXMultVec(mtx, &pos, &em->pos);
        return;
    }
}

/* Far away from the player, for the way over the water. */
static void Em2fSetPos_03(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    Mtx mtx;
    Vec pos;
    float ang;

    if (Rnd() & 1) {
        ang = 2.45f;
    } else {
        ang = -0.79f;
    }
    PSMTXRotRad(mtx, 'y', ang + fRand1_1() * (PI / 64.0f));
    TransMatrix(mtx, pPL->pos);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 100000.0f;
    PSMTXMultVec(mtx, &pos, &em->pos);
    em->pos.y = wk->water_y - 37894.84f - 4882.0f;
    em->ang.y = GetXZAngle(&em->pos, &pPL->pos) + PI;
    em->ang.y = LIMIT_ANGLE(em->ang.y);
    PSMTXRotRad(mtx, 'y', em->ang.y);
    TransMatrix(mtx, em->pos);
    pos.x = -10000.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(mtx, &pos, &em->pos);
    EffectEspDelete(0, wk->eff_kind, em, NULL);
    EffectEspgenDelete(0, wk->eff_kind, em);
    EffectEfmDelete(0, wk->eff_kind, em);
}

static void Em2fHide(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    em->pos.x = 40120.0f;
    em->pos.y = wk->water_y;
    em->pos.z = 38050.0f;
    em->ang.x = 0.0f;
    em->ang.y = -0.2951f;
    em->ang.z = 0.0f;
}

/* Goes to the next attack on the boat if there is one. */
static int Em2fNextAct(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;

    if (STA_CK(STATUS_FLAG_29)) {
        if (wk->act_type) {
            if (Rnd() & 3) {
                wk->act_type = 0;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            if (Rnd() & 3) {
                wk->act_type = 1;
            }
            em->r_no[0] = 1;
            em->r_no[1] = 8;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        return 1;
    }
    return 0;
}

/* Looks for the way between two points that lies best in front of it. */
static void Em2fSwim(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    EMI_POINT* point;
    EMI_POINT* prev;
    u32 no;
    u32 prev_no;
    float min;
    float ang;
    int i;
    int j;

    if (pG->emi == NULL) {
        i = Rnd() & 3;
        wk->rest_pos = Em2f_rest_tbl[i];
        return;
    }
    no = 0xFFFFFFFF;
    prev_no = 0xFFFFFFFF;
    min = PI;
    for (i = 0; i < pG->emi->num; i++) {
        point = &pG->emi->point[i];
        if (point->type != 2) {
            continue;
        }
        ang = ABSF(Muku(&em->pos, &point->pos, em->ang.y, PI));
        if (ang > min) {
            continue;
        }
        j = i - 1;
        if (i == 0) {
            j = pG->emi->num - 1;
        }
        prev = NULL;
        while (j > 0) {
            prev = &pG->emi->point[j];
            if (prev->type == 2) {
                break;
            }
            j--;
        }
        if (j < 0 || prev == NULL) {
            continue;
        }
        if (ABSF(Muku2(GetXZAngle(&prev->pos, &point->pos), em->ang.y, PI)) > RAD(45.0f)) {
            continue;
        }
        min = ang;
        no = i;
        prev_no = j;
    }
    if (no == 0xFFFFFFFF) {
        i = Rnd() & 3;
        wk->rest_pos = Em2f_rest_tbl[i];
        return;
    }
    wk->point_no = no;
    point = &pG->emi->point[no];
    prev = &pG->emi->point[prev_no];
    wk->rest_pos = point->pos;
    wk->depth = prev->kind;
    wk->depth_next = point->kind;
}

/* Does it swim against one of the islands? */
static void Em2fBoatHitCk(cEm2f* em)
{
    for (u32 i = 0; i < ObjMgr.getArrayNum(); i++) {
        cObj1c* obj = (cObj1c*)ObjMgr.fastAt(i);
        cParts* parts;
        float r;
        float dist;

        if (!obj->isAlive()) {
            continue;
        }
        if (obj->id != 0x1C) {
            continue;
        }
        if (obj->ckCrash()) {
            continue;
        }
        r = obj->sca.x * 1800.0f;
        if (SQ_DIST_XZ(&em->pos, &obj->pos) > 1600000000.0f) {
            continue;
        }
        parts = em->getPartsPtr(8);
        dist = SQ_DIST(&parts->world, &obj->pos);
        if (dist < r * r) {
            obj->setCrashBig(&parts->world);
            continue;
        }
        parts = em->getPartsPtr(3);
        dist = SQ_DIST(&parts->world, &obj->pos);
        if (dist < r * r) {
            obj->setCrashBig(&parts->world);
            continue;
        }
        parts = em->getPartsPtr(25);
        dist = SQ_DIST(&parts->world, &obj->pos);
        if (dist < r * r) {
            obj->setCrashBig(&parts->world);
        }
    }
}

/* The six that come out of its mouth. */
static void Em2fTentacleMove(cEm2f* em)
{
    EM2F_WORK* wk = &em->wk;
    u16 frame = (*(u16*)EmMotion(em, 49) & 0x3FFF) / 6;
    u32 i;

    if ((em->motion.seq_flag & 0x20) && (wk->flag & 0x80)) {
        for (i = 0; i < 6; i++) {
            Vec pos;
            Vec ang;
            u32 parts_no;

            if (wk->tentacle[i]) {
                continue;
            }
            switch (i) {
            case 0:
            default:
                parts_no = 29;
                break;
            case 1:
                parts_no = 30;
                break;
            case 2:
                parts_no = 31;
                break;
            case 3:
                parts_no = 32;
                break;
            case 4:
                parts_no = 33;
                break;
            case 5:
                parts_no = 34;
                break;
            }
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            ang.x = PI / 2.0f;
            ang.y = 0.0f;
            ang.z = fRand1_1() * PI;
            wk->tentacle[i] = (cObj16*)SetObj16((u32)EmMotion(em, 47), (u32)EmMotion(em, 48), em, em, parts_no, 10, &pos, &ang);
            if (wk->tentacle[i]) {
                MotSetObj16(wk->tentacle[i], (u32)EmMotion(em, 49), 4, frame * i);
            }
        }
        if (wk->tentacle_se_timer) {
            wk->tentacle_se_timer--;
        } else {
            wk->tentacle_se_timer = 45;
            SndCall(8, 18, &em->pos, em->id, 0, em);
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (wk->tentacle[i]) {
                wk->tentacle[i]->clearLostWait();
                wk->tentacle[i] = NULL;
            }
        }
        wk->tentacle_se_timer = 0;
    }
}
