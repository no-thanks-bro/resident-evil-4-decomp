/* The bear trap and the mine with a wire. */
#include "flag.h"
#include "global.h"
#include "vu0math.h"
#include "em2a.h"
#include "act_btn.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "ctrl11.h"
#include "ctrl12.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "espgen42.h"
#include "est.h"
#include "game.h"
#include "light.h"
#include "math.h"
#include "mes.h"
#include "motion.h"
#include "new.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sub.h"

/* The functions of this file in their order; Em2a_R1_01 = the state r_no[1] 1. */
void Em2aInit(cEm* em);
static void Em2aDamageCk0(cEm2a* em);
static void Em2aDamageCk1(cEm2a* em);
static void Em2a_R0_Init(cEm2a* em);
static void Em2a_R0_Move(cEm2a* em);
static void Em2aNoCk(cEm2a* em);
static void Em2aCatchCk(cEm2a* em);
static void Em2a_R1_00(cEm2a* em);
static void Em2a_R1_01(cEm2a* em);
static void Em2aPlCatch(cPlayer* pl);
static void Em2a_R1_02(cEm2a* em);
static void Em2aSubCatch();
static void Em2aActHelp(cEm* sub);
static void Em2aPlHelp(cPlayer* pl);
static void Em2aHelpCamera(cPlayer* pl);
static void Em2a_R1_03(cEm2a* em);
static void Em2a_R1_04(cEm2a* em);
static void Em2a_R1_05(cEm2a* em);
static void Em2a_R1_06(cEm2a* em);
static void Em2a_R1_07(cEm2a* em);
static void Em2aYarareSet(cEm2a* em);
static bool Em2aTouchCk(cEm2a* em);
static bool Em2aTouchPlCk(cEm2a* em);
static bool Em2aTouchEmCk(cEm2a* em);
static void Em2aExplode(cEm2a* em);
static void Em2aCatchCamera(cEm2a* em);
static bool Em2aCatchPlCk(cEm2a* em);
static bool Em2aCatchSubCk(cEm2a* em);

typedef void (*Em2aFunc)(cEm2a* em);

/* Does the motion show this frame now? */
#define FRAME_CK(em, no) ((em)->motion.seq_frame > (no) - 0.3f && (em)->motion.seq_frame < (no) + 0.3f)

/* The number of the last frame of a motion. */
#define LAST_FRAME(mot) ((*(u16*)(mot) & 0x3FFF) - 1)

/* By r_no[0]. */
static Em2aFunc Em2a_R0_tbl[] = { Em2a_R0_Init, Em2a_R0_Move, NULL, NULL, (Em2aFunc)Em_R0_Scenario };

/* By r_no[1]: what it looks for, what it does. */
static Em2aFunc Em2a_R1_tbl[] = {
    Em2aCatchCk, Em2a_R1_00, Em2aNoCk, Em2a_R1_01, Em2aNoCk, Em2a_R1_02, Em2aNoCk, Em2a_R1_03,
    Em2aNoCk,    Em2a_R1_04, Em2aNoCk, Em2a_R1_05, Em2aNoCk, Em2a_R1_06, Em2aNoCk, Em2a_R1_07,
};

/* It looks at the player who frees his partner. */
static CAMERA Em2a_help_cam = { { { 0.0f } } };

