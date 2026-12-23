#include "pl_subleon.h"
#include "atari.h"
#include "dmg.h"
#include "em_atck.h"
#include "est.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "motion.h"
#include "new.h"
#include "obj.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "route.h"
#include "sub.h"
#include "vu0math.h"

/* A random number from 0 to n - 1 */
#define RND_N(n) ((u8)(Rnd() % (n)))

static int AttackCheck(cEm* em, cEm* target);

static cMot3Ratio eye;

void SubLeonInit(cEm* em)
{
    cSubSubLeon* leon = new (em) cSubSubLeon;

    leon->modelSet();
    leon->init();
    leon->equipWeapon();
}

cSubSubLeon::cSubSubLeon()
{
    routine.init(this);
    action.flag.init();
    action.init(this);
    analysis.flag.init();
    analysis.init(this);
    flag.init();
    field_0x4d0 = this;
    field_0x398 = &pl_fs_tbl;
    eye.init(0.0f);
    eye.setKeep(0.4f);
    pSUB = (cPlayer*)this;
}

cSubSubLeon::~cSubSubLeon()
{
    ObjMgr.destroy(wep);
    pSUB = NULL;
}

void cSubSubLeon::init()
{
    field_0x155 = 1;
    light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x40);
    atari_info.init(0.0f, -200.0f, 0.0f, 300.0f, 200.0f, 400.0f, 900.0f, 1, 0x1000, 10);
    field_0x4d0->setTarget(4, 0.0f, 0.0f, 0.0f);
    setStatus(EM_STATUS_1);
    patience = 5;
    be_flag |= 0x2000000;
    hp = max_hp = 1200;
    pl_life_old = pG->pl_life;
    pl_hit_time = 0;
    thank_time = 0;
    count = 0;
    field_0x4bd = 0;
    YarareInit(this, 0.0f, -30.0f, 0.0f, 150.0f, 100.0f, 2, 1);
    YarareAdd(this, &parts_yarare[0], 0.0f, 0.0f, 0.0f, 170.0f, 120.0f, 3, 1);
    YarareAdd(this, &parts_yarare[1], -20.0f, -300.0f, 0.0f, 120.0f, 300.0f, 19, 1);
    YarareAdd(this, &parts_yarare[2], 20.0f, -300.0f, 0.0f, 120.0f, 300.0f, 23, 1);
    YarareAdd(this, &parts_yarare[3], 0.0f, 0.0f, 20.0f, 140.0f, 65.0f, 5, 1);
    YarareAdd(this, &parts_yarare[4], -20.0f, -400.0f, 0.0f, 150.0f, 400.0f, 20, 1);
    YarareAdd(this, &parts_yarare[5], 20.0f, -400.0f, 0.0f, 150.0f, 400.0f, 24, 1);
    YarareAdd(this, &parts_yarare[6], -350.0f, 0.0f, 0.0f, 100.0f, 350.0f, 9, 3);
    YarareAdd(this, &parts_yarare[7], 0.0f, 0.0f, 0.0f, 100.0f, 350.0f, 15, 3);
    YarareAdd(this, &parts_yarare[8], -180.0f, 0.0f, 0.0f, 120.0f, 180.0f, 8, 3);
    YarareAdd(this, &parts_yarare[9], 0.0f, 0.0f, 0.0f, 120.0f, 180.0f, 14, 3);
    MotionSetCore(field_0x4d0, &field_0x4d0->motion, EmMotion(field_0x4d0, 16), NULL, 0, 5, 0);
    motionMove();
}

void cSubSubLeon::modelSet()
{
    cModelInfo* info;

    modelInit(DataAdr(field_0x4d0->field_0x480, 4), DataAdr(field_0x4d0->field_0x480, 5));
    info = ModInfoMgr.create(DataAdr(field_0x4d0->field_0x480, 7), DataAdr(field_0x4d0->field_0x480, 6));
    if (info) {
        addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(field_0x4d0->field_0x480, 8), DataAdr(field_0x4d0->field_0x480, 10));
    if (info) {
        addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(field_0x4d0->field_0x480, 9), DataAdr(field_0x4d0->field_0x480, 10));
    if (info) {
        addModel(info);
    }
}

