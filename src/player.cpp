#include "new.h"
#include "player.h"
#include "angle.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "cdataswap.h"
#include "em.h"
#include "em_atck.h"
#include "em_rack.h"
#include "espgen42.h"
#include "est.h"
#include "global.h"
#include "libc.h"
#include "main_mem.h"
#include "motion.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_damage.h"
#include "pl_event.h"
#include "pl_npc.h"
#include "pl_push.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "sce_sys.h"
#include "shape.h"
#include "sub.h"
#include "vu0math.h"

/* Is the motion at this frame now? */
#define FRAME(m, n) ((m)->motion.field_0xd4 > (n) - 0.3f && (m)->motion.field_0xd4 < (n) + 0.3f)

static void moveNormal(cPlayer*);
static void moveStand(cPlayer*);
static void moveWalk(cPlayer*);
static void moveBack(cPlayer*);
static void moveRun(cPlayer*);
static void moveTurn(cPlayer*);
static void moveQuickTurn(cPlayer*);
static void moveWeapon(cPlayer*);
static void moveBoat(cPlayer*);
static void moveLadder(cPlayer*);
static void moveSquat(cPlayer*);
static void moveJump(cPlayer*);
static void moveCall(cPlayer*);
static void moveSpecial(cPlayer*);
static void moveStepUp(cPlayer*);
static void moveStepDown(cPlayer*);
static void movePush(cPlayer*);
static void moveFance(cPlayer*);
static void moveFall(cPlayer*);
static void moveSubDie(cPlayer*);
static int fanceSpaceCheck(cPlayer*);
static void fanceAdjust(cPlayer*);
static int landCheck(cPlayer*);
static float fanceHeight(cPlayer*);

/* For each part of the player: the one on the other side of the body */
u16 pl00_mirror[130] = {
    0, 1, 2, 3, 4, 11, 12, 13, 14, 15, 16, 5, 6, 7, 8, 9, 10, 17,
    22, 23, 24, 25, 18, 19, 20, 21, 27, 26, 28, 29, 30, 31, 32, 33, 34, 35,
    36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53,
    54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89,
    90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107,
    108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125,
    126, 127, 128, 129,
};

void (*Pl_func_tbl[])(cPlayer*) = {
    moveNormal,
    Pl_R0_Damage,
    Pl_R0_Die,
    (void (*)(cPlayer*))EmScenario,
    NULL,
    Pl_R0_Event,
    moveSubDie,
};

/* The steps of moveNormal, by r_no[1] */
void (*Pl_func_move_tbl[])(cPlayer*) = {
    moveStand,
    moveWalk,
    moveBack,
    moveRun,
    moveTurn,
    moveQuickTurn,
    moveWeapon,
    moveStepUp,
    moveStepDown,
    movePush,
    moveSpecial,
    PlKnifeMove,
    moveFance,
    NULL,
    moveFall,
    moveBoat,
    moveLadder,
    moveSquat,
    NULL,
    moveJump,
    moveCall,
    NULL,
};

void (*WeaponMoveFunc)(cPlayer*) = NULL;
void (*BoatMoveFunc)(cPlayer*) = NULL;

cMot3 mot3;
cMot3Ratio m3r;
Vec PlFancePos;
s32 PlFanceFlag;

void PlayerInit()
{
    PlayerLifeReset();
    pG->pl_life_max = pG->pl_life;
    ReleaseWepData();
    pG->field_0x7ef0 = 1;
}

/* Full life, by who the player is. */
void PlayerLifeReset()
{
    switch (pG->field_0x7eea) {
    case 0:
        pG->pl_life = pG->pl_life_max = 1200;
        if (SYS_CK(SYSTEM_FLAG_01)) {
            pG->pl_life = pG->pl_life_max = 1860;
        }
        break;
    case 1:
        pG->pl_life = pG->pl_life_max = 600;
        break;
    case 2:
        pG->pl_life = pG->pl_life_max = 1560;
        if (SYS_CK((SYSTEM_FLAG)19)) {
            pG->pl_life = pG->pl_life_max = 1200;
        }
        break;
    case 3:
        pG->pl_life = pG->pl_life_max = 1680;
        break;
    case 4:
        pG->pl_life = pG->pl_life_max = 2400;
        break;
    case 5:
        pG->pl_life = pG->pl_life_max = 1860;
        break;
    default:
        pG->pl_life = pG->pl_life_max = 1200;
        break;
    }
    pG->sub_life = pG->sub_life_max = 600;
}

cPlayer::cPlayer()
{
    field_0x524 = 0;
    pPL = this;
    hp = pG->pl_life;
    field_0x480 = (u32*)0x710800;
    field_0x528 = (u32*)mem_alloc(0x1B4, NULL, 0, true, 13, 16);
    memset(field_0x528, 0, 0x1B4);
    field_0x52c = (u32*)mem_alloc(0x30, NULL, 0, true, 13, 16);
    memset(field_0x52c, 0, 0x30);
    Flg_on(&field_0x524, 31);
}

void cPlayer::init0()
{
    field_0x958 = new cPlWep;
    body = new cPlBody(this);
    push = new cPlPush(this);
    waist = new cPlWaist;
    field_0x974 = new cMotBase;
}

