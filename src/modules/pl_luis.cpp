#include "pl_luis.h"
#include "EtcModel.h"
#include "at_check.h"
#include "atari.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em_atck.h"
#include "em_rack.h"
#include "est.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "mes.h"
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
#include "sce_at.h"
#include "shape.h"
#include "sub.h"
#include "vu0math.h"

/* A random number from 0 to n - 1 */
#define RND_N(n) ((u8)(Rnd() % (n)))

/* Takes away the effects of something. */
static inline void EffectDelete(u8 kind, void* work)
{
    EffectEspDelete(0, kind, work, NULL);
    EffectEspgenDelete(0, kind, work);
    EffectEfmDelete(0, kind, work);
}

static int Bridge11cCheck(cModel* model);
static int SameFloorCheck(cModel* a, cModel* b);
static u32 DangerCheck();
static int AttackCheck(cEm* em, cEm* target);

static cMot3Ratio eye;

void LuisInit(cEm* em)
{
    cSubLuis* luis = new (em) cSubLuis;

    luis->modelSet();
    luis->init();
    luis->equipWeapon();
}

cSubLuis::cSubLuis()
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

cSubLuis::~cSubLuis()
{
    ObjMgr.destroy(wep);
    pSUB = NULL;
}

void cSubLuis::init()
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
    field_0x4bd = 0;
    EspDataLoad(DataAdr(field_0x4d0->field_0x480, 10), 7, ESP_DATALOAD_FLG_0);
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
    MotionSetCore(field_0x4d0, &field_0x4d0->motion, EmMotion(field_0x4d0, 13), NULL, 0, 5, 0);
    motionMove();
    getRoomEtcRack(0, &rack[0], 1);
    getRoomEtcRack(1, &rack[1], 1);
    getRoomEtcRack(2, &rack[2], 1);
}

void cSubLuis::modelSet()
{
    cModelInfo* info;

    modelInit(DataAdr(field_0x4d0->field_0x480, 4), DataAdr(field_0x4d0->field_0x480, 5));
    info = ModInfoMgr.create(DataAdr(field_0x4d0->field_0x480, 6), DataAdr(field_0x4d0->field_0x480, 5));
    if (info) {
        addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(field_0x4d0->field_0x480, 7), DataAdr(field_0x4d0->field_0x480, 5));
    if (info) {
        addModel(info);
    }
    info = ModInfoMgr.create(DataAdr(field_0x4d0->field_0x480, 8), DataAdr(field_0x4d0->field_0x480, 5));
    if (info) {
        addModel(info);
    }
}

void cSubLuis::setFace(u8 no)
{
    if (no) {
        ShapeSet(face, 0, DataAdr(field_0x4d0->field_0x480, 9), 2);
    } else {
        ShapeEnd(face);
    }
}

void cSubLuis::move()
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

/* Decides what to do next, and what to say. */
void cSubLuis::think()
{
    static const tagVec down_pos = { 112160.0f, 3182.6399f, -51016.84f };

    if (action.ckType(cAction::TYPE_DAMAGE) || action.ckType(cAction::TYPE_EVENT)) {
        return;
    }
    if (flag.check(1)) {
        if (r_no[0] == 4) {
            action.set(cAction::TYPE_EVENT);
        } else {
            action.set(cAction::TYPE_DAMAGE);
        }
        flag.off(1);
        analysis.flag.off(4);
    } else if (analysis.flag.check(0x10)) {
        action.set(cAction::TYPE_AVOID);
    } else if (!(analysis.flag.check(2)) && (analysis.flag.check(4))) {
        action.set(cAction::TYPE_UP);
    } else if (flag.check(2)) {
        action.set(cAction::TYPE_ATTACK_PL);
    } else if (analysis.flag.check(2)) {
        action.set(cAction::TYPE_DOWN);
    } else if (field_0x4bd == 2 && !flag.check(4)) {
        action.set(cAction::TYPE_GO_2F);
        if (GetDistance(down_pos, pos) < 1000000.0f) {
            flag.on(4);
        }
    } else if (field_0x4bd == 1 && (rackCheck() || analysis.flag.check(0x80))) {
        action.set(cAction::TYPE_ESC_RACK);
    } else if (field_0x4bd == 1 && !(action.flag.check(2))) {
        action.set(cAction::TYPE_11C_BEGIN);
    } else if (analysis.target) {
        if (analysis.flag.check(8) && !Bridge11cCheck(pPL) && !Bridge11cCheck(this) && SameFloorCheck(this, pPL) &&
            pG->pl_life > 0) {
            action.set(cAction::TYPE_GIVE_ITEM);
            analysis.flag.off(8);
        } else {
            action.set(cAction::TYPE_ATTACK);
        }
    } else {
        action.set(cAction::TYPE_CHASE_PL);
    }

    if (SameFloorCheck(this, pPL) && pG->pl_life > 0) {
        if (pl_life_old < pG->pl_life) {
            pl_life_old = pG->pl_life;
        }
        if (pG->pl_life < pl_life_old && !pl_hit_time) {
            pl_hit_time = 120;
        }
        if (pl_hit_time == 90) {
            routine.voice.set(0x69, 16, 60);
        }
        if (pl_hit_time == 1) {
            pl_life_old = pG->pl_life;
        }
    } else {
        pl_life_old = pG->pl_life;
    }
    if (pl_hit_time) {
        pl_hit_time--;
    }
    if (thank_time == 1) {
        if (Rnd() & 0x30) {
            routine.voice.set(0x6A, 7, 60);
        } else {
            routine.voice.set(0x6B, 8, 60);
        }
    }
    if (thank_time) {
        thank_time--;
    }
}

