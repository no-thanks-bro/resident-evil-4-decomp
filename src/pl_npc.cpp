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
#define NpcData(no) DataAdr(field_0x4d0->field_0x480, no)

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

cSubChar::cSubChar() : field_0x500(0), field_0x502(0)
{
    field_0x4d0 = this;
    field_0xa04 = NULL;
    field_0x9e0 = NULL;
    neckInit();
    face.init(0.0f);
    face.setKeep(0.4f);
}

cSubChar::~cSubChar()
{
    if (field_0x9e0) {
        if (field_0x9e0->isAlive()) {
            LightMgr.destroy(field_0x9e0);
        }
    }
    pSUB = NULL;
}

void cSubChar::init()
{
    initCloth();
    field_0x155 = 1;
    light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x40);
    atari_info.init(0.0f, -200.0f, 0.0f, 300.0f, 200.0f, 400.0f, 900.0f, 1, 0x1000, 10);
    if (field_0x9e0 == NULL) {
        field_0x9e0 = LightMgr.createBack(cLightMgr::LIT_TYPE_0, 2, 0, 0);
        if (field_0x9e0) {
            field_0x9e0->setParent(this);
        }
    }
    field_0x4d0->setTarget(4, 0.0f, 0.0f, 0.0f);
    field_0x4d0->setStatus(EM_STATUS_1);
    be_flag |= 0x2200000;
    field_0x6a0 = 0;
    field_0x6e4 = 0;
    onFlag(0x40);
    offFlag(1);
    offFlag(2);
    offFlag(8);
    field_0x6c8 = NULL;
    field_0x6c4 = NULL;
    atari_info.on();
    field_0x750 = 0;
    field_0x9f0 = pos;
    if (pG->field_0x7eed == 2) {
        YarareInit(this, 0.0f, -100.0f, 0.0f, 200.0f, 100.0f, 2, 1);
        YarareAdd(this, &field_0x760, 0.0f, 0.0f, 0.0f, 200.0f, 130.0f, 3, 1);
        YarareAdd(this, &field_0x7a0, -20.0f, -300.0f, 30.0f, 120.0f, 300.0f, 19, 1);
        YarareAdd(this, &field_0x7e0, 20.0f, -300.0f, 30.0f, 120.0f, 300.0f, 23, 1);
        YarareAdd(this, &field_0x820, 0.0f, 0.0f, 50.0f, 150.0f, 110.0f, 5, 1);
    } else {
        YarareInit(this, 0.0f, -30.0f, 0.0f, 140.0f, 100.0f, 2, 1);
        YarareAdd(this, &field_0x760, 0.0f, 0.0f, 0.0f, 150.0f, 130.0f, 3, 1);
        YarareAdd(this, &field_0x7a0, -20.0f, -300.0f, 0.0f, 120.0f, 300.0f, 19, 1);
        YarareAdd(this, &field_0x7e0, 20.0f, -300.0f, 0.0f, 120.0f, 300.0f, 23, 1);
    }
    if (mot_ck()) {
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(21), NULL, 0, 5, 0);
    } else {
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(113), NULL, 0, 5, 0);
    }
    motionMove();
    bust_pos[0] = getPartsPtr(29)->pos;
    bust_pos[1] = getPartsPtr(30)->pos;
    bust_pos[2] = getPartsPtr(26)->pos;
    motion.field_0xe4 = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
}

void cSubChar::move()
{
    if (field_0x500 & 1) {
        return;
    }
    hp = pG->sub_life;
    field_0x6f0.adjust();
    STA_OFF(STATUS_FLAG_2F);
    STA_OFF(STATUS_FLAG_42);
    STA_OFF(STATUS_FLAG_3C);
    field_0x550 = PlGetStatus();
    dmgCheck();
    damageCheck();
    if (r_no[0] == 4) {
        field_0xa04();
    } else {
        (this->*move_tbl[r_no[0]])();
    }
    if (field_0x6e4) {
        field_0x6e4--;
    }
    backCheckMove();
    neckCtrl();
    moveFace();
    field_0x6f0.move();
    shadowCtrl();
    partsWorldCalc();
    EmAtCheck(this);
    SatMgr.check(this, 0);
    atari_info.move();
    PartsWorldPosCalc(this);
    seqSeCtrl();
    moveCloth();
    moveBust();
    if (field_0xa00) {
        ShapeMove(field_0xa00);
    }

    float height;
    if (GetWaterHeight(pos, &height) && height > pos.y) {
        moveWater(this);
    }
    if (pG->field_0x7eed == 2 && *(u16*)r_no != 0x400 && !(field_0x550 & 0x10)) {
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
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 14:
            setRno(6, 0, 0, 0);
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
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, (void*)seq, 0, 4, 0);
            field_0x4d0->motionMove();
        }
        if (mot_ck()) {
            field_0x500 &= ~4;
        } else {
            field_0x500 |= 4;
        }
        field_0x67c = 0;
        if (!ckFlag(8)) {
            atari_info.on();
        }
        if (ckFlag(8)) {
            if (field_0x514 > 400.0f) {
                setRno(0, 1, 0, 0);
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
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, (void*)seq, 20, 4, 0);
        backCheckSet((void*)back);
        field_0x50a = Rnd();
        if (field_0x50a < 60) {
            field_0x50a += 60;
        }
        r_no[2] = 2;
    case 2:
        neckSet(pPL->pos);
        if (--field_0x50a == 255 && !checkBackEm()) {
            if (field_0x510 > 5.0f * PI / 6.0f || field_0x510 < -5.0f * PI / 6.0f) {
                field_0x50a = 60;
                r_no[2] = 20;
            } else if (field_0x510 > PI / 6.0f || field_0x510 < -PI / 6.0f) {
                field_0x50a = 6;
                r_no[2] = 10;
            } else {
                field_0x50a = Rnd();
                if (field_0x50a < 100) {
                    field_0x50a += 100;
                }
                r_no[2] = 30;
            }
        }
        break;
    case 10:
        if (field_0x510 < -PI / 16.0f) {
            if (mot_ck()) {
                mot = NpcData(56);
                seq = NpcData(96);
            } else {
                mot = NpcData(119);
                seq = NpcData(126);
            }
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, (void*)seq, 7, 5, 0);
            field_0x4d0->r_no[2] = 11;
        } else if (field_0x510 > PI / 16.0f) {
            if (mot_ck()) {
                mot = NpcData(57);
                seq = NpcData(97);
            } else {
                mot = NpcData(118);
                seq = NpcData(125);
            }
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, (void*)seq, 7, 5, 0);
            field_0x4d0->r_no[2] = 12;
        } else {
            field_0x4d0->r_no[2] = 1;
        }
        break;
    case 11:
        if (field_0x510 >= -PI / 16.0f) {
            field_0x4d0->r_no[2] = 1;
        }
        break;
    case 12:
        if (field_0x510 < PI / 16.0f) {
            field_0x4d0->r_no[2] = 1;
        }
        break;
    case 20:
        if (mot_ck()) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(29), (void*)NpcData(86), 7, 5, 0);
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(117), NULL, 7, 5, 0);
        }
        field_0x4d0->r_no[2] = 31;
    case 21:
        if (field_0x4d0->motion.field_0xd4 >= field_0x4d0->motion.field_0xdc - 1) {
            field_0x4d0->r_no[2] = 1;
        }
        break;
    case 30:
        setFace(2);
        if (!ckFlag(4)) {
            field_0x500 |= 4;
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(28), NULL, 7, 5, 0);
            r_no[2] = 31;
        } else {
            neckSet(pPL->pos);
            r_no[3] = Rnd();
            if (r_no[3] < 60) {
                field_0x50a += 60;
            }
            r_no[2] = 32;
        }
    case 31:
        if (field_0x4d0->motion.field_0xd4 >= field_0x4d0->motion.field_0xdc - 1 || checkBackEm()) {
            setFace(4);
            field_0x4d0->r_no[2] = 1;
        }
        break;
    case 32:
        neckSet(pPL->pos);
        if (--r_no[3] == 0 || checkBackEm()) {
            r_no[3] = 0;
            setFace(4);
            field_0x4d0->r_no[2] = 1;
        }
        break;
    case 40:
        if (field_0x4d0->motion.field_0xd4 >= field_0x4d0->motion.field_0xdc - 1) {
            field_0x4d0->r_no[2] = 0;
        }
        break;
    case 50:
        MotionSetCore(this, &motion, (void*)NpcData(70), NULL, 7, 1, 0);
        r_no[2] = 51;
    case 51:
        if (field_0x4d0->motion.field_0xd4 >= field_0x4d0->motion.field_0xdc - 1) {
            MotionSetCore(this, &motion, (void*)NpcData(71), NULL, 7, 5, 0);
            r_no[2] = 52;
        }
        break;
    case 52:
        break;
    }
    motionMove();
    if (ckFlag(2) && ckState(0x200) && !ckState(2)) {
        if (++field_0x67c > 150) {
            field_0x67c = 0;
            voiceSet(8, 2);
        }
    }
    backCheckCtrlFootwork();
    if (ckState(4)) {
        setRno(0, 6, 0, 0);
        return;
    }
    if (ckState(0x10)) {
        setRno(0, 4, 0, 0);
        return;
    }
    if (plDownCheck()) {
        setRno(0, 17, 0, 0);
        return;
    }
    if (!ckState(2) && ckState(1)) {
        setRno(0, 7, 0, 0);
        return;
    }
    if (ckFlag(2)) {
        return;
    }
    if (field_0x550 & 0x40000) {
        return;
    }
    if (field_0x6a0) {
        if (--field_0x6a0 == 0) {
            checkAnotherRoute();
        }
        return;
    }
    if (field_0x550 & 0x400) {
        return;
    }
    if (ckState(0x100)) {
        return;
    }
    if (STA_CK(STATUS_FLAG_30) && ckState(2)) {
        setRno(0, 7, 0, 0);
        return;
    }
    if (STA_CK(STATUS_FLAG_41) && ckState(2)) {
        if (r_no[2] < 50 || r_no[2] >= 60) {
            r_no[2] = 50;
        }
        return;
    }
    if (field_0x550 & 0x20000 && field_0x514 < 1000.0f) {
        return;
    }
    if (readyCheck()) {
        setRno(0, 1, 0, 0);
        return;
    }
    switch (actCheck()) {
    default:
        if (!(field_0x550 & 0x41F)) {
            break;
        }
        if (field_0x4d0->ckFlag(8) && !field_0x4d0->ckState(0x40)) {
            field_0x4d0->field_0x508 = 0;
            field_0x4d0->field_0x509 = 5;
            field_0x4d0->setRno(0, 1, 0, 0);
        } else if (field_0x514 > 1100.0f || field_0x6e4) {
            field_0x4d0->field_0x508 = 0;
            field_0x4d0->field_0x509 = 5;
            field_0x4d0->setRno(0, 1, 0, 0);
        }
        break;
    case 5:
    case 6:
        break;
    case 7:
        setRno(0, 2, 0, 0);
        break;
    case 8:
        setRno(0, 10, 0, 0);
        break;
    case 9:
        setRno(0, 12, 0, 0);
        break;
    }
}