extern "C" void _prolog()
{
    EmInitFunc = Em2aInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em2aInit(cEm* em)
{
    EmMgr.cknew<cEm2a>(em);
}

static void Em2aDamageCk0(cEm2a* em)
{
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (em->dmg_info.kind == WEP_KICK || em->dmg_info.kind == WEP_GRE_FIRE || em->dmg_info.kind == WEP_GRE_LIGHT || em->dmg_info.kind == WEP_KLAUSER_GRE_LIGHT || em->dmg_info.kind == WEP_MINE || em->dmg_info.kind == WEP_HAND_GRE || em->dmg_info.kind == WEP_HUNK_HAND_GRE || em->dmg_info.kind == WEP_KLAUSER_BLADE) {
            return;
        }
        em->hp = 0;
        switch (em->dmg_info.kind) {
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            break;
        default:
            SndCall(8, 2, &em->pos, em->id, 0, em);
            EmDmBloodSet2(em, 0x22, 9, 0, 0, 0);
            break;
        }
        if (em->r_no[0] == 1 && em->r_no[1] == 5) {
            em->r_no[0] = 1;
            em->r_no[1] = 4;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        } else {
            GameAddPoint(LVADD_9);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
    }
}

static void Em2aDamageCk1(cEm2a* em)
{
    if (Em2aTouchCk(em)) {
        em->hp = 0;
        EmSetDie(em);
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return;
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (em->dmg_info.kind == WEP_KICK || em->dmg_info.kind == WEP_GRE_FIRE || em->dmg_info.kind == WEP_GRE_LIGHT || em->dmg_info.kind == WEP_KLAUSER_GRE_LIGHT || em->dmg_info.kind == WEP_MINE) {
            return;
        }
        switch (em->dmg_info.kind) {
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            break;
        default:
            EmDmBloodSet2(em, 0x22, 9, 0, 0, 0);
            break;
        }
        GameAddPoint(LVADD_9);
        em->hp = 0;
        EmSetDie(em);
        em->r_no[0] = 1;
        em->r_no[1] = 7;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void cEm2a::move()
{
    EM2A_WORK* w = &wk;

    if (r_no[0]) {
        switch (type) {
        case 0:
        default:
            Em2aDamageCk0(this);
            break;
        case 1:
            Em2aDamageCk1(this);
            break;
        case 2:
            Em2aDamageCk1(this);
            break;
        }
    }
    w->flag &= ~0xF;
    Em2a_R0_tbl[r_no[0]](this);
    if (r_no[0] == 0xFF) {
        EmMgr.destroy(this);
        return;
    }
    partsWorldCalc();
}

static void Em2a_R0_Init(cEm2a* em)
{
    EM2A_WORK* wk = &em->wk;
    float scale;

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
        scale = em->hp * 0.001f * 0.5f;
        em->getPartsPtr(1)->pos.z *= scale;
        em->getPartsPtr(2)->pos.z *= scale;
        break;
    case 2:
        if (em->modelInit(DataAdr(em->motion_data, 8), DataAdr(em->motion_data, 9)) == 0) {
            em->r_no[0] = 0xFF;
            return;
        }
        if (em->hp <= 0) {
            em->hp = 1;
        }
        scale = em->hp * 0.001f * 0.5f;
        em->getPartsPtr(1)->pos.z *= scale;
        em->getPartsPtr(2)->pos.z *= scale;
        break;
    }
    em->be_flag &= ~BE_FOOT_SHADOW;
    switch (em->type) {
    case 0:
    default:
        em->light_info.init2(0, 3, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 750.0f, 750.0f, 750.0f }, 2);
        em->setTarget(0, 0.0f, 300.0f, 0.0f);
        break;
    case 1:
    case 2:
        em->light_info.init2(0, 3, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 8000.0f, 8000.0f, 8000.0f }, 2);
        em->setTarget(1, 0.0f, 0.0f, 0.0f);
        break;
    }
    em->atari_info.init(0.0f, 0.0f, 0.0f, 500.0f, 400.0f, 400.0f, 1500.0f, 3, 0x2000, 10);
    em->atari_info.off();
    em->setStatus(EM_STATUS_B);
    Em2aYarareSet(em);
    wk->core_kind = 0x4A;
    EspDataLoad(DataAdr(em->motion_data, 18), 0x22, ESP_DATALOAD_FLG_0);
    wk->flag = 0;
    wk->ctrl11 = GetCtrlCtrl11();
    wk->ctrl12 = GetCtrlCtrl12();
    em->setStatus(EM_STATUS_5);
    switch (em->type) {
    case 0:
    default:
        switch (em->set_no) {
        default:
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 1:
            em->r_no[0] = 1;
            em->r_no[1] = 5;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            break;
        case 2:
            em->hp = 0;
            em->clearStatus(EM_STATUS_5);
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            break;
        }
        break;
    case 1:
        EstSet(em, -1, NULL, NULL, 0x22, 3, 0x800, wk->core_kind, em, NULL);
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 2:
        EstSet(em, -1, NULL, NULL, 0x22, 5, 0x800, wk->core_kind, em, NULL);
        em->r_no[0] = 1;
        em->r_no[1] = 6;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    Em2a_R0_Move(em);
}

static void Em2a_R0_Move(cEm2a* em)
{
    Em2a_R1_tbl[em->r_no[1] * 2](em);
    Em2a_R1_tbl[em->r_no[1] * 2 + 1](em);
}

static void Em2aNoCk(cEm2a* em)
{
}

static void Em2aCatchCk(cEm2a* em)
{
    if (!Em2aCatchPlCk(em)) {
        Em2aCatchSubCk(em);
    }
}

/* It is open. */
static void Em2a_R1_00(cEm2a* em)
{
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 1:
        break;
    }
}

