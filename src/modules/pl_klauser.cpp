#include "new.h"
#include "weapon.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em.h"
#include "est.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "model.h"
#include "motion.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_klauser.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"

static void Klauser_dispWeapon(cPlayer* pl, bool disp);
static void Klauser_transform(cPlayer* pl);

cPlKlauser::cPlKlauser()
{
    init0();
    EspDataLoad(WepCommonData(26), 3, ESP_DATALOAD_FLG_0);
    setModel();
    weaponRelease();
    weaponLoad(pG->field_0x7ee2, pG->field_0x7ee3);
    weaponInit();
    init1();
    setMotion();
    startUp();
    field_0x9b0 = 0;
    field_0x9c0.data = NULL;
    field_0x9c0.field_0xd8 = 1.0f;
    field_0xab0 = 0;
    field_0xab4 = 1;
    STA_OFF(STATUS_FLAG_68);
    field_0x398 = &pl_fs_tbl;
}

void cPlKlauser::setMotion()
{
    field_0x528[95] = WepCommonData(50);
    field_0x528[96] = WepCommonData(51);
    field_0x528[97] = WepCommonData(52);
    field_0x528[98] = WepCommonData(53);
    field_0x528[99] = WepCommonData(54);
    field_0x528[100] = WepCommonData(55);
    field_0x528[101] = WepCommonData(56);
    field_0x528[102] = WepCommonData(57);
    field_0x528[107] = WepCommonData(58);
    field_0x528[108] = WepCommonData(59);
    field_0x528[103] = WepCommonData(60);
    field_0x528[104] = WepCommonData(61);
    field_0x528[105] = WepCommonData(62);
    field_0x528[106] = WepCommonData(63);
}

/* The arm glows again as soon as it can be used. */
void cPlKlauser::move()
{
    cPlayer::move();
    if (field_0xab4 > 0 && --field_0xab4 == 0) {
        EstSet(this, 0xffffffff, NULL, NULL, 3, 0, 0, 0x3f, this, NULL);
        EstSet(this, 0xffffffff, NULL, NULL, 3, 21, 1, 0x3f, this, NULL);
    }
}

void cPlKlauser::moveMatCalcBefore()
{
    transMove();
}

/* Fades from the arm to the blade and back. */
void cPlKlauser::transMove()
{
    s16 speed = 64;

    if (STA_CK(STATUS_FLAG_68)) {
        if (field_0x9a4->color.a < 255 - speed) {
            field_0x9a4->color.a += speed;
        } else {
            field_0x9a4->color.a = 255;
        }
        if (field_0x9a0->color.a > 128) {
            speed >>= 1;
        }
        if (field_0x9a0->color.a > speed) {
            field_0x9a0->color.a -= speed;
        } else {
            field_0x9a0->color.a = 0;
        }
    } else {
        if (field_0x9a0->color.a < 255 - speed) {
            field_0x9a0->color.a += speed;
        } else {
            field_0x9a0->color.a = 255;
        }
        if (field_0x9a4->color.a > 128) {
            speed >>= 1;
        }
        if (field_0x9a4->color.a > speed) {
            field_0x9a4->color.a -= speed;
        } else {
            field_0x9a4->color.a = 0;
        }
    }
    if (field_0x9a0->color.a != 0) {
        field_0x9a0->be_flag |= 8;
    } else {
        field_0x9a0->be_flag &= ~8;
    }
    if (field_0x9a4->color.a != 0) {
        field_0x9a4->be_flag |= 8;
    } else {
        field_0x9a4->be_flag &= ~8;
    }
}

/* The motion of the blade itself. */
void cPlKlauser::parasiteMove()
{
    switch (field_0xab0) {
    case 0:
    default:
        MotionSetCore(this, &field_0x9c0, (void*)WepCommonData(153), NULL, 0, 4, 0);
        field_0x9c0.hokan_count = 0;
        field_0xab0 = 1;
        break;
    case 1:
        break;
    case 10:
        MotionSetCore(this, &field_0x9c0, (void*)WepCommonData(149), NULL, 0, 0, 0);
        field_0x9c0.hokan_count = 0;
        field_0xab0 = 11;
    case 11:
        if (field_0x9c0.field_0xbe != 0) {
            MotionSetCore(this, &field_0x9c0, (void*)WepCommonData(152), NULL, 0, 4, 0);
            field_0x9c0.hokan_count = 0;
            field_0xab0 = 12;
        }
        break;
    case 12:
        break;
    case 20:
        MotionSetCore(this, &field_0x9c0, (void*)WepCommonData(150), NULL, 0, 0, 0);
        field_0x9c0.hokan_count = 0;
        field_0xab0 = 21;
    case 21:
        if (field_0x9c0.field_0xbe != 0) {
            field_0xab0 = 0;
        }
        break;
    }
    if (field_0x9c0.data != NULL) {
        MotionMoveSub(this, &field_0x9c0);
    }
}

