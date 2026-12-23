#include "pl_npc.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "dmg.h"
#include "em_atck.h"
#include "em_dmg.h"
#include "em_door.h"
#include "em_window.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "obj13.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "pad.h"
#include "rnd.h"
#include "route.h"
#include "sce_at.h"
#include "shape.h"
#include "sub.h"
#include "vu0math.h"

/* A motion of the partner. */
#define NpcData(no) DataAdr(self->motion_data, no)

static cMot3Ratio face;
static Vec hide_normal;

const Vec cSubChar::atckPos = { -100.0f, 0.0f, -500.0f };
const Vec cSubChar::atckPos2 = { 300.0f, 0.0f, -500.0f };

static void plWait(cPlayer*);
static void plFall(cPlayer* pl);
static void subAction();
static int getOverPos(cSubChar* sub, tagVec& pos, tagVec& ang);
static void moveWater(cSubChar* sub);

static inline u32 isHigher(const tagVec& pos, const tagVec& to) { return pos.y - 1000.0f > to.y; }

/* By r_no[0]; 4 = the function that an enemy has set. */
static void (cSubChar::*move_tbl[])() = {
    &cSubChar::moveCore, &cSubChar::moveDamage, &cSubChar::moveDie, &cSubChar::moveBull, NULL, &cSubChar::moveEvent,
    &cSubChar::moveDijection,
};
/* By r_no[1]. */
static void (cSubChar::*core_tbl[])() = {
    &cSubChar::moveFootwork, &cSubChar::moveMove, &cSubChar::moveBehind, NULL, &cSubChar::moveKagamu,
    &cSubChar::moveBehind, &cSubChar::movePants, &cSubChar::moveDown, &cSubChar::moveFance, &cSubChar::moveFall,
    &cSubChar::moveAction, NULL, &cSubChar::moveLadder, NULL, &cSubChar::moveBack, &cSubChar::moveAux,
    &cSubChar::moveHide, &cSubChar::moveStoop, &cSubChar::moveFallWait, &cSubChar::moveLadderWait,
    &cSubChar::moveWindowWait,
};

int cSubChar::mot_ck()
{
    return hp >= 400;
}

cSubChar::cSubChar() : flag(0), state_flag(0)
{
    self = this;
    em_func = NULL;
    light = NULL;
    neckInit();
    face.init(0.0f);
    face.setKeep(0.4f);
}

cSubChar::~cSubChar()
{
    if (light) {
        if (light->isAlive()) {
            LightMgr.destroy(light);
        }
    }
    pSUB = NULL;
}

void cSubChar::init()
{
    initCloth();
    color_scale = 1;
    light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x40);
    atari_info.init(0.0f, -200.0f, 0.0f, 300.0f, 200.0f, 400.0f, 900.0f, 1, 0x1000, 10);
    if (light == NULL) {
        light = LightMgr.createBack(cLightMgr::LIT_TYPE_0, 2, 0, 0);
        if (light) {
            light->setParent(this);
        }
    }
    self->setTarget(4, 0.0f, 0.0f, 0.0f);
    self->setStatus(EM_STATUS_1);
    be_flag |= BE_CLOTH_RESET | 0x2000000;
    route_wait = 0;
    action_time = 0;
    onFlag(0x40);
    offFlag(1);
    offFlag(2);
    offFlag(8);
    aux_end_func = NULL;
    aux_func = NULL;
    atari_info.on();
    snd_id = 0;
    field_0x9f0 = pos;
    if (pG->sub_costume == 2) {
        YarareInit(this, 0.0f, -100.0f, 0.0f, 200.0f, 100.0f, 2, 1);
        YarareAdd(this, &yarare_add[0], 0.0f, 0.0f, 0.0f, 200.0f, 130.0f, 3, 1);
        YarareAdd(this, &yarare_add[1], -20.0f, -300.0f, 30.0f, 120.0f, 300.0f, 19, 1);
        YarareAdd(this, &yarare_add[2], 20.0f, -300.0f, 30.0f, 120.0f, 300.0f, 23, 1);
        YarareAdd(this, &yarare_add[3], 0.0f, 0.0f, 50.0f, 150.0f, 110.0f, 5, 1);
    } else {
        YarareInit(this, 0.0f, -30.0f, 0.0f, 140.0f, 100.0f, 2, 1);
        YarareAdd(this, &yarare_add[0], 0.0f, 0.0f, 0.0f, 150.0f, 130.0f, 3, 1);
        YarareAdd(this, &yarare_add[1], -20.0f, -300.0f, 0.0f, 120.0f, 300.0f, 19, 1);
        YarareAdd(this, &yarare_add[2], 20.0f, -300.0f, 0.0f, 120.0f, 300.0f, 23, 1);
    }
    if (mot_ck()) {
        MotionSetCore(self, &self->motion, (void*)NpcData(21), NULL, 0, 5, 0);
    } else {
        MotionSetCore(self, &self->motion, (void*)NpcData(113), NULL, 0, 5, 0);
    }
    motionMove();
    bust_pos[0] = getPartsPtr(29)->pos;
    bust_pos[1] = getPartsPtr(30)->pos;
    bust_pos[2] = getPartsPtr(26)->pos;
    motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
}

void cSubChar::move()
{
    if (flag & 1) {
        return;
    }
    hp = pG->sub_life;
    mot_base.adjust();
    STA_OFF(STATUS_FLAG_2F);
    STA_OFF(STATUS_FLAG_42);
    STA_OFF(STATUS_FLAG_3C);
    pl_status = PlGetStatus();
    dmgCheck();
    damageCheck();
    if (r_no[0] == 4) {
        em_func();
    } else {
        (this->*move_tbl[r_no[0]])();
    }
    if (action_time) {
        action_time--;
    }
    backCheckMove();
    neckCtrl();
    moveFace();
    mot_base.move();
    shadowCtrl();
    partsWorldCalc();
    EmAtCheck(this);
    SatMgr.check(this, 0);
    atari_info.move();
    PartsWorldPosCalc(this);
    seqSeCtrl();
    moveCloth();
    moveBust();
    if (face_info) {
        ShapeMove(face_info);
    }

    float height;
    if (GetWaterHeight(pos, &height) && height > pos.y) {
        moveWater(this);
    }
    if (pG->sub_costume == 2 && *(u16*)r_no != 0x400 && !(pl_status & 0x10)) {
        cParts* p = getPartsPtr(85);

        if (p) {
            if (p->ang.x == RAD(50.0f)) {
                SndCall(8, 0x4A, &p->world, id, 0, NULL);
            }
            if (p->ang.x > 0.0f) {
                p->ang.x -= PI / 18.0f;
                if (p->ang.x <= 0.0f) {
                    p->ang.x = 0.0f;
                }
            }
        }
    }
}

void cSubChar::moveCore()
{
    analyze();
    (this->*core_tbl[r_no[1]])();
    if (pG->pl_life <= 0) {
        switch (r_no[1]) {
        case SUB_R1_FOOTWORK:
        case SUB_R1_MOVE:
        case SUB_R1_BEHIND:
        case 3:
        case SUB_R1_BEHIND2:
        case SUB_R1_PANTS:
        case SUB_R1_BACK:
            setRno(SUB_R0_DIJECTION, 0, 0, 0);
            dmg_info.set(0, 0x80);
            break;
        }
    }
}

void cSubChar::moveFootwork()
{
    u32 mot;
    u32 seq;
    u32 back;

    switch (r_no[2]) {
    case 0:
        if (r_no[3] == 1) {
            if (mot_ck()) {
                mot = NpcData(21);
                seq = NpcData(82);
            } else {
                mot = NpcData(113);
                seq = 0;
            }
            MotionSetCore(self, &self->motion, (void*)mot, (void*)seq, 0, 4, 0);
            self->motionMove();
        }
        if (mot_ck()) {
            flag &= ~4;
        } else {
            flag |= 4;
        }
        work0 = 0;
        if (!ckFlag(8)) {
            atari_info.on();
        }
        if (ckFlag(8)) {
            if (next_dist > 400.0f) {
                setRno(SUB_R0_CORE, SUB_R1_MOVE, 0, 0);
                return;
            }
            r_no[2] = 50;
            break;
        }
        r_no[2] = 1;
    case 1:
        if (mot_ck()) {
            mot = NpcData(21);
            seq = NpcData(82);
            back = NpcData(27);
        } else {
            mot = NpcData(113);
            seq = 0;
            back = 0;
        }
        MotionSetCore(self, &self->motion, (void*)mot, (void*)seq, 20, 4, 0);
        backCheckSet((void*)back);
        work_count = Rnd();
        if (work_count < 60) {
            work_count += 60;
        }
        r_no[2] = 2;
    case 2:
        neckSet(pPL->pos);
        if (--work_count == 255 && !checkBackEm()) {
            if (next_ang > 5.0f * PI / 6.0f || next_ang < -5.0f * PI / 6.0f) {
                work_count = 60;
                r_no[2] = 20;
            } else if (next_ang > PI / 6.0f || next_ang < -PI / 6.0f) {
                work_count = 6;
                r_no[2] = 10;
            } else {
                work_count = Rnd();
                if (work_count < 100) {
                    work_count += 100;
                }
                r_no[2] = 30;
            }
        }
        break;
    case 10:
        if (next_ang < -PI / 16.0f) {
            if (mot_ck()) {
                mot = NpcData(56);
                seq = NpcData(96);
            } else {
                mot = NpcData(119);
                seq = NpcData(126);
            }
            MotionSetCore(self, &self->motion, (void*)mot, (void*)seq, 7, 5, 0);
            self->r_no[2] = 11;
        } else if (next_ang > PI / 16.0f) {
            if (mot_ck()) {
                mot = NpcData(57);
                seq = NpcData(97);
            } else {
                mot = NpcData(118);
                seq = NpcData(125);
            }
            MotionSetCore(self, &self->motion, (void*)mot, (void*)seq, 7, 5, 0);
            self->r_no[2] = 12;
        } else {
            self->r_no[2] = 1;
        }
        break;
    case 11:
        if (next_ang >= -PI / 16.0f) {
            self->r_no[2] = 1;
        }
        break;
    case 12:
        if (next_ang < PI / 16.0f) {
            self->r_no[2] = 1;
        }
        break;
    case 20:
        if (mot_ck()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(29), (void*)NpcData(86), 7, 5, 0);
        } else {
            MotionSetCore(self, &self->motion, (void*)NpcData(117), NULL, 7, 5, 0);
        }
        self->r_no[2] = 31;
    case 21:
        if (self->motion.seq_frame >= self->motion.seq_max_frame - 1) {
            self->r_no[2] = 1;
        }
        break;
    case 30:
        setFace(2);
        if (!ckFlag(4)) {
            flag |= 4;
            MotionSetCore(self, &self->motion, (void*)NpcData(28), NULL, 7, 5, 0);
            r_no[2] = 31;
        } else {
            neckSet(pPL->pos);
            r_no[3] = Rnd();
            if (r_no[3] < 60) {
                work_count += 60;
            }
            r_no[2] = 32;
        }
    case 31:
        if (self->motion.seq_frame >= self->motion.seq_max_frame - 1 || checkBackEm()) {
            setFace(4);
            self->r_no[2] = 1;
        }
        break;
    case 32:
        neckSet(pPL->pos);
        if (--r_no[3] == 0 || checkBackEm()) {
            r_no[3] = 0;
            setFace(4);
            self->r_no[2] = 1;
        }
        break;
    case 40:
        if (self->motion.seq_frame >= self->motion.seq_max_frame - 1) {
            self->r_no[2] = 0;
        }
        break;
    case 50:
        MotionSetCore(this, &motion, (void*)NpcData(70), NULL, 7, 1, 0);
        r_no[2] = 51;
    case 51:
        if (self->motion.seq_frame >= self->motion.seq_max_frame - 1) {
            MotionSetCore(this, &motion, (void*)NpcData(71), NULL, 7, 5, 0);
            r_no[2] = 52;
        }
        break;
    case 52:
        break;
    }
    motionMove();
    if (ckFlag(2) && ckState(this, 0x200) && !ckState(this, 2)) {
        if (++work0 > 150) {
            work0 = 0;
            voiceSet(8, 2);
        }
    }
    backCheckCtrlFootwork();
    if (ckState(this, 4)) {
        setRno(SUB_R0_CORE, SUB_R1_PANTS, 0, 0);
        return;
    }
    if (ckState(this, 0x10)) {
        setRno(SUB_R0_CORE, SUB_R1_KAGAMU, 0, 0);
        return;
    }
    if (plDownCheck()) {
        setRno(SUB_R0_CORE, SUB_R1_STOOP, 0, 0);
        return;
    }
    if (!ckState(this, 2) && ckState(this, 1)) {
        setRno(SUB_R0_CORE, SUB_R1_DOWN, 0, 0);
        return;
    }
    if (ckFlag(2)) {
        return;
    }
    if (pl_status & 0x40000) {
        return;
    }
    if (route_wait) {
        if (--route_wait == 0) {
            checkAnotherRoute();
        }
        return;
    }
    if (pl_status & 0x400) {
        return;
    }
    if (ckState(this, 0x100)) {
        return;
    }
    if (STA_CK(STATUS_FLAG_30) && ckState(this, 2)) {
        setRno(SUB_R0_CORE, SUB_R1_DOWN, 0, 0);
        return;
    }
    if (STA_CK(STATUS_FLAG_41) && ckState(this, 2)) {
        if (r_no[2] < 50 || r_no[2] >= 60) {
            r_no[2] = 50;
        }
        return;
    }
    if (pl_status & 0x20000 && next_dist < 1000.0f) {
        return;
    }
    if (readyCheck()) {
        setRno(SUB_R0_CORE, SUB_R1_MOVE, 0, 0);
        return;
    }
    switch (actCheck()) {
    default:
        if (!(pl_status & 0x41F)) {
            break;
        }
        if (self->ckFlag(8) && !ckState(self, 0x40)) {
            self->mot_frame = 0;
            self->mot_hokan = 5;
            self->setRno(0, 1, 0, 0);
        } else if (next_dist > 1100.0f || action_time) {
            self->mot_frame = 0;
            self->mot_hokan = 5;
            self->setRno(0, 1, 0, 0);
        }
        break;
    case 5:
    case 6:
        break;
    case 7:
        setRno(SUB_R0_CORE, SUB_R1_BEHIND, 0, 0);
        break;
    case 8:
        setRno(SUB_R0_CORE, SUB_R1_ACTION, 0, 0);
        break;
    case 9:
        setRno(SUB_R0_CORE, SUB_R1_LADDER, 0, 0);
        break;
    }
}