/* It has caught the player. */
static void Em2a_R1_01(cEm2a* em)
{
    EM2A_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    int end;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 11), EmMotion(em, 13), 5, 1, 0);
        SndCall(8, 0, &em->pos, em->id, 0, em);
        SndCall(1, 0x39, &pPL->pos, 0, 0, pPL);
        PlSetFace(1);
        EmCatchPLSet(em, 0.0f, 0, 34.69f, 0.0f, 250.42f, Em2aPlCatch);
        wk->timer = 120;
        wk->catch_timer = 10;
        VibSetData(DataAdr(pG->core_data, 7), 7, 1);
        list->set_no = 2;
        em->r_no[2]++;
    case 1:
        if (wk->catch_timer) {
            wk->catch_timer--;
            end = EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            em->r_no[2]++;
            em->hp = 0;
        }
        if (wk->timer) {
            Em2aCatchCamera(em);
            wk->timer--;
        }
        if ((em->motion.seq_flag & 4) && pPL->dmg_info.isDamage()) {
            void* mot = EmMotion(em, 11);

            MotionSetCore(em, &em->motion, mot, NULL, 0, 1, LAST_FRAME(mot));
            MotionMove(em, NULL);
            em->r_no[2]++;
            em->hp = 0;
            break;
        }
        em->catch_pos = em->pos;
        break;
    }
}

/* What the player does in it: motions of its own file. */
static void Em2aPlCatch(cPlayer* pl)
{
    pl->motion_data = pPL->catch_em->motion_data;
    switch (pl->r_no[2]) {
    case 0:
        if (pG->pl_type == 2) {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 30), EmMotion(pl, 17), 5, 1, 0);
        } else {
            MotionSetCore(pl, &pl->motion, EmMotion(pl, 16), EmMotion(pl, 17), 5, 1, 0);
        }
        EstSet(pl, -1, NULL, NULL, 0x22, 1, 0, 0, pl, NULL);
        LifeDownSet2(pPL, 300, 0, 1);
        pl->dmg_info.set(0, 0);
        pl->r_no[2]++;
    case 1:
        if (EmCatchMotionMove(pl, 0.3f, 0.2f)) {
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

/* It has caught the partner. */
static void Em2a_R1_02(cEm2a* em)
{
    EM2A_WORK* wk = &em->wk;
    EM_LIST* list = &pG->em_list[em->list_no];
    int end;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 22), NULL, 5, 5, 0);
        SubCharSetFace(1);
        SndCall(8, 0, &em->pos, em->id, 0, em);
        EmCatchSubSet(em, pSUB, RAD(90.0f), 0, 409.6f, 0.0f, -12.87f, Em2aSubCatch);
        wk->timer = 120;
        wk->catch_timer = 10;
        em->hp = 0;
        list->set_no = 2;
        em->r_no[2]++;
    case 1:
        if (wk->catch_timer) {
            wk->catch_timer--;
            end = EmCatchMotionMove(em, 1.0f, 1.0f);
        } else {
            end = MotionMove(em, NULL);
        }
        if (end) {
            em->r_no[2]++;
        }
        em->catch_pos = em->pos;
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 23), NULL, 5, 5, 0);
        em->r_no[2]++;
    case 3:
        MotionMove(em, NULL);
        if (pSUB->dmg_info.isDamage()) {
            void* mot = EmMotion(em, 11);

            MotionSetCore(em, &em->motion, mot, NULL, 0, 1, LAST_FRAME(mot));
            MotionMove(em, NULL);
            em->hp = 0;
            break;
        }
        em->catch_pos = em->pos;
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), EmMotion(em, 25), 5, 1, 0);
        em->r_no[2]++;
    case 5:
        MotionMove(em, NULL);
        break;
    }
}