void cSubChar::moveMove()
{
    static float stop_dist = 310.0f;

    switch (field_0x4d0->r_no[2]) {
    case 0:
        field_0x50a = 0;
        if (field_0x510 > 5.0f * PI / 6.0f || field_0x510 < -5.0f * PI / 6.0f) {
            if (!(field_0x500 & 0x10) && (ckPlRun() || field_0x514 > 3000.0f)) {
                MotionSetCore(this, &motion, (void*)NpcData(41), (void*)NpcData(91), 7, 5, 0);
                field_0x4d0->r_no[3] = 3;
            } else {
                MotionSetCore(this, &motion, (void*)NpcData(41), (void*)NpcData(91), 7, 5, 0);
                field_0x4d0->r_no[3] = 2;
            }
        } else {
            if (!(field_0x500 & 0x10) && (ckPlRun() || field_0x514 > 3000.0f)) {
                MotionSetCore(this, &motion, (void*)NpcData(40), (void*)NpcData(90), 7, 4, 0);
                field_0x4d0->r_no[3] = 1;
            } else {
                MotionSetCore(this, &motion, (void*)NpcData(39), (void*)NpcData(89), 7, 4, 0);
                field_0x4d0->r_no[3] = 0;
            }
        }
        checkAnotherRoute();
        if (!(field_0x500 & 8)) {
            atari_info.on();
        }
        field_0x580.blend_ratio = 0.0f;
        field_0x504 = 0;
        field_0x505 = 0;
        field_0x506 = 30;
        field_0x4d0->r_no[2] = 1;
    case 1:
        if (field_0x4d0->r_no[3] < 2) {
            ang.y += Muku(&pos, &field_0x520, ang.y, RAD(12.0f));
        }
        if (!field_0x4d0->motionMove()) {
            break;
        }
        field_0x4d0->r_no[2] = 2;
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
            field_0x4d0->r_no[3] = 1;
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
        field_0x4d0->r_no[2] = 3;
    case 3:
        motionMove();
        switch (field_0x4d0->r_no[3]) {
        case 0:
            if (!(field_0x500 & 0x10) && (ckPlRun() || field_0x514 > 3000.0f)) {
                field_0x508 = (int)(pPL->motion.field_0xd4 * 100.0f / pPL->motion.field_0xdc);
                field_0x509 = 3;
                r_no[2] = 2;
                r_no[3] = 1;
            }
            break;
        case 1:
            if (field_0x500 & 0x10 || (!ckPlRun() && field_0x514 < 550.0f)) {
                field_0x508 = (int)(pPL->motion.field_0xd4 * 100.0f / pPL->motion.field_0xdc);
                field_0x509 = 3;
                r_no[2] = 2;
                r_no[3] = 0;
            }
            break;
        }
        if (field_0x514 > 400.0f || field_0x500 & 8 || field_0x6e4) {
            ang.y += Muku(&pos, &field_0x520, ang.y, RAD(12.0f));
        } else if (field_0x550 & 4) {
            ang.y += Muku2(ang.y, LIMIT_ANGLE(pPL->ang.y + PI), RAD(6.0f));
        } else {
            ang.y += Muku2(ang.y, pPL->ang.y, RAD(6.0f));
        }
        if (field_0x500 & 8 || field_0x6e4) {
            if (field_0x514 <= 400.0f) {
                motion.flag &= ~1;
                r_no[2] = 4;
                field_0x67c = 0;
            }
        } else if (field_0x514 <= 400.0f) {
            if (pPL->r_no[0] == 0 && (pPL->r_no[1] == 0 || pPL->r_no[1] == 4)) {
                field_0x514 = 0.0f;
                setRno(0, 0, 0, 0);
            } else if (pPL->r_no[0] == 4) {
                field_0x514 = 0.0f;
                setRno(0, 0, 0, 0);
            }
        }
        break;
    case 4:
        motionMove();
        field_0x67c++;
        if (field_0x514 < 50.0f || field_0x67c > 6) {
            setPos(field_0x520);
            if (field_0x6e0 == 193.0f) {
                setRno(0, 0, 0, 0);
                field_0x502 |= 0x40;
            } else {
                r_no[2] = 10;
            }
        }
        break;
    case 10:
        if (Muku2(ang.y, field_0x6e0, PI) < 0.0f) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(56), (void*)NpcData(96), 4, 5, 0);
            r_no[2] = 11;
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(57), (void*)NpcData(97), 4, 5, 0);
            r_no[2] = 12;
        }
        motionMove();
        break;
    case 11:
        motionMove();
        if (Muku2(ang.y, field_0x6e0, PI) > 0.0f) {
            ang.y = field_0x6e0;
            field_0x502 |= 0x40;
            setRno(0, 0, 0, 0);
        }
        break;
    case 12:
        motionMove();
        if (Muku2(ang.y, field_0x6e0, PI) < 0.0f) {
            ang.y = field_0x6e0;
            field_0x502 |= 0x40;
            setRno(0, 0, 0, 0);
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

        PSVECSubtract(&field_0x520, &pos, &speed);
        PSVECScale(&speed, &speed, 0.4f);
        PSVECAdd(&pos, &speed, &pos);
    } else if (r_no[3] < 2) {
        float speed;

        if (field_0x4d0->r_no[3] == 0) {
            if (field_0x514 > 600.0f) {
                speed = 100.0f;
            } else if (field_0x514 <= stop_dist) {
                speed = 0.0f;
            } else {
                speed = (field_0x514 - stop_dist) * 100.0f / (600.0f - stop_dist);
            }
        } else {
            if (field_0x514 > 600.0f) {
                speed = 160.0f;
            } else if (field_0x514 <= stop_dist) {
                speed = 0.0f;
            } else {
                speed = (field_0x514 - stop_dist) * 160.0f / (600.0f - stop_dist);
            }
        }
        movePos(field_0x520, speed);
    }
    if (field_0x50a < 250) {
        field_0x50a++;
    }
    if (ckState(4)) {
        setRno(0, 6, 0, 0);
        return;
    }
    if (ckState(0x10)) {
        setRno(0, 4, 0, 0);
        return;
    }
    if (STA_CK(STATUS_FLAG_41) && ckState(2)) {
        setRno(0, 0, 50, 0);
        return;
    }
    if (!ckState(2) && ckState(1)) {
        setRno(0, 7, 0, 0);
        return;
    }
    if (STA_CK(STATUS_FLAG_30) && ckState(2)) {
        setRno(0, 7, 0, 0);
        return;
    }
    if (ckFlag(2)) {
        setRno(0, 0, 0, 0);
        return;
    }
    if (ckState(0x100)) {
        return;
    }
    if (field_0x6a0) {
        setRno(0, 0, 0, 0);
        return;
    }
    if (field_0x550 & 0x400 && !ckFlag(8)) {
        setRno(0, 0, 0, 0);
        return;
    }
    if (field_0x550 & 0x40000) {
        setRno(0, 0, 0, 0);
        return;
    }
    if (field_0x550 & 0x20000 && field_0x514 < 1000.0f && !ckFlag(8)) {
        setRno(0, 0, 0, 0);
        return;
    }
    switch (actCheck()) {
    case 1:
        setRno(0, 8, 0, 0);
        break;
    case 2:
        setRno(0, 8, 0, 1);
        break;
    case 3:
        field_0x502 |= 0x80;
        setRno(0, 18, 0, 0);
        break;
    case 4:
        setRno(0, 20, 0, 0);
        break;
    case 7:
        setRno(0, 2, 0, 0);
        break;
    case 8:
        setRno(0, 10, 0, 0);
        break;
    case 9:
        setRno(0, 12, 0, 0);
        break;
    case 11:
        setRno(0, 19, 0, 0);
        break;
    }
}