void cSubChar::moveMove()
{
    static float stop_dist = 310.0f;

    switch (self->r_no[2]) {
    case 0:
        work_count = 0;
        if (next_ang > 5.0f * PI / 6.0f || next_ang < -5.0f * PI / 6.0f) {
            if (!(flag & 0x10) && (ckPlRun() || next_dist > 3000.0f)) {
                MotionSetCore(this, &motion, (void*)NpcData(41), (void*)NpcData(91), 7, 5, 0);
                self->r_no[3] = 3;
            } else {
                MotionSetCore(this, &motion, (void*)NpcData(41), (void*)NpcData(91), 7, 5, 0);
                self->r_no[3] = 2;
            }
        } else {
            if (!(flag & 0x10) && (ckPlRun() || next_dist > 3000.0f)) {
                MotionSetCore(this, &motion, (void*)NpcData(40), (void*)NpcData(90), 7, 4, 0);
                self->r_no[3] = 1;
            } else {
                MotionSetCore(this, &motion, (void*)NpcData(39), (void*)NpcData(89), 7, 4, 0);
                self->r_no[3] = 0;
            }
        }
        checkAnotherRoute();
        if (!(flag & 8)) {
            atari_info.on();
        }
        motion2.blend_ratio = 0.0f;
        back_check_mode = 0;
        back_check_step = 0;
        back_check_wait = 30;
        self->r_no[2] = 1;
    case 1:
        if (self->r_no[3] < 2) {
            ang.y += Muku(&pos, &next_pos, ang.y, RAD(12.0f));
        }
        if (!self->motionMove()) {
            break;
        }
        self->r_no[2] = 2;
    case 2:
        switch (r_no[3]) {
        case 2:
            r_no[3] = 0;
        case 0:
            if (mot_ck()) {
                MotionSetCore(this, &motion, (void*)NpcData(22), (void*)NpcData(83), 7, 4, 0);
                backCheckSet((void*)NpcData(24));
            } else {
                MotionSetCore(this, &motion, (void*)NpcData(114), (void*)NpcData(121), 7, 4, 0);
                backCheckSet(NULL);
            }
            break;
        case 3:
            self->r_no[3] = 1;
        case 1:
            if (mot_ck()) {
                MotionSetCore(this, &motion, (void*)NpcData(25), (void*)NpcData(85), 7, 4, 0);
                backCheckSet((void*)NpcData(26));
            } else {
                MotionSetCore(this, &motion, (void*)NpcData(116), (void*)NpcData(123), 7, 4, 0);
                backCheckSet(NULL);
            }
            break;
        }
        self->r_no[2] = 3;
    case 3:
        motionMove();
        switch (self->r_no[3]) {
        case 0:
            if (!(flag & 0x10) && (ckPlRun() || next_dist > 3000.0f)) {
                mot_frame = (int)(pPL->motion.seq_frame * 100.0f / pPL->motion.seq_max_frame);
                mot_hokan = 3;
                r_no[2] = 2;
                r_no[3] = 1;
            }
            break;
        case 1:
            if (flag & 0x10 || (!ckPlRun() && next_dist < 550.0f)) {
                mot_frame = (int)(pPL->motion.seq_frame * 100.0f / pPL->motion.seq_max_frame);
                mot_hokan = 3;
                r_no[2] = 2;
                r_no[3] = 0;
            }
            break;
        }
        if (next_dist > 400.0f || flag & 8 || action_time) {
            ang.y += Muku(&pos, &next_pos, ang.y, RAD(12.0f));
        } else if (pl_status & 4) {
            ang.y += Muku2(ang.y, LIMIT_ANGLE(pPL->ang.y + PI), RAD(6.0f));
        } else {
            ang.y += Muku2(ang.y, pPL->ang.y, RAD(6.0f));
        }
        if (flag & 8 || action_time) {
            if (next_dist <= 400.0f) {
                motion.flag &= ~1;
                r_no[2] = 4;
                work0 = 0;
            }
        } else if (next_dist <= 400.0f) {
            if (pPL->r_no[0] == PL_R0_MOVE && (pPL->r_no[1] == PL_R1_STAND || pPL->r_no[1] == PL_R1_TURN)) {
                next_dist = 0.0f;
                setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
            } else if (pPL->r_no[0] == 4) {
                next_dist = 0.0f;
                setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
            }
        }
        break;
    case 4:
        motionMove();
        work0++;
        if (next_dist < 50.0f || work0 > 6) {
            setPos(next_pos);
            if (go_ang == 193.0f) {
                setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
                state_flag |= 0x40;
            } else {
                r_no[2] = 10;
            }
        }
        break;
    case 10:
        if (Muku2(ang.y, go_ang, PI) < 0.0f) {
            MotionSetCore(self, &self->motion, (void*)NpcData(56), (void*)NpcData(96), 4, 5, 0);
            r_no[2] = 11;
        } else {
            MotionSetCore(self, &self->motion, (void*)NpcData(57), (void*)NpcData(97), 4, 5, 0);
            r_no[2] = 12;
        }
        motionMove();
        break;
    case 11:
        motionMove();
        if (Muku2(ang.y, go_ang, PI) > 0.0f) {
            ang.y = go_ang;
            state_flag |= 0x40;
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    case 12:
        motionMove();
        if (Muku2(ang.y, go_ang, PI) < 0.0f) {
            ang.y = go_ang;
            state_flag |= 0x40;
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
    backCheckCtrlMove();
    if (ckFlag(8) || ckFlag(0x10)) {
        Vec speed;
        Vec turn;

        MotionGetSpeed(this, &motion, 0, &speed, &turn);
        MotionAddSpeed(this, &motion, &speed, &turn);
    } else if (r_no[2] == 4) {
        Vec speed;

        PSVECSubtract(&next_pos, &pos, &speed);
        PSVECScale(&speed, &speed, 0.4f);
        PSVECAdd(&pos, &speed, &pos);
    } else if (r_no[3] < 2) {
        float speed;

        if (self->r_no[3] == 0) {
            if (next_dist > 600.0f) {
                speed = 100.0f;
            } else if (next_dist <= stop_dist) {
                speed = 0.0f;
            } else {
                speed = (next_dist - stop_dist) * 100.0f / (600.0f - stop_dist);
            }
        } else {
            if (next_dist > 600.0f) {
                speed = 160.0f;
            } else if (next_dist <= stop_dist) {
                speed = 0.0f;
            } else {
                speed = (next_dist - stop_dist) * 160.0f / (600.0f - stop_dist);
            }
        }
        movePos(next_pos, speed);
    }
    if (work_count < 250) {
        work_count++;
    }
    if (ckState(this, 4)) {
        setRno(SUB_R0_CORE, SUB_R1_PANTS, 0, 0);
        return;
    }
    if (ckState(this, 0x10)) {
        setRno(SUB_R0_CORE, SUB_R1_KAGAMU, 0, 0);
        return;
    }
    if (STA_CK(STATUS_FLAG_41) && ckState(this, 2)) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 50, 0);
        return;
    }
    if (!ckState(this, 2) && ckState(this, 1)) {
        setRno(SUB_R0_CORE, SUB_R1_DOWN, 0, 0);
        return;
    }
    if (STA_CK(STATUS_FLAG_30) && ckState(this, 2)) {
        setRno(SUB_R0_CORE, SUB_R1_DOWN, 0, 0);
        return;
    }
    if (ckFlag(2)) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        return;
    }
    if (ckState(this, 0x100)) {
        return;
    }
    if (route_wait) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        return;
    }
    if (pl_status & 0x400 && !ckFlag(8)) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        return;
    }
    if (pl_status & 0x40000) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        return;
    }
    if (pl_status & 0x20000 && next_dist < 1000.0f && !ckFlag(8)) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        return;
    }
    switch (actCheck()) {
    case 1:
        setRno(SUB_R0_CORE, SUB_R1_FENCE, 0, 0);
        break;
    case 2:
        setRno(SUB_R0_CORE, SUB_R1_FENCE, 0, 1);
        break;
    case 3:
        state_flag |= 0x80;
        setRno(SUB_R0_CORE, SUB_R1_FALL_WAIT, 0, 0);
        break;
    case 4:
        setRno(SUB_R0_CORE, SUB_R1_WINDOW_WAIT, 0, 0);
        break;
    case 7:
        setRno(SUB_R0_CORE, SUB_R1_BEHIND, 0, 0);
        break;
    case 8:
        setRno(SUB_R0_CORE, SUB_R1_ACTION, 0, 0);
        break;
    case 9:
        setRno(SUB_R0_CORE, SUB_R1_LADDER, 0, 0);
        break;
    case 11:
        setRno(SUB_R0_CORE, SUB_R1_LADDER_WAIT, 0, 0);
        break;
    }
}

int cSubChar::readyOkCheck()
{
    if (pl_status & 0x10) {
        if (!(GetDistance(&pPL->pos, &pos) > 550.0f * 550.0f)) {
            return SatMgr.hitCheck(pPL->parts->world, parts->world, NULL, NULL, 0, 0) == 0;
        }
    }
    return 0;
}

void cSubChar::moveBehind()
{
    const Vec* ofs;

    switch (PlGetWeaponNo()) {
    default:
        ofs = &atckPos;
        break;
    case WEP_LAUNCHER:
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        ofs = &atckPos2;
        break;
    }
    if (!(pl_status & 0x10)) {
        work0 = 1;
    }
    switch (r_no[2]) {
    case 0:
        MotionSetCore(self, &self->motion, (void*)NpcData(32), NULL, 3, 5, 0);
        yarare_add[0].r = 1.0f;
        yarare_add[0].h = 1.0f;
        yarare_add[3].r = 1.0f;
        yarare_add[3].h = 1.0f;
        atari_info.off();
        STA_OFF(STATUS_FLAG_2E);
        flag |= 0x100;
        work0 = 0;
        r_no[2] = 1;
    case 1:
        if (!(pl_status & 0x10)) {
            r_no[2] = 20;
        }
        if (motionMove()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(33), NULL, 3, 5, 0);
            r_no[2] = 2;
        }
        break;
    case 2:
        motionMove();
        if (STA_CK(STATUS_FLAG_2E)) {
            STA_OFF(STATUS_FLAG_2E);
            if (!(pl_status & 0x2080)) {
                r_no[2] = 10;
            }
        }
        if (work0) {
            r_no[2] = 20;
        } else if (flag & 2) {
            r_no[2] = 20;
        }
        break;
    case 10:
        setHand(1);
        MotionSetCore(this, &motion, (void*)NpcData(35), NULL, 7, 5, 0);
        r_no[2] = 11;
    case 11:
        if (pl_status & 0x2080) {
            r_no[2] = 20;
        } else if (GetDistance(&pos, &pPL->pos) > 1000.0f * 1000.0f) {
            r_no[2] = 20;
        } else if (work0) {
            r_no[2] = 20;
        } else if (motionMove()) {
            setHand(0);
            MotionSetCore(self, &self->motion, (void*)NpcData(33), NULL, 3, 5, 0);
            motionMove();
            r_no[2] = 2;
        }
        break;
    case 20:
        MotionSetCore(self, &self->motion, (void*)NpcData(34), NULL, 3, 5, 0);
        STA_OFF(STATUS_FLAG_2E);
        yarare_add[0].r = 200.0f;
        yarare_add[0].h = 130.0f;
        yarare_add[3].r = 150.0f;
        yarare_add[3].h = 110.0f;
        atari_info.on();
        flag &= ~0x100;
        inSat();
        atari_info.set(300.0f, 200.0f, -10);
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 40, 0);
        break;
    }
    if (r_no[2] < 20 && pl_status & 0x10) {
        behind_pos = *ofs;
        behind_pos.z -= pPL->wep->getAngle() * (1.0f / PI) * 300.0f;
        PSMTXMultVec(pPL->mat, &behind_pos, &behind_pos);
        pos.x = pos.x * 0.7f + behind_pos.x * 0.3f;
        pos.z = pos.z * 0.7f + behind_pos.z * 0.3f;
        ang.y += Muku2(ang.y, pPL->ang.y, RAD(18.0f));
    }
}