/* Begins to turn the arm into the blade. */
int cPlKlauser::checkXbutton()
{
    if ((Key.trg & 0x200) && !STA_CK(STATUS_FLAG_68) && field_0xab4 == 0) {
        field_0x8e4 = (s32)Klauser_transform;
        setRno(0, 10, 0, 0);
        return 1;
    }
    return 0;
}

void cPlKlauser::setModel()
{
    cModelInfo* info;

    modelInit(WepCommonData(4), WepCommonData(5));
    info = ModInfoMgr.create(WepCommonData(6), WepCommonData(7));
    addModel(info);
    body->field_0x24 = info;
    info = ModInfoMgr.create(WepCommonData(8), WepCommonData(9));
    field_0x9a0 = info;
    info->be_flag |= 0x20;
    addModel(info);
    info = ModInfoMgr.create(WepCommonData(10), WepCommonData(16));
    field_0x9a4 = info;
    info->be_flag |= 0x20;
    info->be_flag &= ~8;
    info->color.a = 0;
    addModel(info);
    info = ModInfoMgr.create(WepCommonData(13), WepCommonData(9));
    addModel(info);
    body->knife = info;
    if (IsValidAdr(body->knife)) {
        body->knife->be_flag &= ~8;
    }
    info = ModInfoMgr.create(WepCommonData(14), WepCommonData(15));
    addModel(info);
    field_0x9ac = info;
    setArrowCase(false);
    field_0x155 = 1;
    setFace(FACE_TYPE_0);
    setRightHand(0);
    setLeftHand(1);
}

void cPlKlauser::setRightHand(u32 no)
{
    if (no != 11) {
        if (body->right_hand != NULL) {
            deleteModelInfo(body->right_hand);
            body->right_hand = NULL;
            body->right_hand_model = 0;
        }

        u32 data;
        switch (no) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            data = WepCommonData(18);
            break;
        case 1:
            data = body->wep_hand_model;
            break;
        default:
            data = no;
            break;
        }

        cModelInfo* info = ModInfoMgr.create(data, WepCommonData(17));
        if (info != NULL) {
            addModel(info);
            body->right_hand = info;
            body->right_hand_model = data;
        }
    }
}

void cPlKlauser::setLeftHand(u32 no)
{
    if (body->left_hand != NULL) {
        deleteModelInfo(body->left_hand);
        body->left_hand = NULL;
        body->left_hand_model = 0;
    }
    if (no == 99) {
        no = body->left_hand_no_old;
    }

    u32 data;
    switch (no) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        data = WepCommonData(20);
        break;
    case 7:
        data = WepCommonData(21);
        break;
    default:
        data = no;
        break;
    }
    body->left_hand_no_old = body->left_hand_no;
    body->left_hand_no = no;

    cModelInfo* info = ModInfoMgr.create(data, WepCommonData(17));
    addModel(info);
    body->left_hand = info;
    body->left_hand_model = data;
}

void cPlKlauser::setFace(FACE_TYPE type)
{
}

void cPlKlauser::setHead(u32 no)
{
    if (no == 0 && body->field_0x24 != NULL) {
        deleteModelInfo(body->field_0x24);
        body->field_0x24 = NULL;

        cModelInfo* info = ModInfoMgr.create(WepCommonData(11), WepCommonData(7));
        if (info != NULL) {
            addModel(info);
        }
    }
}

void cPlKlauser::setHead(u32 model, u32 tex)
{
    if (body->field_0x24 != NULL) {
        deleteModelInfo(body->field_0x24);
        body->field_0x24 = NULL;

        cModelInfo* info = ModInfoMgr.create(model, tex);
        if (info != NULL) {
            addModel(info);
        }
    }
}

/* Shows or hides the weapon in his hand; some hang on the second model. */
static void Klauser_dispWeapon(cPlayer* pl, bool disp)
{
    switch (pG->field_0x7ee2) {
    case 13:
        break;
    default:
        pl->field_0x958->field_0x34->setDisp(1, disp);
        break;
    case 19:
    case 22:
    case 23:
    case 25:
    case 31:
    case 32:
        pl->field_0x958->field_0x38->setDisp(1, disp);
        break;
    }
}