/* What the partner does in it, until the player opens it. */
static void Em2aSubCatch()
{
    cSubChar* sub = (cSubChar*)pSUB;

    sub->motion_data = sub->catch_em->motion_data;
    STA_ON(STATUS_FLAG_42);
    switch (sub->r_no[2]) {
    case 0:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 26), NULL, 5, 5, 0);
        EstSet(sub, -1, NULL, NULL, 0x22, 7, 0, 0, sub, NULL);
        LifeDownSet2(pSUB, 300, 0, 1);
        sub->dmg_info.set(0, 2);
        sub->r_no[2]++;
    case 1:
        if (EmCatchMotionMove(sub, 0.3f, 0.2f)) {
            sub->r_no[2]++;
        } else if (FRAME_CK(sub, 16.0f)) {
            sub->voiceStop();
            sub->snd_id = SndCall(8, 9, &sub->pos, sub->id, 0, sub);
        }
        break;
    case 2:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 27), NULL, 5, 5, 0);
        sub->work0 = 0;
        sub->work1 = 300;
        sub->r_no[2]++;
    case 3:
        EmCatchMotionMove(sub, 0.3f, 0.2f);
        LifeDownSet2(pSUB, 3, 0, 1);
        if (sub->pl_dist < 9000000.0f && ABSF(sub->pos.y - pPL->pos.y) < 1000.0f) {
            Vec pos0 = pPL->pos;
            Vec pos1 = sub->pos;

            pos0.y += 200.0f;
            pos1.y += 200.0f;
            if (!SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
                ActBtn.set((ACTION_TYPE)0x15, SCE_PRIORITY_5, (void*)Em2aActHelp, sub, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        if (sub->work0) {
            sub->work0--;
        } else {
            sub->work0 = Rnd() % 15 + 30;
            sub->voiceStop();
            sub->snd_id = SndCall(8, 0xE, &sub->pos, sub->id, 0, sub);
        }
        if (sub->work1) {
            sub->work1--;
        } else {
            sub->work0 = 150;
            sub->work1 = 900;
            sub->voiceSet(8, 0x17);
            cMes.MesSet(0xAC, 100, 336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->getHeight() - 9, 0x2000051, 0, 0, 4);
        }
        break;
    case 4:
        MotionSetCore(sub, &sub->motion, EmMotion(sub, 28), NULL, 5, 1, 0);
        sub->voiceStop();
        EstSet(sub, -1, NULL, NULL, 0x22, 8, 0, 0, sub, NULL);
        sub->r_no[2]++;
    case 5:
        sub->dmg_info.time = 2;
        if (MotionMove(sub, NULL)) {
            EndSubDamage();
        }
        if (FRAME_CK(sub, 108.0f)) {
            SndCall(8, 0x11, &sub->pos, sub->id, 0, sub);
        }
        if (FRAME_CK(sub, 24.0f) || FRAME_CK(sub, 59.0f)) {
            SndCall(8, 0xE, &sub->pos, sub->id, 0, sub);
        }
        break;
    }
    sub->motion_data = sub->org_motion_data;
}

/* The button to help the partner was pressed. */
static void Em2aActHelp(cEm* sub)
{
    SetPlDamage(sub->catch_em, Em2aPlHelp);
    sub->dmg_info.time = 10;
    pPL->dmg_info.time = 10;
    sub->r_no[2] = 4;
    sub->catch_em->r_no[2] = 4;
}

/* The player opens the trap in which the partner is. */
static void Em2aPlHelp(cPlayer* pl)
{
    EM2A_PL_WORK* wk = (EM2A_PL_WORK*)&pl->work0;
    cEm* em = pl->catch_em;

    pl->motion_data = em->motion_data;
    pPL->dmg_info.time = 10;
    switch (pl->r_no[2]) {
    case 0: {
        Mtx mat;
        Vec v;

        pl->ang.y = em->ang.y + RAD(90.0f);
        pl->ang.y = LIMIT_ANGLE(pl->ang.y);
        PSMTXRotRad(mat, 'y', pl->ang.y);
        TransMatrix(mat, em->pos);
        v.x = 175.38f;
        v.y = 0.0f;
        v.z = -685.31f;
        PSMTXMultVec(mat, &v, &pl->pos);
        pl->atari_info.off();
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 29), NULL, 3, 1, 0);
        pl->r_no[2]++;
        wk->timer = 0;
    }
    case 1:
        if (MotionMove(pl, NULL)) {
            pl->atari_info.on();
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        } else if (wk->timer > 0) {
            pl->atari_info.on();
        } else {
            wk->timer++;
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
    Em2aHelpCamera(pl);
}

static void Em2aHelpCamera(cPlayer* pl)
{
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;

    pos.x = 2500.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(pl->mat, &pos, &pos);
    pos.y += 2000.0f;
    target.x = 0.0f;
    target.y = 1000.0f;
    target.z = 1000.0f;
    PSMTXMultVec(pl->mat, &target, &target);
    PosToPos(&cam->target, &target, &Em2a_help_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &Em2a_help_cam.pos, 1.0f);
    Em2a_help_cam.up.x = 0.0f;
    Em2a_help_cam.up.y = -1.0f;
    Em2a_help_cam.up.z = 0.0f;
    Em2a_help_cam.distance = SQRTF(SQ_DIST(&Em2a_help_cam.pos, &Em2a_help_cam.target));
    Em2a_help_cam.fovy = 55.0f;
    CameraSetOrientationUp(&Em2a_help_cam);
    CamCtrl.SetExtraCamera(&Em2a_help_cam);
}

/* It closes. */
static void Em2a_R1_03(cEm2a* em)
{
    EM_LIST* list = &pG->em_list[em->list_no];

    switch (em->r_no[2]) {
    case 0:
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 12), EmMotion(em, 15), 0, 1, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 12), EmMotion(em, 14), 0, 1, 0);
            SndCall(8, 0, &em->pos, em->id, 0, em);
            EstSet(em, -1, NULL, NULL, 0x22, 2, 0, 0, em, NULL);
        }
        list->set_no = 2;
        em->clearStatus(EM_STATUS_5);
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    }
}