int cSubChar::readyOkCheck()
{
    if (field_0x550 & 0x10) {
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
    case 13:
    case 19:
    case 22:
    case 23:
    case 25:
    case 31:
    case 32:
        ofs = &atckPos2;
        break;
    }
    if (!(field_0x550 & 0x10)) {
        field_0x67c = 1;
    }
    switch (r_no[2]) {
    case 0:
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(32), NULL, 3, 5, 0);
        field_0x760.field_0x20 = 1.0f;
        field_0x760.field_0x24 = 1.0f;
        field_0x820.field_0x20 = 1.0f;
        field_0x820.field_0x24 = 1.0f;
        atari_info.off();
        STA_OFF(STATUS_FLAG_2E);
        field_0x500 |= 0x100;
        field_0x67c = 0;
        r_no[2] = 1;
    case 1:
        if (!(field_0x550 & 0x10)) {
            r_no[2] = 20;
        }
        if (motionMove()) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(33), NULL, 3, 5, 0);
            r_no[2] = 2;
        }
        break;
    case 2:
        motionMove();
        if (STA_CK(STATUS_FLAG_2E)) {
            STA_OFF(STATUS_FLAG_2E);
            if (!(field_0x550 & 0x2080)) {
                r_no[2] = 10;
            }
        }
        if (field_0x67c) {
            r_no[2] = 20;
        } else if (field_0x500 & 2) {
            r_no[2] = 20;
        }
        break;
    case 10:
        setHand(1);
        MotionSetCore(this, &motion, (void*)NpcData(35), NULL, 7, 5, 0);
        r_no[2] = 11;
    case 11:
        if (field_0x550 & 0x2080) {
            r_no[2] = 20;
        } else if (GetDistance(&pos, &pPL->pos) > 1000.0f * 1000.0f) {
            r_no[2] = 20;
        } else if (field_0x67c) {
            r_no[2] = 20;
        } else if (motionMove()) {
            setHand(0);
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(33), NULL, 3, 5, 0);
            motionMove();
            r_no[2] = 2;
        }
        break;
    case 20:
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(34), NULL, 3, 5, 0);
        STA_OFF(STATUS_FLAG_2E);
        field_0x760.field_0x20 = 200.0f;
        field_0x760.field_0x24 = 130.0f;
        field_0x820.field_0x20 = 150.0f;
        field_0x820.field_0x24 = 110.0f;
        atari_info.on();
        field_0x500 &= ~0x100;
        inSat();
        atari_info.set(300.0f, 200.0f, -10);
        setRno(0, 0, 40, 0);
        break;
    }
    if (r_no[2] < 20 && field_0x550 & 0x10) {
        field_0x540 = *ofs;
        field_0x540.z -= pPL->field_0x958->getAngle() * (1.0f / PI) * 300.0f;
        PSMTXMultVec(pPL->field_0x10, &field_0x540, &field_0x540);
        pos.x = pos.x * 0.7f + field_0x540.x * 0.3f;
        pos.z = pos.z * 0.7f + field_0x540.z * 0.3f;
        ang.y += Muku2(ang.y, pPL->ang.y, RAD(18.0f));
    }
}

void cSubChar::moveKagamu()
{
    if (pG->field_0x7eed == 2) {
        switch (field_0x4d0->r_no[2]) {
        case 0:
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(21), (void*)NpcData(82), 10, 4, 0);
            field_0x4d0->r_no[2]++;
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
            field_0x4d0->motionMove();
            if (field_0x550 & 0x10) {
                field_0x4d0->field_0x67c = 0;
            } else if (++field_0x4d0->field_0x67c > 2) {
                field_0x4d0->r_no[2]++;
            }
            break;
        }
        case 2:
            field_0x4d0->motionMove();
            setRno(0, 0, 0, 0);
            break;
        }
    } else {
        switch (field_0x4d0->r_no[2]) {
        case 0:
            if (mot_ck()) {
                field_0x4d0->motionSet(NpcData(21), 10, 0, 1, 0);
            } else {
                field_0x4d0->motionSet(NpcData(113), 10, 0, 1, 0);
            }
            field_0x4d0->r_no[3] = 0;
            field_0x4d0->r_no[2] = 1;
        case 1:
            field_0x4d0->motionMove();
            if (++field_0x4d0->r_no[3] > 5) {
                field_0x4d0->r_no[2] = 2;
            }
            break;
        case 2:
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(70), NULL, 1, 5, 0);
            field_0x4d0->r_no[2] = 3;
            field_0x530 = field_0x4d0->pos.y;
            field_0x4d0->atari_info.offOba();
        case 3:
            if (field_0x4d0->motion.field_0xd4 > 7.7f && field_0x4d0->motion.field_0xd4 < 8.3f) {
                field_0x502 |= 0x20;
            }
            if (field_0x4d0->motionMove()) {
                MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(71), NULL, 3, 5, 0);
                field_0x4d0->r_no[2] = 4;
            }
            break;
        case 4:
            field_0x4d0->motionMove();
            if (Key.on & 0x810) {
                field_0x4d0->field_0x67c = 0;
            } else if (++field_0x4d0->field_0x67c > 30) {
                MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(72), NULL, 3, 5, 0);
                field_0x4d0->atari_info.onOba();
                field_0x4d0->r_no[2] = 5;
            }
            break;
        case 5:
            if (field_0x4d0->motion.field_0xd4 > 11.7f && field_0x4d0->motion.field_0xd4 < 12.3f) {
                field_0x502 &= ~0x20;
            }
            if (field_0x4d0->motionMove()) {
                setRno(0, 0, 0, 0);
            }
            break;
        }
    }
}

void cSubChar::movePants()
{
    switch (field_0x4d0->r_no[2]) {
    case 0:
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(36), NULL, 7, 5, 0);
        voiceSet(8, 22);
        field_0x4d0->r_no[2] = 1;
    case 1:
        if (MotionMove(field_0x4d0, NULL)) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(37), NULL, 7, 5, 0);
            field_0x4d0->r_no[2] = 2;
        }
        ang.y += Muku(&pos, &pPL->pos, ang.y, RAD(18.0f));
        break;
    case 2:
        MotionMove(field_0x4d0, NULL);
        ang.y += Muku(&pos, &pPL->pos, ang.y, RAD(18.0f));
        if (!(field_0x502 & 4)) {
            field_0x4d0->r_no[2] = 3;
            field_0x4d0->r_no[3] = 0;
        }
        break;
    case 3:
        MotionMove(field_0x4d0, NULL);
        ang.y += Muku(&pos, &pPL->pos, ang.y, RAD(18.0f));
        if (field_0x502 & 4) {
            field_0x4d0->r_no[2] = 2;
        } else if (++field_0x4d0->r_no[3] > 30) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(38), NULL, 7, 5, 0);
            field_0x4d0->r_no[2] = 4;
        }
        break;
    case 4:
        if (MotionMove(field_0x4d0, NULL)) {
            setRno(0, 0, 0, 0);
        }
        break;
    }
}

void cSubChar::moveDown()
{
    switch (r_no[2]) {
    case 0:
        MotionSetCore(this, &motion, (void*)NpcData(70), NULL, 7, 5, 0);
        field_0x502 |= 0x20;
        field_0x4d0->r_no[2] = 1;
    case 1:
        if (motionMove()) {
            field_0x4d0->r_no[2] = 2;
        }
        break;
    case 2:
        MotionSetCore(this, &motion, (void*)NpcData(71), NULL, 7, 1, 0);
        r_no[2] = 3;
    case 3:
        if ((!ckState(2) && ckState(1)) || STA_CK(STATUS_FLAG_30)) {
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
            field_0x502 &= ~0x20;
            setRno(0, 0, 0, 0);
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

    PSMTXMultVec(field_0x10, &to, &to);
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

    switch (field_0x4d0->r_no[2]) {
    case 0:
        if (field_0x4d0->r_no[3] == 0) {
            if (!getScrActionPoint(p, dir, 0x20)) {
                setRno(0, 0, 0, 0);
                return;
            }
        } else {
            p = pos;
            dir.x = 0.0f;
            dir.y = field_0x678;
            dir.z = 0.0f;
        }
        field_0x6f0.set(this, p, dir, 10);
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(47), (void*)NpcData(106), 7, 5, 0);
        field_0x4d0->atari_info.offSca();
        atari_info.setPriority(cAtariInfo::PRIORITY_2);
        field_0x4d0->dmg_info.set(0, 0x80);
        field_0x4d0->cCoord::matUpdate();
        field_0x4d0->r_no[2] = 1;
    case 1:
        STA_ON(STATUS_FLAG_3C);
        if (field_0x4d0->motionMove()) {
            field_0x4d0->atari_info.onSca();
            atari_info.setPriority(cAtariInfo::PRIORITY_0);
            field_0x4d0->dmg_info.clear();
            setRno(0, 0, 0, 0);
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
    pl->field_0x480 = pPL->field_0x490->field_0x480;
    switch (pl->r_no[1]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)DataAdr(pl->field_0x480, 65), (void*)DataAdr(pl->field_0x480, 107), 0, 5, 0);
        pl->field_0x958->setTrans(false, 0);
        pl->r_no[1] = 1;
    case 1:
        if (pl->motionMove()) {
            pl->field_0x958->setTrans(true, 0);
            pl->endAction(0);
            EndPlDamage();
        }
        break;
    }
    pl->field_0x480 = pl->field_0x484;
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
        motionSet(field_0x502 & 0x80 ? NpcData(73) : NpcData(74), 3, 0, 0x201, 0);
        field_0x502 &= ~0x80;
        atari_info.off();
        dmg_info.set(0, 0x80);
        field_0x500 |= 0x20;
        field_0x6e4 = 0;
        r_no[2] = 1;
    case 1:
        motionMove();
        if (field_0x4d0->motion.field_0xd4 >= 41.0f) {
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
        PSMTXMultVec(pPL->field_0x10, &(Vec){ -501.4f, 3200.0f, 106.0f }, &pos);
        setPos(pos);
        SetPlDamage(this, plFall);
        pPL->dmg_info.set(0, 0x80);
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(66), (void*)NpcData(98), 7, 5, 0);
        atari_info.offSca();
        r_no[2] = 5;
    case 5:
        if (pG->field_0x7eed == 2) {
            if (field_0x4d0->motion.field_0xd4 > 10.7f && field_0x4d0->motion.field_0xd4 < 11.3f) {
                SndCall(8, 0x43, &pos, id, 0, NULL);
            }
            if (field_0x4d0->motion.field_0xd4 > 12.7f && field_0x4d0->motion.field_0xd4 < 13.3f) {
                SndCall(8, 0x45, &pos, id, 0, NULL);
            }
        }
        if (motionMove()) {
            atari_info.on();
            atari_info.setPriority(cAtariInfo::PRIORITY_0);
            dmg_info.clear();
            field_0x500 &= ~0x20;
            setRno(0, 0, 0, 0);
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
        switch (field_0x67c) {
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
            mot = field_0x4d0->field_0x6e8;
            seq = field_0x4d0->field_0x6ec;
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
        switch (field_0x67c) {
        default:
            r_no[2] = 1;
            break;
        case 3:
            r_no[2] = 2;
            break;
        case 4:
            r_no[2] = 4;
            field_0x678 = getJumpAdjY();
            break;
        }
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, (void*)seq, 3, 0x101, 0);
        atari_info.off();
        dmg_info.set(0, 0x80);
    case 1:
    case 3:
        STA_ON(STATUS_FLAG_3C);
        if (motionMove()) {
            atari_info.on();
            dmg_info.clear();
            setRno(0, 0, 0, 0);
        }
        break;
    case 2:
        STA_ON(STATUS_FLAG_3C);
        motionMove();
        if (field_0x4d0->motion.field_0xd4 >= 40.0f) {
            if (landCheck()) {
                atari_info.on();
                MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(48), (void*)NpcData(93), 0, 0x101, 0);
                motionMove();
                r_no[2] = 3;
            }
        }
        break;
    case 4:
        STA_ON(STATUS_FLAG_3C);
        if (field_0x4d0->motion.field_0xd4 <= 9.0f) {
            jumpAdjust();
        }
        if (field_0x4d0->motion.field_0xd4 >= 35.0f && field_0x4d0->motion.field_0xd4 <= 44.0f) {
            pos.y += field_0x678 * 0.1f;
        }
        if (motionMove()) {
            atari_info.on();
            dmg_info.clear();
            setRno(0, 0, 0, 0);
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
        if (field_0x67c) {
            mot = NpcData(79);
            seq = NpcData(103);
        } else {
            mot = NpcData(76);
            seq = NpcData(100);
        }
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, (void*)seq, 3, 5, 0);
        field_0x500 |= 0x20;
        r_no[2] = 1;
    case 1:
        if (motionMove()) {
            r_no[2] = 2;
        }
        break;
    case 2:
        if (field_0x67c) {
            mot = NpcData(80);
            seq = NpcData(104);
        } else {
            mot = NpcData(77);
            seq = NpcData(101);
        }
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, (void*)seq, 3, 5, 0);
        r_no[2] = 3;
    case 3:
        if (motionMove()) {
            if (--field_0x680 <= 0) {
                r_no[2] = 4;
            }
        }
        break;
    case 4:
        if (field_0x67c) {
            mot = NpcData(81);
            seq = NpcData(105);
        } else {
            mot = NpcData(78);
            seq = NpcData(102);
        }
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, (void*)seq, 3, 5, 0);
        r_no[2] = 5;
    case 5:
        if (motionMove()) {
            atari_info.on();
            dmg_info.clear();
            field_0x500 &= ~0x20;
            setRno(0, 0, 0, 0);
        }
        break;
    }
}

