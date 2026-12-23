#include "pl_wesker.h"
#include "eff_sys.h"
#include "em_cloth.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "new.h"
#include "pen_cloth.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"
#include "shape.h"

static void setWeskerJacket(cEm* em, CLOTH_INFO* info);
static void moveWeskerJacket(cEm* em, CLOTH_INFO* info);

static u8 weskerJacketParts[24] = {
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
    80, 81, 82, 83, 84, 85, 86, 87,
};

static u8 weskerJacketLeft[24] = {
    66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81,
    82, 83, 84, 85, 86, 87, 0xFF, 0xFF,
};

static u8 weskerJacketParent[24] = {
    0xFF, 64, 0xFF, 66, 0xFF, 68, 0xFF, 70, 0xFF, 72, 0xFF, 74, 0xFF, 76, 0xFF, 78,
    0xFF, 80, 0xFF, 82, 0xFF, 84, 0xFF, 86,
};

static u8 weskerJacketChild[24] = {
    65, 0xFF, 67, 0xFF, 69, 0xFF, 71, 0xFF, 73, 0xFF, 75, 0xFF, 77, 0xFF, 79, 0xFF,
    81, 0xFF, 83, 0xFF, 85, 0xFF, 87, 0xFF,
};

static float weskerJacketLimitAng[24] = {
    0.2f, 0.3f, 0.2f, 0.3f, 0.2f, 0.3f, 0.2f, 0.3f,
    0.2f, 0.3f, 0.2f, 0.3f, 0.2f, 0.3f, 0.2f, 0.3f,
    0.2f, 0.3f, 0.2f, 0.3f, 0.2f, 0.3f, 0.2f, 0.3f,
};

static float weskerJacketWindPhase[24] = {
    0.0f, 0.0f, 0.4f, 0.4f, 0.9f, 0.9f, 1.2f, 1.2f,
    1.5f, 1.5f, 1.7f, 1.7f, 1.9f, 1.9f, 2.1f, 2.1f,
    2.4f, 2.4f, 2.8f, 2.8f, 3.1f, 3.1f, -2.8f, -2.8f,
};

static float weskerJacketWindRate[24] = {
    0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f,
    0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f,
    0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f,
};

CLOTH_AT weskerJacketAt[6] = {
    { 0, 17, 17, 1.0f, 130.0f, { -30.0f, 0.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 17, 17, 1.0f, 130.0f, { 30.0f, 0.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 17, 18, 0.4f, 125.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 17, 22, 0.4f, 125.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 18, 18, 1.0f, 120.0f, { 30.0f, -50.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 22, 22, 1.0f, 120.0f, { -30.0f, -50.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

static CLOTH_INFO* weskerJacket;

static void setWeskerJacket(cEm* em, CLOTH_INFO* info)
{
    info->num = 24;
    info->parts_no = weskerJacketParts;
    info->left = weskerJacketLeft;
    info->right = NULL;
    info->left2 = NULL;
    info->right2 = NULL;
    info->parent_no = weskerJacketParent;
    info->child_no = weskerJacketChild;
    info->limit_ang = weskerJacketLimitAng;
    info->wind_phase = weskerJacketWindPhase;
    info->wind_rate = weskerJacketWindRate;
    info->at = weskerJacketAt;
    info->gravity_tbl = NULL;
    info->resist_tbl = NULL;
    info->at_num = 6;
    info->at_em = NULL;
    info->gravity = 25.0f;
    info->resist = 0.5f;
    info->repeat = 0;
    info->wind_ang = 0.0f;
    info->spring = 0.1f;
    info->move_rate = 0.5f;
    info->flag = 0x100;
    info->parts = NULL;
    PenClothSet(em, info, 100.0f);
}

static void moveWeskerJacket(cEm* em, CLOTH_INFO* info)
{
    PenClothMove3(em, info, false);
}

void PlClothSetWesker(cEm* em, CLOTH_INFO* jacket)
{
    setWeskerJacket(em, jacket);
}

void PlClothMoveWesker(cEm* em, CLOTH_INFO* jacket)
{
    moveWeskerJacket(em, jacket);
    em->be_flag &= ~0xC00000;
    em->be_flag &= ~0x200000;
}

cPlWesker::cPlWesker()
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
    foot_shadow = &pl_fs_tbl;
}

void cPlWesker::setMotion()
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

void cPlWesker::move()
{
    cPlayer::move();
}

void cPlWesker::setModel()
{
    cModelInfo* info;

    modelInit(PlData(4), PlData(5));
    addModel(ModInfoMgr.create(PlData(10), PlData(5)));

    info = ModInfoMgr.create(PlData(8), PlData(7));
    addModel(info);
    body->face = info;
    body->face_model = PlData(8);

    info = ModInfoMgr.create(PlData(6), PlData(7));
    addModel(info);
    body->field_0x24 = info;

    color_scale = 1;
    setFace(FACE_TYPE_0);
    setRightHand(0);
    setLeftHand(0);
}

/* 0 = the empty hand, 1 = the one that holds the weapon, else the address of a model */
void cPlWesker::setRightHand(u32 no)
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

/* 0, 2 and 4 = one of his own, 99 = the one before, else the address of a model */
void cPlWesker::setLeftHand(u32 no)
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
    case 2:
        model = PlData(22);
        break;
    case 4:
        model = PlData(24);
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

void cPlWesker::setFace(FACE_TYPE type)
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

void cPlWesker::setHead(u32 no)
{
    if (no == 0 && body->face) {
        deleteModelInfo(body->face);
        body->face = NULL;
        deleteModelInfo(body->field_0x24);
        body->field_0x24 = NULL;

        cModelInfo* info = ModInfoMgr.create(PlData(11), PlData(7));
        if (info) {
            addModel(info);
        }
    }
}

void cPlWesker::setHead(u32 model, u32 tpl)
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

void cPlWesker::initCloth()
{
    weskerJacket = (CLOTH_INFO*)mem_alloc(sizeof(CLOTH_INFO), NULL, 0, true, 13, 16);
    if (weskerJacket) {
        PlClothSetWesker(this, weskerJacket);
    }
}

void cPlWesker::moveCloth()
{
    if (weskerJacket) {
        PlClothMoveWesker(this, weskerJacket);
    }
}

void Pl0dInit(cEm* em)
{
    new (em) cPlWesker;
}

extern "C" void _prolog()
{
    PlInitFunc = Pl0dInit;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