/* It is set up. */
static void Em2a_R1_04(cEm2a* em)
{
    switch (em->r_no[2]) {
    case 0: {
        EM_LIST* list = &pG->em_list[em->list_no];

        list->set_no = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 21), NULL, 0, 1, 0);
        SndCall(8, 0, &em->pos, em->id, 0, em);
        em->r_no[2]++;
    }
    case 1:
        if (MotionMove(em, NULL)) {
            em->hp = 1;
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            em->r_no[2]++;
        }
        break;
    }
}

/* It is closed until something calls it. */
static void Em2a_R1_05(cEm2a* em)
{
    switch (em->r_no[2]) {
    case 0:
        em->r_no[2]++;
    case 1:
        MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 0, 1, 0);
        MotionMove(em, NULL);
        if (em->em_flag & 1) {
            em->r_no[2]++;
        }
        break;
    case 2: {
        EM_LIST* list = &pG->em_list[em->list_no];

        list->set_no = 2;
        em->clearStatus(EM_STATUS_5);
        em->hp = 0;
        MotionSetCore(em, &em->motion, EmMotion(em, 19), EmMotion(em, 20), 0, 1, 0);
        em->r_no[2]++;
    }
    case 3:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    }
}

/* The mine waits. */
static void Em2a_R1_06(cEm2a* em)
{
    em->cCoord::matUpdate();
    em->partsMatCalc();
}

/* The mine explodes. */
static void Em2a_R1_07(cEm2a* em)
{
    EM2A_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        wk->timer = 3;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            Em2aExplode(em);
            em->r_no[2]++;
        }
        em->cCoord::matUpdate();
        em->partsMatCalc();
        break;
    }
}