void cPlayer::init1()
{
    neck = new cPlNeck(this);
    be_flag |= 0x2000000;
    be_flag |= 0x4000000;
    be_flag |= 0x1000000;
    field_0x157 = 7;
    light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 1);
    state.SetLightIgnore(1);
    atari_info.init(0.0f, -200.0f, 0.0f, 400.0f, 200.0f, 400.0f, 800.0f, 1, 0x1000, 10);
    setTarget(2, 0.0f, 0.0f, 0.0f);
    YarareInit(this, 0.0f, -30.0f, 0.0f, 200.0f, 100.0f, 2, 1);
    YarareAdd(this, &field_0x660, 0.0f, 0.0f, 0.0f, 210.0f, 130.0f, 3, 1);
    YarareAdd(this, &field_0x6a0, 0.0f, 0.0f, 0.0f, 120.0f, 80.0f, 5, 1);
    YarareAdd(this, &field_0x6e0, -20.0f, -300.0f, 0.0f, 170.0f, 300.0f, 19, 1);
    YarareAdd(this, &field_0x720, 20.0f, -300.0f, 0.0f, 170.0f, 300.0f, 23, 1);
    field_0x314 = (s32)pl00_mirror;
    field_0x622 = 0;
    field_0x188 = 1.0f;
    field_0x520 = 0;
    Pl_func_tbl[0] = moveNormal;
    call_time = 0;
    field_0x8e8 = NULL;
    field_0x628 = 0;
    field_0x642 = 0;
    Flg_on(&field_0x524, 20);
    field_0x8ec = NULL;
    field_0x8e0 = 0;
    partsWorldCalc();
    initCloth();
    if (pG->field_0x7eea == 0) {
        body->makeSpaeData();
    }
    motion.field_0xe4 = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
}

/* Puts him where he starts in this room. */
void cPlayer::startUp()
{
    be_flag |= 0x200000;
    ang.y = pG->start_ang;
    setPos(pG->start_pos);
    matUpdate();
    field_0x620 = 0;
    field_0x621 = 0;
    setRno(0, 0, 0, 1);
    move();
    motionMove();
    motionMove();
    SatMgr.check(this, field_0x8e0);
    matUpdate();
    field_0x650 = pos;
    field_0x980 = pos;
}

void cPlayer::move()
{
    int moved;
    float water;

    STA_OFF((STATUS_FLAG)0x3D);
    STA_OFF((STATUS_FLAG)0x08);
    STA_OFF((STATUS_FLAG)0x21);
    STA_OFF((STATUS_FLAG)0x28);
    STA_OFF((STATUS_FLAG)0x29);
    STA_OFF((STATUS_FLAG)0x2A);
    STA_OFF((STATUS_FLAG)0x2C);
    STA_OFF((STATUS_FLAG)0x30);
    STA_OFF((STATUS_FLAG)0x32);
    STA_OFF((STATUS_FLAG)0x41);
    STA_OFF((STATUS_FLAG)0x47);
    STA_OFF((STATUS_FLAG)0x2D);
    STA_OFF((STATUS_FLAG)0x52);
    clearStatus(EM_STATUS_3);
    Flg_off(&field_0x524, 24);
    Flg_off(&field_0x524, 23);
    STA_OFF((STATUS_FLAG)0x40);
    if (pG->room_no == 0x100) {
        dontFireCheck();
    }
    if (field_0x958->field_0x34) {
        field_0x958->field_0x34->field_0x430 = NULL;
    }
    field_0x974->adjust();
    dmg_info.move();
    keyConfig();
    dmgCheck();
    if (body->face) {
        ShapeMove(body->face);
    }
    if ((int)pos.x != (int)old_pos.x || (int)pos.y != (int)old_pos.y || (int)pos.z != (int)old_pos.z) {
        moved = 1;
    } else {
        moved = 1;
        if (r_no[0] == 0 && r_no[1] == 0 && r_no[2] == 1 && !STA_CK((STATUS_FLAG)0x1A)) {
            moved = 0;
        }
    }
    switch (pG->field_0x7eea) {
    case 0:
    case 2:
    case 4:
        if (pG->field_0x7eea != 2 || SYS_CK((SYSTEM_FLAG)19)) {
            if (!(Key.on & 0x10)) {
                Flg_off(&field_0x524, 19);
            }
            if (Key.trg & 0x800) {
                if (Flg_ck(&field_0x524, 19)) {
                    Flg_off(&field_0x524, 19);
                } else {
                    Flg_on(&field_0x524, 19);
                }
            }
        }
        break;
    }
    moveBinocular();
    subCharLiveCheck();
    Pl_func_tbl[r_no[0]](this);
    if (r_no[0] == 0 && r_no[1] == 6 && r_no[2] == 0) {
        parts->ang.y *= 0.5f;
    }
    ang.y = LIMIT_ANGLE(ang.y);
    field_0x520 &= 0xFFFF;
    shadowCtrl();
    field_0x974->move();
    neck->move();
    body->waistSet(waist->field_0x04);
    if (!(PlGetStatus() & 0x20000)) {
        body->move();
    }
    moveMatCalcBefore();
    partsWorldCalc();
    partsFixAdjust();
    PartsWorldPosCalc(this);
    {
        Vec old = pos;

        EmAtCheck(this);
        SatMgr.check(this, field_0x8e0);
        if ((int)old.x != (int)pos.x || (int)old.y != (int)pos.y || (int)old.z != (int)pos.z) {
            moved = 1;
        }
    }
    atari_info.move();
    PartsWorldPosCalc(this);
    field_0x958->move();
    moveCloth();
    seqSeCtrl();
    updateOldPos();
    visibleCtrl();
    if (moved) {
        CamCtrl.qfps.setPlayerLocation(field_0x10, field_0x150);
    }
    if (GetWaterHeight(pos, &water) && water > pos.y) {
        PlWaterProc(this);
    }
    be_flag &= ~0x20000000;
}

static void moveNormal(cPlayer* pl)
{
    if (pl->field_0x644 == 0) {
        pl->field_0x646 = 0;
    }
    pl->field_0x644 = 0;
    Pl_func_move_tbl[pl->r_no[1]](pl);
}

