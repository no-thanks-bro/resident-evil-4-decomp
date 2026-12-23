#include "include_asm.h"
#include "global.h"
#include "vu0math.h"
#include "em21.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "dmg.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_set.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"
#include "sscrn.h"

/* The functions of this file in their order; Em21_R1_02 = the state r_no[1] 2. */
void Em21Init(cEm* em);
static void Em21DamageCk(cEm21* em);
static void Em21_R0_Init(cEm21* em);
static void Em21_R0_Move(cEm21* em);
static void Em21_R1_00(cEm21* em);
static void Em21_R1_01(cEm21* em);
static void Em21_R1_02(cEm21* em);
static void Em21_R1_03(cEm21* em);
static void Em21_R1_04(cEm21* em);
static void Em21_R1_05(cEm21* em);
static void Em21_R1_06(cEm21* em);
static void Em21_R1_07(cEm21* em);
static void Em21_R1_08(cEm21* em);
static bool Em21GiantCk(cEm21* em);
static void Em21ActHelp(cEm21* em);
static void Em21PlHelp(cPlayer* pl);
static void Em21PlHelpCamera(cPlayer* pl);
static void Em21RouteCk(cEm21* em);
static void Em21LeanMove(cEm21* em, float ang);
static void Em21NeckMove(cEm21* em);
static bool Em21EscapeCk(cEm21* em);
static void Em21YarareSet(cEm21* em);
static void Em21EscapeCall(cEm21* em);
static void Em21EscapePosSet(cEm21* em);
static bool Em21TrapCk(cEm21* em);
static bool Em21RunPointCk(cEm21* em);

typedef void (*Em21Func)(cEm21* em);

/* By r_no[0]. */
static Em21Func Em21_R0_tbl[] = {
    Em21_R0_Init, Em21_R0_Move, Em21_R0_Move, Em21_R0_Move, (Em21Func)Em_R0_Scenario,
};

/* By r_no[1]. */
static Em21Func Em21_R1_tbl[] = {
    Em21_R1_00, Em21_R1_01, Em21_R1_02, Em21_R1_03, Em21_R1_04, Em21_R1_05, Em21_R1_06, Em21_R1_07, Em21_R1_08,
};

static s16 Em21_parts_tbl[] = {
    0, 1, 2, 3, 4, 5, 6, 8, 7, 13, 14, 15, 16, 9, 10, 11,
    12, 17, 22, 23, 24, 25, 18, 19, 20, 21, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49,
};

/* The view while the player opens the trap. */
static CAMERA Em21_help_cam = { { { 0.0f } } };

