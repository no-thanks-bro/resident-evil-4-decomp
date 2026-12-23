#include "new.h"
#include "pl_class.h"
#include "angle.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "cdataswap.h"
#include "dmg.h"
#include "em.h"
#include "em_atck.h"
#include "em_cloth.h"
#include "em_window.h"
#include "espgen43.h"
#include "global.h"
#include "include_asm.h"
#include "light.h"
#include "motion.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_klauser.h"
#include "pl_push.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "rnd.h"
#include "sce_sys.h"
#include "sub.h"
#include "vu0math.h"

extern Vec PlFancePos;
extern s32 PlFanceFlag;
/* The angle he turns in a frame. */
const float cPlayer::SPEED_WALK_TURN = 2.4f * DEG_TO_RAD;
const float cPlayer::SPEED_RUN_TURN = 2.4f * DEG_TO_RAD;

/* For each weapon and level: the frames a reload takes, */
const float PlReloadSpeedTbl[49][3] = {
    { 1.0f, 1.0f, 1.0f }, /* 0 */
    { 51.0f, 44.0f, 25.0f }, /* 1 */
    { 52.0f, 44.0f, 26.0f }, /* 2 */
    { 71.0f, 66.0f, 50.0f }, /* 3 */
    { 51.0f, 44.0f, 25.0f }, /* 4 */
    { 110.0f, 90.0f, 70.0f }, /* 5 */
    { 55.0f, 46.0f, 28.0f }, /* 6 */
    { 91.0f, 73.0f, 50.0f }, /* 7 */
    { 90.0f, 72.0f, 50.0f }, /* 8 */
    { 120.0f, 97.0f, 70.0f }, /* 9 */
    { 70.0f, 57.0f, 40.0f }, /* 10 */
    { 71.0f, 58.0f, 35.0f }, /* 11 */
    { 85.0f, 69.0f, 49.0f }, /* 12 */
    { 1.0f, 1.0f, 1.0f }, /* 13 */
    { 103.0f, 77.0f, 77.0f }, /* 14 */
    { 110.0f, 86.0f, 55.0f }, /* 15 */
    { 1.0f, 1.0f, 1.0f }, /* 16 */
    { 52.0f, 44.0f, 26.0f }, /* 17 */
    { 1.0f, 1.0f, 1.0f }, /* 18 */
    { 1.0f, 1.0f, 1.0f }, /* 19 */
    { 1.0f, 1.0f, 1.0f }, /* 20 */
    { 1.0f, 1.0f, 1.0f }, /* 21 */
    { 1.0f, 1.0f, 1.0f }, /* 22 */
    { 1.0f, 1.0f, 1.0f }, /* 23 */
    { 1.0f, 1.0f, 1.0f }, /* 24 */
    { 1.0f, 1.0f, 1.0f }, /* 25 */
    { 1.0f, 1.0f, 1.0f }, /* 26 */
    { 1.0f, 1.0f, 1.0f }, /* 27 */
    { 1.0f, 1.0f, 1.0f }, /* 28 */
    { 1.0f, 1.0f, 1.0f }, /* 29 */
    { 1.0f, 1.0f, 1.0f }, /* 30 */
    { 1.0f, 1.0f, 1.0f }, /* 31 */
    { 1.0f, 1.0f, 1.0f }, /* 32 */
    { 91.0f, 73.0f, 50.0f }, /* 33 */
    { 1.0f, 1.0f, 1.0f }, /* 34 */
    { 1.0f, 1.0f, 1.0f }, /* 35 */
    { 1.0f, 1.0f, 1.0f }, /* 36 */
    { 1.0f, 1.0f, 1.0f }, /* 37 */
    { 51.0f, 44.0f, 25.0f }, /* 38 */
    { 71.0f, 58.0f, 35.0f }, /* 39 */
    { 71.0f, 58.0f, 35.0f }, /* 40 */
    { 1.0f, 1.0f, 1.0f }, /* 41 */
    { 1.0f, 1.0f, 1.0f }, /* 42 */
    { 52.0f, 44.0f, 26.0f }, /* 43 */
    { 110.0f, 86.0f, 55.0f }, /* 44 */
    { 1.0f, 1.0f, 1.0f }, /* 45 */
    { 1.0f, 1.0f, 1.0f }, /* 46 */
    { 1.0f, 1.0f, 1.0f }, /* 47 */
    { 60.0f, 60.0f, 60.0f }, /* 48 */
};

/* the frame when a reload can be left, */
const float PlReloadEndTbl[49][3] = {
    { 1.0f, 1.0f, 1.0f }, /* 0 */
    { 36.0f, 32.0f, 18.0f }, /* 1 */
    { 36.0f, 32.0f, 18.0f }, /* 2 */
    { 60.0f, 55.0f, 44.0f }, /* 3 */
    { 38.0f, 32.0f, 19.0f }, /* 4 */
    { 97.0f, 79.0f, 58.0f }, /* 5 */
    { 46.0f, 40.0f, 25.0f }, /* 6 */
    { 73.0f, 64.0f, 44.0f }, /* 7 */
    { 70.0f, 60.0f, 47.0f }, /* 8 */
    { 108.0f, 90.0f, 62.0f }, /* 9 */
    { 57.0f, 46.0f, 32.0f }, /* 10 */
    { 60.0f, 50.0f, 30.0f }, /* 11 */
    { 70.0f, 63.0f, 46.0f }, /* 12 */
    { 1.0f, 1.0f, 1.0f }, /* 13 */
    { 100.0f, 75.0f, 75.0f }, /* 14 */
    { 96.0f, 80.0f, 52.0f }, /* 15 */
    { 1.0f, 1.0f, 1.0f }, /* 16 */
    { 38.0f, 32.0f, 22.0f }, /* 17 */
    { 1.0f, 1.0f, 1.0f }, /* 18 */
    { 1.0f, 1.0f, 1.0f }, /* 19 */
    { 1.0f, 1.0f, 1.0f }, /* 20 */
    { 1.0f, 1.0f, 1.0f }, /* 21 */
    { 1.0f, 1.0f, 1.0f }, /* 22 */
    { 1.0f, 1.0f, 1.0f }, /* 23 */
    { 1.0f, 1.0f, 1.0f }, /* 24 */
    { 1.0f, 1.0f, 1.0f }, /* 25 */
    { 1.0f, 1.0f, 1.0f }, /* 26 */
    { 1.0f, 1.0f, 1.0f }, /* 27 */
    { 1.0f, 1.0f, 1.0f }, /* 28 */
    { 1.0f, 1.0f, 1.0f }, /* 29 */
    { 1.0f, 1.0f, 1.0f }, /* 30 */
    { 1.0f, 1.0f, 1.0f }, /* 31 */
    { 1.0f, 1.0f, 1.0f }, /* 32 */
    { 73.0f, 64.0f, 44.0f }, /* 33 */
    { 1.0f, 1.0f, 1.0f }, /* 34 */
    { 1.0f, 1.0f, 1.0f }, /* 35 */
    { 1.0f, 1.0f, 1.0f }, /* 36 */
    { 1.0f, 1.0f, 1.0f }, /* 37 */
    { 36.0f, 32.0f, 18.0f }, /* 38 */
    { 70.0f, 58.0f, 35.0f }, /* 39 */
    { 120.0f, 98.0f, 70.0f }, /* 40 */
    { 1.0f, 1.0f, 1.0f }, /* 41 */
    { 1.0f, 1.0f, 1.0f }, /* 42 */
    { 36.0f, 32.0f, 18.0f }, /* 43 */
    { 36.0f, 32.0f, 18.0f }, /* 44 */
    { 1.0f, 1.0f, 1.0f }, /* 45 */
    { 1.0f, 1.0f, 1.0f }, /* 46 */
    { 1.0f, 1.0f, 1.0f }, /* 47 */
    { 51.0f, 51.0f, 51.0f }, /* 48 */
};