void cSubChar::moveKagamu()
{
    if (pG->sub_costume == 2) {
        switch (self->r_no[2]) {
        case 0:
            MotionSetCore(self, &self->motion, (void*)NpcData(21), (void*)NpcData(82), 10, 4, 0);
            self->r_no[2]++;
        case 1: {
            cParts* p = getPartsPtr(85);

            if (p) {
                if (p->ang.x == 0.0f) {
                    SndCall(8, 0x4A, &p->world, id, 0, NULL);
                }
                if (p->ang.x < RAD(50.0f)) {
                    p->ang.x += PI / 9.0f;
                    if (p->ang.x >= RAD(50.0f)) {
                        p->ang.x = RAD(50.0f);
                        SndCall(8, 0x4B, &p->world, id, 0, NULL);
                    }
                }
            }
            self->motionMove();
            if (pl_status & 0x10) {
                self->work0 = 0;
            } else if (++self->work0 > 2) {
                self->r_no[2]++;
            }
            break;
        }
        case 2:
            self->motionMove();
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
            break;
        }
    } else {
        switch (self->r_no[2]) {
        case 0:
            if (mot_ck()) {
                self->motionSet(NpcData(21), 10, 0, 1, 0);
            } else {
                self->motionSet(NpcData(113), 10, 0, 1, 0);
            }
            self->r_no[3] = 0;
            self->r_no[2] = 1;
        case 1:
            self->motionMove();
            if (++self->r_no[3] > 5) {
                self->r_no[2] = 2;
            }
            break;
        case 2:
            MotionSetCore(self, &self->motion, (void*)NpcData(70), NULL, 1, 5, 0);
            self->r_no[2] = 3;
            field_0x530 = self->pos.y;
            self->atari_info.offOba();
        case 3:
            if (self->motion.seq_frame > 7.7f && self->motion.seq_frame < 8.3f) {
                state_flag |= 0x20;
            }
            if (self->motionMove()) {
                MotionSetCore(self, &self->motion, (void*)NpcData(71), NULL, 3, 5, 0);
                self->r_no[2] = 4;
            }
            break;
        case 4:
            self->motionMove();
            if (Key.on & 0x810) {
                self->work0 = 0;
            } else if (++self->work0 > 30) {
                MotionSetCore(self, &self->motion, (void*)NpcData(72), NULL, 3, 5, 0);
                self->atari_info.onOba();
                self->r_no[2] = 5;
            }
            break;
        case 5:
            if (self->motion.seq_frame > 11.7f && self->motion.seq_frame < 12.3f) {
                state_flag &= ~0x20;
            }
            if (self->motionMove()) {
                setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
            }
            break;
        }
    }
}