float cSubChar::getJumpAdjY()
{
    Vec p;

    p.x = -field_0x570.x;
    p.y = field_0x570.y;
    p.z = -field_0x570.z;
    PSVECScale(&p, &p, 3800.0f);
    PSVECAdd(&p, &field_0x560, &p);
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
    PSMTXMultVec(field_0x10, &from, &from);
    to.x = 300.0f;
    to.y = 300.0f;
    to.z = 800.0f;
    PSMTXMultVec(field_0x10, &to, &to);
    if (!(SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x80000)) {
        from.x = -35.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        PSMTXMultVecSR(field_0x10, &from, &from);
        PSVECAdd(&pos, &from, &pos);
    }
    from.x = -300.0f;
    from.y = 300.0f;
    from.z = 0.0f;
    PSMTXMultVec(field_0x10, &from, &from);
    to.x = -300.0f;
    to.y = 300.0f;
    to.z = 800.0f;
    PSMTXMultVec(field_0x10, &to, &to);
    if (!(SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x80000)) {
        from.x = 35.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        PSMTXMultVecSR(field_0x10, &from, &from);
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
        setRno(0, 0, 0, 0);
    }
}

void cSubChar::moveAux()
{
    field_0x6c4(this);
}

int cSubChar::checkArriveHide(tagVec& to)
{
    Vec from;
    Vec hit;
    Vec dir;
    Vec p;

    from.x = pos.x;
    from.y = field_0x690.y;
    from.z = pos.z;
    if (!(SatMgr.hitCheck(from, to, &hit, &hide_normal, 0, 0) & 8)) {
        return 0;
    }
    field_0x678 = Vu0Atan2f(-hide_normal.x, -hide_normal.z);
    dir.x = 0.0f;
    dir.y = field_0x678;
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
    from.y = p.y = field_0x690.y;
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
    from.y = p.y = field_0x690.y;
    if (!(SatMgr.hitCheck2(from, p, NULL, NULL, 0, 0) & 8)) {
        return 0;
    }
    field_0x690 = hit;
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
        field_0x500 &= ~0x102;
        field_0x690.y += 300.0f;
        dir = Muku(&pos, &field_0x690, ang.y, PI);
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
        dir = Muku(&pos, &field_0x690, ang.y, RAD(36.0f));
        field_0x4d0->ang.y += dir;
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
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(25), (void*)NpcData(85), 7, 5, 0);
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(116), NULL, 7, 5, 0);
        }
        field_0x688 = 0;
        r_no[2] = 6;
        break;
    case 6:
        is_low = pos.y + 1000.0f < field_0x690.y;
        RouteCkToPos(this, &field_0x690, &to, is_low | 2, &field_0x754);
        field_0x4d0->ang.y += Muku(&pos, &to, ang.y, RAD(12.0f));
        field_0x688++;
        if (checkArriveHide(field_0x690)) {
            ang.y = field_0x678;
            field_0x680 = 0;
            r_no[2] = 10;
        } else if (field_0x688 > 300) {
            STA_OFF(STATUS_FLAG_14);
            field_0x4d0->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            atari_info.on();
            setRno(0, 0, 0, 0);
        }
        motionMove();
        break;
    case 10:
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(47), (void*)NpcData(106), 7, 5, 0);
        cCoord::matUpdate();
        PSVECScale(&hide_normal, &to, 400.0f);
        PSVECAdd(&to, &field_0x690, &to);
        pos.x = to.x;
        pos.z = to.z;
        atari_info.onOba();
        field_0x4d0->atari_info.setPriority(cAtariInfo::PRIORITY_3);
        atari_info.offSca();
        dmg_info.set(0, 0x80);
        field_0x678 = getAdjustX(8) * 0.1f;
        field_0x684 = 10;
        r_no[2] = 11;
    case 11:
        if (field_0x678 != 0.0f && field_0x684) {
            PSMTXMultVecSR(field_0x4d0->field_0x10, &side, &ofs);
            PSVECScale(&ofs, &ofs, field_0x678);
            PSVECSubtract(&pos, &ofs, &pos);
            field_0x684--;
        }
        if (motionMove()) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(70), NULL, 7, 0, 0);
            STA_ON(STATUS_FLAG_14);
            field_0x684 = 6;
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
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(71), NULL, 7, 0, 0);
            r_no[2] = 14;
        }
        break;
    case 14:
        motionMove();
        if (field_0x680) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(72), NULL, 7, 5, 0);
            field_0x680 = motion.field_0xdc - 3;
            r_no[2] = 15;
        }
        break;
    case 15:
        if (field_0x680 > 0) {
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 200.0f / (motion.field_0xdc - 3);
            PSMTXMultVecSR(field_0x10, &ofs, &ofs);
            PSVECAdd(&pos, &ofs, &pos);
            field_0x680--;
        }
        if (motionMove()) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(47), (void*)NpcData(106), 7, 5, 0);
            r_no[2] = 16;
        }
        break;
    case 16:
        if (motionMove()) {
            STA_OFF(STATUS_FLAG_14);
            field_0x4d0->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            atari_info.on();
            dmg_info.clear();
            setRno(0, 0, 0, 0);
        }
        break;
    }
}

void cSubChar::moveStoop()
{
    if (!plDownCheck()) {
        field_0x67c = 1;
    }
    switch (r_no[2]) {
    case 0:
        MotionSetCore(this, &motion, (void*)NpcData(42), NULL, 7, 5, 0);
        field_0x67c = 0;
        r_no[2] = 1;
    case 1:
        if (motionMove()) {
            MotionSetCore(this, &motion, (void*)NpcData(43), NULL, 7, 5, 0);
            field_0x502 |= 0x20;
            r_no[2] = 2;
        }
        break;
    case 2:
        if (field_0x67c && !(field_0x500 & 2)) {
            r_no[2] = 3;
        }
        motionMove();
        break;
    case 3:
        MotionSetCore(this, &motion, (void*)NpcData(44), NULL, 7, 5, 0);
        field_0x502 &= ~0x20;
        r_no[2] = 4;
        break;
    case 4:
        if (motionMove()) {
            setRno(0, 0, 0, 0);
        }
        break;
    }
}