static void Em2aYarareSet(cEm2a* em)
{
    EM2A_WORK* wk = &em->wk;
    float len;

    switch (em->type) {
    case 0:
    default:
        YarareInitCube(em, 0.0f, 0.0f, 0.0f, 500.0f, 200.0f, 500.0f, 0, 1);
        break;
    case 1:
    case 2:
        YarareInit(em, 0.0f, -150.0f, -100.0f, 130.0f, 300.0f, 1, 1);
        YarareAdd(em, &wk->yarare[0], 0.0f, -150.0f, 100.0f, 130.0f, 300.0f, 3, 1);
        len = ABSF(em->getPartsPtr(1)->pos.z) * 0.4f;
        YarareAdd(em, &wk->yarare[1], 0.0f, -30.0f, 0.0f, 130.0f, len, 1, 5);
        YarareAdd(em, &wk->yarare[2], 0.0f, -50.0f, len, 130.0f, len, 1, 5);
        YarareAdd(em, &wk->yarare[3], 0.0f, -70.0f, len * 2.0f, 130.0f, len, 1, 5);
        YarareAdd(em, &wk->yarare[4], 0.0f, -50.0f, len * 3.0f, 130.0f, len, 1, 5);
        YarareAdd(em, &wk->yarare[5], 0.0f, -30.0f, len * 4.0f, 130.0f, len, 1, 5);
        break;
    }
}

/* Does somebody touch the wire? */
static bool Em2aTouchCk(cEm2a* em)
{
    if (em->hp <= 0) {
        return false;
    }
    if (Em2aTouchPlCk(em)) {
        return true;
    }
    if (Em2aTouchEmCk(em)) {
        return true;
    }
    return false;
}

static bool Em2aTouchPlCk(cEm2a* em)
{
    cParts* parts0 = em->getPartsPtr(0);
    cParts* parts2 = em->getPartsPtr(2);
    float len = SQRTF(SQ_DIST(&parts0->world, &parts2->world)) + 100.0f;
    Mtx inv;
    Vec v;

    PSMTXInverse(em->mat, inv);
    PSMTXMultVec(inv, &pPL->pos, &v);
    if (v.z < 0.0f) {
        return false;
    }
    if (v.z > len) {
        return false;
    }
    if (v.x > 400.0f) {
        return false;
    }
    if (v.x < -400.0f) {
        return false;
    }
    if (v.y > 250.0f) {
        return false;
    }
    if (v.y < -2000.0f) {
        return false;
    }
    em->hp = 0;
    return true;
}

static bool Em2aTouchEmCk(cEm2a* em)
{
    cParts* parts0 = em->getPartsPtr(0);
    cParts* parts2 = em->getPartsPtr(2);
    float len = SQRTF(SQ_DIST(&parts0->world, &parts2->world)) + 100.0f;
    Mtx inv;
    Vec v;

    PSMTXInverse(em->mat, inv);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* e = EmMgr.fastAt(i);

        if (!e->isAlive()) {
            continue;
        }
        if (!IsGanado(e->id)) {
            continue;
        }
        if (e->hp <= 0) {
            continue;
        }
        if (e == em) {
            continue;
        }
        PSMTXMultVec(inv, &e->pos, &v);
        if (v.z < 0.0f) {
            continue;
        }
        if (v.z > len) {
            continue;
        }
        if (v.x > 400.0f) {
            continue;
        }
        if (v.x < -400.0f) {
            continue;
        }
        if (v.y > 250.0f) {
            continue;
        }
        if (v.y < -2000.0f) {
            continue;
        }
        return true;
    }
    return false;
}