/* and the frame when the weapon can shoot again. */
const float PlShotFrameTbl[49][5] = {
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 0 */
    { 14.0f, 12.0f, 10.0f, 10.0f, 10.0f }, /* 1 */
    { 14.0f, 12.0f, 10.0f, 10.0f, 10.0f }, /* 2 */
    { 16.0f, 14.0f, 12.0f, 12.0f, 12.0f }, /* 3 */
    { 14.0f, 12.0f, 8.0f, 6.0f, 6.0f }, /* 4 */
    { 21.0f, 21.0f, 21.0f, 21.0f, 21.0f }, /* 5 */
    { 21.0f, 21.0f, 21.0f, 21.0f, 21.0f }, /* 6 */
    { 46.0f, 46.0f, 46.0f, 46.0f, 46.0f }, /* 7 */
    { 33.0f, 33.0f, 33.0f, 33.0f, 33.0f }, /* 8 */
    { 82.0f, 82.0f, 82.0f, 82.0f, 82.0f }, /* 9 */
    { 55.0f, 24.0f, 24.0f, 24.0f, 24.0f }, /* 10 */
    { 3.0f, 3.0f, 3.0f, 3.0f, 3.0f }, /* 11 */
    { 3.0f, 3.0f, 3.0f, 3.0f, 3.0f }, /* 12 */
    { 72.0f, 72.0f, 72.0f, 72.0f, 72.0f }, /* 13 */
    { 40.0f, 40.0f, 40.0f, 40.0f, 40.0f }, /* 14 */
    { 35.0f, 35.0f, 35.0f, 35.0f, 35.0f }, /* 15 */
    { 31.0f, 31.0f, 31.0f, 31.0f, 31.0f }, /* 16 */
    { 14.0f, 12.0f, 10.0f, 10.0f, 10.0f }, /* 17 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 18 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 19 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 20 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 21 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 22 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 23 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 24 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 25 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 26 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 27 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 28 */
    { 20.0f, 20.0f, 20.0f, 20.0f, 20.0f }, /* 29 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 30 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 31 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 32 */
    { 46.0f, 46.0f, 46.0f, 46.0f, 46.0f }, /* 33 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 34 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 35 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 36 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 37 */
    { 14.0f, 12.0f, 10.0f, 10.0f, 10.0f }, /* 38 */
    { 3.0f, 3.0f, 3.0f, 3.0f, 3.0f }, /* 39 */
    { 20.0f, 20.0f, 20.0f, 20.0f, 20.0f }, /* 40 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 41 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 42 */
    { 16.0f, 16.0f, 16.0f, 16.0f, 16.0f }, /* 43 */
    { 16.0f, 16.0f, 16.0f, 16.0f, 16.0f }, /* 44 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 45 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 46 */
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }, /* 47 */
    { 73.0f, 73.0f, 73.0f, 73.0f, 73.0f }, /* 48 */
};

/* The parts of the clothes that swing */
CLOTH_INFO leonHair;
CLOTH_INFO leonJacket;
CLOTH_INFO leonHolster;
CLOTH_INFO girlHair;
CLOTH_INFO girlSkirt;
CLOTH_INFO girlSweater;
CLOTH_INFO adaDress;
CLOTH_INFO adaHair;
CLOTH_INFO adaRibbon;

/* 1 = he reloads without aiming */
s32 PlReloadDirect = 0;

static u32 stepCheck(cPlayer* pl);

cPlBody::cPlBody(cModel* model)
{
    field_0x38 = model;
    face_model = 0;
    right_hand_model = 0;
    left_hand_model = 0;
    wep_hand_model = 0;
    face = NULL;
    field_0x14 = 0;
    field_0x18 = 0;
    right_hand = NULL;
    left_hand = NULL;
    field_0x3c = 0.0f;
}

void cPlBody::move()
{
    waistMove();
}

void cPlBody::waistSet(float ang)
{
    field_0x3c = ang;
}

/* Turns the upper body: half of the angle in each of two parts, and the hips back again. */
void cPlBody::waistMove()
{
    float ang = field_0x3c * 0.5f;
    cParts* parts = field_0x38->getPartsPtr(1);

    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    parts = field_0x38->getPartsPtr(2);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = ang;
    parts->field_0x1b0.z = 0.0f;
    parts = field_0x38->getPartsPtr(3);
    parts->field_0x114 |= 0x40000000;
    parts->field_0x1b0.x = 0.0f;
    parts->field_0x1b0.y = -field_0x3c;
    parts->field_0x1b0.z = 0.0f;
}

/* Two data of the same kind for the shape of the face: in 256 frames from the first shape into the second. */
void cPlBody::makeSpaeData()
{
    for (u32 i = 0; i < 2; i++) {
        PL_SHAPE_DATA* data = &shape[i];

        data->id = 0x101;
        data->track_num = 2;
        data->track[0].key = 0x18;
        data->track[0].no = 0;
        data->track[0].key_num = 2;
        data->track[1].key = 0x38;
        data->track[1].no = 1;
        data->track[1].key_num = 2;
        data->key[0][0].frame = 0;
        data->key[0][0].ratio = 1.0f;
        data->key[0][0].field_0x08 = 0;
        data->key[0][0].field_0x0c = 0;
        data->key[0][1].frame = 0x100;
        data->key[0][1].ratio = 0.0f;
        data->key[0][1].field_0x08 = 0;
        data->key[0][1].field_0x0c = 0;
        data->key[1][0].frame = 0;
        data->key[1][0].ratio = 0.0f;
        data->key[1][0].field_0x08 = 0;
        data->key[1][0].field_0x0c = 0;
        data->key[1][1].frame = 0x100;
        data->key[1][1].ratio = 1.0f;
        data->key[1][1].field_0x08 = 0;
        data->key[1][1].field_0x0c = 0;
    }
}

void cPlBody::initWepHand(u32 model)
{
    wep_hand_model = model;
}