void cSubChar::moveFallWait()
{
    float dir;

    switch (r_no[2]) {
    case 0:
        field_0x688 = 0;
        field_0x68c = 0;
        if (mot_ck()) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(22), (void*)NpcData(83), 7, 5, 0);
            backCheckSet((void*)NpcData(24));
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(114), NULL, 7, 5, 0);
            backCheckSet(NULL);
        }
        field_0x680 = 0;
        if (!field_0x6e4) {
            field_0x6c0 = Vu0Atan2f(field_0x570.x, field_0x570.z) + PI;
            field_0x6c0 = LIMIT_ANGLE(field_0x6c0);
        }
        field_0x67c = 5;
        r_no[2] = 1;
    case 1:
        motionMove();
        dir = Muku2(field_0x4d0->ang.y, field_0x6c0, RAD(18.0f));
        field_0x4d0->ang.y += dir;
        if (field_0x67c) {
            field_0x67c--;
        }
        if (ABSF(dir) < RAD(9.0f) && field_0x67c == 0) {
            if (field_0x502 & 0x80 || checkSatAttr(500.0f) & 0x100010) {
                Vec v = { 17441.0f, 9000.0f, -5714.0f };

                v.y = pSUB->pos.y;
                if (pG->room_no == 0x111 && GetDistance(pSUB->pos, v) < 200.0f * 200.0f) {
                    r_no[2] = 30;
                } else {
                    field_0x67c = -1;
                    r_no[2] = 10;
                }
            } else {
                r_no[2] = 30;
            }
        }
        break;
    case 10:
        if (mot_ck()) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(21), (void*)NpcData(82), 7, 5, 0);
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(113), NULL, 7, 5, 0);
        }
        field_0x684 = 0;
        r_no[2] = 11;
    case 11:
        motionMove();
        if (field_0x502 & 4) {
            r_no[2] = 20;
        }
        break;
    case 20:
        MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(36), NULL, 7, 0, 0);
        voiceSet(8, 22);
        field_0x4d0->r_no[2] = 21;
    case 21:
        if (MotionMove(field_0x4d0, NULL)) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(37), NULL, 7, 4, 0);
            field_0x4d0->r_no[2] = 22;
        }
        break;
    case 22:
        MotionMove(field_0x4d0, NULL);
        if (!(field_0x502 & 4)) {
            field_0x4d0->r_no[2] = 23;
            field_0x4d0->r_no[3] = 0;
        }
        break;
    case 23:
        MotionMove(field_0x4d0, NULL);
        if (field_0x502 & 4) {
            field_0x4d0->r_no[2] = 22;
        } else if (++field_0x4d0->r_no[3] > 30) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(38), NULL, 7, 0, 0);
            field_0x4d0->r_no[2] = 24;
        }
        break;
    case 24:
        if (MotionMove(field_0x4d0, NULL)) {
            field_0x4d0->r_no[2] = 10;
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
            setRno(0, 0, 0, 0);
        }
        break;
    }

    Vec p;

    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 1300.0f;
    PSMTXMultVec(field_0x10, &p, &p);
    p.y = SatMgr.getFloor(&p, NULL, 600.0f, 100000.0f, 0) + 300.0f;
    if (GetDistance(&p, &pPL->pos) > 5000.0f * 5000.0f) {
        if (++field_0x68c == 300) {
            voiceSet(8, 20);
            field_0x68c = 0;
        }
    } else if (field_0x68c < 150) {
        field_0x68c++;
    }
    if (field_0x680 == 0) {
        if (field_0x67c == -1 && *(u16*)pPL->r_no != 0xE00) {
            field_0x680 = 1;
        }
    }
    if (field_0x680 != 0 && GetDistance(&p, &pPL->pos) < 3000.0f * 3000.0f
        && !SatMgr.hitCheck(p, pPL->parts->world, NULL, NULL, 0, 0)
        && !SatMgr.hitCheck(pPL->parts->world, p, NULL, NULL, 0, 0)
        && !EmHitCheck(NULL, NULL, &p, &pPL->parts->world, 1)) {
        ActBtn.set((ACTION_TYPE)0x1C, (SCE_PRIORITY)6, (void*)subAction, NULL, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        field_0x688 = 1;
    }
    if (!SatMgr.hitCheck(parts->world, pPL->parts->world, NULL, NULL, 0, 0) || ABSF(p.y - pos.y) < 900.0f) {
        setRno(0, 0, 0, 0);
        field_0x502 &= ~0x80;
    }
}

void cSubChar::moveLadderWait()
{
    switch (r_no[2]) {
    case 0:
        if (mot_ck()) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(28), NULL, 7, 5, 0);
            r_no[2] = 2;
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(113), NULL, 7, 5, 0);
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
        setRno(0, 0, 0, 0);
    }
}

void cSubChar::moveWindowWait()
{
    switch (r_no[2]) {
    case 0:
        if (mot_ck()) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(28), NULL, 7, 5, 0);
            r_no[2] = 2;
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(113), NULL, 7, 5, 0);
            r_no[2] = 1;
        }
        field_0x67c = 0;
        break;
    case 1:
        motionMove();
        break;
    case 2:
        motionMove();
        break;
    }
    if (pG->room_no == 0x11C) {
        if (++field_0x67c < 60) {
            return;
        }
    }
    if (SatMgr.hitCheck(parts->world, pPL->parts->world, NULL, NULL, 0, 0) == 0 &&
        SatMgr.hitCheck(pPL->parts->world, parts->world, NULL, NULL, 0, 0) == 0) {
        setRno(0, 0, 0, 0);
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
    PSMTXMultVec(field_0x10, &to, &to);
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
    PSMTXMultVec(field_0x4d0->field_0x10, &from, &from);
    from0 = from;
    to.x = 0.0f;
    to.y = height;
    to.z = 1000.0f;
    PSMTXMultVec(field_0x4d0->field_0x10, &to, &to);
    to0 = to;
    step.x = width / 10.0f;
    step.y = 0.0f;
    step.z = 0.0f;
    PSMTXMultVecSR(field_0x4d0->field_0x10, &step, &step);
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

    if (field_0x6c8) {
        field_0x6c8(this);
        return;
    }
    mot = 0;
    switch (r_no[1]) {
    case 0:
        beginDamage();
        field_0x760.field_0x20 = 200.0f;
        field_0x760.field_0x24 = 130.0f;
        field_0x820.field_0x20 = 150.0f;
        field_0x820.field_0x24 = 110.0f;
        atari_info.on();
        if (pG->field_0x7eed == 2) {
            switch (field_0x67c) {
            case 7:
                field_0x67c = 8;
                break;
            case 9:
                field_0x67c = 10;
                break;
            }
        }
        switch (field_0x67c) {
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
            EstSet(field_0x4d0, 0xFFFFFFFF, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 6 : 5, 0, 0, field_0x4d0, NULL);
            break;
        case 8:
            mot = NpcData(53);
            EstSet(field_0x4d0, 0xFFFFFFFF, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 6 : 5, 0, 0, field_0x4d0, NULL);
            break;
        case 9:
        case 10:
            mot = NpcData(52);
            EstSet(field_0x4d0, 0xFFFFFFFF, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 8 : 7, 0, 0, field_0x4d0, NULL);
            break;
        case 11:
            mot = NpcData(109);
            atari_info.off();
            break;
        }
        if (pG->field_0x7eed == 2) {
            if (pG->room_no == 0x200 || pG->room_no == 0x118) {
                atari_info.offOba();
            }
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, NULL, 3, 0, 0);
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, NULL, 3, 1, 0);
        }
        setFace(1);
        field_0x4d0->voiceSet(8, 9);
        field_0x4d0->r_no[1] = 1;
    case 1:
        if (field_0x4d0->motion.field_0xd4 >= 10.0f && field_0x67c == 11 && landCheck()) {
            atari_info.on();
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(110), NULL, 3, 1, 0);
            EstSet(field_0x4d0, 0xFFFFFFFF, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 10 : 9, 0, 0, field_0x4d0, NULL);
            r_no[1] = 10;
            if (pG->field_0x7eed == 2) {
                field_0x67c = 8;
                r_no[1] = 5;
            }
        }
        if (field_0x4d0->motionMove()) {
            switch (field_0x67c) {
            default:
                setFace(0);
                setRno(0, 0, 0, 0);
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
        if (MotionMove(field_0x4d0, NULL)) {
            if (field_0x67c == 7 || field_0x67c == 9) {
                pG->sub_life = hp = 0;
            }
        }
        break;
    case 5:
        if (field_0x67c == 8) {
            mot = NpcData(54);
        } else {
            mot = NpcData(55);
        }
        if (pG->field_0x7eed == 2) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, NULL, 3, 0, 0);
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)mot, NULL, 3, 1, 0);
        }
        r_no[1] = 6;
    case 6:
        if (motionMove()) {
            endDamage();
            setRno(0, 0, 0, 0);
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
        CamCtrl.deleteAttachCamera(pPL->motion.field_0xe4, pPL);
        if (field_0x502 & 0x20) {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(51), (void*)NpcData(128), 3, 0x81, 50);
        } else {
            MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(51), (void*)NpcData(128), 3, 0x81, 0);
            EstSet(this, 0xFFFFFFFF, NULL, NULL, 4, ChkWaterEffectEnable(pos) ? 4 : 3, 0, 0, this, NULL);
        }
        voiceSet(8, 13);
        atari_info.field_0x1c = 4;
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
    field_0x6c4(this);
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
                MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(25), (void*)NpcData(85), 10, 5, 0);
            } else {
                MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(116), (void*)NpcData(123), 10, 5, 0);
            }
            motion.flag &= ~1;
            r_no[2] = 1;
        case 1: {
            is_low = pos.y + 1000.0f < field_0x690.y;
            RouteCkToPos(this, &field_0x690, &to, is_low, &field_0x754);
            float dir = Muku(&pos, &to, ang.y, PI / 7.0f);

            ang.y += dir;
            if (ABSF(dir) < RAD(12.0f)) {
                if (mot_ck()) {
                    MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(25), (void*)NpcData(85), 10, 5, 0);
                } else {
                    MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(116), (void*)NpcData(123), 10, 5, 0);
                }
                r_no[2] = 2;
            }
            break;
        }
        case 2:
            is_low = pos.y + 1000.0f < field_0x690.y;
            RouteCkToPos(this, &field_0x690, &to, is_low, &field_0x754);
            ang.y += Muku(&pos, &to, ang.y, RAD(18.0f));
            if (GetDistance(pos, field_0x690) < 500.0f * 500.0f) {
                if (mot_ck()) {
                    MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(21), (void*)NpcData(82), 7, 5, 0);
                } else {
                    MotionSetCore(field_0x4d0, &field_0x4d0->motion, (void*)NpcData(113), NULL, 7, 5, 0);
                }
                setRno(5, 0, 0, 0);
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
    field_0x4d4 = 0;
    neck_ang.x = 0.0f;
    neck_ang.y = 0.0f;
    neck_ang.z = 0.0f;
}