static void moveStand(cPlayer* pl)
{
    u8 hokan;
    u16 frame;

    switch (pl->r_no[2]) {
    case 0:
        if (pl->r_no[3] & 1) {
            hokan = pl->field_0x621;
            frame = pl->field_0x620;
        } else {
            hokan = 8;
            frame = 0;
        }
        pl->motionSet(pl->field_0x528[0], pl->field_0x528[1], pl->field_0x528[95], pl->field_0x528[96], hokan, frame, 4);
        if (dmMotCk()) {
            pl->neck->init(pl->field_0x528[63], pl->field_0x528[64], 0);
        } else {
            pl->neck->init(PlData(64), PlData(65), 0);
        }
        pl->adaDressMotReset();
        pl->r_no[2] = 1;
    case 1:
        pl->motionMove();
        break;
    case 2:
        if (pl->motionMove()) {
            pl->r_no[2] = 0;
        }
        break;
    }
    if (pl->actionSelect()) {
        return;
    }
    if ((Key.on & 1) && (Key.on & 0x40) && !joyKamae()) {
        pl->setRno(0, 3, 0, 0);
    } else {
        pl->checkCtrl();
    }
}

static void moveWalk(cPlayer* pl)
{
    if (pl->r_no[2] == 0) {
        u32 frame;
        u32 hokan;

        if (pl->r_no[3] & 4) {
            frame = (u32)((float)(*(u16*)(dmMotCk() ? pl->field_0x528[6] : PlData(56)) & 0x3FFF) * pl->field_0x620 / 256.0f);
            hokan = pl->field_0x621;
        } else {
            frame = 0;
            hokan = 8;
        }
        pl->motionSet(pl->field_0x528[2], pl->field_0x528[3], pl->field_0x528[97], pl->field_0x528[98], hokan, frame, 0);
        if (dmMotCk()) {
            pl->neck->init(pl->field_0x528[57], pl->field_0x528[58], frame);
        } else {
            pl->neck->init(PlData(66), PlData(67), frame);
        }
        pl->adaDressMotReset();
        pl->r_no[2] = 1;
    }
    pl->motionMove();
    if (pl->actionSelect()) {
        return;
    }
    if ((Key.on & 0x40) && !joyKamae()) {
        pl->setRno(0, 3, 2, 4);
        pl->field_0x620 = MotionFrame255(&pl->motion);
        pl->field_0x621 = 5;
        return;
    }
    if (!(Key.on & 1)) {
        pl->setRno(0, 0, 0, 0);
        return;
    }
    if (Key.on & 4) {
        pl->ang.y -= cPlayer::SPEED_WALK_TURN;
    }
    if (Key.on & 8) {
        pl->ang.y += cPlayer::SPEED_WALK_TURN;
    }
    pl->ang.y = LIMIT_ANGLE(pl->ang.y);
    pl->checkCtrl();
}

static void moveBack(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pl->motionSet(pl->field_0x528[8], pl->field_0x528[9], pl->field_0x528[99], pl->field_0x528[100], 8, 0, 0);
        pl->neck->field_0x14 = 0;
        pl->adaDressMotReset();
        pl->r_no[2] = 1;
    case 1:
        break;
    }
    pl->motionMove();
    if (pl->actionSelect()) {
        return;
    }
    if (!(Key.on & 2)) {
        pl->setRno(0, 0, 0, 0);
        return;
    }
    if (Key.on & 4) {
        pl->ang.y -= cPlayer::SPEED_WALK_TURN;
    }
    if (Key.on & 8) {
        pl->ang.y += cPlayer::SPEED_WALK_TURN;
    }
    pl->ang.y = LIMIT_ANGLE(pl->ang.y);
    pl->checkCtrl();
}

static void moveRun(cPlayer* pl)
{
    static float turn = 1.1f;
    static s8 breath;
    u32 frame;
    u32 hokan;

    switch (pl->r_no[2]) {
    case 1:
        if (pl->motionMove()) {
            pl->r_no[2] = 2;
        }
        break;
    case 0:
    case 2:
        if (pl->r_no[3] & 4) {
            frame = (u32)((float)(*(u16*)(dmMotCk() ? pl->field_0x528[6] : PlData(56)) & 0x3FFF) * pl->field_0x620 / 256.0f);
            hokan = pl->field_0x621;
        } else if (pl->r_no[3] & 2) {
            frame = pl->field_0x620;
            hokan = pl->field_0x621;
        } else {
            frame = 0;
            hokan = 8;
        }
        pl->motionSet(pl->field_0x528[6], pl->field_0x528[7], pl->field_0x528[101], pl->field_0x528[102], hokan, frame, 0);
        if (dmMotCk()) {
            pl->neck->init(pl->field_0x528[65], pl->field_0x528[66], frame);
        } else {
            pl->neck->init(PlData(68), PlData(69), frame);
        }
        pl->waist->field_0x04 = 0.0f;
        pl->field_0x4d0 = 0;
        breath = 0;
        pl->adaDressMotReset();
        pl->r_no[2] = 3;
    default:
        pl->motionMove();
        if (pG->pl_life > pG->pl_life_max * 2 / 3) {
            if (pl->field_0x4d0 < 150) {
                pl->field_0x4d0++;
            } else if (FRAME(pl, 5.0f)) {
                switch (breath) {
                case 0:
                    SndCall(1, 0x25, &pl->getPartsPtr(3)->world, 0, 0, NULL);
                    break;
                case 1:
                    breath = -1;
                    break;
                }
                breath++;
            }
        }
        break;
    }
    if (pl->actionSelect()) {
        return;
    }
    if ((Key.on & 1) && !(Key.on & 0x40)) {
        pl->setRno(0, 1, 0, 4);
        pl->field_0x620 = MotionFrame255(&pl->motion);
        pl->field_0x621 = 5;
        return;
    }
    if (Key.on & 4) {
        pl->ang.y -= cPlayer::SPEED_RUN_TURN * turn;
    } else if (Key.on & 8) {
        pl->ang.y += cPlayer::SPEED_RUN_TURN * turn;
    }
    pl->ang.y = LIMIT_ANGLE(pl->ang.y);
    if (joyKamae()) {
        pl->setRno(0, 0, 0, 0);
    } else if (!(Key.on & 0x40) || !(Key.on & 1)) {
        if (Key.on & 1) {
            pl->field_0x620 = MotionFrame255(&pl->motion);
            pl->field_0x621 = 5;
            pl->setRno(0, 1, 0, 4);
        } else {
            pl->setRno(0, 0, 0, 0);
        }
        return;
    }
    pl->checkCtrl();
}