/* Looks for a wall in front of him; its attribute, normal and place stay in the player. */
static int wallCheck(cPlayer* pl)
{
    Vec start = { 0.0f, 400.0f, 0.0f };
    pl->field_0x950 = 0;
    PSVECAdd(&start, &pl->pos, &start);
    Vec end = { 0.0f, 400.0f, 1000.0f };
    Vec cross;
    Vec norm;
    Vec front;
    Vec ang;
    Vec left;
    Vec left_end;
    int attr;

    PSMTXMultVec(pl->field_0x10, &end, &end);
    if (!SatMgr.hitCheck(start, end, NULL, &norm, 0, 0)) {
        return 0;
    }
    PSVECScale(&norm, &end, -1000.0f);
    PSVECAdd(&end, &start, &end);
    attr = SatMgr.hitCheck(start, end, &cross, &norm, 0, 0);
    if (!attr) {
        return 0;
    }
    PSVECScale(&norm, &front, -1000.0f);
    pl->field_0x4f0 = Vu0Atan2f(-norm.x, -norm.z);
    ang.x = 0.0f;
    ang.y = pl->field_0x4f0;
    ang.z = 0.0f;
    start.x = 350.0f;
    start.y = 300.0f;
    start.z = 0.0f;
    RotVector(&start, &ang, &start);
    PSVECAdd(&start, &pl->pos, &start);
    PSVECAdd(&start, &front, &end);
    attr &= SatMgr.hitCheck2(start, end, NULL, NULL, 0, 0);
    if (!attr) {
        return 0;
    }
    left.x = -350.0f;
    left.y = 300.0f;
    left.z = 0.0f;
    RotVector(&left, &ang, &left);
    PSVECAdd(&left, &pl->pos, &left);
    PSVECAdd(&left, &front, &left_end);
    attr &= SatMgr.hitCheck2(left, left_end, NULL, NULL, 0, 0);
    if (!attr) {
        return 0;
    }
    pl->field_0x950 = attr;
    pl->field_0x940 = norm;
    pl->field_0x930 = cross;
    return 1;
}

/* Can he jump over the fence in front of him? */
static int fanceCheck(cPlayer* pl)
{
    Vec right;
    Vec left;
    Vec ang;
    Vec front;
    Vec cross;
    int attr;

    if (STA_CK(STATUS_FLAG_44)) {
        return 0;
    }
    if (!(pl->field_0x950 & 0x20)) {
        return 0;
    }
    ang.x = 0.0f;
    ang.y = pl->field_0x4f0;
    ang.z = 0.0f;
    PSVECScale(&pl->field_0x940, &front, -1000.0f);
    right.x = 400.0f;
    right.y = 300.0f;
    right.z = 0.0f;
    RotVector(&right, &ang, &right);
    PSVECAdd(&right, &pl->pos, &right);
    PSVECAdd(&right, &front, &right);
    left.x = -400.0f;
    left.y = 300.0f;
    left.z = 0.0f;
    RotVector(&left, &ang, &left);
    PSVECAdd(&left, &pl->pos, &left);
    PSVECAdd(&left, &front, &left);
    attr = SatMgr.hitCheck2(right, left, NULL, NULL, 0, 0);
    attr |= SatMgr.hitCheck2(left, right, NULL, NULL, 0, 0);
    if (attr) {
        return 0;
    }
    PSVECScale(&pl->field_0x940, &right, -1500.0f);
    PSVECAdd(&right, &pl->field_0x930, &right);
    left.x = right.x;
    left.y = right.y - 10000.0f;
    left.z = right.z;
    SatMgr.hitCheck(right, left, &cross, NULL, 0, 0);
    if (ABSF(cross.y - pl->pos.y) > 300.0f) {
        return 0;
    }
    pl->field_0x4d0 = 1;
    return 1;
}

/* Is nobody in the window? */
static int windowSpaceCheck(Vec* pos, Vec* norm, Vec* size)
{
    Vec ang;
    Vec front;
    Vec back;

    ang.x = 0.0f;
    ang.y = Vu0Atan2f(-norm->x, -norm->z);
    ang.z = 0.0f;
    front.x = size->x * 0.5f * 0.7f;
    front.y = 0.0f;
    front.z = -600.0f;
    RotVector(&front, &ang, &front);
    PSVECAdd(&front, pos, &front);
    back.x = size->x * 0.5f * 0.7f;
    back.y = 0.0f;
    back.z = 600.0f;
    RotVector(&back, &ang, &back);
    PSVECAdd(&back, pos, &back);
    if (EmHitCheck(NULL, NULL, &front, &back, 1)) {
        return 0;
    }
    if (EmHitCheck(NULL, NULL, &back, &front, 1)) {
        return 0;
    }
    front.x = -size->x * 0.5f * 0.7f;
    front.y = 0.0f;
    front.z = -600.0f;
    RotVector(&front, &ang, &front);
    PSVECAdd(&front, pos, &front);
    back.x = -size->x * 0.5f * 0.7f;
    back.y = 0.0f;
    back.z = 600.0f;
    RotVector(&back, &ang, &back);
    PSVECAdd(&back, pos, &back);
    if (EmHitCheck(NULL, NULL, &front, &back, 1)) {
        return 0;
    }
    if (EmHitCheck(NULL, NULL, &back, &front, 1)) {
        return 0;
    }
    return 1;
}

/* The window in front of him, and from which side it breaks. */
static int windowCheck(cPlayer* pl, u8* dir, cEmWindow** window)
{
    Vec start = { 0.0f, 400.0f, 0.0f };
    PSVECAdd(&start, &pl->pos, &start);
    Vec end = { 0.0f, 400.0f, 1000.0f };
    Vec norm;
    Vec pos;
    u16 no[2];
    Vec size;
    cEmWindow* em;

    RotVector(&end, &pl->ang, &end);
    PSVECAdd(&end, &pl->pos, &end);
    if (ChkWindow(pl, &start, &end, FIELD_ID_WINDOW, no, &norm, &pos, &em) != 1) {
        return 0;
    }
    Vec* n = &norm;
    pl->field_0x4f0 = Vu0Atan2f(-n->x, -n->z);
    pl->field_0x4d0 = 0;
    PSVECScale(&norm, &PlFancePos, 400.0f);
    PSVECAdd(&PlFancePos, &pos, &PlFancePos);
    if (!GetWindowSize(&size, em)) {
        return 0;
    }
    if (!windowSpaceCheck(&pos, &norm, &size)) {
        return 0;
    }
    *dir = em->ChkBreakDir(&pl->pos);
    *window = em;
    return 1;
}

/* Jumps over a fence, or through a window. */
static void actFance()
{
    cPlayer* pl = pPL;

    if (pl->field_0x4d0) {
        PlFanceFlag = 0;
        pl->setRno(0, 12, 0, 0);
    } else {
        pl->setRno(0, 12, 0, 5);
        PlFanceFlag = 1;
    }
    pl->dmg_info.set(0, 10);
}

static void actWindow(cEmWindow* em)
{
    SceExec(0x14, (void*)cEmWindow::ExeWindowEvent, em, 2, (SCE_PRIORITY)2, NULL);
    PlFanceFlag = 1;
}

/* Is there a wall he can jump down behind? */
static int fallCheck(cPlayer* pl)
{
    if (pl->field_0x950 & 0x100010) {
        pl->field_0x900.x = -pl->field_0x940.x;
        pl->field_0x900.y = pl->field_0x940.y;
        pl->field_0x900.z = -pl->field_0x940.z;
        return 1;
    }
    return 0;
}

static void actFall()
{
    pPL->setRno(0, 14, 0, 0);
    pPL->dmg_info.set(0, 0x80);
}

static void actStepUp()
{
    pPL->setRno(0, 7, 0, 0);
    pPL->field_0x4d0 = 0;
    pPL->dmg_info.set(0, 10);
}

