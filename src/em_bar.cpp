/* A bar in the way that the player can break. */
#include "new.h"
#include "em_bar.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "em_atck.h"
#include "est.h"
#include "global.h"
#include "math.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "sub.h"
#include "vu0math.h"

static void checkDamage(cEmBar* em);
static void breakBar(cEmBar* em, u32 type);
static void r0_init(cEmBar* em);
static void r0_move(cEmBar* em);
static void r1_stand(cEmBar* em);
static void pushButton(cEmBar* em);
static void pushPlayer(cPlayer* pl);
static void r1_broken(cEmBar* em);
static void initYarare(cEmBar* em);
int checkBomb(cEmBar* em);

static void (*bar_r0_tbl[4])(cEmBar*) = { r0_init, r0_move };
/* r_no[1]: what it does */
enum { R1_STAND, R1_BROKEN };

static void (*bar_r1_tbl[2])(cEmBar*) = { r1_stand, r1_broken };

cEmBar* SetBar(u32 model, u32 tpl, tagVec* pos, tagVec* ang, u8 no)
{
    cEmBar* em = (cEmBar*)EmMgr.create(EM_ID_BAR);
    if (em == NULL) {
        return NULL;
    }
    EM_BAR_WORK* wk = &em->wk;
    if (pos) {
        em->pos = *(Vec*)pos;
    }
    if (ang) {
        em->ang = *(Vec*)ang;
    }
    if (!em->modelInit(model, tpl)) {
        EmMgr.destroy(em);
        return NULL;
    }
    EtcSetAddAmb(em, ETC_AMB_KIND_BAR);
    wk->eff = 0xFF;
    wk->w = 3500.0f;
    wk->h = 400.0f;
    wk->d = 10.0f;
    em->atari_info.init(0.0f, 0.0f, 0.0f, 700.0f, 400.0f, 500.0f, 500.0f, 0, 2, 0);
    em->atari_info.off();
    initYarare(em);
    em->max_hp = em->hp;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 2000.0f, 2000.0f, 2000.0f }, 0x10);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    em->be_flag &= ~0x1000000;
    em->be_flag &= ~BE_FOOT_SHADOW;
    em->hp = 1000;
    wk->flag = 0;
    wk->no = no;
    u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
    if (flg && *flg & 1) {
        em->hp = 0;
    }
    if (em->hp <= 0) {
        em->setRno(1, R1_BROKEN, 0, 0);
    } else {
        em->setRno(1, R1_STAND, 0, 0);
    }
    return em;
}

static void checkDamage(cEmBar* em)
{
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    if (IS_NO_DAMAGE_TO_THINGS(em->dmg_info.kind)) {
        return;
    }
    switch (em->dmg_info.kind) {
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_MACHINEGUN:
        em->dmg_info.time = 0;
        break;
    }
    switch (em->dmg_info.kind) {
    case WEP_NONE:
        em->hp = 0;
        break;
    case WEP_FN57:
    case WEP_RUGER:
    case WEP_MAUSER:
    case WEP_XD9:
        em->hp = 0;
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        em->hp = 0;
        break;
    case WEP_SNIPER:
    case WEP_HK_SNIPER:
    case WEP_MACHINEGUN:
    case WEP_TOMPSON:
        em->hp = 0;
        break;
    case WEP_KLAUSER_BLADE:
        em->hp = 0;
        break;
    default:
        em->hp = 0;
        break;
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
    case WEP_KNIFE:
    case WEP_VP70:
    case WEP_KICK:
    case WEP_SPEAR:
    case WEP_KLAUSER_MACHINEGUN:
    case WEP_HUNK_MACHINEGUN:
    case WEP_ADA_RUGER:
    case WEP_ADA_MACHINEGUN:
    case WEP_ADA_HK_SNIPER:
    case WEP_WESKER_RUGER:
        breakBar(em, 0);
        break;
    case WEP_SHOTGUN:
    case WEP_STRIKER:
    case WEP_RIOT_GUN:
        if (em->dmg_info.dist2 > 36000000.0f) {
            breakBar(em, 0);
        } else {
            breakBar(em, 1);
        }
        break;
    case WEP_KLAUSER_BLADE:
    default:
        breakBar(em, 1);
        break;
    }
}