/* He turns his arm into the blade, walks with it and strikes, or turns it back. */
static void Klauser_transform(cPlayer* pl)
{
    cPlKlauser* klauser = (cPlKlauser*)pl;

    switch (pl->r_no[2]) {
    case 0:
        pl->cModel::motionSet(WepCommonData(142), 5, 0, 1, 0);
        klauser->field_0xab0 = 10;
        STA_ON(STATUS_FLAG_68);
        klauser->field_0xab4 = -1;
        pl->neck->field_0x14 = 0;
        DmgMgr.set((DMG_TYPE)3, 30, &pl->pos, 1000.0f, 2000.0f);
        EffectEspDelete(0, 0x3f, pl, NULL);
        EffectEspgenDelete(0, 0x3f, pl);
        EffectEfmDelete(0, 0x3f, pl);
        EstSet(pl, 0xffffffff, NULL, NULL, 3, 10, 0, 0x3f, pl, NULL);
        SndCall(1, 81, &pl->pos, 0, 0, NULL);
        SndCall(1, 82, &pl->pos, 0, 0, NULL);
        pl->field_0x958->field_0x34->interrupt();
        Klauser_dispWeapon(pl, false);
        if (IsValidAdr(pl->body->knife)) {
            pl->body->knife->be_flag &= ~8;
        }
        pl->r_no[2] = 1;
    case 1:
        if (pl->motionMove()) {
            pl->r_no[2] = 10;
        }
        break;
    case 10:
        pl->cModel::motionSet(WepCommonData(143), 5, 0, 1, 0);
        pl->r_no[2] = 11;
        break;
    case 11:
        if (Key.on & 4) {
            pl->ang.y -= cPlayer::SPEED_WALK_TURN;
        }
        if (Key.on & 8) {
            pl->ang.y += cPlayer::SPEED_WALK_TURN;
        }
        pl->motionMove();
        if (Key.trg & 0x80) {
            pl->r_no[2] = 20;
        } else if (Key.trg & 0x40000200) {
            pl->r_no[2] = 30;
        }
        break;
    case 20:
        pl->cModel::motionSet(WepCommonData(144), 5, 0, 1, 0);
        pl->atari_info.setPriority(cAtariInfo::PRIORITY_2);
        pl->dmg_info.set(0, 0x80);
        EstSet(pl, 0xffffffff, NULL, NULL, 3, 11, 0, 0x3f, pl, NULL);
        SndCall(1, 53, &pl->pos, 0, 0, NULL);
        SndCall(1, 83, &pl->pos, 0, 0, NULL);
        pl->r_no[2] = 21;
    case 21:
        if (pl->motion.field_0xd4 <= 15.0f) {
            PlWepHitCheck2(NULL, &pl->pos, &pl->pos, 45, 0, 3000.0f);
        }
        if (MotionCheckCrossFrame(&pl->motion, 30.0f)) {
            klauser->field_0xab0 = 20;
            STA_OFF(STATUS_FLAG_68);
        }
        if (pl->motionMove()) {
            pl->dmg_info.clear();
            Klauser_dispWeapon(pl, true);
            pl->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            EffectEspDelete(0, 0x3f, pl, NULL);
            EffectEspgenDelete(0, 0x3f, pl);
            EffectEfmDelete(0, 0x3f, pl);
            klauser->field_0xab4 = 1350;
            pl->setRno(0, 0, 0, 0);
        }
        break;
    case 30:
        pl->cModel::motionSet(WepCommonData(141), 5, 0, 1, 0);
        klauser->field_0xab0 = 20;
        STA_OFF(STATUS_FLAG_68);
        klauser->field_0xab4 = 1;
        EffectEspDelete(0, 0x3f, pl, NULL);
        EffectEspgenDelete(0, 0x3f, pl);
        EffectEfmDelete(0, 0x3f, pl);
        Klauser_dispWeapon(pl, true);
        pl->r_no[2] = 31;
    case 31:
        if (pl->motionMove()) {
            pl->setRno(0, 0, 0, 0);
        }
        break;
    }
}

void Pl0aInit(cEm* em)
{
    new (em) cPlKlauser;
}

extern "C" void _prolog()
{
    PlInitFunc = Pl0aInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
