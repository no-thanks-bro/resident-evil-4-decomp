#include "pl_ashley.h"
#include "eff_sys.h"
#include "foot_shadow.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "read.h"
#include "sub.h"
#include "vu0math.h"

static void setMotionAshley(cPlayer* pl);

cPlAshley::cPlAshley()
{
    init0();
    setModel();
    matUpdate();
    bust_pos[0] = getPartsPtr(29)->pos;
    bust_pos[1] = getPartsPtr(30)->pos;
    bust_pos[2] = getPartsPtr(26)->pos;
    setMotionAshley(this);
    ReleaseWepData();
    init1();
    EspDataLoad(PlData(26), 3, ESP_DATALOAD_FLG_0);
    startUp();
    field_0x398 = &pl_fs_tbl;
}

void cPlAshley::move()
{
    cPlayer::move();
    moveBust();
}

void cPlAshley::moveMatCalcBefore()
{
}

void cPlAshley::setModel()
{
    modelInit(PlData(4), PlData(5));

    cModelInfo* info = ModInfoMgr.create(PlData(8), PlData(11));
    info->be_flag |= 0x40;
    addModel(info);
    field_0x155 = 1;
    setFace(FACE_TYPE_0);
    setRightHand(0);
    setLeftHand(0);
}

/* In the room with the suit of armour she moves in another way. */
static void setMotionAshley(cPlayer* pl)
{
    for (u32 i = 0; i < 109; i++) {
        pl->field_0x528[i] = 0;
    }
    if (pG->room_no == 0x20E) {
        pl->field_0x528[0] = PlData(128);
        pl->field_0x528[2] = PlData(129);
        pl->field_0x528[3] = PlData(154);
        pl->field_0x528[6] = PlData(131);
        pl->field_0x528[7] = PlData(156);
        pl->field_0x528[8] = PlData(130);
        pl->field_0x528[9] = PlData(155);
        pl->field_0x528[11] = PlData(132);
        pl->field_0x528[12] = PlData(157);
        pl->field_0x528[13] = PlData(134);
        pl->field_0x528[14] = PlData(159);
        pl->field_0x528[15] = PlData(133);
        pl->field_0x528[16] = PlData(158);
        pl->field_0x528[63] = PlData(142);
        pl->field_0x528[64] = PlData(143);
        pl->field_0x528[57] = PlData(144);
        pl->field_0x528[58] = PlData(145);
        pl->field_0x528[65] = PlData(146);
        pl->field_0x528[66] = PlData(147);
        pl->field_0x528[95] = PlData(135);
        pl->field_0x528[96] = PlData(160);
        pl->field_0x528[97] = PlData(136);
        pl->field_0x528[98] = PlData(161);
        pl->field_0x528[99] = PlData(137);
        pl->field_0x528[100] = PlData(162);
        pl->field_0x528[101] = PlData(138);
        pl->field_0x528[102] = PlData(163);
        pl->field_0x528[107] = PlData(139);
        pl->field_0x528[108] = PlData(164);
        pl->field_0x528[103] = PlData(141);
        pl->field_0x528[104] = PlData(166);
        pl->field_0x528[105] = PlData(140);
        pl->field_0x528[106] = PlData(165);
    } else {
        pl->field_0x528[0] = PlData(106);
        pl->field_0x528[2] = PlData(107);
        pl->field_0x528[3] = PlData(108);
        pl->field_0x528[6] = PlData(111);
        pl->field_0x528[7] = PlData(112);
        pl->field_0x528[8] = PlData(109);
        pl->field_0x528[9] = PlData(110);
        pl->field_0x528[11] = PlData(113);
        pl->field_0x528[12] = PlData(114);
        pl->field_0x528[13] = PlData(115);
        pl->field_0x528[14] = PlData(120);
        pl->field_0x528[15] = PlData(116);
        pl->field_0x528[16] = PlData(121);
        pl->field_0x528[63] = PlData(122);
        pl->field_0x528[64] = PlData(123);
        pl->field_0x528[57] = PlData(124);
        pl->field_0x528[58] = PlData(125);
        pl->field_0x528[65] = PlData(126);
        pl->field_0x528[66] = PlData(127);
        pl->field_0x528[95] = PlData(50);
        pl->field_0x528[96] = PlData(51);
        pl->field_0x528[97] = PlData(52);
        pl->field_0x528[98] = PlData(53);
        pl->field_0x528[99] = PlData(54);
        pl->field_0x528[100] = PlData(55);
        pl->field_0x528[101] = PlData(56);
        pl->field_0x528[102] = PlData(57);
        pl->field_0x528[107] = PlData(58);
        pl->field_0x528[108] = PlData(59);
        pl->field_0x528[103] = PlData(60);
        pl->field_0x528[104] = PlData(61);
        pl->field_0x528[105] = PlData(62);
        pl->field_0x528[106] = PlData(63);
    }
}

void cPlAshley::setRightHand(u32 no)
{
    u32 model;
    u32 tpl;

    if (body->right_hand) {
        deleteModelInfo(body->right_hand);
        ModInfoMgr.destroy(body->right_hand);
        body->right_hand = NULL;
        body->right_hand_model = 0;
    }
    switch (no) {
    case 0:
    default:
        if (pG->room_no == 0x20E) {
            model = PlData(168);
            tpl = PlData(169);
        } else {
            model = PlData(17);
            tpl = PlData(167);
        }
        break;
    case 1:
        model = body->wep_hand_model;
        tpl = PlData(167);
        break;
    }

    cModelInfo* info = ModInfoMgr.create(model, tpl);
    if (info) {
        addModel(info);
        body->right_hand = info;
        body->right_hand_model = model;
    }
}

void cPlAshley::setLeftHand(u32 no)
{
    u32 model;

    if (body->left_hand) {
        deleteModelInfo(body->left_hand);
        ModInfoMgr.destroy(body->left_hand);
        body->left_hand = NULL;
        body->left_hand_model = 0;
    }
    if (no == 99) {
        no = body->left_hand_no_old;
    }
    switch (no) {
    case 0:
    default:
        model = PlData(20);
        break;
    case 1:
        model = PlData(21);
        break;
    }
    body->left_hand_no_old = body->left_hand_no;
    body->left_hand_no = no;

    cModelInfo* info = ModInfoMgr.create(model, PlData(167));
    addModel(info);
    body->left_hand = info;
    body->left_hand_model = model;
}

void cPlAshley::setFace(FACE_TYPE)
{
}

void cPlAshley::moveBust()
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