extern "C" void _prolog()
{
    EmInitFunc = Em21Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em21Init(cEm* em)
{
    em = EmMgr.cknew<cEm21>(em);
    if (pG->room_no != 0x119) {
        em->motion.state |= 0x2200000;
        em->field_0x3b4 = 1;
    }
}

static void Em21DamageCk(cEm21* em)
{
    EM21_WORK* wk = &em->wk;
    Vec pos;

    if (!em->dmg_info.isDamage()) {
        switch (DmgMgr.hitCheck(&em->pos, &pos)) {
        case 1:
        case 4:
        case 5:
        case 7:
            em->dmg_info.time = 30;
            if (em->field_0x4bd == 2) {
                return;
            }
            em->dmg_info.time = 30; /* FAKE: a second time, without it the 30 is in another register */
            if (em->r_no[0] == 1 && em->r_no[1] == 5) {
                if (wk->trap) {
                    wk->trap->r_no[0] = 1;
                    wk->trap->r_no[1] = 4;
                    wk->trap->r_no[2] = 0;
                    wk->trap->r_no[3] = 0;
                    em->dmg_info.time = 60;
                    em->r_no[0] = 1;
                    em->r_no[1] = 7;
                    em->r_no[2] = 0;
                    em->r_no[3] = 1;
                    return;
                }
            }
            em->r_no[0] = 1;
            em->r_no[1] = 3;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
            return;
        }
    }
    if (em->dmg_info.flag) {
        em->dmg_info.flag = 0;
        if (em->field_0x4bd == 2) {
            return;
        }
        if (em->r_no[0] == 1 && em->r_no[1] == 5) {
            if (wk->trap) {
                wk->trap->r_no[0] = 1;
                wk->trap->r_no[1] = 4;
                wk->trap->r_no[2] = 0;
                wk->trap->r_no[3] = 0;
                em->dmg_info.time = 60;
                em->r_no[0] = 1;
                em->r_no[1] = 7;
                em->r_no[2] = 0;
                em->r_no[3] = 1;
                return;
            }
        }
        em->dmg_info.time = 60;
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

void cEm21::move()
{
    cEm21* em = this;
    EM21_WORK* wk = &em->wk;
    float dist;
    float dist2;

    Em21DamageCk(em);
    wk->flag &= ~2;
    if (wk->slow) {
        wk->slow--;
    }
    if (wk->escape) {
        wk->escape--;
    }
    if (pG->pl_life <= 0) {
        wk->escape = 1;
    }
    em->motion.state &= ~0x40000000;
    Em21RouteCk(em);
    Em21_R0_tbl[em->r_no[0]](em);
    if (em->r_no[0] == 0xFF) {
        EmMgr.destroy(em);
        return;
    }
    Em21NeckMove(em);
    em->partsWorldCalc();
    dist = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    EmAtCheck(em);
    em->atari_info.move();
    SatMgr.check(em, 0);
    dist2 = SQRTF(SQ_DIST_XZ(&em->pos, &em->old_pos));
    if (dist2 < dist * 0.5f) {
        wk->slow = 3;
    }
}

static void Em21_R0_Init(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    em->field_0x4c7 = 1;
    switch (em->field_0x11d) {
    case 0:
    default:
        if (em->modelInit(DataAdr(em->field_0x480, 4), DataAdr(em->field_0x480, 5)) == NULL) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    case 1:
        if (em->modelInit(DataAdr(em->field_0x480, 4), DataAdr(em->field_0x480, 6)) == NULL) {
            em->r_no[0] = 0xFF;
            return;
        }
        break;
    }
    em->setStatus(EM_STATUS_1);
    em->setStatus(EM_STATUS_B);
    em->field_0x314 = (s32)Em21_parts_tbl;
    em->hp = 1000;
    em->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 2);
    em->setTarget(0, 0.0f, 0.0f, 0.0f);
    em->atari_info.init(0.0f, -500.0f, 0.0f, 450.0f, 400.0f, 400.0f, 1000.0f, 3, 0x2000, 10);
    Em21YarareSet(em);
    wk->lean = 0.0f;
    wk->slow = 0;
    wk->neck_ang_x = 0.0f;
    wk->neck_ang_y = 0.0f;
    wk->route_dist = 100000000.0f;
    wk->trap = NULL;
    wk->voice = 0;
    switch (em->field_0x4bd) {
    default:
        em->r_no[0] = 1;
        em->r_no[1] = 0;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 1:
        em->atari_info.setPriority(cAtariInfo::PRIORITY_1);
        em->r_no[0] = 1;
        em->r_no[1] = 5;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    case 2:
        em->r_no[0] = 1;
        em->r_no[1] = 8;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        break;
    }
    MotionSetCore(em, &em->motion, EmMotion(em, 11), NULL, 0, 5, 0);
    MotionMove(em, NULL);
    Em21_R0_Move(em);
}

static void Em21_R0_Move(cEm21* em)
{
    Em21_R1_tbl[em->r_no[1]](em);
}

/* Stands and looks around. */
static void Em21_R1_00(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 11), NULL, 30, 5, 0);
        wk->timer = Rnd() % 3;
        em->r_no[2]++;
    case 1:
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[2]++;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 12), EmMotion(em, 23), 30, 1, 0);
        em->r_no[2]++;
    case 3:
        if (MotionMove(em, NULL)) {
            if (Rnd() & 1) {
                Em21EscapePosSet(em);
                em->r_no[0] = 1;
                em->r_no[1] = 1;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            } else {
                em->r_no[2] = 0;
            }
        }
        break;
    }
    if (Em21EscapeCk(em)) {
        wk->escape = 2;
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Walks to another place. */
static void Em21_R1_01(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    wk->flag |= 4;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), EmMotion(em, 13), 30, 5, 0);
        wk->timer = Rnd() % 5;
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, RAD(1.40625f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em21LeanMove(em, 0.0f);
        MotionMove(em, NULL);
        if (SQ_DIST_XZ(&em->pos, &wk->escape_pos) < 640000.0f) {
            em->r_no[0] = 1;
            em->r_no[1] = 0;
            em->r_no[2] = 2;
            em->r_no[3] = 0;
        }
        break;
    }
    if (Em21EscapeCk(em)) {
        wk->escape = 2;
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Walks to the player. */
static void Em21_R1_02(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    wk->flag |= 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 7), EmMotion(em, 13), 30, 5, 0);
        em->r_no[2]++;
    case 1:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, RAD(2.8125f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em21LeanMove(em, 0.0f);
        MotionMove(em, NULL);
        break;
    }
    if (em->pl_dist < 16000000.0f) {
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        wk->escape = 2;
        return;
    }
    if (wk->route_ang_abs < RAD(22.5f)) {
        em->r_no[0] = 1;
        em->r_no[1] = 4;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Runs away. */
static void Em21_R1_03(cEm21* em)
{
    EM21_WORK* wk = &em->wk;
    float ang;

    if (em->pl_dist < 25000000.0f) {
        wk->flag |= 2;
    }
    if (em->r_no[2] == 0) {
        RouteCkEscEm(em, pPL, &wk->target_pos);
        ang = Muku(&em->pos, &wk->target_pos, em->ang.y, PI);
        ang = ABSF(ang);
        if (ang > RAD(120.0f)) {
            em->r_no[2] = 2;
        }
        SndStop(wk->voice, 0);
        wk->voice = SndCall(8, 11, &em->pos, em->id, 0, em);
        if (!STA_CK(STATUS_FLAG_22)) {
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = em->pos;
            pG->sound_kind = 0;
        }
    }
    wk->escape = 2;
    switch (em->r_no[2]) {
    case 0:
        switch (Rnd() & 3) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 18), 3, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 19), 3, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 20), 3, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 21), 3, 5, 0);
            break;
        }
        Em21EscapeCall(em);
        wk->way_ang = GetXZAngle(&pPL->pos, &em->pos);
        wk->way_ang += fRand1_1() * RAD(90.0f);
        wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        wk->timer = Rnd() % 3 + 3;
        wk->turn_timer = Rnd() % 30 + 30;
        em->r_no[3] = Rnd() & 1;
        em->r_no[2]++;
    case 1:
        if (wk->turn_timer) {
            wk->turn_timer--;
        } else {
            wk->turn_timer = Rnd() % 15 + 15;
            wk->way_ang += fRand1_1() * RAD(45.0f);
            wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        }
        ang = Muku2(em->ang.y, wk->way_ang, RAD(4.5f));
        em->ang.y += ang;
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em21LeanMove(em, ang);
        if (wk->slow >= 4) {
            if (em->r_no[3]) {
                wk->way_ang += RAD(36.0f);
            } else {
                wk->way_ang -= RAD(36.0f);
            }
            wk->way_ang = LIMIT_ANGLE(wk->way_ang);
        }
        if (MotionMove(em, NULL)) {
            if (wk->timer) {
                wk->timer--;
            } else {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
            }
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), EmMotion(em, 22), 3, 1, 0);
        Em21EscapeCall(em);
        em->r_no[2]++;
    case 3:
        wk->timer = Rnd() % 30 + 30;
        if (em->motion.field_0xcc & 2) {
            ang = wk->slow ? RAD(4.5f) * 0.75f : RAD(4.5f);
            em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, ang);
            em->ang.y = LIMIT_ANGLE(em->ang.y);
            Em21LeanMove(em, Muku(&em->pos, &wk->target_pos, em->ang.y, PI));
        } else {
            Em21LeanMove(em, 0.0f);
        }
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
        }
        break;
    }
}