/* Turns on the spot. */
static void moveTurn(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pl->motionSet(pl->field_0x528[13], pl->field_0x528[14], pl->field_0x528[103], pl->field_0x528[106], 7, 0, 0);
        pl->neck->field_0x14 = 0;
        pl->r_no[2] = 1;
    case 1:
        if (!(Key.on & 4)) {
            pl->setRno(0, 0, 0, 0);
        }
        break;
    case 2:
        pl->motionSet(pl->field_0x528[15], pl->field_0x528[16], pl->field_0x528[105], pl->field_0x528[106], 7, 0, 0);
        pl->neck->field_0x14 = 0;
        pl->r_no[2] = 3;
    case 3:
        if (!(Key.on & 8)) {
            pl->setRno(0, 0, 0, 0);
        }
        break;
    }
    pl->motionMove();
    if (!pl->actionSelect()) {
        pl->checkCtrl();
    }
}

/* Turns round in one go. */
static void moveQuickTurn(cPlayer* pl)
{
    static Vec aim;
    Vec front;
    int end;
    u32 frame;

    switch (pl->r_no[2]) {
    case 0:
        pl->motionSet(pl->field_0x528[11], pl->field_0x528[12], pl->field_0x528[107], pl->field_0x528[108], 5, 0, 0);
        front.x = 0.0f;
        front.y = 0.0f;
        front.z = 1000.0f;
        PSMTXMultVec(pl->field_0x10, &front, &aim);
        CamCtrlShoulderSetSearchFrame(30);
        pl->neck->field_0x14 = 0;
        pl->r_no[2] = 1;
    case 1:
        if (pl->motion.field_0xd4 <= 5.0f) {
            CamCtrlShoulderSetAim(aim);
        } else if (FRAME(pl, 6.0f)) {
            CamCtrlShoulderSetSearchFrame(0);
        }
        end = pl->motionMove();
        switch (pG->field_0x7eea) {
        case 0:
        case 3:
        case 5:
        default:
            frame = dmMotCk() ? 16 : 19;
            break;
        case 1:
            frame = dmMotCk() ? 21 : 23;
            break;
        case 2:
            frame = dmMotCk() ? 14 : 17;
            break;
        case 4:
            frame = dmMotCk() ? 14 : 19;
            break;
        }
        if (pl->motion.field_0xd4 >= frame && ((Key.on & 0x10F) || joyKamae())) {
            end |= 1;
        }
        if (end) {
            pl->field_0x622 = 0;
            pl->setRno(0, 0, 0, 0);
            CamCtrlShoulderSetSearchFrame(0);
            return;
        }
        break;
    }
    pl->checkXbutton();
}

static void moveWeapon(cPlayer* pl)
{
    if (pG->field_0x7eea == 1) {
        pl->setRno(0, 0, 0, 0);
    } else {
        WeaponMoveFunc(pl);
        pl->checkXbutton();
    }
}

static void moveBoat(cPlayer* pl)
{
    BoatMoveFunc(pl);
}

/* The sound of Ashley's armor. */
static void armorSe(cPlayer* pl)
{
    if (pl && pG->field_0x7eed == 2) {
        if (pG->field_0x7eea == 1) {
            SndCall(1, 0x53, &pl->pos, 0, 0, NULL);
        }
    }
}

/* A step on the ladder. */
#define LADDER_SE(pl, n, bank, no) \
    if (FRAME(pl, n)) { \
        SndCall(bank, no, &(pl)->pos, 0, 0, NULL); \
        SndCall(1, 0x2A, &(pl)->pos, 0, 0, NULL); \
        armorSe(pl); \
    }