void cSubSubLeon::setFace(u8)
{
}

void cSubSubLeon::move()
{
    STA_OFF(STATUS_FLAG_2F);
    STA_OFF(STATUS_FLAG_42);
    damageCheck();
    analysis.move();
    think();
    action.move(analysis, routine);
    routine.move();
    moveEye();
    neckMove();
    partsWorldCalc();
    EmAtCheck(this);
    SatMgr.check(this, 0);
    atari_info.move();
    PartsWorldPosCalc(this);
    seqSeCtrl();
}

/* Decides what to do next. */
void cSubSubLeon::think()
{
    static const tagVec up_pos = { 53360.0f, 3500.0f, 10540.0f };

    count++;
    if (action.ckType(cActionLeon::TYPE_DAMAGE) || action.ckType(cActionLeon::TYPE_EVENT)) {
        return;
    }
    if (flag.check(1)) {
        if (r_no[0] == 4) {
            action.set(cActionLeon::TYPE_EVENT);
        } else {
            action.set(cActionLeon::TYPE_DAMAGE);
        }
        flag.off(1);
    } else if (count >= 600 && !flag.check(4)) {
        action.set(cActionLeon::TYPE_GO_2F);
        if (GetDistance(up_pos, pos) < 1000000.0f) {
            flag.on(4);
            action.set(cActionLeon::TYPE_ATTACK);
        }
    } else if (analysis.target) {
        action.set(cActionLeon::TYPE_ATTACK);
    }
}

void cRoutineLeon::init(cEm* p)
{
    em = (cSubSubLeon*)p;
    p->r_no[0] = p->r_no[1] = p->r_no[2] = p->r_no[3] = 0;
    r_no_old[0] = r_no_old[1] = r_no_old[2] = 0xFF;
    shot_num = 0;
    set(TYPE_STAY);
}

int cRoutineLeon::move()
{
    static void (cRoutineLeon::*move_tbl[])() = {
        &cRoutineLeon::moveFootwork, &cRoutineLeon::moveDamage, &cRoutineLeon::moveDie, &cRoutineLeon::moveEvent, NULL,
        &cRoutineLeon::moveWalk, &cRoutineLeon::moveRun, &cRoutineLeon::moveTurn180, &cRoutineLeon::moveWepReady,
        &cRoutineLeon::moveWepSet, &cRoutineLeon::moveWepFire, &cRoutineLeon::moveWepDown,
    };

    if (em->r_no[0] == 4) {
        em->field_0x6c4();
    } else if (em->r_no[0] >= 12) {
        return 0;
    } else {
        (this->*move_tbl[em->r_no[0]])();
    }
    return 1;
}

void cRoutineLeon::moveFootwork()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 16), 5, 0, 5, 0);
        em->r_no[1] = 1;
        break;
    case 1:
        break;
    }
    em->motionMove();
}