/* Watches the player from afar and barks when he looks at it. */
static void Em21_R1_04(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    wk->flag |= 2;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 11), NULL, 30, 5, 0);
        em->r_no[2]++;
    case 1:
        Em21LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            if (wk->route_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
        }
        if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) < RAD(45.0f) && em->pl_dist < 100000000.0f) {
            em->r_no[2]++;
        }
        break;
    case 2:
        switch (Rnd() & 3) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 14), 30, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 15), 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 16), 30, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 17), 30, 5, 0);
            break;
        }
        em->r_no[2]++;
    case 3:
        Em21LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 0;
            if (wk->route_ang_abs > RAD(45.0f)) {
                em->r_no[0] = 1;
                em->r_no[1] = 2;
                em->r_no[2] = 0;
                em->r_no[3] = 0;
                break;
            }
            if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > RAD(60.0f) || em->pl_dist > 144000000.0f) {
                em->r_no[2] = 0;
            }
        }
        break;
    }
    if (em->pl_dist < 25000000.0f) {
        wk->escape = 2;
        em->r_no[0] = 1;
        em->r_no[1] = 3;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
    }
}

/* Lies in a trap until the player opens it. */
static void Em21_R1_05(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 24), NULL, 0, 5, 0);
        wk->trap = NULL;
        wk->timer = Rnd() % 30 + 75;
        em->r_no[2]++;
    case 1:
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = Rnd() % 30 + 75;
            SndStop(wk->voice, 0);
            wk->voice = SndCall(8, 12, &em->pos, em->id, 0, em);
        }
        MotionMove(em, NULL);
        Em21TrapCk(em);
        if (wk->trap && wk->trap->r_no[0] == 1 && wk->trap->r_no[1] == 4) {
            em->dmg_info.time = 60;
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 1;
            return;
        }
        break;
    }
    if (em->pl_dist > 9000000.0f) {
        return;
    }
    ActBtn.set((ACTION_TYPE)0x15, (SCE_PRIORITY)5, (void*)Em21ActHelp, em, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
}