static void moveLadder(cPlayer* pl)
{
    STA_ON((STATUS_FLAG)0x2D);
    switch (pl->r_no[2]) {
    case 0:
        pl->field_0x4f0 = pl->pos.y;
        pl->cModel::motionSet(PlData(39), 5, 0, 1, 0);
        pl->neck->field_0x14 = 0;
        Flg_off(&pl->field_0x524, 20);
        pl->r_no[2] = 1;
    case 1:
        LADDER_SE(pl, 12.0f, 6, 0x61);
        if (pl->motionMove()) {
            pl->field_0x4f0 += 500.0f;
            if (pl->field_0x4d0) {
                pl->cModel::motionSet(PlData(40), 3, 0, 5, 0);
                pl->r_no[2] = 2;
            } else {
                pl->cModel::motionSet(PlData(41), 5, 0, 1, 0);
                pl->r_no[2] = 3;
            }
        }
        break;
    case 2:
        LADDER_SE(pl, 1.0f, 6, 0x60);
        LADDER_SE(pl, 13.0f, 6, 0x61);
        if (pl->motionMove()) {
            pl->field_0x4f0 += 1000.0f;
            if (--pl->field_0x4d0 == 0) {
                pl->cModel::motionSet(PlData(41), 5, 0, 1, 0);
                pl->field_0x15c_b[0] = 0xFF;
                pl->r_no[2] = 3;
            }
        }
        break;
    case 3:
        LADDER_SE(pl, 1.0f, 6, 0x60);
        LADDER_SE(pl, 14.0f, 6, 0x61);
        LADDER_SE(pl, 24.0f, 6, 0x60);
        LADDER_SE(pl, 34.0f, 5, 3);
        LADDER_SE(pl, 39.0f, 5, 2);
        if (pl->motionMove()) {
            pl->field_0x4f0 += 1500.0f;
            pl->dmg_info.clear();
            pl->atari_info.on();
            Flg_on(&pl->field_0x524, 20);
            pl->setRno(0, 0, 0, 0);
        }
        break;
    case 10:
        pl->field_0x4f0 = pl->pos.y;
        pl->cModel::motionSet(PlData(42), 5, 0, 1, 0);
        pl->neck->field_0x14 = 0;
        Flg_off(&pl->field_0x524, 20);
        pl->r_no[2] = 11;
    case 11:
        LADDER_SE(pl, 8.0f, 6, 0x60);
        LADDER_SE(pl, 26.0f, 6, 0x61);
        LADDER_SE(pl, 35.0f, 6, 0x60);
        if (pl->motionMove()) {
            pl->field_0x4f0 -= 1500.0f;
            if (pl->field_0x4d0) {
                pl->cModel::motionSet(PlData(43), 3, 0, 5, 0);
                pl->r_no[2] = 12;
            } else {
                pl->motionMove();
                pl->r_no[2] = 13;
            }
        }
        break;
    case 12:
        LADDER_SE(pl, 1.0f, 6, 0x60);
        LADDER_SE(pl, 13.0f, 6, 0x61);
        if (pl->motionMove()) {
            pl->field_0x4f0 -= 1000.0f;
            if (--pl->field_0x4d0 == 0) {
                pl->cModel::motionSet(PlData(44), 5, 0, 1, 0);
                pl->motionMove();
                pl->r_no[2] = 13;
            }
        }
        break;
    case 13:
        LADDER_SE(pl, 4.0f, 5, 2);
        LADDER_SE(pl, 10.0f, 5, 3);
        LADDER_SE(pl, 23.0f, 5, 2);
        if (pl->motionMove()) {
            pl->field_0x4f0 -= 500.0f;
            pl->dmg_info.clear();
            pl->atari_info.on();
            pl->setRno(0, 0, 0, 0);
        }
        break;
    }
}

static void moveSquat(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pl->endCamera();
        CamCtrl.resetCameraAngle();
        pl->cModel::motionSet(PlData(90), 3, 0, 0, 0);
        pl->neck->field_0x14 = 0;
        Flg_on(&pl->field_0x524, 25);
        pl->field_0x4f0 = pl->ang.y;
        pl->r_no[2] = 1;
    case 1:
        if (pl->motionMove()) {
            pl->cModel::motionSet(PlData(91), 3, 0, 5, 0);
            pl->motionMove();
            pl->r_no[2] = 10;
        }
        break;
    case 10:
        if (Key.on & 4) {
            pl->ang.y -= cPlayer::SPEED_WALK_TURN;
            pl->parts->ang.y += cPlayer::SPEED_WALK_TURN;
        }
        if (Key.on & 8) {
            pl->ang.y += cPlayer::SPEED_WALK_TURN;
            pl->parts->ang.y -= cPlayer::SPEED_WALK_TURN;
        }
        if (pl->parts->ang.y > PI / 3.0f) {
            pl->cModel::motionSet(PlData(104), 3, 0, 1, 0);
            pl->r_no[2] = 11;
        }
        if (pl->parts->ang.y < -PI / 3.0f) {
            pl->cModel::motionSet(PlData(105), 3, 0, 1, 0);
            pl->r_no[2] = 12;
        }
        pl->motionMove();
        break;
    case 11:
    case 12: {
        Vec speed;
        Vec ang;

        if (Key.on & 4) {
            pl->ang.y -= cPlayer::SPEED_WALK_TURN;
            pl->parts->ang.y += cPlayer::SPEED_WALK_TURN;
        }
        if (Key.on & 8) {
            pl->ang.y += cPlayer::SPEED_WALK_TURN;
            pl->parts->ang.y -= cPlayer::SPEED_WALK_TURN;
        }
        MotionGetSpeed(pl, &pl->motion, 0, &speed, &ang);
        pl->parts->ang.y += ang.y;
        if (pl->motionMove()) {
            pl->cModel::motionSet(PlData(91), 3, 0, 5, 0);
            pl->motionMove();
            pl->r_no[2] = 10;
        }
        break;
    }
    case 20:
        pl->motionMove();
        pl->parts->ang.y *= 0.5f;
        if (MotionCheckCrossFrame(&pl->motion, 8.0f)) {
            pl->parts->ang.y = 0.0f;
            pl->setRno(0, 0, 2, 0);
        }
        break;
    }
    if (pl->r_no[2] >= 10 && pl->r_no[2] < 20) {
        if (Key.trg & 0x40400) {
            pl->cModel::motionSet(PlData(92), 5, 0, 1, 0);
            pl->motionMove();
            Flg_off(&pl->field_0x524, 25);
            pl->r_no[2] = 20;
        }
        if (joyKamae()) {
            Flg_off(&pl->field_0x524, 19);
            pl->setRno(0, 6, 0, 0);
        }
    }
}