static void Em2aExplode(cEm2a* em)
{
    EM2A_WORK* wk = &em->wk;
    bool in_water;
    float water;
    cParts* parts;
    cParts* center;
    Vec dir;
    Vec pos;

    em->hp = 0;
    EmSetDie(em);
    em->setTrans(false);
    em->clearStatus(EM_STATUS_5);
    SndCall(1, 0x14, &em->pos, em->id, 0, em);
    EffectEspDelete(0, wk->core_kind, em, NULL);
    EffectEspgenDelete(0, wk->core_kind, em);
    EffectEfmDelete(0, wk->core_kind, em);
    in_water = false;
    if (GetWaterHeight(em->pos, &water) && SatMgr.getFloor(&em->pos, NULL, 600.0f, 100000.0f, 0) < water) {
        in_water = true;
    }
    if (in_water) {
        EstSet(em, -1, NULL, NULL, 0x22, 6, 0, 0, em, NULL);
    } else {
        if (em->type == 1) {
            EstSet(em, -1, NULL, NULL, 0x22, 0, 0, 0, em, NULL);
        }
        if (em->type == 2) {
            EstSet(em, -1, NULL, NULL, 0x22, 4, 0, 0, em, NULL);
        }
    }
    parts = em->getPartsPtr(0);
    center = em->getPartsPtr(1);
    PSVECSubtract(&center->world, &parts->world, &dir);
    NORMALIZE(dir);
    PSVECScale(&dir, &dir, 2000.0f);
    PSVECAdd(&parts->world, &dir, &pos);
    PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 2, 3000.0f);
    parts = em->getPartsPtr(2);
    PSVECSubtract(&center->world, &parts->world, &dir);
    NORMALIZE(dir);
    PSVECScale(&dir, &dir, 2000.0f);
    PSVECAdd(&parts->world, &dir, &pos);
    PlWepHitCheck2(NULL, &pos, &pos, WEP_HAND_GRE, 2, 3000.0f);
}

static void Em2aCatchCamera(cEm2a* em)
{
    EM2A_WORK* wk = &em->wk;
    CAMERA* cam = &pG->camera;
    Mtx mat;
    Vec v;

    PSMTXRotRad(mat, 'y', pPL->ang.y);
    TransMatrix(mat, em->pos);
    v.x = -1200.0f;
    v.y = 1300.0f;
    v.z = -1000.0f;
    PSMTXMultVec(mat, &v, &v);
    PosToPos(&cam->pos, &v, &wk->camera.pos, 0.1f);
    v.x = 0.0f;
    v.y = 500.0f;
    v.z = -300.0f;
    PSMTXMultVec(mat, &v, &v);
    PosToPos(&cam->target, &v, &wk->camera.target, 0.1f);
    wk->camera.up.x = 0.0f;
    wk->camera.up.y = -1.0f;
    wk->camera.up.z = 0.0f;
    wk->camera.distance = SQRTF(SQ_DIST(&wk->camera.pos, &wk->camera.target));
    wk->camera.fovy = 55.0f;
    CameraSetOrientationUp(&wk->camera);
    CamCtrl.SetExtraCamera(&wk->camera);
}

/* Does the player step into it? */
static bool Em2aCatchPlCk(cEm2a* em)
{
    if (SQ_DIST_XZ(&em->pos, &pPL->pos) > 90000.0f) {
        return false;
    }
    if (pPL->dmg_info.isDamage()) {
        return false;
    }
    if (pG->pl_life <= 0) {
        return false;
    }
    if (ABSF(em->pos.y - pPL->pos.y) > 500.0f) {
        return false;
    }
    em->pos.y = pPL->pos.y;
    em->r_no[0] = 1;
    em->r_no[1] = 1;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}

/* Does the partner step into it? */
static bool Em2aCatchSubCk(cEm2a* em)
{
    if (pSUB == NULL) {
        return false;
    }
    if (pSUB->id == 2) {
        return false;
    }
    if (STA_CK(STATUS_FLAG_42)) {
        return false;
    }
    if (pSUB->dmg_info.isDamage()) {
        return false;
    }
    if (pSUB->hp <= 0) {
        return false;
    }
    if (SQ_DIST_XZ(&em->pos, &pSUB->pos) > 250000.0f) {
        return false;
    }
    if (ABSF(em->pos.y - pPL->pos.y) > 500.0f) {
        return false;
    }
    em->pos.y = pSUB->pos.y;
    em->r_no[0] = 1;
    em->r_no[1] = 2;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}