void cRoutineLeon::moveDamage()
{
    void* mot = NULL;

    switch (em->r_no[1]) {
    case 0:
        switch (kind) {
        case 0:
            mot = EmMotion(em, 33);
            em->r_no[1] = 1;
            break;
        case 1:
            mot = EmMotion(em, 34);
            em->r_no[1] = 1;
            break;
        case 2:
            mot = EmMotion(em, 35);
            em->r_no[1] = 1;
            break;
        case 3:
            mot = EmMotion(em, 36);
            em->r_no[1] = 1;
            break;
        case 4:
            mot = EmMotion(em, 37);
            em->r_no[1] = 1;
            break;
        case 5:
            mot = EmMotion(em, 38);
            em->r_no[1] = 1;
            break;
        case 6:
            mot = EmMotion(em, 39);
            em->r_no[1] = 10;
            break;
        case 7:
            mot = EmMotion(em, 41);
            em->r_no[1] = 10;
            break;
        case 8:
            mot = EmMotion(em, 43);
            em->r_no[1] = 20;
            break;
        }
        MotionSetCore(em, &em->motion, mot, NULL, 3, 1, 0);
        SndCall(8, 5, &em->parts->world, em->id, 0, NULL);
    case 1:
        if (em->motionMove()) {
            em->dmg_info.clear();
            em->r_no[1] = 50;
        }
        break;
    case 10:
        MotionMove(em, NULL);
        break;
    case 20:
        if (MotionMove(em, NULL)) {
            em->r_no[1] = 21;
        }
        break;
    case 21:
        MotionSetCore(em, &em->motion, EmMotion(em, 42), NULL, 3, 1, 0);
        em->r_no[1] = 22;
    case 22:
        if (MotionMove(em, NULL)) {
            em->dmg_info.clear();
            em->r_no[1] = 50;
        }
        break;
    case 50:
        em->r_no[1] = 51;
        break;
    case 51:
        end();
        break;
    }
}

void cRoutineLeon::moveDie()
{
    switch (em->r_no[1]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 39), EmMotion(em, 40), 5, 1, 0);
        SndCall(1, 5, &em->getPartsPtr(4)->world, em->id, 0, NULL);
        em->dmg_info.time |= 0x80;
        em->atari_info.field_0x1c = 4;
        em->r_no[1] = 1;
        break;
    case 1:
        if (em->motionMove()) {
            em->r_no[1] = 2;
        }
        break;
    case 2:
        em->motionMove();
        break;
    }
}

void cRoutineLeon::moveEvent()
{
}

void cRoutineLeon::moveWalk()
{
    Vec next;

    RouteCkToPos(em, &pos, &next, 0, NULL);
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 21), 5, 0, 5, 0);
        em->r_no[1] = 1;
        break;
    case 1:
        break;
    }
    em->ang.y += Muku(&em->pos, &next, em->ang.y, PI / 15.0f);
    em->motionMove();
    if (GetDistance(&em->pos, &pos) < range * range) {
        end();
    }
}

void cRoutineLeon::moveRun()
{
    Vec next;
    int ret = RouteCkToPos(em, &pos, &next, 0, NULL);

    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 23), 5, 0, 5, 0);
        em->r_no[1] = 1;
        break;
    case 1:
        break;
    }
    em->ang.y += Muku(&em->pos, &next, em->ang.y, PI / 15.0f);
    em->motionMove();
    if (GetDistance(&em->pos, &pos) < range * range && ret == 1) {
        end();
    }
}

void cRoutineLeon::moveWepReady()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 27), 10, 0, 1, 0);
        em->r_no[1] = 1;
    case 1:
        if (target) {
            em->ang.y += Muku(&em->pos, &target->pos, em->ang.y, PI / 7.0f);
        }
        if (em->motionMove()) {
            end();
            set(TYPE_WEP_SET);
        }
        break;
    }
}

void cRoutineLeon::moveWepSet()
{
    Vec v;

    switch (em->r_no[1]) {
    case 0:
        mot.set(em, DataAdr(em->field_0x480, 28), DataAdr(em->field_0x480, 31), DataAdr(em->field_0x480, 32), 0, 3,
                cMot3::MODE_0, 4, 0);
        if (IsValidAdr(target) && IsValidAdr(target->parts)) {
            PSVECSubtract(&target->parts->world, &em->parts->world, &v);
            elevation = VecElevation(v);
        } else {
            em->motionMove();
            em->setRno(12, 0, 0, 0);
            break;
        }
        em->r_no[1] = 1;
        end();
    case 1:
        mot.move(elevation);
        if (IsValidAdr(target)) {
            em->ang.y += Muku(&em->pos, &target->pos, em->ang.y, PI / 15.0f);
        }
        break;
    }
    em->motionMove();
}

