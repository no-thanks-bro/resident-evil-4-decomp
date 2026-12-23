#include "pl_ada.h"
#include "eff_sys.h"
#include "em_cloth.h"
#include "est.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "new.h"
#include "pen_cloth.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"
#include "sce_cable.h"
#include "shape.h"

static void setAda2Hair(cEm* em, CLOTH_INFO* info);
static void moveAda2Hair(cEm* em, CLOTH_INFO* info);
static void setAda2Holster(cEm* em, CLOTH_INFO* info);
static void moveAda2Holster(cEm* em, CLOTH_INFO* info);

static u8 ada2HairParts[14] = {
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77,
};

static u8 ada2HairParent[14] = {
    0xFF, 64, 0xFF, 66, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 72, 0xFF, 74, 0xFF, 76,
};

static u8 ada2HairChild[14] = {
    65, 0xFF, 67, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 73, 0xFF, 75, 0xFF, 77, 0xFF,
};

static u8 ada2HolsterParts[5] = {
    26, 31, 78, 79, 80,
};

static u8 ada2HolsterParent[5] = {
    0xFF, 0xFF, 0xFF, 78, 79,
};

static u8 ada2HolsterChild[5] = {
    0xFF, 0xFF, 79, 80, 0xFF,
};

static float ada2HolsterLimitAng[5] = {
    0.2f, 0.2f, 1.0f, 1.0f, 1.0f,
};

CLOTH_AT ada2HolsterAt[1] = {
    { 0, 17, 17, 1.0f, 170.0f, { 50.0f, -120.0f, 30.0f }, { 0.0f, 0.0f, 0.0f } },
};

static void setAda2Hair(cEm* em, CLOTH_INFO* info)
{
    info->num = 14;
    info->parts_no = ada2HairParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = ada2HairParent;
    info->child_no = ada2HairChild;
    info->wind_phase = adaHairWindS;
    info->wind_rate = adaHairWindR;
    info->limit_ang = adaHairMax;
    info->at = adaHairAt;
    info->at_num = 6;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_em = NULL;
    info->gravity = 15.0f;
    info->resist = 0.75f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.5f;
    info->flag = 0x302;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveAda2Hair(cEm* em, CLOTH_INFO* info)
{
    PenClothMove(em, info);
}

static void setAda2Holster(cEm* em, CLOTH_INFO* info)
{
    info->num = 5;
    info->parts_no = ada2HolsterParts;
    info->left = NULL;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = ada2HolsterParent;
    info->child_no = ada2HolsterChild;
    info->wind_phase = NULL;
    info->wind_rate = NULL;
    info->limit_ang = ada2HolsterLimitAng;
    info->at = ada2HolsterAt;
    info->at_num = 1;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_em = NULL;
    info->gravity = 15.0f;
    info->resist = 0.7f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 1.0f;
    info->move_rate = 0.3f;
    info->flag = 0x302;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveAda2Holster(cEm* em, CLOTH_INFO* info)
{
    PenClothMove(em, info);
}

void PlClothSetAda2(cEm* em, CLOTH_INFO*, CLOTH_INFO* holster, CLOTH_INFO* hair, u32)
{
    setAda2Hair(em, hair);
    setAda2Holster(em, holster);
}

void PlClothMoveAda2(cEm* em, CLOTH_INFO*, CLOTH_INFO* holster, CLOTH_INFO* hair)
{
    moveAda2Hair(em, hair);
    moveAda2Holster(em, holster);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~0x200000;
}

void PlClothSetAda3(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*, u32)
{
}

void PlClothMoveAda3(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*)
{
}

cPlAda::cPlAda()
{
    init0();
    setModel();
    weaponRelease();
    weaponLoad(pG->field_0x7ee2, pG->field_0x7ee3);
    weaponInit();
    init1();
    setMotion();
    WireSetMod(PlData(141), PlData(142));
    WireSetMot(WireIdEnum_0, PlData(147), PlData(143), PlData(148), PlData(144), PlData(149), PlData(145), PlData(150),
               PlData(146));
    WireSetMotInit();
    EspDataLoad(PlData(26), 3, ESP_DATALOAD_FLG_0);
    startUp();
    field_0x398 = &pl_fs_tbl;
}

void cPlAda::construct2()
{
    if (pG->field_0x7eeb == 1) {
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 0u, 0x59, 0x800, 0, NULL, NULL);
    } else if (pG->room_no == 0x508 || pG->room_no == 0x509 || pG->room_no == 0x50B) {
        EstSet(this, 0xFFFFFFFF, NULL, NULL, 3, 0xB, 0x800, 0, NULL, NULL);
    }
}

void cPlAda::setMotion()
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

void cPlAda::move()
{
    cPlayer::move();
}

void cPlAda::setModel()
{
    cModelInfo* info;

    modelInit(PlData(4), PlData(5));

    info = ModInfoMgr.create(PlData(6), PlData(7));
    addModel(info);
    body->field_0x24 = info;

    info = ModInfoMgr.create(PlData(8), PlData(7));
    addModel(info);
    body->face = info;
    body->face_model = PlData(8);

    info = ModInfoMgr.create(PlData(9), PlData(10));
    info->be_flag |= 0x40;
    addModel(info);
    body->field_0x28 = info;

    info = ModInfoMgr.create(PlData(14), PlData(5));
    addModel(info);
    body->knife = info;

    field_0x155 = 1;
    setFace(FACE_TYPE_0);
    setRightHand(0);
    setLeftHand(0);
}

/* 0 and 2 to 9 = the empty hand, 1 = the one that holds the weapon, 11 = the one with the wire gun, else the address of a model */
void cPlAda::setRightHand(u32 no)
{
    u32 model;

    if (body->right_hand) {
        deleteModelInfo(body->right_hand);
        body->right_hand = NULL;
        body->right_hand_model = 0;
    }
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
        model = PlData(17);
        break;
    case 1:
        model = body->wep_hand_model;
        break;
    case 11:
        model = PlData(25);
        break;
    default:
        model = no;
        break;
    }

    u32 tpl = pG->field_0x7eeb == 3 ? PlData(16) : PlData(5);
    cModelInfo* info = ModInfoMgr.create(model, tpl);
    if (info) {
        addModel(info);
        body->right_hand = info;
        body->right_hand_model = model;
    }
}