static void moveJump(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)PlData(94), (void*)PlData(96), 3, 0x201, 0);
        pl->neck->field_0x14 = 0;
        pl->atari_info.off();
        pl->field_0x15c_b[0] = 0xFF;
        Flg_off(&pl->field_0x524, 20);
        pl->field_0x4d0 = 0;
        pl->r_no[2] = 1;
    case 1:
        pl->motionMove();
        Flg_on(&pl->field_0x524, 23);
        pl->field_0x4d0++;
        if (pl->field_0x4d0 >= 5 && pl->field_0x4d0 < 15) {
            pl->pos.y += pl->field_0x920 * 0.1f;
        }
        if (pl->motion.field_0xd4 >= 7.0f && landCheck(pl)) {
            MotionSetCore(pl, &pl->motion, (void*)PlData(95), (void*)PlData(97), 3, 0x201, 0);
            pl->motionMove();
            pl->dmg_info.clear();
            pl->atari_info.on();
            Flg_on(&pl->field_0x524, 20);
            Flg_on(&pl->field_0x524, 24);
            pl->r_no[2] = 2;
        }
        break;
    case 2:
        pl->motionMove();
        if (pl->motion.field_0xd4 >= 20.0f) {
            pl->setRno(0, 0, 2, 0);
        }
        break;
    }
}

/* Makes a noise that the enemies hear. */
static void moveCall(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pl->cModel::motionSet(PlData(124), 7, 0, 1, 0);
        pl->neck->field_0x14 = 0;
        pl->r_no[2] = 1;
    case 1:
        if (MotionCheckCrossFrame(&pl->motion, 20.0f)) {
            SndCall(1, 0xE, &pl->parts->world, 0, 0, NULL);
            STA_ON((STATUS_FLAG)0x08);
        }
        if (pl->motionMove()) {
            pl->setRno(0, 0, 0, 0);
        }
        break;
    }
}

/* What only one of the players can do: he sets it himself. */
static void moveSpecial(cPlayer* pl)
{
    ((void (*)(cPlayer*))pl->field_0x8e4)(pl);
}

static void moveStepUp(cPlayer* pl)
{
    Vec pos;
    Vec ang;
    u32 mot;
    u32 seq;

    pl->dmg_info.set(0, 10);
    switch (pl->r_no[2]) {
    case 0:
        Flg_off(&pl->field_0x524, 20);
        pl->atari_info.off();
        if (pl->field_0x4d0 == 1) {
            mot = pl->field_0x52c[0];
            seq = pl->field_0x52c[1];
        } else {
            mot = pl->field_0x52c[8];
            seq = pl->field_0x52c[9];
        }
        MotionSetCore(pl, &pl->motion, (void*)mot, (void*)seq, 6, 5, 0);
        pl->neck->field_0x14 = 0;
        PSVECScale(&pl->field_0x940, &pos, 400.0f);
        PSVECAdd(&pos, &pl->field_0x930, &pos);
        pos.y = pl->pos.y;
        ang.x = 0.0f;
        ang.y = pl->field_0x4f0;
        ang.z = 0.0f;
        pl->field_0x974->set(pl, pos, ang, 10);
        pl->r_no[2] = 1;
    case 1:
        if (pl->motionMove()) {
            Flg_off(&pl->field_0x524, 20);
            pl->setRno(0, 0, 0, 0);
            pl->atari_info.on();
        }
        break;
    }
}

static void moveStepDown(cPlayer* pl)
{
    Vec pos;
    Vec ang;

    pl->dmg_info.set(0, 10);
    switch (pl->r_no[2]) {
    case 0:
        Flg_off(&pl->field_0x524, 20);
        pl->atari_info.off();
        MotionSetCore(pl, &pl->motion, (void*)pl->field_0x52c[10], (void*)pl->field_0x52c[11], 6, 5, 0);
        pl->neck->field_0x14 = 0;
        PSVECScale(&pl->field_0x940, &pos, 400.0f);
        PSVECAdd(&pos, &pl->field_0x930, &pos);
        pos.y = pl->pos.y;
        ang.x = 0.0f;
        ang.y = pl->field_0x4f0;
        ang.z = 0.0f;
        pl->field_0x974->set(pl, pos, ang, 10);
        pl->r_no[2] = 1;
    case 1:
        if (pl->motionMove()) {
            if (pl->field_0x4d0 == 1) {
                pl->pos.y -= 1000.0f;
            }
            Flg_on(&pl->field_0x524, 20);
            pl->setRno(0, 0, 0, 0);
            pl->atari_info.on();
        }
        break;
    }
}

static void movePush(cPlayer* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        CamCtrl.startPushObject();
        MotionSetCore(pl, &pl->motion, (void*)PlData(32), NULL, 6, 5, 0);
        pl->neck->field_0x14 = 0;
        Flg_on(&pl->field_0x524, 28);
        pl->field_0x4d0 = 0;
        pl->r_no[2] = 1;
    case 1:
        if (pl->motionMove()) {
            pl->r_no[2] = 20;
        }
        if ((Key.on & 0x400) && !pl->push->isTargetDead() && pl->push->plAdjust()) {
            break;
        }
        pl->r_no[2] = 50;
        break;
    case 20:
        pl->push->pushTargetInit(0);
        pl->atari_info.offOba();
        MotionSetCore(pl, &pl->motion, (void*)PlData(33), NULL, 0, 5, 0);
        SndCall(6, 0x55, &pl->getPartsPtr(0)->world, 0, 0, NULL);
        pl->field_0x4d0 = 0;
        pl->r_no[2] = 21;
    case 21:
        if (!(Key.on & 0x400) || pl->push->isTargetDead()) {
            pl->push->stopTarget();
            pl->atari_info.onOba();
            pl->r_no[2] = 40;
        }
        if (pl->motionMove()) {
            SndCall(6, 0x55, &pl->getPartsPtr(0)->world, 0, 0, NULL);
        }
        pl->push->plAdjust();
        if (pl->push->pushTarget()) {
            MotionSetCore(pl, &pl->motion, (void*)PlData(49), NULL, 3, 5, 0);
            pl->atari_info.onOba();
            pl->r_no[2] = 22;
        }
        break;
    case 22:
        pl->motionMove();
        if (!(Key.on & 0x400) || pl->push->isTargetDead()) {
            pl->r_no[2] = 40;
        }
        break;
    case 40:
        CamCtrl.endPushObject();
        Flg_off(&pl->field_0x524, 28);
        MotionSetCore(pl, &pl->motion, (void*)PlData(34), NULL, 5, 5, 0);
        pl->setRno(0, 0, 2, 0);
        break;
    case 50:
        CamCtrl.endPushObject();
        Flg_off(&pl->field_0x524, 28);
        MotionSetCore(pl, &pl->motion, (void*)pl->field_0x528[0], NULL, 15, 5, 0);
        pl->setRno(0, 0, 2, 0);
        break;
    }
}