void cRoutineLeon::moveWepFire()
{
    Vec v;
    float add;

    switch (em->r_no[1]) {
    case 0:
        if (target == NULL) {
            end();
            break;
        }
        PSVECSubtract(&target->parts->world, &em->parts->world, &v);
        elevation = VecElevation(v);
        mot.set(em, DataAdr(em->field_0x480, 28), DataAdr(em->field_0x480, 31), DataAdr(em->field_0x480, 32), 0, 3,
                cMot3::MODE_0, 4, 0);
        em->r_no[1] = 1;
    case 1:
        mot.move(elevation);
        if (target == NULL) {
            end();
            break;
        }
        add = Muku(&em->pos, &target->pos, em->ang.y, PI / 8.0f);
        em->ang.y += add;
        em->motionMove();
        if (ABSF(add) < PI / 16.0f) {
            em->r_no[1] = 2;
        }
        break;
    case 2:
        if (!AttackCheck(em, target)) {
            if (target && target->hp <= 0) {
                miss_num++;
            }
            target = NULL;
            em->motionMove();
            em->setRno(11, 0, 0, 0);
            break;
        }
        mot.set(em, DataAdr(em->field_0x480, 50), DataAdr(em->field_0x480, 51), DataAdr(em->field_0x480, 52), 0, 3,
                cMot3::MODE_0, 4, 0);
        shot();
        fire_num = Rnd() % 3 + 3;
        em->r_no[1] = 3;
    case 3:
        if (shot_num) {
            mot.move(elevation);
        }
        em->motionMove();
        if (em->motion.field_0xd4 >= 3.0f) {
            mot.set(em, DataAdr(em->field_0x480, 50), DataAdr(em->field_0x480, 51), DataAdr(em->field_0x480, 52), 0, 3,
                    cMot3::MODE_0, 4, 0);
            shot();
            fire_num--;
        }
        if (fire_num <= 0) {
            em->r_no[1] = 4;
        }
        break;
    case 4:
        if (shot_num) {
            mot.move(elevation);
        }
        if (em->motionMove()) {
            em->setRno(11, 0, 0, 0);
        }
        break;
    }
}

void cRoutineLeon::moveWepDown()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 53), 10, 0, 1, 0);
        em->r_no[1] = 1;
    case 1:
        if (em->motionMove()) {
            end();
        }
        break;
    case 2:
        break;
    }
}

void cRoutineLeon::moveTurn180()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 25), 5, 0, 5, 0);
        em->r_no[1] = 1;
        break;
    case 1:
        break;
    }
    if (em->motionMove()) {
        end();
    }
}

/* Goes to a step, if it is important enough. */
inline int cRoutineLeon::setNo(u8 no, int lv)
{
    if (level < lv) {
        r_no_old[level] = em->r_no[0];
        level = lv;
        em->r_no[0] = no;
        em->r_no[1] = em->r_no[2] = em->r_no[3] = 0;
        flag &= ~1;
        return 1;
    }
    if (lv == level) {
        em->r_no[0] = no;
        em->r_no[1] = em->r_no[2] = em->r_no[3] = 0;
        flag &= ~1;
        return 1;
    }
    return 0;
}

int cRoutineLeon::set(TYPE type)
{
    int lv;

    switch (type) {
    default:
        return 0;
    case TYPE_DAMAGE:
        lv = 2;
        break;
    case TYPE_WEP_FIRE:
        lv = 1;
        break;
    case TYPE_STAY:
    case TYPE_WALK:
    case TYPE_RUN:
    case TYPE_TURN180:
    case TYPE_WEP_READY:
    case TYPE_WEP_SET:
    case TYPE_WEP_DOWN:
        lv = 0;
        break;
    }
    return setNo(type, lv);
}

void cRoutineLeon::end()
{
    level = 0;
    flag |= 1;
}

int cRoutineLeon::eor()
{
    return flag & 1;
}