static void breakBar(cEmBar* em, u32 type)
{
    EM_BAR_WORK* wk = &em->wk;

    em->hp = 0;
    if (wk->eff != 0xFF) {
        switch (type) {
        case 0:
        default:
            EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 0, 0, 0, NULL, NULL);
            SndCall(6, 8, &em->pos, 0, 0, em);
            break;
        case 1:
            EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 1, 0, 0, NULL, NULL);
            SndCall(6, 8, &em->pos, 0, 0, em);
            break;
        case 2:
            EstSet(NULL, -1, &em->pos, &em->ang, wk->eff, 2, 0, 0, NULL, NULL);
            SndCall(6, 7, &em->pos, 0, 0, em);
            break;
        }
    }
    em->be_flag &= ~BE_TRANS;
    em->setRno(1, R1_BROKEN, 0, 0);
}

void cEmBar::move()
{
    checkDamage(this);
    be_flag &= ~0x4000;
    bar_r0_tbl[r_no[0]](this);
}

static void r0_init(cEmBar* em)
{
    em->setRno(1, R1_STAND, 0, 0);
}

static void r0_move(cEmBar* em)
{
    bar_r1_tbl[em->r_no[1]](em);
}

static void r1_stand(cEmBar* em)
{
    EM_BAR_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        RotMatrix(em->mat, em->ang);
        TransMatrix(em->mat, em->pos);
        ScaleMatrix(em->mat, em->sca);
        em->partsMatCalc();
        em->partsWorldCalc();
        wk->time = 30;
        wk->used = 0;
        em->r_no[2]++;
    }
    em->be_flag |= 0x4000;
    if (em->pl_dist < 25000000.0f && wk->used == 0) {
        if (ABSF(Muku(&em->pos, &pPL->pos, em->ang.y, PI)) < PI / 2) {
            ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_11, (void*)pushButton, em, 1, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
        }
    }
    checkBomb(em);
}

static void pushButton(cEmBar* em)
{
    em->wk.used = 1;
    SetPlDamage(em, pushPlayer);
}

/* The player while he pushes the bar. */
static void pushPlayer(cPlayer* pl)
{
    EM_BAR_WORK* wk = &((cEmBar*)pl->catch_em)->wk;

    pl->motion_data = pPL->catch_em->motion_data;
    pl->dmg_info.set(0, 15);
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, wk->motion, NULL, 5, 1, 0);
        pl->r_no[2]++;
    case 1:
        if (MotionMove(pl, NULL)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

static void r1_broken(cEmBar* em)
{
    EM_BAR_WORK* wk = &em->wk;

    if (em->r_no[2] == 0) {
        u16* flg = GetEtcFlgPtr(wk->no, pG->room_no);
        if (flg) {
            *flg |= 1;
        }
        em->hp = 0;
        em->be_flag &= ~BE_TRANS;
        em->r_no[2]++;
    }
    em->be_flag |= 0x4000;
}

static void initYarare(cEmBar* em)
{
    EM_BAR_WORK* wk = &em->wk;

    YarareInitCube(em, 0.0f, -wk->h * 0.5f, 0.0f, wk->w * 0.5f + 50.0f, wk->h, wk->d * 0.5f + 50.0f, 0, 1);
}

void cEmBar::setEff(u8 no)
{
    wk.eff = no;
}

void cEmBar::setMotion(u32 motion)
{
    wk.motion = (void*)motion;
}

/* Bombs and the knife hit the bar at three places. */
int checkBomb(cEmBar* em)
{
    Vec pos;

    if (em->hp <= 0) {
        return 0;
    }
    cParts* parts = em->getPartsPtr(0);
    em->dmg_info.time = 1;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    if (PlBombHitCk(&pos, 500.0f) || PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 3, 500.0f)) {
        breakBar(em, 2);
        return 1;
    }
    pos.x = -400.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    if (PlBombHitCk(&pos, 500.0f) || PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 3, 500.0f)) {
        breakBar(em, 2);
        return 1;
    }
    pos.x = 400.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    if (!PlBombHitCk(&pos, 500.0f) && !PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 3, 500.0f)) {
        em->dmg_info.time = 0;
        return 0;
    }
    breakBar(em, 2);
    return 1;
}