/* Over a fence or through a window. */
static void moveFance(cPlayer* pl)
{
    Vec pos;
    Vec ang;
    int end;

    switch (pl->r_no[2]) {
    case 0:
        pl->atari_info.offSca();
        pl->atari_info.setPriority(cAtariInfo::PRIORITY_2);
        if (pG->field_0x7eea == 1 || pG->field_0x7eea == 2 || pG->field_0x7eea == 4) {
            MotionSetCore(pl, &pl->motion, (void*)PlData(83), (void*)PlData(84), 3, 5, 0);
        } else if (pl->r_no[3] & 4) {
            MotionSetCore(pl, &pl->motion, (void*)PlData(85), (void*)PlData(86), 3, 5, 0);
        } else if ((pl->r_no[3] & 2) || fanceSpaceCheck(pl)) {
            MotionSetCore(pl, &pl->motion, (void*)PlData(83), (void*)PlData(84), 3, 5, 0);
        } else {
            MotionSetCore(pl, &pl->motion, (void*)PlData(85), (void*)PlData(86), 3, 5, 0);
        }
        pl->neck->field_0x14 = 0;
        if (PlFanceFlag & 1) {
            pos.x = PlFancePos.x;
            pos.y = pl->pos.y;
            pos.z = PlFancePos.z;
        } else {
            PSVECScale(&pl->field_0x940, &pos, 400.0f);
            PSVECAdd(&pos, &pl->field_0x930, &pos);
            pos.y = pl->pos.y;
            pos.y += fanceHeight(pl);
        }
        ang.x = 0.0f;
        ang.y = pl->field_0x4f0;
        ang.z = 0.0f;
        pl->field_0x974->set(pl, pos, ang, 10);
        PlFanceFlag = 0;
        pl->r_no[2] = 1;
    case 1:
        if (!(pl->r_no[3] & 1) && pl->motion.field_0xd4 <= 24.0f) {
            fanceAdjust(pl);
        }
        break;
    }
    end = pl->motionMove();
    if (Key.on & 0x10F) {
        switch (pG->field_0x7eea) {
        case 0:
        default:
            if (pl->motion.field_0xd4 >= 30.0f) {
                end |= 1;
            }
            break;
        case 1:
            if (pl->motion.field_0xd4 >= 60.0f) {
                end |= 1;
            }
            break;
        case 2:
            if (pl->motion.field_0xd4 >= 60.0f) {
                end |= 1;
            }
            break;
        }
    }
    if (FRAME(pl, 28.0f)) {
        SndCall(5, 0xE, &pl->pos, 0, 0, NULL);
    }
    if (FRAME(pl, 30.0f)) {
        SndCall(5, 0xD, &pl->pos, 0, 0, NULL);
    }
    if (end) {
        pl->atari_info.setPriority(cAtariInfo::PRIORITY_0);
        pl->atari_info.onSca();
        pl->setRno(0, 0, 0, 0);
    }
    pl->dmg_info.set(0, 2);
}

/* Is there room on his left side, behind the fence? */
static int fanceSpaceCheck(cPlayer* pl)
{
    Vec rot;
    Vec from;
    Vec to;

    rot.x = rot.z = 0.0f;
    rot.y = Vu0Atan2f(-pl->field_0x940.x, -pl->field_0x940.z);
    from.x = -1200.0f;
    from.y = 500.0f;
    from.z = -500.0f;
    RotVector(&from, &rot, &from);
    PSVECAdd(&from, &pl->pos, &from);
    to.x = -1200.0f;
    to.y = 500.0f;
    to.z = 500.0f;
    RotVector(&to, &rot, &to);
    PSVECAdd(&to, &pl->pos, &to);
    if (SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0xFFFFFFDF) {
        return 0;
    }
    return !SatMgr.hitCheck(pl->parts->world, from, NULL, NULL, 0, 0);
}

/* Moves him to the side when a wall is in the way. */
static void fanceAdjust(cPlayer* pl)
{
    Vec from;
    Vec to;
    u32 attr;

    from.x = 300.0f;
    from.y = 400.0f;
    from.z = 0.0f;
    RotVector(&from, &pl->ang, &from);
    PSVECAdd(&from, &pl->pos, &from);
    to.x = 300.0f;
    to.y = 400.0f;
    to.z = 1000.0f;
    RotVector(&to, &pl->ang, &to);
    PSVECAdd(&to, &pl->pos, &to);
    attr = SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0);
    if (attr && !(attr & 0x20)) {
        from.x = -50.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        RotVector(&from, &pl->ang, &from);
        PSVECAdd(&pl->pos, &from, &pl->pos);
        return;
    }
    from.x = -700.0f;
    from.y = 400.0f;
    from.z = 0.0f;
    RotVector(&from, &pl->ang, &from);
    PSVECAdd(&from, &pl->pos, &from);
    to.x = -700.0f;
    to.y = 400.0f;
    to.z = 1000.0f;
    RotVector(&to, &pl->ang, &to);
    PSVECAdd(&to, &pl->pos, &to);
    attr = SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0);
    if (attr && !(attr & 0x20)) {
        from.x = 50.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        RotVector(&from, &pl->ang, &from);
        PSVECAdd(&pl->pos, &from, &pl->pos);
    }
}