static void actStepDown()
{
    pPL->setRno(0, 8, 0, 0);
    pPL->field_0x4d0 = 0;
    pPL->dmg_info.set(0, 10);
}

static void actStepUp2()
{
    pPL->setRno(0, 7, 0, 0);
    pPL->field_0x4d0 = 1;
    pPL->dmg_info.set(0, 10);
}

static void actStepDown2()
{
    pPL->setRno(0, 8, 0, 0);
    pPL->field_0x4d0 = 1;
    pPL->dmg_info.set(0, 10);
}

static void actPush()
{
    pPL->setRno(0, 9, 0, 0);
}

/* Can he jump across the gap in front of him? */
static int jumpCheck(cPlayer* pl)
{
    Vec start;
    Vec end;
    Vec norm;
    Vec cross;
    Vec pos;
    int attr;

    if (!STA_CK(STATUS_FLAG_1C)) {
        start.x = 300.0f;
        start.y = 400.0f;
        start.z = 0.0f;
        PSMTXMultVec(pl->field_0x10, &start, &start);
        end.x = 300.0f;
        end.y = 400.0f;
        end.z = 600.0f;
        PSMTXMultVec(pl->field_0x10, &end, &end);
        attr = SatMgr.hitCheck(start, end, &cross, &norm, 0, 0);
        start.x = -300.0f;
        start.y = 400.0f;
        start.z = 0.0f;
        PSMTXMultVec(pl->field_0x10, &start, &start);
        end.x = -300.0f;
        end.y = 400.0f;
        end.z = 600.0f;
        PSMTXMultVec(pl->field_0x10, &end, &end);
        attr &= SatMgr.hitCheck(start, end, &cross, &norm, 0, 0);
        if (attr & 0x80000) {
            pl->field_0x910.x = -norm.x;
            pl->field_0x910.y = norm.y;
            pl->field_0x910.z = -norm.z;
            PSVECScale(&pl->field_0x910, &pos, 3800.0f);
            PSVECAdd(&pos, &cross, &pos);
            pos.y += 1500.0f;
            pl->field_0x920 = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0) - pl->pos.y;
            if (pG->room_no == 0x226) {
                if (ABSF(pl->field_0x920) > 1500.0f) {
                    pl->field_0x920 = 0.0f;
                }
            } else {
                if (ABSF(pl->field_0x920) > 1500.0f) {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}

static void actJump()
{
    Vec* dir = &pPL->field_0x910;

    pPL->setRno(0, 19, 0, 0);
    pPL->ang.y += Muku3(pPL->ang.y, dir, PI);
    pPL->dmg_info.set(0, 0x80);
}

/* Two motions with their sequences: the first for a player who is badly hurt. */
void cPlayer::motionSet(u32 dm_mot, u32 dm_seq, u32 mot, u32 seq, u8 hokan, u16 frame, u16 flag)
{
    if (flag) {
        if (dmMotCk()) {
            MotionSetCore(this, &motion, (void*)dm_mot, (void*)dm_seq, hokan, flag, frame);
        } else {
            MotionSetCore(this, &motion, (void*)mot, (void*)seq, hokan, flag, frame);
        }
    } else {
        if (dmMotCk()) {
            MotionSetCore(this, &motion, (void*)dm_mot, (void*)dm_seq, hokan, 5, frame);
        } else {
            MotionSetCore(this, &motion, (void*)mot, (void*)seq, hokan, 5, frame);
        }
    }
}

/* Does he move like someone who is badly hurt? */
int dmMotCk()
{
    int life;

    switch (pG->field_0x7eea) {
    case 0:
        life = 1200;
        break;
    case 1:
        life = 600;
        break;
    case 2:
        life = 1200;
        break;
    default:
        life = 1200;
        break;
    }
    if (pG->field_0x7eea == 0 && pG->field_0x7ee2 == 13 && pG->field_0x7ee3 == 2) {
        return 1;
    }
    return pG->pl_life >= life * 2 / 3;
}

/* What the player begins now; 0 = nothing new. Sets the actions the button offers. */
int cPlayer::actionSelect()
{
    u8 dir;
    cEmWindow* window;

    if (r_no[0] != 0) {
        return 0;
    }
    if ((Key.on & 1) && (Key.on & 2)) {
        return 0;
    }
    STA_ON(STATUS_FLAG_06);
    if (joyKamae()) {
        Flg_off(&field_0x524, 19);
        setRno(0, 6, 0, 0);
        return 1;
    }
    if (joyLKamae()) {
        setRno(0, 11, 0, 0);
        return 1;
    }
    if (r_no[1] != 5 && (Key.trg & 0x100)) {
        setRno(0, 5, 0, 0);
        return 1;
    }
    if (r_no[1] == 0) {
        if (Key.on & 4) {
            setRno(0, 4, 0, 0);
            return 1;
        }
        if (Key.on & 8) {
            setRno(0, 4, 2, 0);
            return 1;
        }
    }
    if (r_no[1] != 1 && r_no[1] != 3 && (Key.on & 1)) {
        setRno(0, 1, 0, 0);
        return 1;
    }
    if (r_no[1] != 2 && (Key.on & 2)) {
        setRno(0, 2, 0, 0);
        return 1;
    }
    if (keyReload() && field_0x958->field_0x34 && field_0x958->field_0x34->reloadable()) {
        setRno(0, 6, 4, 0);
        field_0x4d0 = 1;
        return 1;
    }
    wallCheck(this);
    if (push->catchCheck()) {
        ActBtn.set((ACTION_TYPE)6, (SCE_PRIORITY)2, (void*)actPush, NULL, 0x10, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (fallCheck(this)) {
        ActBtn.set((ACTION_TYPE)4, (SCE_PRIORITY)2, (void*)actFall, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (fanceCheck(this)) {
        ActBtn.set((ACTION_TYPE)5, (SCE_PRIORITY)2, (void*)actFance, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (jumpCheck(this)) {
        ActBtn.set((ACTION_TYPE)5, (SCE_PRIORITY)2, (void*)actJump, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (windowCheck(this, &dir, &window)) {
        if (window->ChkStatus() & 1) {
            if (dir == 2) {
                ActBtn.set((ACTION_TYPE)2, (SCE_PRIORITY)2, (void*)actWindow, window, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)5, (SCE_PRIORITY)2, (void*)actFance, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
            }
        } else {
            if (dir == 0) {
                ActBtn.set((ACTION_TYPE)2, (SCE_PRIORITY)2, (void*)actWindow, window, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
            }
            if (dir == 1) {
                ActBtn.set((ACTION_TYPE)3, (SCE_PRIORITY)2, (void*)actWindow, window, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
            }
            if (dir == 2) {
                ActBtn.set((ACTION_TYPE)2, (SCE_PRIORITY)2, (void*)actWindow, window, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
    }
    switch (stepCheck(this)) {
    case 1:
        ActBtn.set((ACTION_TYPE)8, (SCE_PRIORITY)2, (void*)actStepUp, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 2:
        ActBtn.set((ACTION_TYPE)9, (SCE_PRIORITY)2, (void*)actStepDown, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 3:
        ActBtn.set((ACTION_TYPE)8, (SCE_PRIORITY)2, (void*)actStepUp2, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 4:
        ActBtn.set((ACTION_TYPE)0x40, (SCE_PRIORITY)2, (void*)actStepDown2, NULL, 0, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
        break;
    }
    checkXbutton();
    return 0;
}

/* Is he in a place that hurts? */
void cPlayer::dmgCheck()
{
    if (dmg_info.isDamage()) {
        return;
    }
    if (pG->pl_life <= 0) {
        return;
    }
    switch (DmgMgr.hitCheck(&getPartsPtr(0)->world, NULL)) {
    case 2:
    case 8:
        setDamage(0, 0, 0, 8, 123.0f);
        break;
    case 1:
    case 5:
        setDamage(0, 3, 0, 25, 123.0f);
        break;
    case 4:
        setDamage(0, 10, 0, 24, 123.0f);
        break;
    }
}

/* Something that is no enemy hurts him, from the direction ang (123 = none). */
void cPlayer::setDamage(u8 type, u32 point, u32, u8 power, float ang)
{
    beginDamage();
    LifeDownSet2(this, point, 0, 1);
    field_0x646 += power;
    if (field_0x646 >= 0xFF) {
        if (ang != 123.0f) {
            float dir = Muku2(this->ang.y, ang, PI);
            if (dir < ANGLE_90 && dir > -ANGLE_90) {
                field_0x4f0 = ang;
                switch (type) {
                case 0:
                case 1:
                    type = 1;
                    break;
                case 2:
                case 3:
                    type = 3;
                    break;
                case 4:
                case 5:
                    type = 5;
                    break;
                }
            } else {
                field_0x4f0 = LIMIT_ANGLE(ang + PI);
                switch (type) {
                case 0:
                case 1:
                    type = 0;
                    break;
                case 2:
                case 3:
                    type = 2;
                    break;
                case 4:
                case 5:
                    type = 4;
                    break;
                }
            }
        } else {
            field_0x4f0 = 123.0f;
        }
        switch (type) {
        default:
            setRno(1, 0, 0, type);
            break;
        case 7:
        case 8:
            setRno(1, 1, 0, 0);
            break;
        case 9:
            setRno(1, 2, 0, 0);
            break;
        }
        field_0x646 = 0;
    }
    field_0x644 = 1;
}

void cPlayer::visibleCtrl()
{
    if (STA_CK(STATUS_FLAG_12)) {
        field_0x188 -= field_0x994;
        if (field_0x188 < 0.0f) {
            field_0x188 = 0.0f;
        }
    } else if (field_0x188 < 1.0f) {
        field_0x188 += field_0x994;
        if (field_0x188 > 1.0f) {
            field_0x188 = 1.0f;
        }
    }
    if (field_0x958->field_0x34) {
        field_0x958->field_0x34->field_0x188 = field_0x188;
    }
}

/* Can the inventory be opened now? */
int cPlayer::subScrCheck()
{
    if (r_no[0] != 0) {
        return 0;
    }
    if (r_no[1] == 6) {
        if (r_no[2] == 2 || r_no[2] == 4 || r_no[2] == 5) {
            return 0;
        }
    } else if (r_no[1] == 11) {
        if (r_no[2] == 2 || r_no[2] == 4 || r_no[2] == 5) {
            return 0;
        }
    } else if (r_no[1] == 15) {
        if (r_no[2] == 2) {
            return 1;
        }
        if (r_no[2] == 10) {
            return 1;
        }
        return 0;
    } else {
        if (r_no[1] >= 5 && r_no[1] != 17) {
            return 0;
        }
    }
    return 1;
}

void cPlayer::setNoSuspend(int on)
{
    cModel::setNoSuspend(on);
    if (field_0x958->field_0x34) {
        field_0x958->field_0x34->setNoSuspend(on);
    }
    if (field_0x958->field_0x38) {
        field_0x958->field_0x38->setNoSuspend(on);
    }
}

void cPlayer::setFootwork()
{
    u8 hokan;
    u16 frame;

    if (r_no[3] & 4) {
        partsFixMemory(0x13);
    }
    if (r_no[3] & 2) {
        frame = field_0x620;
        hokan = field_0x621;
    } else {
        frame = 0;
        hokan = 5;
    }
    motionSet(field_0x528[0], field_0x528[1], PlData(50), PlData(51), hokan, frame, 0);
    field_0x310 = NULL;
}

/* The sounds of his motion: steps, and the armor when Ashley wears it. */
void cPlayer::seqSeCtrl()
{
    u32 no;
    u32 type;
    u32 parts_no;
    u16 bank;

    STA_OFF(STATUS_FLAG_20);
    if (motion.se_no == 0) {
        return;
    }
    no = motion.se_no - 1;
    switch (no) {
    case 0:
    case 2:
    case 13:
        STA_ON(STATUS_FLAG_20);
        parts_no = 21;
        bank = 5;
        break;
    case 1:
    case 3:
    case 14:
    case 20:
        STA_ON(STATUS_FLAG_20);
        parts_no = 25;
        bank = 5;
        break;
    case 4:
    case 5:
        parts_no = 0;
        bank = 5;
        break;
    default:
        parts_no = 0;
        bank = 1;
        break;
    }
    type = motion.field_0xcc & 7;
    if (type == 0) {
        switch (no) {
        case 0:
        case 1:
            SndCall(1, 0x2A, &parts->world, id, 0, NULL);
            break;
        case 2:
        case 3:
        case 13:
        case 14:
        case 20:
            SndCall(1, 0x2F, &parts->world, id, 0, NULL);
            break;
        }
    }
    switch (type) {
    case 0:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    case 1:
        bank = 1;
        break;
    case 2:
        bank = 6;
        break;
    case 3:
        bank = 2;
        break;
    }
    SndCall(bank, no, &getPartsPtr(parts_no)->world, id, 0, NULL);
    motion.se_no = 0;
    if ((motion.field_0xd4 >= 1.0f && motion.field_0xd4 <= 4.0f)
        || (motion.field_0xd4 >= 8.0f && motion.field_0xd4 <= 16.0f)) {
        AddSandPower(pPL->pos, -0.5f);
    }
    if (pG->field_0x7eea == 1 && pG->field_0x7eed == 2) {
        u32 armor = 0;

        switch (no) {
        case 0:
        case 1:
        case 7:
        case 8:
        case 21:
            armor = 0x43;
            break;
        case 2:
        case 3:
        case 9:
        case 10:
            armor = 0x45;
            break;
        case 13:
        case 14:
        case 22:
        case 23:
            armor = 0x50;
            break;
        case 66:
        case 67:
        case 69:
        case 70:
        case 96:
        case 97:
        case 98:
        case 99:
            armor = 0x53;
            break;
        }
        if (armor) {
            SndCall(1, armor, &getPartsPtr(0)->world, id, 0, NULL);
        }
    }
}

/* Does he aim? */
int cPlayer::isKamae()
{
    if (r_no[1] == 6) {
        if (r_no[2] == 0 && r_no[3] == 0) {
            return 0;
        }
        if (r_no[2] == 4 && PlReloadDirect == 1) {
            return 0;
        }
        if (r_no[2] != 6 && r_no[2] != 3) {
            return 1;
        }
    } else if (r_no[1] == 11) {
        if (r_no[2] == 3 && !joyKamae()) {
            return 0;
        }
        return 1;
    }
    return 0;
}

void cPlayer::checkCtrl()
{
    if (Key.trg & 0x400) {
        STA_ON(STATUS_FLAG_01);
    }
    if (Key.on & 0x400) {
        STA_ON(STATUS_FLAG_02);
    }
    if (Key.trg & 0x10000000000) {
        STA_ON(STATUS_FLAG_11);
    }
}

/* 1, 3: a step up, 2: a step down, 0: none */
static u32 stepCheck(cPlayer* pl)
{
    if (pl->field_0x950 & 0x200000) {
        return 1;
    }
    if (pl->field_0x950 & 0x2000) {
        return 2;
    }
    if (pl->field_0x950 & 0x1000) {
        return 3;
    }
    return 0;
}

void cPlayer::keyConfig()
{
    switch (pSys->field_0x0b) {
    case 0:
        keyConfigTypeA();
        break;
    case 1:
        keyConfigTypeA();
        break;
    }
}

void cPlayer::keyConfigTypeA()
{
    Key.trg &= ~0x100;
    if (field_0x622) {
        field_0x622--;
    }
    if (Key.trg & 0x20000000000) {
        field_0x622 = 2;
    }
    if ((Key.on & 0x2) && field_0x622) {
        Key.trg |= 0x100;
    }
}

/* Can he do something with the action button now? */
int cPlayer::actCheck()
{
    if (field_0x524 & 4) {
        return 0;
    }
    if (r_no[0] != 0) {
        return 0;
    }
    switch (r_no[1]) {
    case 5:
    case 7:
    case 8:
    case 9:
    case 12:
    case 14:
    case 16:
        return 0;
    }
    if (pG->field_0x7eea == 4 && r_no[0] == 0 && r_no[1] == 10) {
        return 0;
    }
    return 1;
}

void cPlayer::beginDamage()
{
    if (field_0x524 & 2) {
        endEvent(0);
    }
    interrupt();
}

void cPlayer::endDamage()
{
    setFace(FACE_TYPE_0);
    if (field_0x11d == 4 && pG->field_0x7ee2 == 28) {
        field_0x958->field_0x34->setDisp(2, true);
    }
    motion.field_0xd8 = 1.0f;
}

/* 0 = well, 1 = hurt, 2 = badly hurt */
int cPlayer::getLifeLevel()
{
    int life;

    switch (pG->field_0x7eea) {
    case 0:
        life = 1200;
        break;
    case 1:
        life = 600;
        break;
    case 2:
        life = 1200;
        break;
    case 3:
        life = 1200;
        break;
    case 4:
        life = 1200;
        break;
    case 5:
        life = 1200;
        break;
    default:
        return 2;
    }
    if (pG->pl_life >= life * 2 / 3) {
        life = 0;
    } else if (pG->pl_life >= life / 3) {
        life = 1;
    } else {
        life = 2;
    }
    return life;
}

void cPlayer::beginEvent(u32 mode)
{
    interrupt();
    neck->field_0x14 = 0;
    switch (mode) {
    case 0:
        setRno(5, 0, 0, 0);
        MotionBlendOff(this);
        atari_info.off();
        be_flag |= 0x4000000;
        if (field_0x958->field_0x34) {
            field_0x958->field_0x34->resetMotion();
        }
        setFootwork();
        field_0x520 &= ~0x100;
        break;
    case 1:
        setRno(5, 2, 0, 0);
        break;
    }
    Flg_on(&field_0x524, 30);
}

/* Ends what he is doing. */
void cPlayer::interrupt()
{
    endCamera();
    field_0x622 = 0;
    Flg_on(&field_0x524, 20);
    neck->field_0x0e = 1;
    motion.field_0xd8 = 1.0f;
    Flg_off(&field_0x524, 25);
    ang.y += parts->ang.y;
    parts->ang.y = 0.0f;
    field_0x974->count = 0xFF;
    if (field_0x958->field_0x34) {
        if (field_0x958->field_0x38) {
            field_0x958->field_0x38->setDisp(1, true);
        }
        field_0x958->field_0x34->interrupt();
        switch (pG->field_0x7ee2) {
        case 13:
        case 19:
        case 22:
        case 23:
        case 25:
        case 31:
        case 32:
            field_0x958->field_0x34->setMotion(this);
            break;
        case 28:
            setRightHand(0);
            break;
        }
    }
    field_0x958->setTrans(true, 0);
    if (IsValidAdr(body->knife)) {
        body->knife->be_flag &= ~0x8;
    }
    if (pG->field_0x7eea == 4 && STA_CK(STATUS_FLAG_68)) {
        cPlKlauser* pl = (cPlKlauser*)this;

        STA_OFF(STATUS_FLAG_68);
        pl->field_0xab0 = 0;
        if (pl->field_0xab4 == -1) {
            pl->field_0xab4 = 1;
        }
    }
    if (field_0x628) {
        SndStop(field_0x628, 1);
        field_0x628 = 0;
    }
}

/* The camera leaves the scope, the binoculars or what he pushes. 1 = it was there */
int cPlayer::endCamera()
{
    int ret = 0;

    if (field_0x524 & 0x200) {
        Flg_off(&field_0x524, 22);
        STA_OFF(STATUS_FLAG_25);
        if (!STA_CK(STATUS_FLAG_0D)) {
            LightMgr.update(CamCtrl.area_no, 0);
        }
    }
    if (field_0x524 & 0x10) {
        CamCtrl.endScope();
        if (!STA_CK(STATUS_FLAG_0D)) {
            CameraMove();
        }
        Flg_off(&field_0x524, 27);
        be_flag |= 0x2;
        ret = 1;
    }
    if (field_0x524 & 0x4) {
        CamCtrl.LowerBinocular();
        if (!STA_CK(STATUS_FLAG_0D)) {
            CameraMove();
        }
        Flg_off(&field_0x524, 29);
        SPF_OFF((STOP_FLAG)0);
        ret = 1;
    }
    if (field_0x524 & 0x8) {
        CamCtrl.endPushObject();
        if (!STA_CK(STATUS_FLAG_0D)) {
            CameraMove();
        }
        Flg_off(&field_0x524, 28);
        ret = 1;
    }
    return ret;
}

void cPlayer::endEvent(u32 mode)
{
    endEvent0(mode);
}

void cPlayer::endEvent0(u32 mode)
{
    if (field_0x524 & 2) {
        if (pG->field_0x7eea == 2 && SYS_CK((SYSTEM_FLAG)19)) {
            setRightHand(1);
        }
        setTrans(true);
        atari_info.on();
        if (mode != 2) {
            be_flag |= 0x200000;
        }
        be_flag &= ~0x4000000;
        setNoSuspend(0);
        dmg_info.set(0, 10);
        neck->field_0x0e = 1;
        if (pG->pl_life > 0) {
            switch (mode) {
            case 0:
                field_0x621 = 0;
                field_0x620 = 0;
                setRno(0, 0, 0, 1);
                break;
            case 1:
                field_0x520 |= 0x100;
                break;
            case 2:
                setRno(0, 0, 0, 0);
                break;
            }
        }
        Flg_off(&field_0x524, 30);
    }
}

int cPlayer::checkEvent()
{
    return r_no[0] == 0;
}

void cPlayer::beginAction()
{
    endCamera();
    setRno(5, 0, 0, 0);
    MotionBlendOff(this);
    if (field_0x958->field_0x34) {
        field_0x958->field_0x34->resetMotion();
    }
    setFootwork();
    Flg_on(&field_0x524, 30);
}

void cPlayer::endAction(u8 hokan)
{
    if (field_0x524 & 2) {
        setTrans(true);
        setNoSuspend(0);
        Flg_off(&field_0x524, 30);
        field_0x621 = hokan;
        field_0x620 = 0;
        setRno(0, 0, 0, 1);
    }
}

void cPlayer::setSlow(float speed)
{
    if (pG->field_0x7eea == 0) {
        motion.field_0xd8 = speed;
        if (field_0x958->field_0x34) {
            field_0x958->field_0x34->motion.field_0xd8 = speed;
        }
    }
}

/* He blinks and looks around. */
void cPlayer::moveEyeNormal()
{
    static cMot3Ratio eye;
    static int blink;
    static int wait = 0;
    cParts* parts = getPartsPtr(28);

    switch (blink++) {
    default:
        parts->ang.x = 0.0f;
        break;
    case 0:
        eye.set(((Rnd() % 200) * 0.01f - 1.0f) * PI * 0.1f);
        parts->ang.x = 5.0f * DEG_TO_RAD;
        break;
    case 1:
        parts->ang.x = 10.0f * DEG_TO_RAD;
        break;
    case 2:
        parts->ang.x = 20.0f * DEG_TO_RAD;
        break;
    case 3:
        parts->ang.x = 18.0f * DEG_TO_RAD;
        break;
    case 4:
        parts->ang.x = 14.0f * DEG_TO_RAD;
        break;
    case 5:
        parts->ang.x = 10.0f * DEG_TO_RAD;
        break;
    case 6:
        parts->ang.x = 5.0f * DEG_TO_RAD;
        break;
    case 30:
        eye.set(0.0f);
        break;
    case 88:
        blink = (Rnd() & 3) ? 0 : 90;
        break;
    case 90:
        parts->ang.x = 5.0f * DEG_TO_RAD;
        break;
    case 91:
        parts->ang.x = 10.0f * DEG_TO_RAD;
        break;
    case 92:
        parts->ang.x = 20.0f * DEG_TO_RAD;
        break;
    case 93:
        parts->ang.x = 17.0f * DEG_TO_RAD;
        break;
    case 94:
        parts->ang.x = 19.0f * DEG_TO_RAD;
        break;
    case 95:
        parts->ang.x = 20.0f * DEG_TO_RAD;
        break;
    case 96:
        parts->ang.x = 15.0f * DEG_TO_RAD;
        break;
    case 97:
        parts->ang.x = 10.0f * DEG_TO_RAD;
        break;
    case 98:
        parts->ang.x = 5.0f * DEG_TO_RAD;
        blink = 10;
        break;
    }
    parts->matUpdate();
    if (--wait < 0) {
        eye.set(eye.target + ((Rnd() % 200) * 0.01f - 1.0f) * (PI * 0.01f));
        wait = Rnd() % 3 + 2;
    }
    eye.limit(-18.0f * DEG_TO_RAD, 18.0f * DEG_TO_RAD);
    parts = getPartsPtr(32);
    parts->ang.y = eye.get();
    parts->matUpdate();
    parts = getPartsPtr(33);
    parts->ang.y = eye.get();
    parts->matUpdate();
    eye.move();
}

void cPlayer::setLaserSight(bool a, bool b, bool c)
{
    body->move();
    partsWorldCalc();
    field_0x958->field_0x34->partsWorldCalc();
    field_0x958->field_0x34->field_0x418 |= 2;
    field_0x958->field_0x34->drawLaserSight(a, b, c);
}

void cPlayer::moveBinocular()
{
    switch (field_0x643) {
    case 0:
        break;
    case 1:
        SndCall(1, 2, &getPartsPtr(3)->world, 0, 0, NULL);
        field_0x643 = 2;
        break;
    case 2:
        if (Key.trg & 0x40000800) {
            field_0x643 = 3;
        }
        break;
    case 3:
        endCamera();
        field_0x643 = 0;
        break;
    }
}

/* Aims he at something he must not shoot at? */
void cPlayer::dontFireCheck()
{
    Vec pos;
    int attr;
    AtEffInfo* info;

    if (joyKamae()) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 800.0f;
        PSMTXMultVec(parts->field_0x10, &pos, &pos);
        attr = EatMgr.hitCheck2(parts->world, pos, NULL, NULL, 0, 0);
        if (attr) {
            info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)EatGetEffectType(attr));
            if (info && (info->field_0x00 & 2)) {
                STA_ON(STATUS_FLAG_40);
            }
        }
    }
}

/* Does he stand on flat ground below the camera? */
static inline bool isShadowOff(cPlayer* pl)
{
    if (pl->field_0x524 & 0x800) {
        if (pl->pos.y > pG->camera.pos.y) {
            return false;
        }
        if (pl->field_0x150 == NULL) {
            return false;
        }
        if (pl->field_0x150->y < 0.8f) {
            return false;
        }
        return true;
    }
    return false;
}

/* Fades his shadow in or out. */
void cPlayer::shadowCtrl()
{
    if (isShadowOff(this)) {
        if (field_0x15c_b[0] >= 0x10) {
            field_0x15c_b[0] -= 0x10;
        } else {
            field_0x15c_b[0] = 0;
        }
    } else {
        if (field_0x15c_b[0] < 0xF0) {
            field_0x15c_b[0] += 0x10;
        } else {
            field_0x15c_b[0] = 0xFF;
        }
    }
}

int cPlayer::keyReload()
{
    int ret = (Key.on & 0x10) && (Key.trg & 0x40000000);

    PlReloadDirect = 0;
    return ret;
}

void cPlayer::adaDressMotReset()
{
    if (pG->field_0x7eea == 2 && pG->field_0x7eeb == 3) {
        for (int i = 90; i < 98; i++) {
            cParts* parts = getPartsPtr(i);

            parts->ang.x = 0.0f;
            parts->ang.y = 0.0f;
            parts->ang.z = 0.0f;
        }
    }
}

const float cPlNeck::Speed = 6.0f * DEG_TO_RAD;
const float cPlNeck::Range = 45.0f * DEG_TO_RAD;
const int cPlNeck::lockTime = 20;

cPlNeck::cPlNeck(cModel* model)
{
    field_0x00 = model;
    field_0x0e = 1;
    field_0x08 = 0;
    field_0x10 = 0.0f;
    field_0x14 = 0;
    field_0x18 = 0;
    field_0x0c = 0;
}

void cPlNeck::init(u32 up, u32 side, u16 frame)
{
    if (SYS_CK((SYSTEM_FLAG)19)) {
        up = PlData(68);
        side = PlData(69);
    }
    field_0x14 = up;
    field_0x18 = side;
    if (IsValidAdr(up) && IsValidAdr(side)) {
        motSet(up, frame);
        move();
        field_0x0c = 0;
        if (field_0x08 > 0x10000000) {
            field_0x08 = 0x7FFFFFFF;
        } else {
            field_0x08 = 0;
            field_0x10 = 0.0f;
        }
    }
}

/* The head follows the target, or comes back. */
void cPlNeck::move()
{
    cParts* parts;
    cEm* em;

    if (field_0x0e == 0) {
        return;
    }
    if (field_0x0e == 2) {
        field_0x0e = 1;
        return;
    }
    if (!IsValidAdr(field_0x14) || !IsValidAdr(field_0x18)) {
        return;
    }
    if (pPL->r_no[0] >= 2) {
        return;
    }
    parts = pPL->getPartsPtr(0);
    em = getTarget();
    if (em) {
        if (em != field_0x04) {
            field_0x04 = em;
            field_0x08 = em->checkStatus(EM_STATUS_9) ? 0x7FFFFFFF : lockTime;
        }
    } else if (field_0x04 && field_0x04->hp <= 0) {
        field_0x04 = NULL;
        field_0x08 = 0;
    }
    if (pPL->r_no[0] != 0 || pPL->r_no[1] >= 4) {
        field_0x08 = 0;
    }
    if (field_0x08) {
        float dir = GetXZAngleLocal(&parts->world, &field_0x04->pos, pPL->ang.y);

        if (field_0x10 < dir) {
            if (dir - field_0x10 > Speed) {
                field_0x10 += Speed;
            } else {
                field_0x10 = dir;
            }
        } else if (field_0x10 > dir) {
            if (dir - field_0x10 < -Speed) {
                field_0x10 -= Speed;
            } else {
                field_0x10 = dir;
            }
        }
        if (field_0x10 > Range) {
            field_0x10 = Range;
        }
        if (field_0x10 < -Range) {
            field_0x10 = -Range;
        }
        if (field_0x10 < 0.0f && field_0x0c) {
            field_0x0c &= ~1;
            if (!SYS_CK((SYSTEM_FLAG)19)) {
                motSet(field_0x14, pPL->motion.field_0xd4);
            }
        } else if (field_0x10 > 0.0f && field_0x0c == 0) {
            field_0x0c |= 1;
            if (!SYS_CK((SYSTEM_FLAG)19)) {
                motSet(field_0x18, pPL->motion.field_0xd4);
            }
        }
        field_0x08--;
    } else {
        if (field_0x10 != 0.0f) {
            if (field_0x10 > Speed) {
                field_0x10 -= Speed;
            } else if (field_0x10 < -Speed) {
                field_0x10 += Speed;
            } else {
                field_0x10 = 0.0f;
            }
        }
    }
    if (SYS_CK((SYSTEM_FLAG)19)) {
        cParts* parts = pPL->getPartsPtr(4);

        parts->field_0x114 |= 0x40000000;
        parts->field_0x1b0.x = 0.0f;
        parts->field_0x1b0.y = field_0x10;
        parts->field_0x1b0.z = 0.0f;
    } else if (pPL->field_0x310) {
        pPL->field_0x310->blend_ratio = !(field_0x0c & 1) ? -(field_0x10 / Range) : field_0x10 / Range;
    }
}

void cPlNeck::motSet(u32 mot, u16 frame)
{
    cPlayer* pl = pPL;

    if (SYS_CK((SYSTEM_FLAG)19)) {
        return;
    }
    if (IsValidAdr(mot)) {
        MOTION_INFO* info = &pl->field_0x530;

        pl->field_0x530.state |= 0x10000000;
        MotionSetCore(pl, info, (void*)mot, NULL, 8, 5, frame);
        pl->field_0x530.state &= ~0x10000000;
        pl->field_0x310 = info;
        info->blend_ratio = 1.0f;
        pl->field_0x310->state |= 0x80000000;
    }
}

/* The nearest enemy he can see. */
cEm* cPlNeck::getTarget()
{
    cEm* ret = NULL;
    Vec* pos = &pPL->getPartsPtr(3)->world;
    float min = 25000000.0f;

    for (cEm* em = EmMgr.getActiveWork(); em; em = EmMgr.getNext(em)) {
        if (em->checkStatus(EM_STATUS_1)) {
            continue;
        }
        if (em->hp <= 0) {
            continue;
        }
        if (em == pPL || em == pSUB) {
            continue;
        }
        Vec* target = &em->getPartsPtr(em->target_kind)->world;
        float dist = GetDistance(pos, target);
        if (em->checkStatus(EM_STATUS_9)) {
            dist -= 100000.0f;
        }
        if (dist < min && !SatMgr.hitCheck(*pos, *target, NULL, NULL, 0, 0)) {
            min = dist;
            ret = em;
        }
    }
    return ret;
}

void cPlNeck::setMode(int mode)
{
    field_0x0e = mode;
}

const float cPlWaist::ROT_LIMIT = PI / 8.0f;
const float cPlWaist::ROT_SPEED = PI / 25.0f;
const float cPlWaist::ROT_SPEED2 = PI / 25.0f * 1.5f;

cPlWaist::cPlWaist()
{
    field_0x04 = 0.0f;
}

float cPlWaist::set(float target, float rate)
{
    float old = field_0x04;

    field_0x04 = old * (1.0f - rate) + target * rate;
    return field_0x04 - old;
}

cMot3::cMot3()
{
    field_0x04 = 0.0f;
    field_0x14 = 0;
}

/* Three motions for straight ahead, up and down. */
void cMot3::set(cModel* model, u32 mot, u32 up, u32 down, u32 seq, u32 hokan, MODE mode, u16 flag, u16 frame)
{
    field_0x04 = 0.0f;
    field_0x00 = model;
    field_0x08 = mot;
    field_0x0c = up;
    field_0x10 = down;
    field_0x14 = mode;
    MotionSetCore(model, &model->motion, (void*)mot, (void*)seq, hokan, flag, frame);
    set0(up, frame, hokan);
    model->field_0x310->blend_ratio = 0.0f;
}

void cMot3::set0(u32 mot, u8 frame, u8 hokan)
{
    MotionSetCore(field_0x00, &field_0x20, (void*)mot, NULL, hokan, 4, frame);
    switch (field_0x14) {
    case 0:
        break;
    case 1:
        field_0x20.state |= 0x80000000;
        break;
    }
    field_0x00->field_0x310 = &field_0x20;
}

void cMot3::move(float ratio)
{
    if (field_0x00 == NULL) {
        return;
    }
    if (field_0x00->field_0x310 == NULL) {
        return;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    if (ratio < -1.0f) {
        ratio = -1.0f;
    }
    if (field_0x04 < 0.0f && ratio >= 0.0f) {
        set0(field_0x0c, field_0x00->motion.field_0xd4, 2);
    } else if (field_0x04 >= 0.0f && ratio < 0.0f) {
        set0(field_0x10, field_0x00->motion.field_0xd4, 2);
    }
    field_0x04 = ratio;
    if (ratio < 0.0f) {
        ratio = -ratio;
    }
    field_0x00->field_0x310->blend_ratio = ratio;
}

/* Is Ashley dead? Then the game is over for him too. */
inline void cPlayer::subCharLiveCheck()
{
    if (pSUB && pSUB->id == 3 && pSUB->hp <= 0) {
        if (r_no[0] == 0) {
            switch (r_no[1]) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                setRno(6, 0, 0, 0);
                dmg_info.set(0, 0x80);
                field_0x958->field_0x34->interrupt();
                break;
            }
        }
    }
}