/* Has the shelf in front of the window been pushed away? */
int cSubLuis::rackCheck()
{
    cEmRack* p = rack[0];

    if (p->hp <= 0) {
        return 0;
    }
    if (p->pos.z < -49650.0f) {
        return 0;
    }
    if (GetDistance(&pos, &(Vec){ 107455.0f, 4.0f, -47540.0f }) > 9000000.0f) {
        return 0;
    }
    analysis.flag.on(0x80);
    return 1;
}

void cRoutine::init(cEm* p)
{
    em = (cSubLuis*)p;
    p->r_no[0] = p->r_no[1] = p->r_no[2] = p->r_no[3] = 0;
    r_no_old[0] = r_no_old[1] = r_no_old[2] = 0xFF;
    shot_num = 0;
    set(TYPE_STAY);
}

int cRoutine::move()
{
    static void (cRoutine::*move_tbl[])() = {
        &cRoutine::moveFootwork, &cRoutine::moveDamage, &cRoutine::moveDie, &cRoutine::moveEvent, NULL,
        &cRoutine::moveWalk, &cRoutine::moveRun, &cRoutine::moveTurn, &cRoutine::moveTurn180,
        &cRoutine::moveWepReady, &cRoutine::moveWepSet, &cRoutine::moveWepFire, &cRoutine::moveWepDown,
        &cRoutine::moveThrowItem, &cRoutine::moveDown, &cRoutine::moveAvoid, &cRoutine::moveUp,
        &cRoutine::moveBlast,
    };

    if (em->r_no[0] == 4) {
        em->field_0x6d4();
    } else {
        (this->*move_tbl[em->r_no[0]])();
    }
    voice.move();
    return 1;
}

void cRoutine::moveFootwork()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 13), 5, 0, 5, 0);
        em->r_no[1] = 1;
        break;
    case 1:
        break;
    }
    em->motionMove();
}

