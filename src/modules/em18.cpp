/* The merchant: opens his coat, sells, and dies when he is shot. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em18.h"
#include "act_btn.h"
#include "at_check.h"
#include "atari.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_cloth.h"
#include "em_set.h"
#include "foot_shadow.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "sscrn.h"
#include "sub.h"

/* The functions of this file in their order; Em18_R1_01 = the state r_no[1] 1. */
void Em18Init(cEm* em);
static void Em18DamageCk(cEm18* em);
static void Em18BloodSet(cEm18* em);
static void Em18_R0_Init(cEm18* em);
static void Em18_R0_Move(cEm18* em);
static void Em18_R1_00(cEm18* em);
static void Em18_R1_01(cEm18* em);
static void Em18TalkCk(cEm18* em);
static void Em18ActTalk(cEm18* em);
static void Em18_R0_Damage(cEm18* em);
static void Em18_R1_Dm_00(cEm18* em);
static void Em18_R0_Die(cEm18* em);
static void Em18_R1_Die_00(cEm18* em);
static void Em18NeckMove(cEm18* em);
static void Em18SetCoat(cEm18* em, u32 open);
static void Em18SetGoods(cEm18* em, u32 disp);
static void Em18SetBody(cEm18* em);

typedef void (*Em18Func)(cEm18* em);

/* By r_no[0]. */
static Em18Func Em18_R0_tbl[] = { Em18_R0_Init, Em18_R0_Move, Em18_R0_Damage, Em18_R0_Die };

/* By r_no[1]. */
static Em18Func Em18_R1_tbl[] = { Em18_R1_00, Em18_R1_01 };

/* The same after a hit. */
static Em18Func Em18_R1_Dm_tbl[] = { Em18_R1_Dm_00 };

/* The same for his death. */
static Em18Func Em18_R1_Die_tbl[] = { Em18_R1_Die_00 };

static s16 Em18_parts_tbl[] = {
      0,   1,   2,   3,   4,  11,  12,  13,  14,  15,  16,   5,   6,   7,   8,   9,
     10,  17,  22,  23,  24,  25,  18,  19,  20,  21,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
};

