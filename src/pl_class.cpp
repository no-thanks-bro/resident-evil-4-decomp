#include "new.h"
#include "pl_class.h"
#include "angle.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "cmotbase.h"
#include "dmg.h"
#include "em.h"
#include "em_atck.h"
#include "em_cloth.h"
#include "em_window.h"
#include "espgen43.h"
#include "global.h"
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

/* The angle he turns in a frame. */
const float cPlayer::SPEED_WALK_TURN = 2.4f * DEG_TO_RAD;
const float cPlayer::SPEED_RUN_TURN = 2.4f * DEG_TO_RAD;

/* For each weapon and level: the frames a reload takes, */
const float PlReloadSpeedTbl[WEP_NUM][3] = {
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
const float PlReloadEndTbl[WEP_NUM][3] = {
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
const float PlShotFrameTbl[WEP_NUM][5] = {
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
    this->model = model;
    face_model = 0;
    right_hand_model = 0;
    left_hand_model = 0;
    wep_hand_model = 0;
    face = NULL;
    field_0x14 = 0;
    field_0x18 = 0;
    right_hand = NULL;
    left_hand = NULL;
    waist_ang = 0.0f;
}

void cPlBody::move()
{
    waistMove();
}

void cPlBody::waistSet(float ang)
{
    waist_ang = ang;
}

/* Turns the upper body: half of the angle in each of two parts, and the hips back again. */
void cPlBody::waistMove()
{
    float ang = waist_ang * 0.5f;
    cParts* parts = model->getPartsPtr(1);

    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = ang;
    parts->add_ang.z = 0.0f;
    parts = model->getPartsPtr(2);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = ang;
    parts->add_ang.z = 0.0f;
    parts = model->getPartsPtr(3);
    parts->flag |= 0x40000000;
    parts->add_ang.x = 0.0f;
    parts->add_ang.y = -waist_ang;
    parts->add_ang.z = 0.0f;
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
    pl->front_attr = 0;
    PSVECAdd(&start, &pl->pos, &start);
    Vec end = { 0.0f, 400.0f, 1000.0f };
    Vec cross;
    Vec norm;
    Vec front;
    Vec ang;
    Vec left;
    Vec left_end;
    int attr;

    PSMTXMultVec(pl->mat, &end, &end);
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
    pl->work_f = Vu0Atan2f(-norm.x, -norm.z);
    ang.x = 0.0f;
    ang.y = pl->work_f;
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
    pl->front_attr = attr;
    pl->front_norm = norm;
    pl->front_cross = cross;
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
    if (!(pl->front_attr & 0x20)) {
        return 0;
    }
    ang.x = 0.0f;
    ang.y = pl->work_f;
    ang.z = 0.0f;
    PSVECScale(&pl->front_norm, &front, -1000.0f);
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
    PSVECScale(&pl->front_norm, &right, -1500.0f);
    PSVECAdd(&right, &pl->front_cross, &right);
    left.x = right.x;
    left.y = right.y - 10000.0f;
    left.z = right.z;
    SatMgr.hitCheck(right, left, &cross, NULL, 0, 0);
    if (ABSF(cross.y - pl->pos.y) > 300.0f) {
        return 0;
    }
    pl->work0 = 1;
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
    pl->work_f = Vu0Atan2f(-n->x, -n->z);
    pl->work0 = 0;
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

    if (pl->work0) {
        PlFanceFlag = 0;
        pl->setRno(PL_R0_MOVE, PL_R1_FENCE, 0, 0);
    } else {
        pl->setRno(PL_R0_MOVE, PL_R1_FENCE, 0, 5);
        PlFanceFlag = 1;
    }
    pl->dmg_info.set(0, 10);
}

static void actWindow(cEmWindow* em)
{
    SceExec(SCE_TASK_ANY, (void*)cEmWindow::ExeWindowEvent, em, 2, SCE_PRIORITY_2, NULL);
    PlFanceFlag = 1;
}

/* Is there a wall he can jump down behind? */
static int fallCheck(cPlayer* pl)
{
    if (pl->front_attr & 0x100010) {
        pl->fall_dir.x = -pl->front_norm.x;
        pl->fall_dir.y = pl->front_norm.y;
        pl->fall_dir.z = -pl->front_norm.z;
        return 1;
    }
    return 0;
}

static void actFall()
{
    pPL->setRno(PL_R0_MOVE, PL_R1_FALL, 0, 0);
    pPL->dmg_info.set(0, 0x80);
}

static void actStepUp()
{
    pPL->setRno(PL_R0_MOVE, PL_R1_STEP_UP, 0, 0);
    pPL->work0 = 0;
    pPL->dmg_info.set(0, 10);
}

static void actStepDown()
{
    pPL->setRno(PL_R0_MOVE, PL_R1_STEP_DOWN, 0, 0);
    pPL->work0 = 0;
    pPL->dmg_info.set(0, 10);
}

static void actStepUp2()
{
    pPL->setRno(PL_R0_MOVE, PL_R1_STEP_UP, 0, 0);
    pPL->work0 = 1;
    pPL->dmg_info.set(0, 10);
}

static void actStepDown2()
{
    pPL->setRno(PL_R0_MOVE, PL_R1_STEP_DOWN, 0, 0);
    pPL->work0 = 1;
    pPL->dmg_info.set(0, 10);
}

static void actPush()
{
    pPL->setRno(PL_R0_MOVE, PL_R1_PUSH, 0, 0);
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
        PSMTXMultVec(pl->mat, &start, &start);
        end.x = 300.0f;
        end.y = 400.0f;
        end.z = 600.0f;
        PSMTXMultVec(pl->mat, &end, &end);
        attr = SatMgr.hitCheck(start, end, &cross, &norm, 0, 0);
        start.x = -300.0f;
        start.y = 400.0f;
        start.z = 0.0f;
        PSMTXMultVec(pl->mat, &start, &start);
        end.x = -300.0f;
        end.y = 400.0f;
        end.z = 600.0f;
        PSMTXMultVec(pl->mat, &end, &end);
        attr &= SatMgr.hitCheck(start, end, &cross, &norm, 0, 0);
        if (attr & 0x80000) {
            pl->jump_dir.x = -norm.x;
            pl->jump_dir.y = norm.y;
            pl->jump_dir.z = -norm.z;
            PSVECScale(&pl->jump_dir, &pos, 3800.0f);
            PSVECAdd(&pos, &cross, &pos);
            pos.y += 1500.0f;
            pl->jump_height = SatMgr.getFloor(&pos, NULL, 600.0f, 100000.0f, 0) - pl->pos.y;
            if (pG->room_no == 0x226) {
                if (ABSF(pl->jump_height) > 1500.0f) {
                    pl->jump_height = 0.0f;
                }
            } else {
                if (ABSF(pl->jump_height) > 1500.0f) {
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
    Vec* dir = &pPL->jump_dir;

    pPL->setRno(PL_R0_MOVE, PL_R1_JUMP, 0, 0);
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

    switch (pG->pl_type) {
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
    if (pG->pl_type == 0 && pG->wep_no == WEP_LAUNCHER && pG->wep_type == 2) {
        return 1;
    }
    return pG->pl_life >= life * 2 / 3;
}

/* What the player begins now; 0 = nothing new. Sets the actions the button offers. */
int cPlayer::actionSelect()
{
    u8 dir;
    cEmWindow* window;

    if (r_no[0] != PL_R0_MOVE) {
        return 0;
    }
    if ((Key.on & 1) && (Key.on & 2)) {
        return 0;
    }
    STA_ON(STATUS_FLAG_06);
    if (joyKamae()) {
        Flg_off(&pl_flag, 19);
        setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_READY, 0);
        return 1;
    }
    if (joyLKamae()) {
        setRno(PL_R0_MOVE, PL_R1_KNIFE, 0, 0);
        return 1;
    }
    if (r_no[1] != PL_R1_QUICK_TURN && (Key.trg & 0x100)) {
        setRno(PL_R0_MOVE, PL_R1_QUICK_TURN, 0, 0);
        return 1;
    }
    if (r_no[1] == PL_R1_STAND) {
        if (Key.on & 4) {
            setRno(PL_R0_MOVE, PL_R1_TURN, 0, 0);
            return 1;
        }
        if (Key.on & 8) {
            setRno(PL_R0_MOVE, PL_R1_TURN, 2, 0);
            return 1;
        }
    }
    if (r_no[1] != PL_R1_WALK && r_no[1] != PL_R1_RUN && (Key.on & 1)) {
        setRno(PL_R0_MOVE, PL_R1_WALK, 0, 0);
        return 1;
    }
    if (r_no[1] != PL_R1_BACK && (Key.on & 2)) {
        setRno(PL_R0_MOVE, PL_R1_BACK, 0, 0);
        return 1;
    }
    if (keyReload() && wep->obj && wep->obj->reloadable()) {
        setRno(PL_R0_MOVE, PL_R1_WEAPON, PL_WEP_RELOAD, 0);
        work0 = 1;
        return 1;
    }
    wallCheck(this);
    if (push->catchCheck()) {
        ActBtn.set(ACTION_TYPE_PUSH, SCE_PRIORITY_2, (void*)actPush, NULL, 0x10, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (fallCheck(this)) {
        ActBtn.set(ACTION_TYPE_JUMP_DOWN, SCE_PRIORITY_2, (void*)actFall, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (fanceCheck(this)) {
        ActBtn.set(ACTION_TYPE_JUMP_OVER, SCE_PRIORITY_2, (void*)actFance, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (jumpCheck(this)) {
        ActBtn.set(ACTION_TYPE_JUMP_OVER, SCE_PRIORITY_2, (void*)actJump, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
    }
    if (windowCheck(this, &dir, &window)) {
        if (window->ChkStatus() & 1) {
            if (dir == 2) {
                ActBtn.set(ACTION_TYPE_JUMP_OUT, SCE_PRIORITY_2, (void*)actWindow, window, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
            } else {
                ActBtn.set(ACTION_TYPE_JUMP_OVER, SCE_PRIORITY_2, (void*)actFance, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
            }
        } else {
            if (dir == 0) {
                ActBtn.set(ACTION_TYPE_JUMP_OUT, SCE_PRIORITY_2, (void*)actWindow, window, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
            }
            if (dir == 1) {
                ActBtn.set(ACTION_TYPE_JUMP_IN, SCE_PRIORITY_2, (void*)actWindow, window, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
            }
            if (dir == 2) {
                ActBtn.set(ACTION_TYPE_JUMP_OUT, SCE_PRIORITY_2, (void*)actWindow, window, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
    }
    switch (stepCheck(this)) {
    case 1:
        ActBtn.set(ACTION_TYPE_CLIMB_UP, SCE_PRIORITY_2, (void*)actStepUp, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 2:
        ActBtn.set(ACTION_TYPE_CLIMB_DOWN, SCE_PRIORITY_2, (void*)actStepDown, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 3:
        ActBtn.set(ACTION_TYPE_CLIMB_UP, SCE_PRIORITY_2, (void*)actStepUp2, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
        break;
    case 4:
        ActBtn.set(ACTION_TYPE_HOP_DOWN, SCE_PRIORITY_2, (void*)actStepDown2, NULL, 0, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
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
    case DMG_TYPE_2:
    case DMG_TYPE_8:
        setDamage(0, 0, 0, 8, 123.0f);
        break;
    case DMG_TYPE_FIRE:
    case DMG_TYPE_FIRE_5:
        setDamage(0, 3, 0, 25, 123.0f);
        break;
    case DMG_TYPE_FIRE_4:
        setDamage(0, 10, 0, 24, 123.0f);
        break;
    }
}

/* Something that is no enemy hurts him, from the direction ang (123 = none). */
void cPlayer::setDamage(u8 type, u32 point, u32, u8 power, float ang)
{
    beginDamage();
    LifeDownSet2(this, point, 0, 1);
    damage_power += power;
    if (damage_power >= 0xFF) {
        if (ang != 123.0f) {
            float dir = Muku2(this->ang.y, ang, PI);
            if (dir < ANGLE_90 && dir > -ANGLE_90) {
                work_f = ang;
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
                work_f = LIMIT_ANGLE(ang + PI);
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
            work_f = 123.0f;
        }
        switch (type) {
        default:
            setRno(PL_R0_DAMAGE, 0, 0, type);
            break;
        case 7:
        case 8:
            setRno(PL_R0_DAMAGE, 1, 0, 0);
            break;
        case 9:
            setRno(PL_R0_DAMAGE, 2, 0, 0);
            break;
        }
        damage_power = 0;
    }
    damaged = 1;
}

void cPlayer::visibleCtrl()
{
    if (STA_CK(STATUS_FLAG_12)) {
        alpha -= fade_speed;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
    } else if (alpha < 1.0f) {
        alpha += fade_speed;
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
    }
    if (wep->obj) {
        wep->obj->alpha = alpha;
    }
}

/* Can the inventory be opened now? */
int cPlayer::subScrCheck()
{
    if (r_no[0] != PL_R0_MOVE) {
        return 0;
    }
    if (r_no[1] == PL_R1_WEAPON) {
        if (r_no[2] == 2 || r_no[2] == 4 || r_no[2] == 5) {
            return 0;
        }
    } else if (r_no[1] == PL_R1_KNIFE) {
        if (r_no[2] == 2 || r_no[2] == 4 || r_no[2] == 5) {
            return 0;
        }
    } else if (r_no[1] == PL_R1_BOAT) {
        if (r_no[2] == 2) {
            return 1;
        }
        if (r_no[2] == 10) {
            return 1;
        }
        return 0;
    } else {
        if (r_no[1] >= 5 && r_no[1] != PL_R1_SQUAT) {
            return 0;
        }
    }
    return 1;
}

void cPlayer::setNoSuspend(int on)
{
    cModel::setNoSuspend(on);
    if (wep->obj) {
        wep->obj->setNoSuspend(on);
    }
    if (wep->obj2) {
        wep->obj2->setNoSuspend(on);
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
        frame = mot_frame;
        hokan = mot_hokan;
    } else {
        frame = 0;
        hokan = 5;
    }
    motionSet(mot_tbl[0], mot_tbl[1], PlData(50), PlData(51), hokan, frame, 0);
    blend_motion = NULL;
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
    type = motion.seq_flag & 7;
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
    if ((motion.seq_frame >= 1.0f && motion.seq_frame <= 4.0f)
        || (motion.seq_frame >= 8.0f && motion.seq_frame <= 16.0f)) {
        AddSandPower(pPL->pos, -0.5f);
    }
    if (pG->pl_type == 1 && pG->sub_costume == 2) {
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
    if (r_no[1] == PL_R1_WEAPON) {
        if (r_no[2] == 0 && r_no[3] == 0) {
            return 0;
        }
        if (r_no[2] == 4 && PlReloadDirect == 1) {
            return 0;
        }
        if (r_no[2] != 6 && r_no[2] != 3) {
            return 1;
        }
    } else if (r_no[1] == PL_R1_KNIFE) {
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
    if (pl->front_attr & 0x200000) {
        return 1;
    }
    if (pl->front_attr & 0x2000) {
        return 2;
    }
    if (pl->front_attr & 0x1000) {
        return 3;
    }
    return 0;
}

void cPlayer::keyConfig()
{
    switch (pSys->key_type) {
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
    if (turn_time) {
        turn_time--;
    }
    if (Key.trg & 0x20000000000) {
        turn_time = 2;
    }
    if ((Key.on & 0x2) && turn_time) {
        Key.trg |= 0x100;
    }
}

/* Can he do something with the action button now? */
int cPlayer::actCheck()
{
    if (pl_flag & 4) {
        return 0;
    }
    if (r_no[0] != PL_R0_MOVE) {
        return 0;
    }
    switch (r_no[1]) {
    case PL_R1_QUICK_TURN:
    case PL_R1_STEP_UP:
    case PL_R1_STEP_DOWN:
    case PL_R1_PUSH:
    case PL_R1_FENCE:
    case PL_R1_FALL:
    case PL_R1_LADDER:
        return 0;
    }
    if (pG->pl_type == 4 && r_no[0] == PL_R0_MOVE && r_no[1] == PL_R1_SPECIAL) {
        return 0;
    }
    return 1;
}

void cPlayer::beginDamage()
{
    if (pl_flag & 2) {
        endEvent(0);
    }
    interrupt();
}

void cPlayer::endDamage()
{
    setFace(FACE_TYPE_0);
    if (type == 4 && pG->wep_no == WEP_KLAUSER_BOW) {
        wep->obj->setDisp(2, true);
    }
    motion.seq_speed = 1.0f;
}

/* 0 = well, 1 = hurt, 2 = badly hurt */
int cPlayer::getLifeLevel()
{
    int life;

    switch (pG->pl_type) {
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
    neck->mot = 0;
    switch (mode) {
    case 0:
        setRno(PL_R0_EVENT, 0, 0, 0);
        MotionBlendOff(this);
        atari_info.off();
        be_flag |= 0x4000000;
        if (wep->obj) {
            wep->obj->resetMotion();
        }
        setFootwork();
        event_flag &= ~0x100;
        break;
    case 1:
        setRno(PL_R0_EVENT, 2, 0, 0);
        break;
    }
    Flg_on(&pl_flag, 30);
}

/* Ends what he is doing. */
void cPlayer::interrupt()
{
    endCamera();
    turn_time = 0;
    Flg_on(&pl_flag, 20);
    neck->mode = 1;
    motion.seq_speed = 1.0f;
    Flg_off(&pl_flag, 25);
    ang.y += parts->ang.y;
    parts->ang.y = 0.0f;
    mot_base->count = 0xFF;
    if (wep->obj) {
        if (wep->obj2) {
            wep->obj2->setDisp(1, true);
        }
        wep->obj->interrupt();
        switch (pG->wep_no) {
        case WEP_LAUNCHER:
        case WEP_HAND_GRE:
        case WEP_GRE_FIRE:
        case WEP_GRE_LIGHT:
        case WEP_EGG:
        case WEP_EGG_BROWN:
        case WEP_EGG_GOLD:
            wep->obj->setMotion(this);
            break;
        case WEP_KLAUSER_BOW:
            setRightHand(0);
            break;
        }
    }
    wep->setTrans(true, 0);
    if (IsValidAdr(body->knife)) {
        body->knife->be_flag &= ~INFO_BE_TRANS;
    }
    if (pG->pl_type == 4 && STA_CK(STATUS_FLAG_68)) {
        cPlKlauser* pl = (cPlKlauser*)this;

        STA_OFF(STATUS_FLAG_68);
        pl->parasite_step = 0;
        if (pl->parasite_time == -1) {
            pl->parasite_time = 1;
        }
    }
    if (snd_id) {
        SndStop(snd_id, 1);
        snd_id = 0;
    }
}

/* The camera leaves the scope, the binoculars or what he pushes. 1 = it was there */
int cPlayer::endCamera()
{
    int ret = 0;

    if (pl_flag & 0x200) {
        Flg_off(&pl_flag, 22);
        STA_OFF(STATUS_FLAG_25);
        if (!STA_CK(STATUS_FLAG_0D)) {
            LightMgr.update(CamCtrl.area_no, 0);
        }
    }
    if (pl_flag & 0x10) {
        CamCtrl.endScope();
        if (!STA_CK(STATUS_FLAG_0D)) {
            CameraMove();
        }
        Flg_off(&pl_flag, 27);
        be_flag |= BE_TRANS;
        ret = 1;
    }
    if (pl_flag & 0x4) {
        CamCtrl.LowerBinocular();
        if (!STA_CK(STATUS_FLAG_0D)) {
            CameraMove();
        }
        Flg_off(&pl_flag, 29);
        SPF_OFF(STOP_FLAG_00);
        ret = 1;
    }
    if (pl_flag & 0x8) {
        CamCtrl.endPushObject();
        if (!STA_CK(STATUS_FLAG_0D)) {
            CameraMove();
        }
        Flg_off(&pl_flag, 28);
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
    if (pl_flag & 2) {
        if (pG->pl_type == 2 && SYS_CK(SYSTEM_FLAG_13)) {
            setRightHand(1);
        }
        setTrans(true);
        atari_info.on();
        if (mode != 2) {
            be_flag |= BE_CLOTH_RESET;
        }
        be_flag &= ~0x4000000;
        setNoSuspend(0);
        dmg_info.set(0, 10);
        neck->mode = 1;
        if (pG->pl_life > 0) {
            switch (mode) {
            case 0:
                mot_hokan = 0;
                mot_frame = 0;
                setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
                break;
            case 1:
                event_flag |= 0x100;
                break;
            case 2:
                setRno(PL_R0_MOVE, PL_R1_STAND, 0, 0);
                break;
            }
        }
        Flg_off(&pl_flag, 30);
    }
}

int cPlayer::checkEvent()
{
    return r_no[0] == PL_R0_MOVE;
}

void cPlayer::beginAction()
{
    endCamera();
    setRno(PL_R0_EVENT, 0, 0, 0);
    MotionBlendOff(this);
    if (wep->obj) {
        wep->obj->resetMotion();
    }
    setFootwork();
    Flg_on(&pl_flag, 30);
}

void cPlayer::endAction(u8 hokan)
{
    if (pl_flag & 2) {
        setTrans(true);
        setNoSuspend(0);
        Flg_off(&pl_flag, 30);
        mot_hokan = hokan;
        mot_frame = 0;
        setRno(PL_R0_MOVE, PL_R1_STAND, 0, 1);
    }
}

void cPlayer::setSlow(float speed)
{
    if (pG->pl_type == 0) {
        motion.seq_speed = speed;
        if (wep->obj) {
            wep->obj->motion.seq_speed = speed;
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
    wep->obj->partsWorldCalc();
    wep->obj->wep_flag |= 2;
    wep->obj->drawLaserSight(a, b, c);
}

void cPlayer::moveBinocular()
{
    switch (binocular_step) {
    case 0:
        break;
    case 1:
        SndCall(1, 2, &getPartsPtr(3)->world, 0, 0, NULL);
        binocular_step = 2;
        break;
    case 2:
        if (Key.trg & 0x40000800) {
            binocular_step = 3;
        }
        break;
    case 3:
        endCamera();
        binocular_step = 0;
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
        PSMTXMultVec(parts->mat, &pos, &pos);
        attr = EatMgr.hitCheck2(parts->world, pos, NULL, NULL, 0, 0);
        if (attr) {
            info = EatMgr.getEffInfo((EAT_EFFECT_TYPE)EatGetEffectType(attr));
            if (info && (info->flag & 2)) {
                STA_ON(STATUS_FLAG_40);
            }
        }
    }
}

/* Does he stand on flat ground below the camera? */
static inline bool isShadowOff(cPlayer* pl)
{
    if (pl->pl_flag & 0x800) {
        if (pl->pos.y > pG->camera.pos.y) {
            return false;
        }
        if (pl->floor_normal == NULL) {
            return false;
        }
        if (pl->floor_normal->y < 0.8f) {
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
        if (shadow_fade >= 0x10) {
            shadow_fade -= 0x10;
        } else {
            shadow_fade = 0;
        }
    } else {
        if (shadow_fade < 0xF0) {
            shadow_fade += 0x10;
        } else {
            shadow_fade = 0xFF;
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
    if (pG->pl_type == 2 && pG->pl_costume == 3) {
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
    this->model = model;
    mode = 1;
    lock_time = 0;
    ang = 0.0f;
    mot = 0;
    mot2 = 0;
    mot_flag = 0;
}

void cPlNeck::init(u32 up, u32 side, u16 frame)
{
    if (SYS_CK(SYSTEM_FLAG_13)) {
        up = PlData(68);
        side = PlData(69);
    }
    mot = up;
    mot2 = side;
    if (IsValidAdr(up) && IsValidAdr(side)) {
        motSet(up, frame);
        move();
        mot_flag = 0;
        if (lock_time > 0x10000000) {
            lock_time = 0x7FFFFFFF;
        } else {
            lock_time = 0;
            ang = 0.0f;
        }
    }
}

/* The head follows the target, or comes back. */
void cPlNeck::move()
{
    cParts* parts;
    cEm* em;

    if (mode == 0) {
        return;
    }
    if (mode == 2) {
        mode = 1;
        return;
    }
    if (!IsValidAdr(mot) || !IsValidAdr(mot2)) {
        return;
    }
    if (pPL->r_no[0] >= 2) {
        return;
    }
    parts = pPL->getPartsPtr(0);
    em = getTarget();
    if (em) {
        if (em != target) {
            target = em;
            lock_time = em->checkStatus(EM_STATUS_9) ? 0x7FFFFFFF : lockTime;
        }
    } else if (target && target->hp <= 0) {
        target = NULL;
        lock_time = 0;
    }
    if (pPL->r_no[0] != PL_R0_MOVE || pPL->r_no[1] >= 4) {
        lock_time = 0;
    }
    if (lock_time) {
        float dir = GetXZAngleLocal(&parts->world, &target->pos, pPL->ang.y);

        if (ang < dir) {
            if (dir - ang > Speed) {
                ang += Speed;
            } else {
                ang = dir;
            }
        } else if (ang > dir) {
            if (dir - ang < -Speed) {
                ang -= Speed;
            } else {
                ang = dir;
            }
        }
        if (ang > Range) {
            ang = Range;
        }
        if (ang < -Range) {
            ang = -Range;
        }
        if (ang < 0.0f && mot_flag) {
            mot_flag &= ~1;
            if (!SYS_CK(SYSTEM_FLAG_13)) {
                motSet(mot, pPL->motion.seq_frame);
            }
        } else if (ang > 0.0f && mot_flag == 0) {
            mot_flag |= 1;
            if (!SYS_CK(SYSTEM_FLAG_13)) {
                motSet(mot2, pPL->motion.seq_frame);
            }
        }
        lock_time--;
    } else {
        if (ang != 0.0f) {
            if (ang > Speed) {
                ang -= Speed;
            } else if (ang < -Speed) {
                ang += Speed;
            } else {
                ang = 0.0f;
            }
        }
    }
    if (SYS_CK(SYSTEM_FLAG_13)) {
        cParts* parts = pPL->getPartsPtr(4);

        parts->flag |= 0x40000000;
        parts->add_ang.x = 0.0f;
        parts->add_ang.y = ang;
        parts->add_ang.z = 0.0f;
    } else if (pPL->blend_motion) {
        pPL->blend_motion->blend_ratio = !(mot_flag & 1) ? -(ang / Range) : ang / Range;
    }
}

void cPlNeck::motSet(u32 mot, u16 frame)
{
    cPlayer* pl = pPL;

    if (SYS_CK(SYSTEM_FLAG_13)) {
        return;
    }
    if (IsValidAdr(mot)) {
        MOTION_INFO* info = &pl->motion2;

        pl->motion2.state |= 0x10000000;
        MotionSetCore(pl, info, (void*)mot, NULL, 8, 5, frame);
        pl->motion2.state &= ~0x10000000;
        pl->blend_motion = info;
        info->blend_ratio = 1.0f;
        pl->blend_motion->state |= 0x80000000;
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
    this->mode = mode;
}

const float cPlWaist::ROT_LIMIT = PI / 8.0f;
const float cPlWaist::ROT_SPEED = PI / 25.0f;
const float cPlWaist::ROT_SPEED2 = PI / 25.0f * 1.5f;

cPlWaist::cPlWaist()
{
    ang = 0.0f;
}

float cPlWaist::set(float target, float rate)
{
    float old = ang;

    ang = old * (1.0f - rate) + target * rate;
    return ang - old;
}

cMot3::cMot3()
{
    ratio = 0.0f;
    mode = 0;
}

/* Three motions for straight ahead, up and down. */
void cMot3::set(cModel* model, u32 mot, u32 up, u32 down, u32 seq, u32 hokan, MODE mode, u16 flag, u16 frame)
{
    ratio = 0.0f;
    this->model = model;
    this->mot = mot;
    mot_up = up;
    mot_down = down;
    this->mode = mode;
    MotionSetCore(model, &model->motion, (void*)mot, (void*)seq, hokan, flag, frame);
    set0(up, frame, hokan);
    model->blend_motion->blend_ratio = 0.0f;
}

void cMot3::set0(u32 mot, u8 frame, u8 hokan)
{
    MotionSetCore(model, &motion, (void*)mot, NULL, hokan, 4, frame);
    switch (mode) {
    case 0:
        break;
    case 1:
        motion.state |= 0x80000000;
        break;
    }
    model->blend_motion = &motion;
}

void cMot3::move(float ratio)
{
    if (model == NULL) {
        return;
    }
    if (model->blend_motion == NULL) {
        return;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    if (ratio < -1.0f) {
        ratio = -1.0f;
    }
    if (this->ratio < 0.0f && ratio >= 0.0f) {
        set0(mot_up, model->motion.seq_frame, 2);
    } else if (this->ratio >= 0.0f && ratio < 0.0f) {
        set0(mot_down, model->motion.seq_frame, 2);
    }
    this->ratio = ratio;
    if (ratio < 0.0f) {
        ratio = -ratio;
    }
    model->blend_motion->blend_ratio = ratio;
}

/* Is Ashley dead? Then the game is over for him too. */
inline void cPlayer::subCharLiveCheck()
{
    if (pSUB && pSUB->id == 3 && pSUB->hp <= 0) {
        if (r_no[0] == PL_R0_MOVE) {
            switch (r_no[1]) {
            case PL_R1_STAND:
            case PL_R1_WALK:
            case PL_R1_BACK:
            case PL_R1_RUN:
            case PL_R1_TURN:
            case PL_R1_QUICK_TURN:
            case PL_R1_WEAPON:
                setRno(PL_R0_SUB_DIE, 0, 0, 0);
                dmg_info.set(0, 0x80);
                wep->obj->interrupt();
                break;
            }
        }
    }
}