void cSubChar::neckCtrl()
{
    cParts* p = getPartsPtr(3);

    p->field_0x114 |= 0x40000000;
    bool off = false;
    if (pPL->field_0x524 & 2) {
        off = true;
    }
    if (field_0x4d4 == 0 || (field_0x310 && field_0x310->blend_ratio != 0.0f) || off || pG->sub_life <= 0) {
        neck_ang.y += Muku2(neck_ang.y, 0.0f, RAD(9.0f));
    } else {
        if (field_0x4d4 > 0) {
            field_0x4d4--;
        }
        float y = ang.y + neck_ang.y;
        neck_ang.y += Muku(&pos, &pPL->pos, y, RAD(6.0f));
        if (neck_ang.y > RAD(45.0f)) {
            neck_ang.y = RAD(45.0f);
        } else if (neck_ang.y < -RAD(45.0f)) {
            neck_ang.y = -RAD(45.0f);
        }
    }
    p->field_0x1b0.y = neck_ang.y;
    field_0x4d4 = 0;
}

void cSubChar::neckSet(const tagVec& p)
{
    field_0x4f0 = p;
    field_0x4d4 = 1;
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
    if (sub->field_0x500 & 8) {
        return 0;
    }
    if (!(sub->field_0x550 & 0x10)) {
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
        field_0x502 |= 0x10;
    } else {
        field_0x502 &= ~0x10;
    }
    return caution;
}

int cSubChar::plDownCheck()
{
    return field_0x550 >> 15 & 1;
}

int cSubChar::fanceCheck()
{
    Vec from = { 0.0f, 400.0f, -300.0f };
    PSMTXMultVec(field_0x4d0->field_0x10, &from, &from);
    Vec to = { 0.0f, 400.0f, 600.0f };
    Vec hit;
    Vec normal;

    PSMTXMultVec(field_0x4d0->field_0x10, &to, &to);
    if (!(SatMgr.hitCheck(from, to, &hit, &normal, 0, 0) & 0x20)) {
        return 0;
    }
    from.x = 400.0f;
    from.y = 300.0f;
    from.z = 1000.0f;
    to.x = -400.0f;
    to.y = 300.0f;
    to.z = 1000.0f;
    PSMTXMultVec(field_0x4d0->field_0x10, &from, &from);
    PSMTXMultVec(field_0x4d0->field_0x10, &to, &to);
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
        PSVECAdd(&from, &field_0x4d0->pos, &from);
        Vec to = { 0.0f, 400.0f, 600.0f };
        Vec normal;
        Vec p;
        u16 no;
        cEmWindow* window;

        PSMTXMultVec(field_0x4d0->field_0x10, &to, &to);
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
        if (window->ChkBreakDir(&field_0x4d0->pos) == 2) {
            field_0x502 |= 0x80;
            setRno(0, 18, 0, 0);
            return 2;
        }
        field_0x678 = Vu0Atan2f(-normal.x, -normal.z);
        return 1;
    }
    return 0;
}

int cSubChar::fallLadderCheck()
{
    if (SubLadderClimbCk2(this)) {
        Vec v;

        PSVECSubtract(&field_0x520, &pos, &v);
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
        if (!(field_0x502 & 2)) {
            SubOpenDoorSet(door);
            return 1;
        }
    }
    return 0;
}