void cActionLeon::init(cEm* p)
{
    step[0] = step[1] = step[2] = 0;
    em = p;
    now = type = TYPE_ATTACK;
}

void cActionLeon::move(cAnalysisLeon& ana, cRoutineLeon& routine)
{
    switch (type) {
    case TYPE_WAIT:
        if (step[0] == 0) {
            routine.set(cRoutineLeon::TYPE_STAY);
            step[0] = 1;
        }
        break;
    case TYPE_ATTACK:
        moveAttack(ana, routine);
        break;
    case TYPE_GO_2F:
        moveGo2F(ana, routine);
        break;
    case TYPE_DAMAGE:
        if (step[0] == 0) {
            routine.set(cRoutineLeon::TYPE_DAMAGE);
            step[0] = 1;
        } else if (routine.eor()) {
            now = TYPE_ATTACK;
            set(TYPE_WAIT);
        }
        break;
    case TYPE_EVENT:
        break;
    }
}

void cActionLeon::moveAttack(cAnalysisLeon& ana, cRoutineLeon& routine)
{
    switch (step[0]) {
    case 0:
        if (ana.target) {
            routine.set(cRoutineLeon::TYPE_WEP_READY);
            routine.target = ana.target;
            step[0] = 1;
        } else if (em->r_no[0]) {
            routine.set(cRoutineLeon::TYPE_STAY);
        }
        break;
    case 1:
        if (routine.eor()) {
            step[0] = 2;
        }
        break;
    case 2:
        routine.set(cRoutineLeon::TYPE_WEP_SET);
        time = RND_N(20);
        step[0] = 3;
        break;
    case 3:
        if (time) {
            time--;
            break;
        }
        if (ana.target) {
            routine.set(cRoutineLeon::TYPE_WEP_FIRE);
            routine.target = ana.target;
            step[0] = 4;
        } else {
            routine.target = NULL;
        }
        break;
    case 4:
        if (routine.eor()) {
            if (ana.target) {
                if (ana.target != routine.target && ana.target_dist < 2000.0f) {
                    routine.target = ana.target;
                }
                if (routine.target == NULL || !routine.target->isAlive() || routine.target->hp <= 0) {
                    routine.target = ana.target;
                }
                step[0] = 3;
                time = RND_N(20);
            } else {
                routine.target = NULL;
                routine.set(cRoutineLeon::TYPE_WEP_DOWN);
                step[0] = 5;
            }
        }
        break;
    case 5:
        if (routine.eor()) {
            step[0] = 0;
        }
        break;
    }
}

void cActionLeon::moveGo2F(cAnalysisLeon&, cRoutineLeon& routine)
{
    static const tagVec stairs_pos = { 59750.0f, 1563.0f, 10540.0f };
    static const tagVec up_pos = { 53360.0f, 3500.0f, 10540.0f };

    switch (step[0]) {
    case 0:
        if (routine.set(cRoutineLeon::TYPE_RUN)) {
            routine.pos = stairs_pos;
            routine.range = 1000.0f;
            step[0] = 1;
        }
        break;
    case 1:
        if (routine.eor()) {
            routine.pos = up_pos;
            step[0] = 2;
        }
        break;
    case 2:
        routine.eor();
        break;
    }
}

void cActionLeon::set(TYPE t)
{
    int ok = 0;

    if (t == TYPE_EVENT) {
        ok = 1;
    } else if (now != TYPE_DAMAGE) {
        if (t != now) {
            ok = 1;
        }
    }
    if (ok) {
        now = t;
        type = t;
        step[0] = step[1] = step[2] = 0;
    }
}

void cAnalysisLeon::init(cEm* p)
{
    em = (cSubSubLeon*)p;
    target = NULL;
    target_dist = 0.0f;
    field_0x04 = 0.0f;
    count = 0;
    pl_dist = 1000000.0f;
}