extern "C" void _prolog()
{
    EmInitFunc = Em18Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em18Init(cEm* em)
{
    em = EmMgr.cknew<cEm18>(em);
}

static void Em18DamageCk(cEm18* em)
{
    if (em->hp > 0 && !em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, NULL)) {
        case 1:
        case 7:
            em->hp = 0;
            EmSetDie(em);
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        em->dmg_info.time = 1;
        if (em->dmg_info.kind == WEP_KNIFE) {
            em->dmg_info.time = 0x11;
        }
        if (em->dmg_info.kind != WEP_KICK && em->dmg_info.kind != WEP_GRE_FIRE && em->dmg_info.kind != WEP_GRE_LIGHT && em->dmg_info.kind != WEP_MINE
            && em->dmg_info.kind != WEP_EGG && em->dmg_info.kind != WEP_EGG_BROWN && em->dmg_info.kind != WEP_EGG_GOLD) {
            em->hp = 0;
            Em18BloodSet(em);
            SndCall(8, 4, &em->pos, em->id, 0, NULL);
            EmSetDie(em);
            em->r_no[0] = 3;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

static void Em18BloodSet(cEm18* em)
{
    YARARE_INFO* yarare = em->dmg_info.yarare;

    switch (em->dmg_info.kind) {
    case WEP_SHOTGUN:
    case WEP_STRIKER:
        if (yarare->dist2 < 36000000.0f) {
            EmDmBloodSet2(em, 0x15, 1, 0, 0, 0);
        } else {
            EmDmBloodSet2(em, 0x15, 0, 0, 0, 0);
        }
        break;
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KNIFE:
        EmDmBloodSet2(em, 0x15, 0, 0, 0, 0);
        break;
    case WEP_CIVILIAN:
    case WEP_GOVERNMENT:
    case WEP_LAUNCHER:
    case WEP_MINE:
    case WEP_MAGNUM:
    case WEP_BLAST:
    case WEP_HAND_GRE:
    case WEP_SPEAR:
        EmDmBloodSet2(em, 0x15, 1, 0, 0, 0);
        break;
    case WEP_NONE:
    case WEP_VP70:
    case WEP_KICK:
        break;
    }
}

void cEm18::move()
{
    EM18_WORK* w = &wk;

    if (r_no[0]) {
        Em18DamageCk(this);
    }
    w->flag &= ~0x1F;
    Em18_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    Em18NeckMove(this);
    partsWorldCalc();
    EmAtCheck(this);
    atari_info.move();
    SatMgr.check(this, 0);
    Em18ClothMove(this, &w->cloth);
}

static void Em18_R0_Init(cEm18* em)
{
    EM18_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 tex0;
    u32 tex1;

    if (em->modelInit(DataAdr(em->motion_data, 5), DataAdr(em->motion_data, 6)) == 0) {
        em->r_no[0] = 0xFF;
        return;
    }
    tex0 = DataAdr(em->motion_data, 8);
    tex1 = DataAdr(em->motion_data, 15);
    wk->field_0x358 = ModInfoMgr.create(DataAdr(em->motion_data, 14), tex1);
    if (wk->field_0x358) {
        em->addModel(wk->field_0x358);
        wk->field_0x358->be_flag |= 0x20;
    }
    info = ModInfoMgr.create(DataAdr(em->motion_data, 7), tex0);
    if (info) {
        em->addModel(info);
    }
    wk->body[0] = NULL;
    wk->body[1] = NULL;
    Em18SetBody(em);
    wk->coat = NULL;
    wk->goods = NULL;
    Em18SetCoat(em, 0);
    Em18SetGoods(em, 0);
    em->foot_shadow = &Em10_fs_tbl;
    em->parts_tbl = (s32)Em18_parts_tbl;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 10000.0f }, 2);
    em->atari_info.init(0.0f, 0.0f, 0.0f, 800.0f, 700.0f, 700.0f, 1800.0f, 1, 0x2000, 10);
    em->atari_info.flag |= 4;
    em->state.setFlag(1);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    YarareInit(em, 0.0f, 0.0f, 0.0f, 150.0f, 120.0f, 5, 1);
    YarareAdd(em, &wk->yarare[0], 0.0f, -30.0f, 0.0f, 200.0f, 300.0f, 2, 1);
    YarareAdd(em, &wk->yarare[1], -20.0f, -400.0f, 0.0f, 150.0f, 400.0f, 20, 1);
    YarareAdd(em, &wk->yarare[2], 20.0f, -400.0f, 0.0f, 150.0f, 400.0f, 24, 1);
    YarareAdd(em, &wk->yarare[3], -300.0f, 0.0f, 0.0f, 100.0f, 400.0f, 9, 3);
    YarareAdd(em, &wk->yarare[4], 0.0f, 0.0f, 0.0f, 100.0f, 400.0f, 15, 3);
    YarareAdd(em, &wk->yarare[5], -20.0f, -300.0f, 0.0f, 170.0f, 300.0f, 19, 1);
    YarareAdd(em, &wk->yarare[6], 20.0f, -300.0f, 0.0f, 170.0f, 300.0f, 23, 1);
    YarareAdd(em, &wk->yarare[7], -300.0f, 0.0f, 0.0f, 120.0f, 300.0f, 8, 3);
    YarareAdd(em, &wk->yarare[8], 0.0f, 0.0f, 0.0f, 120.0f, 300.0f, 14, 3);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    EspDataLoad(DataAdr(em->motion_data, 4), 0x15, ESP_DATALOAD_FLG_0);
    Em18ClothSet(em, &wk->cloth, 0);
    wk->flag = 0;
    wk->neck_ang = 0.0f;
    em->r_no[0] = 1;
    em->r_no[1] = 0;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 0, 1, 0);
    MotionMove(em, NULL);
    em->clearStatus(EM_STATUS_5);
    Em18_R0_Move(em);
}

static void Em18_R0_Move(cEm18* em)
{
    Em18_R1_tbl[em->r_no[1]](em);
}