/* The player frees it. */
static void Em21_R1_06(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 25), EmMotion(em, 28), 3, 5, 0);
        if (wk->trap) {
            wk->trap->field_0x4ac |= 1;
        }
        SndStrReq(1, 14, 0x80000003, 0, 0, 0.0f);
        SCF_ON(SCENARIO_FLAG_0C);
        em->atari_info.flag &= ~0x200;
        em->hp = 0;
        em->r_no[2]++;
    case 1:
        em->dmg_info.time = 2;
        if (MotionMove(em, NULL)) {
            em->r_no[0] = 1;
            em->r_no[1] = 7;
            em->r_no[2] = 0;
            em->r_no[3] = 0;
        }
        break;
    }
}

/* Runs away out of the trap and is gone. */
static void Em21_R1_07(cEm21* em)
{
    EM21_WORK* wk = &em->wk;
    Vec goal = { -24950.0f, -400.0f, -26740.0f };
    float ang;

    em->dmg_info.time = 2;
    switch (em->r_no[2]) {
    case 0:
        EmSetDie(em);
        if (em->r_no[3]) {
            MotionSetCore(em, &em->motion, EmMotion(em, 9), EmMotion(em, 18), 3, 5, 0);
            SndStop(wk->voice, 0);
            wk->voice = SndCall(8, 11, &em->pos, em->id, 0, em);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 29), 3, 5, 0);
        }
        em->atari_info.flag |= 0x100;
        MotionMove(em, NULL);
        em->r_no[2]++;
    case 1:
        ang = wk->slow ? RAD(4.5f) * 0.75f : RAD(4.5f);
        em->ang.y += Muku(&em->pos, &goal, em->ang.y, ang);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em21LeanMove(em, Muku(&em->pos, &goal, em->ang.y, PI));
        MotionMove(em, NULL);
        if (SQ_DIST_XZ(&em->pos, &goal) < 36000000.0f) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 30), NULL, 3, 1, 0);
        em->atari_info.flag &= ~0x100;
        MotionMove(em, NULL);
        em->r_no[2]++;
    case 3:
        if (em->motion.field_0xd4 > 3.0f - 0.3f && em->motion.field_0xd4 < 3.0f + 0.3f) {
            SndCall(8, 7, &em->pos, em->id, 0, em);
        }
        Em21LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 4:
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 29), 3, 5, 0);
        MotionMove(em, NULL);
        em->r_no[2]++;
    case 5:
        Em21LeanMove(em, 0.0f);
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
        }
        break;
    case 6:
        MotionMove(em, NULL);
        em->atari_info.flag &= ~0x300;
        em->field_0x188 -= 0.1f;
        if (em->field_0x188 <= 0.0f) {
            em->field_0x188 = 0.0f;
            em->be_flag &= ~2;
            em->r_no[2]++;
        }
        break;
    }
}