void cAnalysisLeon::move()
{
    count++;

    cEm* em10 = pEm10Rck;

    if (target && !AttackCheck(em, target)) {
        target = NULL;
    }
    if (em10 && AttackCheck(em, em10)) {
        float dist = GetDistance(em->pos, em10->pos);

        if (target == NULL || dist < GetDistance(em->pos, target->pos)) {
            target = em10;
            target_dist = dist;
        }
    }
}

void cRoutineLeon::shot()
{
    if (target) {
        Vec muzzle;
        Vec to;
        s16 hp;

        muzzle.x = 0.0f;
        muzzle.y = 1600.0f;
        muzzle.z = 500.0f;
        PSMTXMultVecSR(em->field_0x10, &muzzle, &muzzle);
        PSVECAdd(&muzzle, &em->pos, &muzzle);
        to = target->getPartsPtr(target->target_kind)->world;
        hp = em->hp;
        em->hp = 0;
        PlWepHitCheck2(NULL, &muzzle, &to, 3, 0, 6000.0f);
        em->hp = hp;
        cObjWep* wep = em->wep;

        EstSet(wep, 0xFFFFFFFF, NULL, NULL, 1, 1, 0, 10, NULL, NULL);
        SndCall(8, 0, &em->parts->world, em->id, 0, NULL);
    }
}

/* The sounds of his steps and of the gun */
void cSubSubLeon::seqSeCtrl()
{
    if (motion.se_no) {
        int no = motion.se_no - 1;
        int parts_no;
        u16 kind;

        switch (no) {
        case 0:
        case 2:
            parts_no = 20;
            kind = 5;
            no += 7;
            break;
        case 1:
        case 3:
            parts_no = 24;
            kind = 5;
            no += 7;
            break;
        case 4:
        case 5:
            parts_no = 0;
            kind = 5;
            no += 7;
            break;
        default:
            parts_no = 0;
            kind = 8;
            break;
        }
        SndCall(kind, no, &getPartsPtr(parts_no)->world, id, 0, NULL);
        motion.se_no = 0;
    }
}

int cSubSubLeon::damageCheck()
{
    if (r_no[0] == 4 && r_no[1] == 0) {
        action.set(cActionLeon::TYPE_EVENT);
        return 1;
    }
    if (!dmg_info.isDamage() && pG->pl_life > 0 && DmgMgr.hitCheck(&getPartsPtr(0)->world, NULL) == 1) {
        routine.kind = 3;
        dmg_info.flag = 0;
        dmg_info.time = 0x80;
        flag.on(1);
        return 1;
    }
    if (dmg_info.flag == 0) {
        return 0;
    }
    analysis.flag.off(1);
    routine.time = 0;
    switch (dmg_info.kind) {
    default:
        routine.target = pPL;
        dmg_info.time = 1;
        if (Front_check(this, &dmg_info.pos, PI_1_2)) {
            routine.kind = 2;
        } else {
            routine.kind = 3;
        }
        SndCall(8, 19, &field_0x4d0->parts->world, field_0x4d0->id, 0, NULL);
        dmg_info.flag = 0;
        break;
    case 19:
        dmg_info.time = 1;
        routine.kind = 8;
        dmg_info.flag = 0;
        break;
    case 23:
        dmg_info.flag = 0;
        return 0;
    case 24:
        dmg_info.time = 1;
        routine.kind = 2;
        dmg_info.flag = 0;
        break;
    }
    dmg_info.time = 0x80;
    flag.on(1);
    return 1;
}

void cSubSubLeon::equipWeapon()
{
    wep = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_WEP);
    wep->modelInit(DataAdr(field_0x4d0->field_0x480, 15), DataAdr(field_0x4d0->field_0x480, 14));
    wep->atari_info.flag &= ~0x300;
    wep->parts->parent = getPartsPtr(10);
    wep->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
    wep->field_0x410 = this;
}

void cSubSubLeon::endActionLeon()
{
    setRno(0, 0, 0, 0);
}