void cSubChar::movePants()
{
    switch (self->r_no[2]) {
    case 0:
        MotionSetCore(self, &self->motion, (void*)NpcData(36), NULL, 7, 5, 0);
        voiceSet(8, 22);
        self->r_no[2] = 1;
    case 1:
        if (MotionMove(self, NULL)) {
            MotionSetCore(self, &self->motion, (void*)NpcData(37), NULL, 7, 5, 0);
            self->r_no[2] = 2;
        }
        ang.y += Muku(&pos, &pPL->pos, ang.y, RAD(18.0f));
        break;
    case 2:
        MotionMove(self, NULL);
        ang.y += Muku(&pos, &pPL->pos, ang.y, RAD(18.0f));
        if (!(state_flag & 4)) {
            self->r_no[2] = 3;
            self->r_no[3] = 0;
        }
        break;
    case 3:
        MotionMove(self, NULL);
        ang.y += Muku(&pos, &pPL->pos, ang.y, RAD(18.0f));
        if (state_flag & 4) {
            self->r_no[2] = 2;
        } else if (++self->r_no[3] > 30) {
            MotionSetCore(self, &self->motion, (void*)NpcData(38), NULL, 7, 5, 0);
            self->r_no[2] = 4;
        }
        break;
    case 4:
        if (MotionMove(self, NULL)) {
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
}

void cSubChar::moveDown()
{
    switch (r_no[2]) {
    case 0:
        MotionSetCore(this, &motion, (void*)NpcData(70), NULL, 7, 5, 0);
        state_flag |= 0x20;
        self->r_no[2] = 1;
    case 1:
        if (motionMove()) {
            self->r_no[2] = 2;
        }
        break;
    case 2:
        MotionSetCore(this, &motion, (void*)NpcData(71), NULL, 7, 1, 0);
        r_no[2] = 3;
    case 3:
        if ((!ckState(this, 2) && ckState(this, 1)) || STA_CK(STATUS_FLAG_30)) {
            r_no[3] = 40;
        } else if (r_no[3]) {
            r_no[3]--;
        }
        if (r_no[3] == 0) {
            MotionSetCore(this, &motion, (void*)NpcData(72), NULL, 7, 5, 0);
            r_no[2] = 4;
        }
        motionMove();
        break;
    case 4:
        if (motionMove()) {
            state_flag &= ~0x20;
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
}

int cSubChar::getScrActionPoint(tagVec& p, tagVec& dir, u32 attr)
{
    Vec from = { 0.0f, 400.0f, 0.0f };
    PSVECAdd(&from, &pos, &from);
    Vec to = { 0.0f, 400.0f, 1000.0f };
    Vec normal;
    Vec hit;

    PSMTXMultVec(mat, &to, &to);
    int ret = SatMgr.hitCheck(from, to, NULL, &normal, 0, 0);
    if (!(ret & 0x1000000) || !(ret & attr)) {
        return 0;
    }
    PSVECScale(&normal, &to, -1000.0f);
    PSVECAdd(&to, &pos, &to);
    to.y += 400.0f;
    ret = SatMgr.hitCheck(from, to, &hit, &normal, 0, 0);
    if (!(ret & 0x1000000) || !(ret & attr)) {
        return 0;
    }
    PSVECScale(&normal, &to, 300.0f);
    PSVECAdd(&to, &hit, &to);
    to.y = pos.y;
    p = to;
    dir.x = dir.z = 0.0f;
    dir.y = Vu0Atan2f(-normal.x, -normal.z);
    return 1;
}

void cSubChar::moveFance()
{
    Vec p;
    Vec dir;

    switch (self->r_no[2]) {
    case 0:
        if (self->r_no[3] == 0) {
            if (!getScrActionPoint(p, dir, 0x20)) {
                setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
                return;
            }
        } else {
            p = pos;
            dir.x = 0.0f;
            dir.y = work_f;
            dir.z = 0.0f;
        }
        mot_base.set(this, p, dir, 10);
        MotionSetCore(self, &self->motion, (void*)NpcData(47), (void*)NpcData(106), 7, 5, 0);
        self->atari_info.offSca();
        atari_info.setPriority(cAtariInfo::PRIORITY_2);
        self->dmg_info.set(0, 0x80);
        self->cCoord::matUpdate();
        self->r_no[2] = 1;
    case 1:
        STA_ON(STATUS_FLAG_3C);
        if (self->motionMove()) {
            self->atari_info.onSca();
            atari_info.setPriority(cAtariInfo::PRIORITY_0);
            self->dmg_info.clear();
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
}

int cSubChar::landCheck()
{
    Vec from = { 0.0f, 2000.0f, 0.0f };
    Vec hit;
    Vec normal;

    PSVECAdd(&from, &pos, &from);
    if (SatMgr.hitCheck(from, pos, &hit, &normal, 0, 0)) {
        pos.y = hit.y;
        return 1;
    }
    return 0;
}

static void plWait(cPlayer*)
{
}

/* The player falls together with the partner. */
static void plFall(cPlayer* pl)
{
    pl->motion_data = pPL->catch_em->motion_data;
    switch (pl->r_no[1]) {
    case PL_R1_STAND:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pl->motion_data, 65), (void*)DataAdr(pl->motion_data, 107), 0, 5, 0);
        pl->wep->setTrans(false, 0);
        pl->r_no[1] = 1;
    case PL_R1_WALK:
        if (pl->motionMove()) {
            pl->wep->setTrans(true, 0);
            pl->endAction(0);
            EndPlDamage();
        }
        break;
    }
    pl->motion_data = pl->org_motion_data;
}

void cSubChar::moveFall()
{
    switch (r_no[2]) {
    case 0:
        getOverPos(this, pPL->pos, pPL->ang);
        pPL->ang.y += 1.5f * PI;
        pPL->ang.y = LIMIT_ANGLE(pPL->ang.y);
        pPL->cCoord::matUpdate();
        SetPlDamage(this, plWait);
        pPL->dmg_info.set(0, 0x80);
        motionSet(state_flag & 0x80 ? NpcData(73) : NpcData(74), 3, 0, 0x201, 0);
        state_flag &= ~0x80;
        atari_info.off();
        dmg_info.set(0, 0x80);
        flag |= 0x20;
        action_time = 0;
        r_no[2] = 1;
    case 1:
        motionMove();
        if (self->motion.seq_frame >= 41.0f) {
            r_no[2] = 4;
        }
        break;
    case 4:
        pPL->atari_info.off();
        atari_info.onOba();
        atari_info.offSca();
        atari_info.setPriority(cAtariInfo::PRIORITY_3);
        ang.y = pPL->ang.y - 1.5f * PI;
        ang.y = LIMIT_ANGLE(ang.y);
        PSMTXMultVec(pPL->mat, &(Vec){ -501.4f, 3200.0f, 106.0f }, &pos);
        setPos(pos);
        SetPlDamage(this, plFall);
        pPL->dmg_info.set(0, 0x80);
        MotionSetCore(self, &self->motion, (void*)NpcData(66), (void*)NpcData(98), 7, 5, 0);
        atari_info.offSca();
        r_no[2] = 5;
    case 5:
        if (pG->sub_costume == 2) {
            if (self->motion.seq_frame > 10.7f && self->motion.seq_frame < 11.3f) {
                SndCall(8, 0x43, &pos, id, 0, NULL);
            }
            if (self->motion.seq_frame > 12.7f && self->motion.seq_frame < 13.3f) {
                SndCall(8, 0x45, &pos, id, 0, NULL);
            }
        }
        if (motionMove()) {
            atari_info.on();
            atari_info.setPriority(cAtariInfo::PRIORITY_0);
            dmg_info.clear();
            flag &= ~0x20;
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
}

void cSubChar::moveAction()
{
    u32 mot;
    u32 seq;

    switch (r_no[2]) {
    case 0:
        switch (work0) {
        case 0:
        default:
            mot = NpcData(30);
            seq = NpcData(87);
            break;
        case 1:
            mot = NpcData(31);
            seq = NpcData(88);
            break;
        case 2:
            mot = self->regist_mot;
            seq = self->regist_seq;
            break;
        case 3:
            mot = NpcData(74);
            seq = NpcData(127);
            break;
        case 4:
            mot = NpcData(75);
            seq = NpcData(95);
            break;
        }
        switch (work0) {
        default:
            r_no[2] = 1;
            break;
        case 3:
            r_no[2] = 2;
            break;
        case 4:
            r_no[2] = 4;
            work_f = getJumpAdjY();
            break;
        }
        MotionSetCore(self, &self->motion, (void*)mot, (void*)seq, 3, 0x101, 0);
        atari_info.off();
        dmg_info.set(0, 0x80);
    case 1:
    case 3:
        STA_ON(STATUS_FLAG_3C);
        if (motionMove()) {
            atari_info.on();
            dmg_info.clear();
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    case 2:
        STA_ON(STATUS_FLAG_3C);
        motionMove();
        if (self->motion.seq_frame >= 40.0f) {
            if (landCheck()) {
                atari_info.on();
                MotionSetCore(self, &self->motion, (void*)NpcData(48), (void*)NpcData(93), 0, 0x101, 0);
                motionMove();
                r_no[2] = 3;
            }
        }
        break;
    case 4:
        STA_ON(STATUS_FLAG_3C);
        if (self->motion.seq_frame <= 9.0f) {
            jumpAdjust();
        }
        if (self->motion.seq_frame >= 35.0f && self->motion.seq_frame <= 44.0f) {
            pos.y += work_f * 0.1f;
        }
        if (motionMove()) {
            atari_info.on();
            dmg_info.clear();
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
}

void cSubChar::moveLadder()
{
    u32 mot;
    u32 seq;

    STA_ON(STATUS_FLAG_3C);
    switch (r_no[2]) {
    case 0:
        if (work0) {
            mot = NpcData(79);
            seq = NpcData(103);
        } else {
            mot = NpcData(76);
            seq = NpcData(100);
        }
        MotionSetCore(self, &self->motion, (void*)mot, (void*)seq, 3, 5, 0);
        flag |= 0x20;
        r_no[2] = 1;
    case 1:
        if (motionMove()) {
            r_no[2] = 2;
        }
        break;
    case 2:
        if (work0) {
            mot = NpcData(80);
            seq = NpcData(104);
        } else {
            mot = NpcData(77);
            seq = NpcData(101);
        }
        MotionSetCore(self, &self->motion, (void*)mot, (void*)seq, 3, 5, 0);
        r_no[2] = 3;
    case 3:
        if (motionMove()) {
            if (--work1 <= 0) {
                r_no[2] = 4;
            }
        }
        break;
    case 4:
        if (work0) {
            mot = NpcData(81);
            seq = NpcData(105);
        } else {
            mot = NpcData(78);
            seq = NpcData(102);
        }
        MotionSetCore(self, &self->motion, (void*)mot, (void*)seq, 3, 5, 0);
        r_no[2] = 5;
    case 5:
        if (motionMove()) {
            atari_info.on();
            dmg_info.clear();
            flag &= ~0x20;
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
}

float cSubChar::getJumpAdjY()
{
    Vec p;

    p.x = -front_norm.x;
    p.y = front_norm.y;
    p.z = -front_norm.z;
    PSVECScale(&p, &p, 3800.0f);
    PSVECAdd(&p, &front_cross, &p);
    p.y += 1500.0f;

    float y = SatMgr.getFloor(&p, NULL, 600.0f, 100000.0f, 0) - pos.y;
    if (ABSF(y) > 1500.0f) {
        return 0.0f;
    }
    return y;
}

void cSubChar::jumpAdjust()
{
    Vec from;
    Vec to;

    from.x = 300.0f;
    from.y = 300.0f;
    from.z = 0.0f;
    PSMTXMultVec(mat, &from, &from);
    to.x = 300.0f;
    to.y = 300.0f;
    to.z = 800.0f;
    PSMTXMultVec(mat, &to, &to);
    if (!(SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x80000)) {
        from.x = -35.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        PSMTXMultVecSR(mat, &from, &from);
        PSVECAdd(&pos, &from, &pos);
    }
    from.x = -300.0f;
    from.y = 300.0f;
    from.z = 0.0f;
    PSMTXMultVec(mat, &from, &from);
    to.x = -300.0f;
    to.y = 300.0f;
    to.z = 800.0f;
    PSMTXMultVec(mat, &to, &to);
    if (!(SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x80000)) {
        from.x = 35.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        PSMTXMultVecSR(mat, &from, &from);
        PSVECAdd(&pos, &from, &pos);
    }
}

void cSubChar::moveBack()
{
    switch (r_no[2]) {
    case 0:
        if (mot_ck()) {
            motionSet(NpcData(23), 8, 0, 1, 0);
        } else {
            motionSet(NpcData(115), 8, 0, 1, 0);
        }
        r_no[3] = 0;
        r_no[2] = 1;
    case 1:
        motionMove();
        if (++r_no[3] > 30) {
            r_no[2] = 2;
        }
        ang.y += Muku(&pos, &pPL->pos, ang.y, RAD(18.0f));
        break;
    case 2:
        if (mot_ck()) {
            motionSet(NpcData(21), 8, 0, 1, 0);
        } else {
            motionSet(NpcData(113), 8, 0, 1, 0);
        }
        r_no[2] = 3;
        break;
    case 3:
        motionMove();
        break;
    }
    if (!STA_CK(STATUS_FLAG_30)) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
    }
}

void cSubChar::moveAux()
{
    aux_func(this);
}

int cSubChar::checkArriveHide(tagVec& to)
{
    Vec from;
    Vec hit;
    Vec dir;
    Vec p;

    from.x = pos.x;
    from.y = hide_pos.y;
    from.z = pos.z;
    if (!(SatMgr.hitCheck(from, to, &hit, &hide_normal, 0, 0) & 8)) {
        return 0;
    }
    work_f = Vu0Atan2f(-hide_normal.x, -hide_normal.z);
    dir.x = 0.0f;
    dir.y = work_f;
    dir.z = 0.0f;
    from.x = 300.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    RotVector(&from, &dir, &from);
    PSVECAdd(&from, &pos, &from);
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 500.0f;
    RotVector(&p, &dir, &p);
    PSVECAdd(&from, &p, &p);
    from.y = p.y = hide_pos.y;
    if (!(SatMgr.hitCheck2(from, p, NULL, NULL, 0, 0) & 8)) {
        return 0;
    }
    from.x = -300.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    RotVector(&from, &dir, &from);
    PSVECAdd(&from, &pos, &from);
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 500.0f;
    RotVector(&p, &dir, &p);
    PSVECAdd(&from, &p, &p);
    from.y = p.y = hide_pos.y;
    if (!(SatMgr.hitCheck2(from, p, NULL, NULL, 0, 0) & 8)) {
        return 0;
    }
    hide_pos = hit;
    return 1;
}

void cSubChar::moveHide()
{
    static Vec side = { 1.0f, 0.0f, 0.0f };
    Vec to;
    Vec ofs;
    u32 mot;
    u32 seq;
    int flag;
    u32 is_low;
    float dir;

    switch (r_no[2]) {
    case 0:
        atari_info.on();
        this->flag &= ~0x102;
        hide_pos.y += 300.0f;
        dir = Muku(&pos, &hide_pos, ang.y, PI);
        if (ABSF(dir) > RAD(120.0f)) {
            if (mot_ck()) {
                mot = NpcData(29);
                seq = NpcData(86);
            } else {
                mot = NpcData(117);
                seq = 0;
            }
            flag = 4;
            r_no[2] = 2;
        } else if (ABSF(dir) > RAD(60.0f)) {
            if (mot_ck()) {
                mot = NpcData(25);
                seq = NpcData(85);
            } else {
                mot = NpcData(116);
                seq = 0;
            }
            flag = 4;
            r_no[2] = 1;
        } else {
            if (mot_ck()) {
                mot = NpcData(25);
                seq = NpcData(85);
            } else {
                mot = NpcData(116);
                seq = 0;
            }
            flag = 4;
            r_no[2] = 5;
        }
        MotionSetCore(this, &motion, (void*)mot, (void*)seq, 7, flag, 0);
        motionMove();
        r_no[2] = 1;
        break;
    case 1:
        dir = Muku(&pos, &hide_pos, ang.y, RAD(36.0f));
        self->ang.y += dir;
        if (ABSF(dir) < PI / 7.0f) {
            r_no[2] = 5;
        }
        motionMove();
        break;
    case 2:
        if (motionMove()) {
            r_no[2] = 5;
        }
        break;
    case 5:
        if (mot_ck()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(25), (void*)NpcData(85), 7, 5, 0);
        } else {
            MotionSetCore(self, &self->motion, (void*)NpcData(116), NULL, 7, 5, 0);
        }
        work3 = 0;
        r_no[2] = 6;
        break;
    case 6:
        is_low = pos.y + 1000.0f < hide_pos.y;
        RouteCkToPos(this, &hide_pos, &to, is_low | 2, &route_height);
        self->ang.y += Muku(&pos, &to, ang.y, RAD(12.0f));
        work3++;
        if (checkArriveHide(hide_pos)) {
            ang.y = work_f;
            work1 = 0;
            r_no[2] = 10;
        } else if (work3 > 300) {
            STA_OFF(STATUS_FLAG_14);
            self->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            atari_info.on();
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        motionMove();
        break;
    case 10:
        MotionSetCore(self, &self->motion, (void*)NpcData(47), (void*)NpcData(106), 7, 5, 0);
        cCoord::matUpdate();
        PSVECScale(&hide_normal, &to, 400.0f);
        PSVECAdd(&to, &hide_pos, &to);
        pos.x = to.x;
        pos.z = to.z;
        atari_info.onOba();
        self->atari_info.setPriority(cAtariInfo::PRIORITY_3);
        atari_info.offSca();
        dmg_info.set(0, 0x80);
        work_f = getAdjustX(8) * 0.1f;
        work2 = 10;
        r_no[2] = 11;
    case 11:
        if (work_f != 0.0f && work2) {
            PSMTXMultVecSR(self->mat, &side, &ofs);
            PSVECScale(&ofs, &ofs, work_f);
            PSVECSubtract(&pos, &ofs, &pos);
            work2--;
        }
        if (motionMove()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(70), NULL, 7, 0, 0);
            STA_ON(STATUS_FLAG_14);
            work2 = 6;
            r_no[2] = 12;
        }
        break;
    case 12:
        if (motionMove()) {
            r_no[3] = 10;
            r_no[2] = 13;
        }
        break;
    case 13:
        motionMove();
        if (--r_no[3] == 0) {
            ang.y = LIMIT_ANGLE(ang.y + PI);
            MotionSetCore(self, &self->motion, (void*)NpcData(71), NULL, 7, 0, 0);
            r_no[2] = 14;
        }
        break;
    case 14:
        motionMove();
        if (work1) {
            MotionSetCore(self, &self->motion, (void*)NpcData(72), NULL, 7, 5, 0);
            work1 = motion.seq_max_frame - 3;
            r_no[2] = 15;
        }
        break;
    case 15:
        if (work1 > 0) {
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 200.0f / (motion.seq_max_frame - 3);
            PSMTXMultVecSR(mat, &ofs, &ofs);
            PSVECAdd(&pos, &ofs, &pos);
            work1--;
        }
        if (motionMove()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(47), (void*)NpcData(106), 7, 5, 0);
            r_no[2] = 16;
        }
        break;
    case 16:
        if (motionMove()) {
            STA_OFF(STATUS_FLAG_14);
            self->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            atari_info.on();
            dmg_info.clear();
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
}

void cSubChar::moveStoop()
{
    if (!plDownCheck()) {
        work0 = 1;
    }
    switch (r_no[2]) {
    case 0:
        MotionSetCore(this, &motion, (void*)NpcData(42), NULL, 7, 5, 0);
        work0 = 0;
        r_no[2] = 1;
    case 1:
        if (motionMove()) {
            MotionSetCore(this, &motion, (void*)NpcData(43), NULL, 7, 5, 0);
            state_flag |= 0x20;
            r_no[2] = 2;
        }
        break;
    case 2:
        if (work0 && !(flag & 2)) {
            r_no[2] = 3;
        }
        motionMove();
        break;
    case 3:
        MotionSetCore(this, &motion, (void*)NpcData(44), NULL, 7, 5, 0);
        state_flag &= ~0x20;
        r_no[2] = 4;
        break;
    case 4:
        if (motionMove()) {
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }
}

void cSubChar::moveFallWait()
{
    float dir;

    switch (r_no[2]) {
    case 0:
        work3 = 0;
        voice_wait = 0;
        if (mot_ck()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(22), (void*)NpcData(83), 7, 5, 0);
            backCheckSet((void*)NpcData(24));
        } else {
            MotionSetCore(self, &self->motion, (void*)NpcData(114), NULL, 7, 5, 0);
            backCheckSet(NULL);
        }
        work1 = 0;
        if (!action_time) {
            action_ang = Vu0Atan2f(front_norm.x, front_norm.z) + PI;
            action_ang = LIMIT_ANGLE(action_ang);
        }
        work0 = 5;
        r_no[2] = 1;
    case 1:
        motionMove();
        dir = Muku2(self->ang.y, action_ang, RAD(18.0f));
        self->ang.y += dir;
        if (work0) {
            work0--;
        }
        if (ABSF(dir) < RAD(9.0f) && work0 == 0) {
            if (state_flag & 0x80 || checkSatAttr(500.0f) & 0x100010) {
                Vec v = { 17441.0f, 9000.0f, -5714.0f };

                v.y = pSUB->pos.y;
                if (pG->room_no == 0x111 && GetDistance(pSUB->pos, v) < 200.0f * 200.0f) {
                    r_no[2] = 30;
                } else {
                    work0 = -1;
                    r_no[2] = 10;
                }
            } else {
                r_no[2] = 30;
            }
        }
        break;
    case 10:
        if (mot_ck()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(21), (void*)NpcData(82), 7, 5, 0);
        } else {
            MotionSetCore(self, &self->motion, (void*)NpcData(113), NULL, 7, 5, 0);
        }
        work2 = 0;
        r_no[2] = 11;
    case 11:
        motionMove();
        if (state_flag & 4) {
            r_no[2] = 20;
        }
        break;
    case 20:
        MotionSetCore(self, &self->motion, (void*)NpcData(36), NULL, 7, 0, 0);
        voiceSet(8, 22);
        self->r_no[2] = 21;
    case 21:
        if (MotionMove(self, NULL)) {
            MotionSetCore(self, &self->motion, (void*)NpcData(37), NULL, 7, 4, 0);
            self->r_no[2] = 22;
        }
        break;
    case 22:
        MotionMove(self, NULL);
        if (!(state_flag & 4)) {
            self->r_no[2] = 23;
            self->r_no[3] = 0;
        }
        break;
    case 23:
        MotionMove(self, NULL);
        if (state_flag & 4) {
            self->r_no[2] = 22;
        } else if (++self->r_no[3] > 30) {
            MotionSetCore(self, &self->motion, (void*)NpcData(38), NULL, 7, 0, 0);
            self->r_no[2] = 24;
        }
        break;
    case 24:
        if (MotionMove(self, NULL)) {
            self->r_no[2] = 10;
        }
        break;
    case 30:
        if (mot_ck()) {
            motionSet(NpcData(23), 8, 0, 1, 0);
        } else {
            motionSet(NpcData(115), 8, 0, 1, 0);
        }
        r_no[2] = 31;
    case 31:
        if (motionMove()) {
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    }

    Vec p;

    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 1300.0f;
    PSMTXMultVec(mat, &p, &p);
    p.y = SatMgr.getFloor(&p, NULL, 600.0f, 100000.0f, 0) + 300.0f;
    if (GetDistance(&p, &pPL->pos) > 5000.0f * 5000.0f) {
        if (++voice_wait == 300) {
            voiceSet(8, 20);
            voice_wait = 0;
        }
    } else if (voice_wait < 150) {
        voice_wait++;
    }
    if (work1 == 0) {
        if (work0 == -1 && *(u16*)pPL->r_no != 0xE00) {
            work1 = 1;
        }
    }
    if (work1 != 0 && GetDistance(&p, &pPL->pos) < 3000.0f * 3000.0f
        && !SatMgr.hitCheck(p, pPL->parts->world, NULL, NULL, 0, 0)
        && !SatMgr.hitCheck(pPL->parts->world, p, NULL, NULL, 0, 0)
        && !EmHitCheck(NULL, NULL, &p, &pPL->parts->world, 1)) {
        ActBtn.set(ACTION_TYPE_CATCH, SCE_PRIORITY_6, (void*)subAction, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
        work3 = 1;
    }
    if (!SatMgr.hitCheck(parts->world, pPL->parts->world, NULL, NULL, 0, 0) || ABSF(p.y - pos.y) < 900.0f) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        state_flag &= ~0x80;
    }
}

void cSubChar::moveLadderWait()
{
    switch (r_no[2]) {
    case 0:
        if (mot_ck()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(28), NULL, 7, 5, 0);
            r_no[2] = 2;
        } else {
            MotionSetCore(self, &self->motion, (void*)NpcData(113), NULL, 7, 5, 0);
            r_no[2] = 1;
        }
        break;
    case 1:
        motionMove();
        break;
    case 2:
        motionMove();
        break;
    }
    if (SatMgr.hitCheck(parts->world, pPL->parts->world, NULL, NULL, 0, 0) == 0 &&
        SatMgr.hitCheck(pPL->parts->world, parts->world, NULL, NULL, 0, 0) == 0) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
    }
}

void cSubChar::moveWindowWait()
{
    switch (r_no[2]) {
    case 0:
        if (mot_ck()) {
            MotionSetCore(self, &self->motion, (void*)NpcData(28), NULL, 7, 5, 0);
            r_no[2] = 2;
        } else {
            MotionSetCore(self, &self->motion, (void*)NpcData(113), NULL, 7, 5, 0);
            r_no[2] = 1;
        }
        work0 = 0;
        break;
    case 1:
        motionMove();
        break;
    case 2:
        motionMove();
        break;
    }
    if (pG->room_no == 0x11C) {
        if (++work0 < 60) {
            return;
        }
    }
    if (SatMgr.hitCheck(parts->world, pPL->parts->world, NULL, NULL, 0, 0) == 0 &&
        SatMgr.hitCheck(pPL->parts->world, parts->world, NULL, NULL, 0, 0) == 0) {
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
    }
}

int cSubChar::checkSatAttr(float dist)
{
    Vec from = pos;
    Vec to;

    from.y += 300.0f;
    to.x = 0.0f;
    to.y = 300.0f;
    to.z = dist;
    PSMTXMultVec(mat, &to, &to);
    return SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0);
}

/* How far he has to go to the side until what is in front of him has the attribute on its whole width. */
float cSubChar::getAdjustX(u32 attr)
{
    static float width = 550.0f;
    static float height = 300.0f;
    Vec from;
    Vec to;
    Vec from0;
    Vec to0;
    Vec step;
    int i;

    from.x = 0.0f;
    from.y = height;
    from.z = 0.0f;
    PSMTXMultVec(self->mat, &from, &from);
    from0 = from;
    to.x = 0.0f;
    to.y = height;
    to.z = 1000.0f;
    PSMTXMultVec(self->mat, &to, &to);
    to0 = to;
    step.x = width / 10.0f;
    step.y = 0.0f;
    step.z = 0.0f;
    PSMTXMultVecSR(self->mat, &step, &step);
    for (i = 1; i <= 10; i++) {
        if (!(SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & attr)) {
            return width - width * i / 10.0f;
        }
        PSVECAdd(&from, &step, &from);
        PSVECAdd(&to, &step, &to);
    }
    from = from0;
    to = to0;
    for (i = 1; i <= 10; i++) {
        if (!(SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & attr)) {
            return -width - -width * i / 10.0f;
        }
        PSVECSubtract(&from, &step, &from);
        PSVECSubtract(&to, &step, &to);
    }
    return 0.0f;
}

void cSubChar::moveDamage()
{
    u32 mot;

    if (aux_end_func) {
        aux_end_func(this);
        return;
    }
    mot = 0;
    switch (r_no[1]) {
    case 0:
        beginDamage();
        yarare_add[0].r = 200.0f;
        yarare_add[0].h = 130.0f;
        yarare_add[3].r = 150.0f;
        yarare_add[3].h = 110.0f;
        atari_info.on();
        if (pG->sub_costume == 2) {
            switch (work0) {
            case 7:
                work0 = 8;
                break;
            case 9:
                work0 = 10;
                break;
            }
        }
        switch (work0) {
        case 0:
        case 2:
        case 4:
            mot = NpcData(49);
            break;
        case 1:
        case 3:
        case 5:
            mot = NpcData(50);
            break;
        case 6:
            mot = 0;
            break;
        case 7:
            mot = NpcData(53);
            EstSet(self, -1, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 6 : 5, 0, 0, self, NULL);
            break;
        case 8:
            mot = NpcData(53);
            EstSet(self, -1, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 6 : 5, 0, 0, self, NULL);
            break;
        case 9:
        case 10:
            mot = NpcData(52);
            EstSet(self, -1, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 8 : 7, 0, 0, self, NULL);
            break;
        case 11:
            mot = NpcData(109);
            atari_info.off();
            break;
        }
        if (pG->sub_costume == 2) {
            if (pG->room_no == 0x200 || pG->room_no == 0x118) {
                atari_info.offOba();
            }
            MotionSetCore(self, &self->motion, (void*)mot, NULL, 3, 0, 0);
        } else {
            MotionSetCore(self, &self->motion, (void*)mot, NULL, 3, 1, 0);
        }
        setFace(1);
        self->voiceSet(8, 9);
        self->r_no[1] = 1;
    case 1:
        if (self->motion.seq_frame >= 10.0f && work0 == 11 && landCheck()) {
            atari_info.on();
            MotionSetCore(self, &self->motion, (void*)NpcData(110), NULL, 3, 1, 0);
            EstSet(self, -1, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 10 : 9, 0, 0, self, NULL);
            r_no[1] = 10;
            if (pG->sub_costume == 2) {
                work0 = 8;
                r_no[1] = 5;
            }
        }
        if (self->motionMove()) {
            switch (work0) {
            default:
                setFace(0);
                setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
                break;
            case 6:
            case 7:
            case 9:
                r_no[1] = 2;
                break;
            case 8:
            case 10:
                r_no[1] = 5;
                break;
            case 11:
                r_no[1] = 7;
                break;
            }
        }
        break;
    case 2:
        if (MotionMove(self, NULL)) {
            if (work0 == 7 || work0 == 9) {
                pG->sub_life = hp = 0;
            }
        }
        break;
    case 5:
        if (work0 == 8) {
            mot = NpcData(54);
        } else {
            mot = NpcData(55);
        }
        if (pG->sub_costume == 2) {
            MotionSetCore(self, &self->motion, (void*)mot, NULL, 3, 0, 0);
        } else {
            MotionSetCore(self, &self->motion, (void*)mot, NULL, 3, 1, 0);
        }
        r_no[1] = 6;
    case 6:
        if (motionMove()) {
            endDamage();
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    case 7:
        motionMove();
        break;
    case 10:
        motionMove();
        break;
    }
}

void cSubChar::moveDie()
{
    switch (r_no[1]) {
    case 0:
        CamCtrl.deleteAttachCamera(pPL->motion.attach_camera, pPL);
        if (state_flag & 0x20) {
            MotionSetCore(self, &self->motion, (void*)NpcData(51), (void*)NpcData(128), 3, 0x81, 50);
        } else {
            MotionSetCore(self, &self->motion, (void*)NpcData(51), (void*)NpcData(128), 3, 0x81, 0);
            EstSet(this, -1, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 4 : 3, 0, 0, this, NULL);
        }
        voiceSet(8, 13);
        atari_info.parts_no = 4;
        r_no[1] = 1;
    case 1:
        if (motionMove()) {
            atari_info.off();
            r_no[1] = 2;
        }
        break;
    default:
        motionMove();
        break;
    }
}

void cSubChar::moveBull()
{
    aux_func(this);
}

void cSubChar::moveEvent()
{
    Vec to;
    u32 is_low;

    switch (r_no[1]) {
    case 0:
        MotionMove(this, NULL);
        break;
    case 2:
        break;
    case 1:
        switch (r_no[2]) {
        case 0:
            if (mot_ck()) {
                MotionSetCore(self, &self->motion, (void*)NpcData(25), (void*)NpcData(85), 10, 5, 0);
            } else {
                MotionSetCore(self, &self->motion, (void*)NpcData(116), (void*)NpcData(123), 10, 5, 0);
            }
            motion.flag &= ~1;
            r_no[2] = 1;
        case 1: {
            is_low = pos.y + 1000.0f < hide_pos.y;
            RouteCkToPos(this, &hide_pos, &to, is_low, &route_height);
            float dir = Muku(&pos, &to, ang.y, PI / 7.0f);

            ang.y += dir;
            if (ABSF(dir) < RAD(12.0f)) {
                if (mot_ck()) {
                    MotionSetCore(self, &self->motion, (void*)NpcData(25), (void*)NpcData(85), 10, 5, 0);
                } else {
                    MotionSetCore(self, &self->motion, (void*)NpcData(116), (void*)NpcData(123), 10, 5, 0);
                }
                r_no[2] = 2;
            }
            break;
        }
        case 2:
            is_low = pos.y + 1000.0f < hide_pos.y;
            RouteCkToPos(this, &hide_pos, &to, is_low, &route_height);
            ang.y += Muku(&pos, &to, ang.y, RAD(18.0f));
            if (GetDistance(pos, hide_pos) < 500.0f * 500.0f) {
                if (mot_ck()) {
                    MotionSetCore(self, &self->motion, (void*)NpcData(21), (void*)NpcData(82), 7, 5, 0);
                } else {
                    MotionSetCore(self, &self->motion, (void*)NpcData(113), NULL, 7, 5, 0);
                }
                setRno(SUB_R0_EVENT, 0, 0, 0);
            }
            break;
        }
        motionMove();
        break;
    }
    partsWorldCalc();
    EmAtCheck(this);
    SatMgr.check(this, 0);
    atari_info.move();
    PartsWorldPosCalc(this);
    seqSeCtrl();
    moveCloth();
}

void cSubChar::moveDijection()
{
    switch (r_no[1]) {
    case 0:
        MotionSetCore(this, &motion, (void*)NpcData(70), NULL, 7, 5, 0);
        r_no[1] = 1;
        break;
    case 1:
        if (motionMove()) {
            r_no[1] = 2;
        }
        break;
    case 2:
        MotionSetCore(this, &motion, (void*)NpcData(71), NULL, 7, 5, 0);
        r_no[2] = 3;
        break;
    case 3:
        motionMove();
        break;
    }
}

void cSubChar::movePos(tagVec& to, float dist)
{
    float y = Muku(&pos, &to, 0.0f, PI);
    Vec v = { 0.0f, 0.0f, dist };
    Vec dir = { 0.0f, y, 0.0f };

    RotVector(&v, &dir, &v);
    PSVECAdd(&pos, &v, &pos);
}

void cSubChar::neckInit()
{
    neck_on = 0;
    neck_ang.x = 0.0f;
    neck_ang.y = 0.0f;
    neck_ang.z = 0.0f;
}

void cSubChar::neckCtrl()
{
    cParts* p = getPartsPtr(3);

    p->flag |= 0x40000000;
    bool off = false;
    if (pPL->pl_flag & 2) {
        off = true;
    }
    if (neck_on == 0 || (blend_motion && blend_motion->blend_ratio != 0.0f) || off || pG->sub_life <= 0) {
        neck_ang.y += Muku2(neck_ang.y, 0.0f, RAD(9.0f));
    } else {
        if (neck_on > 0) {
            neck_on--;
        }
        float y = ang.y + neck_ang.y;
        neck_ang.y += Muku(&pos, &pPL->pos, y, RAD(6.0f));
        if (neck_ang.y > RAD(45.0f)) {
            neck_ang.y = RAD(45.0f);
        } else if (neck_ang.y < -RAD(45.0f)) {
            neck_ang.y = -RAD(45.0f);
        }
    }
    p->add_ang.y = neck_ang.y;
    neck_on = 0;
}

void cSubChar::neckSet(const tagVec& p)
{
    neck_target = p;
    neck_on = 1;
}

int cSubChar::actCheck()
{
    if (readyOkCheck()) {
        return 7;
    }
    if (fanceCheck()) {
        return 1;
    }
    switch (windowCheck()) {
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    }
    if (SubLadderClimbCk(this)) {
        return 5;
    }
    if (doorCheck()) {
        return 6;
    }
    if (actionCheck()) {
        return 8;
    }
    if (ladder2Check()) {
        return 9;
    }
    if (fallLadderCheck()) {
        return 11;
    }
    return 0;
}

/* Does the player aim in his direction? */
static inline int isAimed(cSubChar* sub)
{
    if (sub->flag & 8) {
        return 0;
    }
    if (!(sub->pl_status & 0x10)) {
        return 0;
    }
    if (ABSF(GetXZAngleLocal(&pPL->pos, &sub->pos, pPL->ang.y)) > RAD(45.0f)) {
        return 0;
    }
    if (GetDistance(pPL->parts->world, sub->parts->world) > 10000.0f * 10000.0f) {
        return 0;
    }
    return 1;
}

int cSubChar::cautionCheck()
{
    int caution = isAimed(this);

    if (caution == 1) {
        state_flag |= 0x10;
    } else {
        state_flag &= ~0x10;
    }
    return caution;
}

int cSubChar::plDownCheck()
{
    return pl_status >> 15 & 1;
}

int cSubChar::fanceCheck()
{
    Vec from = { 0.0f, 400.0f, -300.0f };
    PSMTXMultVec(self->mat, &from, &from);
    Vec to = { 0.0f, 400.0f, 600.0f };
    Vec hit;
    Vec normal;

    PSMTXMultVec(self->mat, &to, &to);
    if (!(SatMgr.hitCheck(from, to, &hit, &normal, 0, 0) & 0x20)) {
        return 0;
    }
    from.x = 400.0f;
    from.y = 300.0f;
    from.z = 1000.0f;
    to.x = -400.0f;
    to.y = 300.0f;
    to.z = 1000.0f;
    PSMTXMultVec(self->mat, &from, &from);
    PSMTXMultVec(self->mat, &to, &to);
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return 0;
    }
    PSVECScale(&normal, &from, -1500.0f);
    PSVECAdd(&from, &hit, &from);
    to.x = from.x;
    to.y = from.y - 10000.0f;
    to.z = from.z;
    SatMgr.hitCheck(from, to, &hit, NULL, 0, 0);
    if (ABSF(hit.y - pos.y) > 300.0f) {
        return 0;
    }
    return 1;
}

/* 1 = he can climb through a window, 2 = there is a way without it, 3 = he has to wait */
u32 cSubChar::windowCheck()
{
    if (!STA_CK(STATUS_FLAG_2D) && SatMgr.hitCheck(parts->world, pPL->parts->world, NULL, NULL, 0, 0)) {
        Vec from = { 0.0f, 400.0f, 0.0f };
        PSVECAdd(&from, &self->pos, &from);
        Vec to = { 0.0f, 400.0f, 600.0f };
        Vec normal;
        Vec p;
        u16 no;
        cEmWindow* window;

        PSMTXMultVec(self->mat, &to, &to);
        if (!ChkWindow(this, &from, &to, FIELD_ID_WINDOW, &no, &normal, &p, &window)) {
            return 0;
        }
        if (window->ChkStatus() & 1) {
            float dir = Vu0Atan2f(-normal.x, -normal.z);

            if (!EmRackCk(this, &pos, dir)) {
                return 3;
            }
        } else {
            return 3;
        }
        if (window->ChkBreakDir(&self->pos) == 2) {
            state_flag |= 0x80;
            setRno(SUB_R0_CORE, SUB_R1_FALL_WAIT, 0, 0);
            return 2;
        }
        work_f = Vu0Atan2f(-normal.x, -normal.z);
        return 1;
    }
    return 0;
}

int cSubChar::fallLadderCheck()
{
    if (SubLadderClimbCk2(this)) {
        Vec v;

        PSVECSubtract(&next_pos, &pos, &v);
        if (VecElevation(v) < RAD(45.0f)) {
            return 0;
        }
        return 1;
    }
    return 0;
}

int cSubChar::doorCheck()
{
    cEmDoor* door = DoorOpenCk(this);

    if (door) {
        if (!(state_flag & 2)) {
            SubOpenDoorSet(door);
            return 1;
        }
    }
    return 0;
}

int cSubChar::readyCheck()
{
    if (flag & 8) {
        return 0;
    }
    if (pl_status & 0x10) {
        return 1;
    }
    return 0;
}

/* The action button: he is called to the player. */
static void subAction()
{
    cSubChar* sub = (cSubChar*)pSUB;

    pPL->dmg_info.set(0, 0x80);
    sub->dmg_info.set(0, 0x80);
    sub->setRno(SUB_R0_CORE, SUB_R1_FALL, 0, 0);
    if (sub->action_time) {
        Vec p;

        p = sub->action_pos;
        p.y = sub->pos.y;
        if (ABSF(sub->pos.y - sub->action_pos.y) < 300.0f && GetDistance(&p, &sub->pos) < 5000.0f * 5000.0f) {
            float y = sub->action_ang;
            Vec ang;

            sub->setPos(sub->action_pos);
            ang.x = 0.0f;
            ang.y = y;
            ang.z = 0.0f;
            sub->setAng(ang);
        }
    }
    sub->action_time = 0;
}

/* Is he at a place where something is to be done? work0 is what. */
int cSubChar::actionCheck()
{
    int ret = 0;
    Vec from;
    Vec to;

    from.x = 0.0f;
    from.y = 300.0f;
    from.z = -300.0f;
    PSMTXMultVec(mat, &from, &from);
    to = pPL->pos;
    to.y += 300.0f;
    if (!SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return 0;
    }

    u32 attr = front_attr;
    if (attr & 0x200000) {
        self->work0 = 0;
        ret = 1;
    } else if (attr & 0x2000) {
        self->work0 = 1;
        ret = 1;
    } else if (attr & 0x1000) {
        self->work0 = 2;
        ret = 1;
    } else if (attr & 0x80000) {
        self->work0 = 4;
        ret = 1;
    } else if (attr & 0x100010) {
        if (isHigher(pos, pPL->pos)) {
            float dir = Vu0Atan2f(-front_norm.x, -front_norm.z);

            if (getCliffHeight(dir) < 2900.0f) {
                self->work0 = 3;
                ret = 1;
            } else if (!action_time) {
                setRno(SUB_R0_CORE, SUB_R1_FALL_WAIT, 0, 0);
            }
        }
    }
    if (ret == 1) {
        Vec dir;

        dir.x = -front_norm.x;
        dir.y = 0.0f;
        dir.z = -front_norm.z;
        ang.y += Muku3(ang.y, &dir, PI);
    }
    if (action_time) {
        if (next_dist <= 300.0f && *(u16*)pPL->r_no != 0xE00) {
            if (getCliffHeight(action_ang) < 2900.0f) {
                action_time = 0;
                pos = action_pos;
                ang.y = action_ang;
                self->work0 = 3;
                ret = 1;
            } else {
                setRno(SUB_R0_CORE, SUB_R1_FALL_WAIT, 0, 0);
            }
        }
    }
    return ret;
}

int cSubChar::ladder2Check()
{
    Vec p;
    s8 num;
    float y;

    if (SceAtCheckLadder(this, p, y, num)) {
        float dist = next_pos.y - pos.y;
        if (ABSF(dist) < 1000.0f) {
            return 0;
        }
        if (*(u16*)pPL->r_no == 0x1000) {
            return 0;
        }
        float ang_y = y;
        setPos(p);
        Vec ang;
        ang.x = 0.0f;
        ang.y = ang_y;
        ang.z = 0.0f;
        setAng(ang);
        work0 = num < 1;
        work1 = abs(num) - 2;
        atari_info.off();
        dmg_info.set(0, 0x80);
        return 1;
    }
    return 0;
}

float cSubChar::getCliffHeight(float ang_y)
{
    Vec p;
    Vec dir;

    p.x = 0.0f;
    p.y = 300.0f;
    p.z = 1000.0f;
    dir.x = 0.0f;
    dir.y = ang_y;
    dir.z = 0.0f;
    RotVector(&p, &dir, &p);
    PSVECAdd(&pos, &p, &p);

    float height = pos.y - SatMgr.getFloor(&p, NULL, 600.0f, 100000.0f, 0);
    if (height < 800.0f) {
        height = 100000.0f;
    }
    return height;
}

void cSubChar::pantsCheck()
{
    Vec v;

    state_flag &= ~4;
    if (pG->sub_costume == 1) {
        return;
    }
    if (pG->sub_costume == 2) {
        return;
    }
    if (pants_wait) {
        pants_wait--;
        return;
    }
    cParts* pl = pPL->getPartsPtr(4);
    Vec* pl_pos = &pl->world;
    cParts* sub = parts;
    Vec* sub_pos = &sub->world;
    if (GetDistance(pl_pos, sub_pos) > 5000.0f * 5000.0f) {
        return;
    }
    PSVECSubtract(&sub->world, &pl->world, &v);
    if (VecElevation(v) < RAD(45.0f)) {
        return;
    }
    if (ABSF(Muku(pl_pos, sub_pos, pPL->ang.y, 2.0f * PI)) > RAD(45.0f)) {
        return;
    }
    if (EatMgr.hitCheck(*pl_pos, *sub_pos, NULL, NULL, 0, 0)) {
        return;
    }
    if (pPL->r_no[0] == PL_R0_MOVE && pPL->r_no[1] < 7) {
        PSVECSubtract(&pG->camera.target, &pG->camera.pos, &v);
        if (VecElevation(v) < PI / 7.0f) {
            return;
        }
    }
    state_flag |= 4;
}

int cSubChar::ckPlRun()
{
    return pl_status >> 3 & 1;
}

void cSubChar::seqSeCtrl()
{
    u32 no;
    int parts_no;
    u16 bank;
    u32 se;

    if (motion.se_no == 0) {
        return;
    }
    no = motion.se_no - 1;
    parts_no = 0;
    bank = 5;
    switch (motion.seq_flag & 3) {
    case 0:
        switch (no) {
        case 0:
        case 2:
            parts_no = 20;
            bank = 5;
            no += 7;
            break;
        case 21:
        case 22:
            parts_no = 20;
            bank = 5;
            break;
        case 1:
        case 3:
            parts_no = 24;
            bank = 5;
            no += 7;
            break;
        case 23:
            parts_no = 24;
            bank = 5;
            break;
        case 4:
        case 5:
            parts_no = 0;
            bank = 5;
            no += 7;
            break;
        case 6:
            bank = 5;
            parts_no = 0;
            break;
        default:
            parts_no = 0;
            bank = 8;
            break;
        }
        break;
    case 1:
        bank = 8;
        break;
    case 2:
        bank = 6;
        break;
    case 3:
        bank = 1;
        break;
    }
    SndCall(bank, no, &getPartsPtr(parts_no)->world, id, 0, NULL);
    if (pG->sub_costume == 2) {
        se = 0;
        switch (no) {
        case 0:
        case 1:
        case 7:
        case 8:
        case 21:
            se = 0x43;
            break;
        case 2:
        case 3:
        case 9:
        case 10:
            se = 0x45;
            break;
        case 13:
        case 14:
        case 22:
        case 23:
            se = 0x50;
            break;
        case 66:
        case 67:
        case 69:
        case 70:
        case 96:
        case 97:
        case 98:
        case 99:
            se = 0x53;
            break;
        }
        if (se) {
            SndCall(8, se, &getPartsPtr(0)->world, id, 0, NULL);
        }
    }
    motion.se_no = 0;
}

void cSubChar::backCheckSet(void* mot)
{
    if (mot) {
        float ratio = motion2.blend_ratio;

        MotionSetCore(this, &motion2, mot, NULL, 3, 4, 0);
        motion2.state |= 0x80000000;
        blend_motion = &motion2;
        motion2.blend_ratio = ratio;
    } else {
        blend_motion = NULL;
        motion2.blend_ratio = 0.0f;
    }
}

void cSubChar::backCheckMove()
{
    if (self->blend_motion == NULL) {
        return;
    }
    switch (back_check_mode) {
    case 0:
        break;
    case 1:
        if (self->blend_motion->blend_ratio > 0.0f) {
            self->blend_motion->blend_ratio -= 0.14f;
            if (self->blend_motion->blend_ratio < 0.0f) {
                self->blend_motion->blend_ratio = 0.0f;
                back_check_mode = 0;
            }
        }
        break;
    case 2:
        if (blend_motion->blend_ratio < 1.0f) {
            blend_motion->blend_ratio += 0.14f;
            if (blend_motion->blend_ratio > 1.0f) {
                blend_motion->blend_ratio = 1.0f;
                back_check_mode = 0;
            }
        }
        break;
    }
}

void cSubChar::backCheckCtrlFootwork()
{
    switch (back_check_step) {
    case 0:
        if (checkBackEm()) {
            back_check_mode = 2;
            back_check_wait = (Rnd() >> 2) + 30;
            back_check_step = 1;
        }
        break;
    case 1:
        if ((s16)--back_check_wait < 0) {
            if (!checkBackEm()) {
                back_check_mode = 1;
                back_check_step = 0;
            }
            back_check_wait = (Rnd() >> 2) + 30;
        }
        break;
    }
}

void cSubChar::backCheckCtrlMove()
{
    switch (back_check_step) {
    case 0:
        if ((s16)--back_check_wait < 0) {
            if (checkBackEm()) {
                back_check_mode = 2;
                back_check_wait = (Rnd() >> 2) + 30;
                back_check_step = 1;
            }
        }
        break;
    case 1:
        if ((s16)--back_check_wait < 0) {
            if (!checkBackEm()) {
                back_check_mode = 1;
                back_check_step = 0;
            }
            back_check_wait = (Rnd() >> 2) + 30;
        }
        break;
    }
}

/* Is there an enemy behind him? */
int cSubChar::checkBackEm()
{
    int num = EmMgr.getArrayNum();

    for (int i = 0; i < num; i++) {
        cEm* em = EmMgr.fastAt(i);

        if (!em->isAlive() || em->hp <= 0 || em == pPL || em == pSUB || em->checkStatus(EM_STATUS_1)) {
            continue;
        }
        if (ABSF(pos.y - em->pos.y) > 4000.0f) {
            continue;
        }
        float dist = GetDistance(&pos, &em->pos);
        if (dist > 20000.0f * 20000.0f) {
            continue;
        }
        float dir = GetXZAngleLocal(&pos, &em->pos, ang.y);
        if (dist < 5000.0f * 5000.0f) {
            if (dir < RAD(135.0f) && dir > -RAD(135.0f)) {
                continue;
            }
        } else {
            if (dir < (5.0f * PI / 6.0f) && dir > -(5.0f * PI / 6.0f)) {
                continue;
            }
        }
        if (SatMgr.hitCheck(parts->world, em->parts->world, NULL, NULL, 0, 0) == 0) {
            return 1;
        }
    }
    return 0;
}

void cSubChar::setEmFunc(void (*func)())
{
    em_func = func;
}

/* Looks at what is around him and where he has to go now. */
void cSubChar::analyze()
{
    u32 flag;
    int ret;
    int num;

    anaSatInfo();
    if (GetDistance(pos, pPL->pos) < 2000.0f * 2000.0f) {
        state_flag |= 2;
    } else {
        state_flag &= ~2;
    }
    num = EmMgr.getArrayNum();
    state_flag &= ~0x201;
    if (!(this->flag & 8)) {
        for (int i = 0; i < num; i++) {
            cEm* em = EmMgr.fastAt(i);
            float dist;

            if (!em->isAlive()) {
                continue;
            }
            if (em->hp <= 0) {
                continue;
            }
            if (!em->checkStatus(EM_STATUS_5)) {
                continue;
            }
            if (em == this) {
                continue;
            }
            if (em == pPL) {
                continue;
            }
            if (em->id >= EM_ID_OBJ) {
                continue;
            }
            if (em->checkStatus(EM_STATUS_B)) {
                continue;
            }
            if (em->parts == NULL) {
                continue;
            }
            if (SatMgr.hitCheck(parts->world, em->parts->world, NULL, NULL, 0, 0)) {
                continue;
            }
            if (ABSF(parts->world.y - em->parts->world.y) > 3000.0f) {
                continue;
            }
            dist = GetDistance(parts->world, em->parts->world);
            if (dist < 4000.0f * 4000.0f) {
                state_flag |= 0x200;
            }
            if (dist < 1000.0f * 1000.0f) {
                state_flag |= 1;
            }
        }
    }
    if (another_point) {
        if (moveAnotherRoute()) {
            another_point = NULL;
        }
    }
    if (action_time) {
        if (!SatMgr.hitCheck(parts->world, pPL->parts->world, NULL, NULL, 0, 0)) {
            action_time = 0;
        }
    }
    flag = 0;
    if (ABSF(next_pos.y - pos.y) > 1000.0f) {
        flag = 1;
    }
    if (another_point) {
        if (ABSF(another_point->pos.y - pos.y) > 1000.0f) {
            flag = 1;
        }
        ret = RouteCkToPos(this, &another_point->pos, &next_pos, flag, &route_height);
    } else if (this->flag & 8) {
        if (ABSF(go_pos.y - pos.y) > 1000.0f) {
            flag = 1;
        }
        ret = RouteCkToPos(this, &go_pos, &next_pos, flag, &route_height);
    } else if (action_time) {
        if (ABSF(action_pos.y - pos.y) > 1000.0f) {
            flag = 1;
        }
        ret = RouteCkToPos(this, &action_pos, &next_pos, flag, &route_height);
    } else {
        static u8 near_time = 0;

        if (near_time) {
            near_time--;
        }
        if (pl_status & 0xE) {
            near_time = 5;
        }
        if (near_time == 0 && (GetDistance(&pos, &pPL->pos) > 4000.0f * 4000.0f || !(pl_status & 0xE))) {
            if (ABSF(pPL->pos.y - pos.y) > 1000.0f) {
                flag = 1;
            }
            ret = RouteCkToPos(this, &pPL->pos, &next_pos, flag, &route_height);
        } else {
            float y;

            if (r_no[1] != SUB_R1_FOOTWORK && r_no[1] != SUB_R1_BEHIND) {
                if (pl_status & 4) {
                    static const Vec front = { 400.0f, 300.0f, 200.0f };

                    next_pos = front;
                } else {
                    static const Vec back = { 400.0f, 300.0f, -400.0f };

                    next_pos = back;
                }
                PSMTXMultVec(pPL->mat, &next_pos, &next_pos);
            } else {
                next_pos = pPL->pos;
            }
            y = SatMgr.getFloor(&next_pos, NULL, 1000.0f, 1000.0f, 0);
            if (y != -100000.0f) {
                next_pos.y = y + 100.0f;
            }
            if (SatMgr.hitCheck(pPL->parts->world, next_pos, NULL, NULL, 0, 0)) {
                Vec dir;

                PSVECSubtract(&next_pos, &pPL->parts->world, &dir);
                NORMALIZE(dir);
                PSVECScale(&dir, &dir, -400.0f);
                PSVECAdd(&next_pos, &dir, &next_pos);
            }
            if (ABSF(next_pos.y - pos.y) > 1000.0f) {
                flag = 1;
            }
            ret = RouteCkToPos(this, &next_pos, &next_pos, flag, &route_height);
        }
    }
    if (SatMgr.hitCheck(pos, next_pos, NULL, NULL, 0, 0)) {
        next_dist = GetDistance3(&pos, &next_pos);
    } else {
        Vec p;

        p.x = next_pos.x;
        p.y = pos.y;
        p.z = next_pos.z;
        next_dist = GetDistance3(&pos, &p);
    }
    if (!ret) {
        next_dist += 10000.0f;
    }
    next_ang = GetXZAngleLocal(&pos, &next_pos, ang.y);
    next_ang = LIMIT_ANGLE(next_ang);
    pantsCheck();
    cautionCheck();
    frontCheck();
}

void cSubChar::frontCheck()
{
    Vec v;

    state_flag &= ~0x100;
    PSVECSubtract(&next_pos, &pos, &v);
    if (v.x == 0.0f && v.z == 0.0f) {
        return;
    }
    v.y = 0.0f;
    NORMALIZE(v);
    PSVECScale(&v, &v, 1500.0f);
    PSVECAdd(&v, &pos, &v);
    if (DmgMgr.hitCheck(&v, NULL)) {
        state_flag |= 0x100;
    }
}

void cSubChar::anaSatInfo()
{
    Vec from = { 0.0f, 400.0f, 0.0f };
    Vec to;

    PSVECAdd(&from, &self->pos, &from);
    front_attr = 0;
    float dir = Muku(&pos, &next_pos, ang.y, PI);
    if (ABSF(dir) > RAD(30.0f)) {
        return;
    }
    to.x = next_pos.x;
    to.y = from.y;
    to.z = next_pos.z;
    int attr = SatMgr.hitCheck(from, to, &front_cross, &front_norm, 0, 0);
    if (attr & 0x1000000) {
        if (GetDistance(from, front_cross) > 600.0f * 600.0f) {
            return;
        }
        front_attr = attr;
        state_flag |= 8;
    }
}

void cSubChar::beginEvent(u32)
{
    interrupt();
    atari_info.off();
}

void cSubChar::endEvent(u32)
{
    be_flag |= BE_CLOTH_RESET;
    if (*(u16*)r_no != 0x1000) {
        atari_info.on();
    }
}

void cSubChar::control(MODE mode)
{
    if (hp <= 0) {
        return;
    }
    flag &= ~0x18;
    flag |= 0x40;
    switch (mode) {
    case MODE_STOP:
        flag |= 1;
        break;
    case MODE_WAIT:
        if (r_no[0] == SUB_R0_EVENT) {
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        if (*(u16*)r_no != 0x1000) {
            flag &= ~1;
            flag |= 2;
        }
        break;
    case MODE_WARP:
        if (r_no[0] == SUB_R0_EVENT) {
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        if (*(u16*)r_no != 0x1000) {
            setPos(pPL->pos);
        }
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 1);
    case MODE_FOLLOW:
        if (r_no[0] == SUB_R0_EVENT) {
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        if (*(u16*)r_no != 0x1000) {
            flag &= ~3;
        }
        break;
    case MODE_GO:
        flag &= ~2;
        flag |= 8;
        if (go_pos.x != 193.0f) {
            setRno(SUB_R0_CORE, SUB_R1_MOVE, 0, 0);
        } else if (go_ang != 193.0f) {
            go_pos = pos;
            setRno(SUB_R0_CORE, SUB_R1_MOVE, 0, 0);
        } else {
            setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        }
        break;
    case MODE_INIT:
        init();
        setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        break;
    case MODE_STAY:
        if (r_no[0] == SUB_R0_CORE) {
            if (ckFlag(0x40)) {
                flag |= 2;
                flag &= ~0x40;
                setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
            }
        }
        break;
    }
}

/* The place in front of him behind the thing that he climbs over, and the angle there. */
static int getOverPos(cSubChar* sub, tagVec& pos, tagVec& ang)
{
    Vec from;
    Vec to;
    Vec hit;
    Vec normal;
    Vec dir;

    from.x = 0.0f;
    from.y = 300.0f;
    from.z = 0.0f;
    PSVECAdd(&from, &sub->pos, &from);
    to.x = 0.0f;
    to.y = 300.0f;
    to.z = 1000.0f;
    PSMTXMultVec(sub->mat, &to, &to);
    SatMgr.hitCheck(from, to, &hit, &normal, 0, 0);
    dir.x = -normal.x;
    dir.y = 0.0f;
    dir.z = -normal.z;
    NORMALIZE(dir);
    PSVECScale(&dir, &dir, 800.0f);
    PSVECAdd(&hit, &dir, &to);
    ang.x = 0.0f;
    ang.y = Muku3(ang.x, &dir, PI);
    ang.z = 0.0f;
    pos.x = to.x;
    pos.y = SatMgr.getFloor(&to, NULL, 600.0f, 100000.0f, 0);
    pos.z = to.z;
    return 1;
}

int SubCharGetStatus()
{
    if (pSUB == NULL) {
        return 0;
    }
    if (pSUB->id != 3) {
        return 0;
    }

    cSubChar* sub = (cSubChar*)pSUB;
    int status = 0;

    switch (sub->r_no[0]) {
    case SUB_R0_CORE:
        switch (sub->r_no[1]) {
        case SUB_R1_FOOTWORK:
            status |= 1;
            break;
        case SUB_R1_MOVE:
            status |= 2;
            break;
        case SUB_R1_ACTION:
            switch (sub->work0) {
            case 0:
            case 3:
                status |= 0x100;
                break;
            case 1:
                status |= 0x200;
                break;
            case 4:
                status |= 0x10000;
                break;
            }
            break;
        case SUB_R1_AUX:
            status |= 0x1000000;
            break;
        case SUB_R1_HIDE:
            if (sub->r_no[2] < 13) {
                status |= 0x4000000;
            } else if (sub->r_no[2] < 14) {
                status |= 0x8000000;
            } else {
                status |= 0x10000000;
            }
            break;
        }
        break;
    case SUB_R0_DAMAGE:
    case SUB_R0_DIE:
    case SUB_R0_BULL:
        status |= 0x80;
        break;
    case 4:
        break;
    case SUB_R0_EVENT:
        switch (sub->r_no[1]) {
        case SUB_R1_FOOTWORK:
            status |= 1;
            break;
        case SUB_R1_MOVE:
            status |= 8;
            break;
        }
        break;
    }
    if (STA_CK(STATUS_FLAG_42)) {
        status |= 0x2000000;
    }
    if (!(sub->flag & 0x40)) {
        status |= 0x400000;
    } else if (sub->flag & 2) {
        status |= 0x40000000;
    } else if (sub->flag & 1) {
        status |= 0x40000000;
    } else if (*(u16*)sub->r_no == 0x1000) {
        status |= 0x40000000;
    } else {
        status |= 0x20000000;
    }
    if (sub->ckFlag(8) && ckState(sub, 0x40)) {
        status |= 0x800000;
    }
    return status;
}

/* Looks for the beginning of another way to the player. */
int cSubChar::checkAnotherRoute()
{
    EMI_POINT* p = NULL;
    u8 kind = 0;
    float dist;
    int i;

    another_point = NULL;
    if (pG->emi == NULL) {
        return 0;
    }
    if (pG->emi->num == 0) {
        return 0;
    }

    int no = -1;
    for (i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 11) {
            continue;
        }
        if (p->param0 != 0) {
            continue;
        }
        if (p->param1 >= 2) {
            continue;
        }
        dist = SQ_DIST(&pos, &p->pos);
        if (dist > 2000.0f * 2000.0f) {
            continue;
        }
        if (p->param1 == 1) {
            int found = 0;

            for (int j = 0; j < pG->emi->num; j++) {
                EMI_POINT* q = &pG->emi->point[j];

                if (q->type != 11) {
                    continue;
                }
                if (q->kind != p->kind) {
                    continue;
                }
                if (q->param0 != 0) {
                    continue;
                }
                if (q->param1 != 2) {
                    continue;
                }
                dist = SQ_DIST_XZ(&pPL->pos, &q->pos);
                if (dist > 4000.0f * 4000.0f) {
                    continue;
                }
                if (ABSF(pPL->pos.y - q->pos.y) > 500.0f) {
                    continue;
                }
                found = 1;
                break;
            }
            if (!found) {
                continue;
            }
            no = i;
        } else {
            if (pos.y < pPL->pos.y + 500.0f) {
                continue;
            }
            no = i;
        }
        kind = p->kind;
        break;
    }
    if (no == -1) {
        return 0;
    }
    no = -1;
    for (i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 11) {
            continue;
        }
        if (p->param0 != 1) {
            continue;
        }
        if (p->kind != kind) {
            continue;
        }
        no = i;
        break;
    }
    if (no == -1) {
        return 0;
    }
    another_point = p;
    return 1;
}

/* Goes to the next point of the other way: 1 = it ends here */
int cSubChar::moveAnotherRoute()
{
    EMI_POINT* p = NULL;
    float dist;
    int none = 0;

    if (pG->emi == NULL) {
        none = 1;
    }
    if (pG->emi->num == 0) {
        none = 1;
    }
    if (another_point == NULL) {
        none = 1;
    }
    if (none) {
        another_point = NULL;
        return 1;
    }
    if (another_point->param0 >= 2) {
        dist = SQ_DIST(&pos, &pPL->pos);
        if (dist < 2000.0f * 2000.0f) {
            return 1;
        }
    }
    dist = SQ_DIST(&pos, &another_point->pos);
    if (dist > 1000.0f * 1000.0f) {
        return 0;
    }

    int no = -1;
    for (int i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 11) {
            continue;
        }
        if (p->kind != another_point->kind) {
            continue;
        }
        if (p->param0 != another_point->param0 + 1) {
            continue;
        }
        no = i;
        break;
    }
    if (no == -1) {
        return 1;
    }
    another_point = p;
    return 0;
}

void cSubChar::damageCheck()
{
    if (dmg_info.flag == 0) {
        return;
    }
    if (pG->sub_costume == 2) {
        u32 blood;
        Vec p;
        Vec dir;

        switch (dmg_info.kind) {
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            return;
        }
        dmg_info.flag = 0;
        blood = 14;
        switch (dmg_info.kind) {
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_MACHINEGUN:
        case WEP_VP70:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_KNIFE_26:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_HUNK_MACHINEGUN:
            blood = 15;
            break;
        }
        EmDmBloodSet2(self, 4, blood, 0, 0, 0);
        if (EmGetDmPos(self, &p, &dir)) {
            switch (dmg_info.kind) {
            case WEP_LAUNCHER:
            case WEP_BLAST:
            case WEP_HAND_GRE:
                SndCall(8, 0x54, &p, id, 0, NULL);
                break;
            default:
                if (blood == 15) {
                    SndCall(8, 0x4C, &p, id, 0, NULL);
                } else {
                    SndCall(8, 0x4D, &p, id, 0, NULL);
                }
                break;
            }
        }
        switch (dmg_info.kind) {
        case WEP_NONE:
        case WEP_FN57:
        case WEP_RUGER:
        case WEP_MAUSER:
        case WEP_XD9:
        case WEP_CIVILIAN:
        case WEP_GOVERNMENT:
        case WEP_SHOTGUN:
        case WEP_STRIKER:
        case WEP_SNIPER:
        case WEP_HK_SNIPER:
        case WEP_MACHINEGUN:
        case WEP_MINE:
        case WEP_KNIFE:
        case WEP_VP70:
        case WEP_KICK:
        case WEP_SPEAR:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_ENEMY:
        case WEP_EGG:
        case WEP_KNIFE_26:
        case WEP_KLAUSER_MACHINEGUN:
        case WEP_KLAUSER_BOW:
        case WEP_HUNK_MACHINEGUN:
        case WEP_ADA_HAND_GRE:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
        case WEP_RIOT_GUN:
        case WEP_KLAUSER_BLADE:
        case WEP_LASER:
        case 47:
            return;
        }
    }
    if (aux_end_func) {
        setRno(SUB_R0_DAMAGE, 0, 0, 0);
        dmg_info.flag = 0;
        return;
    }
    interrupt();
    switch (dmg_info.kind) {
    default:
        dmg_info.time = 1;
        LifeDownSet2(this, 9999, 0, 0);
        if (STA_CK(STATUS_FLAG_3C)) {
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 11;
        } else if (pG->sub_life > 0) {
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(SUB_R0_DIE, 0, 0, 0);
        }
        STA_OFF(STATUS_FLAG_3C);
        break;
    case WEP_LAUNCHER:
    case WEP_BLAST:
    case WEP_HAND_GRE:
        dmg_info.time = 1;
        if (pG->room_no == 0x200 || pG->room_no == 0x118) {
            if (pG->sub_costume == 2) {
                dmg_info.time = 90;
            }
        }
        if (dmg_info.dist2 > 3000.0f * 3000.0f) {
            setRno(SUB_R0_CORE, SUB_R1_DOWN, 0, 0);
        } else {
            LifeDownSet2(this, 9999, 0, 0);
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            if (Front_check(this, &dmg_info.pos, PI / 2.0f)) {
                work0 = 7;
                ang.y += Muku(&pos, &dmg_info.pos, PI, PI);
            } else {
                work0 = 9;
                ang.y += Muku(&pos, &dmg_info.pos, PI, PI);
            }
        }
        STA_OFF(STATUS_FLAG_3C);
        break;
    case WEP_ENEMY:
        dmg_info.time = 60;
        LifeDownSet2(this, 300, 0, 0);
        if (pG->sub_life > 0) {
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(SUB_R0_DIE, 0, 0, 0);
        }
        STA_OFF(STATUS_FLAG_3C);
        break;
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        if (r_no[0] != SUB_R0_EVENT) {
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            if (Front_check(this, pPL, PI / 2.0f)) {
                work0 = 2;
            } else {
                work0 = 3;
            }
        }
        break;
    case WEP_MINE:
    case WEP_GRE_LIGHT:
        break;
    }
    dmg_info.flag = 0;
}

void cSubChar::setDamage(u8 kind, u32 damage, u32, u8, float dir)
{
    dmg_info.set(0, 30);
    beginDamage();
    LifeDownSet2(this, damage, 0, 1);
    if (dir != 123.0f) {
        float d = Muku2(ang.y, dir, PI);

        if (d < RAD(90.0f) && d > -RAD(90.0f)) {
            work_f = dir;
            switch (kind) {
            case 0:
            case 1:
                kind = 1;
                break;
            case 2:
            case 3:
                kind = 3;
                break;
            case 4:
            case 5:
                kind = 5;
                break;
            }
        } else {
            work_f = LIMIT_ANGLE(dir + PI);
            switch (kind) {
            case 0:
            case 1:
                kind = 0;
                break;
            case 2:
            case 3:
                kind = 2;
                break;
            case 4:
            case 5:
                kind = 4;
                break;
            }
        }
    } else {
        work_f = 123.0f;
    }
    setRno(SUB_R0_DAMAGE, 0, 0, 0);
    work0 = kind;
}

void cSubChar::registPlAction(const tagVec& p, float ang_y, u8)
{
    action_pos = p;
    action_ang = ang_y;
    action_time = 240;
    field_0x6e5 = 0;
}

/* The rings and splashes around him in the water of the lake. */
static void moveWater(cSubChar* sub)
{
    static float near = 1000.0f;
    static float far = 6000.0f;
    static u8 count;
    static u8 wait;
    static Vec old_pos;

    if (pG->room_no == 0x10A || pG->room_no == 0x11A) {
        if (++count % 13 == 0) {
            EstSet(sub, -1, NULL, NULL, 1, 0x21, 0, 0, sub, NULL);
        }
        float dist = GetDistance(&old_pos, &sub->pos);
        if (wait) {
            wait--;
        } else if (dist > far) {
            EstSet(sub, -1, NULL, NULL, 1, 0x23, 0, 0, sub, NULL);
            wait = 10;
        } else if (dist > near) {
            EstSet(sub, -1, NULL, NULL, 1, 0x22, 0, 0, sub, NULL);
            wait = 16;
        }
        old_pos = sub->pos;
    }
}

void cSubChar::moveBust()
{
    static u8 angle = 0;
    static float size = 0.0f;
    Vec ofs;
    float max;
    float time;
    int speed;

    if (STA_CK(STATUS_FLAG_2A) || STA_CK(STATUS_FLAG_1A)) {
        max = 1.5f;
        time = 11.0f;
        speed = 18;
    } else {
        max = 7.0f;
        time = 5.0f;
        speed = 20;
    }

    cParts* waist = getPartsPtr(0);
    if (GetDistance3(&waist->world, &waist->older_world) > 5.0f) {
        size = max;
    } else {
        float down = max / time;

        if (size > down) {
            size -= down;
        } else {
            size = 0.0f;
        }
    }
    ofs.x = 0.0f;
    ofs.y = Vu0Sinf(angle * (2.0f * PI) / 256.0f) * size;
    ofs.z = 0.0f;
    PSVECAdd(&bust_pos[0], &ofs, &getPartsPtr(29)->pos);
    PSVECAdd(&bust_pos[1], &ofs, &getPartsPtr(30)->pos);
    cParts* p = getPartsPtr(26);
    PSVECAdd(&bust_pos[2], &ofs, &p->pos);
    angle = speed + angle;
    p->matUpdate();
    PSMTXConcat(p->parent->mat, p->mat, p->mat);
    p->world.x = p->mat[3][0];
    p->world.y = p->mat[3][1];
    p->world.z = p->mat[3][2];
}

/* Lets him blink and look around. */
void cSubChar::moveFace()
{
    static int blink;
    static int wait = 0;
    cParts* p = getPartsPtr(28);

    if (pG->sub_life > 0) {
        switch (blink++) {
        default:
            p->ang.x = 0.0f;
            break;
        case 0:
            face.set(((u8)(Rnd() % 200) * 0.01f - 1.0f) * PI * 0.1f);
            p->ang.x = RAD(5.0f);
            break;
        case 1:
            p->ang.x = RAD(10.0f);
            break;
        case 2:
            p->ang.x = RAD(20.0f);
            break;
        case 3:
            p->ang.x = RAD(18.0f);
            break;
        case 4:
            p->ang.x = RAD(14.0f);
            break;
        case 5:
            p->ang.x = RAD(10.0f);
            break;
        case 6:
            p->ang.x = RAD(5.0f);
            break;
        case 30:
            face.set(0.0f);
            break;
        case 88:
            blink = (Rnd() & 3) ? 0 : 90;
            break;
        case 90:
            p->ang.x = RAD(5.0f);
            break;
        case 91:
            p->ang.x = RAD(10.0f);
            break;
        case 92:
            p->ang.x = RAD(20.0f);
            break;
        case 93:
            p->ang.x = RAD(17.0f);
            break;
        case 94:
            p->ang.x = RAD(19.0f);
            break;
        case 95:
            p->ang.x = RAD(20.0f);
            break;
        case 96:
            p->ang.x = RAD(15.0f);
            break;
        case 97:
            p->ang.x = RAD(10.0f);
            break;
        case 98:
            p->ang.x = RAD(5.0f);
            blink = 10;
            break;
        }
    } else {
        p->ang.x = RAD(20.0f);
    }
    p->matUpdate();
    if (--wait < 0) {
        face.set(((u8)(Rnd() % 200) * 0.01f - 1.0f) * (PI * 0.01f) + face.target);
        wait = (u8)(Rnd() % 3) + 2;
    }
    face.limit(RAD(-18.0f), RAD(18.0f));
    getPartsPtr(32)->ang.y = face.get();
    getPartsPtr(33)->ang.y = face.get();
    face.move();
}

void cSubChar::shadowCtrl()
{
    bool off = false;

    if (flag & 0x20) {
        off = true;
    }

    if (pG->camera.pos.y < self->pos.y) {
        off = true;
    }
    if (self->floor_normal && self->floor_normal->y < 0.8f) {
        off = true;
    }
    if (off) {
        if (self->shadow_fade < 240) {
            self->shadow_fade += 16;
        } else {
            self->shadow_fade = 255;
        }
    } else {
        if (self->shadow_fade >= 16) {
            self->shadow_fade -= 16;
        } else {
            self->shadow_fade = 0;
        }
    }
}

void cSubChar::dmgCheck()
{
    int type;

    if (dmg_info.isDamage()) {
        return;
    }
    if (pG->pl_life <= 0) {
        return;
    }
    type = DmgMgr.hitCheck(&getPartsPtr(0)->world, NULL);
    if (type == 0) {
        return;
    }
    if (aux_end_func) {
        if (type == 1 || type == 4) {
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
        }
        dmg_info.flag = 0;
        return;
    }
    if (pG->sub_costume == 2) {
        return;
    }
    if (r_no[0] == SUB_R0_EVENT) {
        return;
    }
    switch (type) {
    case 2:
    case 8:
        LifeDownSet2(this, pG->sub_life_max, 0, 0);
        if (STA_CK(STATUS_FLAG_3C)) {
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 11;
        } else if (pG->sub_life > 0) {
            dmg_info.time = 90;
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(SUB_R0_DIE, 0, 0, 0);
        }
        STA_OFF(STATUS_FLAG_3C);
        LifeDownSet2(this, pG->sub_life_max, 0, 0);
        if (STA_CK(STATUS_FLAG_3C)) {
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 11;
        } else if (pG->sub_life > 0) {
            dmg_info.time = 90;
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(SUB_R0_DIE, 0, 0, 0);
        }
        break;
    case 1:
    case 4:
        LifeDownSet2(this, pG->sub_life_max, 0, 0);
        if (STA_CK(STATUS_FLAG_3C)) {
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 11;
        } else if (pG->sub_life > 0) {
            dmg_info.time = 90;
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(SUB_R0_DIE, 0, 0, 0);
        }
        break;
    case 5:
        LifeDownSet2(this, 300, 0, 0);
        if (pG->sub_life > 0) {
            dmg_info.time = 90;
            setRno(SUB_R0_DAMAGE, 0, 0, 0);
            work0 = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(SUB_R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cSubChar::beginDamage()
{
    interrupt();
}

void cSubChar::endDamage()
{
    setFace(0);
}

void cSubChar::interrupt()
{
    setFace(0);
    setHand(0);
    if (*(u16*)r_no != 0x1000) {
        mot_base.count = 0xFF;
        atari_info.setPriority(cAtariInfo::PRIORITY_0);
        yarare_add[0].r = 200.0f;
        yarare_add[0].h = 130.0f;
        yarare_add[3].r = 150.0f;
        yarare_add[3].h = 110.0f;
        atari_info.on();
        if (flag & 0x100) {
            inSat();
            flag &= ~0x100;
        }
    }
    STA_OFF(STATUS_FLAG_2E);
    flag &= ~0x20;
    voiceStop();
}

int SubCharHideCheck()
{
    if (pSUB == NULL || pSUB->id != 3) {
        return 0;
    }
    cPlayer* sub = pSUB;
    if (sub->r_no[0] != PL_R0_MOVE) {
        return 0;
    }
    switch (sub->r_no[1]) {
    case PL_R1_STAND:
    case PL_R1_WALK:
    case PL_R1_BACK:
    case PL_R1_QUICK_TURN:
    case PL_R1_WEAPON:
        break;
    default:
        return 0;
    }
    return 1;
}

/* Puts him back to where he can stand when he is behind a wall or in the player. */
void cSubChar::inSat()
{
    Vec hit;
    Vec p;
    Vec from;
    Vec to;

    from.x = pPL->pos.x;
    from.y = pPL->pos.y + 300.0f;
    from.z = pPL->pos.z;
    to.x = pSUB->pos.x;
    to.y = pSUB->pos.y + 300.0f;
    to.z = pSUB->pos.z;
    if (SatMgr.hitCheck(from, to, &hit, &p, 0, 0)) {
        PSVECScale(&p, &p, 400.0f);
        PSVECAdd(&p, &hit, &p);
        p.y = pPL->pos.y;

        float y = SatMgr.getFloor(&p, NULL, 600.0f, 100000.0f, 0);
        if (y != -100000.0f) {
            p.y = y;
        }
        pSUB->setPos(p);
    }
    hit = parts->world;
    if (EmHitCheck(NULL, &p, &pPL->parts->world, &hit, 1)) {
        Vec old = pos;
        Vec dir;

        PSVECSubtract(&pos, &pPL->pos, &dir);
        NORMALIZE(dir);
        PSVECScale(&dir, &dir, 199.0f);
        PSVECAdd(&dir, &pPL->pos, &dir);
        setPos(dir);
        partsWorldCalc();
        EmAtCheck(this);
    }
}

int SubCharGetCondition()
{
    cSubChar* sub = (cSubChar*)pSUB;
    int condition;

    if (sub == NULL) {
        return 0;
    }
    condition = 0;
    if (sub->flag & 2 || *(u16*)sub->r_no == 0x1000) {
        condition |= 2;
    } else {
        condition |= 1;
    }
    if (STA_CK(STATUS_FLAG_48)) {
        condition |= 0x20;
    } else if (STA_CK(STATUS_FLAG_2F)) {
        condition |= 8;
    } else if (sub->flag & 8) {
        condition |= 0x20;
    } else if (sub->r_no[0] == SUB_R0_EVENT) {
        condition |= 0x20;
    } else if (sub->r_no[0] == SUB_R0_CORE && (sub->r_no[1] == SUB_R1_LADDER_WAIT || sub->r_no[1] == SUB_R1_WINDOW_WAIT)) {
        condition |= 0x10;
    } else if (*(u16*)sub->r_no == 0x1200) {
        condition |= 0x20;
    }
    return condition;
}

int cSubChar::voiceSet(u16 bank, u16 no)
{
    voiceStop();
    return snd_id = SndCall(bank, no, &getPartsPtr(4)->world, id, 0, NULL);
}

void cSubChar::voiceStop()
{
    if (snd_id) {
        SndStop(snd_id, 0);
    }
}

int SubCharVoiceSet(u16 bank, u16 no)
{
    cSubChar* sub = (cSubChar*)pSUB;
    if (!sub) {
        return 0;
    }
    return sub->voiceSet(bank, no);
}

void cSubChar::ignorePants(int on)
{
    pants_wait = on;
}