/* Helps the player against the giant. */
static void Em21_R1_08(cEm21* em)
{
    EM21_WORK* wk = &em->wk;
    cEm* giant = wk->giant;
    float ang;
    float dist;

    wk->flag |= 8;
    switch (em->r_no[2]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 36), NULL, 0, 5, 0);
        em->r_no[2]++;
    case 1:
        MotionMove(em, NULL);
        if (Em21GiantCk(em)) {
            em->r_no[2]++;
        }
        break;
    case 2:
        MotionSetCore(em, &em->motion, EmMotion(em, 32), NULL, 5, 5, 0);
        wk->timer = Rnd() % 60 + 60;
        em->r_no[2]++;
    case 3:
        wk->flag |= 2;
        if (wk->timer) {
            wk->timer--;
        } else {
            wk->timer = Rnd() % 60 + 60;
            wk->voice = SndCall(8, 5, &em->pos, em->id, 0, em);
        }
        if (MotionMove(em, NULL) && !(Rnd() & 3)) {
            em->r_no[2]++;
        } else if (giant->hp <= 0) {
            em->r_no[2] = 16;
        } else if (((dist = SQ_DIST_XZ(&em->pos, &giant->pos)) < 25000000.0f && (giant->field_0x4ac & 4)) || em->dmg_info.isDamage()) {
            em->r_no[2] = 6;
        } else if ((ang = ABSF(Muku(&em->pos, &giant->pos, em->ang.y, PI))) > RAD(50.0f)) {
            em->r_no[2] = 14;
        }
        break;
    case 4:
        switch (Rnd() & 3) {
        case 0:
        default:
            MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 14), 30, 5, 0);
            break;
        case 1:
            MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 15), 30, 5, 0);
            break;
        case 2:
            MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 16), 30, 5, 0);
            break;
        case 3:
            MotionSetCore(em, &em->motion, EmMotion(em, 8), EmMotion(em, 17), 30, 5, 0);
            break;
        }
        em->r_no[2]++;
    case 5:
        wk->flag |= 2;
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 2;
        } else if (((dist = SQ_DIST_XZ(&em->pos, &giant->pos)) < 25000000.0f && (giant->field_0x4ac & 4)) || em->dmg_info.isDamage()) {
            em->r_no[2] = 6;
        } else if ((ang = ABSF(Muku(&em->pos, &giant->pos, em->ang.y, PI))) > RAD(50.0f)) {
            em->r_no[2] = 14;
        }
        break;
    case 6:
        if (Rnd() & 2) {
            MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 34), 3, 0x41, 0);
        } else {
            MotionSetCore(em, &em->motion, EmMotion(em, 31), EmMotion(em, 34), 3, 1, 0);
        }
        em->r_no[2]++;
    case 7:
        if (MotionMove(em, NULL)) {
            em->r_no[2]++;
            if (Em21RunPointCk(em)) {
                if (ABSF(Muku(&em->pos, &wk->run_pos, em->ang.y, PI)) < RAD(120.0f)) {
                    em->r_no[2] = 8;
                } else {
                    em->r_no[2] = 10;
                }
            } else {
                em->r_no[2] = 2;
            }
        }
        break;
    case 8:
        MotionSetCore(em, &em->motion, EmMotion(em, 26), EmMotion(em, 29), 3, 5, 0);
        em->r_no[2]++;
    case 9:
        wk->flag |= 2;
        ang = wk->slow ? RAD(4.5f) * 0.75f : RAD(4.5f);
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, ang);
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em21LeanMove(em, Muku(&em->pos, &wk->target_pos, em->ang.y, PI));
        MotionMove(em, NULL);
        if ((dist = SQ_DIST_XZ(&em->pos, &wk->run_pos)) < 4000000.0f) {
            if ((ang = ABSF(Muku(&em->pos, &giant->pos, em->ang.y, PI))) < RAD(100.0f)) {
                em->r_no[2] = 2;
            } else {
                em->r_no[2] = 12;
            }
        } else if (em->dmg_info.isDamage()) {
            em->r_no[2] = 6;
        }
        break;
    case 10:
        MotionSetCore(em, &em->motion, EmMotion(em, 10), EmMotion(em, 22), 3, 1, 0);
        em->r_no[2]++;
    case 11:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 8;
        } else if (em->dmg_info.isDamage()) {
            em->r_no[2] = 6;
        }
        break;
    case 12:
        MotionSetCore(em, &em->motion, EmMotion(em, 33), EmMotion(em, 35), 3, 1, 0);
        em->r_no[2]++;
    case 13:
        if (MotionMove(em, NULL)) {
            em->r_no[2] = 2;
        } else if (em->dmg_info.isDamage()) {
            em->r_no[2] = 6;
        }
        break;
    case 14:
        MotionSetCore(em, &em->motion, EmMotion(em, 38), EmMotion(em, 39), 3, 5, 0);
        em->r_no[2]++;
    case 15:
        em->ang.y += Muku(&em->pos, &wk->target_pos, em->ang.y, RAD(2.8125f));
        em->ang.y = LIMIT_ANGLE(em->ang.y);
        Em21LeanMove(em, 0.0f);
        MotionMove(em, NULL);
        if ((ang = ABSF(Muku(&em->pos, &giant->pos, em->ang.y, PI))) < RAD(20.0f)) {
            em->r_no[2] = 2;
        } else if (((dist = SQ_DIST_XZ(&em->pos, &giant->pos)) < 9000000.0f && (giant->field_0x4ac & 4)) || em->dmg_info.isDamage()) {
            em->r_no[2] = 6;
        }
        break;
    case 16:
        MotionSetCore(em, &em->motion, EmMotion(em, 37), NULL, 10, 5, 0);
        em->r_no[2]++;
    case 17:
        wk->flag |= 2;
        MotionMove(em, NULL);
        break;
    }
}