int cSubChar::readyCheck()
{
    if (field_0x500 & 8) {
        return 0;
    }
    if (field_0x550 & 0x10) {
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
    sub->setRno(0, 9, 0, 0);
    if (sub->field_0x6e4) {
        Vec p;

        p = sub->field_0x6b0;
        p.y = sub->pos.y;
        if (ABSF(sub->pos.y - sub->field_0x6b0.y) < 300.0f && GetDistance(&p, &sub->pos) < 5000.0f * 5000.0f) {
            float y = sub->field_0x6c0;
            Vec ang;

            sub->setPos(sub->field_0x6b0);
            ang.x = 0.0f;
            ang.y = y;
            ang.z = 0.0f;
            sub->setAng(ang);
        }
    }
    sub->field_0x6e4 = 0;
}

/* Is he at a place where something is to be done? field_0x67c is what. */
int cSubChar::actionCheck()
{
    int ret = 0;
    Vec from;
    Vec to;

    from.x = 0.0f;
    from.y = 300.0f;
    from.z = -300.0f;
    PSMTXMultVec(field_0x10, &from, &from);
    to = pPL->pos;
    to.y += 300.0f;
    if (!SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return 0;
    }

    u32 attr = field_0x554;
    if (attr & 0x200000) {
        field_0x4d0->field_0x67c = 0;
        ret = 1;
    } else if (attr & 0x2000) {
        field_0x4d0->field_0x67c = 1;
        ret = 1;
    } else if (attr & 0x1000) {
        field_0x4d0->field_0x67c = 2;
        ret = 1;
    } else if (attr & 0x80000) {
        field_0x4d0->field_0x67c = 4;
        ret = 1;
    } else if (attr & 0x100010) {
        if (isHigher(pos, pPL->pos)) {
            float dir = Vu0Atan2f(-field_0x570.x, -field_0x570.z);

            if (getCliffHeight(dir) < 2900.0f) {
                field_0x4d0->field_0x67c = 3;
                ret = 1;
            } else if (!field_0x6e4) {
                setRno(0, 18, 0, 0);
            }
        }
    }
    if (ret == 1) {
        Vec dir;

        dir.x = -field_0x570.x;
        dir.y = 0.0f;
        dir.z = -field_0x570.z;
        ang.y += Muku3(ang.y, &dir, PI);
    }
    if (field_0x6e4) {
        if (field_0x514 <= 300.0f && *(u16*)pPL->r_no != 0xE00) {
            if (getCliffHeight(field_0x6c0) < 2900.0f) {
                field_0x6e4 = 0;
                pos = field_0x6b0;
                ang.y = field_0x6c0;
                field_0x4d0->field_0x67c = 3;
                ret = 1;
            } else {
                setRno(0, 18, 0, 0);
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
        float dist = field_0x520.y - pos.y;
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
        field_0x67c = num < 1;
        field_0x680 = abs(num) - 2;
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

    field_0x502 &= ~4;
    if (pG->field_0x7eed == 1) {
        return;
    }
    if (pG->field_0x7eed == 2) {
        return;
    }
    if (field_0x9e4) {
        field_0x9e4--;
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
    if (pPL->r_no[0] == 0 && pPL->r_no[1] < 7) {
        PSVECSubtract(&pG->camera.target, &pG->camera.pos, &v);
        if (VecElevation(v) < PI / 7.0f) {
            return;
        }
    }
    field_0x502 |= 4;
}

int cSubChar::ckPlRun()
{
    return field_0x550 >> 3 & 1;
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
    switch (motion.field_0xcc & 3) {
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
    if (pG->field_0x7eed == 2) {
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
        float ratio = field_0x580.blend_ratio;

        MotionSetCore(this, &field_0x580, mot, NULL, 3, 4, 0);
        field_0x580.state |= 0x80000000;
        field_0x310 = &field_0x580;
        field_0x580.blend_ratio = ratio;
    } else {
        field_0x310 = NULL;
        field_0x580.blend_ratio = 0.0f;
    }
}

void cSubChar::backCheckMove()
{
    if (field_0x4d0->field_0x310 == NULL) {
        return;
    }
    switch (field_0x504) {
    case 0:
        break;
    case 1:
        if (field_0x4d0->field_0x310->blend_ratio > 0.0f) {
            field_0x4d0->field_0x310->blend_ratio -= 0.14f;
            if (field_0x4d0->field_0x310->blend_ratio < 0.0f) {
                field_0x4d0->field_0x310->blend_ratio = 0.0f;
                field_0x504 = 0;
            }
        }
        break;
    case 2:
        if (field_0x310->blend_ratio < 1.0f) {
            field_0x310->blend_ratio += 0.14f;
            if (field_0x310->blend_ratio > 1.0f) {
                field_0x310->blend_ratio = 1.0f;
                field_0x504 = 0;
            }
        }
        break;
    }
}

void cSubChar::backCheckCtrlFootwork()
{
    switch (field_0x505) {
    case 0:
        if (checkBackEm()) {
            field_0x504 = 2;
            field_0x506 = (Rnd() >> 2) + 30;
            field_0x505 = 1;
        }
        break;
    case 1:
        if ((s16)--field_0x506 < 0) {
            if (!checkBackEm()) {
                field_0x504 = 1;
                field_0x505 = 0;
            }
            field_0x506 = (Rnd() >> 2) + 30;
        }
        break;
    }
}

void cSubChar::backCheckCtrlMove()
{
    switch (field_0x505) {
    case 0:
        if ((s16)--field_0x506 < 0) {
            if (checkBackEm()) {
                field_0x504 = 2;
                field_0x506 = (Rnd() >> 2) + 30;
                field_0x505 = 1;
            }
        }
        break;
    case 1:
        if ((s16)--field_0x506 < 0) {
            if (!checkBackEm()) {
                field_0x504 = 1;
                field_0x505 = 0;
            }
            field_0x506 = (Rnd() >> 2) + 30;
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
    field_0xa04 = func;
}

/* Looks at what is around him and where he has to go now. */
void cSubChar::analyze()
{
    u32 flag;
    int ret;
    int num;

    anaSatInfo();
    if (GetDistance(pos, pPL->pos) < 2000.0f * 2000.0f) {
        field_0x502 |= 2;
    } else {
        field_0x502 &= ~2;
    }
    num = EmMgr.getArrayNum();
    field_0x502 &= ~0x201;
    if (!(field_0x500 & 8)) {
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
            if (em->id >= 0x50) {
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
                field_0x502 |= 0x200;
            }
            if (dist < 1000.0f * 1000.0f) {
                field_0x502 |= 1;
            }
        }
    }
    if (field_0x6a4) {
        if (moveAnotherRoute()) {
            field_0x6a4 = NULL;
        }
    }
    if (field_0x6e4) {
        if (!SatMgr.hitCheck(parts->world, pPL->parts->world, NULL, NULL, 0, 0)) {
            field_0x6e4 = 0;
        }
    }
    flag = 0;
    if (ABSF(field_0x520.y - pos.y) > 1000.0f) {
        flag = 1;
    }
    if (field_0x6a4) {
        if (ABSF(field_0x6a4->pos.y - pos.y) > 1000.0f) {
            flag = 1;
        }
        ret = RouteCkToPos(this, &field_0x6a4->pos, &field_0x520, flag, &field_0x754);
    } else if (field_0x500 & 8) {
        if (ABSF(field_0x6d0.y - pos.y) > 1000.0f) {
            flag = 1;
        }
        ret = RouteCkToPos(this, &field_0x6d0, &field_0x520, flag, &field_0x754);
    } else if (field_0x6e4) {
        if (ABSF(field_0x6b0.y - pos.y) > 1000.0f) {
            flag = 1;
        }
        ret = RouteCkToPos(this, &field_0x6b0, &field_0x520, flag, &field_0x754);
    } else {
        static u8 near_time = 0;

        if (near_time) {
            near_time--;
        }
        if (field_0x550 & 0xE) {
            near_time = 5;
        }
        if (near_time == 0 && (GetDistance(&pos, &pPL->pos) > 4000.0f * 4000.0f || !(field_0x550 & 0xE))) {
            if (ABSF(pPL->pos.y - pos.y) > 1000.0f) {
                flag = 1;
            }
            ret = RouteCkToPos(this, &pPL->pos, &field_0x520, flag, &field_0x754);
        } else {
            float y;

            if (r_no[1] != 0 && r_no[1] != 2) {
                if (field_0x550 & 4) {
                    static const Vec front = { 400.0f, 300.0f, 200.0f };

                    field_0x520 = front;
                } else {
                    static const Vec back = { 400.0f, 300.0f, -400.0f };

                    field_0x520 = back;
                }
                PSMTXMultVec(pPL->field_0x10, &field_0x520, &field_0x520);
            } else {
                field_0x520 = pPL->pos;
            }
            y = SatMgr.getFloor(&field_0x520, NULL, 1000.0f, 1000.0f, 0);
            if (y != -100000.0f) {
                field_0x520.y = y + 100.0f;
            }
            if (SatMgr.hitCheck(pPL->parts->world, field_0x520, NULL, NULL, 0, 0)) {
                Vec dir;

                PSVECSubtract(&field_0x520, &pPL->parts->world, &dir);
                NORMALIZE(dir);
                PSVECScale(&dir, &dir, -400.0f);
                PSVECAdd(&field_0x520, &dir, &field_0x520);
            }
            if (ABSF(field_0x520.y - pos.y) > 1000.0f) {
                flag = 1;
            }
            ret = RouteCkToPos(this, &field_0x520, &field_0x520, flag, &field_0x754);
        }
    }
    if (SatMgr.hitCheck(pos, field_0x520, NULL, NULL, 0, 0)) {
        field_0x514 = GetDistance3(&pos, &field_0x520);
    } else {
        Vec p;

        p.x = field_0x520.x;
        p.y = pos.y;
        p.z = field_0x520.z;
        field_0x514 = GetDistance3(&pos, &p);
    }
    if (!ret) {
        field_0x514 += 10000.0f;
    }
    field_0x510 = GetXZAngleLocal(&pos, &field_0x520, ang.y);
    field_0x510 = LIMIT_ANGLE(field_0x510);
    pantsCheck();
    cautionCheck();
    frontCheck();
}

void cSubChar::frontCheck()
{
    Vec v;

    field_0x502 &= ~0x100;
    PSVECSubtract(&field_0x520, &pos, &v);
    if (v.x == 0.0f && v.z == 0.0f) {
        return;
    }
    v.y = 0.0f;
    NORMALIZE(v);
    PSVECScale(&v, &v, 1500.0f);
    PSVECAdd(&v, &pos, &v);
    if (DmgMgr.hitCheck(&v, NULL)) {
        field_0x502 |= 0x100;
    }
}

void cSubChar::anaSatInfo()
{
    Vec from = { 0.0f, 400.0f, 0.0f };
    Vec to;

    PSVECAdd(&from, &field_0x4d0->pos, &from);
    field_0x554 = 0;
    float dir = Muku(&pos, &field_0x520, ang.y, PI);
    if (ABSF(dir) > RAD(30.0f)) {
        return;
    }
    to.x = field_0x520.x;
    to.y = from.y;
    to.z = field_0x520.z;
    int attr = SatMgr.hitCheck(from, to, &field_0x560, &field_0x570, 0, 0);
    if (attr & 0x1000000) {
        if (GetDistance(from, field_0x560) > 600.0f * 600.0f) {
            return;
        }
        field_0x554 = attr;
        field_0x502 |= 8;
    }
}

void cSubChar::beginEvent(u32)
{
    interrupt();
    atari_info.off();
}

void cSubChar::endEvent(u32)
{
    be_flag |= 0x200000;
    if (*(u16*)r_no != 0x1000) {
        atari_info.on();
    }
}

void cSubChar::control(MODE mode)
{
    if (hp <= 0) {
        return;
    }
    field_0x500 &= ~0x18;
    field_0x500 |= 0x40;
    switch (mode) {
    case MODE_0:
        field_0x500 |= 1;
        break;
    case MODE_1:
        if (r_no[0] == 5) {
            setRno(0, 0, 0, 0);
        }
        if (*(u16*)r_no != 0x1000) {
            field_0x500 &= ~1;
            field_0x500 |= 2;
        }
        break;
    case MODE_3:
        if (r_no[0] == 5) {
            setRno(0, 0, 0, 0);
        }
        if (*(u16*)r_no != 0x1000) {
            setPos(pPL->pos);
        }
        setRno(0, 0, 0, 1);
    case MODE_2:
        if (r_no[0] == 5) {
            setRno(0, 0, 0, 0);
        }
        if (*(u16*)r_no != 0x1000) {
            field_0x500 &= ~3;
        }
        break;
    case MODE_4:
        field_0x500 &= ~2;
        field_0x500 |= 8;
        if (field_0x6d0.x != 193.0f) {
            setRno(0, 1, 0, 0);
        } else if (field_0x6e0 != 193.0f) {
            field_0x6d0 = pos;
            setRno(0, 1, 0, 0);
        } else {
            setRno(0, 0, 0, 0);
        }
        break;
    case MODE_5:
        init();
        setRno(0, 0, 0, 0);
        break;
    case MODE_6:
        if (r_no[0] == 0) {
            if (ckFlag(0x40)) {
                field_0x500 |= 2;
                field_0x500 &= ~0x40;
                setRno(0, 0, 0, 0);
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
    PSMTXMultVec(sub->field_0x10, &to, &to);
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
    case 0:
        switch (sub->r_no[1]) {
        case 0:
            status |= 1;
            break;
        case 1:
            status |= 2;
            break;
        case 10:
            switch (sub->field_0x67c) {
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
        case 15:
            status |= 0x1000000;
            break;
        case 16:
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
    case 1:
    case 2:
    case 3:
        status |= 0x80;
        break;
    case 4:
        break;
    case 5:
        switch (sub->r_no[1]) {
        case 0:
            status |= 1;
            break;
        case 1:
            status |= 8;
            break;
        }
        break;
    }
    if (STA_CK(STATUS_FLAG_42)) {
        status |= 0x2000000;
    }
    if (!(sub->field_0x500 & 0x40)) {
        status |= 0x400000;
    } else if (sub->field_0x500 & 2) {
        status |= 0x40000000;
    } else if (sub->field_0x500 & 1) {
        status |= 0x40000000;
    } else if (*(u16*)sub->r_no == 0x1000) {
        status |= 0x40000000;
    } else {
        status |= 0x20000000;
    }
    if (sub->ckFlag(8) && sub->ckState(0x40)) {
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

    field_0x6a4 = NULL;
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
        if (p->field_0x16 != 0) {
            continue;
        }
        if (p->field_0x17 >= 2) {
            continue;
        }
        dist = SQ_DIST(&pos, &p->pos);
        if (dist > 2000.0f * 2000.0f) {
            continue;
        }
        if (p->field_0x17 == 1) {
            int found = 0;

            for (int j = 0; j < pG->emi->num; j++) {
                EMI_POINT* q = &pG->emi->point[j];

                if (q->type != 11) {
                    continue;
                }
                if (q->kind != p->kind) {
                    continue;
                }
                if (q->field_0x16 != 0) {
                    continue;
                }
                if (q->field_0x17 != 2) {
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
        if (p->field_0x16 != 1) {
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
    field_0x6a4 = p;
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
    if (field_0x6a4 == NULL) {
        none = 1;
    }
    if (none) {
        field_0x6a4 = NULL;
        return 1;
    }
    if (field_0x6a4->field_0x16 >= 2) {
        dist = SQ_DIST(&pos, &pPL->pos);
        if (dist < 2000.0f * 2000.0f) {
            return 1;
        }
    }
    dist = SQ_DIST(&pos, &field_0x6a4->pos);
    if (dist > 1000.0f * 1000.0f) {
        return 0;
    }

    int no = -1;
    for (int i = 0; i < pG->emi->num; i++) {
        p = &pG->emi->point[i];
        if (p->type != 11) {
            continue;
        }
        if (p->kind != field_0x6a4->kind) {
            continue;
        }
        if (p->field_0x16 != field_0x6a4->field_0x16 + 1) {
            continue;
        }
        no = i;
        break;
    }
    if (no == -1) {
        return 1;
    }
    field_0x6a4 = p;
    return 0;
}

void cSubChar::damageCheck()
{
    if (dmg_info.flag == 0) {
        return;
    }
    if (pG->field_0x7eed == 2) {
        u32 blood;
        Vec p;
        Vec dir;

        switch (dmg_info.kind) {
        case 25:
        case 31:
        case 32:
            return;
        }
        dmg_info.flag = 0;
        blood = 14;
        switch (dmg_info.kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 11:
        case 17:
        case 20:
        case 21:
        case 26:
        case 27:
        case 29:
            blood = 15;
            break;
        }
        EmDmBloodSet2(field_0x4d0, 4, blood, 0, 0, 0);
        if (EmGetDmPos(field_0x4d0, &p, &dir)) {
            switch (dmg_info.kind) {
            case 13:
            case 18:
            case 19:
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
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 14:
        case 16:
        case 17:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 45:
        case 46:
        case 47:
            return;
        }
    }
    if (field_0x6c8) {
        setRno(1, 0, 0, 0);
        dmg_info.flag = 0;
        return;
    }
    interrupt();
    switch (dmg_info.kind) {
    default:
        dmg_info.time = 1;
        LifeDownSet2(this, 9999, 0, 0);
        if (STA_CK(STATUS_FLAG_3C)) {
            setRno(1, 0, 0, 0);
            field_0x67c = 11;
        } else if (pG->sub_life > 0) {
            setRno(1, 0, 0, 0);
            field_0x67c = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(2, 0, 0, 0);
        }
        STA_OFF(STATUS_FLAG_3C);
        break;
    case 13:
    case 18:
    case 19:
        dmg_info.time = 1;
        if (pG->room_no == 0x200 || pG->room_no == 0x118) {
            if (pG->field_0x7eed == 2) {
                dmg_info.time = 90;
            }
        }
        if (dmg_info.field_0x10 > 3000.0f * 3000.0f) {
            setRno(0, 7, 0, 0);
        } else {
            LifeDownSet2(this, 9999, 0, 0);
            setRno(1, 0, 0, 0);
            if (Front_check(this, &dmg_info.pos, PI / 2.0f)) {
                field_0x67c = 7;
                ang.y += Muku(&pos, &dmg_info.pos, PI, PI);
            } else {
                field_0x67c = 9;
                ang.y += Muku(&pos, &dmg_info.pos, PI, PI);
            }
        }
        STA_OFF(STATUS_FLAG_3C);
        break;
    case 24:
        dmg_info.time = 60;
        LifeDownSet2(this, 300, 0, 0);
        if (pG->sub_life > 0) {
            setRno(1, 0, 0, 0);
            field_0x67c = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(2, 0, 0, 0);
        }
        STA_OFF(STATUS_FLAG_3C);
        break;
    case 25:
    case 31:
    case 32:
        if (r_no[0] != 5) {
            setRno(1, 0, 0, 0);
            if (Front_check(this, pPL, PI / 2.0f)) {
                field_0x67c = 2;
            } else {
                field_0x67c = 3;
            }
        }
        break;
    case 14:
    case 23:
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
            field_0x678 = dir;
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
            field_0x678 = LIMIT_ANGLE(dir + PI);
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
        field_0x678 = 123.0f;
    }
    setRno(1, 0, 0, 0);
    field_0x67c = kind;
}

void cSubChar::registPlAction(const tagVec& p, float ang_y, u8)
{
    field_0x6b0 = p;
    field_0x6c0 = ang_y;
    field_0x6e4 = 240;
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
            EstSet(sub, 0xFFFFFFFF, NULL, NULL, 1, 0x21, 0, 0, sub, NULL);
        }
        float dist = GetDistance(&old_pos, &sub->pos);
        if (wait) {
            wait--;
        } else if (dist > far) {
            EstSet(sub, 0xFFFFFFFF, NULL, NULL, 1, 0x23, 0, 0, sub, NULL);
            wait = 10;
        } else if (dist > near) {
            EstSet(sub, 0xFFFFFFFF, NULL, NULL, 1, 0x22, 0, 0, sub, NULL);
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
    if (GetDistance3(&waist->world, &waist->field_0xb0) > 5.0f) {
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
    PSMTXConcat(p->parent->field_0x10, p->field_0x10, p->field_0x10);
    p->world.x = p->field_0x10[3][0];
    p->world.y = p->field_0x10[3][1];
    p->world.z = p->field_0x10[3][2];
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

    if (field_0x500 & 0x20) {
        off = true;
    }

    if (pG->camera.pos.y < field_0x4d0->pos.y) {
        off = true;
    }
    if (field_0x4d0->field_0x150 && field_0x4d0->field_0x150->y < 0.8f) {
        off = true;
    }
    if (off) {
        if (field_0x4d0->field_0x15c_b[0] < 240) {
            field_0x4d0->field_0x15c_b[0] += 16;
        } else {
            field_0x4d0->field_0x15c_b[0] = 255;
        }
    } else {
        if (field_0x4d0->field_0x15c_b[0] >= 16) {
            field_0x4d0->field_0x15c_b[0] -= 16;
        } else {
            field_0x4d0->field_0x15c_b[0] = 0;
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
    if (field_0x6c8) {
        if (type == 1 || type == 4) {
            setRno(1, 0, 0, 0);
        }
        dmg_info.flag = 0;
        return;
    }
    if (pG->field_0x7eed == 2) {
        return;
    }
    if (r_no[0] == 5) {
        return;
    }
    switch (type) {
    case 2:
    case 8:
        LifeDownSet2(this, pG->sub_life_max, 0, 0);
        if (STA_CK(STATUS_FLAG_3C)) {
            setRno(1, 0, 0, 0);
            field_0x67c = 11;
        } else if (pG->sub_life > 0) {
            dmg_info.time = 90;
            setRno(1, 0, 0, 0);
            field_0x67c = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(2, 0, 0, 0);
        }
        STA_OFF(STATUS_FLAG_3C);
        LifeDownSet2(this, pG->sub_life_max, 0, 0);
        if (STA_CK(STATUS_FLAG_3C)) {
            setRno(1, 0, 0, 0);
            field_0x67c = 11;
        } else if (pG->sub_life > 0) {
            dmg_info.time = 90;
            setRno(1, 0, 0, 0);
            field_0x67c = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(2, 0, 0, 0);
        }
        break;
    case 1:
    case 4:
        LifeDownSet2(this, pG->sub_life_max, 0, 0);
        if (STA_CK(STATUS_FLAG_3C)) {
            setRno(1, 0, 0, 0);
            field_0x67c = 11;
        } else if (pG->sub_life > 0) {
            dmg_info.time = 90;
            setRno(1, 0, 0, 0);
            field_0x67c = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(2, 0, 0, 0);
        }
        break;
    case 5:
        LifeDownSet2(this, 300, 0, 0);
        if (pG->sub_life > 0) {
            dmg_info.time = 90;
            setRno(1, 0, 0, 0);
            field_0x67c = 2;
        } else {
            dmg_info.time = 0x80;
            setRno(2, 0, 0, 0);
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
        field_0x6f0.count = 0xFF;
        atari_info.setPriority(cAtariInfo::PRIORITY_0);
        field_0x760.field_0x20 = 200.0f;
        field_0x760.field_0x24 = 130.0f;
        field_0x820.field_0x20 = 150.0f;
        field_0x820.field_0x24 = 110.0f;
        atari_info.on();
        if (field_0x500 & 0x100) {
            inSat();
            field_0x500 &= ~0x100;
        }
    }
    STA_OFF(STATUS_FLAG_2E);
    field_0x500 &= ~0x20;
    voiceStop();
}

int SubCharHideCheck()
{
    if (pSUB == NULL || pSUB->id != 3) {
        return 0;
    }
    cPlayer* sub = pSUB;
    if (sub->r_no[0] != 0) {
        return 0;
    }
    switch (sub->r_no[1]) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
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
    if (sub->field_0x500 & 2 || *(u16*)sub->r_no == 0x1000) {
        condition |= 2;
    } else {
        condition |= 1;
    }
    if (STA_CK(STATUS_FLAG_48)) {
        condition |= 0x20;
    } else if (STA_CK(STATUS_FLAG_2F)) {
        condition |= 8;
    } else if (sub->field_0x500 & 8) {
        condition |= 0x20;
    } else if (sub->r_no[0] == 5) {
        condition |= 0x20;
    } else if (sub->r_no[0] == 0 && (sub->r_no[1] == 0x13 || sub->r_no[1] == 0x14)) {
        condition |= 0x10;
    } else if (*(u16*)sub->r_no == 0x1200) {
        condition |= 0x20;
    }
    return condition;
}

int cSubChar::voiceSet(u16 bank, u16 no)
{
    voiceStop();
    return field_0x750 = SndCall(bank, no, &getPartsPtr(4)->world, id, 0, NULL);
}

void cSubChar::voiceStop()
{
    if (field_0x750) {
        SndStop(field_0x750, 0);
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
    field_0x9e4 = on;
}