void cRoutine::moveDamage()
{
    void* mot = NULL;

    switch (em->r_no[1]) {
    case 0:
        switch (kind) {
        case 0:
            mot = EmMotion(em, 31);
            em->r_no[1] = 1;
            break;
        case 1:
            mot = EmMotion(em, 32);
            em->r_no[1] = 1;
            break;
        case 2:
            mot = EmMotion(em, 33);
            em->r_no[1] = 1;
            break;
        case 3:
            mot = EmMotion(em, 34);
            em->r_no[1] = 1;
            break;
        case 4:
            mot = EmMotion(em, 35);
            em->r_no[1] = 1;
            break;
        case 5:
            mot = EmMotion(em, 36);
            em->r_no[1] = 1;
            break;
        case 6:
            mot = EmMotion(em, 37);
            em->r_no[1] = 10;
            break;
        case 7:
            mot = EmMotion(em, 39);
            em->r_no[1] = 10;
            break;
        case 8:
            mot = EmMotion(em, 41);
            em->r_no[1] = 20;
            break;
        }
        MotionSetCore(em, &em->motion, mot, NULL, 3, 1, 0);
        SndCall(8, 9, &em->parts->world, em->id, 0, NULL);
        em->thank_time = 0;
    case 1:
        if (MotionCheckCrossFrame(&em->motion, 20.0f) && time && SameFloorCheck(em, pPL)) {
            switch (time) {
            case 4:
                voice.set(0x6C, 3, 60);
                break;
            case 3:
                voice.set(0x6D, 4, 60);
                break;
            case 2:
                voice.set(0x6E, 5, 60);
                break;
            case 1:
                voice.set(0x6F, 6, 60);
                break;
            }
            time = 0;
        }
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
        MotionSetCore(em, &em->motion, EmMotion(em, 40), NULL, 3, 1, 0);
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

void cRoutine::moveDie()
{
    switch (em->r_no[1]) {
    case 0:
        MotionSetCore(em, &em->motion, EmMotion(em, 37), EmMotion(em, 38), 5, 1, 0);
        SndCall(1, 13, &em->getPartsPtr(4)->world, em->id, 0, NULL);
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

void cRoutine::moveEvent()
{
}

void cRoutine::moveWalk()
{
    Vec next;

    RouteCkToPos(em, &pos, &next, 0, NULL);
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 19), 5, 0, 5, 0);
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

void cRoutine::moveRun()
{
    Vec next;
    int ret = RouteCkToPos(em, &pos, &next, 0, NULL);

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
    if (GetDistance(&em->pos, &pos) < range * range && ret == 1) {
        end();
    }
}

void cRoutine::moveWepReady()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 25), 10, 0, 1, 0);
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

void cRoutine::moveWepSet()
{
    Vec v;

    switch (em->r_no[1]) {
    case 0:
        mot.set(em, DataAdr(em->field_0x480, 26), DataAdr(em->field_0x480, 29), DataAdr(em->field_0x480, 30), 0, 3,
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

void cRoutine::moveWepFire()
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
        mot.set(em, DataAdr(em->field_0x480, 26), DataAdr(em->field_0x480, 29), DataAdr(em->field_0x480, 30), 0, 3,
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
                switch (miss_num) {
                case 10:
                    voice.set(0x71, 14, 60);
                    break;
                case 30:
                    voice.set(0x72, 15, 60);
                    break;
                }
            }
            target = NULL;
            em->motionMove();
            em->setRno(11, 0, 0, 0);
            break;
        }
        shot_num++;
        if (shot_num <= 10) {
            mot.set(em, DataAdr(em->field_0x480, 47), DataAdr(em->field_0x480, 48), DataAdr(em->field_0x480, 49), 0, 3,
                    cMot3::MODE_0, 4, 0);
            shot();
        } else {
            em->motionSet(DataAdr(em->field_0x480, 50), 10, 0, 1, 0);
            shot_num = 0;
        }
        em->r_no[1] = 3;
    case 3:
        if (shot_num) {
            mot.move(elevation);
        }
        if (em->motionMove()) {
            em->setRno(11, 0, 0, 0);
        }
        break;
    }
}

void cRoutine::moveWepDown()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 27), 10, 0, 1, 0);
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

void cRoutine::moveThrowItem()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 59), 10, 0, 1, 0);
        voice.set(0x68, 1, 60);
        em->r_no[1] = 1;
    case 1:
        if (MotionCheckCrossFrame(&em->motion, 18.0f)) {
            setItem();
        }
        if (em->motion.field_0xd4 <= 30.0f) {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI / 10.0f);
        }
        if (em->motionMove()) {
            end();
        }
        break;
    }
}

void cRoutine::setItem()
{
    cObjLuisItem* item = (cObjLuisItem*)ObjMgr.create(0x1E);

    item->init(&em->getPartsPtr(10)->world, em->ang.y);
}

void cRoutine::moveDown()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 56), 10, 0, 1, 0);
        em->r_no[1] = 1;
    case 1:
        if (em->motionMove()) {
            em->motionSet(DataAdr(em->field_0x480, 57), 10, 0, 1, 0);
            elevation = 0.0f;
            em->r_no[1] = 2;
            end();
        }
        break;
    case 2:
        em->motionMove();
        break;
    }
}

void cRoutine::moveUp()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 58), 10, 0, 1, 0);
        em->r_no[1] = 1;
    case 1:
        if (em->motionMove()) {
            end();
        }
        break;
    }
}

void cRoutine::moveBlast()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 62), 10, 0, 1, 0);
        em->r_no[1] = 1;
    case 1:
        if (em->motionMove()) {
            end();
        }
        break;
    }
}