/* Looks for a giant that fights. */
static bool Em21GiantCk(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* p = EmMgr.fastAt(i);

        if (!p->isAlive()) {
            continue;
        }
        if (p->id != 0x2B) {
            continue;
        }
        if (p->hp <= 0) {
            continue;
        }
        if (p == em) {
            continue;
        }
        if (p->checkStatus(EM_STATUS_5)) {
            wk->giant = p;
            return true;
        }
    }
    return false;
}

static void Em21ActHelp(cEm21* em)
{
    pPL->dmg_info.time = 2;
    em->dmg_info.time = 2;
    SetPlDamage(em, Em21PlHelp);
    em->r_no[0] = 1;
    em->r_no[1] = 6;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
}

/* The player while he opens the trap. */
static void Em21PlHelp(cPlayer* pl)
{
    cEm* em = pl->field_0x490;

    pl->field_0x480 = pPL->field_0x490->field_0x480;
    SubScreenWait(20);
    switch (pl->r_no[2]) {
    case 0: {
        Vec pos;

        pos.x = 431.86002f;
        pos.y = 0.0f;
        pos.z = -989.88f;
        pl->ang.y = em->ang.y;
        PSMTXMultVec(em->field_0x10, &pos, &pl->pos);
        KeyStop(0x540EFCF1000);
        MotionSetCore(pl, &pl->motion, EmMotion(pl, 27), NULL, 0, 1, 0);
        pl->r_no[2]++;
    }
    case 1:
        pl->dmg_info.time = 2;
        if (MotionMove(pl, NULL)) {
            SPF_OFF(STOP_FLAG_00);
            EndPlDamage();
            pl->dmg_info.set(0, 30);
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
    Em21PlHelpCamera(pl);
}

static void Em21PlHelpCamera(cPlayer* pl)
{
    CAMERA* cam = &pG->camera;
    Vec pos;
    Vec target;

    pos.x = 2500.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSMTXMultVec(pl->field_0x10, &pos, &pos);
    pos.y += 2000.0f;
    target.x = 0.0f;
    target.y = 1000.0f;
    target.z = 1000.0f;
    PSMTXMultVec(pl->field_0x10, &target, &target);
    PosToPos(&cam->target, &target, &Em21_help_cam.target, 1.0f);
    PosToPos(&cam->pos, &pos, &Em21_help_cam.pos, 1.0f);
    Em21_help_cam.up.x = 0.0f;
    Em21_help_cam.up.y = -1.0f;
    Em21_help_cam.up.z = 0.0f;
    Em21_help_cam.distance = SQRTF(SQ_DIST(&Em21_help_cam.pos, &Em21_help_cam.target));
    Em21_help_cam.fovy = 55.0f;
    CameraSetOrientationUp(&Em21_help_cam);
    CamCtrl.extra = &Em21_help_cam;
}

/* Where it goes, and how far the player is on the way there. */
static void Em21RouteCk(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    if (em->hp <= 0) {
        return;
    }
    if (RouteCkTiming(em)) {
        return;
    }
    wk->flag &= ~1;
    if (RouteCkToPos(em, &pPL->pos, &wk->route_pos, 0, NULL)) {
        wk->flag |= 1;
    }
    wk->route_ang = Muku(&em->pos, &wk->route_pos, em->ang.y, PI);
    wk->route_ang_abs = ABSF(wk->route_ang);
    if (wk->flag & 8) {
        RouteCkToPos(em, &wk->run_pos, &wk->target_pos, 0, NULL);
        wk->target_ang = Muku(&em->pos, &wk->target_pos, em->ang.y, PI);
        wk->target_ang_abs = ABSF(wk->target_ang);
        wk->target_dist = SQ_DIST_XZ(&em->pos, &wk->run_pos);
        wk->target = NULL;
        return;
    }
    if (wk->flag & 4) {
        RouteCkToPos(em, &wk->escape_pos, &wk->target_pos, 0, NULL);
        wk->target_ang = Muku(&em->pos, &wk->target_pos, em->ang.y, PI);
        wk->target_ang_abs = ABSF(wk->target_ang);
        wk->target_dist = SQ_DIST_XZ(&em->pos, &wk->escape_pos);
        wk->target = NULL;
    } else {
        wk->target_pos = wk->route_pos;
        wk->target_ang = wk->route_ang;
        wk->target_ang_abs = wk->route_ang_abs;
        wk->target_dist = em->pl_dist;
        wk->target = pPL;
    }
    wk->flag &= ~4;
    wk->route_dist = RouteCkPosToPosDis(&em->pos, &pPL->pos);
    if (wk->escape) {
        RouteCkEscEm(em, pPL, &wk->target_pos);
    }
}

/* Leans into the turn. */
static void Em21LeanMove(cEm21* em, float ang)
{
    EM21_WORK* wk = &em->wk;
    Mtx mat;
    Vec axis;
    float lean;

    RotMatrix(em->field_0x10, em->ang);
    TransMatrix(em->field_0x10, em->pos);
    ScaleMatrix(em->field_0x10, em->sca);
    em->motion.state |= 0x40000000;
    lean = 0.0f;
    if (ang > 0.0f) {
        lean = -RAD(30.0f);
    }
    if (ang < 0.0f) {
        lean = RAD(30.0f);
    }
    ang = ABSF(ang);
    if (ang < RAD(2.8125f)) {
        lean = 0.0f;
    }
    wk->lean = wk->lean * 0.8f + lean * 0.2f;
    lean = ABSF(wk->lean);
    if (lean > 0.001f) {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        PSMTXMultVecSR(em->field_0x10, &axis, &axis);
        PSMTXRotAxisRad(mat, &axis, wk->lean);
        PSMTXConcat(mat, em->field_0x10, em->field_0x10);
    }
    TransMatrix(em->field_0x10, em->pos);
}

/* Turns its head to the giant or the player. */
static void Em21NeckMove(cEm21* em)
{
    EM21_WORK* wk = &em->wk;
    cParts* target_parts;
    cParts* parts;
    Mtx mat;
    Vec d;
    float ang;

    if (wk->giant) {
        if (wk->giant->hp <= 0) {
            target_parts = pPL->getPartsPtr(4);
        } else {
            target_parts = wk->giant->getPartsPtr(0);
        }
    } else {
        target_parts = pPL->getPartsPtr(4);
    }
    parts = em->getPartsPtr(4);
    if (wk->flag & 2) {
        ang = Muku(&em->pos, &parts->world, em->ang.y, RAD(60.0f));
        wk->neck_ang_y += Muku2(wk->neck_ang_y, ang, RAD(5.625f));
        PSVECSubtract(&target_parts->world, &parts->world, &d);
        ang = -Vu0Atan2f(d.y, SQRTF(d.x * d.x + d.z * d.z));
        if (ang > RAD(45.0f)) {
            ang = RAD(45.0f);
        }
        if (ang < -RAD(45.0f)) {
            ang = -RAD(45.0f);
        }
        wk->neck_ang_x += Muku2(wk->neck_ang_x, ang, RAD(5.625f));
    } else {
        wk->neck_ang_x *= 0.9f;
        wk->neck_ang_y *= 0.9f;
    }
    ang = wk->neck_ang_y * (1.0f / 3.0f);
    parts = em->getPartsPtr(3);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    parts = em->getPartsPtr(4);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    parts = em->getPartsPtr(5);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    ang = ABSF(wk->neck_ang_x);
    if (ang < 0.01f) {
        return;
    }
    ang = wk->neck_ang_x * (1.0f / 3.0f);
    parts = em->getPartsPtr(3);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->field_0x50, mat, parts->field_0x50);
    parts = em->getPartsPtr(4);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->field_0x50, mat, parts->field_0x50);
    parts = em->getPartsPtr(5);
    PSMTXRotRad(mat, 'x', ang);
    PSMTXConcat(parts->field_0x50, mat, parts->field_0x50);
}