/* Jumps down. */
static void moveFall(cPlayer* pl)
{
    Vec pos;
    Vec ang;
    Vec from;
    Vec to;
    Vec side;
    Vec rot;
    float water;
    int frame;

    switch (pG->field_0x7eea) {
    default:
        frame = 30;
        break;
    case 0:
    case 3:
    case 4:
    case 5:
        frame = 20;
        break;
    }
    switch (pl->r_no[2]) {
    case 0:
        MotionSetCore(pl, &pl->motion, (void*)PlData(45), (void*)PlData(46), 3, 5, 0);
        pl->atari_info.off();
        pl->neck->field_0x14 = 0;
        pl->atari_info.setPriority(cAtariInfo::PRIORITY_2);
        if (pSUB && pSUB->id != 2) {
            ((cSubChar*)pSUB)->registPlAction(pl->pos, pl->ang.y, 0);
        }
        Flg_off(&pl->field_0x524, 20);
        pl->field_0x4d0 = 0;
        PSVECScale(&pl->field_0x940, &pos, 400.0f);
        PSVECAdd(&pos, &pl->field_0x930, &pos);
        pos.y = pl->pos.y;
        ang.x = 0.0f;
        ang.y = pl->field_0x4f0;
        ang.z = 0.0f;
        pl->field_0x974->set(pl, pos, ang, 10);
        pl->r_no[2] = 3;
    case 3:
        if (pl->motion.field_0xd4 <= 10.0f) {
            rot.x = 0.0f;
            rot.y = PI / 2.0f;
            rot.z = 0.0f;
            RotVector(&pl->field_0x900, &rot, &side);
            PSVECScale(&side, &from, 400.0f);
            PSVECAdd(&from, &pl->parts->world, &from);
            PSVECScale(&pl->field_0x900, &to, 1000.0f);
            PSVECAdd(&to, &from, &to);
            if (!(SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x100000)) {
                PSVECScale(&side, &from, 40.0f);
                PSVECSubtract(&pl->pos, &from, &pl->pos);
            }
            rot.x = 0.0f;
            rot.y = -PI / 2.0f;
            rot.z = 0.0f;
            RotVector(&pl->field_0x900, &rot, &side);
            PSVECScale(&side, &from, 400.0f);
            PSVECAdd(&from, &pl->parts->world, &from);
            PSVECScale(&pl->field_0x900, &to, 1000.0f);
            PSVECAdd(&to, &from, &to);
            if (!(SatMgr.hitCheck2(from, to, NULL, NULL, 0, 0) & 0x100000)) {
                PSVECScale(&side, &from, 40.0f);
                PSVECSubtract(&pl->pos, &from, &pl->pos);
            }
        }
        if (pl->field_0x4d0 == 0 && GetWaterHeight(pl->pos, &water) && water > pl->pos.y) {
            EstSet(pl, 0xFFFFFFFF, NULL, NULL, 1, 0x24, 0, 0, pl, NULL);
            pl->field_0x4d0 = 1;
        }
        pl->motionMove();
        if (pl->motion.field_0xd4 <= frame) {
            pl->ang.y += Muku3(pl->ang.y, &pl->field_0x900, PI / 10.0f);
        } else if (landCheck(pl)) {
            if (pl->field_0x4d0 == 0) {
                EstSet(pl, 0xFFFFFFFF, NULL, NULL, 3, ChkWaterEffectEnable(pl->pos) ? 0x12 : 0x11, 0, 0, pl, NULL);
            }
            pl->pos.y = SatMgr.getFloor(&pl->pos, NULL, 600.0f, 100000.0f, 0);
            MotionSetCore(pl, &pl->motion, (void*)PlData(47), (void*)PlData(48), 0, 5, 0);
            pl->motionMove();
            Flg_on(&pl->field_0x524, 20);
            pl->r_no[2] = 4;
        }
        break;
    case 4:
        if (pl->motionMove()) {
            pl->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            pl->atari_info.on();
            pl->dmg_info.clear();
            pl->setRno(0, 0, 0, 0);
        }
        break;
    }
}

/* The partner is dead. */
static void moveSubDie(cPlayer* pl)
{
    if (pl->r_no[1] == 0) {
        pl->endCamera();
        if (IsValidAdr(pl->body->knife)) {
            pl->body->knife->be_flag &= ~0x8;
        }
        MotionSetCore(pl, &pl->motion, (void*)PlData(87), (void*)PlData(88), 3, 1, 0);
        pl->r_no[1] = 1;
    }
    if (MotionCheckCrossFrame(&pl->motion, 60.0f)) {
        SndCall(1, 0x45, &pl->parts->world, 0, 0, NULL);
    }
    pl->motionMove();
}

/* Do his feet touch the ground? */
static int landCheck(cPlayer* pl)
{
    Vec from;
    Vec norm;

    from.x = pl->pos.x;
    from.y = pl->getPartsPtr(4)->field_0xa0.y;
    from.z = pl->pos.z;
    if (SatMgr.hitCheck(from, pl->pos, &pl->field_0x510, &norm, 0, 0x80000)) {
        pl->pos.y = pl->field_0x510.y;
        pl->field_0x500.x = norm.x;
        pl->field_0x500.y = norm.y;
        pl->field_0x500.z = norm.z;
        return 1;
    }
    return 0;
}

/* How much higher the ground is behind the fence. */
static float fanceHeight(cPlayer* pl)
{
    Vec pos;

    PSVECScale(&pl->field_0x940, &pos, -1000.0f);
    PSVECAdd(&pos, &pl->field_0x930, &pos);
    return SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0) - pl->pos.y;
}