/* He waits. */
static void Em18_R1_00(cEm18* em)
{
    EM18_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 30, 4, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        break;
    }
    Em18TalkCk(em);
}

/* He opens his coat, sells, and closes it again. */
static void Em18_R1_01(cEm18* em)
{
    EM18_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 10, 1, 0);
        wk->voice = SndCall(8, 9, &em->pos, em->id, 0, NULL);
        KeyStop(0x540EFCF1000UL);
        em->r_no[2]++;
    case 1:
        em->dmg_info.time = 2;
        if (em->motion.seq_frame > 35.7f && em->motion.seq_frame < 36.3f) {
            Em18SetCoat(em, 1);
            SndCall(8, 10, &em->pos, em->id, 0, NULL);
        }
        if (em->motion.seq_frame > 40.7f && em->motion.seq_frame < 41.3f) {
            Em18SetGoods(em, 1);
        }
        em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, RAD(11.25f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        if (SubScreenOpen((SS_OPEN_FLAG)0x10, SS_ATTR_FLAG_0)) {
            em->r_no[2]++;
        }
        break;
    case 3:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 10, 1, 0);
        SndCall(8, 10, &em->pos, em->id, 0, NULL);
        wk->voice = SndCall(8, 7, &em->pos, em->id, 0, NULL);
        SPF_OFF(STOP_FLAG_00);
        em->r_no[2]++;
    case 4:
        if (em->motion.seq_frame > 33.7f && em->motion.seq_frame < 34.3f) {
            Em18SetCoat(em, 0);
        }
        if (em->motion.seq_frame > 26.7f && em->motion.seq_frame < 27.3f) {
            Em18SetGoods(em, 0);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Offers the player to talk with him when he stands in front of him and looks at him. */
static void Em18TalkCk(cEm18* em)
{
    Mtx mat;
    Vec pos;
    float height;

    if (em->hp <= 0) {
        return;
    }
    if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > RAD(45.0f)) {
        return;
    }
    PSMTXInverse(pPL->mat, mat);
    PSMTXMultVec(mat, &em->pos, &pos);
    switch (em->type) {
    default:
        if (pos.z > 1200.0f || pos.z < 0.0f || pos.x > 700.0f || pos.x < -700.0f) {
            return;
        }
        height = ABSF(pos.y);
        if (height > 700.0f) {
            return;
        }
        break;
    case 1:
        if (em->pl_dist > 2250000.0f) {
            if (pos.z > 2500.0f || pos.z < 1000.0f || pos.x > 700.0f || pos.x < -700.0f) {
                return;
            }
        }
        height = ABSF(pos.y);
        if (height > 700.0f) {
            return;
        }
        break;
    }
    ActBtn.set(ACTION_TYPE_0, SCE_PRIORITY_2, (void*)Em18ActTalk, em, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
}

static void Em18ActTalk(cEm18* em)
{
    EM18_WORK* wk = &em->wk;

    switch (em->type) {
    case 1:
        SubScreenOpen((SS_OPEN_FLAG)0x10, SS_ATTR_FLAG_0);
        pPL->dmg_info.time = 30;
        if (pSUB && !pSUB->dmg_info.isDamage()) {
            pSUB->dmg_info.time = 30;
        }
        break;
    default:
        if (!(em->wk.flag & 0x20)) {
            wk->flag |= 0x20;
            em->r_no[0] = 1;
            em->r_no[1] = 1;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            pPL->dmg_info.time = 120;
            if (pSUB && !pSUB->dmg_info.isDamage()) {
                pSUB->dmg_info.time = 120;
            }
        } else {
            SubScreenOpen((SS_OPEN_FLAG)0x10, SS_ATTR_FLAG_0);
            pPL->dmg_info.time = 30;
            if (pSUB && !pSUB->dmg_info.isDamage()) {
                pSUB->dmg_info.time = 30;
            }
        }
        break;
    }
}

static void Em18_R0_Damage(cEm18* em)
{
    EM18_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em18_R1_Dm_tbl[em->r_no[1]](em);
}

static void Em18_R1_Dm_00(cEm18* em)
{
    EM18_WORK* wk = &em->wk;

    wk->flag |= 0x10;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 20), NULL, 3, 1, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 10;
        }
        break;
    }
}