/* Does something frighten it: the player close to it, a shot or a noise? */
static bool Em21EscapeCk(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    if (em->pl_dist < 2250000.0f) {
        return true;
    }
    if (em->pl_dist < 16000000.0f && wk->route_ang_abs < RAD(45.0f)) {
        return true;
    }
    if (STA_CK(STATUS_FLAG_20) && em->pl_dist < 16000000.0f) {
        return true;
    }
    if ((STA_CK(STATUS_FLAG_21) || STA_CK(STATUS_FLAG_08)) && wk->route_dist < 15000.0f) {
        return true;
    }
    if (STA_CK(STATUS_FLAG_22)) {
        float dis;
        float r;

        switch (pG->sound_kind) {
        case 0:
        default:
            r = 10000.0f;
        case 1:
            r = 15000.0f;
        }
        dis = SQ_DIST(&em->pos, &pG->sound_pos);
        if (dis < r * r) {
            return true;
        }
    }
    return false;
}

static void Em21YarareSet(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    YarareInit(em, 0.0f, -100.0f, -150.0f, 250.0f, 650.0f, 2, 5);
    YarareAdd(em, &wk->yarare[0], 0.0f, 0.0f, 0.0f, 150.0f, 100.0f, 6, 5);
    YarareAdd(em, &wk->yarare[1], 0.0f, -400.0f, 0.0f, 100.0f, 400.0f, 11, 1);
    YarareAdd(em, &wk->yarare[2], 0.0f, -400.0f, 0.0f, 100.0f, 400.0f, 15, 1);
    YarareAdd(em, &wk->yarare[3], 0.0f, -400.0f, 0.0f, 150.0f, 200.0f, 20, 1);
    YarareAdd(em, &wk->yarare[4], 0.0f, -400.0f, 0.0f, 150.0f, 200.0f, 24, 1);
}

