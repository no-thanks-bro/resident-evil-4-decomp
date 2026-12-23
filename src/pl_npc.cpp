#include "pl_npc.h"
#include "include_asm.h"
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
#include "obj13.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sce_at.h"
#include "shape.h"
#include "sub.h"
#include "vu0math.h"

/* A motion of the partner. */
#define NpcData(no) DataAdr(field_0x4d0->field_0x480, no)

struct FACE_WORK {
    float x;
    float y;
    float z;

    FACE_WORK() { x = y = z = 0.0f; }
};

static FACE_WORK face;
static Vec hide_normal;

void subFall();
void plFall(cPlayer* pl);
void subAction();
int getOverPos(cSubChar* sub, tagVec& pos, tagVec& ang);
static void moveWater(cSubChar* sub);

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
    face.x = face.y = 0.0f;
    face.z = 0.4f;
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

INCLUDE_ASM(init__8cSubChar);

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

INCLUDE_ASM(moveFootwork__8cSubChar);

INCLUDE_ASM(moveMove__8cSubChar);

int cSubChar::readyOkCheck()
{
    if (field_0x550 & 0x10) {
        if (!(GetDistance(&pPL->pos, &pos) > 550.0f * 550.0f)) {
            return SatMgr.hitCheck(pPL->parts->world, parts->world, NULL, NULL, 0, 0) == 0;
        }
    }
    return 0;
}

INCLUDE_ASM(moveBehind__8cSubChar);

INCLUDE_ASM(moveKagamu__8cSubChar);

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

INCLUDE_ASM(subFall__Fv);

INCLUDE_ASM(plFall__FP7cPlayer);

INCLUDE_ASM(moveFall__8cSubChar);

INCLUDE_ASM(moveAction__8cSubChar);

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

INCLUDE_ASM(moveHide__8cSubChar);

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

INCLUDE_ASM(moveFallWait__8cSubChar);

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

INCLUDE_ASM(getAdjustX__8cSubCharUi);

INCLUDE_ASM(moveDamage__8cSubChar);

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

INCLUDE_ASM(moveEvent__8cSubChar);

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

INCLUDE_ASM(subAction__Fv);

INCLUDE_ASM(actionCheck__8cSubChar);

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

INCLUDE_ASM(seqSeCtrl__8cSubChar);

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

INCLUDE_ASM(analyze__8cSubChar);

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

INCLUDE_ASM(getOverPos__FP8cSubCharR6tagVecT1);

INCLUDE_ASM(SubCharGetStatus__Fv);

INCLUDE_ASM(checkAnotherRoute__8cSubChar);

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

INCLUDE_ASM(damageCheck__8cSubChar);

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

INCLUDE_ASM(moveFace__8cSubChar);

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

INCLUDE_ASM(dmgCheck__8cSubChar);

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

INCLUDE_ASM(inSat__8cSubChar);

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
