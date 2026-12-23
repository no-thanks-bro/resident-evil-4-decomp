/* Krauser as the player, whose left arm turns into a blade for a while (module pl0a). */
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
    weaponLoad(pG->wep_no, pG->wep_type);
    weaponInit();
    init1();
    setMotion();
    startUp();
    field_0x9b0 = 0;
    parasite_motion.data = NULL;
    parasite_motion.seq_speed = 1.0f;
    parasite_step = 0;
    parasite_time = 1;
    STA_OFF(STATUS_FLAG_68);
    foot_shadow = &pl_fs_tbl;
}

void cPlKlauser::setMotion()
{
    mot_tbl[95] = WepCommonData(50);
    mot_tbl[96] = WepCommonData(51);
    mot_tbl[97] = WepCommonData(52);
    mot_tbl[98] = WepCommonData(53);
    mot_tbl[99] = WepCommonData(54);
    mot_tbl[100] = WepCommonData(55);
    mot_tbl[101] = WepCommonData(56);
    mot_tbl[102] = WepCommonData(57);
    mot_tbl[107] = WepCommonData(58);
    mot_tbl[108] = WepCommonData(59);
    mot_tbl[103] = WepCommonData(60);
    mot_tbl[104] = WepCommonData(61);
    mot_tbl[105] = WepCommonData(62);
    mot_tbl[106] = WepCommonData(63);
}

/* The arm glows again as soon as it can be used. */
void cPlKlauser::move()
{
    cPlayer::move();
    if (parasite_time > 0 && --parasite_time == 0) {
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
        if (parasite->color.a < 255 - speed) {
            parasite->color.a += speed;
        } else {
            parasite->color.a = 255;
        }
        if (arm->color.a > 128) {
            speed >>= 1;
        }
        if (arm->color.a > speed) {
            arm->color.a -= speed;
        } else {
            arm->color.a = 0;
        }
    } else {
        if (arm->color.a < 255 - speed) {
            arm->color.a += speed;
        } else {
            arm->color.a = 255;
        }
        if (parasite->color.a > 128) {
            speed >>= 1;
        }
        if (parasite->color.a > speed) {
            parasite->color.a -= speed;
        } else {
            parasite->color.a = 0;
        }
    }
    if (arm->color.a != 0) {
        arm->be_flag |= INFO_BE_TRANS;
    } else {
        arm->be_flag &= ~INFO_BE_TRANS;
    }
    if (parasite->color.a != 0) {
        parasite->be_flag |= INFO_BE_TRANS;
    } else {
        parasite->be_flag &= ~INFO_BE_TRANS;
    }
}

/* The motion of the blade itself. */
void cPlKlauser::parasiteMove()
{
    switch (parasite_step) {
    case 0:
    default:
        MotionSetCore(this, &parasite_motion, (void*)WepCommonData(153), NULL, 0, 4, 0);
        parasite_motion.hokan_count = 0;
        parasite_step = 1;
        break;
    case 1:
        break;
    case 10:
        MotionSetCore(this, &parasite_motion, (void*)WepCommonData(149), NULL, 0, 0, 0);
        parasite_motion.hokan_count = 0;
        parasite_step = 11;
    case 11:
        if (parasite_motion.end_state != 0) {
            MotionSetCore(this, &parasite_motion, (void*)WepCommonData(152), NULL, 0, 4, 0);
            parasite_motion.hokan_count = 0;
            parasite_step = 12;
        }
        break;
    case 12:
        break;
    case 20:
        MotionSetCore(this, &parasite_motion, (void*)WepCommonData(150), NULL, 0, 0, 0);
        parasite_motion.hokan_count = 0;
        parasite_step = 21;
    case 21:
        if (parasite_motion.end_state != 0) {
            parasite_step = 0;
        }
        break;
    }
    if (parasite_motion.data != NULL) {
        MotionMoveSub(this, &parasite_motion);
    }
}