static void Em18_R0_Die(cEm18* em)
{
    EM18_WORK* wk = &em->wk;

    wk->flag |= 8;
    Em18_R1_Die_tbl[em->r_no[1]](em);
}

static void Em18_R1_Die_00(cEm18* em)
{
    EM18_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), NULL, 3, 1, 0);
        SndStop(wk->voice, 0);
        SndCall(8, 8, &em->pos, em->id, 0, NULL);
        Em18SetCoat(em, 0);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->clearStatus(EM_STATUS_5);
            em->atari_info.flag &= ~0x300;
            Em18SetGoods(em, 1);
            em->r_no[2]++;
        } else {
            if (em->motion.seq_frame > 34.7f && em->motion.seq_frame < 35.3f) {
                SndCall(8, 5, &em->pos, em->id, 0, NULL);
            }
            if (em->motion.seq_frame > 65.7f && em->motion.seq_frame < 66.3f) {
                SndCall(8, 6, &em->pos, em->id, 0, NULL);
            }
        }
        break;
    case 2:
        break;
    }
}

static void Em18NeckMove(cEm18* em)
{
    EM18_WORK* wk = &em->wk;
    cParts* parts;
    cParts* target;
    Vec pos;
    float ang;

    parts = em->getPartsPtr(4);
    target = pPL->getPartsPtr(4);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 0.0f;
    PSMTXMultVec(target->mat, &pos, &pos);
    if (wk->flag & 0x10) {
        ang = Muku(&em->pos, &pPL->pos, em->ang.y, RAD(60.0f));
        wk->neck_ang = wk->neck_ang * 0.9f + ang * 0.1f;
    } else {
        wk->neck_ang *= 0.9f;
    }
    parts = em->getPartsPtr(3);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = wk->neck_ang;
    parts->add_ang.z = 0.0f;
}

static void Em18SetCoat(cEm18* em, u32 open)
{
    EM18_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 mdl;
    u32 tex;

    tex = DataAdr(em->motion_data, 15);
    switch (open) {
    case 0:
    default:
        mdl = DataAdr(em->motion_data, 12);
        break;
    case 1:
        mdl = DataAdr(em->motion_data, 11);
        break;
    }
    info = ModInfoMgr.create(mdl, tex);
    if (info) {
        if (wk->coat) {
            em->swapModelInfo(wk->coat->model_data, info);
        } else {
            em->addModel(info);
        }
        info->be_flag |= 0x20;
        wk->coat = info;
    }
}

/* What he sells hangs in his coat. */
static void Em18SetGoods(cEm18* em, u32 disp)
{
    EM18_WORK* wk = &em->wk;

    if (wk->goods == NULL) {
        cModelInfo* info = ModInfoMgr.create(DataAdr(em->motion_data, 13), DataAdr(em->motion_data, 6));

        if (info) {
            em->addModel(info);
        }
        wk->goods = info;
    }
    if (!disp) {
        wk->goods->be_flag &= ~INFO_BE_TRANS;
    } else {
        wk->goods->be_flag |= INFO_BE_TRANS;
    }
}

static void Em18SetBody(cEm18* em)
{
    EM18_WORK* wk = &em->wk;
    cModelInfo* info;
    u32 mdl0;
    u32 mdl1;

    mdl0 = DataAdr(em->motion_data, 18);
    mdl1 = DataAdr(em->motion_data, 19);
    info = ModInfoMgr.create(mdl0, DataAdr(em->motion_data, 6));
    if (info) {
        if (wk->body[0]) {
            em->swapModelInfo(wk->body[0]->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->body[0] = info;
    }
    info = ModInfoMgr.create(mdl1, DataAdr(em->motion_data, 6));
    if (info) {
        if (wk->body[1]) {
            em->swapModelInfo(wk->body[1]->model_data, info);
        } else {
            em->addModel(info);
        }
        wk->body[1] = info;
    }
}