void cRoutine::moveAvoid()
{
    switch (em->r_no[1]) {
    case 0:
        if (GetDistance(&pPL->pos, &pSUB->pos) < 9000000.0f) {
            em->ang.y = LIMIT_ANGLE(pPL->ang.y + PI);
        } else {
            em->ang.y += Muku(&em->pos, &pPL->pos, em->ang.y, PI * 2.0f);
        }
        em->motionSet(DataAdr(em->field_0x480, 55), 10, 0, 1, 0);
        em->dmg_info.set(0, 0x80);
        em->r_no[1] = 1;
    case 1:
        if (em->motionMove()) {
            em->dmg_info.clear();
            end();
        }
        break;
    }
}

void cRoutine::moveTurn()
{
    switch (em->r_no[1]) {
    case 0: {
        u32 mot;

        if (kind) {
            mot = DataAdr(em->field_0x480, 17);
        } else {
            mot = DataAdr(em->field_0x480, 15);
        }
        em->motionSet(mot, 5, 0, 5, 0);
        em->r_no[1] = 1;
        break;
    }
    case 1:
        break;
    }
    em->motionMove();
    if (time) {
        time--;
        if (time == 0) {
            end();
        }
    }
}

void cRoutine::moveTurn180()
{
    switch (em->r_no[1]) {
    case 0:
        em->motionSet(DataAdr(em->field_0x480, 23), 5, 0, 5, 0);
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
inline int cRoutine::setNo(int no, int lv)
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

int cRoutine::set(TYPE type)
{
    int no;
    int lv;

    switch (type) {
    default:
        return 0;
    case TYPE_STAY:
        lv = 0;
        no = 0;
        break;
    case TYPE_DAMAGE:
        lv = 2;
        no = 1;
        break;
    case TYPE_WALK:
        lv = 0;
        no = 5;
        break;
    case TYPE_RUN:
        lv = 0;
        no = 6;
        break;
    case TYPE_TURN:
        lv = 0;
        no = 7;
        break;
    case TYPE_TURN180:
        lv = 0;
        no = 8;
        break;
    case TYPE_WEP_READY:
        lv = 0;
        no = 9;
        break;
    case TYPE_WEP_SET:
        lv = 0;
        no = 10;
        break;
    case TYPE_WEP_FIRE:
        lv = 1;
        no = 11;
        break;
    case TYPE_WEP_DOWN:
        lv = 0;
        no = 12;
        break;
    case TYPE_THROW_ITEM:
        lv = 1;
        no = 13;
        break;
    case TYPE_DOWN:
        lv = 1;
        no = 14;
        break;
    case TYPE_AVOID:
        lv = 2;
        no = 15;
        break;
    case TYPE_UP:
        lv = 1;
        no = 16;
        break;
    }
    return setNo(no, lv);
}

void cRoutine::end()
{
    level = 0;
    flag |= 1;
}

int cRoutine::eor()
{
    return flag & 1;
}

void cAction::init(cEm* p)
{
    step[0] = step[1] = step[2] = 0;
    em = p;
    now = type = TYPE_CHASE_PL;
}

void cAction::move(cAnalysis& ana, cRoutine& routine)
{
    switch (type) {
    case TYPE_WAIT:
        if (step[0] == 0) {
            routine.set(cRoutine::TYPE_STAY);
            step[0] = 1;
        }
        break;
    case TYPE_ATTACK:
        moveAttack(ana, routine);
        break;
    case TYPE_CHASE_PL:
        moveChasePl(ana, routine);
        break;
    case TYPE_GO_2F:
        moveGo2F(ana, routine);
        break;
    case TYPE_ATTACK_PL:
        moveAttackPl(ana, routine);
        break;
    case TYPE_DAMAGE:
        if (step[0] == 0) {
            routine.set(cRoutine::TYPE_DAMAGE);
            step[0] = 1;
        } else if (routine.eor()) {
            now = TYPE_CHASE_PL;
            set(TYPE_WAIT);
        }
        break;
    case TYPE_EVENT:
        break;
    case TYPE_GIVE_ITEM:
        moveGiveItem(ana, routine);
        break;
    case TYPE_DOWN:
        moveDown(ana, routine);
        break;
    case TYPE_UP:
        moveUp(ana, routine);
        break;
    case TYPE_AVOID:
        moveAvoid(ana, routine);
        break;
    case TYPE_11C_BEGIN:
        move11cBegin(ana, routine);
        break;
    case TYPE_ESC_RACK:
        moveEscRack(ana, routine);
        break;
    }
}

void cAction::moveAttack(cAnalysis& ana, cRoutine& routine)
{
    switch (step[0]) {
    case 0:
        if (ana.target) {
            routine.set(cRoutine::TYPE_WEP_READY);
            routine.target = ana.target;
            step[0] = 1;
        } else {
            routine.set(cRoutine::TYPE_STAY);
        }
        break;
    case 1:
        if (routine.eor()) {
            step[0] = 2;
        }
        break;
    case 2:
        routine.set(cRoutine::TYPE_WEP_SET);
        time = RND_N(30);
        step[0] = 3;
        break;
    case 3:
        if (time-- == 0) {
            if (ana.target) {
                routine.set(cRoutine::TYPE_WEP_FIRE);
                routine.target = ana.target;
                step[0] = 4;
            } else {
                routine.target = NULL;
            }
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
                time = RND_N(30);
            } else {
                routine.target = NULL;
                routine.set(cRoutine::TYPE_WEP_DOWN);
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

void cAction::moveGo2F(cAnalysis& ana, cRoutine& routine)
{
    static const tagVec stairs_pos = { 112500.0f, 1247.0f, -46690.0f };
    static const tagVec down_pos = { 112160.0f, 3182.6399f, -51016.84f };

    switch (step[0]) {
    case 0:
        if (routine.set(cRoutine::TYPE_RUN)) {
            routine.pos = stairs_pos;
            routine.range = 1000.0f;
            if (!(ana.flag.check(0x20))) {
                ana.flag.on(0x20);
                if (pPL->pos.y < 2500.0f) {
                    routine.voice.set(0x67, 2, 60);
                }
            }
            step[0] = 1;
        }
        break;
    case 1:
        if (routine.eor()) {
            routine.pos = down_pos;
            step[0] = 2;
        }
        break;
    case 2:
        routine.eor();
        break;
    }
}

/* The player has shot him too often. */
void cAction::moveAttackPl(cAnalysis&, cRoutine&)
{
    if (step[0] == 0) {
        Flg_on(pG->room_flag, 2);
        step[0] = 1;
    }
}

void cAction::moveGiveItem(cAnalysis&, cRoutine& routine)
{
    switch (step[0]) {
    case 0:
        routine.set(cRoutine::TYPE_THROW_ITEM);
        routine.pos = pPL->pos;
        routine.range = 4000.0f;
        step[0] = 1;
        break;
    case 1:
        routine.eor();
        break;
    }
}

void cAction::moveDown(cAnalysis& ana, cRoutine& routine)
{
    switch (step[0]) {
    case 0:
        routine.set(cRoutine::TYPE_DOWN);
        step[0] = 1;
    case 1:
        if (routine.eor()) {
            ana.flag.on(4);
            step[0] = 2;
        }
        break;
    case 2:
        break;
    }
}

void cAction::moveUp(cAnalysis& ana, cRoutine& routine)
{
    switch (step[0]) {
    case 0:
        routine.set(cRoutine::TYPE_UP);
        step[0] = 1;
    case 1:
        if (routine.eor()) {
            ana.flag.off(4);
            step[0] = 2;
        }
        break;
    case 2:
        break;
    }
}

void cAction::moveAvoid(cAnalysis& ana, cRoutine& routine)
{
    switch (step[0]) {
    case 0:
        routine.set(cRoutine::TYPE_AVOID);
        step[0] = 1;
    case 1:
        if (routine.eor()) {
            ana.flag.off(0x10);
        }
        break;
    }
}

/* He looks out of the window before the fight in the cabin. */
void cAction::move11cBegin(cAnalysis&, cRoutine& routine)
{
    cSubLuis* luis = (cSubLuis*)em;

    switch (step[0]) {
    case 0:
        if (flag.check(1)) {
            flag.on(2);
            break;
        }
        flag.on(1);
        routine.set(cRoutine::TYPE_STAY);
        step[1] = 0;
        step[0] = 1;
    case 1:
        switch (step[1]) {
        default:
            luis->neckSet(-RAD(90.0f), PI);
            break;
        case 240:
            luis->neckSet(-RAD(80.0f), PI);
            break;
        case 241:
            luis->neckSet(-RAD(60.0f), PI);
            break;
        case 242:
            luis->neckSet(-RAD(40.0f), PI);
            break;
        case 243:
            luis->neckSet(-RAD(20.0f), PI);
            break;
        case 244:
            luis->neckSet(-RAD(10.0f), PI);
            break;
        case 245:
            luis->neckSet(-RAD(5.0f), PI);
            break;
        case 246:
            luis->neckSet(-RAD(2.0f), PI);
            break;
        case 247:
            luis->neckSet(-RAD(1.0f), PI);
            break;
        case 248:
            flag.on(2);
            step[0] = 2;
            break;
        }
        step[1]++;
        break;
    case 2:
        break;
    }
}

void cAction::moveEscRack(cAnalysis& ana, cRoutine& routine)
{
    static const Vec esc_pos = { 110500.0f, 4.0f, -48080.0f };

    switch (step[0]) {
    case 0:
        if (routine.set(cRoutine::TYPE_RUN)) {
            routine.pos = esc_pos;
            routine.range = 1000.0f;
            step[0] = 1;
        }
    case 1:
        if (routine.eor()) {
            ana.flag.off(0x80);
        }
        break;
    }
}

/* Nothing to do: he stays near the player and looks around. */
void cAction::moveChasePl(cAnalysis& ana, cRoutine& routine)
{
    float dist = ana.pl_dist;

    switch (step[0]) {
    case 0:
        routine.set(cRoutine::TYPE_STAY);
        time = RND_N(90) + 30;
        step[0] = 1;
    case 1:
        if (chasePlAreaCheck() == 1) {
            if (dist > 5000.0f) {
                step[0] = 30;
            } else if (dist > 2000.0f) {
                step[0] = 20;
            }
        } else {
            time--;
            if (time == 0) {
                step[0] = 2;
            }
        }
        break;
    case 2:
        if (Rnd() & 7) {
            routine.set(cRoutine::TYPE_TURN);
            routine.kind = Rnd() & 1;
            routine.time = RND_N(50) + 10;
        } else {
            routine.set(cRoutine::TYPE_TURN180);
        }
        step[0] = 3;
        break;
    case 20:
        time = 0;
        step[0] = 21;
    case 21:
        time++;
        if (time > 210) {
            step[0] = 22;
        }
        if (dist > 5000.0f) {
            step[0] = 30;
        }
        break;
    case 22:
        if (chasePlAreaCheck() == 1) {
            routine.set(cRoutine::TYPE_WALK);
            routine.pos = pPL->pos;
            routine.range = 1500.0f;
            step[0] = 23;
        } else {
            step[0] = 0;
        }
        break;
    case 23:
        if (routine.eor()) {
            step[0] = 0;
        }
        if (dist > 5000.0f) {
            step[0] = 30;
        }
        break;
    case 30:
        if (chasePlAreaCheck() == 1) {
            routine.set(cRoutine::TYPE_RUN);
            routine.pos = pPL->pos;
            routine.range = 1500.0f;
            step[0] = 31;
        } else {
            step[0] = 0;
        }
    case 3:
    case 31:
        if (routine.eor()) {
            step[0] = 0;
        }
        break;
    }
}

void cAction::set(TYPE t)
{
    int ok = 0;

    if (t == TYPE_EVENT) {
        ok = 1;
    } else if (now != TYPE_DAMAGE) {
        if ((now == TYPE_DOWN && t != TYPE_DOWN) || (now == TYPE_UP && t != TYPE_UP)) {
            if (t == TYPE_AVOID || t == TYPE_DAMAGE) {
                ok = 1;
            } else if (step[0] == 2) {
                ok = 1;
            }
        } else if (t != now) {
            ok = 1;
        }
    }
    if (ok) {
        now = t;
        type = t;
        step[0] = step[1] = step[2] = 0;
    }
}

/* May he go to the player? */
int cAction::chasePlAreaCheck()
{
    switch (em->field_0x4bd) {
    default:
        return 1;
    case 1:
        if (pPL->pos.z > -47920.0f || pPL->pos.y > 500.0f) {
            return 0;
        }
        return 1;
    case 2:
        if (pPL->pos.z > -47920.0f || pPL->pos.y < 3000.0f) {
            return 0;
        }
        return 1;
    }
}

void cAnalysis::init(cEm* p)
{
    em = (cSubLuis*)p;
    target = NULL;
    target_dist = 0.0f;
    field_0x04 = 0.0f;
    count = 0;
    pl_dist = 1000000.0f;
    flag.off(8);
}

/* Is a shield or a door between the two? */
static int LineCheck(Vec* a, Vec* b)
{
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);

        if (em && em->isAlive() && em->hp > 0 && (em->id == 0x51 || em->id == 0x56)) {
            if (emLineAtCk(em, a, b, 1e16f, 0)) {
                return 1;
            }
        }
    }
    return 0;
}

void cAnalysis::move()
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
    pl_dist = SQRTF(SquareDistance(&em->pos, &pPL->pos));
    aimCheck();
    if (count % 1800 == 0) {
        flag.on(8);
    }
    switch (DangerCheck()) {
    case 19:
        if (danger < 0) {
            danger = 0;
        } else if (++danger > 30) {
            flag.on(0x10);
        }
        break;
    case 22:
    case 23:
        if (danger < 0) {
            danger = 0;
        } else if (++danger > 5) {
            flag.on(0x10);
        }
        break;
    case 13:
        if (danger < 0) {
            danger = 0;
        } else if (++danger > 1) {
            flag.on(0x10);
        }
        break;
    default:
        if (danger < -5) {
            if (flag.check(0x10)) {
                flag.off(0x10);
            }
        } else {
            danger--;
        }
        break;
    }
}

/* Does the player aim at him? */
int cAnalysis::aimCheck()
{
    switch (pG->field_0x7ee2) {
    case 16:
        flag.off(2);
        if (PlGetStatus() & 0x10) {
            if (GetDistance(pPL->pos, pSUB->pos) < 4000000.0f && Front_check(pPL, pSUB, pPL->ang.y)) {
                flag.on(2);
                return 1;
            }
        }
        break;
    default:
        if (PlGetStatus() & 0x10) {
            if (pPL->field_0x958->field_0x34->field_0x430 == em) {
                flag.on(2);
                return 1;
            }
            float dir = PlGetDirY();
            float ang = GetXZAngleLocal(&pPL->pos, &em->pos, dir);
            if (ABSF(ang) > PI / 12.0f) {
                flag.off(2);
            }
            return 1;
        }
    case 19:
    case 22:
    case 23:
        flag.off(2);
        break;
    }
    return 0;
}

void cRoutine::shot()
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

        EstSet(wep, 0xFFFFFFFF, NULL, NULL, 7, 0, 0, 10, NULL, NULL);
        SndCall(8, 0, &em->parts->world, em->id, 0, NULL);
    }
}