/* 0 to 8 = one of her own, 99 = the one before, else the address of a model */
void cPlAda::setLeftHand(u32 no)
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
        model = PlData(18);
        break;
    case 1:
        model = PlData(19);
        break;
    case 2:
        model = PlData(20);
        break;
    case 4:
        model = PlData(21);
        break;
    case 5:
        model = PlData(22);
        break;
    case 7:
        model = PlData(151);
        break;
    case 8:
        model = PlData(23);
        break;
    default:
        model = no;
        break;
    }
    body->left_hand_no_old = body->left_hand_no;
    body->left_hand_no = no;

    u32 tpl = pG->field_0x7eeb == 3 ? PlData(16) : PlData(5);
    cModelInfo* info = ModInfoMgr.create(model, tpl);
    addModel(info);
    body->left_hand = info;
    body->left_hand_model = model;
}

void cPlAda::setFace(FACE_TYPE type)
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

void cPlAda::setHead(u32 no)
{
    if (no == 0 && body->field_0x24) {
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

void cPlAda::setHead(u32 model, u32 tpl)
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

void cPlAda::initCloth()
{
    switch (pG->field_0x7eeb) {
    default:
        PlClothSetAda2(this, &adaRibbon, &adaDress, &adaHair, 0);
        break;
    case 1:
        PlClothSetAda3(this, &adaRibbon, &adaDress, &adaHair, 0);
        break;
    case 3:
        PlClothSetAda4(this, &adaRibbon, &adaDress, &adaHair, 0);
        break;
    }
}

void cPlAda::moveCloth()
{
    switch (pG->field_0x7eeb) {
    default:
        PlClothMoveAda2(this, &adaRibbon, &adaDress, &adaHair);
        break;
    case 1:
        PlClothMoveAda3(this, &adaRibbon, &adaDress, &adaHair);
        break;
    case 3:
        PlClothMoveAda4(this, &adaRibbon, &adaDress, &adaHair);
        break;
    }
}

void Pl02Init(cEm* em)
{
    new (em) cPlAda;
}

extern "C" void _prolog()
{
    PlInitFunc = Pl02Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