/* The other dogs near it run away too. */
/* The other dogs near it run away too. */
static void Em21EscapeCall(cEm21* em)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* p = EmMgr.at(i);

        if (!(p->be_flag & 1)) {
            continue;
        }
        if (!(p->be_flag & 0x20)) {
            continue;
        }
        if (p->id != 0x21) {
            continue;
        }
        if (p->hp <= 0) {
            continue;
        }
        if (p == em) {
            continue;
        }
        if (p->r_no[0] != 1) {
            continue;
        }
        if (p->r_no[1] != 4 && p->r_no[1] != 0 && p->r_no[1] != 2) {
            continue;
        }
        if (SQ_DIST_XZ(&em->pos, &p->pos) > 9000000.0f) {
            continue;
        }
        p->r_no[0] = 1;
        p->r_no[1] = 3;
        p->r_no[2] = 0;
        p->r_no[3] = 0;
    }
}

/* A place some steps in front of it, not behind a wall. */
static void Em21EscapePosSet(cEm21* em)
{
    EM21_WORK* wk = &em->wk;
    Mtx mat;
    Vec pos0;
    Vec pos1;
    Vec hit;
    float ang;

    ang = fRand1_1() * RAD(90.0f) + em->ang.y;
    ang = LIMIT_ANGLE(ang);
    pos0 = em->pos;
    pos0.y += 500.0f;
    pos1.x = 0.0f;
    pos1.y = 500.0f;
    pos1.z = fRand0_1() * 3000.0f + 3000.0f;
    PSMTXRotRad(mat, 'y', ang);
    TransMatrix(mat, em->pos);
    PSMTXMultVec(mat, &pos1, &pos1);
    if (SatMgr.hitCheck(pos0, pos1, &hit, NULL, 0, 0)) {
        pos1 = hit;
    }
    wk->escape_pos = pos1;
    wk->flag |= 4;
}

/* The trap it is caught in; it moves to the place in it. */
static bool Em21TrapCk(cEm21* em)
{
    EM21_WORK* wk = &em->wk;

    if (wk->trap) {
        return false;
    }
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* p = EmMgr.at(i);

        if (!(p->be_flag & 1)) {
            continue;
        }
        if (!(p->be_flag & 0x20)) {
            continue;
        }
        if (p->id != 0x2A) {
            continue;
        }
        if (p == em) {
            continue;
        }
        if (p->field_0x11d != 0) {
            continue;
        }
        if (p->field_0x4bd == 1) {
            Vec pos;

            wk->trap = p;
            p->ang.y = em->ang.y;
            pos.x = 256.48f;
            pos.y = 0.0f;
            pos.z = -304.75f;
            PSMTXMultVec(em->field_0x10, &pos, &p->pos);
            return true;
        }
    }
    return false;
}

/* The farthest point of the room for its run around the giant. */
static bool Em21RunPointCk(cEm21* em)
{
    EM21_WORK* wk = &em->wk;
    float max = 0.0f;
    EMI_POINT* point;
    int no;

    if (pG->emi == NULL) {
        return false;
    }
    no = -1;
    for (int i = 0; i < pG->emi->num; i++) {
        point = &pG->emi->point[i];

        if (point->type != 10) {
            continue;
        }
        if (no == -1) {
            max = SQ_DIST_XZ(&em->pos, &point->pos);
            no = i;
        } else {
            float dist = SQ_DIST_XZ(&em->pos, &point->pos);

            if (dist < max) {
                continue;
            }
            max = dist;
            no = i;
        }
    }
    if (no == -1) {
        return false;
    }
    point = &pG->emi->point[no];
    wk->run_pos = point->pos;
    return true;
}