/* The sounds of his steps and of the gun */
void cSubLuis::seqSeCtrl()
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

int cSubLuis::damageCheck()
{
    if (r_no[0] == 4 && r_no[1] == 0) {
        action.set(cAction::TYPE_EVENT);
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
    analysis.flag.off(0x40);
    routine.time = 0;
    switch (dmg_info.kind) {
    default:
        patience--;
        if (patience == 0) {
            flag.on(2);
        } else {
            if (patience == 1) {
                setStatus(EM_STATUS_A);
            }
            analysis.flag.on(0x40);
            if (dmg_info.kind == 16 && patience == 4) {
                routine.time = 3;
            } else {
                routine.time = patience;
            }
        }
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

void cSubLuis::equipWeapon()
{
    wep = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_WEP);
    wep->modelInit(DataAdr(field_0x4d0->field_0x480, 11), DataAdr(field_0x4d0->field_0x480, 12));
    wep->atari_info.flag &= ~0x300;
    wep->parts->parent = getPartsPtr(10);
    wep->light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
    wep->field_0x410 = this;
}

void cSubLuis::endActionLuis()
{
    setRno(0, 0, 0, 0);
}

void cSubLuis::endDamage()
{
    if ((flag.check(0x40)) && field_0x490) {
        if (field_0x490->dmg_info.time) {
            thank_time = 30;
        }
    }
    flag.off(0x40);
    action.set(cAction::TYPE_WAIT);
    routine.end();
}

/* The lids and the eyes */
void cSubLuis::moveEye()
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

void cSubLuis::neckSet(float ang, float speed)
{
    neck_ang += Muku2(neck_ang, ang, speed);
    flag.on(8);
}

void cSubLuis::neckMove()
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

cVoice::cVoice()
{
    on = 0;
    time = 0;
    se = 0xF0F0F0F0;
}

void cVoice::set(int mes, u16 se_no, int t)
{
    if (se != 0xF0F0F0F0) {
        SndStop(se, 0);
    }
    if (time < 2) {
        time = 0;
        on = 0;
        cMes.DeleteAll();
    }
    if (pG->pl_life > 0) {
        se = SndCall(8, se_no, &pSUB->parts->world, pSUB->id, 0, NULL);
        cMes.MesSet(mes, 100, 336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->getHeight() - 1, 0x1000051, 0, 0,
                    4);
    }
    time = t;
    on = 1;
}

void cVoice::move()
{
    if (on == 1) {
        if (time-- < 0) {
            on = 0;
            cMes.DeleteAll();
        }
    }
}

/* Is it on the upper floor of the cabin, at the window? */
static int Bridge11cCheck(cModel* model)
{
    if (pG->room_no != 0x11C) {
        return 0;
    }
    if (model->pos.x > 109070.0f && model->pos.x < 114620.0f && model->pos.z > -47600.0f &&
        model->pos.z < -45930.0f) {
        return 1;
    }
    return 0;
}

static int SameFloorCheck(cModel* a, cModel* b)
{
    if (ABSF(a->pos.y - b->pos.y) < 1000.0f) {
        return 1;
    }
    return 0;
}

void luisItemInit(cObj* obj)
{
    new (obj) cObjLuisItem;
}

void cObjLuisItem::init(tagVec* p, float y)
{
    modelInit(DataAdr(pG->field_0x50, 8), DataAdr(pG->field_0x50, 9));
    setPos(*p);
    ang.x = 0.0f;
    ang.y = y;
    ang.z = 0.0f;
    EstSet(this, 0xFFFFFFFF, NULL, NULL, 0, 0x2D, 0, 0x3C, this, NULL);
    PSVECSubtract(&pPL->pos, &pos, &speed);
    PSVECScale(&speed, &speed, 0.07f);
    accel.x = 0.0f;
    accel.y = -ABSF(speed.y) * 0.03f;
    accel.z = 0.0f;
    time = 0;
}

void cObjLuisItem::move()
{
    switch (r_no[0]) {
    case 0: {
        Vec hit;
        Vec normal;

        PSVECAdd(&pos, &speed, &pos);
        PSVECAdd(&speed, &accel, &speed);
        if (SatMgr.hitCheck(old_pos, pos, &hit, &normal, 0, 0)) {
            if (normal.y < 0.5f && normal.y > -0.5f) {
                PSVECScale(&normal, &normal, 200.0f);
                PSVECAdd(&hit, &normal, &pos);
            }
            pos.y = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0);
            r_no[0] = 1;
        }
        time++;
        if (time > 150) {
            EffectDelete(0x3C, this);
            ObjMgr.destroy(this);
        }
        break;
    }
    case 1: {
        u32 bullet = GetBulletPoint();
        u32 recovery = GetRecoveryPoint();
        int kind = bullet < recovery;
        u8 rnd = RND_N(100);
        u16 item;

        switch (kind) {
        case 0:
            if (rnd < 75) {
                item = 4;
            } else if (rnd < 80) {
                item = 1;
            } else if (rnd < 90) {
                item = 2;
            } else {
                item = 14;
            }
            break;
        case 1:
            item = rnd > 20 ? 6 : 5;
            break;
        default:
            item = 4;
            break;
        }
        EffectDelete(0x3C, this);
        SceAtCreateItemAt(pos, item, 0, -1, -1, NULL, -1);
        ObjMgr.destroy(this);
        break;
    }
    }
    matUpdate();
}

/* Is something that burns or falls near him? */
static u32 DangerCheck()
{
    for (cObj* obj = ObjMgr.getActiveWork(); obj; obj = ObjMgr.getNext(obj)) {
        if (ABSF(obj->pos.y - (pSUB->pos.y + 2000.0f)) < 2500.0f) {
            switch (obj->id) {
            case 0x1A:
                return 19;
            case 0x29:
                return 22;
            case 0x2A:
                return 23;
            case 0x22:
                if (obj->field_0x11d == 1) {
                    return 13;
                }
                break;
            }
        }
    }
    return 0;
}

/* Can he hit the target? */
static int AttackCheck(cEm* em, cEm* target)
{
    if (!IsValidAdr(target) || !target->isAlive() || target->hp <= 0 || target->id < 0x10 ||
        target->checkStatus(EM_STATUS_1) ||
        EatMgr.hitCheck(em->parts->world, target->parts->world, NULL, NULL, 0, 0x400000) ||
        LineCheck(&em->parts->world, &target->parts->world)) {
        return 0;
    }
    return 1;
}

extern "C" void _prolog()
{
    EmInitFunc = LuisInit;
    ObjInitFunc[0x1E] = luisItemInit;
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
