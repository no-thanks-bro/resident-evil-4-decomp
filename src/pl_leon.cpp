#include "pl_leon.h"
#include "eff_sys.h"
#include "est.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "new.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "ps2snd.h"
#include "shape.h"

cPlLeon::cPlLeon()
{
    init0();
    setModel();
    weaponRelease();
    weaponLoad(pG->field_0x7ee2, pG->field_0x7ee3);
    weaponInit();
    init1();
    setMotion();
    EspDataLoad(PlData(26), 3, ESP_DATALOAD_FLG_0);
    startUp();
    field_0x398 = &pl_fs_tbl;
}

void cPlLeon::setMotion()
{
    field_0x528[95] = PlData(50);
    field_0x528[96] = PlData(51);
    field_0x528[97] = PlData(52);
    field_0x528[98] = PlData(53);
    field_0x528[99] = PlData(54);
    field_0x528[100] = PlData(55);
    field_0x528[101] = PlData(56);
    field_0x528[102] = PlData(57);
    field_0x528[107] = PlData(58);
    field_0x528[108] = PlData(59);
    field_0x528[103] = PlData(60);
    field_0x528[104] = PlData(61);
    field_0x528[105] = PlData(62);
    field_0x528[106] = PlData(63);
}

void cPlLeon::move()
{
    cPlayer::move();
}

void cPlLeon::setModel()
{
    cModelInfo* info;

    modelInit(PlData(4), PlData(5));
    switch (pG->field_0x7eeb) {
    case 0:
    case 1:
    case 2:
    case 3:
        addModel(ModInfoMgr.create(PlData(10), PlData(5)));
        break;
    }

    info = ModInfoMgr.create(PlData(13), PlData(5));
    addModel(info);
    body->field_0x2c = info;
    if (IsValidAdr(body->field_0x2c)) {
        body->field_0x2c->be_flag &= ~8;
    }

    info = ModInfoMgr.create(PlData(8), PlData(7));
    addModel(info);
    body->face = info;
    body->face_model = PlData(8);

    info = ModInfoMgr.create(PlData(6), PlData(7));
    addModel(info);
    body->field_0x24 = info;

    info = ModInfoMgr.create(PlData(9), PlData(7));
    addModel(info);
    info->be_flag |= 0x40;
    body->field_0x28 = info;

    if (pG->field_0x7eeb == 1 || pG->field_0x7eeb == 2 || pG->field_0x7eeb == 3) {
        addModel(ModInfoMgr.create(PlData(16), PlData(5)));
    }
    if (SCF_CK(SCENARIO_FLAG_3A)) {
        setWound();
    }
    field_0x155 = 1;
    setFace(FACE_TYPE_0);
    setRightHand(0);
    setLeftHand(1);
}

void cPlLeon::setWound()
{
    addModel(ModInfoMgr.create(PlData(14), PlData(15)));
}

/* 0 = the empty hand, 1 = the one that holds the weapon, 11 = as it is, else the address of a model */
void cPlLeon::setRightHand(u32 no)
{
    u32 model;

    if (no == 11) {
        return;
    }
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

/* 0 to 5 = one of his own, 99 = the one before, else the address of a model */
void cPlLeon::setLeftHand(u32 no)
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
        model = PlData(21);
        break;
    case 2:
        model = PlData(22);
        break;
    case 3:
        model = PlData(23);
        break;
    case 4:
        model = PlData(24);
        break;
    case 5:
        model = PlData(25);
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

void cPlLeon::setFace(FACE_TYPE type)
{
    u32 shape = 0;

    if (body->face == NULL) {
        return;
    }
    switch (type) {
    case FACE_TYPE_0:
    default:
        ShapeEnd(body->face);
        break;
    case FACE_TYPE_1:
        shape = PlData(98);
        break;
    case FACE_TYPE_2:
        shape = PlData(99);
        break;
    }
    if (type != FACE_TYPE_0) {
        ShapeSet(body->face, 0, shape, 2);
    }
}

void cPlLeon::setHead(u32 no)
{
    if (no == 0 && body->face) {
        deleteModelInfo(body->face);
        body->face = NULL;
        deleteModelInfo(body->field_0x24);
        body->field_0x24 = NULL;
        deleteModelInfo(body->field_0x28);
        body->field_0x28 = NULL;

        cModelInfo* info = ModInfoMgr.create(PlData(11), PlData(7));
        if (info) {
            addModel(info);
        }
    }
}

void cPlLeon::setHead(u32 model, u32 tpl)
{
    if (body->face) {
        deleteModelInfo(body->face);
        body->face = NULL;
        deleteModelInfo(body->field_0x24);
        body->field_0x24 = NULL;
        deleteModelInfo(body->field_0x28);
        body->field_0x28 = NULL;

        cModelInfo* info = ModInfoMgr.create(model, tpl);
        if (info) {
            addModel(info);
        }
    }
}

/* Calls the partner, or lets her wait. */
int cPlLeon::checkXbutton()
{
    if (call_time) {
        call_time--;
    }
    if (pSUB == NULL || pSUB->id != 3) {
        return 0;
    }
    STA_ON(STATUS_FLAG_3D);
    if (call_time) {
        return 0;
    }
    if (!SubCharCheckCtrl() || !(Key.trg & 0x200)) {
        return 0;
    }
    if (SubCharGetStatus() & 0x40000000) {
        SndCall(1, 0x37, &parts->world, 0, 0, NULL);
        SubCharCtrl(SCC_MODE_1, 0);
    } else {
        SndCall(1, 0x36, &parts->world, 0, 0, NULL);
        SubCharCtrl(SCC_MODE_0, 0);
    }
    call_time = 8;
    STA_ON(STATUS_FLAG_08);
    return 1;
}

void cPlLeon::construct2()
{
    switch (pG->room_no) {
    case 0x10C:
    case 0x10F:
    case 0x111:
    case 0x112:
    case 0x113:
    case 0x118:
    case 0x11A:
    case 0x11B:
    case 0x11C:
    case 0x11D:
    case 0x20E:
    case 0x229:
    case 0x325:
    case 0x326:
        if (pG->field_0x7eeb != 4) {
            EstSet(this, 0xFFFFFFFF, NULL, NULL, 3, 0x2A, 0x800, 0, NULL, NULL);
        }
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 3, 0x2B, 0x800, 0, NULL, NULL);
        break;
    }
}