void cSubSubLeon::endDamage()
{
    if ((flag.check(0x40)) && field_0x490) {
        if (field_0x490->dmg_info.time) {
            thank_time = 30;
        }
    }
    flag.off(0x40);
    action.set(cActionLeon::TYPE_WAIT);
    routine.end();
}

/* The lids and the eyes */
void cSubSubLeon::moveEye()
{
    static int count;
    static int eye_time = 0;
    cParts* lid = getPartsPtr(28);

    switch (count++) {
    default:
        lid->ang.x = 0.0f;
        break;
    case 0:
        eye.set((RND_N(200) * 0.01f - 1.0f) * PI * 0.1f);
        lid->ang.x = RAD(10.0f);
        break;
    case 1:
        lid->ang.x = RAD(20.0f);
        break;
    case 2:
        lid->ang.x = RAD(40.0f);
        break;
    case 3:
        lid->ang.x = RAD(36.0f);
        break;
    case 4:
        lid->ang.x = RAD(28.0f);
        break;
    case 5:
        lid->ang.x = RAD(20.0f);
        break;
    case 6:
        lid->ang.x = RAD(10.0f);
        break;
    case 30:
        eye.set(0.0f);
        break;
    case 88:
        count = (Rnd() & 3) ? 0 : 90;
        break;
    case 90:
        lid->ang.x = RAD(10.0f);
        break;
    case 91:
        lid->ang.x = RAD(20.0f);
        break;
    case 92:
        lid->ang.x = RAD(40.0f);
        break;
    case 93:
        lid->ang.x = RAD(34.0f);
        break;
    case 94:
        lid->ang.x = RAD(38.0f);
        break;
    case 95:
        lid->ang.x = RAD(40.0f);
        break;
    case 96:
        lid->ang.x = RAD(30.0f);
        break;
    case 97:
        lid->ang.x = RAD(20.0f);
        break;
    case 98:
        lid->ang.x = RAD(10.0f);
        count = 10;
        break;
    }
    lid->matUpdate();
    eye_time--;
    if (eye_time < 0) {
        eye.set((RND_N(200) * 0.01f - 1.0f) * (PI / 100.0f) + eye.target);
        eye_time = RND_N(3) + 2;
    }
    eye.limit(-PI / 10.0f, PI / 10.0f);
    getPartsPtr(32)->ang.y = eye.get();
    getPartsPtr(32)->cCoord::matUpdate();
    getPartsPtr(33)->ang.y = eye.get();
    getPartsPtr(33)->cCoord::matUpdate();
    eye.move();
}

void cSubSubLeon::neckSet(float ang, float speed)
{
    neck_ang += Muku2(neck_ang, ang, speed);
    flag.on(8);
}

void cSubSubLeon::neckMove()
{
    if (flag.check(8)) {
        flag.off(8);
    } else {
        neck_ang += Muku2(neck_ang, 0.0f, PI / 5.0f);
    }

    cParts* neck = field_0x4d0->getPartsPtr(3);
    neck->field_0x114 |= 0x40000000;
    neck->field_0x1b0.y = neck_ang;
}

/* Can he hit the target? */
static int AttackCheck(cEm* em, cEm* target)
{
    if (!IsValidAdr(target) || !target->isAlive() || target->hp <= 0 || target->id < 0x10 ||
        target->checkStatus(EM_STATUS_1) ||
        EatMgr.hitCheck(em->parts->world, target->parts->world, NULL, NULL, 0, 0x400000)) {
        return 0;
    }
    return 1;
}

extern "C" void _prolog()
{
    EmInitFunc = SubLeonInit;
}

extern "C" void _epilog()
{
    cObj* obj;

    ObjInitFunc[0x1E] = NULL;
    obj = ObjMgr.getActiveWork();
    while (obj) {
        cObj* p = obj;

        obj = ObjMgr.getNext(obj);
        if (p->id == 0x1E) {
            ObjMgr.destroy(p);
        }
    }
}

extern "C" void _unresolved()
{
}
