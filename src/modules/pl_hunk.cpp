#include "pl_hunk.h"
#include "eff_sys.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "new.h"
#include "pl_class.h"
#include "player.h"

cPlHunk::cPlHunk()
{
    init0();
    setModel();
    weaponRelease();
    weaponLoad(pG->wep_no, pG->wep_type);
    weaponInit();
    init1();
    setMotion();
    EspDataLoad(PlData(26), 3, ESP_DATALOAD_FLG_0);
    startUp();
    foot_shadow = &pl_fs_tbl;
}

void cPlHunk::setMotion()
{
    mot_tbl[95] = PlData(50);
    mot_tbl[96] = PlData(51);
    mot_tbl[97] = PlData(52);
    mot_tbl[98] = PlData(53);
    mot_tbl[99] = PlData(54);
    mot_tbl[100] = PlData(55);
    mot_tbl[101] = PlData(56);
    mot_tbl[102] = PlData(57);
    mot_tbl[107] = PlData(58);
    mot_tbl[108] = PlData(59);
    mot_tbl[103] = PlData(60);
    mot_tbl[104] = PlData(61);
    mot_tbl[105] = PlData(62);
    mot_tbl[106] = PlData(63);
}

void cPlHunk::move()
{
    cPlayer::move();
}

void cPlHunk::setModel()
{
    cModelInfo* info;

    modelInit(PlData(4), PlData(5));

    info = ModInfoMgr.create(PlData(6), PlData(7));
    if (info) {
        addModel(info);
        body->field_0x24 = info;
    }

    info = ModInfoMgr.create(PlData(18), PlData(17));
    if (info) {
        addModel(info);
        body->right_hand = info;
    }

    info = ModInfoMgr.create(PlData(20), PlData(17));
    if (info) {
        addModel(info);
        body->left_hand = info;
    }

    color_scale = 1;
    setFace(FACE_TYPE_0);
    setRightHand(0);
    setLeftHand(1);
}

/* 0 = the empty hand, 1 = the one that holds the weapon, else the address of a model */
void cPlHunk::setRightHand(u32 no)
{
    u32 model;

    if (body->right_hand) {
        deleteModelInfo(body->right_hand);
        body->right_hand = NULL;
        body->right_hand_model = 0;
    }
    switch (no) {
    case 0:
        model = PlData(18);
        break;
    case 1:
        model = body->wep_hand_model;
        break;
    default:
        model = no;
        break;
    }

    cModelInfo* info = ModInfoMgr.create(model, PlData(17));
    if (info) {
        addModel(info);
        body->right_hand = info;
        body->right_hand_model = model;
    }
}

/* 0, 1 and 3 = one of his own, 99 = the one before, else the address of a model */
void cPlHunk::setLeftHand(u32 no)
{
    u32 model;

    if (body->left_hand) {
        deleteModelInfo(body->left_hand);
        body->left_hand = NULL;
        body->left_hand_model = 0;
    }
    if (no == 99) {
        no = body->left_hand_no_old;
    }
    switch (no) {
    case 0:
        model = PlData(20);
        break;
    case 1:
    case 3:
        model = PlData(21);
        break;
    default:
        model = no;
        break;
    }
    body->left_hand_no_old = body->left_hand_no;
    body->left_hand_no = no;

    cModelInfo* info = ModInfoMgr.create(model, PlData(17));
    addModel(info);
    body->left_hand = info;
    body->left_hand_model = model;
}

void cPlHunk::setFace(FACE_TYPE)
{
}

void cPlHunk::setHead(u32 no)
{
    if (no == 0 && body->field_0x24) {
        deleteModelInfo(body->field_0x24);
        body->field_0x24 = NULL;

        cModelInfo* info = ModInfoMgr.create(PlData(11), PlData(7));
        if (info) {
            addModel(info);
        }
    }
}

void cPlHunk::setHead(u32 model, u32 tpl)
{
    if (body->field_0x24) {
        deleteModelInfo(body->field_0x24);
        body->field_0x24 = NULL;

        cModelInfo* info = ModInfoMgr.create(model, tpl);
        if (info) {
            addModel(info);
        }
    }
}

void Pl06Init(cEm* em)
{
    new (em) cPlHunk;
}

extern "C" void _prolog()
{
    PlInitFunc = Pl06Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