/* Begins to turn the arm into the blade. */
int cPlKlauser::checkXbutton()
{
    if ((Key.trg & 0x200) && !STA_CK(STATUS_FLAG_68) && parasite_time == 0) {
        special_func = (s32)Klauser_transform;
        setRno(PL_R0_MOVE, PL_R1_SPECIAL, 0, 0);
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
    body->head = info;
    info = ModInfoMgr.create(WepCommonData(8), WepCommonData(9));
    arm = info;
    info->be_flag |= 0x20;
    addModel(info);
    info = ModInfoMgr.create(WepCommonData(10), WepCommonData(16));
    parasite = info;
    info->be_flag |= 0x20;
    info->be_flag &= ~INFO_BE_TRANS;
    info->color.a = 0;
    addModel(info);
    info = ModInfoMgr.create(WepCommonData(13), WepCommonData(9));
    addModel(info);
    body->knife = info;
    if (IsValidAdr(body->knife)) {
        body->knife->be_flag &= ~INFO_BE_TRANS;
    }
    info = ModInfoMgr.create(WepCommonData(14), WepCommonData(15));
    addModel(info);
    arrow = info;
    setArrowCase(false);
    color_scale = 1;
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
    if (no == 0 && body->head != NULL) {
        deleteModelInfo(body->head);
        body->head = NULL;

        cModelInfo* info = ModInfoMgr.create(WepCommonData(11), WepCommonData(7));
        if (info != NULL) {
            addModel(info);
        }
    }
}

void cPlKlauser::setHead(u32 model, u32 tex)
{
    if (body->head != NULL) {
        deleteModelInfo(body->head);
        body->head = NULL;

        cModelInfo* info = ModInfoMgr.create(model, tex);
        if (info != NULL) {
            addModel(info);
        }
    }
}

/* Shows or hides the weapon in his hand; some hang on the second model. */
static void Klauser_dispWeapon(cPlayer* pl, bool disp)
{
    switch (pG->wep_no) {
    case WEP_LAUNCHER:
        break;
    default:
        pl->wep->obj->setDisp(1, disp);
        break;
    case WEP_HAND_GRE:
    case WEP_GRE_FIRE:
    case WEP_GRE_LIGHT:
    case WEP_EGG:
    case WEP_EGG_BROWN:
    case WEP_EGG_GOLD:
        pl->wep->obj2->setDisp(1, disp);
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
        klauser->parasite_step = 10;
        STA_ON(STATUS_FLAG_68);
        klauser->parasite_time = -1;
        pl->neck->mot = 0;
        DmgMgr.set(DMG_TYPE_FALL, 30, &pl->pos, 1000.0f, 2000.0f);
        EffectEspDelete(0, 0x3f, pl, NULL);
        EffectEspgenDelete(0, 0x3f, pl);
        EffectEfmDelete(0, 0x3f, pl);
        EstSet(pl, 0xffffffff, NULL, NULL, 3, 10, 0, 0x3f, pl, NULL);
        SndCall(1, 81, &pl->pos, 0, 0, NULL);
        SndCall(1, 82, &pl->pos, 0, 0, NULL);
        pl->wep->obj->interrupt();
        Klauser_dispWeapon(pl, false);
        if (IsValidAdr(pl->body->knife)) {
            pl->body->knife->be_flag &= ~INFO_BE_TRANS;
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
        if (pl->motion.seq_frame <= 15.0f) {
            PlWepHitCheck2(NULL, &pl->pos, &pl->pos, WEP_KLAUSER_BLADE, 0, 3000.0f);
        }
        if (MotionCheckCrossFrame(&pl->motion, 30.0f)) {
            klauser->parasite_step = 20;
            STA_OFF(STATUS_FLAG_68);
        }
        if (pl->motionMove()) {
            pl->dmg_info.clear();
            Klauser_dispWeapon(pl, true);
            pl->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            EffectEspDelete(0, 0x3f, pl, NULL);
            EffectEspgenDelete(0, 0x3f, pl);
            EffectEfmDelete(0, 0x3f, pl);
            klauser->parasite_time = 1350;
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
        }
        break;
    case 30:
        pl->cModel::motionSet(WepCommonData(141), 5, 0, 1, 0);
        klauser->parasite_step = 20;
        STA_OFF(STATUS_FLAG_68);
        klauser->parasite_time = 1;
        EffectEspDelete(0, 0x3f, pl, NULL);
        EffectEspgenDelete(0, 0x3f, pl);
        EffectEfmDelete(0, 0x3f, pl);
        Klauser_dispWeapon(pl, true);
        pl->r_no[2] = 31;
    case 31:
        if (pl->motionMove()) {
            pl->setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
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
